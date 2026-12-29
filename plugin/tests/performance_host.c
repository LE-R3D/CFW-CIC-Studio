/* Standalone Linux/macOS test. No CFW or LVGL dependency. */
#include "../src/performance.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>
#define CLOSE(a,b) assert(fabs((a)-(b))<1e-5)
static void ramp(uint32_t t,unsigned n,double first,double last)
{
 unsigned i;
 /* Rising profile sampled at 5 Hz. Its first moving sample exceeds the
  * 3 km/h standstill band, so the exact launch time can be recovered. */
 for(i=0;i<=n;i+=(last>first?2u:1u))perf_feed(t+i*100u,first+(last-first)*i/n);
}
int main(void)
{
 PerfSession *p=&drive_perf;
 unsigned i;
 perf_reset();
 ramp(0,100,0,200);
 for(i=0;i<4;i++)assert(p->scores[i].runs==1);
 CLOSE(p->scores[0].last.sec,5);
 CLOSE(p->scores[0].last.metres,250.0/3.6);
 CLOSE(p->scores[1].best.sec,5);
 CLOSE(p->scores[2].best.sec,2);
 CLOSE(p->scores[3].best.sec,10);
 CLOSE(p->positive,20.0/3.6);
 ramp(10000,80,200,0);
 for(i=4;i<8;i++)assert(p->scores[i].runs==1);
 CLOSE(p->scores[4].best.sec,4);
 CLOSE(p->scores[4].best.metres,200.0/3.6);
 CLOSE(p->scores[5].best.metres,600.0/3.6);
 CLOSE(p->scores[6].best.sec,3.2);
 CLOSE(p->scores[7].best.sec,5.2);
 CLOSE(p->negative,-25.0/3.6);
 ramp(18000,60,0,100);ramp(24000,50,100,0);
 assert(p->scores[4].runs==2);
 CLOSE(p->scores[4].last.sec,5);CLOSE(p->scores[4].best.sec,4);
 CLOSE(p->scores[0].last.sec,6);CLOSE(p->scores[0].best.sec,5);
 perf_expire(32001);assert(p->count && !p->have_accel && p->scores[4].runs==2);
 perf_reset();
 perf_feed(0,115);perf_feed(1000,90);perf_feed(2000,65);perf_feed(3000,40);
 perf_feed(4000,15);perf_feed(4600,0);
 CLOSE(p->scores[4].last.sec,4);CLOSE(p->scores[4].last.metres,200.0/3.6);
 assert(p->scores[4].last.step_ms==1000);
 perf_reset();
 perf_feed(0,100);perf_feed(500,60);perf_feed(1000,65);perf_feed(1500,0);
 assert(!p->scores[4].runs); /* speed went up again */
 perf_feed(2000,100);perf_feed(2500,60);perf_feed(5501,0);assert(!p->scores[4].runs);
 perf_feed(5600,100);perf_feed(5800,60);perf_feed(6000,NAN);perf_feed(6200,0);
 assert(!p->scores[4].runs);
 perf_feed(6400,100);perf_feed(6500,60);perf_feed(6600,1);assert(!p->scores[4].runs);
 perf_pause();perf_feed(6700,0);perf_feed(6800,110);assert(!p->scores[0].runs);
 perf_reset();ramp(0,450,0,100);assert(!p->scores[0].runs);
 perf_reset();ramp(UINT32_MAX-2300u,50,0,100);
 CLOSE(p->scores[0].last.sec,5);
 perf_reset();perf_feed(0,1);perf_feed(250,10);perf_feed(600,24);
 CLOSE(p->accel,(24-4.6)/1.8);
 perf_reset();perf_feed(0,30);perf_feed(1000,12);CLOSE(p->accel,-5);
 perf_feed(2000,450);assert(!p->count);
 perf_reset();for(i=0;i<=2500;i++)perf_feed(10*i,0.04*i);
 /* At 100 Hz, 0 to 3 km/h is treated as rest for 0.75 s. */
 CLOSE(p->scores[0].last.sec,25.0-0.75);CLOSE(p->accel,4.0/3.6);
 /* Speed reported only when it changes: a stop of a minute, then a launch; steady at 80, then to 120. */
 perf_reset();perf_feed(0,0);
 for(i=1;i<=50;i++)perf_feed(60000+i*100u,2.0*i);
 assert(p->scores[0].runs==1 && fabs(p->scores[0].last.sec-5)<0.15);
 perf_reset();perf_feed(0,80);
 for(i=1;i<=40;i++)perf_feed(20000+i*100u,80+i);
 assert(p->scores[2].runs==1 && fabs(p->scores[2].last.sec-4)<0.3);
 perf_reset();perf_feed(0,0);perf_feed(5000,60);perf_feed(5500,110);assert(!p->scores[0].runs); /* reports were lost */
 puts("8 ranges, g, distance, interpolation, invalid reports, gaps, resets, rollover OK");
 return 0;
}
