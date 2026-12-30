/* The collector with a clock of its own and an ECU that takes 60 ms to answer: how long a new torque waits before the view has
 * it, and how regular they come. The needles of torque and power live from that. */
#include <cicfw/app.h>
#include <assert.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "n57/link.h"
#include "n57/screens.h"
static uint32_t clock_ms=5000,last,first;static unsigned got,most,wait_most;static unsigned long gaps,waits;static int asked_page;
void cfw_lock(void){} void cfw_unlock(void){} void cfw_log(const char *f,...){(void)f;}
uint32_t cfw_time_ms(void){return clock_ms;}
int cfw_job_cancelled(void){return clock_ms>=35000;}
static void view(void)
{
 char p[N57_WIRE_MAX];double rpm,torque;unsigned long stamp;unsigned src;
 while(n57_link_recv(N57_TO_VIEW,p)>0)if(sscanf(p,"N57/1 P %lf %lf %lu %u",&rpm,&torque,&stamp,&src)==4 && stamp!=last){
  if(clock_ms>10000){unsigned gap=(unsigned)(stamp-last),w=(unsigned)(clock_ms-stamp);gaps+=gap;waits+=w;got++;if(gap>most)most=gap;if(w>wait_most)wait_most=w;if(!first)first=stamp;}
  last=(uint32_t)stamp;
 }
}
void cfw_sleep_ms(uint32_t ms)
{
 clock_ms+=ms;view();
 if(!asked_page){char p[N57_WIRE_MAX];asked_page=1; /* the Sport page: rpm, torque, power, oil, coolant */
  snprintf(p,sizeof p,"N57/1 PAGE 1 %llx 0",(unsigned long long)((getenv("QUICK")?N57_QUICK:0)|N57_BIT(N57_RPM)|N57_BIT(N57_TORQUE)|N57_BIT(N57_OIL)|N57_BIT(N57_COOLANT)));assert(!n57_link_send(N57_TO_COLLECTOR,p));}
}
int cfw_car_ready(CfwCarReply *r){memset(r,0,sizeof *r);return 0;}
int cfw_car_query(unsigned ecu,const CfwCarStep *s,unsigned n,uint32_t age,uint32_t timeout,CfwCarReply *r)
{
 const uint8_t *q=s[n-1].bytes;unsigned z=s[n-1].size,i;static const uint8_t id[]={0x5a,0x80,0,0,0,0,0,0,0,0,0,0x10,0x57,0x44};
 (void)age;(void)timeout;memset(r,0,sizeof *r);
 clock_ms+=60;
 if(ecu!=0x12){r->nrc=0x11;return 1;}
 if(z==2 && q[0]==0x1a){memcpy(r->bytes,id,sizeof id);r->size=60;return 0;}
 if(q[0]==0x2c && q[1]==0x10){
  r->bytes[0]=0x6c;r->bytes[1]=0x10;r->size=2;
  for(i=2;i+1<z;i+=2){unsigned v=0x2000,k=q[i]*256u+q[i+1];if(k==5){r->bytes[r->size++]=130;continue;}if(k==0x1881)v=5000;if(k==0x7d1)v=26214;if(k==0x458 || k==0x454)v=19500;r->bytes[r->size++]=(uint8_t)(v>>8);r->bytes[r->size++]=(uint8_t)v;}
  return 0;}
 r->nrc=0x11;return 1;
}
long cfw_file_size(int w,const char *n){(void)w;(void)n;return -1;}
long cfw_file_read(int w,const char *n,uint32_t o,void *b,uint32_t s)
{
 char path[200];FILE *f;long r;if(w!=CFW_ASSET)return -1;
 snprintf(path,sizeof path,"profiles/ef/%s",n);f=fopen(path,"rb");if(!f)return -1;
 fseek(f,(long)o,SEEK_SET);r=(long)fread(b,1,s,f);fclose(f);return r;
}
int cfw_file_write(int w,const char *n,const void *b,uint32_t s){(void)w;(void)n;(void)b;(void)s;return -1;}
int cfw_file_append(int w,const char *n,const void *b,uint32_t s){return cfw_file_write(w,n,b,s);}
int cfw_file_remove(int w,const char *n){(void)w;(void)n;return -1;}
int main(int argc,char **argv)
{
 (void)argv;n57_collect_run(1);n57_collect(0);assert(got>10);
 printf("torque: %u values in the view, one each %lu ms (most %u), %lu ms after the reply (most %u)\n",got,gaps/got,most,waits/got,wait_most);
 if(argc<2)assert(gaps/got<=(getenv("QUICK")?90u:170u) && most<=200 && wait_most<=10);
 return 0;
}
