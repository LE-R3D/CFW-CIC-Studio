/* CIC Studio, extension for josemalm32 / cic-live-monitor 0.9.1.
 * PolyForm Noncommercial 1.0.0. See NOTICE.md and LICENSE.md.
 * Passenger information only. No diagnostics, no commands and no filesystem access.
 * This private header is included by main.c only. Call on the app thread.
 */
#ifndef N57_PERFORMANCE_H
#define N57_PERFORMANCE_H
#include <stdint.h>
#include <string.h>
#define PERF_G 9.80665
#define PERF_GAP 3000u
#define PERF_HOLD_MS 250u    /* a steady speed is taken to have lasted until then */
#define PERF_HELD 6.0        /* km/h: greatest first step after a silence */
#define PERF_RANGES 8u
#define PERF_HISTORY 64u
static const unsigned perf_limits[PERF_RANGES][2]={
 {0,100},{100,200},{80,120},{0,200},
 {100,0},{200,100},{80,0},{130,0}
};

typedef struct { uint32_t ms; double speed; } PerfSample;
typedef struct { double sec,metres; unsigned step_ms; } PerfResult;
typedef struct {
 PerfResult last,best;
 unsigned runs;
} PerfScore;
typedef struct {
 unsigned active,first,step_ms;
 uint32_t origin;
 double high,start_ms,distance;
} PerfAttempt;
typedef struct {
 PerfSample samples[PERF_HISTORY];
 unsigned head,count,have_accel,confirm,show_best;
 uint32_t confirm_ms;
 double accel,positive,negative;
 PerfAttempt attempts[PERF_RANGES];
 PerfScore scores[PERF_RANGES];
} PerfSession;
static PerfSession drive_perf;

static void perf_reset(void){memset(&drive_perf,0,sizeof drive_perf);}
static void perf_pause(void)
{
 PerfSession *p=&drive_perf;
 p->count=p->head=p->have_accel=p->confirm=0;
 memset(p->attempts,0,sizeof p->attempts);
}
static PerfSample perf_back(unsigned back)
{
 return drive_perf.samples[(drive_perf.head+PERF_HISTORY-1u-back)%PERF_HISTORY];
}
/* The CIC may report the speed only when it changes. Without news the last one is kept, but it no longer accelerates. */
static void perf_expire(uint32_t now)
{
 PerfSession *p=&drive_perf;
 if(p->count && (uint32_t)(now-perf_back(0).ms)>PERF_GAP)p->have_accel=0;
 if(p->confirm && (uint32_t)(now-p->confirm_ms)>5000u)p->confirm=0;
}
/* Compare the current speed with a linearly interpolated value 500 ms ago.
 * For a slower signal, use the actual interval between the last two reports. */
static void perf_acceleration(PerfSample s)
{
 PerfSession *p=&drive_perf;
 unsigned i;
 for(i=1;i<p->count;i++){
  PerfSample old=perf_back(i);
  uint32_t lag=s.ms-old.ms;
  double a,base=old.speed;
  if(lag<500u)continue;
  if(i>1){
   PerfSample newer=perf_back(i-1);
   base+=(newer.speed-base)*(lag-500u)/(uint32_t)(newer.ms-old.ms);
   lag=500u;
  }
  a=(s.speed-base)*1000.0/(3.6*lag);
  p->accel=a;p->have_accel=1;
  if(a>p->positive)p->positive=a;
  if(a<p->negative)p->negative=a;
  return;
 }
}
/* One state machine per interval. A sign change makes the same crossing rules
 * work for both directions. Areas use km/h * ms / 3600 = metres. */
static void perf_attempt(unsigned index,PerfSample prev,PerfSample cur)
{
 PerfAttempt *a=&drive_perf.attempts[index];
 PerfScore *score=&drive_perf.scores[index];
 double from=perf_limits[index][0],to=perf_limits[index][1];
 double sign=to>from?1.0:-1.0;
 double v=sign*cur.speed,old=sign*prev.speed,low=from?sign*from:3.0;
 uint32_t dt=cur.ms-prev.ms,elapsed;
 double span,start,end;
 if(v<=low){a->active=0;return;}
 if(old<=low){
  a->active=0;
  if(v>=sign*to)return; /* at least one sample strictly inside */
  a->active=1;a->first=1;a->origin=prev.ms;a->high=v;a->step_ms=dt;
  a->start_ms=from?dt*(from-prev.speed)/(cur.speed-prev.speed):0.0;
  a->distance=0.0;
  return;
 }
 if(!a->active)return;
 if(v<a->high-3.0){a->active=0;return;}
 if(v>a->high)a->high=v;
 elapsed=prev.ms-a->origin;
 if(a->first){
  /* Estimate the start from rest using the next two samples, bounded by the
   * last near-stationary observation and the first moving observation. */
  if(!from && cur.speed>prev.speed){
   start=elapsed-prev.speed*dt/(cur.speed-prev.speed);
   if(start>0)a->start_ms=start;
  }
  a->first=0;
  a->distance=(from+prev.speed)*(elapsed-a->start_ms)/7200.0;
 }
 if(v<sign*to){
  if(elapsed+dt>41000u){a->active=0;return;}
  a->distance+=(cur.speed+prev.speed)*dt/7200.0;
  return;
 }
 a->active=0;
 span=dt*(to-prev.speed)/(cur.speed-prev.speed);
 end=elapsed+span;
 if(end>41000.0 || end<=a->start_ms || end-a->start_ms>40000.0)return;
 score->last.sec=(end-a->start_ms)/1000.0;
 score->last.metres=a->distance+(prev.speed+to)*span/7200.0;
 score->last.step_ms=dt>a->step_ms?dt:a->step_ms;
 if(!score->runs || score->last.sec<score->best.sec)score->best=score->last;
 if(score->runs<999999u)score->runs++;
}
static void perf_take(PerfSample cur)
{
 PerfSession *p=&drive_perf;
 unsigned i;
 if(p->count)for(i=0;i<PERF_RANGES;i++)perf_attempt(i,perf_back(0),cur);
 p->samples[p->head]=cur;
 p->head=(p->head+1u)%PERF_HISTORY;
 if(p->count<PERF_HISTORY)p->count++;
}
static void perf_feed(uint32_t now,double speed)
{
 PerfSession *p=&drive_perf;
 PerfSample cur;
 if(!(speed>=0.0 && speed<=400.0)){perf_pause();return;}
 perf_expire(now);
 if(speed>0)p->confirm=0;
 cur.ms=now;cur.speed=speed;
 if(p->count){
  PerfSample held=perf_back(0);
  uint32_t gap=now-held.ms;
  if(gap<10u)return; /* cap accepted reports at 100 Hz */
  if(gap>PERF_GAP){
   /* A small step after a long silence: the speed was steady until shortly before. A greater one: reports were lost. */
   double step=speed-held.speed;
   if(step>PERF_HELD || step<-PERF_HELD)perf_pause();
   else {held.ms=now-PERF_HOLD_MS;perf_take(held);}
  }
 }
 perf_take(cur);
 perf_acceleration(cur);
}
#endif
