/* S2, F-series read-only observation of the ICM and the VTG.
 * What is asked is only in profiles/s2/xdrive.profile, as the engine reads are in theirs. The requests go
 * through N57Session, so n57_request_allowed() has the last word. Called only by the collector job.
 * One bounded read per turn. Never set a mode, clear faults, switch sessions or scan other addresses.
 * The transfer case of the E series, xdrive-e.profile, is asked only when none of the two has ever answered: a car of the F series
 * gets the requests it always got. */
#ifndef STUDIO_VEHICLE_H
#define STUDIO_VEHICLE_H
#include "n57/core.h"
#include "n57/diag.h"
#include <cicfw/app.h>
#include <stdio.h>
#include <string.h>
#define S2_WATCH (1ULL<<62)
#define S2_REPLY_MS 350u
#define S2_IDENT_MS 1000u    /* the first answer of a unit may take longer, as for the engine */
typedef struct {unsigned target;unsigned char ask[3],prefix[3];unsigned ids,id[6]; /* ids 0: any index */} S2Unit;
typedef struct {
 unsigned unit;unsigned char ask[3],prefix[3];
 unsigned size,offset,width,mask;int add;unsigned top; /* top: greatest accepted value, 0 = any */
 unsigned quality,expected;                            /* offset 0 = the reply has none */
} S2Read;
#include "../profiles/s2/xdrive.inc"
typedef struct {unsigned char ask[3],prefix[3];unsigned n,low,high;} S2ReadE;
#include "../profiles/s2/xdrive-e.inc"
#define S2_READS 3u
#define S2_PACE_MS 450u    /* between two questions */
#define S2_FILL_MS 300u    /* the same, while the page still waits for its first values and the unit answers */
typedef struct {
 S2Drive d; unsigned open,next,known[2],blocked[2],failed[2],slot;
 uint32_t first,last,identity[2],attempt[2],request;
 unsigned told[2];         /* index + 1 in the log */
 N57Session link[2];
 /* E series: f = a unit of the F series has answered, which rules it out; unit = 1 + row of the tables once it is known */
 struct {unsigned f,unit,failed,slot,told,miss[3];uint32_t identity,attempt,rest[3];N57Session link;} e;
} S2Reader;
static int s2_id_allowed(unsigned k,unsigned x)
{
 unsigned i;
 if(!s2_unit[k].ids)return x!=0;
 for(i=0;i<s2_unit[k].ids;i++)if(x==s2_unit[k].id[i])return 1;
 return 0;
}
static void s2_enable(S2Reader *s,int on,uint32_t now)
{
 s->request=now;
 if(!on){s->open=0;return;}
 if(!s->open){s->open=1;s->first=now;s->slot=0;}
}
/* The connection belongs to CFW: opening one of these sessions only checks that the service is there. */
static int s2_ask(N57Session *link,unsigned target,const unsigned char *ask,const unsigned char *prefix,unsigned n,unsigned ms,N57Response *r)
{
 memset(r,0,sizeof *r);
 if(!link->opened){
  n57_session_init(link);
  if(n57_session_open_car(link,target))return 0;
 }
 link->response_ms=ms;
 return !n57_session_query(link,ask,n,prefix,n,r);
}
static int s2_query(S2Reader *s,unsigned k,const unsigned char ask[3],const unsigned char prefix[3],N57Response *r)
{return s2_ask(&s->link[k],s2_unit[k].target,ask,prefix,3,ask==s2_unit[k].ask?S2_IDENT_MS:S2_REPLY_MS,r);}
/* The value of a complete reply. 0 = wrong size, quality or range. */
static int s2_value(const S2Read *q,const N57Response *r,int *out)
{
 unsigned v;
 if(r->size!=q->size || (q->quality && r->bytes[q->quality]!=q->expected))return 0;
 v=r->bytes[q->offset];if(q->width==2)v=v*256u+r->bytes[q->offset+1];
 v&=q->mask;
 if(q->mask && !(q->mask&(q->mask-1u)))v=!!v; /* a single bit */
 if(q->top && v>q->top)return 0;
 *out=(int)v+q->add;return 1;
}
/* E series: one request to the transfer case, by KWP. d.mode is the torque of the front axle, d.protection the clutch: 8 times the
 * fault and the state. The index has 16 bits, those of the F series 24: that tells the view which of them it is. */
static int s2_e_one(S2Reader *s,uint32_t now)
{
 static const unsigned char ask[]={0x1a,0x80},prefix[]={0x5a,0x80};
 static N57Response r;
 const S2ReadE *q;unsigned i,j=0,index;int ok,state,fault;
 if(!s->e.unit || now-s->e.identity>=60000u){
  if(s->e.attempt && now-s->e.attempt<60000u)return 0;
  ok=s2_ask(&s->e.link,S2_E_TARGET,ask,prefix,2,S2_IDENT_MS,&r);
  s->next=1;s->last=s->e.attempt=cfw_time_ms();if(!s->e.attempt)s->e.attempt=1;
  s->e.unit=0;index=ok && r.size>=14?r.bytes[10]*256u+r.bytes[11]:0u;
  if(index)for(i=0;i<2;i++)if(index==s2_e_index[i][0] || index==s2_e_index[i][1])s->e.unit=i+1;
  if(s->e.told!=index+1u){
   s->e.told=index+1u;
   cfw_log("xdrive: E series VTG index=%04X %s",index,!index?ok?"not understood":"no answer":s->e.unit?"known":"not in the list");
  }
  s->d.vtg=index?index:S2_NONE;
  if(s->e.unit){s->e.identity=s->last;s->e.failed=s->e.attempt=0;}else {s->d.mask=0;s->d.mode=s->d.protection=0;}
  return 1;
 }
 for(i=0;i<3;i++){
  j=s->e.slot++%3u;
  if(s->e.miss[j]>=2 && now-s->e.rest[j]<60000u)continue; /* a value that this unit does not give */
  if((s->d.mask&(1u<<j)) && now-s->d.when[j]<(j==2?2400u:900u))continue;
  break;
 }
 if(i==3)return 0;
 q=&s2_e_read[s->e.unit-1][j];
 ok=s2_ask(&s->e.link,S2_E_TARGET,q->ask,q->prefix,q->n,S2_REPLY_MS,&r);
 s->next=1;s->last=cfw_time_ms();s->d.mask&=~(1u<<j);
 if(!ok){
  if(!s->e.miss[j])cfw_log("xdrive: %02X%02X%02X no value, nrc=%02X",q->ask[0],q->ask[1],q->ask[2],r.nrc&255u);
  s->e.miss[j]++;s->e.rest[j]=s->last;
  if(++s->e.failed>=3){s->e.unit=0;s->e.attempt=s->last?s->last:1;s->d.mask=0;memset(s->e.miss,0,sizeof s->e.miss);} /* it went away */
  return 1;
 }
 s->e.failed=s->e.miss[j]=0;
 if(r.size<q->low || r.size>q->high)return 1;
 if(j<2){
  int torque=(int)((r.bytes[q->n]*256u+r.bytes[q->n+1])*10u/256u);
  if(j)s->d.target=torque;else s->d.mode=torque;
 }else{
  state=q->n==2?r.bytes[2]&15:r.bytes[3];fault=q->n==2?r.bytes[2]>>4:r.bytes[4];
  if(state>7 || fault>7)return 1;
  s->d.protection=fault*8+state;
 }
 s->d.mask|=1u<<j;s->d.when[j]=s->last;
 return 1;
}
static int s2_read_one(S2Reader *s,uint32_t now)
{
 static N57Response r;
 int *const field[S2_READS]={&s->d.mode,&s->d.target,&s->d.protection};
 unsigned k,i,j=0,ok,index;
 if(!s->open)return 0;
 if(now-s->request>1800u){s->open=0;return 0;}
 if(now-s->first<400u || (s->next&&now-s->last<(s->d.mask==7u || now-s->first>5000u || s->failed[0] || s->failed[1] || s->blocked[0] || s->blocked[1]?S2_PACE_MS:S2_FILL_MS)))return 0;
 if(s->e.unit)return s2_e_one(s,now);
 for(k=0;k<2;k++){
  if(s->blocked[k] && now-s->attempt[k]<60000u)continue;
  if(s->known[k] && now-s->identity[k]<60000u)continue;
  ok=s2_query(s,k,s2_unit[k].ask,s2_unit[k].prefix,&r);
  s->next=1;s->last=s->attempt[k]=cfw_time_ms();
  s->known[k]=0;s->blocked[k]=1;s->d.mask&=k?1u:6u;
  index=ok && r.size==6?
   (unsigned)r.bytes[3]*65536u+(unsigned)r.bytes[4]*256u+r.bytes[5]:0u;
  if(!k)s->d.dsc=index;else if(index || s->e.f || !s->e.told)s->d.vtg=index; /* what is known of an E series stays */
  if(index)s->e.f=1;
  if(s->told[k]!=index+1u){
   s->told[k]=index+1u;
   cfw_log("xdrive: %s index=%06X %s",k?"VTG":"ICM",index,!index?ok?"not understood":"no answer":s2_id_allowed(k,index)?"known":"not in the list");
  }
  if(s2_id_allowed(k,index)){
   s->identity[k]=s->last;s->known[k]=1;s->blocked[k]=s->failed[k]=0;
  }
  return 1;
 }
 if(!s->e.f)return s2_e_one(s,now);
 for(i=0;i<S2_READS;i++){
  j=s->slot++%S2_READS;k=s2_read[j].unit;
  if(s->blocked[k]||!s->known[k]||now-s->identity[k]>=60000u)continue;
  if(!s2_id_allowed(k,k?s->d.vtg:s->d.dsc))continue;
  if((s->d.mask&(1u<<j))&&now-s->d.when[j]<(j?2400u:900u))continue;
  break;
 }
 if(i==S2_READS)return 0;
 ok=s2_query(s,k,s2_read[j].ask,s2_read[j].prefix,&r);
 s->next=1;s->last=cfw_time_ms();s->d.mask&=~(1u<<j);
 if(!ok){
  if(!s->failed[k])cfw_log("xdrive: %02X%02X%02X no value, nrc=%02X",s2_read[j].ask[0],s2_read[j].ask[1],s2_read[j].ask[2],r.nrc&255u);
  if(++s->failed[k]>=2){s->blocked[k]=1;s->known[k]=0;s->attempt[k]=s->last;s->d.mask&=k?1u:6u;}
  return 1;
 }
 s->failed[k]=0;
 if(s2_value(&s2_read[j],&r,field[j])){s->d.mask|=1u<<j;s->d.when[j]=s->last;}
 return 1;
}
static void s2_report(const S2Drive *d,char out[N57_WIRE_MAX])
{
 snprintf(out,N57_WIRE_MAX,"N57/1 DRV %u %u %u %d %d %d %lu %lu %lu",d->mask,d->dsc,d->vtg,
  d->mode,d->target,d->protection,(unsigned long)d->when[0],(unsigned long)d->when[1],
  (unsigned long)d->when[2]);
}
#endif
