#include "n57/diag.h"
#include "profile_file.h"
#include "n57/storage.h"
#include <cicfw/app.h>
#include "fake_cfw.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static void put(const char *s){FILE *f=fopen("out/host/test.profile","wb");assert(f);fputs(s,f);fclose(f);}
int main(void){
 N57Profile p;char err[96];N57Read r;double value;N57Model m,n;static N57Log log;
 unsigned char bytes[]={0x62,0x12,0x34,0x2e,0xe0};unsigned i;
 assert(n57_profile_load("profiles/n57-d73-ident.profile",&p,err,sizeof err)==0);
 assert(p.verified && !p.count && !p.dtc.size);
 put("N57PROFILE 3\nname fixture\ntarget 12\ntester f7\nverified 1\nevidence synthetic-test-only\n"
     "provenance 0000000000000000000000000000000000000000000000000000000000000000\n"
     "reference 0000000000000000000000000000000000000000\nidentity 5a8000010203\n"
     "job 0 RPM 2C101881 6C10\nvalue 0 0 2 2 0 0 0.5 0\ndtc 1802FFFF 58\n");
 assert(n57_profile_load("out/host/test.profile",&p,err,sizeof err)==0);
 assert(p.verified && p.match_size==6 && p.count==1 && p.dtc.size);
 assert(n57_profile_load("profiles/candidates/dde-kwp.profile",&p,err,sizeof err)<0);
 put("N57PROFILE 1\nname fixture\ntarget 12\ntester f4\nverified 1\nevidence synthetic-test-only\nidentity 62f150010203\nread 0 221234 621234 3 2 0 0 0.25 0\n");
 assert(n57_profile_load("out/host/test.profile",&p,err,sizeof err)==0);
 assert(p.count==1 && p.reads[0].signal==N57_RPM);
 assert(n57_decode(&p.reads[0],bytes,sizeof bytes,&value)==0 && value==3000);
 r=p.reads[0];r.offset=500;assert(n57_decode(&r,bytes,sizeof bytes,&value)<0);
 r=p.reads[0];r.is_signed=1;r.scale=1;r.signal=N57_CORR1;bytes[3]=0xff;bytes[4]=0xff;
 assert(n57_decode(&r,bytes,sizeof bytes,&value)==0 && value==-1);
 {/* Full throttle: 65535*0.001526=100.007 is 100 %; a real excess is still refused. */
  unsigned char full[8];memcpy(full,bytes,sizeof bytes<sizeof full?sizeof bytes:sizeof full);full[3]=full[4]=0xff;
  r=p.reads[0];r.is_signed=0;r.signal=N57_PEDAL;r.scale=0.001526;r.add=0;
  assert(n57_decode(&r,full,sizeof bytes,&value)==0 && value==100.0);
  r.scale=0.00156;assert(n57_decode(&r,full,sizeof bytes,&value)<0);
 }
 put("N57PROFILE 1\nname fixture\ntarget 12\ntester f4\nverified 1\n");
 assert(n57_profile_load("out/host/test.profile",&p,err,sizeof err)<0);
 put("N57PROFILE 1\nname fixture\ntarget 12\ntester f4\nverified 0\nread 0 2e1234 6e1234 3 2 0 0 1 0\n");
 assert(n57_profile_load("out/host/test.profile",&p,err,sizeof err)<0);
 put("N57PROFILE 1\nname fixture\ntarget 12\ntarget 13\ntester f4\nverified 0\n");
 assert(n57_profile_load("out/host/test.profile",&p,err,sizeof err)<0);
 strcpy(fake_folder[CFW_DATA],"out/host/data");strcpy(fake_folder[CFW_USB],"out/host/usb");
 {static N57Screens s;unsigned line=0; /* the screens of the app until others are imported, and again after a reset */
  strcpy(fake_folder[CFW_ASSET],"out/host/data");n57_screens_reset();assert(n57_screens_load(&s,&line)==-1 && !s.pages);
  strcpy(fake_folder[CFW_ASSET],"out/release/none");assert(n57_screens_load(&s,&line)==-1);
  assert(!cfw_file_write(CFW_USB,"screens-default.txt","LIVESCREENS 1\npage \"Uno\"\ntext \"A\" 0 0 2 1\n",42));
  strcpy(fake_folder[CFW_ASSET],"out/host/usb");assert(!n57_screens_load(&s,&line) && s.pages==1);
  assert(!cfw_file_write(CFW_DATA,"screens.txt","LIVESCREENS 1\npage \"Uno\"\ntext \"A\" 0 0 2 1\npage \"Dos\"\ntext \"B\" 0 0 2 1\n",70));
  assert(!n57_screens_load(&s,&line) && s.pages==2);assert(!n57_screens_reset());
  assert(!n57_screens_load(&s,&line) && s.pages==1);
  /* The menu always has its three entries. One without a file is the first of the app. */
  {unsigned own=9,taken=9,i;static const char *const name[3]={"screens-default.txt","screens.txt","screens-2.txt"};char c;
#define PUT(w,k,text) assert(!cfw_file_write(w,name[k],text,sizeof text-1u))
#define FIRST(k,title_) assert(!n57_screens_choose(k) && n57_screens_set(NULL)==(k) && !n57_screens_load(&s,&line) && !strcmp(s.page[0].title,title_))
   PUT(CFW_USB,0,"LIVESCREENS 1\npage \"Cero\"\ntext \"A\" 0 0 2 1\n");
   assert(!n57_screens_set(&own) && !own);for(i=0;i<3;i++)FIRST(i,"Cero");assert(n57_screens_choose(3)==-2);
   PUT(CFW_USB,1,"LIVESCREENS 1\npage \"Uno\"\ntext \"A\" 0 0 2 1\n");PUT(CFW_USB,2,"LIVESCREENS 1\npage \"Dos\"\ntext \"A\" 0 0 2 1\n");
   FIRST(0,"Cero");FIRST(1,"Uno");FIRST(2,"Dos");
   /* a choice of 0.9.18 and 0.9.19: blue, amber, and the two imported ones; anything else is none */
   for(i=0;i<6;i++){c="012378"[i];assert(!cfw_file_write(CFW_DATA,"screens-set.txt",&c,1) && n57_screens_set(NULL)==(unsigned)("021200"[i]-'0'));}
   /* one import takes the three; without a choice Screen 1 is shown, then the one that was chosen */
   assert(!cfw_file_remove(CFW_DATA,"screens-set.txt"));
   assert(!n57_screens_import(&s,&line,&taken) && taken==7 && !strcmp(s.page[0].title,"Uno") && n57_screens_set(&own)==1 && own==7);
   assert(!n57_screens_choose(2) && !n57_screens_import(&s,&line,&taken) && !strcmp(s.page[0].title,"Dos") && n57_screens_set(NULL)==2);
   assert(!n57_screens_choose(0) && !n57_screens_import(&s,&line,&taken) && !strcmp(s.page[0].title,"Cero") && !n57_screens_set(NULL));
   /* the copy of the CIC goes before the file of the app, and only the default one is there: the others stay */
   PUT(CFW_USB,0,"LIVESCREENS 1\npage \"Nada\"\ntext \"A\" 0 0 2 1\n");FIRST(0,"Cero");
   assert(!cfw_file_remove(CFW_USB,"screens.txt") && !cfw_file_remove(CFW_USB,"screens-2.txt") && !n57_screens_choose(1));
   assert(!n57_screens_import(&s,&line,&taken) && taken==1 && !strcmp(s.page[0].title,"Nada") && !n57_screens_set(&own) && own==7);FIRST(1,"Uno");FIRST(2,"Dos");
   /* only the second one, the same */
   assert(!cfw_file_remove(CFW_USB,"screens-default.txt"));PUT(CFW_USB,2,"LIVESCREENS 1\nalert oil 110\npage \"Tres\"\ntext \"A\" 0 0 2 1\n");
   assert(!n57_screens_choose(1) && !n57_screens_import(&s,&line,&taken) && taken==4 && !strcmp(s.page[0].title,"Tres") && n57_screens_set(NULL)==2);FIRST(1,"Uno");
   /* the warnings of all count, the one that is shown wins */
   PUT(CFW_USB,1,"LIVESCREENS 1\nalert coolant 100\nalert oil 120\npage \"Uno\"\ntext \"A\" 0 0 2 1\n");
   assert(!n57_screens_import(&s,&line,&taken) && taken==6 && s.alerts==3 && s.alert[0]==100 && s.alert[1]==120);
   PUT(CFW_USB,1,"LIVESCREENS 1\nalert coolant 100\npage \"Uno\"\ntext \"A\" 0 0 2 1\n");
   assert(!n57_screens_import(&s,&line,&taken) && s.alerts==3 && s.alert[0]==100 && s.alert[1]==110 && s.pages==1);
   /* an error in one of them: none is kept */
   PUT(CFW_USB,0,"LIVESCREENS 1\npage \"Otra\"\ntext \"A\" 0 0 2 1\n");PUT(CFW_USB,2,"LIVESCREENS 1\nwrong\n");
   assert(n57_screens_import(&s,&line,&taken)==N57_SCREENS_WORD && line==2 && taken==4);FIRST(2,"Tres");FIRST(0,"Nada");
   PUT(CFW_USB,0,"LIVESCREENS 1\nwrong\n");assert(n57_screens_import(&s,&line,&taken)==N57_SCREENS_WORD && taken==1);assert(!cfw_file_remove(CFW_USB,"screens-default.txt"));
   /* the second one is long: kept in parts, byte by byte */
   {static char big[98304],got[98304];FILE *f=fopen("tests/names.txt","rb");uint32_t k,at;assert(f);k=(uint32_t)fread(big,1,sizeof big,f);fclose(f);assert(k>32768u);
    assert(!cfw_file_remove(CFW_USB,"screens.txt") && !cfw_file_write(CFW_USB,"screens-2.txt",big,k));assert(!n57_screens_import(&s,&line,&taken) && taken==4);
    assert(cfw_file_size(CFW_DATA,"screens-2.txt")==(long)k);for(at=0;at<k;at+=32768u)assert(cfw_file_read(CFW_DATA,"screens-2.txt",at,got+at,32768u)>0);assert(!memcmp(big,got,k));
    assert(!cfw_file_write(CFW_USB,"screens.txt",big,k));}
   for(i=0;i<3;i++)assert(!n57_screens_choose(i));
   assert(!n57_screens_reset() && n57_screens_set(&own)==2 && !own && cfw_file_size(CFW_DATA,"screens-2.txt")<0);
   assert(!cfw_file_remove(CFW_DATA,"screens-set.txt") && !cfw_file_remove(CFW_USB,"screens-2.txt"));}
  assert(!cfw_file_remove(CFW_USB,"screens.txt"));}
 assert(n57_settings_load(&m)<0);
 n57_init(&m,1);m.units_cv=0;m.favorites[0]=N57_RAIL;
 assert(n57_settings_save(&m)==0);
 n57_init(&n,1);assert(n57_settings_load(&n)==0);
 assert(n.units_cv==0 && n.favorites[0]==N57_RAIL && n.demo==1);
 {char saved[256];long k; /* the night only changes the file when it is on */
  m.night=1;assert(!n57_settings_save(&m));n57_init(&n,1);assert(!n57_settings_load(&n) && n.night==1 && n.units_cv==0);
  k=cfw_file_read(CFW_DATA,"settings.ini",0,saved,sizeof saved);assert(k>0 && !memcmp(saved,"N57SETTINGS 4\n",14));
  m.night=0;assert(!n57_settings_save(&m));assert(!n57_settings_load(&n) && !n.night);
  k=cfw_file_read(CFW_DATA,"settings.ini",0,saved,sizeof saved);assert(k>0 && !memcmp(saved,"N57SETTINGS 3\n",14));
  for(k=0;k<2;k++){m.eco=1;m.night=(unsigned)k;assert(!n57_settings_save(&m));n57_init(&n,1);assert(!n57_settings_load(&n) && n.eco && n.night==(unsigned)k);}
  for(k=0;k<=8;k+=2){m.lead=(unsigned)k;m.eco=k==2;m.night=k==6;assert(!n57_settings_save(&m));n57_init(&n,1);assert(n.lead==4 && !n57_settings_load(&n) && n.lead==(unsigned)k && n.eco==(k==2) && n.night==(k==6));}
  /* A language of its own: any other setting is kept with it, and following the CIC leaves the file as it was. */
  for(k=0;k<=N57_LANGUAGES;k++){m.tongue=(unsigned)k;m.lead=k&1?4:8;m.eco=k==3;assert(!n57_settings_save(&m));n57_init(&n,1);assert(!n57_settings_load(&n) && n.tongue==(unsigned)k && n.lead==m.lead && n.eco==m.eco);}
  k=cfw_file_read(CFW_DATA,"settings.ini",0,saved,sizeof saved-1u);assert(k>0);saved[k]=0;assert(!memcmp(saved,"N57SETTINGS 7\n",14) && strstr(saved,"language pl\n"));
  strcpy(strstr(saved,"pl\n"),"xx\n");cfw_file_write(CFW_DATA,"settings.ini",saved,(uint32_t)strlen(saved));assert(!n57_settings_load(&n) && !n.tongue && n.lead==8);m.tongue=0;
  m.lead=4;m.eco=m.night=0;assert(!n57_settings_save(&m));assert(!n57_settings_load(&n) && !n.eco && !n.night);}
 cfw_file_write(CFW_DATA,"settings.ini","N57SETTINGS 1\nunits_cv 1\nfavorites 1 2 3\n",41);assert(!n57_settings_load(&n) && n.units_cv);
 cfw_file_write(CFW_DATA,"settings.ini","N57SETTINGS 1\nunits_cv 1\nfavorites 1 2 3\nx",42);assert(n57_settings_load(&n)<0);
 cfw_file_write(CFW_DATA,"session-00000001.csv","kept",4);              /* a log the index does not know */
 assert(n57_log_open(&log,512,2048)==0 && log.index==2 && cfw_file_size(CFW_DATA,"session-00000001.csv")==4);
 m.place.known=m.place.speed_known=1;m.place.lat=12.5;m.place.lon=-3.25;m.place.speed=87.5;
 for(i=0;i<20;i++){n57_demo(&m,i*1000u);assert(n57_log_write(&log,&m,i*1000u)==0);}
 {char name[32],text[600];long size; /* the position is written until it is too old */
  sprintf(name,"session-%08u.csv",log.index);size=cfw_file_read(CFW_DATA,name,0,text,sizeof text-1);text[size]=0;assert(!strstr(text,",lat,"));
  m.place.stamp=m.place.speed_stamp=19000;assert(!n57_log_write(&log,&m,20000));
  sprintf(name,"session-%08u.csv",log.index);size=cfw_file_read(CFW_DATA,name,0,text,sizeof text-1);text[size]=0;
  assert(strstr(text,"\n20000,lat,12.5000000,deg,2,1\n20000,lon,-3.2500000,deg,2,1\n20000,speed,87.5,km/h,2,1\n"));}
 assert(log.first>2 && cfw_file_size(CFW_DATA,"session-00000001.csv")<0);   /* the oldest goes first */
 assert(n57_log_error(&log,20000u,"NRC 31","2C01F30342010102")==0);
 {char name[32],text[600];const char *last="\n20000,error,NRC 31,2C01F30342010102,0,0\n";long size;unsigned k,total=0;
  sprintf(name,"session-%08u.csv",log.index);n57_log_close(&log);assert(!log.failed);
  assert(n57_log_error(&log,0,"NRC 31","22F303")<0);
  size=cfw_file_read(CFW_DATA,name,0,text,sizeof text-1);assert(size>0);text[size]=0;
  assert(!strncmp(text,"time_ms,signal,",15) && !strcmp(text+size-strlen(last),last));
  for(k=log.first;k<=log.index;k++){sprintf(name,"session-%08u.csv",k);size=cfw_file_size(CFW_DATA,name);assert(size>0 && size<=512);total+=(unsigned)size;}
  assert(total<=2048);
  assert(n57_log_export()==0 && cfw_file_size(CFW_USB,name)==size);
  k=log.index;assert(n57_log_open(&log,512,2048)==0 && log.index==k+1);n57_log_close(&log);}
  {static N57Log slow;char name[32];long was,then;unsigned k; /* rows wait for the disk; an export or closing writes them */
   assert(!n57_log_open(&slow,100000,1000000));slow.every=5000;slow.flushed=1000;
   sprintf(name,"session-%08u.csv",slow.index);was=cfw_file_size(CFW_DATA,name);
   for(k=2;k<6;k++){assert(!n57_log_write(&slow,&m,k*1000u));assert(cfw_file_size(CFW_DATA,name)==was);}
   assert(!n57_log_write(&slow,&m,6000));then=cfw_file_size(CFW_DATA,name);assert(then>was);
   assert(!n57_log_write(&slow,&m,7000));assert(cfw_file_size(CFW_DATA,name)==then);assert(!n57_log_flush(&slow));
   was=cfw_file_size(CFW_DATA,name);assert(was>then);assert(!n57_log_write(&slow,&m,8000));n57_log_close(&slow);assert(cfw_file_size(CFW_DATA,name)>was);
   assert(!cfw_file_remove(CFW_DATA,name));}
 strcpy(fake_folder[CFW_USB],"out/host/missing");assert(n57_log_export()<0);
 strcpy(fake_folder[CFW_DATA],"out/host/missing");assert(n57_log_open(&log,512,2048)<0 && log.failed);
 puts("profile/storage: bounds, signed scales, read-only gate, settings, rotation, export OK");return 0;
}
