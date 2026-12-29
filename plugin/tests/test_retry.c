/* The collector with a clock of its own and an ECU that never answers: how often it is asked, and that a key asks at once. */
#include <cicfw/app.h>
#include <assert.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "n57/link.h"
static uint32_t clock_ms=5000;static unsigned asked[1000],count;static uint32_t end=900000,wake=700100;static int woken;
void cfw_lock(void){} void cfw_unlock(void){} void cfw_log(const char *f,...){(void)f;}
uint32_t cfw_time_ms(void){return clock_ms;}
int cfw_job_cancelled(void){return clock_ms>=end;}
void cfw_sleep_ms(uint32_t ms)
{
 char out[N57_WIRE_MAX];clock_ms+=ms;while(n57_link_recv(N57_TO_VIEW,out)>0){}
 if(!woken && clock_ms>=wake){woken=1;assert(!n57_link_send(N57_TO_COLLECTOR,"N57/1 WAKE"));}
}
int cfw_car_ready(CfwCarReply *r){memset(r,0,sizeof *r);return 0;}
int cfw_car_query(unsigned ecu,const CfwCarStep *s,unsigned n,uint32_t age,uint32_t timeout,CfwCarReply *r)
{
 (void)ecu;(void)n;(void)age;memset(r,0,sizeof *r);
 if(s[0].bytes[0]==0x1a){assert(count<1000);asked[count++]=clock_ms;}
 clock_ms+=timeout;return 2;
}
long cfw_file_size(int w,const char *n){(void)w;(void)n;return -1;}
long cfw_file_read(int w,const char *n,uint32_t o,void *b,uint32_t s){(void)w;(void)n;(void)o;(void)b;(void)s;return -1;}
int cfw_file_write(int w,const char *n,const void *b,uint32_t s){(void)w;(void)n;(void)b;(void)s;return -1;}
int cfw_file_append(int w,const char *n,const void *b,uint32_t s){return cfw_file_write(w,n,b,s);}
int cfw_file_remove(int w,const char *n){(void)w;(void)n;return -1;}
int main(void)
{
 unsigned i,early=0,late=0;int soon=0;
 n57_collect_run(1);n57_collect(0);assert(woken);
 for(i=0;i<count;i++){
  if(asked[i]<60000u)early++;
  if(asked[i]>=400000u && asked[i]<700000u)late++;
  if(asked[i]>=wake && asked[i]<wake+100u)soon=1;
 }
 printf("silent ECU: asked %u times in the first 55 s, %u times in 300 s later on, key answered %s\n",early,late,soon?"at once":"late");
 assert(early>=12 && late>=8 && late<=11 && soon);return 0;
}
