/* Synthetic replies only. A test failure precedes any unrecognized read. */
#include <assert.h>
#include "../src/s2_vehicle.h"
static unsigned dsc=0xf1620,counts,unknown,bad_quality,fault;
static uint32_t now;
uint32_t cfw_time_ms(void){return now;}
void cfw_log(const char *f,...){(void)f;}
static unsigned missing; /* the diagnosis service is not there */
int cfw_car_ready(CfwCarReply *r){memset(r,0,sizeof *r);return missing?-1:0;}
int cfw_car_query(unsigned ecu,const CfwCarStep *steps,unsigned count,uint32_t age,uint32_t timeout,CfwCarReply *r)
{
 const uint8_t *q=steps->bytes;unsigned id;
 ++counts;
 assert(count==1&&steps->size==3&&q[0]==0x22&&!age&&timeout==(q[1]==0xf1?1000:350));
 assert(ecu==0x19||ecu==0x29);
 r->bytes[0]=0x62;r->bytes[1]=q[1];r->bytes[2]=q[2];r->cached=0;
 if(fault)return fault==1?-1:2;
 if(q[1]==0xf1&&q[2]==0x50){
  id=unknown?0xaaaaaa:(ecu==0x29?dsc:0xf1480);
  r->bytes[3]=id>>16;r->bytes[4]=id>>8;r->bytes[5]=id;r->size=6;return 0;
 }
 assert(!unknown);
 if(ecu==0x29){assert(q[1]==0xdb&&q[2]==0xe1);r->size=4;r->bytes[3]=bad_quality?2:1;return 0;}
 assert(q[1]==0x40&&q[2]>=2&&q[2]<=4);
 r->bytes[3]=10;r->bytes[4]=0x20;
 if(q[2]==4){r->size=5;return 0;}
 r->size=q[2]==2?7:6;r->bytes[5]=bad_quality?0:(q[2]==2?0x20:1);r->bytes[6]=0;
 return 0;
}
static void step(S2Reader *s,unsigned delta,int expected)
{
 now+=delta;s2_enable(s,1,now);assert(s2_read_one(s,now)==expected);
}
int main(void)
{
 S2Reader s={0};char packet[N57_WIRE_MAX];unsigned i,n;
 assert(!s2_read_one(&s,now));
 step(&s,0,0);step(&s,399,0);step(&s,1,1);step(&s,649,0);step(&s,1,1);
 for(i=0;i<4;i++)step(&s,650,1);
 assert(s.d.mask==15&&s.d.mode==1&&s.d.target==92&&s.d.actual==92&&s.d.protection==1);
 s2_report(&s.d,packet);assert(!strncmp(packet,"N57/1 DRV 15 ",13));
 {S2Reader f={0};dsc=0xf1060;step(&f,0,0);step(&f,400,1);step(&f,650,1);step(&f,650,1);assert(f.known[0] && (f.d.mask&1) && f.d.dsc==0xf1060);dsc=0xf1620;} /* F10, F11 */
 bad_quality=1;
 for(i=0;i<4;i++)step(&s,650,1);
 assert(s.d.mask==8);
 bad_quality=0;fault=2;
 for(i=0;i<4;i++)step(&s,650,1);
 assert(!s.d.mask&&s.blocked[0]&&s.blocked[1]);
 fault=0;step(&s,650,0);s2_enable(&s,0,now);now+=65000;assert(!s2_read_one(&s,now));
 memset(&s,0,sizeof s);n=counts;unknown=1;
 step(&s,10,0);step(&s,420,1);step(&s,650,1);step(&s,650,0);
 assert(!s.d.mask&&counts==n+2);unknown=0;
 /* A connection that fails, and no service at all: nothing is shown and nothing insists. */
 memset(&s,0,sizeof s);n=counts;fault=1;
 step(&s,10,0);step(&s,420,1);step(&s,650,1);step(&s,650,0);assert(!s.d.mask&&counts==n+2);fault=0;
 memset(&s,0,sizeof s);n=counts;missing=1;
 step(&s,10,0);step(&s,420,1);step(&s,650,1);step(&s,650,0);assert(!s.d.mask&&counts==n);missing=0;
 /* The gate that every request of the profile goes through refuses anything else. */
 {
  static const unsigned char write[]={0x2e,0xdb,0xe1},prefix[]={0x6e,0xdb,0xe1};N57Response r;
  memset(&s,0,sizeof s);n=counts;assert(!s2_query(&s,0,write,prefix,&r)&&counts==n);
  for(i=0;i<4;i++)assert(n57_request_allowed(s2_read[i].ask,3,s2_read[i].prefix,3));
  for(i=0;i<2;i++)assert(n57_request_allowed(s2_unit[i].ask,3,s2_unit[i].prefix,3));
 }
 memset(&s,0,sizeof s);step(&s,100,0);now+=2000;assert(!s2_read_one(&s,now)&&!s.open);
 puts("S2 read-only profiles: dwell, cadence, inactive, identity, quality, expiry and failure gating, read-only gate OK");
 return 0;
}
