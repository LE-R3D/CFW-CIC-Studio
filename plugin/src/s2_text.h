/* Names and sizes of the user. A font of any size is made from the fonts of the app, character by character as they are
 * shown; those that the app lacks (Cyrillic, Arabic, Chinese, Japanese) come with the screens file, already in the order in which
 * they are drawn. Included by ui.c before screens_ui.h. UI thread only. */
#include "s2_theme_font.h"
#include "studio_font.h"
#include <stdlib.h>
#define TX_FONTS 64
#define TX_LEAST 10
#define TX_MOST 220
typedef struct {uint32_t code;lv_font_glyph_dsc_t d;const uint8_t *bits;uint8_t *own;int known;} TxGlyph;
typedef struct {lv_font_t font;const lv_font_t *master;int px,from;TxGlyph *glyph;unsigned count,room;} TxFont;
static TxFont tx_font[TX_FONTS];static unsigned tx_fonts;
static const N57Screens *tx_file;static unsigned tx_serial;
/* The same letter in growing sizes. */
static const struct {const lv_font_t *f;int px;} tx_chain[][5]={
 {{&th_font_18,18},{&th_font_22,22},{&th_font_30,30},{&th_font_52,52}},
 {{&th_font_46,46},{&th_font_78,78},{&th_font_124,124}},
 {{&lv_font_montserrat_14,14},{&lv_font_montserrat_20,20},{&lv_font_montserrat_28,28},{&lv_font_montserrat_40,40},{&lv_font_montserrat_48,48}},
 {{&studio_faces[0][0],14},{&studio_faces[0][1],20},{&studio_faces[0][2],28},{&studio_faces[0][3],40},{&studio_faces[0][4],48}},
 {{&studio_faces[1][0],14},{&studio_faces[1][1],20},{&studio_faces[1][2],28},{&studio_faces[1][3],40},{&studio_faces[1][4],48}}};
#define TX_CHAINS (sizeof tx_chain/sizeof *tx_chain)
/* A new file: the characters of the one before are forgotten, the fonts stay, since a label may still name one. */
static void tx_open(const N57Model *m)
{
 unsigned i,k;
 if(tx_file==m->screens && tx_serial==m->screens_serial)return;
 tx_file=m->screens;tx_serial=m->screens_serial;
 for(i=0;i<tx_fonts;i++){for(k=0;k<tx_font[i].count;k++)free(tx_font[i].glyph[k].own);free(tx_font[i].glyph);tx_font[i].glyph=NULL;tx_font[i].count=tx_font[i].room=0;}
}
static uint32_t tx_next(const char **s)
{
 const unsigned char *b=(const unsigned char*)*s;uint32_t c=*b++;int n=c<0x80?0:c<0xe0?1:c<0xf0?2:3;
 if(n)c&=n==1?31u:n==2?15u:7u;
 while(n-- && (*b&0xc0)==0x80)c=c<<6|(*b++&63u);
 *s=(const char*)b;return c;
}
static const N57Glyph *tx_brought(uint32_t code)
{
 unsigned a=0,b=tx_file?tx_file->glyphs:0;
 while(a<b){unsigned m=(a+b)/2;if(tx_file->glyph[m].code<code)a=m+1;else b=m;}
 return tx_file && a<tx_file->glyphs && tx_file->glyph[a].code==code?&tx_file->glyph[a]:NULL;
}
/* The font that has it, following those that come after; NULL = none. */
static const lv_font_t *tx_holder(const lv_font_t *f,uint32_t code,lv_font_glyph_dsc_t *d)
{for(;f;f=f->fallback){memset(d,0,sizeof *d);if(f->get_glyph_dsc && f->get_glyph_dsc(f,d,code,0) && !d->is_placeholder)return f;}return NULL;}
static unsigned tx_level(const uint8_t *bits,int w,int h,int x,int y)
{unsigned i;if(x<0 || y<0 || x>=w || y>=h)return 0;i=(unsigned)(y*w+x);return i&1u?bits[i>>1]&15u:bits[i>>1]>>4;}
static int tx_floor(float v){int i=(int)v;return (float)i>v?i-1:i;}
/* bits: 4 a pixel. The picture at k times its size: the mean of what each pixel covers, or a line between two when it grows. */
static void tx_scale(TxGlyph *g,const uint8_t *bits,int w,int h,int ox,int oy,float k)
{
 int x0=tx_floor((float)ox*k),x1=-tx_floor(-(float)(ox+w)*k),y0=tx_floor((float)oy*k),y1=-tx_floor(-(float)(oy+h)*k),x,y,W=x1-x0,H=y1-y0;
 float reach=k<1?0.5f/k:0.5f;
 if(w<1 || h<1 || W<1 || H<1 || W>255 || H>255 || (g->own=calloc((size_t)(W*H+1)/2u,1))==NULL)return;
 for(y=0;y<H;y++)for(x=0;x<W;x++){
  float u=((float)(x0+x)+0.5f)/k-(float)ox,v=(float)(oy+h)-((float)(y1-y)-0.5f)/k,sum=0,all=0;int i,j;
  for(j=tx_floor(v-reach);(float)j<v+reach;j++)for(i=tx_floor(u-reach);(float)i<u+reach;i++){
   float a=u-reach>(float)i?u-reach:(float)i,b=u+reach<(float)i+1?u+reach:(float)i+1,c=v-reach>(float)j?v-reach:(float)j,d=v+reach<(float)j+1?v+reach:(float)j+1,part=(b-a)*(d-c);
   if(b<=a || d<=c)continue;
   all+=part;sum+=part*(float)tx_level(bits,w,h,i,j);
  }
  {unsigned level=all>0?(unsigned)(sum/all+0.5f):0,i2=(unsigned)(y*W+x);if(level>15)level=15;g->own[i2>>1]|=(uint8_t)(i2&1u?level:level<<4);}
 }
 g->bits=g->own;g->d.box_w=(uint16_t)W;g->d.box_h=(uint16_t)H;g->d.ofs_x=(int16_t)x0;g->d.ofs_y=(int16_t)y0;
}
static TxGlyph *tx_glyph(TxFont *t,uint32_t code)
{
 unsigned i;TxGlyph *g;const N57Glyph *b;const lv_font_t *f;lv_font_glyph_dsc_t d;float k=(float)t->px/(float)t->from;
 for(i=0;i<t->count;i++)if(t->glyph[i].code==code)return t->glyph+i;
 if(t->count==t->room){
  unsigned room=t->room?t->room*2u:16u;TxGlyph *more=malloc(room*sizeof *more);
  if(!more)return NULL;
  if(t->count)memcpy(more,t->glyph,t->count*sizeof *more);
  free(t->glyph);t->glyph=more;t->room=room;
 }
 g=t->glyph+t->count++;memset(g,0,sizeof *g);g->code=code;g->d.bpp=4;
 if((f=tx_holder(t->master,code,&d))!=NULL){
  const uint8_t *bits=f->get_glyph_bitmap(f,code);
  g->known=1;
  if(t->px==t->from){g->d=d;g->bits=bits;}
  else{g->d.adv_w=(uint16_t)((float)d.adv_w*k+0.5f);if(bits && d.bpp==4)tx_scale(g,bits,d.box_w,d.box_h,d.ofs_x,d.ofs_y,k);}
 }else if((f=tx_holder(t->px>30?&th_font_52:&th_font_30,code,&d))!=NULL){ /* an accent that the other letters lack */
  k=(float)t->px/(t->px>30?52.0f:30.0f);g->known=1;g->d.adv_w=(uint16_t)((float)d.adv_w*k+0.5f);
  if(f->get_glyph_bitmap(f,code))tx_scale(g,f->get_glyph_bitmap(f,code),d.box_w,d.box_h,d.ofs_x,d.ofs_y,k);
 }else if((b=tx_brought(code))!=NULL){
  k=(float)t->px/(float)N57_GLYPH_EM;g->known=1;g->d.adv_w=(uint16_t)((float)b->adv*k+0.5f);
  tx_scale(g,tx_file->ink+b->at,b->w,b->h,b->x,b->y,k);
 }
 return g;
}
static bool tx_dsc(const lv_font_t *f,lv_font_glyph_dsc_t *d,uint32_t code,uint32_t next)
{
 TxGlyph *g=tx_glyph(f->user_data,code);(void)next;
 if(!g || !g->known)return false;
 *d=g->d;d->is_placeholder=0;return true;
}
static const uint8_t *tx_bits(const lv_font_t *f,uint32_t code){TxGlyph *g=tx_glyph(f->user_data,code);return g?g->bits:NULL;}
static TxFont *tx_mine(const lv_font_t *f){return f && f->get_glyph_dsc==tx_dsc?f->user_data:NULL;}
/* The chain and the size of a font of the app. */
static int tx_of(const lv_font_t *f,unsigned *chain,int *px)
{
 unsigned i,k;TxFont *t=tx_mine(f);
 if(t)f=t->master;
 for(i=0;i<TX_CHAINS;i++)for(k=0;k<5 && tx_chain[i][k].f;k++)if(tx_chain[i][k].f==f){*chain=i;*px=t?t->px:tx_chain[i][k].px;return 1;}
 return 0;
}
/* The letter of f with another size. bring: with the characters of the file. */
static const lv_font_t *tx_px(const lv_font_t *f,int px,int bring)
{
 unsigned chain,k,i;int now;TxFont *t;
 if(!tx_of(f,&chain,&now))return f;
 if(px<TX_LEAST)px=TX_LEAST;
 if(px>TX_MOST)px=TX_MOST;
 for(k=0;k<4 && tx_chain[chain][k+1].f && tx_chain[chain][k].px<px;k++){}
 if(tx_chain[chain][k].px==px && !bring)return tx_chain[chain][k].f;
 if(px>30 && tx_chain[chain][k].px!=px)px&=~1;
 for(i=0;i<tx_fonts;i++)if(tx_font[i].master==tx_chain[chain][k].f && tx_font[i].px==px)return &tx_font[i].font;
 if(tx_fonts==TX_FONTS)return tx_chain[chain][k && tx_chain[chain][k].px>px?k-1:k].f;
 t=tx_font+tx_fonts++;memset(t,0,sizeof *t);
 t->master=tx_chain[chain][k].f;t->from=tx_chain[chain][k].px;t->px=px;
 t->font.get_glyph_dsc=tx_dsc;t->font.get_glyph_bitmap=tx_bits;t->font.user_data=t;
 t->font.line_height=(lv_coord_t)((t->master->line_height*px+t->from/2)/t->from);
 t->font.base_line=(lv_coord_t)((t->master->base_line*px+t->from/2)/t->from);
 return &t->font;
}
/* 1: some character is in no font of the app. */
static int tx_foreign(const lv_font_t *f,const char *s)
{
 lv_font_glyph_dsc_t d;TxFont *t=tx_mine(f);
 if(t)f=t->master;
 while(*s){const char *at=s;uint32_t c=tx_next(&s);if((unsigned char)*at>=0x80 && c!=0xb0 && !tx_holder(f,c,&d))return 1;}
 return 0;
}
/* f for this text: percent of its size (0 = 100), able to write it. */
static const lv_font_t *tx(const lv_font_t *f,unsigned percent,const char *s)
{
 unsigned chain;int px,strange=!tx_mine(f) && tx_foreign(f,s);
 if((!percent || percent==100u) && !strange)return f;
 if(!tx_of(f,&chain,&px))return f;
 return tx_px(f,percent?(px*(int)percent+50)/100:px,strange);
}
static int tx_width(const lv_font_t *f,const char *s)
{lv_point_t z;lv_txt_get_size(&z,s,f,0,0,LV_COORD_MAX,LV_TEXT_FLAG_NONE);return z.x;}
/* Smaller until it fits in the width and the height (0 = any). */
static const lv_font_t *tx_fit(const lv_font_t *f,const char *s,int width,int height)
{
 unsigned chain,turn;int px,w,strange=tx_foreign(f,s);
 for(turn=0;turn<4;turn++){
  if(!tx_of(f,&chain,&px) || px<=TX_LEAST)return f;
  w=tx_width(f,s);
  if((width<=0 || w<=width) && (height<=0 || f->line_height<=height))return f;
  if(height>0 && f->line_height>height)px=px*height/f->line_height;
  else px=w>width?px*width/w:px;
  f=tx_px(f,px,strange);
 }
 return f;
}
/* The name k of an element: the one of the user, or the usual one. */
static const char *tx_name(const N57Widget *w,unsigned k,const char *usual)
{return w && w->label[k] && tx_file?tx_file->names+w->label[k]:usual;}
