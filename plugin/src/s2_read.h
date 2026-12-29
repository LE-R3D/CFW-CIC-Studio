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
