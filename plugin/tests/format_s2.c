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
int main(void)
{
 {
  FILE *f=fopen("tests/s2-sport.txt","rb");
  size_t n;assert(f);n=fread(text,1,sizeof text,f);fclose(f);assert(n<sizeof text);
  assert(!n57_screens_parse(text,n,&pages,&line)&&pages.signature==0x1E976C5Fu&&pages.pages==4);
  puts("Sport F11 1E976C5F OK");
 }
 check("tests/s2-m.txt",0xB02F43ACu,4);check("tests/s2-altitude.txt",0xE1846CA2u,1);return 0;
}
