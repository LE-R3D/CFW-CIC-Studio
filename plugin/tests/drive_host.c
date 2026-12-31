/* Synthetic replies only. A test failure precedes any unrecognized read. */
#include <assert.h>
#include "../src/s2_vehicle.h"
static unsigned icm=0xf0a10,counts,unknown,bad_quality,fault;
static uint32_t now;
uint32_t cfw_time_ms(void){return now;}
void cfw_log(const char *f,...){(void)f;}
static unsigned missing; /* the diagnosis service is not there */
int cfw_car_ready(CfwCarReply *r){memset(r,0,sizeof *r);return missing?-1:0;}
/* E series: only the transfer case answers, by KWP. e_index 0: nothing does. */
static unsigned e_car,e_index,e_silent,e_asked;static unsigned char e_clutch=0x02;
static int e_reply(unsigned ecu,const CfwCarStep *q,CfwCarReply *r)
{
 static const unsigned char torque[]={0x20,0x00},target[]={0x2d,0x00};const unsigned char *b=q->bytes;
 ++e_asked;memset(r,0,sizeof *r);
 if(ecu!=0x19 || !e_index || e_silent || (b[0]==0x22 && b[1]==0xf1))return 2;
 if(q->size==2 && b[0]==0x1a && b[1]==0x80){r->size=20;r->bytes[0]=0x5a;r->bytes[1]=0x80;r->bytes[10]=e_index>>8;r->bytes[11]=e_index;return 0;}
 assert(e_index==0x1230?q->size==3 && b[0]==0x22 && b[1]==0x40 && b[2]>=2 && b[2]<=4:
        (e_index==0x950 || e_index==0xd60) && q->size==2 && b[0]==0x21 && (b[1]==1 || b[1]==8 || b[1]==9));
 r->bytes[0]=b[0]+0x40;memcpy(r->bytes+1,b+1,q->size-1);r->size=q->size+2;
 if(b[q->size-1]==(q->size==3?3:9))memcpy(r->bytes+q->size,torque,2);
 else if(b[q->size-1]==(q->size==3?2:8))memcpy(r->bytes+q->size,target,2);
 else if(q->size==3){r->bytes[3]=e_clutch&15;r->bytes[4]=e_clutch>>4;}
 else r->bytes[2]=e_clutch;
 return 0;
}
int cfw_car_query(unsigned ecu,const CfwCarStep *steps,unsigned count,uint32_t age,uint32_t timeout,CfwCarReply *r)
{
 const uint8_t *q=steps->bytes;unsigned id;
 if(e_car){assert(count==1 && !age);return e_reply(ecu,steps,r);}
 ++counts;
 if(fault==1 && steps->size==2){assert(count==1 && ecu==0x19 && q[0]==0x1a && q[1]==0x80);return -1;} /* only when nothing has ever answered */
 assert(count==1&&steps->size==3&&q[0]==0x22&&!age&&timeout==(q[1]==0xf1?1000:350));
 assert(ecu==0x19||ecu==0x1c);
 r->bytes[0]=0x62;r->bytes[1]=q[1];r->bytes[2]=q[2];r->cached=0;
 if(fault)return fault==1?-1:2;
 if(q[1]==0xf1&&q[2]==0x50){
  id=unknown?(ecu==0x1c?0:0xaaaaaa):(ecu==0x1c?icm:0xf1480);
  r->bytes[3]=id>>16;r->bytes[4]=id>>8;r->bytes[5]=id;r->size=6;return 0;
 }
 assert(!unknown);
 if(ecu==0x1c){assert(q[1]==0xdc&&q[2]==0x12);r->size=4;r->bytes[3]=bad_quality?0xff:6;return 0;}
 assert(q[1]==0x40&&(q[2]==2||q[2]==4));
 r->bytes[3]=10;r->bytes[4]=0x20;
 if(q[2]==4){r->size=5;return 0;}
 r->size=7;r->bytes[5]=bad_quality?0:0x20;r->bytes[6]=0;
 return 0;
}
static void step(S2Reader *s,unsigned delta,int expected)
{
 now+=delta;s2_enable(s,1,now);assert(s2_read_one(s,now)==expected);
}
static void e_series(void)
{
 static const unsigned index[]={0x950,0xd60,0x1230};S2Reader s;unsigned i,k,n;char packet[N57_WIRE_MAX];
 e_car=1;
 for(k=0;k<3;k++){
  memset(&s,0,sizeof s);e_index=index[k];e_clutch=0x02;
  step(&s,0,0);step(&s,400,1);for(i=0;i<2;i++)step(&s,450,1); /* ICM, VTG, then by KWP */
  assert(s.e.unit && s.d.vtg==index[k] && !s.d.dsc && !s.e.f);
  for(i=0;i<3;i++)step(&s,450,1);
  assert(s.d.mask==7 && s.d.mode==320 && s.d.target==450 && s.d.protection==2);
  s2_report(&s.d,packet);assert(!strncmp(packet,"N57/1 DRV 7 0 ",14));
  e_clutch=0x25;for(i=0;i<9;i++){now+=450;s2_enable(&s,1,now);s2_read_one(&s,now);}
  assert(s.d.protection==2*8+5);
  e_clutch=0x0f;s.d.mask&=3u;for(i=0;i<4;i++){now+=450;s2_enable(&s,1,now);s2_read_one(&s,now);}
  assert(!(s.d.mask&4u));e_clutch=2; /* not a state */
  for(i=0;i<200;i++){now+=450;s2_enable(&s,1,now);s2_read_one(&s,now);} /* it identifies itself again after a minute and goes on */
  assert(s.d.mask==7 && s.e.unit);
  e_silent=1;for(i=0;i<12;i++){now+=450;s2_enable(&s,1,now);s2_read_one(&s,now);}
  assert(!s.d.mask && !s.e.unit);
  n=e_asked;for(i=0;i<20;i++){now+=450;s2_enable(&s,1,now);s2_read_one(&s,now);}
  assert(e_asked<=n+2);e_silent=0;
  for(i=0;i<160;i++){now+=450;s2_enable(&s,1,now);s2_read_one(&s,now);}
  assert(s.d.mask==7); /* and comes back */
 }
 /* An index that is not in the list is told and never read; nothing at all is told too. */
 for(k=0;k<2;k++){
  memset(&s,0,sizeof s);e_index=k?0:0xad0;n=e_asked;
  step(&s,0,0);step(&s,400,1);step(&s,450,1);step(&s,450,1);
  for(i=0;i<100;i++){now+=450;s2_enable(&s,1,now);s2_read_one(&s,now);}
  assert(s.d.vtg==(k?S2_NONE:0xad0u) && !s.d.mask && e_asked==n+3);
 }
 e_car=0;
 for(i=0;i<2;i++)for(k=0;k<3;k++){const S2ReadE *q=&s2_e_read[i][k];assert(n57_request_allowed(q->ask,q->n,q->prefix,q->n));}
 {static const unsigned char no[][3]={{0x31,0x20,1},{0x2e,0xf0,0x16},{0x14,0xff,0},{0x21,0x20,0}};
  for(i=0;i<4;i++){unsigned char p[3]={no[i][0]+0x40,no[i][1],no[i][2]};assert(!n57_request_allowed(no[i],i==3?2:3,p,i==3?2:3));}}
}
int main(void)
{
 S2Reader s={0};char packet[N57_WIRE_MAX];unsigned i,n;
 assert(!s2_read_one(&s,now));
 step(&s,0,0);step(&s,399,0);step(&s,1,1);step(&s,299,0);step(&s,1,1);
 for(i=0;i<3;i++)step(&s,300,1);
 assert(s.d.mask==7&&s.d.mode==6&&s.d.target==92&&s.d.protection==1);
 s2_report(&s.d,packet);assert(!strncmp(packet,"N57/1 DRV 7 ",12));
 {S2Reader f={0};icm=0x123456;step(&f,0,0);step(&f,400,1);step(&f,650,1);step(&f,650,1);assert(f.known[0] && (f.d.mask&1) && f.d.dsc==0x123456);icm=0xf0a10;} /* any index of the ICM */
 bad_quality=1;
 for(i=0;i<4;i++)step(&s,650,1);
 assert(s.d.mask==4);
 bad_quality=0;fault=2;
 for(i=0;i<4;i++)step(&s,650,1);
 assert(!s.d.mask&&s.blocked[0]&&s.blocked[1]);
 fault=0;step(&s,650,0);s2_enable(&s,0,now);now+=65000;assert(!s2_read_one(&s,now));
 memset(&s,0,sizeof s);n=counts;unknown=1;
 step(&s,10,0);step(&s,420,1);step(&s,650,1);step(&s,650,0);
 assert(!s.d.mask&&counts==n+2);unknown=0;
 /* A connection that fails, and no service at all: nothing is shown and nothing insists. */
 memset(&s,0,sizeof s);n=counts;fault=1;
 step(&s,10,0);step(&s,420,1);step(&s,650,1);step(&s,650,1);step(&s,650,0);assert(!s.d.mask&&s.d.vtg==S2_NONE&&counts==n+3);fault=0;
 memset(&s,0,sizeof s);n=counts;missing=1;
 step(&s,10,0);step(&s,420,1);step(&s,650,1);step(&s,650,1);step(&s,650,0);assert(!s.d.mask&&counts==n);missing=0;
 /* The gate that every request of the profile goes through refuses anything else. */
 {
  static const unsigned char write[]={0x2e,0xdb,0xe1},prefix[]={0x6e,0xdb,0xe1};N57Response r;
  memset(&s,0,sizeof s);n=counts;assert(!s2_query(&s,0,write,prefix,&r)&&counts==n);
  for(i=0;i<S2_READS;i++)assert(n57_request_allowed(s2_read[i].ask,3,s2_read[i].prefix,3));
  for(i=0;i<2;i++)assert(n57_request_allowed(s2_unit[i].ask,3,s2_unit[i].prefix,3));
 }
 memset(&s,0,sizeof s);step(&s,100,0);now+=2000;assert(!s2_read_one(&s,now)&&!s.open);
 e_series();
 puts("S2 read-only profiles: dwell, cadence, inactive, identity, quality, expiry and failure gating, read-only gate OK");
 return 0;
}
