/* File identifiers, both user presets and refusal of corrupted data. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "n57/screens.h"
static char text[N57_SCREENS_BYTES+1];
static N57Screens pages;
static unsigned line;
static void check(const char *file,unsigned code,unsigned colors)
{
 FILE *f=fopen(file,"rb");unsigned i;char *at,old;size_t n;
 assert(f);n=fread(text,1,sizeof text,f);fclose(f);assert(n<sizeof text);text[n]=0;
 assert(n57_screens_parse(text,n,&pages,&line)==0&&pages.signature==code&&pages.pages==8);
 assert(pages.logos==1&&pages.art[0].colors==colors);
 for(i=0;i<8;i++)assert(pages.page[i].widget[2].badge==1&&pages.page[i].panel==((unsigned[]){1,2,3,4,7,8,5,6})[i]);
 at=strstr(text,"#L2D ")+5;old=*at;*at='F';
 assert(n57_screens_parse(text,n,&pages,&line)>0&&!pages.pages&&!pages.logos);*at=old;
 at=strstr(text,"#L2I ")+6;old=*at;*at='1';
 assert(n57_screens_parse(text,n,&pages,&line)>0&&!pages.pages&&!pages.logos);*at=old;
 at=strstr(text,"#L2V ")+6;old=*at;*at='9';
 assert(n57_screens_parse(text,n,&pages,&line)>0&&!pages.pages&&!pages.logos);*at=old;
 assert(!n57_screens_parse(text,n,&pages,&line)&&pages.signature==code);
 printf("%s %08X: shared art, labels, panels and rejection tests OK\n",file,code);
}
#define LOOK "0000013c1900012c31360b0d0f8f1d0ce8420fffa23cff6a2bffe2b87f8c98"
#define PAGE "page \"A\"\nnumber oil 0 0 4 2\n"
static int parse(const char *s){return n57_screens_parse(s,strlen(s),&pages,&line);}
static void theme(void)
{
 static const char *const wrong[]={
  "#L3T 03" "00013c1900012c31360b0d0f8f1d0ce8420fffa23cff6a2bffe2b87f8c98\n" PAGE, /* style */
  "#L3T 0000016519" "00012c31360b0d0f8f1d0ce8420fffa23cff6a2bffe2b87f8c98\n" PAGE, /* glow over 100 */
  "#L3T 0000013c04" "00012c31360b0d0f8f1d0ce8420fffa23cff6a2bffe2b87f8c98\n" PAGE, /* ring under 5 */
  "#L3T 0000013c1900032c31360b0d0f8f1d0ce8420fffa23cff6a2bffe2b87f8c98\n" PAGE,"#L3T 0000013c1900132c31360b0d0f8f1d0ce8420fffa23cff6a2bffe2b87f8c98\n" PAGE, /* driveline */
  "#L3T " LOOK "0\n" PAGE,"#L3T \n" PAGE,"#L3T zz" "00013c1900012c31360b0d0f8f1d0ce8420fffa23cff6a2bffe2b87f8c98\n" PAGE,
  "#L3T " LOOK "\n#L3T " LOOK "\n" PAGE,PAGE "#L3T " LOOK "\n","#L3N " LOOK "\n" PAGE,"#L3N " LOOK "\n#L3T " LOOK "\n" PAGE};
 static const char *const files[]={"tests/theme-carbone.txt","tests/theme-horizon.txt","tests/theme-nuit.txt"};
 char s[400];unsigned i;size_t n;
 assert(!parse("LIVESCREENS 1\n" PAGE) && !pages.theme.active && !n57_theme_night(&pages));
 assert(!parse("LIVESCREENS 1\n#L3T " LOOK "\n" PAGE) && pages.theme.active && !pages.night.active && n57_theme_night(&pages));
 assert(pages.theme.style==0 && pages.theme.bezel==1 && pages.theme.glow==60 && pages.theme.ring==25 && pages.theme.car==1);
 assert(pages.theme.c[0]==0x2c3136 && pages.theme.c[5]==0xff6a2b && pages.theme.c[7]==0x7f8c98);
 assert(!parse("LIVESCREENS 1\n#L3T " LOOK "\n#L3N " LOOK "\n" PAGE) && pages.night.active);
 assert(parse("#L3T " LOOK "\nLIVESCREENS 1\n" PAGE)>0);
 assert(!parse("LIVESCREENS 1\n#L3T 0000013c19001e2c31360b0d0f8f1d0ce8420fffa23cff6a2bffe2b87f8c98\n" PAGE) && pages.theme.car==0x1e);
 for(i=0;i<sizeof wrong/sizeof *wrong;i++){
  snprintf(s,sizeof s,"LIVESCREENS 1\n%s",wrong[i]);
  if(parse(s)<=0 || pages.pages || pages.theme.active){fprintf(stderr,"accepted: %s",s);assert(0);}
 }
 for(i=0;i<3;i++){
  FILE *f=fopen(files[i],"rb");assert(f);n=fread(text,1,sizeof text,f);fclose(f);assert(n<sizeof text);
  assert(!n57_screens_parse(text,n,&pages,&line) && pages.pages==6 && pages.theme.style==i && n57_theme_night(&pages)==(i!=2));
 }
 {/* the scales of a chart */
  static const char *const good[]={"#L3C 120 100 a - 0:3.5","#L3C 30 0 - - -","#L3C 300 250 -5:5 a a"},*const bad[]={"#L3C 120 100 a -","#L3C 120 100 a - - -","#L3C 29 100 a a a","#L3C 301 100 a a a","#L3C 60 39 a a a","#L3C 60 251 a a a","#L3C 60.5 100 a a a","#L3C 60 100 b a a","#L3C 60 100 3:3 a a","#L3C 60 100 4:3 a a","#L3C 60 100 1: a a","#L3C 60  100 a a a","#L3C 60 100 a a a\n#L3C 60 100 a a a","#L3C "};
  char text[300];unsigned k;
  for(k=0;k<sizeof good/sizeof *good;k++){snprintf(text,sizeof text,"LIVESCREENS 1\npage \"A\"\nchart rpm,boost,oil 0 0 6 3\n%s\n",good[k]);assert(!parse(text) && pages.page[0].widget[0].axis.active);}
  for(k=0;k<sizeof bad/sizeof *bad;k++){snprintf(text,sizeof text,"LIVESCREENS 1\npage \"A\"\nchart rpm,boost,oil 0 0 6 3\n%s\n",bad[k]);assert(parse(text) && !pages.pages);}
  assert(parse("LIVESCREENS 1\npage \"A\"\ngauge rpm 0 0 4 4\n#L3C 60 100 a\n"));}
 {/* the height and the line of its curves, after its scales */
#define CHART "LIVESCREENS 1\npage \"A\"\nchart rpm,boost 0 0 6 3\n"
#define SCALES "#L3C 60 100 a a\n"
  static const char *const wrong[]={CHART "#L3H 5A00\n",CHART SCALES "#L3H 1D00\n",CHART SCALES "#L3H 6000\n",CHART SCALES "#L3H 5009\n",
   CHART SCALES "#L3H 0000\n",CHART SCALES "#L3H 50\n",CHART SCALES "#L3H 5004\n#L3H 5004\n","LIVESCREENS 1\n#L3H 5004\n" "page \"A\"\nchart rpm 0 0 6 3\n",
   "LIVESCREENS 1\npage \"A\"\ngauge rpm 0 0 4 4\n#L3H 0004\n"};
  assert(!parse(CHART SCALES "#L3H 5F08\n") && pages.page[0].widget[0].axis.tall==95 && pages.page[0].widget[0].axis.thick==8);
  assert(!parse(CHART "#L3H 0004\n") && !pages.page[0].widget[0].axis.active && pages.page[0].widget[0].axis.thick==4);
  for(i=0;i<sizeof wrong/sizeof *wrong;i++)if(parse(wrong[i])<=0 || pages.pages){fprintf(stderr,"accepted: %s",wrong[i]);assert(0);}
 }
 puts("themes: three files, night line and rejection tests OK");
}
/* What an element has of its own: after it or after its style, once, within range. */
static void own(void)
{
#define G "page \"A\"\ngauge rpm 0 0 4 4\n"
#define TAIL "ff0000" "000000" "0000ff" "000000" "ffffff" "000000" "000000"
 static const char *const wrong[]={
  "#L3E 00000000020065020015" TAIL "\n" G, G "text \"A\" 4 0 2 2\n\n#L3E 00000000020065020015" TAIL "\n",
  G "#L3E 03000000020065020015" TAIL "\n",G "#L3E 00000000030065020015" TAIL "\n",G "#L3E 00000000020465020015" TAIL "\n",
  G "#L3E 00000000020066020015" TAIL "\n",G "#L3E 00000000020065020080" TAIL "\n",G "#L3E 00000000020065020015" TAIL "0\n",
  G "#L3E 00000000020065020015" TAIL "\n#L3E 00000000020065020015" TAIL "\n",G "text \"A\" 4 0 4 4\n#L2V 01\n#L3E 00000000020065020015" TAIL "\n"};
 char s[600];unsigned i;FILE *f;size_t n;
 assert(!parse("LIVESCREENS 1\n" G "#L3E 01020101000a00010255" TAIL "\n"));
 {const struct N57Own *k=&pages.page[0].widget[0].own;
  assert(k->active && k->size==1 && k->name==2 && k->unit && k->scale && !k->bezel && k->ring==10 && !k->glow && k->needle==1 && k->frame==2 && k->has==0x55 && k->c[0]==0xff0000 && k->c[2]==0xff && k->c[4]==0xffffff);}
 for(i=0;i<sizeof wrong/sizeof *wrong;i++){
  snprintf(s,sizeof s,"LIVESCREENS 1\n%s",wrong[i]);
  if(parse(s)<=0 || pages.pages){fprintf(stderr,"accepted: %s",s);assert(0);}
 }
 assert(!parse("LIVESCREENS 1\n" G "#L3D 07\n") && pages.page[0].widget[0].shape==7);
 {static const char *const wrong[]={G "#L3D 08\n",G "#L3D 00\n",G "#L3D 1\n",G "#L3D 01\n#L3D 02\n","page \"P\"\nnumber oil 0 0 3 3\n#L3D 01\n","page \"P\"\n#L3D 01\n","#L3D 01\n" G};unsigned j;char s[400];
 for(j=0;j<sizeof wrong/sizeof *wrong;j++){snprintf(s,sizeof s,"LIVESCREENS 1\n%s",wrong[j]);if(parse(s)<=0 || pages.pages){fprintf(stderr,"accepted: %s",s);assert(0);}}}
 f=fopen("tests/theme-elements.txt","rb");assert(f);n=fread(text,1,sizeof text,f);fclose(f);
 assert(!n57_screens_parse(text,n,&pages,&line) && pages.page[0].widget[0].own.active);
 puts("elements under a theme: fields, order and rejection tests OK");
}
int main(void)
{
 theme();own();
 {
  FILE *f=fopen("tests/s2-sport.txt","rb");
  size_t n;assert(f);n=fread(text,1,sizeof text,f);fclose(f);assert(n<sizeof text);
  assert(!n57_screens_parse(text,n,&pages,&line)&&pages.signature==0xFF145136u&&pages.pages==4);
  puts("Sport F11 FF145136 OK");
 }
 check("tests/s2-m.txt",0x7521C15Cu,4);check("tests/s2-altitude.txt",0xDA48421Bu,1);return 0;
}
