/* S2, data only. Prefix #L2A wwHH, #L2D run stream, #L2I index/size/palette, #L2V type. */
static int s2_byte(const char *s,unsigned *v)
{
 char b[7]="000000";if(!s[0]||!s[1])return 1;b[4]=s[0];b[5]=s[1];return color(b,v);
}
static int s2_assets(N57Screens *a,const char *s)
{
 unsigned x,t;size_t n=strlen(s);N57Art *art;
 if(a->pages||a->lists)return N57_SCREENS_ORDER;
 if(s[3]=='A'){
  if(a->logos>=8 || n!=9 || s2_byte(s+5,&x)||s2_byte(s+7,&t)||!x||x>240||!t||t>80)return N57_SCREENS_RANGE;
  if(a->logos && !(a->art[a->logos-1].complete))return N57_SCREENS_WORD;
  art=&a->art[a->logos++];art->width=x;art->height=t;art->offset=a->pool;
 }else{
  if(!a->logos || n<7 || n>205 || !(n&1))return N57_SCREENS_WORD;
  art=&a->art[a->logos-1];
  for(s+=5;*s;s+=2){
   if(s2_byte(s,&x) || a->pool>=sizeof a->runs || (x>>5)>4 || art->complete)return N57_SCREENS_RANGE;
   if((x>>5)>art->colors)art->colors=x>>5;
   art->col+=1u+(x&31u);if(art->col>art->width)return N57_SCREENS_RANGE;
   a->runs[a->pool++]=(unsigned char)x;art->size++;
   if(art->col==art->width){
    art->col=0;
    if(++art->row==art->height){if(!art->colors)return N57_SCREENS_WORD;art->complete=1;}
   }
  }
 }
 return 0;
}
/* #L3T and 7 bytes: style 0-2, weave 0-1, bezel 0-1, glow 0-100, ring 5-34, needle, driveline. Then 8 colours.
 * needle: 0-1, plus 2 x what torque and power do below zero (0 a charge zone, 1 the whole dial, 2 the minus sign, 3 stay at zero),
 * plus 8 x its colour (0 blue, 1 green, 2 the accent, 3 white).
 * #L3N, after it: the same for the night. */
static int s3_theme(N57Screens *a,struct N57Theme *t,const char *s)
{
 static const unsigned char low[]={0,0,0,0,5,0,0},high[]={2,1,1,100,34,31,31};
 unsigned char *field=&t->style;unsigned i,v;
 if(a->pages || a->lists || t->active || (t!=&a->theme && !a->theme.active))return N57_SCREENS_ORDER;
 if(strlen(s)!=5u+14u+48u)return N57_SCREENS_RANGE;
 for(s+=5,i=0;i<7;i++,s+=2){if(s2_byte(s,&v) || v<low[i] || v>high[i] || (i==6 && v>2 && (v<16 || (v&3u)==3u)))return N57_SCREENS_RANGE;field[i]=(unsigned char)v;}
 for(i=0;i<8;i++,s+=6){char b[7];memcpy(b,s,6);b[6]=0;if(color(b,&t->c[i]))return N57_SCREENS_RANGE;}
 t->active=1;return 0;
}
/* #L3E, after an element or its #CIC1: size, name, unit, scale, bezel, ring, glow, needle, frame, colours given. Then 7 colours. */
static int s3_own(N57Widget *w,const char *s)
{
 static const unsigned char high[]={2,2,1,1,2,34,101,2,2,127};unsigned char *field;unsigned i,v;
 if(!w || w->own.active || w->badge || w->panel)return N57_SCREENS_ORDER;
 if(strlen(s)!=5u+20u+42u)return N57_SCREENS_RANGE;
 field=&w->own.size;
 for(s+=5,i=0;i<10;i++,s+=2){if(s2_byte(s,&v) || v>high[i] || (i==5 && v && v<5))return N57_SCREENS_RANGE;field[i]=(unsigned char)v;}
 for(i=0;i<7;i++,s+=6){char b[7];memcpy(b,s,6);b[6]=0;if(color(b,&w->own.c[i]))return N57_SCREENS_RANGE;}
 w->own.active=1;return 0;
}
/* #L3D, after a dial, a bar or shift lights: how they are drawn. */
static int s3_shape(N57Widget *w,const char *s)
{
 unsigned v;
 if(!w || w->shape || (w->kind!=N57_W_GAUGE && w->kind!=N57_W_BAR && w->kind!=N57_W_SHIFT))return N57_SCREENS_ORDER;
 if(strlen(s)!=7u || s2_byte(s+5,&v) || !v || v>=(unsigned)SHAPES)return N57_SCREENS_RANGE;
 w->shape=(unsigned char)v;return 0;
}
static int s2_target(N57Screens *a,N57Widget *w,const char *s)
{
 unsigned id,f,k;size_t n=strlen(s);
 if(!w||w->kind!=N57_W_TEXT||w->style.active||n<7||s2_byte(s+5,&id))return N57_SCREENS_WORD;
 if(s[3]=='V'){
  N57UserPage *p=&a->page[a->pages-1];
  if(n!=7||id<1||id>8||p->panel||w->w<4||w->h<4)return N57_SCREENS_RANGE;
  w->panel=p->panel=id;
 }else{
  if(id>=a->logos||!a->art[id].complete||n!=9+6*a->art[id].colors||s2_byte(s+7,&f)||f<30||f>100)return N57_SCREENS_RANGE;
  w->badge=id+1;w->magnify=f;
  for(k=0;k<a->art[id].colors;k++){
   char b[7];memcpy(b,s+9+k*6,6);b[6]=0;if(color(b,&w->ink[k]))return N57_SCREENS_WORD;
  }
 }
 return 0;
}
/* ---- names of the user ---- */
/* The same words are kept once, so that two pages with the same element stay the same. 0 = no room. */
static unsigned short keep_name(N57Screens *a,const char *s)
{
 size_t n=strlen(s)+1;unsigned at;
 if(!a->names_used)a->names_used=1;
 for(at=1;at<a->names_used;at+=(unsigned)strlen(a->names+at)+1u)if(!strcmp(a->names+at,s))return (unsigned short)at;
 if(a->names_used+n>sizeof a->names)return 0;
 memcpy(a->names+at,s,n);a->names_used+=(unsigned)n;return (unsigned short)at;
}
/* #L3L, after a page, an element or a value of a list: which text (0; of a chart its curve, of a panel 0 the title and then its rows,
 * of torque and power 1 below zero) and the text, as it is drawn from left to right. A second text is for the editor alone. */
static int s3_name(N57Screens *a,N57Widget *w,char *row,int where)
{
 Line l;char s[N57_NAME];unsigned k;int rc;unsigned short *to;
 if((rc=split(row+4,&l))!=0)return rc;
 if(l.count<2 || l.count>3 || l.quoted!=(l.count==3?6u:2u) || !l.at[0][0] || l.at[0][1] || l.at[0][0]<'0' || l.at[0][0]>'4')return N57_SCREENS_WORD;
 k=(unsigned)(l.at[0][0]-'0');
 if(title(&l,1,s,sizeof s,0))return N57_SCREENS_TITLE;
 if(where==1 && w){
  unsigned most=w->panel?5u:w->kind==N57_W_CHART?w->count:w->count && (w->signal[0]==N57_TORQUE || w->signal[0]==N57_POWER)?2u:1u;
  if(w->badge || k>=most)return N57_SCREENS_RANGE;
  to=&w->label[k];
 }else if(where==1 && a->pages && !a->page[a->pages-1].count && !k)to=&a->page[a->pages-1].label;
 else if(where==2 && a->lists && !a->list[a->lists-1].count && !k)to=&a->list[a->lists-1].titled;
 else if(where==2 && a->lists && a->list[a->lists-1].count && !k)to=&a->list[a->lists-1].label[a->list[a->lists-1].count-1u];
 else return N57_SCREENS_ORDER;
 if(*to)return N57_SCREENS_MANY;
 *to=keep_name(a,s);return *to?0:N57_SCREENS_MANY;
}
/* #L3S, after an element: size of its value, name and unit in hundredths, 0 = as usual. */
/* #L3C, after a chart: seconds, size of the numbers, and the scale of each curve: "-", "a" or low:high, power in kW. */
static int s3_axis(N57Widget *w,char *s)
{
 double v;unsigned i;char *next;
 if(!w || w->kind!=N57_W_CHART || w->axis.active)return N57_SCREENS_ORDER;
 for(i=0,s+=5;i<2u+w->count;i++,s=next){
  char *colon;
  if(!s || !*s)return N57_SCREENS_EMPTY;
  next=strchr(s,' ');if(next)*next++=0;
  if(i<2){
   if(strchr(s,'.') || number(s,&v))return N57_SCREENS_NUMBER;
   if(i?(v!=0 && (v<40 || v>250)):(v<30 || v>300))return N57_SCREENS_RANGE;
   if(i)w->axis.size=(unsigned char)v;else w->axis.seconds=(unsigned short)v;
   continue;
  }
  if(!strcmp(s,"-"))continue;
  if(!strcmp(s,"a")){w->axis.mode[i-2]=1;continue;}
  if((colon=strchr(s,':'))==NULL)return N57_SCREENS_NUMBER;
  *colon++=0;
  if(number(s,&v) || v<-100000 || v>100000)return N57_SCREENS_NUMBER;
  w->axis.lo[i-2]=(float)v;
  if(number(colon,&v) || v<-100000 || v>100000)return N57_SCREENS_NUMBER;
  w->axis.hi[i-2]=(float)v;
  if(w->axis.lo[i-2]>=w->axis.hi[i-2])return N57_SCREENS_RANGE;
  w->axis.mode[i-2]=2;
 }
 if(s)return N57_SCREENS_MANY;
 w->axis.active=1;return 0;
}
/* #L3H, after a chart and its #L3C: how much of the height the curves fill, 30 to 95 %, and the thickness of their line, 1 to 8. */
static int s3_curve(N57Widget *w,const char *s)
{
 unsigned tall,thick;
 if(!w || w->kind!=N57_W_CHART || w->axis.tall || w->axis.thick)return N57_SCREENS_ORDER;
 if(strlen(s)!=9u || s2_byte(s+5,&tall) || s2_byte(s+7,&thick) || (tall && (tall<30 || tall>95)) || thick>8 || !(tall|thick))return N57_SCREENS_RANGE;
 if(tall && !w->axis.active)return N57_SCREENS_ORDER;
 w->axis.tall=(unsigned char)tall;w->axis.thick=(unsigned char)thick;return 0;
}
static int s3_sizes(N57Widget *w,const char *s)
{
 unsigned i,v;
 if(!w || w->badge || w->zoom[0] || w->zoom[1] || w->zoom[2])return N57_SCREENS_ORDER;
 if(strlen(s)!=11u)return N57_SCREENS_RANGE;
 for(i=0;i<3;i++){if(s2_byte(s+5+2*i,&v) || (v && (v<40 || v>250)))return N57_SCREENS_RANGE;w->zoom[i]=(unsigned char)v;}
 return 0;
}
static int sixty(char c){return c>='A' && c<='Z'?c-'A':c>='a' && c<='z'?c-'a'+26:c>='0' && c<='9'?c-'0'+52:c=='+'?62:c=='/'?63:-1;}
/* #L3G, before the pages: code (6 digits), advance, width, height, left and foot (one byte each, the last two signed), then
 * the pixels in base 64 without its equals signs. The line may be longer than the others. */
static int s3_glyph(N57Screens *a,const char *s,size_t n)
{
 N57Glyph *g=a->glyph+a->glyphs;unsigned v[5],i,hold=0,bits=0,size;char b[7];
 if(a->pages || a->lists)return N57_SCREENS_ORDER;
 if(a->glyphs==N57_GLYPHS)return N57_SCREENS_MANY;
 if(n<21u)return N57_SCREENS_WORD;
 memcpy(b,s+5,6);b[6]=0;if(color(b,&g->code))return N57_SCREENS_NUMBER;
 for(i=0;i<5;i++)if(s2_byte(s+11+2*i,&v[i]))return N57_SCREENS_NUMBER;
 if(g->code<0xa0u || g->code>0x10ffffu || (a->glyphs && g->code<=g[-1].code) || v[0]>64 || v[1]>64 || v[2]>64)return N57_SCREENS_RANGE;
 g->adv=(unsigned char)v[0];g->w=(unsigned char)v[1];g->h=(unsigned char)v[2];
 g->x=(signed char)(v[3]>127?(int)v[3]-256:(int)v[3]);g->y=(signed char)(v[4]>127?(int)v[4]-256:(int)v[4]);
 if(g->x<-64 || g->x>64 || g->y<-64 || g->y>64)return N57_SCREENS_RANGE;
 size=(v[1]*v[2]+1u)/2u;g->at=a->ink_used;
 if(a->ink_used+size>sizeof a->ink)return N57_SCREENS_BIG;
 if(n-21u!=(size*4u+2u)/3u)return N57_SCREENS_WORD;
 for(i=0;i<n-21u;i++){
  int d=sixty(s[21+i]);if(d<0)return N57_SCREENS_WORD;
  hold=(hold<<6|(unsigned)d)&0xffffu;bits+=6;
  if(bits>=8){bits-=8;if(a->ink_used-g->at<size)a->ink[a->ink_used++]=(unsigned char)(hold>>bits);}
 }
 if(a->ink_used-g->at!=size)return N57_SCREENS_WORD;
 a->glyphs++;return 0;
}
