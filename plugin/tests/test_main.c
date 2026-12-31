/* The app as CFW runs it: menu, BMW pages, graphic view and engine session, with a fake collector and screen. */
#include "n57/link.h"
#include "n57/ui.h"
#include <cicfw/app.h>
#include <assert.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
static uint32_t now=1000;
uint32_t cfw_time_ms(void){return now;}
void cfw_lock(void){}
void cfw_unlock(void){}
static char told[200];static unsigned answer; /* the last "switch:" line; ms until the fake collector sends a value */
void cfw_log(const char *f,...){va_list v;if(strncmp(f,"switch: away",12))return;va_start(v,f);vsnprintf(told,sizeof told,f,v);va_end(v);}
static void value(uint32_t stamp);
void cfw_sleep_ms(uint32_t ms){now+=ms;if(answer){answer=answer>ms?answer-ms:0;if(!answer)value(now);}}
static CfwJobFn work,done;static unsigned jobs;
int cfw_job(CfwJobFn w,CfwJobFn d,void *a){(void)a;work=w;done=d;++jobs;return 0;}
int cfw_job_cancelled(void){return 0;}
void n57_collect(void *a){(void)a;}
static char settings[256];static unsigned saves;
static char file[2][512],other[2][512],usual[2][512],choice; /* screens.txt, screens-2.txt, screens-default.txt: in the CIC, on the USB drive; screens-set.txt */
static const char *const packed="LIVESCREENS 1\npage \"Second\"\nnumber oil 0 0 2 2\nlist \"Amber\"\nvalue oil\n";static int second; /* the other file of the app */
static char *screens_file(int w,const char *n){assert(w==CFW_DATA || w==CFW_USB);return !strcmp(n,"screens.txt")?file[w==CFW_USB]:!strcmp(n,"screens-2.txt")?other[w==CFW_USB]:!strcmp(n,"screens-default.txt")?usual[w==CFW_USB]:NULL;}
/* No screens file comes with this app: see test_profile_storage.c for the one that does. */
long cfw_file_size(int w,const char *n){const char *f=screens_file(w,n);return f && *f?(long)strlen(f):-1;}
long cfw_file_read(int w,const char *n,uint32_t o,void *b,uint32_t s)
{
 if(w==CFW_ASSET && !strcmp(n,"screens-2.txt")){if(!second)return -1;strcpy(b,packed);return (long)strlen(packed);}
 if(w==CFW_ASSET)return -1;
 if(!strcmp(n,"screens-set.txt")){assert(w==CFW_DATA && s==1);if(!choice)return -1;*(char *)b=choice;return 1;}
 if(screens_file(w,n)){const char *f=screens_file(w,n);assert(!o && s==32768u);if(!*f)return -1;strcpy(b,f);return (long)strlen(f);}
 if(!settings[0])return -1;
 strncpy(b,settings,s);return (long)strlen(settings);}
int cfw_file_write(int w,const char *n,const void *b,uint32_t s)
{
 assert(w==CFW_DATA);
 if(!strcmp(n,"screens-set.txt")){assert(s==1);choice=*(const char *)b;return 0;}
 if(screens_file(w,n)){char *f=screens_file(w,n);memcpy(f,b,s);f[s]=0;return 0;}
 assert(!strcmp(n,"settings.ini"));memcpy(settings,b,s);settings[s]=0;++saves;return 0;}
int cfw_file_append(int w,const char *n,const void *b,uint32_t s){(void)w;(void)n;(void)b;(void)s;return -1;}
int cfw_file_remove(int w,const char *n){char *f=screens_file(w,n);assert(w==CFW_DATA && f);*f=0;return 0;}
static char row[32][64],title[64];static unsigned rows,sent,marked,screens,sets,checked;static int full=-1;
static uint32_t features;
uint32_t cfw_hmi_features(void){return features;}
int cfw_hmi_rows(const char *const *r,unsigned n){unsigned i;++sent;rows=n;marked=0;for(i=0;i<n;i++)strcpy(row[i],r[i]);return 0;}
int cfw_hmi_form(const CicFwHmiRowV1 *r,unsigned n){unsigned i;++sent;rows=n;marked=1;for(i=0;i<n;i++)strcpy(row[i],r[i].text);return 0;}
int cfw_hmi_screen(const CicFwHmiScreenV1 *s){++screens;strcpy(title,s->title);return 0;}
int cfw_hmi_options(const CicFwHmiOptionsV1 *o){++sets;checked=o->checked;return 0;}
int cfw_hmi_fullscreen(int on){full=on;return 0;}
/* the graphic view is tested in test_ui.c */
static lv_disp_drv_t driver;static lv_disp_t display={.driver=&driver};static unsigned drawn;static N57Model seen;
lv_disp_t *lv_disp_get_default(void){return &display;}
void lv_timer_ready(lv_timer_t *t){(void)t;}
void lv_timer_set_period(lv_timer_t *t,uint32_t p){(void)t;(void)p;}
int n57_ui_init(N57Ui *u,int w,int h){(void)w;(void)h;u->ease=1;return 0;}
void n57_ui_update(N57Ui *u,const N57Model *m,uint32_t t){(void)u;(void)t;++drawn;seen=*m;}
void n57_ui_fps(N57Ui *u,unsigned t){(void)u;(void)t;}

static const CfwApp *a;static char asked[N57_WIRE_MAX];
static void value(uint32_t stamp){char p[N57_WIRE_MAX];snprintf(p,sizeof p,"N57/1 S 0 2500 %lu 1",(unsigned long)stamp);n57_link_send(N57_TO_VIEW,p);}
static void run(unsigned ms)
{
 char p[N57_WIRE_MAX];
 while(ms>=20){now+=20;ms-=20;a->tick(20);while(n57_link_recv(N57_TO_COLLECTOR,p))strcpy(asked,p);}
}
static void end_job(void){assert(!n57_collect_wanted());done(0);}
/* The row, also when the code of a screens file follows it. */
static int at(const char *t){size_t n=strlen(t);unsigned i;for(i=0;i<rows;i++)if(!strncmp(row[i],t,n) && (!row[i][n] || (!strncmp(row[i]+n," | ",3) && strlen(row[i]+n)==11)))return (int)i;return -1;}
/* The code of the file of Screen 1. */
static unsigned n57_code(void){static N57Screens p;unsigned line;assert(!n57_screens_parse(file[0],strlen(file[0]),&p,&line));return p.signature;}
static int press(unsigned k){CicFwKeyEventV1 e;e.struct_size=sizeof e;e.key=k;e.steps=1;e.pressed=1;return a->key(&e);}
/* Feed CFW-style UTF-16 reports through the existing speed decoder. */
static void report_speed(unsigned v)
{
 unsigned i;char s[8];unsigned char b[20]={0,9};
 assert(v<=999);
 snprintf(s,sizeof s,"%u",v);
 for(i=0;s[i];i++)b[3+2*i]=(unsigned char)s[i];
 a->data(231,b,4+2*i);
}
static void test_performance(void)
{
 unsigned i,old_jobs=jobs,old_saves=saves,n;
 static const unsigned char invalid[]={0,9,0,'X',0,0,0,0};
 a->language(2);assert(!a->start() && at("Performance")==5);
 a->select(5);assert(!strcmp(title,"Performance") && !strcmp(row[0],"CIC speed unavailable") && !strcmp(row[13],"Reset only when stopped"));
 a->language(4);assert(!strcmp(row[3],"Pico frenada  --"));a->hmi(CFW_HMI_LIST);assert(at("Prestaciones")==5);
 a->language(6);assert(!strcmp(row[0],"Lancer CIC Studio") && !strcmp(row[1],"Conduite") && !strcmp(row[3],"FAP / Essence") &&
  !strcmp(row[4],"R\xc3\xa9glages") && at("Performances")==5);
 a->select(at("Performances"));
 assert(!strcmp(title,"Performances") && rows==14 && !n57_collect_wanted());
 assert(at("Vitesse CIC indisponible")==0);
 report_speed(0);
 for(i=1;i<=20;i++){run(500);report_speed(i*10);}
 for(i=1;i<=16;i++){run(500);report_speed(200-i*12u-i/2u);}
 run(500);
 assert(at("Vitesse CIC   0.0 km/h")==0);
 assert(strstr(row[2],"0.57 g") && strstr(row[3],"-0.74 g"));
 assert(strstr(row[5],"0-100   5.00 s   69.4 m   0.57 g"));
 assert(strstr(row[6],"100-200   5.00 s"));
 assert(strstr(row[7],"80-120   2.00 s"));
 assert(strstr(row[8],"0-200   10.00 s"));
 assert(strstr(row[9],"100-0   4.00 s") && strstr(row[9],"-0.71 g"));
 assert(strstr(row[10],"200-100   4.00 s"));
 assert(strstr(row[11],"80-0   3.") && strstr(row[12],"130-0   5."));
 a->select(13);assert(at("Confirmer la remise \xc3\xa0 z\xc3\xa9ro")==13);
 run(500);report_speed(20);run(500);a->select(13);assert(strstr(row[5],"5.00 s"));
 run(500);report_speed(100);
 for(i=1;i<=5;i++){run(1000);report_speed(100-20*i);}
 run(500);
 assert(strstr(row[9],"5.00 s") && strstr(row[9]," *"));
 a->select(4);assert(strstr(row[9],"4.00 s"));a->select(4);
 assert(strstr(row[9],"5.00 s"));
 n=sent;run(500);assert(sent==n);
 run(3500);assert(at("Vitesse CIC   0.0 km/h")==0 && strstr(row[9],"5.00 s")); /* it may be sent only when it changes */
 report_speed(0);run(500);a->select(13);a->select(13);
 assert(at("100-0   --")==9 && at("Pic freinage  --")==3);
 run(1000);report_speed(60);a->data(231,invalid,sizeof invalid);run(500);
 assert(at("Vitesse CIC indisponible")==0);
 report_speed(110);run(500);
 assert(at("0-100   --")==5);
 report_speed(65);a->hmi(CFW_HMI_HIDDEN);report_speed(0);run(500);
 a->hmi(CFW_HMI_SHOWN);assert(at("Vitesse CIC indisponible")==0);
 report_speed(0);run(500);assert(at("100-0   --")==9);
 report_speed(40);run(500);a->hmi(CFW_HMI_LIST);report_speed(110);
 a->select(at("Performances"));report_speed(110);run(500);
 assert(at("0-100   --")==5);
 a->language(4);assert(!strcmp(title,"Performances") && rows==14); /* the title is sent when the page opens */
 a->hmi(CFW_HMI_LIST);assert(rows==6 && at("Prestaciones")==5);a->language(2);
 assert(jobs==old_jobs && saves==old_saves && !n57_collect_wanted());
 a->stop();
 puts("Performances: simulated CFW events, all rows, last/best, reset, invalid data and visibility OK");
}

static void test_s2_cockpit(void)
{
 unsigned long long mask;unsigned page,bank;
 strcpy(file[0],"LIVESCREENS 1\npage \"Sport\"\ntext \"Sport\" 4 1 4 5\n#L2V 01\n"
  "page \"xDrive\"\ntext \"Etat\" 4 1 4 5\n#L2V 02\n"
  "page \"Chronos\"\ntext \"Chronos\" 4 1 4 5\n#L2V 05\n"
  "page \"Acces\"\ntext \"Acces\" 4 1 4 5\n#L2V 06\n");
 assert(!a->start());assert(!strcmp(row[0],"Start CIC Studio"));
 a->select(0);a->visible(1);n57_link_send(N57_TO_VIEW,"N57/1 CAP fffff 0 DDE / Test");
 run(80);assert(seen.page==N57_PAGES);
 asked[0]=0;press(12);run(20);
 assert(seen.page==N57_PAGES+1&&sscanf(asked,"N57/1 PAGE %u %llx %u",&page,&mask,&bank)==3);
 assert((mask&(1ULL<<62))&&page==N57_ENGINE&&!bank);
 n57_link_send(N57_TO_VIEW,"N57/1 DRV 1 988704 0 1 0 0 5 0 0");run(40);
 assert(seen.drive.mask==1&&seen.drive.mode);
 /* X is the message of a lost sample. S2 used the letter for the xDrive panel, and the old value stayed. */
 {char p[80];snprintf(p,sizeof p,"N57/1 S %u 31 %lu 1",N57_SOOT,(unsigned long)now);n57_link_send(N57_TO_VIEW,p);}
 run(40);assert(n57_valid(&seen,N57_SOOT,now));
 n57_link_send(N57_TO_VIEW,"N57/1 X 15");run(40);
 assert(N57_SOOT==15&&!n57_valid(&seen,N57_SOOT,now)&&seen.drive.mask==1);
 asked[0]=0;press(12);run(20);
 assert(seen.page==N57_PAGES+2&&sscanf(asked,"N57/1 PAGE %u %llx %u",&page,&mask,&bank)==3);
 assert(!(mask&(1ULL<<62)));
 press(8);run(40);assert(seen.fast==1&&!seen.detail);
 press(12);run(40);assert(seen.page==N57_PAGES+3);
 press(10);run(40);assert(seen.page==N57_PAGES+2);
 press(12);run(40);press(9);run(40);assert(seen.page==N57_PAGES);
 press(11);press(11);run(40);assert(seen.page==N57_PAGES+3);
 press(8);assert(full==0);a->visible(0);a->hmi(CFW_HMI_LIST);a->stop();end_job();file[0][0]=0;
 puts("S2: app/file markers, immediate mask updates, page-scoped xDrive, chronos and shortcuts OK");
}

/* Android Auto, the map or a menu of BMW take the screen and give it back. */
static void test_switch(void)
{
 unsigned n;
 strcpy(file[0],"LIVESCREENS 1\npage \"One\"\nnumber oil 0 0 2 2\npage \"Two\"\nnumber rpm 0 0 2 2\n");
 assert(!a->start());full=-1;a->select(0);assert(full==1);a->visible(1);
 n57_link_send(N57_TO_VIEW,"N57/1 CAP fffff 0 DDE / Test");n57_link_send(N57_TO_VIEW,"N57/1 T ECU identificada / valores de solo lectura");
 run(3000);press(12);run(40);assert(seen.page==N57_PAGES+1);
 /* Away for five minutes: the same session, and the view opens by itself on the page it had. */
 n=jobs;full=-1;a->visible(0);run(300000);assert(n57_collect_wanted() && !strcmp(asked,"N57/1 PAGE 4 0 0"));
 a->hmi(CFW_HMI_LIST);assert(full==1);a->visible(1);run(3000);assert(jobs==n && seen.page==N57_PAGES+1 && seen.available && !strcmp(seen.identity,"DDE / Test"));
 /* The values are read while CFW still opens the screen, and the first picture has them. */
 a->visible(0);run(30000);assert(!strcmp(asked,"N57/1 PAGE 4 0 0"));a->hmi(CFW_HMI_LIST);run(400);
 assert(strcmp(asked,"N57/1 PAGE 4 0 0") && !strncmp(asked,"N57/1 PAGE ",11));value(now);run(800);
 n=drawn;a->visible(1);now+=20;a->tick(20);assert(drawn==n+1 && n57_valid(&seen,N57_RPM,now));
 now+=1500;a->tick(1500);assert(strstr(told,"cfw_ms=1200 picture_ms=1220 value_ms=1220 read_ms=420 wait_ms=0 engine=kept"));
 /* A camera was in front: nobody asked before, so the first picture waits for them, and not for ever. */
 run(3000);a->visible(0);run(10000);a->visible(1);answer=40;n=now;a->tick(20);assert(now-n==100 && n57_valid(&seen,N57_RPM,now));
 now+=800;a->tick(900);assert(strstr(told,"cfw_ms=0 picture_ms=600 value_ms=600 read_ms=40 wait_ms=100"));
 run(3000);a->visible(0);run(10000);a->visible(1);n=now;a->tick(20);assert(now-n==300 && !n57_valid(&seen,N57_RPM,now));
 value(now);run(100);assert(n57_valid(&seen,N57_RPM,now) && strstr(told,"wait_ms=300"));
 /* Longer away: CFW has given the session of the car back, and no wait is short enough. */
 run(3000);a->visible(0);run(15000);a->visible(1);n=now;a->tick(20);assert(now==n);value(now);run(100);assert(strstr(told,"wait_ms=0"));
 /* CFW did not open the screen: nothing is read for it any more. */
 run(3000);a->visible(0);run(3000);a->hmi(CFW_HMI_LIST);run(5000);assert(strcmp(asked,"N57/1 PAGE 4 0 0"));run(1500);assert(!strcmp(asked,"N57/1 PAGE 4 0 0"));
 a->visible(1);run(3000);
 /* Closed with BACK: the list stays, also the next time it is shown. */
 full=-1;press(2);assert(full==0);a->visible(0);run(3000);a->hmi(CFW_HMI_LIST);assert(full==0);run(3000);a->hmi(CFW_HMI_LIST);assert(full==0);
 /* The list comes as part of leaving, or the view had only just come: it does not pull the user back. */
 a->select(0);a->visible(1);run(3000);full=-1;a->visible(0);run(400);a->hmi(CFW_HMI_LIST);run(5000);a->hmi(CFW_HMI_LIST);assert(full==-1);
 a->select(0);a->visible(1);run(600);full=-1;a->visible(0);run(5000);a->hmi(CFW_HMI_LIST);assert(full==-1);
 /* Something else was chosen in the meantime. */
 a->select(0);a->visible(1);run(3000);a->visible(0);run(3000);a->select(1);full=-1;a->hmi(CFW_HMI_LIST);assert(full==-1);
 /* The ECU stopped answering: nobody goes on asking for it in the background. */
 a->select(0);a->visible(1);n57_link_send(N57_TO_VIEW,"N57/1 T Conexion ECU perdida / reintentando identificacion");run(3000);
 a->visible(0);run(20100);assert(!n57_collect_wanted());end_job();
 a->stop();file[0][0]=0;
 puts("switch: session held, view reopened on its page, never after BACK, silent ECU let go OK");
}

int main(void)
{
 unsigned n;
 a=cfw_app_query();assert(!a->start());
 assert(rows==1 && !strcmp(row[0],"Start CIC Studio"));
 features=CICFW_HOST_CAP_HMI_SCREEN;a->language(4);
 assert(rows==6 && !strcmp(row[0],"Iniciar CIC Studio"));
 a->language(2);assert(!strcmp(row[1],"Driving") && !strcmp(row[3],"DPF / Petrol") && !strcmp(row[4],"Settings"));
 a->select(6);a->select(-1);assert(!screens && !jobs); /* nothing is asked before a view opens */
 /* A page starts the engine session and follows its values. */
 a->select(1);assert(screens==1 && !strcmp(title,"Driving") && jobs==1 && n57_collect_wanted());
 assert(!strcmp(row[0],"Identifying ECU"));
 run(40);assert(!strncmp(asked,"N57/1 PAGE 0 ",13));
 n57_link_send(N57_TO_VIEW,"N57/1 CAP fffff 0 DDE / test");
 n57_link_send(N57_TO_VIEW,"N57/1 T ECU identificada / valores de solo lectura");
 {char p[80];snprintf(p,sizeof p,"N57/1 P 1500 200 %lu 1",(unsigned long)now);n57_link_send(N57_TO_VIEW,p);}
 run(600);assert(!strcmp(row[0],"RPM: 1500 rpm"));
 n=sent;run(600);assert(sent==n); /* rows go out only when they change */
 /* Covered (camera): nothing is read. Uncovered: the same page and session. */
 a->hmi(CFW_HMI_HIDDEN);run(320);assert(!strcmp(asked,"N57/1 PAGE 4 0 0"));
 a->hmi(CFW_HMI_SHOWN);run(320);assert(!strncmp(asked,"N57/1 PAGE 0 ",13) && strcmp(asked+13,"0 0") && jobs==1);
 /* Back to the list, another page within 20 s: still the same session. */
 a->hmi(CFW_HMI_LIST);assert(!strcmp(row[0],"Start CIC Studio") && rows==6);
 run(10000);a->select(4);assert(!strcmp(title,"Settings") && marked && jobs==1 && sets==2);
 n=saves;a->select(2);assert(saves==n+1 && strstr(settings,"units_cv 0"));
 /* The language of the CIC, or another one: at once, in the menu too, and kept for the next start. */
 a->select(0);assert(rows==9 && !strcmp(row[0],"Automatic: CIC language") && !strcmp(row[4],"Deutsch"));
 n=sets;a->select(4);assert(!strcmp(row[0],"Sprache: Deutsch") && strstr(settings,"language de") && sets==n+1);
 a->language(6);assert(!strcmp(row[0],"Sprache: Deutsch"));a->hmi(CFW_HMI_LIST);assert(!strcmp(row[1],"Fahren") && at("Fahrleistungen")==5);
 a->select(4);assert(!strcmp(title,"Einstellungen"));a->select(0);a->select(0);assert(!strcmp(row[0],"Langue: automatique (Fran\xc3\xa7""ais)") && !strstr(settings,"language"));
 a->language(2);assert(!strcmp(row[0],"Language: automatic (English)"));sets=2;
 a->hmi(CICFW_HMI_CHECK);assert(sets==3 && checked);run(40);assert(strstr(asked,"LOG 1") || strstr(asked,"PAGE"));
 a->hmi(CFW_HMI_LIST);run(20100);assert(n57_collect_wanted());run(580000);assert(!n57_collect_wanted());
 /* Asked for again before the collector has ended: it starts over with the settings kept. */
 a->select(2);assert(!strcmp(title,"Engine") || !strcmp(title,"Motor"));assert(jobs==1 && n57_collect_wanted());
 n57_collect_run(0);end_job();assert(jobs==2 && n57_collect_wanted());
 a->hmi(CFW_HMI_LIST);
 /* Graphic view on the same session. */
 a->select(0);assert(full==1);assert(!a->open(0,1280,480));a->visible(1);
 run(100);assert(drawn && !strncmp(asked,"N57/1 PAGE 0 ",13) && jobs==2 && !seen.units_cv);
 assert(press(8)==1 && full==1);press(2);assert(full==1);press(2);assert(full==0); /* detail, then out */
 a->visible(0);a->hmi(CFW_HMI_LIST);n=drawn;run(20100);assert(drawn==n && !n57_collect_wanted()); /* no ECU identified in this session */
 end_job();assert(jobs==2);
 a->select(0);a->visible(1);assert(jobs==3);a->visible(0);a->hmi(CFW_HMI_LIST);
 /* Screens of the user. */
 n57_link_send(N57_TO_VIEW,"N57/1 CAP fffff 0 DDE / test");n57_link_send(N57_TO_VIEW,"N57/1 LOGSTATE 1 0");run(40);
 a->select(4);assert(!strcmp(title,"Settings"));
 {
  static const char *none="   no CFW_DATA/cic-studio-s2/screens.txt",*in="Import screens from USB",*out="Back to the standard screens";
  assert(at(in)>=0 && at(out)<0);a->select(at(in));assert(at(none)==at(in)+1);
  strcpy(file[1],"LIVESCREENS 1\npage \"Track\"\nnumber speed 0 0 2 1\n");
  a->select(at(in));assert(at("   line 3, unknown value")>=0 && !file[0][0] && at(out)<0);
  strcpy(file[1],"LIVESCREENS 1\nalert oil 120\npage \"Track\"\ngauge rpm 0 0 4 5\nnumber coolant 4 0 2 2\nstock engine\nlist \"Mine\"\nvalue oil\nvalue lambda1\n");
  n=saves;a->select(at(in));assert(at("   screen 1 imported")>=0 && !strcmp(file[0],file[1]) && at(out)>=0 && saves==n+1);
  assert(strstr(settings,"limits 0.00 120.00"));
  strcpy(file[1],"broken");a->select(at(in));assert(at("   line 1, not a screens file")>=0 && !strncmp(file[0],"LIVESCREENS",11) && at(out)>=0);
  a->hmi(CFW_HMI_LIST);assert(!strcmp(row[0],"Start CIC Studio"));assert(rows==4 && !strcmp(row[1],"Mine") && !strcmp(row[2],"Settings"));
  a->select(1);assert(!strcmp(title,"Mine") && !strcmp(row[0],"Oil: --") && !strcmp(row[1],"Lambda bank 1: --"));
  run(320);assert(!strcmp(asked,"N57/1 PAGE 1 4 0"));a->hmi(CFW_HMI_LIST);
  a->select(0);a->visible(1);run(320);
  assert(seen.page==N57_PAGES && !strcmp(asked,"N57/1 PAGE 1 7 0")); /* rpm, coolant and the oil alert */
  press(12);run(40);assert(seen.page==N57_ENGINE);press(12);run(40);assert(seen.page==N57_SETTINGS);
  press(11);press(11);run(40);assert(seen.page==N57_PAGES);press(11);run(40);assert(seen.page==N57_SETTINGS);
  a->visible(0);a->hmi(CFW_HMI_LIST);
  /* A list in other letters is drawn on the whole screen: the wheel moves in it, a press shows the maximums, BACK leaves. */
  {char keep[sizeof file[0]];strcpy(keep,file[0]);
   strcpy(file[1],"LIVESCREENS 1\npage \"Track\"\ngauge rpm 0 0 4 5\nlist \"Mine\"\n#L3L 0 \"\xd0\x90\"\nvalue oil\nvalue rpm\nlist \"Two\"\nvalue oil\n#L3L 0 \"\xc3\x96l\"\n");
   a->select(3);if(strcmp(title,"Settings")){a->hmi(CFW_HMI_LIST);a->select(2);}
   a->select(at("Import screens from USB"));assert(at("   screen 1 imported")>=0);a->hmi(CFW_HMI_LIST);
   assert(!strcmp(row[1],"Mine") && !strcmp(row[2],"Two"));n=screens;full=0;
   a->select(1);assert(full==1 && screens==n);a->visible(1);run(320);
   assert(seen.page==N57_USER_LIST && !strcmp(asked,"N57/1 PAGE 1 5 0") && !seen.selected);
   press(13);press(13);run(40);assert(seen.selected==1 && seen.page==N57_USER_LIST);press(8);run(40);assert(seen.most);
   press(14);press(14);run(40);assert(!seen.selected);
   n57_link_send(N57_TO_VIEW,"N57/1 CAP 0 0 -");run(40);assert(seen.page==N57_USER_LIST);
   n57_link_send(N57_TO_VIEW,"N57/1 CAP fffff 0 DDE / test");run(40);assert(seen.page==N57_USER_LIST && !seen.selected);
   press(2);assert(full==0);a->visible(0);a->hmi(CFW_HMI_LIST);
   a->select(0);a->visible(1);run(40);assert(seen.page==N57_PAGES);a->visible(0);a->hmi(CFW_HMI_LIST);
   a->select(2);assert(!strcmp(title,"Two") && !strcmp(row[0],"\xc3\x96l: --"));a->hmi(CFW_HMI_LIST);
   strcpy(file[0],keep);strcpy(file[1],keep);a->select(3);a->select(at("Import screens from USB"));a->hmi(CFW_HMI_LIST);assert(!strcmp(row[1],"Mine") && rows==4);}
  /* Position and speed go to the collector while the log runs. */
  {static const unsigned char where[]={0,9,0,'1',0,'2',0,',',0,'-',0,'3',0,0},fast[]={0,9,0,'8',0,'7',0,0},no[]={0,9,0,'0',0,',',0,'0',0,0};
   char p[N57_WIRE_MAX];
   while(n57_link_recv(N57_TO_COLLECTOR,p)){}
   a->data(230,no,sizeof no);assert(!n57_link_recv(N57_TO_COLLECTOR,p));
   a->data(230,where,sizeof where);assert(n57_link_recv(N57_TO_COLLECTOR,p) && !strcmp(p,"N57/1 POS 12 -3"));
   a->data(231,fast,sizeof fast);assert(n57_link_recv(N57_TO_COLLECTOR,p) && !strcmp(p,"N57/1 SPEED 87"));
   a->data(238,fast,sizeof fast);assert(!n57_link_recv(N57_TO_COLLECTOR,p));}
  /* The next start of the app takes the copy of the CIC, and the usual screens come back on request. */
  a->stop();end_job();assert(!a->start() && rows==4);
  a->select(2);assert(at("Identifying ECU")>=0);a->select(at(out));assert(!file[0][0] && at("   standard screens")>=0 && at(out)<0);
  a->hmi(CFW_HMI_LIST);assert(rows==6 && !strcmp(row[1],"Driving"));
  /* The three entries of Settings: always there, chosen from the list or with the wheel, kept for the next start; no warning changes. */
  {static const char *def="Screens: Default",*one="Screens: Screen 1",*two="Screens: Screen 2";char limits[256];
   a->select(4);assert(!strcmp(title,"Settings") && at(def)>0 && at(one)==at(def)+1 && at(two)==at(one)+1 && at(out)<0);
   assert(!strcmp(row[at(def)],def)); /* no file: no code */
   second=1;strcpy(limits,settings);a->select(at(two));assert(choice=='c' && !strcmp(limits,settings));a->hmi(CFW_HMI_LIST);assert(!strcmp(row[1],"Amber") && rows==4);
   a->stop();if(work)n57_collect_run(0);end_job();assert(!a->start() && rows==4 && !strcmp(row[1],"Amber"));
   a->select(2);n57_link_send(N57_TO_VIEW,"N57/1 CAP fffff 0 DDE / test");n57_link_send(N57_TO_VIEW,"N57/1 LOGSTATE 1 0");run(40);
   strcpy(file[1],"LIVESCREENS 1\nalert oil 125\npage \"Track\"\ngauge rpm 0 0 4 5\nlist \"Mine\"\nvalue oil\n");
   a->select(at(in));assert(choice=='b' && at("   screen 1 imported")>=0);
   {char code[64];snprintf(code,sizeof code,"%s | %08X",one,n57_code());assert(!strcmp(row[at(one)],code) && !strcmp(row[at(def)],def) && !strcmp(row[at(two)],two));} /* only the one in use has its code */
   a->hmi(CFW_HMI_LIST);assert(!strcmp(row[1],"Mine"));
   a->select(2);strcpy(limits,settings);a->select(at(def));assert(choice=='a' && file[0][0] && !strcmp(limits,settings));a->hmi(CFW_HMI_LIST);assert(!strcmp(row[1],"Driving"));
   /* the same from the graphic view, with the wheel */
   a->select(0);a->visible(1);run(40);while(seen.page!=N57_SETTINGS){press(13);run(40);}
   while(seen.selected!=13){press(10);run(40);}
   press(8);run(40);assert(seen.set==1 && !strcmp(seen.screens->list[0].title,"Mine") && seen.page==N57_SETTINGS && seen.selected==13);
   press(8);run(40);assert(seen.set==2 && !strcmp(seen.screens->list[0].title,"Amber"));press(8);run(40);assert(!seen.set);press(8);run(40);assert(seen.set==1);
   while(seen.selected!=10){press(10);run(40);}
   press(8);run(40);assert(seen.set==1 && !seen.imported && seen.selected==13 && !file[0][0] && !seen.screens->lists);
   a->visible(0);a->hmi(CFW_HMI_LIST);
   /* Three files of the user: one import takes them, the entry in use stays, and an error in one of them is named and changes nothing. */
   strcpy(usual[1],"LIVESCREENS 1\nlist \"Usual\"\nvalue oil\n");strcpy(other[1],"LIVESCREENS 1\nalert oil 130\nlist \"Town\"\nvalue oil\n");
   strcpy(file[1],"LIVESCREENS 1\npage \"Track\"\ngauge rpm 0 0 4 5\nlist \"Mine\"\nvalue oil\n");
   a->select(at("Settings"));a->select(at(in));assert(at("   3 screens imported")>=0 && choice=='b' && !strcmp(usual[0],usual[1]) && !strcmp(other[0],other[1]) && strstr(settings,"limits 0.00 130.00"));
   a->hmi(CFW_HMI_LIST);assert(!strcmp(row[1],"Mine"));a->select(at("Settings"));a->select(at(two));a->hmi(CFW_HMI_LIST);assert(!strcmp(row[1],"Town"));
   a->select(at("Settings"));a->select(at(def));a->hmi(CFW_HMI_LIST);assert(!strcmp(row[1],"Usual"));a->select(at("Settings"));a->select(at(two));
   strcpy(other[1],"LIVESCREENS 1\nwrong\n");strcpy(file[1],"LIVESCREENS 1\nlist \"New\"\nvalue oil\n");a->select(at(in));
   assert(at("   screens-2: line 2, unknown word")>=0 && strstr(file[0],"Mine") && strstr(other[0],"Town") && choice=='c');
   strcpy(usual[1],"LIVESCREENS 1\nwrong\n");a->select(at(in));assert(at("   default: line 2, unknown word")>=0);
   file[1][0]=other[1][0]=0;strcpy(usual[1],"LIVESCREENS 1\nlist \"Again\"\nvalue oil\n");a->select(at(in));assert(at("   default screen imported")>=0 && choice=='a' && file[0][0] && other[0][0]);
   a->select(at(out));assert(!file[0][0] && !other[0][0] && !usual[0][0] && at(out)<0 && at(two)>0);usual[1][0]=0;a->hmi(CFW_HMI_LIST);second=0;choice=0;}
 }
 a->stop();assert(!n57_collect_wanted());
 end_job();test_performance();test_s2_cockpit();test_switch();
 (void)work;
 puts("main: list, BMW pages, covered page, session kept and restarted, settings, graphic view OK");return 0;
}
