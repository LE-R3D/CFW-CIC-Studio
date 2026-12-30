/* The graphic view of the app for the web editor: ui.c and screens.c as they run in the car, without the car.
 * Built by tools/build_web.py. The tests build the same file for this computer and compare the pictures. */
#include "n57/ui.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static N57Ui ui;static N57Model model;static N57Screens screens;
static lv_disp_draw_buf_t buffer;static lv_disp_drv_t driver;static lv_disp_t *display;
static unsigned char pixels[1280*480*4];
static char text[N57_SCREENS_BYTES+2];
static unsigned line,painted,built;static int rc;
static unsigned area;static void measure(lv_disp_drv_t *d,uint32_t t,uint32_t n){(void)d;(void)t;area+=n;}
static void flush(lv_disp_drv_t *d,const lv_area_t *a,lv_color_t *c){(void)a;(void)c;painted=1;lv_disp_flush_ready(d);}
/* 1280 or 800 wide. */
int live_open(int width)
{
 if(width!=1280 && width!=800)return -1;
 if(display){n57_ui_finish(&ui);lv_disp_remove(display);}
 else lv_init();
 memset(pixels,0,sizeof pixels);
 lv_disp_draw_buf_init(&buffer,pixels,NULL,(uint32_t)width*480u);
 lv_disp_drv_init(&driver);driver.hor_res=(lv_coord_t)width;driver.ver_res=480;
 driver.flush_cb=flush;driver.draw_buf=&buffer;driver.direct_mode=1;driver.monitor_cb=measure;
 display=lv_disp_drv_register(&driver);
 if(!built){n57_init(&model,1);strcpy(model.identity,"DDE / D73N57B0");model.set=1;model.imported=2;built=1;}
 return display?n57_ui_init(&ui,width,480):-1;
}
char *live_text(void){return text;}
unsigned live_text_size(void){return N57_SCREENS_BYTES+1u;}
/* Takes the size bytes written at live_text. 0 = accepted and in use, otherwise the reason, with its line. */
int live_load(unsigned size)
{
 static N57Screens fresh;
 rc=n57_screens_parse(text,size,&fresh,&line);
 if(rc)return rc;
 screens=fresh;model.screens=screens.pages||screens.lists?&screens:NULL;model.screens_serial++;
 return 0;
}
unsigned live_line(void){return line;}
const char *live_reason(void){return n57_screens_error(rc);}
unsigned live_signals(void){return N57_DPF_DIFF_FLT;}
const char *live_key(unsigned id){return n57_signal_key(id);}
const char *live_unit(unsigned id){return n57_display_unit(&model,id);}
double live_min(unsigned id){return n57_definition[id].min;}
double live_max(unsigned id){return n57_definition[id].max;}
/* Signals of the engine, as two halves of the mask. */
void live_engine(int diesel,unsigned low,unsigned high)
{
 strcpy(model.identity,diesel?"DDE / D73N57B0":"DME / MSD80");
 n57_available(&model,(N57Mask)high<<32|low);
}
/* In the order of src/text.h: 0 English, 1 Spanish, 2 French... */
void live_language(int language){model.cic=(unsigned)language;}
/* 0..4 = usual page, 5 and more = page of the file, 32 and more = its lists on the whole screen, with a row selected. */
void live_page(unsigned page){model.page=page;}
void live_row(unsigned row){model.selected=row;}
/* 1 = the app draws this list itself. */
int live_drawn(unsigned list){return n57_list_drawn(&screens,list);}
/* 1 = the night look of a file with a theme. */
void live_night(int on){model.night=on!=0;}
/* 0..1000: every value of the page of the file at that part of its scale. -1: as the drive says. */
static int level=-1;
void live_level(int part){level=part;}
/* 0..1000: the car drives the engine, up to -200 Nm. */
static int coast;
void live_coast(int part){coast=part;}
static void even(void)
{
 unsigned i,k;
 if(level<0 || model.page<N57_PAGES || !ui.user)return;
 for(i=0;i<ui.user->count;i++){
  const N57Widget *w=ui.user->widget+i;N57Sample *s;double unit,at;
  if(w->kind==N57_W_TEXT || w->kind==N57_W_CHART)continue;
  k=w->signal[0];s=&model.sample[k];if(k==N57_REGEN || (coast && (k==N57_TORQUE || k==N57_POWER)) || !(model.available>>k&1u))continue;
  at=(double)ui.widget[i].min+((double)ui.widget[i].max-(double)ui.widget[i].min)*level/1000.0;
  s->value=1;unit=n57_display_value(&model,k);s->value=unit>0?at/unit:at;
 }
}
unsigned live_shown(void){return model.page;}
/* Made-up values of a drive at the given time. */
void live_drive(unsigned now)
{
 unsigned i;double wave=0.5+0.35*sin((double)(now%20000u)/3183.1);
 model.demo=1;n57_demo(&model,now);
 /* up to the red zone, where the rev bar blinks */
 n57_sample(&model,N57_RPM,800+1.2*(model.sample[N57_RPM].value-800),model.sample[N57_RPM].stamp,model.sample[N57_RPM].source);
 if(coast)n57_sample(&model,N57_TORQUE,-0.2*coast,model.sample[N57_RPM].stamp,model.sample[N57_RPM].source);
 for(i=0;i<N57_BOOST;i++)if(!(model.available>>i&1u))model.sample[i].quality=N57_MISSING;
  else if(!n57_valid(&model,i,now))
   n57_sample(&model,i,n57_definition[i].min+(n57_definition[i].max-n57_definition[i].min)*wave,now,N57_DEMO);
 for(;i<N57_DPF_DIFF_FLT;i++)if(!(model.available>>i&1u))model.sample[i].quality=N57_MISSING;
 {S2Drive *d=&model.drive;d->mode=3;d->target=(int)(320.0*wave);d->protection=0;d->mask=7;for(i=0;i<3;i++)d->when[i]=now;}
 model.timing[0]=5.92f;model.timing[1]=15.84f;model.timing[2]=2.94f;model.brake_g=-1.02f;
 n57_tick(&model,now);
}
/* Paints what changed. 1 = there is a new picture. */
int live_draw(unsigned now)
{
 painted=0;ui.ease=0;n57_ui_update(&ui,&model,now);
 if(level>=0){even();n57_ui_update(&ui,&model,now);}
 lv_refr_now(display);return (int)painted;
}
/* Pixels painted since the last question, and what the theme holds in memory (kB). */
unsigned live_area(void){unsigned n=area;area=0;return n;}
unsigned live_memory(void){return ui.painted_kb;}
unsigned char *live_pixels(void){return pixels;} /* BGRA */
/* Where the cells of a page are: left, top, width and height of one. */
int live_grid(unsigned what){int g[4];n57_ui_grid(&ui,g);return what<4?g[what]:0;}
