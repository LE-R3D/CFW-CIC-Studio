/* The collector while no view is in front: ten minutes without one request to the car, and the values at once afterwards. */
#include <cicfw/app.h>
#include <assert.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "n57/link.h"
#include "n57/screens.h"
static uint32_t clock_ms=5000,back;static unsigned front,away,later,step;static uint32_t first;
#define HIDE 20000u
#define SHOW 620000u
void cfw_lock(void){} void cfw_unlock(void){} void cfw_log(const char *f,...){(void)f;}
uint32_t cfw_time_ms(void){return clock_ms;}
int cfw_job_cancelled(void){return clock_ms>=SHOW+5000u;}
static void page(unsigned long long need,unsigned n)
{
 char p[N57_WIRE_MAX];snprintf(p,sizeof p,"N57/1 PAGE %u %llx 0",n,need);assert(!n57_link_send(N57_TO_COLLECTOR,p));
}
void cfw_sleep_ms(uint32_t ms)
{
 static uint32_t told;char p[N57_WIRE_MAX];double rpm,torque;unsigned long stamp;unsigned src;clock_ms+=ms;
 while(n57_link_recv(N57_TO_VIEW,p)>0)if(step==2 && !first && sscanf(p,"N57/1 P %lf %lf %lu %u",&rpm,&torque,&stamp,&src)==4 && stamp>=back)first=clock_ms;
 if(!step){step=1;page(N57_BIT(N57_RPM)|N57_BIT(N57_TORQUE)|N57_BIT(N57_OIL)|1ull<<62,1);} /* and the xDrive panel */
 if(step==1 && clock_ms>=HIDE && clock_ms<SHOW && clock_ms-told>=300u){told=clock_ms;page(0,4);} /* as the app repeats it */
 if(step==1 && clock_ms>=SHOW){step=2;back=clock_ms;page(N57_BIT(N57_RPM)|N57_BIT(N57_TORQUE),1);}
}
int cfw_car_ready(CfwCarReply *r){memset(r,0,sizeof *r);return 0;}
int cfw_car_query(unsigned ecu,const CfwCarStep *s,unsigned n,uint32_t age,uint32_t timeout,CfwCarReply *r)
{
 const uint8_t *q=s[n-1].bytes;unsigned z=s[n-1].size,i;static const uint8_t id[]={0x5a,0x80,0,0,0,0,0,0,0,0,0,0x10,0x57,0x44};
 (void)age;(void)timeout;memset(r,0,sizeof *r);
 if(clock_ms<HIDE)front++;else if(clock_ms<SHOW){if(clock_ms>=HIDE+500u)away++;}else later++;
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
int main(void)
{
 n57_collect_run(1);n57_collect(0);
 printf("away: %u requests in 15 s in front, %u in 10 min away, first value %lu ms after the return\n",front,away,(unsigned long)(first-back));
 assert(front>50 && !away && later && first && first-back<=250u);return 0;
}
