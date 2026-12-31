/* The collector on an F11 with D73N57E0 (UDS) that takes 40 ms to answer: battery and lambda reach the view, a lambda out of range
 * goes away, and how many requests a second each page makes. With arguments (page, mask in hexadecimal, 1 = CSV log): only the count. */
#include <cicfw/app.h>
#include <assert.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "n57/link.h"
#include "n57/screens.h"
#ifdef N57_LIVE
#define BATTERY N57_BIT(N57_BATTERY)
#else
#define BATTERY 0 /* a version without it, to compare */
#endif
#define WARM 15000u
#define END 45000u
static uint32_t clock_ms=5000,start,stamp_of[64],longest[64];static unsigned page,logging,direct_only,asked,requests,battery,lambda,values;
static unsigned long long need,seen;static double last[64];static int no_block;static unsigned lambda_raw=2310;
static unsigned char block[256];static unsigned block_size;static unsigned long bytes_written;
void cfw_lock(void){} void cfw_unlock(void){} void cfw_log(const char *f,...){(void)f;}
uint32_t cfw_time_ms(void){return clock_ms;}
int cfw_job_cancelled(void){return clock_ms>=start+END;}
static void view(void)
{
 char p[N57_WIRE_MAX];double v;unsigned long stamp;unsigned id,src;
 while(n57_link_recv(N57_TO_VIEW,p)>0){
  if(sscanf(p,"N57/1 S %u %lf %lu %u",&id,&v,&stamp,&src)==4){
   if(stamp!=stamp_of[id]){
    if(clock_ms>start+WARM){uint32_t gap=(uint32_t)stamp-stamp_of[id];if(stamp_of[id] && gap>longest[id])longest[id]=gap;values++;}
    stamp_of[id]=(uint32_t)stamp;}
   last[id]=v;seen|=1ull<<id;
  }
 }
}
void cfw_sleep_ms(uint32_t ms)
{
 char p[N57_WIRE_MAX];clock_ms+=ms;view();
 if(!asked){
  asked=1;snprintf(p,sizeof p,"N57/1 PAGE %u %llx 0",page,need);assert(!n57_link_send(N57_TO_COLLECTOR,p));
  if(logging){assert(!n57_link_send(N57_TO_COLLECTOR,"N57/1 C 1 LOG 1"));}
 }
}
int cfw_car_ready(CfwCarReply *r){memset(r,0,sizeof *r);return 0;}
static void value(CfwCarReply *r,unsigned did,unsigned width)
{
 unsigned v=did==0x5242?14210u:did==0x4af4?lambda_raw:did==0x5205?125u:did==0x5955?3600u:did==0x48a5?0x6000u:did==0x4845?8000u:did==0x44bf?0u:0x5a00u;
 if(did==0x5242)battery++;
 if(did==0x4af4)lambda++;
 while(width--)r->bytes[r->size++]=(uint8_t)(v>>(8u*width));
}
static int refuse(CfwCarReply *r,unsigned service,unsigned nrc){r->bytes[0]=0x7f;r->bytes[1]=(uint8_t)service;r->bytes[2]=(uint8_t)nrc;r->size=3;r->nrc=nrc;return 1;}
int cfw_car_query(unsigned ecu,const CfwCarStep *s,unsigned n,uint32_t age,uint32_t timeout,CfwCarReply *r)
{
 unsigned k,i;(void)age;(void)timeout;memset(r,0,sizeof *r);
 if(ecu!=0x12)return 2;
 for(k=0;k<n;k++){
  const uint8_t *q=s[k].bytes;unsigned z=s[k].size;
  if(clock_ms>start+WARM)requests++;
  clock_ms+=40;memset(r,0,sizeof *r);
  if(z==3 && !memcmp(q,"\x22\xf1\x50",3)){memcpy(r->bytes,"\x62\xf1\x50\x0f\x17\xb0",6);r->size=6;continue;}
  if(no_block && (q[0]==0x2c || (z==3 && q[1]==0xf3)))return refuse(r,q[0],0x31);
  if(z==4 && !memcmp(q,"\x2c\x03\xf3\x03",4)){block_size=0;memcpy(r->bytes,"\x6c\x03\xf3\x03",4);r->size=4;continue;}
  if(z>=8 && !memcmp(q,"\x2c\x01\xf3\x03",4)){memcpy(block+block_size,q+4,z-4u);block_size+=z-4u;memcpy(r->bytes,"\x6c\x01\xf3\x03",4);r->size=4;continue;}
  if(z==3 && !memcmp(q,"\x22\xf3\x03",3)){
   if(!block_size)return refuse(r,q[0],0x31);
   memcpy(r->bytes,"\x62\xf3\x03",3);r->size=3;for(i=0;i<block_size;i+=4)value(r,block[i]*256u+block[i+1],block[i+3]);
   continue;}
  if(z==3 && q[0]==0x22 && !direct_only){r->bytes[0]=0x62;r->bytes[1]=q[1];r->bytes[2]=q[2];r->size=3;value(r,q[1]*256u+q[2],q[1]==0x44 && q[2]==0xbf?4u:2u);continue;}
  return refuse(r,q[0],q[0]==0x22?0x31:0x11);
 }
 return 0;
}
long cfw_file_size(int w,const char *n){(void)w;(void)n;return -1;}
long cfw_file_read(int w,const char *n,uint32_t o,void *b,uint32_t s)
{
 char path[200];FILE *f;long r;if(w!=CFW_ASSET)return -1;
 snprintf(path,sizeof path,"profiles/ef/%s",n);f=fopen(path,"rb");if(!f)return -1;
 fseek(f,(long)o,SEEK_SET);r=(long)fread(b,1,s,f);fclose(f);return r;
}
int cfw_file_write(int w,const char *n,const void *b,uint32_t s){(void)w;(void)n;(void)b;bytes_written+=s;return 0;}
int cfw_file_append(int w,const char *n,const void *b,uint32_t s){return cfw_file_write(w,n,b,s);}
int cfw_file_remove(int w,const char *n){(void)w;(void)n;return 0;}
static void run(const char *name,unsigned at,unsigned long long mask,unsigned log)
{
 unsigned i;uint32_t slow=0;double seconds=(END-WARM)/1000.0;
 page=at;need=mask;logging=log;asked=requests=battery=lambda=values=0;seen=0;bytes_written=0;block_size=0;
 memset(stamp_of,0,sizeof stamp_of);memset(longest,0,sizeof longest);start=clock_ms;
 {char p[N57_WIRE_MAX];while(n57_link_recv(N57_TO_VIEW,p)>0);while(n57_link_recv(N57_TO_COLLECTOR,p)>0);}
 n57_collect_run(1);n57_collect(0);view();
 for(i=0;i<34;i++)if(i!=15 && i!=16 && i!=14 && i!=17 && i!=18 && longest[i]>slow)slow=longest[i];
 printf("%-22s %5.1f requests/s, battery %.2f/s, lambda %.2f/s, slowest value every %lu ms, log %.0f bytes/s\n",name,requests/seconds,battery*1000.0/END,
        lambda*1000.0/END,(unsigned long)slow,bytes_written*1000.0/END);
}
int main(int argc,char **argv)
{
 const unsigned long long engine=N57_ENGINE_MASK&~N57_EXPORT_MASK,dpf=N57_FILTER_MASK|N57_BIT(N57_EGT)|(BATTERY?N57_BIT(N57_LAMBDA1):0),
  sport=N57_BIT(N57_RPM)|N57_BIT(N57_TORQUE)|N57_BIT(N57_OIL)|N57_BIT(N57_COOLANT)|N57_BIT(N57_MAP)|N57_BIT(N57_BARO);
 if(argc==4){run("asked",(unsigned)atoi(argv[1]),strtoull(argv[2],0,16),(unsigned)atoi(argv[3]));return 0;}
 run("Driving",N57_DRIVE,sport|N57_QUICK,0);assert(!battery && !lambda);
 run("Engine",N57_ENGINE,engine,0);if(BATTERY)assert(battery && !lambda && last[36]>14.2 && last[36]<14.22);
 run("DPF",N57_DPF,dpf,0);if(BATTERY)assert(!battery && lambda && last[27]>2.3 && last[27]<2.32);
 run("Driving, CSV log",N57_DRIVE,sport|N57_QUICK,1);if(BATTERY)assert(battery && lambda && (seen>>36&1u) && (seen>>27&1u));
 /* A car without the block: one request for each value, the most that this costs. */
 no_block=1;run("Engine, no block",N57_ENGINE,engine,0);run("CSV log, no block",N57_DRIVE,sport,1);if(BATTERY)assert(battery && lambda);no_block=0;
 if(BATTERY){
  /* A car that refuses every direct read (F10, 2026-12-22): both values come through the block F303. */
  direct_only=1;last[36]=last[27]=0;run("CSV log, F303 only",N57_DRIVE,sport,1);assert(battery && lambda && last[36]>14.2 && last[27]>2.3);direct_only=0;
  /* Throttle closed: more than 16, no value instead of a wrong one. */
  lambda_raw=40000;seen=0;run("DPF, lambda 40",N57_DPF,dpf,0);assert(lambda && !(seen>>27&1u) && (seen>>12&1u));
 }
 return 0;
}
