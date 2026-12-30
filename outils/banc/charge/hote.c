/* host3.c for measuring the load: moving values, turns as CFW gives them (20 ms, rest after a slow picture), marks by getppid(). */
#define _GNU_SOURCE
#include <cicfw/app.h>
#include <dlfcn.h>
#include <pthread.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
static pthread_mutex_t lock=PTHREAD_MUTEX_INITIALIZER;static volatile int cancelled,busy;static int full,W=1280,opened;extern unsigned n_car,n_file;
static int mode;static uint32_t t_car;static unsigned char px[1280*480*4];
void cfw_lock(void){pthread_mutex_lock(&lock);} void cfw_unlock(void){pthread_mutex_unlock(&lock);}
uint32_t cfw_time_ms(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return (uint32_t)t.tv_sec*1000u+t.tv_nsec/1000000;}
uint32_t cfw_unix_time(void){return 1766900000u;}
void cfw_sleep_ms(uint32_t ms){usleep(ms*1000);} 
const char *cfw_app_id(void){return "cic-studio-s2";} void cfw_exit(void){}
int cfw_job_cancelled(void){return cancelled;}
void cfw_log(const char *f,...){va_list a;va_start(a,f);printf("LOG %u ",cfw_time_ms()-t_car);vprintf(f,a);puts("");va_end(a);} 
struct J{CfwJobFn w,d;void*a;};static void *job(void *p){struct J*j=p;j->w(j->a);busy=0;return 0;}
int cfw_job(CfwJobFn w,CfwJobFn d,void *a){static struct J j;pthread_t t;if(busy)return -1;busy=1;j=(struct J){w,d,a};return pthread_create(&t,0,job,&j);}
static const char *dir[3]={"data","asset","usb"};
static FILE *fl(int w,const char*n,const char*m){char p[300];snprintf(p,300,"%s/%s",dir[w],n);return fopen(p,m);} 
long cfw_file_size(int w,const char*n){FILE*f=fl(w,n,"rb");long s;if(!f)return -1;fseek(f,0,2);s=ftell(f);fclose(f);return s;}
long cfw_file_read(int w,const char*n,uint32_t o,void*b,uint32_t s){FILE*f=fl(w,n,"rb");long r;if(!f)return -1;fseek(f,o,0);r=fread(b,1,s,f);fclose(f);return r;}
static int put(int w,const char*n,const char*m,const void*b,uint32_t s){FILE*f=fl(w,n,m);if(!f)return -1;fwrite(b,1,s,f);fclose(f);n_file++;return 0;}
int cfw_file_write(int w,const char*n,const void*b,uint32_t s){return put(w,n,"wb",b,s);} int cfw_file_append(int w,const char*n,const void*b,uint32_t s){return put(w,n,"ab",b,s);}
int cfw_file_remove(int w,const char*n){char p[300];snprintf(p,300,"%s/%s",dir[w],n);return remove(p);}
int cfw_car_ready(CfwCarReply *r){memset(r,0,sizeof *r);r->size=3;memcpy(r->bytes,"sim",3);return 0;}
int cfw_car_identify_all(unsigned a,const CfwCarStep*b,CfwCarIdent*c,unsigned d,uint32_t e,uint32_t f){return 0;}
static int hx(CfwCarReply*r,const char*h){r->size=0;while(*h){unsigned v;sscanf(h,"%2x",&v);r->bytes[r->size++]=v;h+=2;}return 0;}
/* D73N57A0/B0: KWP, 2C10 <ids>. Every id answers a fixed raw value. DSC and VTG as in cic-xdrive. */
int cfw_car_query(unsigned ecu,const CfwCarStep*s,unsigned n,uint32_t age,uint32_t to,CfwCarReply*r)
{
 const uint8_t*q=s[n-1].bytes;unsigned z=s[n-1].size,i;static unsigned seen;char hex[140]="";
 n_car++;usleep(40000);memset(r,0,sizeof *r);
 for(i=0;i<z&&i<60;i++)sprintf(hex+2*i,"%02x",q[i]);
 if(ecu!=0x12 || seen<40){seen++;printf("CAR %u ecu=%02X n=%u %s\n",cfw_time_ms()-t_car,ecu,n,hex);}
 if(ecu==0x12){
  if(z==2&&q[0]==0x1a)return hx(r,mode?"5a800000000000000000001057450000" "00000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000":"5a800000000000000000001057440000" "00000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000");
  if(q[0]==0x2c&&q[1]==0x10){r->bytes[0]=0x6c;r->bytes[1]=0x10;r->size=2;for(i=2;i+1<z;i+=2){unsigned id=q[i]*256+q[i+1],v=0x2000;
    if(id==0x5){r->bytes[r->size++]=130;continue;} if(id==0x7d1)v=26214;if(id==0x1881)v=5000;if(id==0x458||id==0x454)v=19500;if(id==0x76d)v=24000;if(id==0xc1c)v=32800;
    {uint32_t k=(cfw_time_ms()-t_car)%8000u;if(getenv("STILL"))k=2000u;k=k<4000u?k:8000u-k; /* 4 s up, 4 s down */
     if(id==0x1881)v=3000u+k*5800u/4000u;else if(id==0x7d1)v=22893u+k*4195u/4000u;else if(id==0x76d)v=11500u+k*17500u/4000u;}r->bytes[r->size++]=v>>8;r->bytes[r->size++]=v;}return 0;}
  r->nrc=0x11;return 1;}
 if(ecu==0x29){if(!strcmp(hex,"22f150"))return hx(r,"62f1500f1860");if(!strcmp(hex,"22dbe1"))return hx(r,"62dbe101");}
 if(ecu==0x19){if(!strcmp(hex,"22f150"))return hx(r,"62f1500f1480");if(!strcmp(hex,"224002"))return hx(r,"6240020bb82000");if(!strcmp(hex,"224003"))return hx(r,"6240030b5401");if(!strcmp(hex,"224004"))return hx(r,"6240040000");}
 return 2;
}
int cfw_hmi_rows(const char*const*r,unsigned n){unsigned i;printf("ROWS");for(i=0;i<n;i++)printf(" [%s]",r[i]);puts("");return 0;}
int cfw_hmi_form(const CicFwHmiRowV1*r,unsigned n){return 0;} void cfw_hmi_own_back(int o){}
int cfw_hmi_fullscreen(int on){full=on;printf("FULL %d\n",on);return 0;}
int cfw_hmi_page(const CicFwHmiPageV1*p){return 0;} int cfw_hmi_screen(const CicFwHmiScreenV1*p){puts("SCREEN");return 0;} int cfw_hmi_options(const CicFwHmiOptionsV1*p){return 0;} int cfw_hmi_popup(const CicFwHmiPopupV1*p){return 0;} int cfw_hmi_notice(const char*a,uint32_t b,uint32_t c){return 0;}
uint32_t cfw_hmi_features(void){return 0xffffffffu;}
static uint32_t drawms;static unsigned draws;
static void flush(lv_disp_drv_t*d,const lv_area_t*a,lv_color_t*c){lv_disp_flush_ready(d);} 
static void shot(const char*n){char p[99];FILE*f;int i;snprintf(p,99,"shots/%s.ppm",n);f=fopen(p,"wb");fprintf(f,"P6\n%d 480\n255\n",W);for(i=0;i<W*480;i++){fputc(px[4*i+2],f);fputc(px[4*i+1],f);fputc(px[4*i],f);}fclose(f);} 
static void texts(lv_obj_t*o){unsigned i;if(lv_obj_check_type(o,&lv_label_class))printf(" '%s'",lv_label_get_text(o));for(i=0;i<lv_obj_get_child_cnt(o);i++)texts(lv_obj_get_child(o,i));}
static const CfwApp*A;static int hidden;unsigned n_car,n_file;static uint32_t lastt;
static void run(uint32_t ms){uint32_t e=cfw_time_ms()+ms;while(cfw_time_ms()<e){uint32_t n=cfw_time_ms(),x;
 if(full&&!opened){printf("OPEN rc=%d\n",A->open(0,W,480));A->visible(1);opened=1;}
 lv_tick_inc(n-lastt);A->tick(n-lastt);lastt=n;x=cfw_time_ms();if(opened&&!hidden)lv_timer_handler();x=cfw_time_ms()-x;if(x>drawms)drawms=x;draws++;{uint32_t z=opened&&!hidden?20u:100u;x=cfw_time_ms()-n;usleep(((x*2u<z)?z-x:x)*1000u);}}}
static void press(int k){CicFwKeyEventV1 e;memset(&e,0,sizeof e);e.struct_size=sizeof e;e.key=k;e.pressed=1;e.steps=1;A->key(&e);e.pressed=0;A->key(&e);} 
int main(int c,char**v)
{
 static lv_disp_draw_buf_t b;static lv_disp_drv_t d;void*h=dlopen(v[1],RTLD_NOW);CfwAppQueryFn q;int i,pages=atoi(v[3]);char n[60];setvbuf(stdout,0,_IOLBF,0);
 W=atoi(v[2]);if(!h){puts(dlerror());return 1;}
 q=(CfwAppQueryFn)dlsym(h,"cfw_app_query");A=q();printf("QUERY abi=%u size=%u flags=%x mask=%x contract_ok=%d\n",A->abi,A->struct_size,A->flags,A->data_mask,!strcmp(A->contract,CICFW_UI_CONTRACT));
 lv_init();lv_disp_draw_buf_init(&b,px,0,W*480);lv_disp_drv_init(&d);d.hor_res=W;d.ver_res=480;d.flush_cb=flush;d.draw_buf=&b;d.direct_mode=1;lv_disp_drv_register(&d);
 t_car=lastt=cfw_time_ms();printf("START %d\n",A->start());A->language(getenv("LG")?atoi(getenv("LG")):3);A->select(getenv("LIST")?1:0);run(6000);
 if(getenv("XD")){press(CICFW_KEY_RIGHT);run(12000);shot("xdrive");printf("XD");texts(lv_scr_act());puts("");}
 for(i=0;i<pages;i++){press(CICFW_KEY_RIGHT);run(1500);}
 run(4000);if(getenv("HIDE")){A->visible(0);hidden=1;run(24000);}n_car=n_file=0;printf("MARK");texts(lv_scr_act());puts("");shot(v[4]);getppid();run(atoi(v[5]));getppid();printf("\nCOUNT car=%u files=%u\n",n_car,n_file);
 printf("END max_draw=%u\n",drawms);A->visible(0);cancelled=1;A->stop();usleep(300000);puts("STOPPED");return 0;
}
