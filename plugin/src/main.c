/* Isolated CFW app: the list of views, the BMW pages and the graphic view, all on the app thread.
 * The engine is read by the collector, a CFW job. */
#include <cicfw/app.h>
#include <stdio.h>
#include <string.h>
#include "n57/bmw.h"
#include "n57/link.h"
#include "n57/place.h"
#include "n57/storage.h"
#include "n57/ui.h"
#include "performance.h"
#include "s2_state.h"

#define KEEP_MS 20000u    /* away from its pages: how long an ECU that does not answer goes on being asked */
#define HOLD_MS 600000u   /* the same once it is identified: nothing is asked then, and the next page has its values at once */
#define AWAY_MS 1500u     /* the BMW list this soon after the graphic view: part of leaving, not a return */
#define SEEN_MS 2000u     /* the graphic view was in front for less: it is not opened again by itself */
#define COMING_MS 6000u   /* the graphic view was asked for: how long its values are read before it is in front */
#define FIRST_MS 300u     /* longest wait of the first picture for its values */
#define WARM_MS 14000u     /* away for less: CFW still has the session of the car (15 s), and a value comes in a moment. Later it takes over a second */
#define QUIET_MS 60u      /* the same, once some are there and no more come */
#define REST_MS 300u      /* CFW rests after a frame as long as it took, but no longer than this */
#define PAINT_MS 500u     /* BMW rows */
#define FRAME_MS 33u      /* graphic view; needle easing runs at this rate */
#define FAST_MS 19u       /* the same, while drawing takes little: every turn of CFW, which comes about each 20 ms */
#define FAST_DRAW_MS 12u
#define ECO_MS 33u        /* chosen in Settings: about 30 a second, over turns of 20 ms */
#define PAGE_MS 300u      /* what to read is repeated: the queue may have been full */
#define EASE_OFF_MS 70u   /* average frame above this: needles jump to each value */
#define EASE_ON_MS 50u

enum View {LIST,BMW,GRAPHIC,PERFORMANCE};
static N57Bmw bmw;        /* both views share its model and client */
static N57Ui ui;
static N57BmwRow painted[N57_BMW_ROWS]; /* rows on the screen: a selection refers to these */
static unsigned listed;                 /* graphic view: the list of the user that it shows, 0 = the pages */
static unsigned view,shown;             /* shown: the BMW page or the graphic view is in front */
static int running,reading;             /* the job exists; a view wants it */
static uint32_t closed_ms,page_ms,paint_ms,frame_ms;
static int touched;                     /* a key: an ECU that is silent is asked now */
static unsigned sent_page,sent_bank;
static N57Mask sent_mask;
static struct {unsigned pending,n,peak,merged;uint32_t key,ms;} nav;
static struct {uint32_t since,ready;unsigned frames,drew,ms,most,kpx,render,update;} perf;
/* Switching between the graphic view and the rest of the CIC. back: it lost the screen without being closed by the user. */
static struct {uint32_t open,left,asked,at,picture;unsigned back,closing,frames,kept,told,ready,wait,read;uint32_t heard;} sw; /* read: ms from the first question to the first value */
/* CFW is opening the graphic view, which takes it one or two seconds: its values are read meanwhile. */
static int coming(void){return !shown && sw.asked && (uint32_t)(cfw_time_ms()-sw.asked)<COMING_MS;}
static unsigned took(uint32_t elapsed){return elapsed>=2u*REST_MS?elapsed-REST_MS:elapsed/2u;} /* the frame before this turn */
static N57Screens screens;              /* pages and lists of the user; all zero = the usual ones */
#define PAGES (N57_USER_LISTS+1u)
/* BMW pages in the order of the menu: the lists of the user take the place of the three with values. */
static unsigned menu(unsigned out[PAGES])
{
 unsigned i,n=0;
 if(screens.lists)for(i=0;i<screens.lists;i++)out[n++]=N57_USER_LIST+i;
 else {out[n++]=N57_DRIVE;out[n++]=N57_ENGINE;out[n++]=N57_DPF;}
 out[n++]=N57_SETTINGS;return n;
}

/* ---- engine ---- */

static void ended(void *);

static void begin(void)
{
 uint32_t next=bmw.client.pending.next; /* the collector ignores a command it has already seen */
 N57Model *m=&bmw.m;
 n57_bmw_reset(&bmw);bmw.client.pending.next=next;
 /* On the first graphic opening, begin() used to reset open_graphic()'s
  * selection to the built-in page. Keep the configured first page. */
 if((view==GRAPHIC || coming()) && listed)m->page=listed;
 else if((view==GRAPHIC || coming()) && m->screens && m->screens->pages)m->page=n57_first_page(m);
 n57_settings_load(m);bmw.loaded=1;
 strcpy(m->status,"Identificando ECU");
 n57_link_clear();n57_collect_run(1);sent_page=N57_PAGES;
 if(cfw_job(n57_collect,ended,NULL)){
  n57_collect_run(0);reading=0;strcpy(m->status,"No se pudo iniciar el servicio");return;
 }
 running=1;
}
static void ended(void *arg)
{
 (void)arg;running=0;
 if(reading)begin(); /* asked for again while it was closing */
}
static void read_engine(void)
{
 reading=touched=1;
 if(running)n57_collect_run(1);else begin();
}
static void stop_reading(void)
{
 reading=0;n57_collect_run(0);
}

/* The collector is idle while no view is in front: it holds what it knows of the ECU and sends no request. One that is
 * still looking for the ECU does ask, so it ends soon. */
static uint32_t keep_ms(void)
{
 const char *s=bmw.m.status;
 return bmw.m.available && (!strncmp(s,"ECU identificada",16) || !strncmp(s,"Registros exportados",20))?HOLD_MS:KEEP_MS;
}
/* Nothing is read for a view that is not in front, except a log in progress. */
static void ask(uint32_t now)
{
 char packet[N57_WIRE_MAX];N57Model *m=&bmw.m;
 /* A page of the user is read as fast as the Engine page. */
 int graphic=(shown && view==GRAPHIC) || coming(),off=!graphic && (!shown || view==PERFORMANCE);
 unsigned page=off?(unsigned)N57_SETTINGS:graphic?m->page:bmw.page;
 N57Mask need=off?0:graphic?n57_needed(m):n57_bmw_needed(&bmw);
 if(graphic && s2_current(m)==2 && !m->secondary && m->available)need|=S2_WATCH;
 if(graphic && need&N57_BIT(N57_RPM) && n57_rev_bar(m))need|=N57_QUICK;
 if(page>=N57_PAGES)page=N57_ENGINE;
 if(touched && !n57_link_send(N57_TO_COLLECTOR,"N57/1 WAKE"))touched=0;
 if(page!=sent_page || need!=sent_mask || m->secondary!=sent_bank || (uint32_t)(now-page_ms)>=PAGE_MS){
  snprintf(packet,sizeof packet,"N57/1 PAGE %u %llx %u",page,need,m->secondary);
  if(!n57_link_send(N57_TO_COLLECTOR,packet)){page_ms=now;sent_page=page;sent_mask=need;sent_bank=m->secondary;}
 }
 if(bmw.client.pending.id && (uint32_t)(now-bmw.client.pending.sent)>=250u &&
    !n57_link_send(N57_TO_COLLECTOR,bmw.client.pending.packet))bmw.client.pending.sent=now;
}
static void save(void)
{
 if(n57_settings_save(&bmw.m))strcpy(bmw.m.status,"No se pudieron guardar ajustes");
}

/* By the files taken: 1 the default screen, 2 Screen 1, 4 Screen 2. */
static const char *const imported[8]={"","pantalla por defecto importada","pantalla 1 importada","2 pantallas importadas","pantalla 2 importada","2 pantallas importadas","2 pantallas importadas","3 pantallas importadas"};
/* The import and the way back to the usual screens. The file is checked before anything changes. */
static void change_screens(int command,unsigned set)
{
 N57Model *m=&bmw.m;static N57Screens fresh;unsigned line=0,taken=0,i;int rc=0;
 if(command==N57_CMD_SET){
  if(set==m->set)return;
  rc=n57_screens_choose(set);if(!rc && n57_screens_load(&screens,&line))memset(&screens,0,sizeof screens);
  strcpy(m->screens_note,rc?"no se pudo guardar":""); /* the personal warnings stay as they are */
 }else if(command==N57_CMD_STOCK){
  rc=n57_screens_reset();if(!rc && n57_screens_load(&screens,&line))memset(&screens,0,sizeof screens);
  strcpy(m->screens_note,rc?"no se pudo guardar":"pantallas de serie");
 }else {
  rc=n57_screens_import(&fresh,&line,&taken);
  if(rc>0)snprintf(m->screens_note,sizeof m->screens_note,"%slinea %u, %s",taken==4u?"screens-2: ":taken==1u?"default: ":"",line,n57_screens_error(rc));
  else strcpy(m->screens_note,!rc?imported[taken&7u]:rc==-1?"no hay CFW_DATA/cic-studio-s2/screens.txt":"no se pudo guardar");
  if(!rc){
   screens=fresh;
   for(i=0;i<3;i++)if(screens.alerts>>i&1u)m->limits[i]=screens.alert[i];
   if(screens.alerts)save();
  }
 }
 m->set=n57_screens_set(&m->imported);
 cfw_log("screens: set %u %s",m->set,m->screens_note);
 if(!n57_setting_visible(m,m->selected) && m->page==N57_SETTINGS)m->selected=13;
 m->screens_serial++;
 if(m->page>=N57_PAGES)m->page=N57_SETTINGS;
}

/* ---- BMW list and pages ---- */

/* Texts of the Performances page, in the order of the languages of text.h. BMW's font has the accents. */
enum {PERF_T_NAME,PERF_T_NO_SPEED,PERF_T_SPEED,PERF_T_ALONG,PERF_T_ACCEL,PERF_T_BRAKE,PERF_T_BEST,PERF_T_LAST,PERF_T_STOPPED,PERF_T_CONFIRM,PERF_T_RESET};
static const char *perf_text(unsigned id)
{
 static const char *const text[][N57_LANGUAGES]={
  {"Performance","Prestaciones","Performances","Fahrleistungen","Prestazioni","Prestaties","Desempenho","Osiągi"},
  {"CIC speed unavailable","Velocidad del CIC no disponible","Vitesse CIC indisponible","CIC-Geschwindigkeit nicht verfügbar","Velocità CIC non disponibile","CIC-snelheid niet beschikbaar","Velocidade do CIC indisponível","Prędkość CIC niedostępna"},
  {"CIC speed","Velocidad CIC","Vitesse CIC","CIC-Geschwindigkeit","Velocità CIC","CIC-snelheid","Velocidade CIC","Prędkość CIC"},
  {"Longitudinal","Longitudinal","Longitudinal","Längs","Longitudinale","Langs","Longitudinal","Wzdłużne"},
  {"Peak accel.","Pico aceler.","Pic accel.","Max. Beschl.","Picco accel.","Piek versn.","Pico aceler.","Maks. przysp."},
  {"Peak braking","Pico frenada","Pic freinage","Max. Bremsung","Picco frenata","Piek remmen","Pico travagem","Maks. hamowanie"},
  {"Best times  >  Last","Mejores tiempos  >  Últimos","Meilleurs temps  >  Derniers","Bestzeiten  >  Letzte","Tempi migliori  >  Ultimi","Beste tijden  >  Laatste","Melhores tempos  >  Últimos","Najlepsze czasy  >  Ostatnie"},
  {"Last times  >  Best","Últimos tiempos  >  Mejores","Derniers temps  >  Meilleurs","Letzte Zeiten  >  Beste","Ultimi tempi  >  Migliori","Laatste tijden  >  Beste","Últimos tempos  >  Melhores","Ostatnie czasy  >  Najlepsze"},
  {"Reset only when stopped","Reinicio solo con el coche parado","Remise à zéro à l'arrêt uniquement","Zurücksetzen nur im Stand","Azzeramento solo da fermo","Wissen alleen bij stilstand","Repor só com o carro parado","Zerowanie tylko na postoju"},
  {"Confirm the reset","Confirmar el reinicio","Confirmer la remise à zéro","Zurücksetzen bestätigen","Conferma azzeramento","Wissen bevestigen","Confirmar a reposição","Potwierdź zerowanie"},
  {"Clear this session","Borrar esta sesión","Effacer cette session","Diese Sitzung löschen","Cancella questa sessione","Deze sessie wissen","Apagar esta sessão","Wyczyść tę sesję"}
 };
 return text[id][n57_language(&bmw.m)];
}
static void show_list(void)
{
 char text[PAGES+2][CICFW_ROW_MAX];const char *row[PAGES+2];unsigned i,n=0,page[PAGES],count=menu(page);
 {
  static const char *const look[]={"Carbone","Horizon","Nuit"};
  unsigned j,k,level=0;
  char title[64];
  n57_bmw_text(&bmw,"Vista grafica",title,sizeof title);
  for(j=0;j<screens.pages;j++)for(k=0;k<screens.page[j].count;k++){
   const N57Widget *w=&screens.page[j].widget[k];
   if(w->panel||w->badge)level=2;
   else if(!level&&w->style.active)level=1;
  }
  if(screens.pages||screens.lists||screens.alerts)
   snprintf(text[n++],CICFW_ROW_MAX,"%.34s | %s %08X",title,
   screens.theme.active?look[screens.theme.style]:level?"Studio":"Standard",screens.signature);
  else snprintf(text[n++],CICFW_ROW_MAX,"%.34s | --",title);
 }
 if(cfw_hmi_features() & CICFW_HOST_CAP_HMI_SCREEN){
  for(i=0;i<count;i++)n57_bmw_title(&bmw,page[i],text[n++],CICFW_ROW_MAX);
  strcpy(text[n++],perf_text(PERF_T_NAME));
 }
 for(i=0;i<n;i++)row[i]=text[i];
 cfw_hmi_rows(row,n);
}
static void show_page(int always)
{
 static N57BmwRow now[N57_BMW_ROWS];CicFwHmiRowV1 mark[N57_BMW_ROWS];const char *row[N57_BMW_ROWS];
 int form;unsigned i,n=n57_bmw_rows(&bmw,now,cfw_time_ms(),&form);
 if(!always && !memcmp(now,painted,sizeof now))return;
 memcpy(painted,now,sizeof now);
 for(i=0;i<n;i++){
  row[i]=mark[i].text=painted[i].text;mark[i].kind=painted[i].kind;mark[i].checked=painted[i].checked;
 }
 if(form)cfw_hmi_form(mark,n);else cfw_hmi_rows(row,n);
}
/* Options menu of the page (OPTION key). */
static void options(int log_changed)
{
 char text[3][CICFW_ROW_MAX];CicFwHmiOptionsV1 o;
 memset(&o,0,sizeof o);o.struct_size=sizeof o;
 n57_bmw_text(&bmw,"Reiniciar maximos de sesion",text[0],sizeof text[0]);
 n57_bmw_text(&bmw,"Exportar registros a USB",text[1],sizeof text[1]);
 n57_bmw_text(&bmw,"Registro CSV",text[2],sizeof text[2]);
 o.checked=log_changed?!bmw.m.logging:bmw.m.logging; /* the collector confirms later */
 o.entry[0]=text[0];o.entry[1]=text[1];o.check=text[2];
 cfw_hmi_options(&o);
}
static void open_page(unsigned page)
{
 char title[CICFW_ROW_MAX];CicFwHmiScreenV1 s;
 n57_bmw_open(&bmw,page);
 view=BMW;shown=1;read_engine();
 n57_bmw_title(&bmw,page,title,sizeof title);
 options(0);
 memset(&s,0,sizeof s);s.struct_size=sizeof s;s.title=title; /* no label: it would take one row of values */
 cfw_hmi_screen(&s);
 show_page(1);paint_ms=cfw_time_ms();
}
static void open_view(void)
{
 sw.kept=running && reading;sw.read=0;sw.asked=cfw_time_ms();if(!sw.asked)sw.asked=1;
 read_engine();
 cfw_hmi_fullscreen(1);
}
static void close_view(void)
{
 sw.closing=1;cfw_hmi_fullscreen(0);
}
static void open_graphic(void)
{
 N57Model *m=&bmw.m;
 listed=0;m->page=n57_first_page(m);m->selected=m->detail=m->moved=0;
 m->history_count=m->history_head=0;
 if(m->available)while(!(m->available>>m->selected&1u))m->selected++;
 open_view();
}
/* A list in letters that the font of BMW may lack. */
static void open_drawn(unsigned page)
{
 N57Model *m=&bmw.m;
 listed=m->page=page;m->selected=m->detail=m->moved=m->most=0;
 open_view();
}
/* ---- Performances. Native text rows, passive speed only. ---- */
#define PERF_PICK 4u
#define PERF_RESET (PERF_PICK+PERF_RANGES+1u)
#define PERF_ROWS (PERF_RESET+1u)
static void perf_peak_line(char *out,const char *label,double peak)
{
 if(!peak)snprintf(out,CICFW_ROW_MAX,"%s  --",label);
 else snprintf(out,CICFW_ROW_MAX,"%s  %.2f g   %.2f m/s2",label,peak/PERF_G,peak);
}
static void show_performance(int always)
{
 static char previous[PERF_ROWS][CICFW_ROW_MAX];
 char line[PERF_ROWS][CICFW_ROW_MAX];const char *rows[PERF_ROWS];
 unsigned i;PerfSession *p=&drive_perf;
 perf_expire(cfw_time_ms());
 memset(line,0,sizeof line);
 if(!p->count)strcpy(line[0],perf_text(PERF_T_NO_SPEED));
 else snprintf(line[0],CICFW_ROW_MAX,"%s   %.1f km/h",perf_text(PERF_T_SPEED),perf_back(0).speed);
 if(p->have_accel)snprintf(line[1],CICFW_ROW_MAX,"%s   %.2f g   %.2f m/s2",perf_text(PERF_T_ALONG),p->accel/PERF_G,p->accel);
 else snprintf(line[1],CICFW_ROW_MAX,"%s   -- g   -- m/s2",perf_text(PERF_T_ALONG));
 perf_peak_line(line[2],perf_text(PERF_T_ACCEL),p->positive);
 perf_peak_line(line[3],perf_text(PERF_T_BRAKE),p->negative);
 strcpy(line[PERF_PICK],p->show_best?perf_text(PERF_T_BEST):perf_text(PERF_T_LAST));
 for(i=0;i<PERF_RANGES;i++){
  const PerfScore *sc=&p->scores[i];
  const PerfResult *result=p->show_best?&sc->best:&sc->last;
  char *out=line[PERF_PICK+1u+i];
  unsigned from=perf_limits[i][0],to=perf_limits[i][1];
  if(sc->runs){
   double mean=((double)to-from)/(result->sec*3.6*PERF_G);
   snprintf(out,CICFW_ROW_MAX,"%u-%u   %.2f s   %.1f m   %.2f g%s",
            from,to,result->sec,result->metres,mean,result->step_ms>500u?" *":"");
  }else snprintf(out,CICFW_ROW_MAX,"%u-%u   --",from,to);
 }
 if(!p->count || perf_back(0).speed>0.0)strcpy(line[PERF_RESET],perf_text(PERF_T_STOPPED));
 else strcpy(line[PERF_RESET],p->confirm?perf_text(PERF_T_CONFIRM):perf_text(PERF_T_RESET));
 if(!always && !memcmp(line,previous,sizeof line))return;
 for(i=0;i<PERF_ROWS;i++)rows[i]=line[i];
 if(!cfw_hmi_rows(rows,PERF_ROWS))memcpy(previous,line,sizeof line);
}
static void open_performance(void)
{
 CicFwHmiOptionsV1 o;CicFwHmiScreenV1 s;
 perf_pause();view=PERFORMANCE;shown=1;
 memset(&o,0,sizeof o);o.struct_size=sizeof o;cfw_hmi_options(&o);
 memset(&s,0,sizeof s);s.struct_size=sizeof s;s.title=perf_text(PERF_T_NAME);
 cfw_hmi_screen(&s);
 show_performance(1);paint_ms=cfw_time_ms();
}
static void select_performance(unsigned row)
{
 PerfSession *p=&drive_perf;
 uint32_t now=cfw_time_ms();
 perf_expire(now);
 if(row==PERF_RESET && p->count && perf_back(0).speed==0){
  if(p->confirm){perf_reset();}
  else {p->confirm=1;p->confirm_ms=now;}
 }else{
  p->confirm=0;
  if(row==PERF_PICK)p->show_best=!p->show_best;
 }
 show_performance(0);
}

static void select_row(int row)
{
 if(row<0)return;
 touched=1;sw.back=0;
 if(view==PERFORMANCE){if(shown)select_performance((unsigned)row);return;}
 if(view==BMW){
  unsigned action;
  if(row>=(int)N57_BMW_ROWS)return;
  action=painted[row].action;
  if(action==N57_BMW_IMPORT)change_screens(N57_CMD_IMPORT,0);
  else if(action==N57_BMW_STOCK)change_screens(N57_CMD_STOCK,0);
  else if(action==N57_BMW_SET)change_screens(N57_CMD_SET,painted[row].arg);
  else if(n57_bmw_select(&bmw,action,painted[row].arg))save();
  if(action==N57_BMW_LOG)options(1);else if(action==N57_BMW_LANGUAGE)options(0);
  show_page(0);
 }else if(!row)open_graphic();
 else if(cfw_hmi_features() & CICFW_HOST_CAP_HMI_SCREEN){
  unsigned page[PAGES],count=menu(page);
  if((unsigned)row==count+1u)open_performance();
  else if((unsigned)row<=count){
   if(page[row-1]>=N57_USER_LIST && n57_list_drawn(&screens,page[row-1]-N57_USER_LIST))open_drawn(page[row-1]);
   else open_page(page[row-1]);
  }
 }
}
static void leave_front(void)
{
 if(view==PERFORMANCE || view==GRAPHIC)perf_pause();
 nav.pending=0;
 if(shown)closed_ms=cfw_time_ms();
 shown=0;
}
static void hmi(uint32_t id)
{
 unsigned action=id==CICFW_HMI_OPTION1?N57_BMW_RESET:id==CICFW_HMI_OPTION2?N57_BMW_EXPORT:
  id==CICFW_HMI_CHECK?N57_BMW_LOG:N57_BMW_NONE;
 if(id==CFW_HMI_LIST){
  if(view==BMW || view==PERFORMANCE){leave_front();view=LIST;}
  show_list();
  /* Back from another menu, Android Auto or the map: the view that was in front, on its page, without a press in the list. */
  if(sw.back && (uint32_t)(cfw_time_ms()-sw.left)>=AWAY_MS)open_view();
  sw.back=0;
 }else if(id==CFW_HMI_HIDDEN){if(view==BMW || view==PERFORMANCE)leave_front();}
 else if(id==CFW_HMI_SHOWN){
  if(view==BMW){shown=1;read_engine();show_page(1);}
  else if(view==PERFORMANCE){shown=1;show_performance(1);}
 }else if(action && view==BMW){
  n57_bmw_select(&bmw,action,0);
  if(action==N57_BMW_LOG)options(1);
  show_page(0);
 }
}

/* ---- graphic view ---- */

static void drawn(lv_disp_drv_t *d,uint32_t ms,uint32_t px)
{
 (void)d;(void)ms; /* the clock of LVGL stands still while it draws */
 if(nav.pending){
  uint32_t delta=cfw_time_ms()-nav.key;
  nav.pending=0;nav.n++;nav.ms+=delta;if(delta>nav.peak)nav.peak=delta;
 }
 perf.frames++;perf.drew=1;perf.kpx+=px/1000u;perf.render+=cfw_time_ms()-perf.ready;
}
static int open_screen(CicFwUi *unused,int width,int height)
{
 lv_disp_t *d=lv_disp_get_default();
 (void)unused;
 if(width<640 || height<400 || !d)return -1;
 d->driver->monitor_cb=drawn;
 if(d->refr_timer)lv_timer_set_period(d->refr_timer,FRAME_MS);
 return n57_ui_init(&ui,width,height);
}
static void visible(int on)
{
 uint32_t now=cfw_time_ms();
 if(on){
  if(!sw.asked){sw.kept=running && reading;sw.read=0;}
  sw.open=now;sw.frames=sw.told=sw.back=sw.closing=sw.ready=sw.wait=0;
  view=GRAPHIC;shown=1;read_engine();if(listed)bmw.m.page=listed;
  memset(&perf,0,sizeof perf);perf.since=now;frame_ms=now-FRAME_MS;
 }else {
  if(view==GRAPHIC && shown){
   sw.back=!sw.closing && (uint32_t)(now-sw.open)>=SEEN_MS;sw.left=now;sw.asked=0;
   cfw_log("switch: %s after %lu ms",sw.closing?"closed":"covered",(unsigned long)(now-sw.open));
  }
  sw.closing=0;leave_front();view=LIST;
 }
}
/* What the collector has sent. */
static void hear(void)
{
 char packet[N57_WIRE_MAX];int n;
 while((n=n57_link_recv(N57_TO_VIEW,packet))>0)if(!s2_accept(&bmw.m,packet)){n57_client_packet(&bmw.m,&bmw.client,packet,(size_t)n);sw.heard=cfw_time_ms();
  if(!sw.read && n57_wire_is_value(packet) && packet[6]!='X')sw.read=sw.heard-(sw.asked?sw.asked:sw.open)+1u;
 }
}
/* The values of the page that are there, one bit each. */
static N57Mask values(uint32_t now)
{
 unsigned i;N57Mask need=n57_needed(&bmw.m)&bmw.m.available,have=0;
 for(i=0;i<N57_SIGNALS;i++)if(need>>i&1u && n57_valid(&bmw.m,i,now))have|=N57_BIT(i);
 return have;
}
/* The first picture takes CFW two seconds or more, and the next one comes 0.3 s later. A short wait puts the values in the first one, if they are near. */
static uint32_t first_values(uint32_t now)
{
 uint32_t start=now;N57Mask need=n57_needed(&bmw.m)&bmw.m.available,have=values(now);
 if(!reading || !running || now-sw.left>=WARM_MS)return now;
 while(have!=need && now-start<FIRST_MS && (!have || now-sw.heard<QUIET_MS)){cfw_sleep_ms(10);hear();now=cfw_time_ms();have=values(now);}
 sw.wait=now-start;return now;
}
/* How long the graphic view took to come back, for the log. CFW opens the screen between asked and open. A picture counts when it has been sent;
 * the values are there with the first one that shows any of the ECU. */
static void switched(uint32_t now,uint32_t elapsed)
{
 uint32_t end;
 if(sw.told || !sw.frames)return;
 end=sw.at+took(elapsed)-sw.open;
 if(sw.frames==1)sw.picture=end;
 if(!sw.ready && (uint32_t)(now-sw.open)<10000u)return;
 sw.told=1;
 cfw_log("switch: away=%lu s cfw_ms=%lu picture_ms=%lu value_ms=%ld read_ms=%d wait_ms=%u engine=%s",sw.left?(unsigned long)((sw.open-sw.left)/1000u):0ul,
         sw.asked?(unsigned long)(sw.open-sw.asked):0ul,(unsigned long)sw.picture,sw.ready?(long)end:-1l,(int)sw.read-1,sw.wait,sw.kept?"kept":"new");
}
static int key(const CicFwKeyEventV1 *k)
{
 N57Model *m=&bmw.m;unsigned bank=m->secondary,cv=m->units_cv,layout=m->layout,night=m->night,eco=m->eco,lead=m->lead,tongue=m->tongue;
 unsigned favorites[3];double limits[3];int command;
 unsigned old=m->page,oldpanel=s2_current(m);
 if(k->pressed)touched=1;
 if(k->pressed && k->key==CICFW_KEY_PUSH && oldpanel==6){
  /* The 0.12 app API cannot launch an independent BMW plugin. Return
   * to the BMW list, leaving the collector and session lifecycle intact. */
  close_view();return 1;
 }
 if(k->pressed && k->key==CICFW_KEY_PUSH && oldpanel==5){
  m->fast=!m->fast;frame_ms=cfw_time_ms()-FRAME_MS;return 1;
 }
 memcpy(favorites,m->favorites,sizeof favorites);memcpy(limits,m->limits,sizeof limits);
 if(k->pressed && oldpanel==6 && (k->key==CICFW_KEY_UP||k->key==CICFW_KEY_DOWN)){
  unsigned j,target=k->key==CICFW_KEY_UP?1:5;
  for(j=0;j<m->screens->pages;j++)if(m->screens->page[j].panel==target){
   m->page=N57_PAGES+j;m->detail=m->moved=0;break;
  }
  command=N57_CMD_NONE;
 }else command=n57_key(m,k->key,k->steps,k->pressed);
 if(bank!=m->secondary){n57_client_bank(m);memset(&m->drive,0,sizeof m->drive);}
 if(k->pressed && command!=N57_CMD_EXIT){
  uint32_t now=cfw_time_ms();
  frame_ms=now-FRAME_MS; /* do not add a second frame gate after a key */
  if(old!=m->page){
   if(nav.pending)nav.merged++;
   nav.pending=1;nav.key=now;
  }
 }
 if(command==N57_CMD_EXIT)close_view();
 else if(command==N57_CMD_IMPORT || command==N57_CMD_STOCK || command==N57_CMD_SET)change_screens(command,(m->set+1u)%N57_SETS);
 else if(command!=N57_CMD_NONE)n57_client_command(m,&bmw.client,command);
 if(cv!=m->units_cv || night!=m->night || eco!=m->eco || lead!=m->lead || tongue!=m->tongue || layout!=m->layout || memcmp(favorites,m->favorites,sizeof favorites) ||
    memcmp(limits,m->limits,sizeof limits))save();
 return 1;
}
static void draw(uint32_t now,uint32_t elapsed)
{
 static unsigned baked,pace=FRAME_MS;
 uint32_t span=now-perf.since;
 if(perf.drew && baked)perf.drew=baked=0;
 if(perf.drew){unsigned ms=took(elapsed);perf.ms+=ms;if(ms>perf.most)perf.most=ms;perf.drew=0;}
 switched(now,elapsed);
 sw.at=now;if(!sw.frames)now=first_values(now);
 sw.frames++;n57_tick(&bmw.m,now);
 if(s2_current(&bmw.m)==5)s2_results(&bmw.m,now);
 if(nav.pending){
  lv_disp_t *d=lv_disp_get_default();
  if(lv_timer_ready && d && d->refr_timer)lv_timer_ready(d->refr_timer);
  if(ui.page==bmw.m.page){nav.pending=0;nav.merged++;}
 }
 if((uint32_t)(now-frame_ms)>=(bmw.m.eco && pace<ECO_MS?ECO_MS:pace)){
  static unsigned slow;unsigned painted=ui.painted,ms;
  n57_ui_update(&ui,&bmw.m,now);if(!sw.ready)sw.ready=values(now)!=0;
  frame_ms=bmw.m.eco && (uint32_t)(now-frame_ms)<2u*ECO_MS?frame_ms+ECO_MS:now;
  ms=(unsigned)(cfw_time_ms()-now);if(ms>slow)slow=ms;
  perf.update+=ms;
  /* slowest: the longest step since the previous page was ready */
  if(painted!=ui.painted){cfw_log("theme: page=%u painted=%u slowest=%u kB=%u",bmw.m.page,ui.painted,slow,ui.painted_kb);slow=0;}
  /* Drawn now and not when the timer of LVGL comes round, up to a turn later. Nothing changed: nothing is drawn. */
  {lv_disp_t *d=lv_disp_get_default();if(lv_timer_ready && d && d->refr_timer)lv_timer_ready(d->refr_timer);}
  baked=ms>=25u; /* painting a decoration says nothing about how fast the needles are drawn */
 }
 if(span>=5000u){
  unsigned mean=perf.frames?perf.ms/perf.frames:0,ease=ui.ease;
  if(nav.n){
   cfw_log("nav: changes=%u key_to_draw_ms=%u max=%u merged=%u",nav.n,nav.ms/nav.n,nav.peak,nav.merged);
   nav.n=nav.ms=nav.peak=nav.merged=0;
  }
  n57_ui_fps(&ui,perf.frames*10000u/span);
  /* Gliding needles repaint the gauges every frame: drop them while frames are slow. */
  if(perf.frames>10u)pace=mean<=FAST_DRAW_MS?FAST_MS:FRAME_MS;
  if(mean>EASE_OFF_MS)ui.ease=0;else if(mean<EASE_ON_MS)ui.ease=1;
  cfw_log("perf: page=%u fps=%u.%u draw=%u update=%u render=%u max=%u kpx=%u easing=%u",bmw.m.page,perf.frames*1000u/span,perf.frames*10000u/span%10u,
          mean,perf.frames?perf.update/perf.frames:0,perf.frames?perf.render/perf.frames:0,perf.most,perf.frames?perf.kpx/perf.frames:0,ui.ease);
  if(ease!=ui.ease)cfw_log("perf: needle easing %s",ui.ease?"on":"off");
  memset(&perf,0,sizeof perf);perf.since=now;
 }
 perf.ready=cfw_time_ms();
}

/* ---- app ---- */

static int start(void)
{
 unsigned line=0;int rc=n57_screens_load(&screens,&line);
 if(rc>0)cfw_log("screens: line %u, %s",line,n57_screens_error(rc));
 view=LIST;shown=0;memset(&sw,0,sizeof sw);perf_reset();memset(&nav,0,sizeof nav);
 bmw.m.set=n57_screens_set(&bmw.m.imported);bmw.m.screens=&screens;n57_bmw_reset(&bmw);
 n57_settings_load(&bmw.m); /* the language of the list; begin() reads them again */
 show_list();
 return 0;
}
static void stop(void){stop_reading();}
static void tick(uint32_t elapsed)
{
 uint32_t now=cfw_time_ms();
 if(reading && running){
  hear();
  ask(now);
  if(((!shown && !coming()) || (view==PERFORMANCE && !bmw.m.logging)) && (uint32_t)(now-closed_ms)>=keep_ms())stop_reading();
 }
 if(view==GRAPHIC && shown)draw(now,elapsed);
 else if(view==PERFORMANCE && shown && (uint32_t)(now-paint_ms)>=PAINT_MS){show_performance(0);paint_ms=now;}
 else if(view==BMW && shown && (uint32_t)(now-paint_ms)>=PAINT_MS){show_page(0);paint_ms=now;}
}
/* Position for CSV only. The optional performance page consumes speed events locally. */
static void data(uint32_t id,const uint8_t *bytes,unsigned size)
{
 static int told;char packet[N57_WIRE_MAX],raw[36]="";int32_t lat,lon;double speed;unsigned i;
 if(id==230u){
  if(n57_place_position(bytes,size,&lat,&lon))return; /* also right after the start of the CIC */
  snprintf(packet,sizeof packet,"N57/1 POS %ld %ld",(long)lat,(long)lon);
 }else if(id==231u){
  int bad=n57_place_speed(bytes,size,&speed);
  if(!told && size>=4u){ /* to compare with the car */
   told=1;for(i=0;i<size && i<16u;i++)sprintf(raw+i*2,"%02X",bytes[i]);
   cfw_log("speed: %u bytes %s %s",size,raw,bad?"unknown":"ok");
  }
  if(shown && (view==PERFORMANCE || view==GRAPHIC)){ /* on any page: the run is there when the timing page is opened */
   if(bad)perf_pause();else perf_feed(cfw_time_ms(),speed);
  }
  if(bad)return;
  snprintf(packet,sizeof packet,"N57/1 SPEED %.5g",speed);
 }else return;
 if(running && bmw.m.logging)n57_link_send(N57_TO_COLLECTOR,packet);
}
static void language(uint32_t id)
{
 static uint32_t told;
 bmw.m.cic=n57_cic_language(id);
 if(id!=told){told=id;cfw_log("CIC language: %lu",(unsigned long)id);}
 if(view==PERFORMANCE){if(shown)show_performance(1);}
 else if(view==BMW)show_page(1);else show_list();
}
static const CfwApp app={
 .abi=CFW_APP_ABI,.struct_size=sizeof(CfwApp),.flags=CFW_APP_OWN_UI,.contract=CICFW_UI_CONTRACT,
 .data_mask=CICFW_DATA_LOCATION|CICFW_DATA_SPEED,.data=data,
 .start=start,.stop=stop,.open=open_screen,.visible=visible,.key=key,.tick=tick,
 .select=select_row,.hmi=hmi,.language=language,
};
const CfwApp *cfw_app_query(void){return &app;}
