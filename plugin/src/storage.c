#include "n57/storage.h"
#include <cicfw/app.h>
#include <stdio.h>
#include <string.h>
#define SETTINGS "settings.ini"
#define INDEX "logs.txt"
#define HEADER "time_ms,signal,value,unit,source,quality\n"

static const char *const languages[N57_LANGUAGES]={"en","es","fr","de","it","nl","pt","pl"};
int n57_settings_load(N57Model *m)
{
 char text[256];unsigned version,cv,a,b,c,layout=0,night=0,eco=0,lead=4,tongue=0;double x=0,y=0,z=0;int used=0,more=0;
 long n=cfw_file_read(CFW_DATA,SETTINGS,0,text,sizeof text-1u);
 if(n<=0)return -1;
 text[n]=0;
 if(sscanf(text,"N57SETTINGS %u units_cv %u favorites %u %u %u %n",&version,&cv,&a,&b,&c,&used)!=5 || !used ||
    version<1 || version>7 || cv>1 || a>=N57_SIGNALS || b>=N57_SIGNALS || c>=N57_SIGNALS)return -1;
 if(version>=2){
  if(sscanf(text+used,"limits %lf %lf %lf %n",&x,&y,&z,&more)!=3 || !more ||
     x!=x || y!=y || z!=z || x<0 || x>180 || y<0 || y>180 || z<0 || z>4)return -1;
  used+=more;more=0;
 }
 if(version>=3){
  if(sscanf(text+used,"layout %u %n",&layout,&more)!=1 || !more || layout>=N57_LAYOUTS)return -1;
  used+=more;more=0;
 }
 if(version>=4){
  if(sscanf(text+used,"night %u %n",&night,&more)!=1 || !more || night>1)return -1;
  used+=more;more=0;
 }
 if(version>=5){
  if(sscanf(text+used,"eco %u %n",&eco,&more)!=1 || !more || eco>1)return -1;
  used+=more;
 }
 if(version>=6){
  more=0;if(sscanf(text+used,"lead %u %n",&lead,&more)!=1 || !more || lead>8 || lead%2u)return -1;
  used+=more;
 }
 if(version==7){
  char code[3]="";
  more=0;if(sscanf(text+used,"language %2s %n",code,&more)!=1 || !more)return -1;
  for(tongue=N57_LANGUAGES;tongue && strcmp(code,languages[tongue-1u]);tongue--){} /* of a later version: as the CIC */
  used+=more;
 }
 if(text[used])return -1;
 m->tongue=tongue;m->units_cv=cv;m->favorites[0]=a;m->favorites[1]=b;m->favorites[2]=c;
 m->limits[0]=x;m->limits[1]=y;m->limits[2]=z;m->layout=layout;m->night=night;m->eco=eco;m->lead=lead;return 0;
}
/* Versions 4 to 7 only when they say something new, so that an earlier build still reads the file. */
int n57_settings_save(const N57Model *m)
{
 char text[256],lead[32]="";unsigned v=m->tongue && m->tongue<=N57_LANGUAGES?7u:m->lead!=4u?6u:m->eco?5u:m->night?4u:3u;int n;
 if(v>=6u)sprintf(lead,"lead %u\n",m->lead%10u);
 if(v==7u)sprintf(lead+strlen(lead),"language %s\n",languages[m->tongue-1u]);
 n=snprintf(text,sizeof text,"N57SETTINGS %u\nunits_cv %u\nfavorites %u %u %u\nlimits %.2f %.2f %.2f\nlayout %u\n%s%s%s",v,m->units_cv,
                m->favorites[0],m->favorites[1],m->favorites[2],m->limits[0],m->limits[1],m->limits[2],m->layout,v<4u?"":m->night?"night 1\n":"night 0\n",v<5u?"":m->eco?"eco 1\n":"eco 0\n",lead);
 return n<=0 || (size_t)n>=sizeof text?-1:cfw_file_write(CFW_DATA,SETTINGS,text,(uint32_t)n);
}
#define SCREENS "screens.txt"
#define SECOND "screens-2.txt"
#define CHOICE "screens-set.txt"
static char file[N57_SCREENS_BYTES+1u]; /* one byte more shows that the file is too large */
static int screens_read(int where,const char *name,N57Screens *s,unsigned *line,long *n)
{
 long got;
 for(*n=0;;){ /* in parts, as the logs */
  uint32_t left=(uint32_t)(sizeof file-(size_t)*n),part=left<32768u?left:32768u;
  got=part?cfw_file_read(where,name,(uint32_t)*n,file+*n,part):0;
  if(got<0 && !*n){memset(s,0,sizeof *s);return -1;}
  if(got<=0)break;
  *n+=got;if((uint32_t)got<part)break;
 }
 return n57_screens_parse(file,(size_t)*n,s,line);
}
static const char *const own[2]={SCREENS,SECOND}; /* the imported ones have the same two names, in the data folder */
static unsigned kept(void)
{
 return (cfw_file_size(CFW_DATA,SCREENS)>=0?1u:0u)|(cfw_file_size(CFW_DATA,SECOND)>=0?2u:0u);
}
/* Without a choice: the first imported file if there is one, as always, else the first of the app. */
unsigned n57_screens_set(unsigned *imported)
{
 char c=0;unsigned mine=kept();
 if(imported)*imported=mine;
 if(cfw_file_read(CFW_DATA,CHOICE,0,&c,1)==1 && c>='0' && c<='3' && n57_set_there(mine,(unsigned)(c-'0')))return (unsigned)(c-'0');
 return mine&1u?2u:mine?3u:0u;
}
int n57_screens_choose(unsigned set)
{
 char c=(char)('0'+set);
 return set>=N57_SETS || cfw_file_write(CFW_DATA,CHOICE,&c,1)?-2:0;
}
int n57_screens_load(N57Screens *s,unsigned *line)
{
 long n;unsigned set=n57_screens_set(NULL);
 int rc=set>=2u?screens_read(CFW_DATA,own[set-2u],s,line,&n):set?screens_read(CFW_ASSET,SECOND,s,line,&n):-1;
 return rc==-1?screens_read(CFW_ASSET,SCREENS,s,line,&n):rc;
}
/* What screens_read left in file[], in the data folder. */
static int screens_keep(const char *name,long n)
{
 uint32_t at=(uint32_t)(n<32768?n:32768);
 if(cfw_file_write(CFW_DATA,name,file,at))return -2;
 while((long)at<n){
  uint32_t part=(uint32_t)n-at<32768u?(uint32_t)n-at:32768u;
  if(cfw_file_append(CFW_DATA,name,file+at,part)){cfw_file_remove(CFW_DATA,name);return -2;} /* half a file is worse than the usual screens */
  at+=part;
 }
 return 0;
}
/* Every file on the drive is checked before the first one is kept. The first one goes last: it is the one to show, so it stays in *s. */
int n57_screens_import(N57Screens *s,unsigned *line,unsigned *taken)
{
 unsigned i,there=0,alerts=0;double alert[3]={0,0,0};long n;int rc;
 *taken=0;
 for(i=0;i<2;i++){
  rc=screens_read(CFW_USB,own[i],s,line,&n);
  if(rc==-1)continue;
  if(rc){*taken=1u<<i;return rc;}
  there|=1u<<i;
 }
 if(!there)return -1;
 for(i=2;i--;)if(there>>i&1u){
  unsigned k;
  rc=screens_read(CFW_USB,own[i],s,line,&n);if(!rc)rc=screens_keep(own[i],n);
  if(rc){*taken=1u<<i;memset(s,0,sizeof *s);return rc==-1?-2:rc;} /* -1: the drive went away meanwhile */
  for(k=0;k<3;k++)if(s->alerts>>k&1u){alerts|=1u<<k;alert[k]=s->alert[k];}
 }
 s->alerts=alerts;memcpy(s->alert,alert,sizeof alert); /* the warnings are of the car, not of a file: both count, the first one wins */
 *taken=there;return n57_screens_choose(there&1u?2u:3u);
}
int n57_screens_reset(void)
{
 unsigned i,mine=kept();int rc=0;
 for(i=0;i<2;i++)if(mine>>i&1u && cfw_file_remove(CFW_DATA,own[i]))rc=-2;
 return rc;
}
static void name_of(char out[32],unsigned index){snprintf(out,32,"session-%08u.csv",index);}
static int index_read(unsigned *first,unsigned *last)
{
 char text[48];long n=cfw_file_read(CFW_DATA,INDEX,0,text,sizeof text-1u);
 *first=1;*last=0;
 if(n<=0)return -1;
 text[n]=0;
 if(sscanf(text,"%u %u",first,last)!=2 || !*first || *last>99999998u || *first>*last+1u){*first=1;*last=0;return -1;}
 return 0;
}
static int index_write(const N57Log *l)
{
 char text[48];int n=snprintf(text,sizeof text,"%u %u\n",l->first,l->index);
 return cfw_file_write(CFW_DATA,INDEX,text,(uint32_t)n);
}
/* The oldest files go when all of them take more than the total. */
static int prune(N57Log *l)
{
 char name[32];long n;
 if(l->older+l->bytes<=l->total)return 0;
 while(l->older+l->bytes>l->total){
  if(l->first>=l->index)return -1;
  name_of(name,l->first);n=cfw_file_size(CFW_DATA,name);
  if(n>=0 && cfw_file_remove(CFW_DATA,name))return -1;
  l->first++;l->older-=n>0 && (unsigned)n<l->older?(unsigned)n:n>0?l->older:0u;
 }
 return index_write(l);
}
static int flush(N57Log *l)
{
 char name[32];
 if(!l->used)return 0;
 name_of(name,l->index);
 if(cfw_file_append(CFW_DATA,name,l->text,l->used))return -1;
 l->used=0;return prune(l);
}
static int next_file(N57Log *l)
{
 char name[32];
 if(flush(l))return -1;
 l->older+=l->bytes;l->bytes=0;
 for(;;){ /* never over a log that the index does not know */
  long n;
  if(l->index>=99999999u)return -1;
  name_of(name,++l->index);n=cfw_file_size(CFW_DATA,name);
  if(n<0)break;
  l->older+=(unsigned)n;
 }
 if(cfw_file_write(CFW_DATA,name,HEADER,sizeof HEADER-1u) || index_write(l))return -1;
 l->bytes=sizeof HEADER-1u;return prune(l);
}
static int add(N57Log *l,const char *row,int n)
{
 if(l->bytes+(unsigned)n>l->limit && next_file(l))return -1;
 if(l->used+(unsigned)n>sizeof l->text && flush(l))return -1;
 memcpy(l->text+l->used,row,(size_t)n);l->used+=(unsigned)n;l->bytes+=(unsigned)n;return 0;
}
static int fail(N57Log *l){l->failed=1;l->open=0;l->used=0;return -1;}
int n57_log_open(N57Log *l,unsigned limit,unsigned total)
{
 unsigned i;char name[32];
 memset(l,0,sizeof *l);
 if(limit<128 || limit>10000000u || total<limit || total>100000000u)return -1;
 l->limit=limit;l->total=total;
 index_read(&l->first,&l->index);
 for(i=l->first;i<=l->index;i++){long n;name_of(name,i);n=cfw_file_size(CFW_DATA,name);if(n>0)l->older+=(unsigned)n;}
 if(next_file(l))return fail(l);
 l->open=1;return 0;
}
int n57_log_write(N57Log *l,const N57Model *m,uint32_t now)
{
 unsigned i;char row[160];int n;
 if(!l->open || l->failed)return -1;
 for(i=0;i<N57_SIGNALS;i++){
  if(n57_valid(m,i,now))n=snprintf(row,sizeof row,"%lu,%u,%.9g,%s,%u,%u\n",(unsigned long)now,i,
                 m->sample[i].value,n57_definition[i].unit,m->sample[i].source,(unsigned)N57_VALID);
  else n=snprintf(row,sizeof row,"%lu,%u,,%s,%u,0\n",(unsigned long)now,i,n57_definition[i].unit,m->sample[i].source);
  if(n<0 || (size_t)n>=sizeof row || add(l,row,n))return fail(l);
 }
 /* A name in place of the index, like the error rows. */
 if(m->place.known && (uint32_t)(now-m->place.stamp)<N57_PLACE_MS){
  n=snprintf(row,sizeof row,"%lu,lat,%.7f,deg,2,1\n%lu,lon,%.7f,deg,2,1\n",(unsigned long)now,m->place.lat,(unsigned long)now,m->place.lon);
  if(n<0 || (size_t)n>=sizeof row || add(l,row,n))return fail(l);
 }
 if(m->place.speed_known && (uint32_t)(now-m->place.speed_stamp)<N57_PLACE_MS){
  n=snprintf(row,sizeof row,"%lu,speed,%.5g,km/h,2,1\n",(unsigned long)now,m->place.speed);
  if(n<0 || (size_t)n>=sizeof row || add(l,row,n))return fail(l);
 }
 if((uint32_t)(now-l->flushed)<l->every)return 0;
 l->flushed=now;return flush(l)?fail(l):0;
}
int n57_log_flush(N57Log *l){return l->open && flush(l)?fail(l):0;}
int n57_log_error(N57Log *l,uint32_t now,const char *result,const char *request)
{
 char row[160];int n;
 if(!l->open || l->failed)return -1;
 n=snprintf(row,sizeof row,"%lu,error,%s,%s,0,0\n",(unsigned long)now,result,request);
 if(n<0 || (size_t)n>=sizeof row)return -1;
 return add(l,row,n)?fail(l):0;
}
void n57_log_close(N57Log *l)
{
 if(l->open && flush(l))l->failed=1;
 l->open=0;
}
int n57_log_export(void)
{
 static char part[32768];unsigned i,first,last,found=0;char name[32];
 if(index_read(&first,&last))return -1;
 for(i=first;i<=last;i++){
  uint32_t at=0;long n;
  name_of(name,i);
  while((n=cfw_file_read(CFW_DATA,name,at,part,sizeof part))>0){
   if(cfw_job_cancelled())return -1;
   if(at?cfw_file_append(CFW_USB,name,part,(uint32_t)n):cfw_file_write(CFW_USB,name,part,(uint32_t)n))return -1;
   at+=(uint32_t)n;found=1;
   if((size_t)n<sizeof part)break;
  }
 }
 return found?0:-1;
}
