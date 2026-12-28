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
 for(i=0;i<sizeof wrong/sizeof *wrong;i++){
  snprintf(s,sizeof s,"LIVESCREENS 1\n%s",wrong[i]);
  if(parse(s)<=0 || pages.pages || pages.theme.active){fprintf(stderr,"accepted: %s",s);assert(0);}
 }
 for(i=0;i<3;i++){
  FILE *f=fopen(files[i],"rb");assert(f);n=fread(text,1,sizeof text,f);fclose(f);assert(n<sizeof text);
  assert(!n57_screens_parse(text,n,&pages,&line) && pages.pages==6 && pages.theme.style==i && n57_theme_night(&pages)==(i!=2));
 }
 puts("themes: three files, night line and rejection tests OK");
}
int main(void)
{
 theme();
 {
  FILE *f=fopen("tests/s2-sport.txt","rb");
  size_t n;assert(f);n=fread(text,1,sizeof text,f);fclose(f);assert(n<sizeof text);
  assert(!n57_screens_parse(text,n,&pages,&line)&&pages.signature==0x1E976C5Fu&&pages.pages==4);
  puts("Sport F11 1E976C5F OK");
 }
 check("tests/s2-m.txt",0xB02F43ACu,4);check("tests/s2-altitude.txt",0xE1846CA2u,1);return 0;
}
