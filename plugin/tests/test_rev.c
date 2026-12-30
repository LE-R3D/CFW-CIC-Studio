/* When the rev bar starts to warn, on an engine that speeds up evenly, as the view has it: values each `every` ms, `old` ms late. */
#include "../src/ui.c"
#include <assert.h>
/* ms from the first change of the bar to the moment when the engine is at the red zone, the least and on average over every phase
 * of the reads and of the clock; negative: too late. old_way: up to 0.9.13 the bar went out by a clock of its own, 170 ms on and off. */
static int warned(double rate,unsigned every,unsigned late,unsigned lead,int old_way,int *least)
{
 unsigned phase,n=0;long sum=0;*least=99999;
 for(phase=0;phase<340;phase+=17){
  N57Model m;N57Rev r;N57Red red;uint32_t t,from=20000+phase,read=from-every+phase%every,first=0;int d;
  n57_init(&m,1);m.lead=lead;memset(&r,0,sizeof r);memset(&red,0,sizeof red);
  for(t=from;t<from+20000 && !first;t+=20){
   if(t-read>=every && t>=from+late){read=t;assert(!n57_sample(&m,N57_RPM,(int)(1500+rate*(t-late-from)/1000),t,N57_DEMO));}
   rev_track(&r,&m,t);
   if(!n57_valid(&m,N57_RPM,t))continue;
   if(old_way?m.sample[N57_RPM].value/5100>=0.86 && (t/170&1u):red_out(&red,&r,(float)m.sample[N57_RPM].value/5100,0.86f,r.ahead/5100,t))first=t;
  }
  assert(first);d=(int)(from+(4386-1500)/rate*1000)-(int)first;sum+=d;n++;if(d<*least)*least=d;
 }
 return (int)(sum/(long)n);
}
int main(void)
{
 static const double rate[]={800,1500,2500,4000};unsigned i;N57Model m;N57Rev r;N57Red red;
 for(i=0;i<4;i++){
  int least[3],before=warned(rate[i],160,60,0,1,least),none=warned(rate[i],80,60,0,0,least+1),usual=warned(rate[i],80,60,4,0,least+2);
  printf("%4.0f rpm/s: 0.9.13 %d ms (at worst %d), without a lead %d (%d), with 0.4 s %d (%d)\n",rate[i],before,least[0],none,least[1],usual,least[2]);
  assert(none>=-130 && least[2]>=250 && usual<=460);
 }
 /* steady just below the zone, with some noise: no warning; lifting off or changing up ends it at once */
 n57_init(&m,1);memset(&r,0,sizeof r);memset(&red,0,sizeof red);
 for(i=0;i<200;i++){uint32_t t=20000+i*80;n57_sample(&m,N57_RPM,4250+(i%3)*8,t,N57_DEMO);rev_track(&r,&m,t);assert(!red_out(&red,&r,(float)m.sample[N57_RPM].value/5100,0.86f,r.ahead/5100,t));}
 for(i=0;i<8;i++){uint32_t t=36000+i*80;n57_sample(&m,N57_RPM,4250+i*100,t,N57_DEMO);rev_track(&r,&m,t);}
 assert(red_out(&red,&r,4950/5100.0f,0.86f,r.ahead/5100,36560)==1);
 n57_sample(&m,N57_RPM,4100,36640,N57_DEMO);rev_track(&r,&m,36640);assert(!red_out(&red,&r,4100/5100.0f,0.86f,r.ahead/5100,36640));
 puts("rev warning: even, noisy and falling engine speed OK");return 0;
}
