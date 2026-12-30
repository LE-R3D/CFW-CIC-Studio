/* The needle between the values of the ECU: how even its speed is and how far behind. Host only. */
#define N57_GLIDE_TEST
#include "../src/ui.c"
#include <assert.h>
static float old_at;static uint32_t old_t; /* as in 0.9.12: a part of the way that is left, by time */
static float before(float to,uint32_t now){float dt=(float)(now-old_t),step;old_t=now;step=(to-old_at)*dt/(dt+75);old_at=step>0.0012f || step<-0.0012f?old_at+step:to;return old_at;}
/* A value that rises evenly from 0 to 1 in 4 s, read each `every` ms, give or take `late`, and drawn each 33 ms. Result: how much the speed changes, in parts of it. */
static float uneven(int new_way,unsigned every,unsigned late,float *behind)
{
 static N57Glide g;uint32_t t,stamp=0,next=0;float to=0,last=0,mean=1.0f/4000*33,sum=0,back=0;unsigned n=0,k=0;
 memset(&g,0,sizeof g);old_at=0;old_t=0;
 for(t=0;t<4000;t+=33){
  float at,d;
  if(t>=next){stamp=next;to=(float)stamp/4000;next+=every+(k++%3u==0?late:k%3u==0?(unsigned)-(int)late:0);}
  at=new_way?glide(&g,to,stamp+1u,t,!t):before(to,t);d=at-last;last=at;
  if(t>1000){sum+=(d-mean)*(d-mean);back+=(float)t/4000-at;n++;}
 }
 *behind=back/(float)n*4000;return (float)__builtin_sqrt(sum/(float)n)/mean;
}
int main(void)
{
 static const unsigned t[][2]={{100,0},{162,0},{162,40},{250,60}};unsigned i;N57Glide g;uint32_t now;
 setvbuf(stdout,0,_IONBF,0);
 for(i=0;i<4;i++){
  float a,b,x=uneven(0,t[i][0],t[i][1],&a),y=uneven(1,t[i][0],t[i][1],&b);
  printf("a value each %u ms +-%u: speed varies by %.0f %% before, %.0f %% now; behind the engine by %.0f ms before, %.0f ms now\n",t[i][0],t[i][1],100.0*x,100.0*y,(double)a,(double)b);
  assert(y<x/2 && y<0.35f && b<2.2f*(float)t[i][0]);
 }
 memset(&g,0,sizeof g);assert(glide(&g,0.5f,1,1000,0)==0.5f); /* the first value is shown at once */
 for(now=1033;now<2500;now+=33)glide(&g,0.8f,2,now,0);
 assert(g.at==0.8f);                                          /* it ends where it has to, and never beyond */
 for(now=2500;now<4000;now+=20){float at=glide(&g,0.2f,3,now,0);assert(at<=0.8f && at>=0.2f);}
 assert(g.at==0.2f && glide(&g,0.9f,3,4000,1)==0.9f);puts("needle: even, on time, no overshoot OK");return 0;
}
