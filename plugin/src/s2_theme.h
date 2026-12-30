/* S2 themes. The decoration of a page is painted once into memory; afterwards only the parts that
 * move are copied over it. Included by ui.c after s2_draw.h. UI thread only, no files, no timers. */
#include "s2_theme_drive.h"
#include <stdlib.h>
typedef struct N57Theme Theme;
typedef uint32_t px;
enum {C_TOP,C_BOTTOM,C_LOW,C_MID,C_HIGH,C_ACCENT,C_HOT,C_CAR};
/* The driveline byte: 1 and 2, the cars of earlier files, are xDrive with six cylinders; from 16, two bits of engine
 * (four, six, V8), 4 = sDrive, 8 = without the values of the front axle. */
static unsigned th_engine_of(const struct N57Theme *t){return t->car<16?1u:t->car&3u;}
static int th_sdrive(const struct N57Theme *t){return t->car>=16 && (t->car&4u);}
static int th_no_front(const struct N57Theme *t){return t->car>=16 && (t->car&12u);}
#define TH_SWEEP 240.0f
#define TH_START 150.0f
#define TH_RINGS 8
#define TH_ROWS 24          /* rows of a dial painted per frame while preparing */
#define TH_PACK 120         /* rows packed per step */
#define TH_LOGO 16          /* rows of a logo per step */
#define TH_BAND 48          /* rows of the driveline per step */
#define TH_MAX_KB 16384u    /* beyond this the other pages are painted when they are opened */
#define TH_PAGES (N57_PAGES+N57_USER_PAGES)
#define TH_BACK 26.0f        /* degrees of the charge zone, before zero */
#define TH_NONE -2.0f        /* a dial without a value */
#define TH_NO(at) ((at)<-1.5f)
#define TH_WHITE 0xf4f6f8
#define TH_GREY 0x95a1ac
/* dim: as painted on the page, alpha at the rim. lit: opaque. turn: position on the scale, 65535 = not on it. */
typedef struct {unsigned long key;int r,size,done;px *dim,*lit;uint16_t *turn;short (*hole)[2];unsigned used;} ThRing; /* hole: of each row, the middle that has nothing to light */
typedef struct {unsigned long key;uint32_t *row;px *data;px *strip[N57_USER_WIDGETS];size_t bytes,strip_bytes[N57_USER_WIDGETS];} ThPage;
/* at: 0..1 on the scale; -1..0 below zero, in parts of the charge. */
typedef struct {int on,cx,cy;float at;ThRing *ring;Theme look;int whole;} ThDial;
typedef struct {int on,x,y,w,h,steps,lean;float at;const px *lit;px back;} ThBar;
static struct {
 unsigned long base_key;int w,h,bake,live,scout; /* scout: only start the dials */
 px *base,*ink;                  /* shared backdrop; page being painted */
 lv_obj_t *canvas,*stage;
 ThRing ring[TH_RINGS];unsigned clock;
 ThPage page[TH_PAGES];const ThPage *front;ThPage *making;
 ThDial dial[N57_USER_GAUGES];ThBar bar[N57_USER_WIDGETS];
 const Theme *t;unsigned failed;
 const N57Widget *item;          /* element being laid out: its own colours */
 struct {unsigned long key;unsigned page,step;int only,rows,more,failed;size_t size;} work; /* a page being painted ahead, one element a frame */
 int plain;lv_obj_t *root;       /* s2_plain.h: widgets instead of painting, and where they go */
} th;
/* ---- small maths: apps have no float library ---- */
static float th_cl(float x){return x<0?0:x>1?1:x;}
static float th_abs(float x){return x<0?-x:x;}
static float th_sqrt(float x)
{
 union {float f;int32_t i;} y;if(x<1e-6f)return 0;
 y.f=x;y.i=0x5f375a86-(y.i>>1);
 y.f*=1.5f-0.5f*x*y.f*y.f;y.f*=1.5f-0.5f*x*y.f*y.f;y.f*=1.5f-0.5f*x*y.f*y.f;return x*y.f;
}
static float th_atan2(float y,float x) /* degrees, 0..360 */
{
 float a=th_abs(x),b=th_abs(y),m=a>b?b/a:a>0?a/b:0,s=m*m,r;
 if(a==0 && b==0)return 0;
 r=((((-0.0117191f*s+0.0523510f)*s-0.1186426f)*s+0.1933255f)*s-0.3326770f)*s*m+0.9999993f*m;
 r*=57.29578f;if(b>a)r=90-r;
 if(x<0)r=180-r;
 return y<0?360-r:r;
}
static float th_sin(float degrees)
{
 double x=(double)degrees,s=1,q;while(x>180)x-=360;while(x<-180)x+=360;
 if(x<0){x=-x;s=-1;}
 if(x>90)x=180-x;
 x*=0.017453292519943;q=x*x;
 return (float)(s*x*(1-q/6*(1-q/20*(1-q/42*(1-q/72*(1-q/110*(1-q/156*(1-q/210))))))));
}
static float th_cos(float degrees){return th_sin(degrees+90.0f);}
/* k: 0..256 */
static px th_mix8(px a,px b,int k)
{
 uint32_t rb=(((a&0xff00ffu)*(uint32_t)(256-k)+(b&0xff00ffu)*(uint32_t)k)>>8)&0xff00ffu;
 uint32_t g=(((a&0x00ff00u)*(uint32_t)(256-k)+(b&0x00ff00u)*(uint32_t)k)>>8)&0x00ff00u;
 return 0xff000000u|rb|g;
}
static px th_mix(px a,px b,float t){return th_mix8(a,b,(int)(th_cl(t)*256.0f));}
static px th_add(px a,px b,float t)
{
 int i,k=(int)(t*256.0f);px r=0xff000000u;
 for(i=0;i<24;i+=8){int v=(int)((a>>i)&255u)+((int)((b>>i)&255u)*k>>8);r|=(px)(v>255?255:v)<<i;}
 return r;
}
static px th_ramp(const Theme *t,float at)
{return at<0.55f?th_mix(t->c[C_LOW],t->c[C_MID],at/0.55f):th_mix(t->c[C_MID],t->c[C_HIGH],(at-0.55f)/0.45f);}
/* Night: one hue, so that it does not spoil the sight in the dark. */
static px th_mono(px c)
{unsigned l=(((c>>16)&255u)*128u+((c>>8)&255u)*90u+(c&255u)*38u)>>8;return th_mix8(0,th.t->c[C_HIGH],(int)(l*243u/255u));}
static unsigned th_ink(unsigned rgb){return th.t->style==2?th_mono(rgb)&0xffffffu:rgb;}
/* The colours of the usual pages in those of the theme. */
static unsigned th_tone(unsigned rgb)
{
 px accent;
 if(!th.front)return rgb;
 accent=th.t->c[C_ACCENT];
 return th_ink((rgb==HOT?accent:rgb==SELECT?th_mix(0x101316,accent,0.22f):rgb==PANEL?0x101316:rgb)&0xffffffu);
}
/* The look of the moment. A file without its own night gets the amber one, on the same pages. */
static const Theme *th_look(const N57Model *m)
{
 static Theme amber={1,2,0,0,0,20,1,1,{0,0,0x5a2408,0xb84e12,0xff8a3c,0xff8a3c,0xffb070,0xb06a3a},0};
 const N57Screens *s=m->screens;
 if(s->theme.car)amber.car=s->theme.car; /* the same car, and the same way below zero */
 amber.needle=(unsigned char)((s->theme.needle&~1u)|1u);
 return !m->night || !n57_theme_night(s)?&s->theme:s->night.active?&s->night:&amber;
}
/* ---- what an element has of its own ---- */
enum {OWN_LOW,OWN_MID,OWN_HIGH,OWN_HOT,OWN_VALUE,OWN_NAME,OWN_FRAME};
/* Its colour, or the usual one. At night there is a single hue, so its colours wait for the day. */
static px th_own(const N57Widget *w,unsigned k,px usual)
{return w && w->own.active && th.t->style!=2 && (w->own.has>>k&1u)?w->own.c[k]:usual;}
/* The theme as this element sees it. */
static const Theme *th_mine(const N57Widget *w,Theme *o)
{
 const struct N57Own *k=&w->own;
 if(!k->active && !w->shape)return th.t;
 *o=*th.t;o->shape=w->shape;
 if(!k->active)return o;
 if(k->bezel<2)o->bezel=k->bezel;
 if(k->ring)o->ring=k->ring;
 if(k->glow<=100)o->glow=k->glow;
 if(k->needle<2)o->needle=(unsigned char)((o->needle&~1u)|k->needle);
 o->c[C_LOW]=th_own(w,OWN_LOW,o->c[C_LOW]);o->c[C_MID]=th_own(w,OWN_MID,o->c[C_MID]);
 o->c[C_HIGH]=th_own(w,OWN_HIGH,o->c[C_HIGH]);o->c[C_HOT]=th_own(w,OWN_HOT,o->c[C_HOT]);return o;
}
/* The words of an element: as they are, none, or in capitals. */
static const char *th_words(const N57Widget *w,const char *s,char out[N57_NAME])
{
 size_t i;
 if(!w->own.active || !w->own.name)return s;
 if(w->own.name==1)return "";
 for(i=0;s[i] && i<N57_NAME-1u;i++){
  unsigned char c=(unsigned char)s[i],before=i?(unsigned char)s[i-1]:0;
  out[i]=(char)((c>='a' && c<='z') || (before==0xc3 && c>=0xa0 && c!=0xb7 && c!=0xbf)?c-32:c);
 }
 out[i]=0;return out;
}
static px th_metal(float l,px c){l=0.12f+0.88f*l; /* tyres and frames can be told from the ground on the screen of the car */
 return l<0.55f?th_mix(0x07090b,c,l/0.55f):th_mix(c,0xffffff,(l-0.55f)/0.45f);}
/* ---- torque and power below zero: the engine is driven by the car ---- */
enum {BACK_ZONE,BACK_WHOLE,BACK_SIGN,BACK_ZERO,BACK_NONE};
/* A scale that starts below zero already shows it, as the user asked. */
static int th_back(unsigned id,float min){return (id==N57_TORQUE || id==N57_POWER) && min>=0?(int)(th.t->needle>>1&3u):BACK_NONE;}
static px th_back_colour(const Theme *t){unsigned k=t->needle>>3&3u;return k==0?0x2fb4ff:k==1?0x37dc86:k==2?t->c[C_ACCENT]:0xf0f4f8;}
/* The same light in the colour of the charge. */
static px th_tint(px c,px back)
{int l=(int)((((c>>16)&255u)*90u+((c>>8)&255u)*110u+(c&255u)*56u)>>8);l=l*3/2;return l<200?th_mix8(0,back,l*256/200):th_mix8(back,0xffffff,(l>255?255:l)-200);}
#include "s2_plain.h"
/* ---- painting the decoration ---- */
static void th_put(int x,int y,px c,float a)
{if(x>=0 && y>=0 && x<th.w && y<th.h && a>0){px *o=th.ink+y*th.w+x;*o=th_mix(*o,c,a);}}
static void th_hline(int x0,int x1,int y,px c,float a)
{int x;float m=(float)(x0+x1)*0.5f,h=(float)(x1-x0)*0.5f;if(th.plain)tp_hline(x0,x1,y,c,a);if(th.bake)for(x=x0;x<x1;x++)th_put(x,y,c,a*th_cl((1-th_abs((float)x-m)/h)*2.2f));}
static void th_vline(int x,int y0,int y1,px c,float a)
{int y;float m=(float)(y0+y1)*0.5f,h=(float)(y1-y0)*0.5f;if(th.plain)tp_vline(x,y0,y1,c,a);if(th.bake)for(y=y0;y<y1;y++)th_put(x,y,c,a*th_cl((1-th_abs((float)y-m)/h)*2.2f));}
static int th_width(const lv_font_t *f,const char *s)
{lv_point_t z;lv_txt_get_size(&z,s,tp_font(f),0,0,LV_COORD_MAX,LV_TEXT_FLAG_NONE);return z.x;}
/* From the top of a line to its foot. */
static int th_foot(const lv_font_t *f){const lv_font_t *g=tp_font(f);return g->line_height-g->base_line+(g==f?0:tp_shift(f));}
/* Step down until it fits. */
static const lv_font_t *th_fit(const lv_font_t *f,const char *s,int room)
{
 if(tx_mine(f) || tx_foreign(f,s))return tx_fit(tx(f,0,s),s,room,0);
 if(f==&th_font_30 && th_width(f,s)>room)f=&th_font_22;
 if(f==&th_font_22 && th_width(f,s)>room)f=&th_font_18;
 return f;
}
/* The same for a name, a unit or a text whose size the user chose. */
static const lv_font_t *th_sized(const lv_font_t *f,unsigned percent,const char *s,int room){return th_fit(tx(f,percent,s),s,room);}
static void th_text(int x,int y,int align,const lv_font_t *f,px c,const char *s)
{
 lv_draw_label_dsc_t d;int w;
 if(th.plain && *s){
  lv_obj_t *o;char ascii[128];s=tp_ascii(s,ascii,sizeof ascii);w=th_width(f,s)+4;o=raw_label(th.root,s,x-(align==1?w/2:align==2?w:0),y+tp_shift(f),w,tp_font(f),th_ink(c&0xffffffu));
  lv_obj_set_style_text_align(o,align==1?LV_TEXT_ALIGN_CENTER:align==2?LV_TEXT_ALIGN_RIGHT:LV_TEXT_ALIGN_LEFT,0);return;
 }
 if(!th.bake || !*s)return;
 lv_draw_label_dsc_init(&d);d.font=f;d.color=lv_color_hex(c&0xffffffu);w=th_width(f,s);
 lv_canvas_draw_text(th.canvas,(lv_coord_t)(x-(align==1?w/2:align==2?w:0)),(lv_coord_t)y,(lv_coord_t)(w+4),&d,s);
}
/* A thin box around an element, or a filled one. */
static void th_frame(const N57Widget *w,int x,int y,int W,int H)
{
 px c=th_own(w,OWN_FRAME,0x59646e);int i,j,fill=w->own.frame==2;const float r=9;
 if(!w->own.active || !w->own.frame)return;
 if(th.plain){tp_frame(x,y,W,H,c,fill);return;}
 if(!th.bake)return;
 for(j=0;j<H;j++)for(i=0;i<W;i++){
  float dx=(float)(i<W-1-i?i:W-1-i)+0.5f,dy=(float)(j<H-1-j?j:H-1-j)+0.5f,d=dx<dy?dx:dy;
  if(dx<r && dy<r)d=r-th_sqrt((r-dx)*(r-dx)+(r-dy)*(r-dy));
  if(d<=0){if(d>-0.5f)th_put(x+i,y+j,c,0.4f*(d+0.5f));continue;}
  if(fill)th_put(x+i,y+j,c,0.20f*th_cl(d));
  th_put(x+i,y+j,c,0.85f*th_cl(d+0.5f)*th_cl(2.0f-d));
 }
}
static void th_base(void)
{
 const Theme *t=th.t;int x,y,w=th.w,h=th.h,dark=t->style==2;uint32_t r=1;
 uint16_t *across=malloc((size_t)w*2);if(!across)return;
 for(x=0;x<w;x++){float q=th_abs((float)x-(float)w*0.5f)/((float)w*0.5f);across[x]=(uint16_t)(256.0f*(1-0.35f*q*q*th_sqrt(q)));}
 for(y=0;y<h;y++){
  int down=(int)(256.0f*(1-(1-(float)y/(float)h)*(1-(float)y/(float)h)));unsigned from=t->c[C_TOP],to=t->c[C_BOTTOM],ch[3];int i;px *o=th.base+y*w;
  if(dark){from=th_mix(0,t->c[C_LOW],0.10f);to=0;down=down*8/5>256?256:down*8/5;}
  for(i=0;i<3;i++)ch[i]=((from>>(8*i))&255u)*(unsigned)(256-down)+((to>>(8*i))&255u)*(unsigned)down; /* 8.8 */
  for(x=0;x<w;x++){
   unsigned k=across[x],n;
   if(t->weave && !dark){
    unsigned f=((unsigned)(x>>2)+(unsigned)(y>>2))&3u;
    k=k*(f<2?220u+17u*(unsigned)(x&3):159u+14u*(unsigned)(y&3))>>8;
   }
   r=r*1664525u+1013904223u;n=r>>16; /* grain: hides the bands of a dark gradient */
   o[x]=0xff000000u|((ch[2]*k+(n<<0))>>16)<<16|((ch[1]*k+n)>>16)<<8|((ch[0]*k+n)>>16);
  }
 }
 free(across);
}
#include "s2_shapes.h"
static void th_ring_paint(ThRing *g,int div,float z2,int back,int rows)
{
 const Theme *t=th.t;int x,y,i,n=g->size,r1=g->r;float R=(float)r1,s=R/174.0f,edge=R-24*s;
 float inner=edge-R*(float)t->ring/100.0f,glow=(float)t->glow/100.0f,minor=(float)(div*5);
 int fine=R>=120?10:5;
 int last=n-g->done<rows?n:g->done+rows;px face=th_mix(t->c[C_TOP],0,0.25f);
 for(y=g->done,g->done=last;y<last;y++){for(x=0;x<n;x++){
  int at=y*n+x;float dx=(float)x-(float)(n/2)+0.5f,dy=(float)y-(float)(n/2)+0.5f,r=th_sqrt(dx*dx+dy*dy),a,turn,cov;px c,l;
  g->turn[at]=65535;g->dim[at]=0;g->lit[at]=0;
  if(r>R+1.5f)continue;
  /* face: glass lit from above */
  c=th_mix(0x07090b,face,(1-r/R)*0.55f+(r<inner?0.35f*th_cl(-dy/R):0));
  if(t->bezel && r>R-7*s){
   float u=0.5f-0.5f*dy/(r+1);px m;cov=th_cl(R+1-r)*th_cl(r-(R-7*s));
   m=th_mix(0x14171a,0xaeb8c1,0.12f+0.6f*u*u+0.10f*th_cl(dy/(r+1)));
   if(r>R-2)m=th_mix(m,0x050607,0.55f);
   c=th_mix(c,m,cov);
  }
  l=c;
  if(r>inner-4){
   a=th_atan2(dy,dx)-TH_START;if(a<0)a+=360;
   turn=a/TH_SWEEP;
   if(back && a>360-TH_BACK-1){ /* the charge zone, right before zero */
    float to=360-a,k=th_cl(r-inner)*th_cl(edge-r+1)*th_cl((to-1.6f)*0.0174533f*r)*th_cl((TH_BACK-to)*0.0174533f*r+0.5f),q=(r-inner)/(edge-inner),e;px L=th_back_colour(t);
    if(k>0){
     px D=th_mix(0x0c0e10,L,0.15f);
     L=th_mix(L,0,0.42f*q*q);L=th_mix(L,0xffffff,0.30f*glow*(1-q)*(1-q));e=1-th_abs(q-0.72f)*6;if(e>0)L=th_add(L,0xffffff,0.16f*glow*e*e);
     c=th_mix(c,D,k);l=th_mix(l,L,k);
    }
    k=th_cl(r-(edge+2*s))*th_cl(edge+5*s-r)*th_cl(to*0.0174533f*r-2)*th_cl((TH_BACK-to)*0.0174533f*r+0.5f);
    c=th_mix(c,th_back_colour(t),0.40f*k);l=th_mix(l,th_back_colour(t),k);
    if(r<edge+13*s)g->turn[at]=(uint16_t)(60001.0f+to/TH_BACK*4000.0f);
   }
   if(turn<=1){
    float per=TH_SWEEP*0.0174533f*r,k=th_cl(r-inner)*th_cl(edge-r+1),e,f;int hot=turn>z2;
    if(k>0 && t->shape){
     px L=0,D=0;k*=th_dial_shape(t,turn,(r-inner)/(edge-inner),per,inner,edge-inner,div,hot,&L,&D);c=th_mix(c,D,k);l=th_mix(l,L,k);
    }else if(k>0){
     float q=(r-inner)/(edge-inner),in=(1-q)*(1-q),sep,major;px L,D;
     e=turn*minor;e-=(float)(int)(e+0.5f);sep=th_cl(th_abs(e)/minor*per-0.6f);
     f=turn*(float)div;f-=(float)(int)(f+0.5f);major=th_cl(th_abs(f)/(float)div*per-1.1f);
     L=hot?0xff3b22:th_ramp(t,th_cl(turn*0.72f+0.30f*(1-q)));
     L=th_mix(L,0,0.42f*q*q);L=th_mix(L,t->c[C_HOT],0.45f*glow*in*in*(1-q));
     e=1-th_abs(q-0.72f)*6;if(e>0)L=th_add(L,0xffffff,0.16f*glow*e*e);
     D=th_mix(0x0c0e10,L,hot?0.30f:0.17f);
     L=th_mix(th_mix(L,0,0.75f),L,sep);D=th_mix(0x050607,D,sep);
     L=th_mix(t->c[C_HOT],L,major);D=th_mix(th_mix(t->c[C_HOT],0,0.6f),D,major);
     c=th_mix(c,D,k);l=th_mix(l,L,k);
    }
    k=th_cl(r-(edge+2*s))*th_cl(edge+12*s-r);
    if(k>0){
     float parts=(float)(div*fine);
     e=turn*parts;e-=(float)(int)(e+0.5f);f=turn*(float)div;f-=(float)(int)(f+0.5f);
     e=r>edge+6*s?th_cl(1.3f-th_abs(e)/parts*per):th_cl(1.5f-th_abs(f)/(float)div*per);
     c=th_mix(c,hot?0xb0402c:0x77828c,k*e);l=th_mix(l,hot?0xff3b22:t->c[C_HIGH],k*e);
    }
    k=th_cl(r-(inner-3))*th_cl(inner-r+0.5f);c=th_mix(c,0x39424a,k);l=th_mix(l,t->c[C_HIGH],k);
    if(r<edge+13*s)g->turn[at]=(uint16_t)(turn*60000.0f);
   }
  }
  i=(int)(th_cl(R+1.5f-r)*255.0f);
  if(t->style==2){c=th_mono(c);l=th_mono(l);}
  g->dim[at]=(c&0xffffffu)|(px)i<<24;g->lit[at]=l|0xff000000u;
 }
 {const uint16_t *row=g->turn+y*n;int a=n/2,b=n/2;while(a>0 && row[a-1]==65535)a--;while(b<n && row[b]==65535)b++;g->hole[y][0]=(short)a;g->hole[y][1]=(short)b;}}
}
static ThRing *th_ring(int r,int div,float z2,int back)
{
 unsigned long key;ThRing *g=NULL;int i,size=2*r+4;int zone=(int)(z2*1000);
 key=mix(mix(mix(mix(2166136261UL,th.t,sizeof *th.t),&r,sizeof r),&div,sizeof div),&zone,sizeof zone);key=mix(key,&back,sizeof back);
 for(i=0;i<TH_RINGS;i++)if(th.ring[i].key==key && th.ring[i].lit){g=&th.ring[i];g->used=++th.clock;if(g->done<size)th_ring_paint(g,div,z2,back,th.scout?TH_ROWS:size);return g;}
 for(i=0;i<TH_RINGS;i++){
  int busy=0,k;for(k=0;k<(int)N57_USER_GAUGES;k++)busy|=th.dial[k].on && th.dial[k].ring==&th.ring[i];
  if(!busy && (!g || th.ring[i].used<g->used))g=&th.ring[i];
 }
 if(!g)return NULL;
 free(g->dim);free(g->lit);free(g->turn);free(g->hole);memset(g,0,sizeof *g);
 g->dim=malloc((size_t)size*(size_t)size*4);g->lit=malloc((size_t)size*(size_t)size*4);g->turn=malloc((size_t)size*(size_t)size*2);g->hole=calloc((size_t)size,sizeof *g->hole);
 if(!g->dim || !g->lit || !g->turn || !g->hole){free(g->dim);free(g->lit);free(g->turn);free(g->hole);memset(g,0,sizeof *g);return NULL;}
 g->key=key;g->r=r;g->size=size;g->used=++th.clock;th_ring_paint(g,div,z2,back,th.scout?TH_ROWS:size);return g;
}
/* ---- the live parts ---- */
static void th_copy(const lv_draw_ctx_t *c,int x0,int y0,int x1,int y1)
{
 int bw=lv_area_get_width(c->buf_area),y;px *out=(px*)c->buf-c->buf_area->y1*bw-c->buf_area->x1;
 for(y=y0;y<=y1;y++){
  const px *s=th.front->data+th.front->row[y];
  memcpy(out+y*bw+x0,th.base+y*th.w+x0,(size_t)(x1-x0+1)*4);
  while(*s){ /* spans of the page over the shared backdrop, from left to right */
   int at=(int)(*s>>16),n=(int)(*s&0xffffu),a=at>x0?at:x0,b=at+n-1<x1?at+n-1:x1;
   if(at>x1)break;
   if(b>=a)memcpy(out+y*bw+a,s+1+(a-at),(size_t)(b-a+1)*4);
   s+=n+1;
  }
 }
}
static float th_angle(const ThDial *d,float at){return TH_START+(at>=0?TH_SWEEP*at:d->whole?-TH_SWEEP*at:TH_BACK*at);}
static void th_needle(const lv_draw_ctx_t *c,const ThDial *d)
{
 const Theme *t=&d->look;float s=(float)d->ring->r/174.0f,a=th_angle(d,d->at),ca=th_cos(a),sa=th_sin(a),R=(float)d->ring->r;
 float from=R-24*s-R*(float)t->ring/100.0f-9*s,to=R-13*s,len=to-from,far=5.8f*s+4.5f,per=1/len;const lv_area_t *k=c->clip_area;
 float ax=(float)d->cx+ca*from,ay=(float)d->cy+sa*from,bx=(float)d->cx+ca*to,by=(float)d->cy+sa*to;
 int x,y,bw=lv_area_get_width(c->buf_area),x0=(int)(ax<bx?ax:bx)-9,x1=(int)(ax<bx?bx:ax)+9,y0=(int)(ay<by?ay:by)-9,y1=(int)(ay<by?by:ay)+9;
 px *out=(px*)c->buf-c->buf_area->y1*bw-c->buf_area->x1,tip=th_ink(0xffffff),side=th_ink(th_mix(d->at<0?th_back_colour(t):t->c[C_HOT],0,0.22f)&0xffffffu);
 if(x0<k->x1)x0=k->x1;
 if(x1>k->x2)x1=k->x2;
 if(y0<k->y1)y0=k->y1;
 if(y1>k->y2)y1=k->y2;
 for(y=y0;y<=y1;y++){int l=x0,h=x1;
 if(sa>0.05f || sa<-0.05f){ /* the part of the row that is near the line: most of the box is not */
  float mid=((float)y+0.5f-ay)*ca/sa+ax-0.5f,half=th_abs(far/sa)+1;
  if(mid-half>(float)l)l=mid-half>(float)h?h+1:(int)(mid-half);
  if(mid+half<(float)h)h=mid+half<(float)l?l-1:(int)(mid+half)+1;
 }
 for(x=l;x<=h;x++){
  float px_=(float)x+0.5f-ax,py=(float)y+0.5f-ay,u=py*ca-px_*sa,ex,ey,q,w,cover;
  if(u>far || u<-far)continue; /* most of the box is not near the line */
  u=th_cl((px_*ca+py*sa)*per);ex=px_-ca*len*u;ey=py-sa*len*u;q=ex*ex+ey*ey;
  w=(t->needle&1u)?1.5f*s+0.3f:(1.2f+4.6f*u)*s;
  if(q>(w+4)*(w+4))continue;
  q=th_sqrt(q);cover=th_cl(w-q+0.5f);
  {px *o=out+y*bw+x;*o=th_mix(*o,0,th_cl((w+4-q)/5)*0.55f);*o=th_mix(*o,py*ca-px_*sa>0?side:tip,cover);}
 }}
}
static void th_draw(lv_event_t *e)
{
 if(lv_event_get_code(e)==LV_EVENT_COVER_CHECK){lv_event_set_cover_res(e,LV_COVER_RES_COVER);return;}
 {
 lv_draw_ctx_t *c=lv_event_get_draw_ctx(e);const lv_area_t *k=c->clip_area;int bw=lv_area_get_width(c->buf_area),x,y;unsigned i;
 px *out=(px*)c->buf-c->buf_area->y1*bw-c->buf_area->x1;
 int cx0=k->x1<0?0:k->x1,cy0=k->y1<0?0:k->y1,cx1=k->x2>=th.w?th.w-1:k->x2,cy1=k->y2>=th.h?th.h-1:k->y2;
 if(!th.front || cx1<cx0 || cy1<cy0)return;
 th_copy(c,cx0,cy0,cx1,cy1);
 for(i=0;i<N57_USER_GAUGES;i++){
  const ThDial *d=th.dial+i;int n,X,Y,x0,x1,y0,y1;unsigned limit;px back=th_back_colour(&d->look);
  if(!d->on || TH_NO(d->at))continue;
  n=d->ring->size;X=d->cx-n/2;Y=d->cy-n/2;limit=(unsigned)(th_abs(d->at)*60000.0f);
  x0=X>cx0?X:cx0;x1=X+n-1<cx1?X+n-1:cx1;y0=Y>cy0?Y:cy0;y1=Y+n-1<cy1?Y+n-1:cy1;
  if(x0>x1 || y0>y1)continue;
  for(y=y0;y<=y1;y++){
   const uint16_t *turn=d->ring->turn+(y-Y)*n-X;const px *lit=d->ring->lit+(y-Y)*n-X;const short *hole=d->ring->hole[y-Y];px *o=out+y*bw;int part;
   for(part=0;part<2;part++){ /* on both sides of the hole */
    int from=part && hole[1]+X>x0?hole[1]+X:x0,to=!part && hole[0]+X-1<x1?hole[0]+X-1:x1;
    if(d->at>=0){for(x=from;x<=to;x++)if(turn[x]<limit)o[x]=lit[x];}
    else if(d->whole){for(x=from;x<=to;x++)if(turn[x]<limit)o[x]=th_ink(th_tint(lit[x],back)&0xffffffu)|0xff000000u;}
    else for(x=from;x<=to;x++)if(turn[x]>60000u && turn[x]<=60000u+limit/15u)o[x]=lit[x];
   }
  }
  th_needle(c,d);
 }
 for(i=0;i<N57_USER_WIDGETS;i++){
  const ThBar *b=th.bar+i;int x0,x1;
  if(!b->on || b->at==0 || !b->lit)continue;
  for(y=b->y>cy0?b->y:cy0;y<b->y+b->h && y<=cy1;y++){
   x0=b->x>cx0?b->x:cx0;x1=b->x+(int)(th_abs(b->at)*(float)(b->w-b->lean))-1+b->lean*(b->h-1-(y-b->y))/b->h;if(x1>cx1)x1=cx1;
   if(x1<x0)continue;
   if(b->at<0){const px *from=b->lit+(y-b->y)*b->w-b->x;for(x=x0;x<=x1;x++)out[y*bw+x]=th_ink(th_tint(from[x],b->back)&0xffffffu)|0xff000000u;}
   else memcpy(out+y*bw+x0,b->lit+(y-b->y)*b->w+x0-b->x,(size_t)(x1-x0+1)*4);
  }
 }
 }
}
static void th_dirty(int x0,int y0,int x1,int y1)
{lv_area_t a;a.x1=(lv_coord_t)x0;a.y1=(lv_coord_t)y0;a.x2=(lv_coord_t)x1;a.y2=(lv_coord_t)y1;lv_obj_invalidate_area(th.stage,&a);}
static void th_turn(ThDial *d,float to)
{
 int x0=9999,y0=9999,x1=-1,y1=-1,i,j;float a=d->at,b=to;
 if(to==d->at || (th_abs(to-d->at)<0.0005f && !TH_NO(to)))return; /* a third of a pixel at the tip */
 if(th.plain){d->at=to;tp_turn((int)(d-th.dial),to);return;}
 if((d->at<0)!=(to<0) || TH_NO(d->at)!=TH_NO(to)){d->at=to;i=d->ring->size/2;th_dirty(d->cx-i,d->cy-i,d->cx+i,d->cy+i);return;}
 for(i=0;i<=8;i++){
  float q=th_angle(d,a+(b-a)*(float)i/8),c=th_cos(q),s=th_sin(q);
  for(j=0;j<2;j++){
   float r=(float)d->ring->r*(j?0.94f:0.80f-(float)d->look.ring/100.0f);int x=d->cx+(int)(c*r),y=d->cy+(int)(s*r);
   if(x<x0)x0=x;
   if(x>x1)x1=x;
   if(y<y0)y0=y;
   if(y>y1)y1=y;
  }
 }
 d->at=to;th_dirty(x0-12,y0-12,x1+12,y1+12);
}
static void th_level(ThBar *b,float to)
{
 int a,z,down=to<0;to=(float)(int)(th_cl(th_abs(to))*(float)b->steps+0.5f)/(float)b->steps;
 if(down)to=-to;
 if(to==b->at)return;
 if(th.plain){tp_level((int)(b-th.bar),(int)(th_cl(b->at)*(float)b->steps+0.5f),(int)(th_cl(to)*(float)b->steps+0.5f));b->at=to;return;}
 if(to<0 || b->at<0){b->at=to;th_dirty(b->x,b->y,b->x+b->w,b->y+b->h-1);return;}
 a=b->x+(int)((to<b->at?to:b->at)*(float)(b->w-b->lean))-1;z=b->x+(int)((to<b->at?b->at:to)*(float)(b->w-b->lean))+1+b->lean;
 b->at=to;th_dirty(a,b->y,z,b->y+b->h-1);
}
/* ---- pieces of a page: decoration when th.bake, objects when th.live ---- */
static const char *th_unit(const N57Model *m,unsigned id)
{const char *s=unit_text(m,id);return !strcmp(s,"C")?"°C":!strcmp(s,"C/s")?"°C/s":s;}
/* In the order of the languages of text.h. The theme font has the accents. */
static const char *th_name(unsigned id)
{
 static const char *const names[3][34]={
  {"RPM","Coolant","Oil","Intake","Atmosphere","Torque","Target boost","Rail","Target rail","Intake air","Air flow",
   "Injection","Exhaust","DPF inlet","DPF pressure","Soot","Ash","Regeneration","Since regen.","Pedal","Cylinder 1",
   "Cylinder 2","Cylinder 3","Cylinder 4","Cylinder 5","Cylinder 6","Ignition","Lambda 1","Lambda 2","Throttle",
   "Wastegate","Low pressure","Boost","Power"},
  {"RPM","Refrigerante","Aceite","Admisión","Atmosférica","Par motor","Turbo objetivo","Rail","Rail objetivo",
   "Aire admisión","Caudal aire","Inyección","Escape","Entrada DPF","Presión DPF","Hollín","Ceniza","Regeneración",
   "Desde regen.","Acelerador","Cilindro 1","Cilindro 2","Cilindro 3","Cilindro 4","Cilindro 5","Cilindro 6","Avance",
   "Lambda 1","Lambda 2","Mariposa","Wastegate","Baja presión","Turbo","Potencia"},
  {"Régime","Eau","Huile","Admission","Atmosphère","Couple","Cible turbo","Rail","Cible rail","Air admis","Débit d'air",
   "Injection","Échappement","Entrée FAP","Pression FAP","Suies","Cendres","Régénération","Depuis régén.","Pédale",
   "Cylindre 1","Cylindre 2","Cylindre 3","Cylindre 4","Cylindre 5","Cylindre 6","Avance","Lambda 1","Lambda 2",
   "Papillon","Wastegate","Basse pression","Turbo","Puissance"}
 };
 return id<34u?names[language][id]:"";
}
static lv_obj_t *th_value(N57Ui *u,int x,int y,int w,int align,const lv_font_t *f,unsigned c)
{
 lv_obj_t *o=raw_label(u->screen,"--",x,y+tp_shift(f),w,tp_font(f),th_ink(c));
 lv_obj_set_style_text_align(o,align==1?LV_TEXT_ALIGN_CENTER:align==2?LV_TEXT_ALIGN_RIGHT:LV_TEXT_ALIGN_LEFT,0);return o;
}
/* A track of w x h whose lit version is revealed from the left. */
static void th_track(int slot,int x,int y,int w,int h,int steps,float z2,int blocks)
{
 ThBar *b=th.bar+slot;px *s;int i,j,lean;const Theme *t=th.t;
 steps=th_bar_steps(t,w,h,steps);lean=th_bar_slant(t,h);
 if(th.plain){b->steps=tp_cells(slot,x,y,w,h,steps,z2,blocks);b->at=0;b->on=1;return;}
 s=th.making->strip[slot];
 if(th.bake && !s && (s=malloc((size_t)w*(size_t)h*4))!=NULL){
  th.making->strip[slot]=s;th.making->strip_bytes[slot]=(size_t)w*(size_t)h*4;
  for(j=0;j<h && t->shape;j++)for(i=0;i<w;i++){
   px L=0,D=0;float k=th_bar_shape(t,(float)i+0.5f-(float)(lean*(h-1-j))/(float)h,(float)j+0.5f,(float)(w-lean),(float)h,steps,z2,&L,&D);
   if(t->style==2){L=th_mono(L);D=th_mono(D);}
   s[j*w+i]=th_mix(th.ink[(y+j)*th.w+x+i],L,k);th_put(x+i,y+j,D,k);
  }
  for(j=0;j<h && !t->shape;j++)for(i=0;i<w;i++){
   float at=blocks?((float)(i*steps/w)+0.5f)/(float)steps:(float)i/(float)w,v=h>1?(float)j/(float)h:0,cover=1;px c;
   if(blocks){float f=(float)(i*steps%w)/(float)steps,cell=(float)w/(float)steps;cover=th_cl(f-0.5f)*th_cl(cell-1-f);}
   c=at>z2?0xff3b22:th_ramp(t,0.2f+0.8f*at);c=th_mix(c,0,0.38f*v);
   if(h>8 && j<2)c=th_mix(c,0xffffff,0.35f);
   if(t->style==2)c=th_mono(c);
   s[j*w+i]=th_mix(th.ink[(y+j)*th.w+x+i],c,cover);
   th_put(x+i,y+j,th_mix(t->style==2?0:0x20262b,c,at>z2?0.30f:0.12f),cover);
  }
 }
 if(th.live){b->x=x;b->y=y;b->w=w;b->h=h;b->steps=steps;b->lean=lean;b->at=0;b->lit=s;b->back=th_back_colour(t);b->on=s!=NULL;}
}
/* The texts of files and panels are ASCII, for the fonts of LVGL. This font can write the usual ones properly. */
static const char *th_accents(const char *s)
{
 static const char *const words[][3]={
  {"\002","Acces","Accès"},{"\002","Reglages","Réglages"},{"\002","Temperatures","Températures"},{"\002","Regeneration","Régénération"},
  {"\002","Echappement","Échappement"},{"\002","Regime","Régime"},{"\002","Filtre a particules","Filtre à particules"},
  {"\001","Admision","Admisión"},{"\001","Inyeccion","Inyección"},{"\001","Filtro de particulas","Filtro de partículas"},
  {"\001","Ultimos tiempos","Últimos tiempos"},{"\001","Volver por el menu BMW","Volver por el menú BMW"}};
 unsigned i;
 if(!th.plain && (th.front || th.bake))for(i=0;i<sizeof words/sizeof *words;i++)if((unsigned)words[i][0][0]==language && !strcmp(s,words[i][1]))return words[i][2];
 return s;
}
static void th_show(lv_obj_t *o,const lv_font_t *font,unsigned rgb,char text[128])
{
 size_t n=strlen(text);
 if(!th.front){set_color(o,rgb);put_value(o,font,text);return;}
 set_color(o,th_ink(rgb));
 if(n>2 && n<120 && !strcmp(text+n-2," C"))strcpy(text+n-2," °C");
 if(!strcmp(lv_label_get_text(o),text))return;
 font=tp_font(th_fit(font,text,lv_obj_get_width(o)));lv_label_set_text(o,text);
 if(lv_obj_get_style_text_font(o,0)!=font)lv_obj_set_style_text_font(o,font,0);
}
/* The word of torque or power, which changes while the car drives the engine. Any other name is part of the decoration. */
static void th_label(N57Ui *u,const N57Widget *w,N57UserUi *s,int x,int y,int align,const lv_font_t *f,px c,const char *name,int room)
{
 static const char *const down[3][2]={{"Engine braking","Recovery"},{"Freno motor","Recuperación"},{"Frein moteur","Récupération"}};
 unsigned id=w->signal[0];int mode=th_back(id,s->min);static char kept[N57_USER_WIDGETS][2][N57_NAME];unsigned p=id==N57_POWER,k;char ascii[N57_NAME];
 s->back_from=mode!=BACK_SIGN && mode!=BACK_NONE?(s->max-s->min)*0.25f:0;s->zero=mode==BACK_ZERO;
 if(mode>=BACK_SIGN || !*name){th_text(x,y,align,f,c,name);return;}
 if(!th.live)return;
 k=(unsigned)(s-u->widget);if(k>=N57_USER_WIDGETS)return;
 snprintf(kept[k][0],N57_NAME,"%s",name);snprintf(kept[k][1],N57_NAME,"%s",th_words(w,tx_name(w,1,down[language][p]),ascii));
 for(p=0;p<2;p++){if(th.plain){tp_ascii(kept[k][p],ascii,sizeof ascii);snprintf(kept[k][p],N57_NAME,"%s",ascii);}s->names[p]=kept[k][p];}
 s->name_font[0]=f;s->name_font[1]=th_fit(f,s->names[1],room);s->name_y=y;
 s->name=th_value(u,align==1?x-room/2:align==2?x-room:x,y,room,align,f,c);lv_label_set_text(s->name,s->names[0]);
}
/* A little below zero is still zero, so that nothing flickers at idle. The part of the charge, 0..1. */
static float th_recover(N57UserUi *s,const N57Widget *w,float v)
{
 int now;
 if(s->back_from<=0)return 0;
 now=v<-(s->back?0.02f:0.04f)*s->back_from;
 if(now!=s->back){
  s->back=now;
  if(s->name){
   const lv_font_t *f=s->name_font[now];
   lv_label_set_text(s->name,s->names[now]);lv_obj_set_style_text_font(s->name,tp_font(f),0);
   lv_obj_set_pos(s->name,lv_obj_get_style_x(s->name,0),(lv_coord_t)(s->name_y+tp_shift(f)+(s->name_font[0]->line_height-f->line_height)/2));
   set_color(s->name,th_ink((now?th_back_colour(th.t):th_own(w,OWN_NAME,w->kind==N57_W_GAUGE?TH_WHITE:TH_GREY))&0xffffffu));
  }
 }
 return now?th_cl(-v/(th_back(w->signal[0],s->min)==BACK_WHOLE?s->max-s->min:s->back_from)):0; /* the whole dial keeps its scale */
}
/* Widest text the value can take. */
static void th_sample(const N57Model *m,unsigned id,const N57UserUi *s,char out[24])
{
 int two=id==N57_BOOST || (id>=N57_CORR1 && id<=N57_CORR6) || id==N57_LAMBDA1 || id==N57_LAMBDA2 || id==N57_FUEL_LOW,i;
 float hi=s->max,lo=s->min;(void)m;
 snprintf(out,24,two?"%.2f":id==N57_IGNITION?"%.1f":"%.0f",(double)(-lo*10>hi?lo:hi));
 for(i=0;out[i];i++)if(out[i]>='0' && out[i]<='9')out[i]='8';
}
static const lv_font_t *const th_digits[]={&th_font_124,&th_font_78,&th_font_46,&th_font_30,&th_font_22,&th_font_18};
static void th_cell(N57Ui *u,const N57Model *m,const N57Widget *w,N57UserUi *s,int slot,int x,int y,int W,int H)
{
 unsigned id=w->signal[0];char sample[24],words[N57_NAME];const char *unit=w->own.active && w->own.unit?"":th_unit(m,id),*name=th_words(w,tx_name(w,0,th_name(id)),words);px ink=th_own(w,OWN_NAME,TH_GREY),digits=th_own(w,OWN_VALUE,TH_WHITE);
 int isbar=w->kind==N57_W_BAR,flat=H<76,full=W,i,vw,uw,room,tot,left,vy,uy,thick=0;const lv_font_t *f,*nf,*uf;
 float z2=1.1f;
 if(id==N57_REGEN){strcpy(sample,"Inactive");i=3;unit="";}else{th_sample(m,id,s,sample);i=0;}
 if(flat){ /* one line: name on the left, value on the right */
  int track=isbar?(th.t->shape && H>=44?10:6):0,line=H-(track?track+8:0);nf=th_sized(&th_font_22,w->zoom[1],name,W/2-12);if(w->zoom[1])nf=tx_fit(nf,name,0,line+4);
  uf=th_sized(&th_font_18,w->zoom[2],unit,W/3);uw=*unit?th_width(uf,unit)+6:0;
  for(i=i<2?2:i;i<5;i++)if(th_digits[i]->line_height<=line+4 && th_width(th_digits[i],sample)+uw+th_width(nf,name)+24<=W)break;
  if(w->own.active && (i+=w->own.size)>5)i=5;
  f=th_digits[i];if(w->zoom[0])f=tx_fit(tx(f,w->zoom[0],sample),sample,W-uw-20-(*name?th_width(nf,name)+8:0),line+4);
  vw=th_width(f,sample)+4;if(nf->line_height>f->line_height && !w->zoom[1])nf=th_fit(f,name,W/2-12);
  if(!*name){W=vw+uw+16<W?W-(W-vw-uw-16)/2:W;} /* alone: in the middle */
  th_label(u,w,s,x+8,y+(line-nf->line_height)/2,0,nf,ink,name,W/2-12);
  vy=y+(line-f->line_height)/2;uy=vy+th_foot(f)-th_foot(uf);
  if(uw)th_text(x+W-8,uy,2,uf,ink,unit);
  if(th.live){s->font=f;s->value=th_value(u,x+W-8-uw-vw,vy,vw,2,f,digits);}
  if(track)th_track(slot,x+8,y+H-track-4,full-16,track,(full-16)/2,z2,0);
  return;
 }
 if(isbar)thick=th_bar_height(th.t,6,H); /* as before for the bar of the theme, tall or not */
 room=H-30-(isbar?thick+16:4);nf=th_sized(H>150?&th_font_30:&th_font_22,w->zoom[1],name,W-12);if(w->zoom[1])nf=tx_fit(nf,name,0,H/2);
 if(w->zoom[1]>100)room-=nf->line_height-(H>150?34:25);
 for(;i<5;i++){
  uf=i<2?&th_font_30:i==2?&th_font_22:&th_font_18;uw=*unit?th_width(uf,unit)+8:0;
  if(th_digits[i]->line_height<=room && th_width(th_digits[i],sample)+uw+14<=W)break;
 }
 if(w->own.active && (i+=w->own.size)>5)i=5;
 f=th_digits[i];uf=th_sized(i<2?&th_font_30:i==2?&th_font_22:&th_font_18,w->zoom[2],unit,W/2);uw=*unit?th_width(uf,unit)+8:0;
 if(w->zoom[0] || w->zoom[2])f=tx_fit(tx(f,w->zoom[0],sample),sample,W-uw-10,H-(*name?nf->line_height+4:0)-(isbar?thick+14:0));
 vw=th_width(f,sample)+4;tot=vw+uw;left=x+(W-tot)/2;
 {int over=*name?nf->line_height+8:0,block=over+f->line_height+(isbar?thick+14:0),top=y+(H-block)/2;
  if(top<y)top=y;
  th_label(u,w,s,x+W/2,top,1,nf,ink,name,W-12);
  vy=top+over;uy=vy+th_foot(f)-th_foot(uf);
  if(uw)th_text(left+vw+8,uy,0,uf,ink,unit);
  if(th.live){s->font=f;s->value=th_value(u,left,vy,vw,uw?2:1,f,digits);}
  if(isbar)th_track(slot,x+W/8,vy+f->line_height+10,W*3/4,H>150?th_bar_height(th.t,10,H):thick,W*3/8,z2,0);
 }
}
static void th_gauge(N57Ui *u,const N57Model *m,const N57Widget *w,N57UserUi *s,int k,int x,int y,int W,int H)
{
 unsigned id=w->signal[0];int size=W<H?W:H,r=size/2-4,cx=x+W/2,cy=y+H/2,div,decimals=0,i,small=r<120;char text[24],words[N57_NAME];const char *name=th_words(w,tx_name(w,0,th_name(id)),words);
 float z2=w->zoned?(((float)shown(m,id,w->zone[1])-s->min)/(s->max-s->min)):1.1f,inner;ThRing *g;ThDial *d=th.dial+k;const lv_font_t *f;
 div=divisions(s->max-s->min,small?4:5,&decimals);
 if(th.live)d->on=0;
 if(th.plain){g=NULL;tp_gauge(k,cx,cy,r,div,z2);}
 else if((g=th_ring(r,div,z2,th_back(id,s->min)==BACK_ZONE))==NULL){th.failed=1;return;}
 if(th.scout){if(g->done<g->size)th.scout=2;return;}
 if(th.bake){
  int n=g->size,ix,iy;
  for(iy=0;iy<n;iy++)for(ix=0;ix<n;ix++){
   px c=g->dim[iy*n+ix];int X=cx-n/2+ix,Y=cy-n/2+iy;
   if(c>>24 && X>=0 && X<th.w && Y>=0 && Y<th.h){px *o=th.ink+Y*th.w+X;*o=c>>24==255?c:th_mix8(*o,c,(int)(c>>24)+1);}
  }
 }
 inner=(float)r*(1-24.0f/174.0f-(float)th.t->ring/100.0f);
 f=&th_font_18;
 for(i=0;i<=div && !(w->own.active && w->own.scale);i++){
  float a=TH_START+TH_SWEEP*(float)i/(float)div;int tw,R;
  snprintf(text,sizeof text,"%.*f",decimals,(double)(s->min+(s->max-s->min)*(float)i/(float)div));tw=th_width(f,text);
  R=(int)(inner-6-(th_abs(th_cos(a))*(float)tw+th_abs(th_sin(a))*(float)f->line_height)*0.5f);
  th_text(cx+(int)(th_cos(a)*(float)R),cy+(int)(th_sin(a)*(float)R)-f->line_height/2,1,f,0xc6ced5,text);
 }
 th_sample(m,id,s,text);
 for(i=1;i<5;i++)if((float)th_width(th_digits[i],text)<=inner*(small?0.80f:0.95f) && (float)th_digits[i]->line_height<inner*0.62f)break;
 if(w->own.active && (i+=w->own.size)>5)i=5;
 s->font=th_digits[i];if(w->zoom[0])s->font=tx_fit(tx(s->font,w->zoom[0],text),text,(int)(inner*1.7f),(int)(inner*0.95f));
 {int top=cy-s->font->line_height/2-(small?2:6);const lv_font_t *uf=th_sized(small?&th_font_18:&th_font_22,w->zoom[2],th_unit(m,id),r),*nf=th_sized(small?&th_font_22:&th_font_30,w->zoom[1],name,r*7/6);
  if(th.live){{int vw=th_width(s->font,text)+8;s->value=th_value(u,cx-vw/2,top,vw,1,s->font,th_own(w,OWN_VALUE,TH_WHITE));}d->look=*th.t;d->cx=cx;d->cy=cy;d->at=TH_NONE;d->ring=g;d->on=1;}
  if(!(w->own.active && w->own.unit))th_text(cx,top+s->font->line_height+(small?0:4),1,uf,th_own(w,OWN_NAME,TH_GREY),th_unit(m,id));
  if(w->zoom[1])nf=tx_fit(nf,name,0,r*2/5);
  th_label(u,w,s,cx,cy+(int)((float)r*0.64f)+(w->zoom[1]?((small?25:34)-nf->line_height)/2:0),1,nf,th_own(w,OWN_NAME,TH_WHITE),name,r*7/6);
  if(th.live)d->whole=th_back(id,s->min)==BACK_WHOLE;
 }
}
static void th_shift(const N57Model *m,const N57Widget *w,N57UserUi *s,int slot,int x,int y,int W,int H)
{
 int scale=H>=52 && !(w->own.active && w->own.scale),bh=scale?H-26:H-8,n=W/10,i,dec=0,div;float top=s->max;char text[16];
 float z2=w->zoned?((float)shown(m,w->signal[0],w->zone[1])-s->min)/(s->max-s->min):0.86f;
 if(n>68)n=68;
 th_track(slot,x+8,y+2,W-16,bh,n,z2,1);
 if(!scale)return;
 div=divisions(s->max-s->min,6,&dec);
 for(i=0;i<=div;i++){
  float v=s->min+(top-s->min)*(float)i/(float)div,at=(float)i/(float)div;
  if(top>=2000)snprintf(text,sizeof text,(int)v%1000?"%.1f":"%.0f",(double)v/1000);else snprintf(text,sizeof text,"%.*f",dec,(double)v);
  th_text(x+8+(int)(at*(float)(W-16)),y+bh+6,1,&th_font_18,at>z2?0xff5a3c:th_own(w,OWN_NAME,0xaab4bd),text);
 }
}
/* The mask of a logo is coarse: its edges are interpolated, so no stairs remain. */
static void th_badge(const N57Model *m,const N57Widget *w,int x,int y,int W,int H)
{
 const N57Art *a=&m->screens->art[w->badge-1];const unsigned char *run=m->screens->runs+a->offset;
 int aw=(int)a->width,ah=(int)a->height,bw=W*w->magnify/100,bh=H*w->magnify/100,i,j,col=0,row=0,from=th.work.rows-1,to=from+TH_LOGO;unsigned k;unsigned char *mask;
 if(th.plain)tp_badge(m,w,x,y,W,H);
 if(!th.bake)return;
 if(bw*ah>bh*aw)bw=bh*aw/ah;else bh=bw*ah/aw;
 if(bw<1 || bh<1 || (mask=calloc((size_t)(aw+2)*(size_t)(ah+2),1))==NULL)return;
 for(k=0;k<a->size && row<ah;k++){
  int n=1+(run[k]&31);
  for(i=0;i<n && col<aw;i++)mask[(row+1)*(aw+2)+1+col++]=(unsigned char)(run[k]>>5);
  if(col==aw){col=0;row++;}
 }
 x+=(W-bw)/2;y+=(H-bh)/2;
 if(to<=bh){th.work.more=1;th.work.rows=to+1;}else to=bh+1;
 for(j=from;j<to;j++)for(i=-1;i<=bw;i++){
  float sum[5]={0,0,0,0,0},all;int q,sx,sy;px c=0;float r=0,g=0,b=0;
  float u=((float)i+0.5f)*(float)aw/(float)bw,v=((float)j+0.5f)*(float)ah/(float)bh;
  /* 5x5 mask cells with a soft weight: turns the steps of a slope into a line */
  for(sy=-2;sy<=2;sy++)for(sx=-2;sx<=2;sx++){
   int mx=(int)(u+1000)-1000+sx,my=(int)(v+1000)-1000+sy;float dx=(float)mx+0.5f-u,dy=(float)my+0.5f-v,k2=dx*dx+dy*dy,e=1-k2/4.4f;
   if(e<=0)continue;
   sum[mx<-1 || my<-1 || mx>aw || my>ah?0:mask[(my+1)*(aw+2)+mx+1]]+=e*e;
  }
  all=sum[0]+sum[1]+sum[2]+sum[3]+sum[4];
  {float ink=1-sum[0]/all,cover=th_cl((ink-0.5f)*3.2f*(float)bw/(float)aw*0.5f+0.5f);
   if(cover<=0 || ink<=0)continue;
   for(q=1;q<=4;q++){float z=sum[q]/(all*ink);z=z*z*z;sum[q]=z;}
   all=sum[1]+sum[2]+sum[3]+sum[4];
   for(q=1;q<=4;q++){unsigned p=w->ink[q-1];r+=(float)((p>>16)&255u)*sum[q];g+=(float)((p>>8)&255u)*sum[q];b+=(float)(p&255u)*sum[q];}
   c=(px)(r/all+0.5f)<<16|(px)(g/all+0.5f)<<8|(px)(b/all+0.5f);
   th_put(x+i,y+j,c,cover);}
 }
 free(mask);
}
/* The driveline seen from above: a chassis, the engine over it. Metal takes the metal colour, the shafts that drive the accent. */
static void th_drive_at(int x,int y,float w,float s[3])
{
 const unsigned char *q=(!th_sdrive(th.t) && y<TH_DRIVE_FRONT?th_drive_front:th_drive_rear)+(y*TH_DRIVE_W+x)*2;
 float a=(float)q[1]/255.0f,e=0;int ex=x-TH_ENGINE_X,ey=y-TH_ENGINE_Y;
 if(ex>=0 && ey>=0 && ex<TH_ENGINE_W && ey<TH_ENGINE_H){
  const unsigned char *o=th_engine[th_engine_of(th.t)]+(ey*TH_ENGINE_W+ex)*2;
  e=(float)o[1]/255.0f;s[0]+=w*e*(float)(o[0]&127)/127.0f;
 }
 a*=1-e;s[0]+=w*a*(float)(q[0]&127)/127.0f;s[1]+=w*(a+e);
 if(q[0]&128)s[2]+=w*a;
}
/* From its row `from`, a band of rows. 1 = there is more. */
static int th_drive(int cx,int y0,int H,int from,int rows)
{
 int W=H*TH_DRIVE_W/TH_DRIVE_H,x,y,p,q;
 for(y=from;y<H && y<from+rows;y++)for(x=0;x<W;x++){
  float u=((float)x+0.5f)*TH_DRIVE_W/(float)W-0.5f,v=((float)y+0.5f)*TH_DRIVE_H/(float)H-0.5f,s[3]={0,0,0};int ux=(int)(u+1)-1,uy=(int)(v+1)-1;
  for(q=0;q<2;q++)for(p=0;p<2;p++){
   int X=ux+p,Y=uy+q;float w=(1-th_abs(u-(float)X))*(1-th_abs(v-(float)Y));
   if(w>0 && X>=0 && Y>=0 && X<TH_DRIVE_W && Y<TH_DRIVE_H)th_drive_at(X,Y,w,s);
  }
  if(s[1]<0.004f)continue;
  th_put(cx-W/2+x,y0+y,th_mix(th_metal(s[0]/s[1],th.t->c[C_CAR]),th_metal(s[0]/s[1],th.t->c[C_ACCENT]),s[2]/s[1]),s[1]);
 }
 return y<H;
}
static const char *const th_block_names[3][8][5]={
 {{"Sport","Boost","Oil","Coolant","RPM"},{"xDrive","DSC state","Front target","VTG protection",""},
  {"Temperatures","Oil","Coolant","Intake air","DPF inlet"},{"Turbo","Boost","Absolute pressure","Absolute target","Air flow"},
  {"Timing","0-100","100-200","100-0","Peak braking"},{"Shortcuts","Up","Down","iDrive press","Android Auto"},
  {"DPF","Regeneration","Soot","Pressure drop","Since regeneration"},
  {"Injection","Rail pressure","Cylinders 1 / 2","Cylinders 3 / 4","Cylinders 5 / 6"}},
 {{"Sport","Turbo","Aceite","Refrigerante","RPM"},{"xDrive","Estado DSC","Objetivo del.","Protección VTG",""},
  {"Temperaturas","Aceite","Refrigerante","Aire admisión","Entrada DPF"},{"Turbo","Sobrepresión","Presión absoluta","Objetivo absoluto","Caudal aire"},
  {"Tiempos","0-100","100-200","100-0","Pico frenada"},{"Accesos","Arriba","Abajo","Pulsar iDrive","Android Auto"},
  {"DPF","Regeneración","Hollín","Presión diferencial","Desde regeneración"},
  {"Inyección","Presión rail","Cilindros 1 / 2","Cilindros 3 / 4","Cilindros 5 / 6"}},
 {{"Sport","Turbo","Huile","Eau","Régime"},{"xDrive","État DSC","Consigne AV","Protection VTG",""},
  {"Températures","Huile","Eau","Air admis","Entrée FAP"},{"Turbo","Suralimentation","Pression absolue","Cible absolue","Débit d'air"},
  {"Chronos","0-100","100-200","100-0","Pic de frein"},{"Accès","Haut","Bas","Appui iDrive","Android Auto"},
  {"FAP","Régénération","Suies","Pression différentielle","Depuis régénération"},
  {"Injection","Pression rail","Cylindres 1 / 2","Cylindres 3 / 4","Cylindres 5 / 6"}}};
/* The centre panel. The texts of s2_render_block go to the same labels as before. The front axle values of the xDrive panel can be
 * left out; with rear drive they do not exist, nor does the protection of the transfer case. */
static void th_block(N57Ui *u,const N57Widget *w,int x,int y,int W,int H)
{
 const char *const *usual=th_block_names[language][w->panel-1];const char *names[5];int i,xd=w->panel==2,car=xd && th.t->car && W>=360,shown=0,k=0;px accent=th.t->c[C_ACCENT];
 int show[4];unsigned big=w->zoom[0],little=w->zoom[1];
 for(i=0;i<5;i++)names[i]=tx_name(w,(unsigned)i,usual[i]);
 if(xd && th_sdrive(th.t) && !w->label[0])names[0]="sDrive";
 if(th.bake && car){ /* the light on the ground, then the driveline, some rows a step; the words follow */
  int ch=H-72,cx=x+W/2,top=y+44,light=ch+40,from=th.work.rows,gx,gy;
  if(from<light){
   float ia=1/((float)W*0.52f),ib=1/((float)ch*0.58f);
   for(gy=top-20+from;gy<top-20+from+TH_BAND && gy<top+ch+20;gy++){
    float b=(float)(gy-top-ch/2)*ib,left=1-b*b;px *o=th.ink+gy*th.w;
    if(left>0 && gy>=0 && gy<th.h)for(gx=x;gx<x+W;gx++){float d=(float)(gx-cx)*ia,q=left-d*d;if(q>0)o[gx]=th_add(o[gx],th.t->c[C_MID],0.20f*q*q);}
   }
   th.work.rows=from+TH_BAND<light?from+TH_BAND:light;th.work.more=1;return;
  }
  if(from<light+ch){th_drive(cx,top,ch,from-light,TH_BAND);th.work.rows=from+TH_BAND<light+ch?from+TH_BAND:light+ch;th.work.more=1;return;}
 }
 for(i=0;i<4;i++){show[i]=!xd || (i<3 && !(i==1 && th_no_front(th.t)) && !(i==2 && th_sdrive(th.t)));shown+=show[i];}
 th_text(x+W/2,y+4,1,th_fit(&th_font_30,names[0],W),accent,names[0]);
 if(th.live){u->read_font=tx_fit(tx(&th_font_30,big,"0"),"0",0,car?72:big?(H-76)/shown-20:0);u->panel_id=w->panel;u->panel_time=0;u->block[0]=th_value(u,x,y,1,1,&th_font_18,TH_WHITE);lv_obj_add_flag(u->block[0],LV_OBJ_FLAG_HIDDEN);
  for(i=0;i<4;i++){ /* those left out are still written to */
   u->block[1+i*2]=th_value(u,x,y,1,1,&th_font_18,TH_GREY);lv_obj_add_flag(u->block[1+i*2],LV_OBJ_FLAG_HIDDEN);
   if(!show[i]){u->block[2+i*2]=th_value(u,x,y,1,1,&th_font_18,TH_GREY);lv_obj_add_flag(u->block[2+i*2],LV_OBJ_FLAG_HIDDEN);}
  }}
 if(car){
  int ch=H-72,cw=ch*TH_DRIVE_W/TH_DRIVE_H,cx=x+W/2,top=y+44,side=(W-cw)/2-8;const lv_font_t *font=&th_font_22;
  if(th.plain)tp_drive(cx,top,ch,W);
  for(i=0;i<4;i++)if(show[i] && th_fit(&th_font_22,names[i+1],side)!=font && !tx_foreign(font,names[i+1]))font=&th_font_18; /* one size for all */
  if(little)font=tx_fit(tx(&th_font_22,little,"0"),"0",0,44);
  for(i=0;i<4;i++)if(show[i]){
   /* The front axle at the top left, in the height of the wheel; the state of the DSC at the right; the transfer case below. Without
    * a front axle to tell about, the rest goes in one line at the height of the transfer case. */
   static const float at[]={0.06f,0.06f,0.66f};
   int left=th_no_front(th.t)?i==0:i==1,vx=left?x:x+W-side,vy=top+(int)((float)ch*(i==1?0.34f:th_no_front(th.t)?0.66f:at[i]));
   const lv_font_t *f=th_fit(font,names[i+1],side),*v=i==1 && !big?tx(&th_font_30,150,"0"):u->read_font;
   th_text(vx+side/2,vy,1,f,TH_GREY,names[i+1]);
   if(th.live)u->block[2+i*2]=th_value(u,vx,vy+f->line_height+3,side,1,v,TH_WHITE);
  }
 }else{
  int gap=(H-76)/shown;
  for(i=0;i<4;i++)if(show[i]){
   int at=y+46+k++*gap;
   th_hline(x+12,x+W-12,at,0xffffff,0.22f);
   {const lv_font_t *f=th_sized(&th_font_22,little,names[i+1],W-10);if(little)f=tx_fit(f,names[i+1],0,gap/2);
    th_text(x+W/2,at+gap*27/100-10+(little?(25-f->line_height)/2:0),1,f,TH_GREY,names[i+1]);}
   if(th.live)u->block[2+i*2]=th_value(u,x+4,at+gap*71/100-u->read_font->line_height/2,W-8,1,u->read_font,TH_WHITE);
  }
 }
 if(th.live)u->block[9]=th_value(u,x,y+H-22,W,1,&th_font_18,TH_GREY);
}
/* Three curves that can be told apart, whatever the accent; by night by their lightness alone. */
/* The curves of a chart: its own three colours, or those that go with the theme. */
static unsigned th_curve(unsigned i)
{
 static const unsigned day[]={0,0x6bbaff,0x6ed6b6},night[]={0xffffff,0xb0b0b0,0x767676};unsigned a=th.t->c[C_ACCENT];
 if(th.t->style==2)return th_ink(night[i]);
 if(th.item && th.item->own.active && (th.item->own.has>>i&1u))return th.item->own.c[i];
 return i==0?a:i==1 && (a&255u)>(a>>16)?0xffb547:day[i];
}
static void th_chart(N57Ui *u,const N57Widget *w,N57UserUi *s,int x,int y,int W,int H)
{
 unsigned i;lv_obj_t *c;
 for(i=0;i<w->count;i++){
  unsigned color=th_curve(i);char words[N57_NAME];const char *name=th_words(w,tx_name(w,i,th_name(w->signal[i])),words);const lv_font_t *f=th_sized(&th_font_22,w->zoom[1],name,(W-20)/w->count-6);
  if(w->zoom[1])f=tx_fit(f,name,0,32);
  th_text(x+10+(int)i*(W-20)/w->count,y+4+(w->zoom[1]?(25-f->line_height)/2:0),0,f,color,name);
 }
 if(w->axis.active){
  ChartBox o;int k;ax_box(w,W,H,&th_font_18,&o);
  for(k=0;k<=o.rows;k++)th_hline(x+o.left,x+o.right,y+o.bottom-(o.bottom-o.top)*k/o.rows,0xffffff,0.16f);
  for(k=0;k<=(int)w->axis.seconds;k+=o.step)th_vline(x+o.right-(o.right-o.left)*k/(int)w->axis.seconds,y+o.top,y+o.bottom,0xffffff,0.10f);
 }else for(i=0;i<5;i++)th_hline(x+8,x+W-10,y+34+(int)i*(H-44)/4,0xffffff,0.14f);
 if(!th.live)return;
 user_chart(u,w,s,x,y,W,H); /* same data path; the box, the grid and the names come from the decoration */
 c=lv_obj_get_child(u->screen,-1);lv_obj_set_style_bg_opa(c,LV_OPA_TRANSP,0);lv_obj_set_style_border_width(c,0,0);
 for(i=0;i<w->count;i++)lv_obj_add_flag(lv_obj_get_child(c,(int)i+1),LV_OBJ_FLAG_HIDDEN);
 lv_obj_set_style_bg_opa(s->chart,LV_OPA_TRANSP,LV_PART_MAIN);lv_chart_set_div_line_count(s->chart,0,0);
}
static int page_accents(void){return th.front && !th.plain;}
static const lv_font_t *page_font(const lv_font_t *f)
{
 if(!page_accents())return f;
 return f==&lv_font_montserrat_14?&th_font_18:f==&lv_font_montserrat_20?&th_font_22:f==&lv_font_montserrat_28?&th_font_30:f;
}
/* The torque that the front axle is asked for is the figure of the xDrive panel. */
static const lv_font_t *th_front_font(const N57Ui *u)
{unsigned i;for(i=0;u->user && i<u->user->count;i++)if(u->user->widget[i].panel==2)return th.t->car && !u->user->widget[i].zoom[0] && !th_no_front(th.t)?tx(&th_font_30,150,"0"):u->read_font;return u->read_font;}
static int th_dressed(void){return th.front!=NULL;}
static int th_rear(void){return th_sdrive(th.t);}
/* A logo on a page without a theme, for a host that cannot draw it. */
static void th_logo(N57Ui *u,const N57Model *m,const N57Widget *w,int x,int y,int W,int H)
{th.t=&m->screens->theme;th.root=u->screen;tp_badge(m,w,x,y,W,H);}
static void th_tabs(const N57Model *m,unsigned front)
{
 unsigned order[N57_TABS],count=n57_page_order(m,order),i,n=0,k=0;int y,x,top=th.h-46;
 for(i=0;i<count;i++)n+=n57_visible(m,order[i]);
 if(!n)return;
 th_hline(0,th.w,top,0xffffff,0.30f);
 for(i=0;i<count;i++)if(n57_visible(m,order[i])){
  int w=th.w/(int)n,cx=(int)k++*th.w/(int)n+w/2,on=order[i]==front;px a=th.t->c[C_ACCENT];
  const char *s=order[i]>=N57_PAGES?th_accents(m->screens->page[order[i]-N57_PAGES].title):page_name(m,order[i]);char t[192];
  if(order[i]>=N57_PAGES && m->screens->page[order[i]-N57_PAGES].label)s=m->screens->names+m->screens->page[order[i]-N57_PAGES].label;
  if(order[i]<N57_PAGES)s=display_text(s,language,t,sizeof t);
  if(on && th.plain){
   int half=w/2<107?w/2:107,mark=half<46?half-4:46,j;
   for(j=1;j<6;j++)tp_box(cx-half*j/6,top+2,half*j/3,th.h-top-2,a,0.035f,0);
   tp_box(cx-mark,top,2*mark,2,a,1,0);
  }else if(on){
   int half=w/2<107?w/2:107,mark=half<46?half-4:46;
   for(y=top+2;y<th.h;y++)for(x=cx-half;x<cx+half;x++){float q=1-th_abs((float)(x-cx))/(float)half;th_put(x,y,a,0.26f*q*q*(float)(th.h-y)/44.0f);}
   for(x=cx-mark;x<cx+mark;x++){float q=th_cl((1-th_abs((float)(x-cx))/(float)mark)*3);th_put(x,top,a,q);th_put(x,top+1,a,q);}
  }
  th_text(cx,top+12,1,th_fit(&th_font_22,s,w-6),on?0xffffff:0x8e99a3,s);
 }
}
static void th_layout(N57Ui *u,const N57Model *m,const N57UserPage *p)
{
 int g[4];unsigned i,j,dials=0;
 n57_ui_grid(u,g);
 for(i=0;i<p->count;i++){
  const N57Widget *w=p->widget+i;N57UserUi spare,*s=th.live?u->widget+i:&spare;const Theme *shared=th.t;Theme own;
  int x=g[0]+w->x*g[2]+4,y=g[1]+w->y*g[3],W=w->w*g[2]-8,H=w->h*g[3]-8;
  if(th.bake && th.work.only!=(int)i+1){dials+=w->kind==N57_W_GAUGE;continue;}
  if(!th.live)memset(&spare,0,sizeof spare);
  if(w->kind!=N57_W_TEXT && w->kind!=N57_W_CHART){
   usual_range(m,w,&s->min,&s->max);s->min=(float)shown(m,w->signal[0],s->min);s->max=(float)shown(m,w->signal[0],s->max);
  }
  th.item=w;th.t=th_mine(w,&own);th_frame(w,x,y,W,H);
  if(w->badge)th_badge(m,w,x,y,W,H);
  else if(w->panel)th_block(u,w,x,y,W,H);
  else switch(w->kind){
   case N57_W_GAUGE:th_gauge(u,m,w,s,(int)dials++,x,y,W,H);break;
   case N57_W_CHART:th_chart(u,w,s,x,y,W,H);break;
   case N57_W_SHIFT:th_shift(m,w,s,(int)i,x,y,W,H);break;
   case N57_W_TEXT:{
    static const lv_font_t *const size[]={&th_font_30,&th_font_22,&th_font_18};char words[N57_NAME];
    const char *text=th_words(w,tx_name(w,0,w->text),words);const lv_font_t *f=th_sized(size[w->own.active?w->own.size:0],w->zoom[0],text,W);
    if(w->zoom[0])f=tx_fit(f,text,0,H+6);
    th_text(x+W/2,y+(H-f->line_height)/2,1,f,th_own(w,OWN_VALUE,TH_WHITE),text);break;}
   default:th_cell(u,m,w,s,(int)i,x,y,W,H);
    /* a hairline between two neighbours */
    for(j=0;j<p->count;j++){
     const N57Widget *o=p->widget+j;
     if((o->kind==N57_W_NUMBER || o->kind==N57_W_BAR) && o->y==w->y && o->x==w->x+w->w)th_vline(x+W+4,y+6,y+H-6,0xffffff,0.24f);
     if((o->kind==N57_W_NUMBER || o->kind==N57_W_BAR) && o->x==w->x && o->w==w->w && o->y==w->y+w->h)th_hline(x,x+W,y+H+3,0xffffff,0.18f);
    }
  }
  th.t=shared;th.item=NULL;
 }
}
/* Only what differs from the shared backdrop is kept. */
static int th_pack(ThPage *p) /* a band of rows a step: first the size, then the pixels. 1 = go on */
{
 int x,y=th.work.rows%th.h,pass=th.work.rows/th.h,last=y+TH_PACK<th.h?y+TH_PACK:th.h;size_t n=th.work.size;px *d=p->data;
 if(!p->row)p->row=malloc((size_t)th.h*sizeof *p->row);
 if(!p->row)return -1;
 for(;y<last;y++,th.work.rows++){
  const px *a=th.ink+y*th.w,*b=th.base+y*th.w;
  if(pass)p->row[y]=(uint32_t)n;
  for(x=0;x<th.w;){
   int from,end,gap;
   while(x<th.w && a[x]==b[x])x++;
   if(x==th.w)break;
   from=x;end=x+1;
   for(gap=0,x++;x<th.w && gap<12;x++){if(a[x]==b[x])gap++;else{gap=0;end=x+1;}}
   if(pass){d[n]=(px)from<<16|(px)(end-from);memcpy(d+n+1,a+from,(size_t)(end-from)*4);}
   n+=(size_t)(end-from)+1;x=end;
  }
  if(pass)d[n]=0;
  n++;
 }
 th.work.size=n;
 if(last<th.h)return 1;
 if(!pass){p->data=malloc(n*sizeof *d);th.work.size=0;return p->data?1:-1;}
 p->bytes=n*sizeof *d+(size_t)th.h*sizeof *p->row;return 0;
}
static void th_drop(ThPage *p)
{unsigned i;free(p->row);free(p->data);for(i=0;i<N57_USER_WIDGETS;i++)free(p->strip[i]);memset(p,0,sizeof *p);}
static void th_stop(void)
{if(th.work.key){free(th.ink);th.ink=NULL;th_drop(th.page+th.work.page);memset(&th.work,0,sizeof th.work);}}
static void th_free(void)
{
 unsigned i;
 th_stop();
 for(i=0;i<TH_PAGES;i++)th_drop(th.page+i);
 for(i=0;i<TH_RINGS;i++){free(th.ring[i].dim);free(th.ring[i].lit);free(th.ring[i].turn);free(th.ring[i].hole);}
 free(th.base);free(th.ink);memset(&th,0,sizeof th);
}
static unsigned long th_key(const N57Model *m)
{
 unsigned long h=mix(2166136261UL,&m->screens_serial,sizeof m->screens_serial);
 h=mix(h,&m->available,sizeof m->available);h=mix(h,&language,sizeof language);h=mix(h,&m->units_cv,sizeof m->units_cv);
 h=mix(h,&m->screens->signature,sizeof m->screens->signature);
 return mix(h,m->identity,strlen(m->identity))|1u;
}
/* What the theme holds in memory. */
static unsigned th_kb(void)
{
 unsigned i,j;size_t n=(size_t)th.w*(size_t)th.h*4;
 for(i=0;i<TH_RINGS;i++)n+=(size_t)th.ring[i].size*(size_t)th.ring[i].size*10;
 for(i=0;i<TH_PAGES;i++){n+=th.page[i].bytes;for(j=0;j<N57_USER_WIDGETS;j++)n+=th.page[i].strip_bytes[j];}
 return (unsigned)(n/1024);
}
/* One step of the decoration of a page: the backdrop with the tabs, each element, the packing. 1 = go on, 0 = ready, -1 = no memory. */
static int th_bake_step(N57Ui *u,const N57Model *m,unsigned page,unsigned long key)
{
 ThPage *p=th.page+page;const N57UserPage *q;unsigned count;int ok,n=th.w*th.h;
 if(th.work.key && (th.work.key!=key || th.work.page!=page))th_stop();
 if(p->key==key)return 0;
 q=page>=N57_PAGES && page-N57_PAGES<m->screens->pages && !m->screens->page[page-N57_PAGES].stock?m->screens->page+(page-N57_PAGES):NULL;
 count=q?q->count:0;
 if(!th.work.key){
  th_drop(p);
  th.ink=malloc((size_t)n*4);if(!th.ink)return -1;
  memcpy(th.ink,th.base,(size_t)n*4);th.work.key=key;th.work.page=page;
 }
 if(th.work.step<=count){
  th.canvas=lv_canvas_create(NULL);lv_canvas_set_buffer(th.canvas,th.ink,(lv_coord_t)th.w,(lv_coord_t)th.h,LV_IMG_CF_TRUE_COLOR);
  th.bake=1;th.live=0;th.making=p;th.failed=0;th.work.more=0;
  if(!th.work.step)th_tabs(m,page);
  else{th.work.only=(int)th.work.step;th_layout(u,m,q);th.work.only=0;}
  th.work.failed|=(int)th.failed;
  lv_obj_del(th.canvas);th.canvas=NULL;th.bake=0;
  if(!th.work.more){th.work.step++;th.work.rows=0;}
  return 1;
 }
 if(th.t->style==2 && !th.work.rows){int i;for(i=0;i<n;i++)if(th.ink[i]!=th.base[i])th.ink[i]=th_mono(th.ink[i]);}
 ok=th.work.failed?-1:th_pack(p);
 if(ok>0)return 1;
 free(th.ink);th.ink=NULL;memset(&th.work,0,sizeof th.work);
 if(ok){th_drop(p);return -1;}
 p->key=key;u->painted++;u->painted_kb=th_kb();return 0;
}
static int th_bake_page(N57Ui *u,const N57Model *m,unsigned page,unsigned long key)
{int rc;while((rc=th_bake_step(u,m,page,key))>0){}return rc;}
/* Between two pages of the user only what differs is sent: the dials and logos that stay are left alone. */
static struct {int on;unsigned page;const N57UserPage *old;float at[N57_USER_GAUGES];char text[N57_USER_GAUGES][24];} th_kept;
static int th_same(const N57UserPage *a,const N57UserPage *b,unsigned i)
{return i<a->count && i<b->count && !a->widget[i].panel && a->widget[i].kind!=N57_W_CHART && !memcmp(a->widget+i,b->widget+i,sizeof *a->widget);}
static void th_keep_begin(const N57Ui *u,const N57Model *m)
{
 unsigned i;
 memset(&th_kept,0,sizeof th_kept);
 if(!th.front || th.plain || !u->user || u->detail_id || m->detail || !m->screens || m->page<N57_PAGES || m->page-N57_PAGES>=m->screens->pages ||
    th.front->key!=th_key(m) || th.t!=th_look(m) || !lv_obj_has_flag(u->status,LV_OBJ_FLAG_HIDDEN))return;
 th_kept.on=1;th_kept.old=u->user;th_kept.page=u->page;
 for(i=0;i<N57_USER_GAUGES;i++)th_kept.at[i]=th.dial[i].at;
 {unsigned k=0;for(i=0;i<u->user->count;i++)if(u->user->widget[i].kind==N57_W_GAUGE && k<N57_USER_GAUGES){
  if(u->widget[i].value)snprintf(th_kept.text[k],sizeof th_kept.text[k],"%s",lv_label_get_text(u->widget[i].value));
  k++;}}
 lv_disp_enable_invalidation(NULL,false);
}
static void th_keep_end(N57Ui *u,const N57Model *m)
{
 int g[4],pass,kept=0;unsigned i,k=0;
 if(!th_kept.on)return;
 th_kept.on=0;
 if(th.front && u->user)for(i=0;i<u->user->count;i++){
  const N57Widget *w=u->user->widget+i;int same=th_same(th_kept.old,u->user,i);
  if(same)kept+=w->w*w->h;
  if(w->kind!=N57_W_GAUGE)continue;
  if(k<N57_USER_GAUGES && th.dial[k].on && same){
   unsigned j,n=0;for(j=0;j<i;j++)n+=th_kept.old->widget[j].kind==N57_W_GAUGE;
   if(n==k && u->widget[i].value && strcmp(th_kept.text[k],"--") && th_kept.at[k]>=0){ /* as it still stands on the screen */
    th.dial[k].at=th_kept.at[k];lv_label_set_text(u->widget[i].value,th_kept.text[k]);
   }else kept=0;
  }
  k++;
 }
 lv_obj_update_layout(u->screen);lv_disp_enable_invalidation(NULL,true);
 if(kept<18){lv_obj_invalidate(u->screen);return;} /* little in common: one full repaint costs less */
 n57_ui_grid(u,g);
 for(pass=0;pass<2;pass++){
  const N57UserPage *p=pass?u->user:th_kept.old;
  for(i=0;i<p->count;i++){
   const N57Widget *w=p->widget+i;int x=g[0]+w->x*g[2],y=g[1]+w->y*g[3];
   if(!th_same(th_kept.old,u->user,i))th_dirty(x-4,y-4,x+w->w*g[2]+3,y+w->h*g[3]+3);
  }
 }
 {unsigned order[N57_TABS],count=n57_page_order(m,order),n=0,t=0;
  for(i=0;i<count;i++)n+=n57_visible(m,order[i]);
  for(i=0;i<count;i++)if(n57_visible(m,order[i])){
   int x=(int)t++*th.w/(int)n;
   if(order[i]==m->page || order[i]==th_kept.page)th_dirty(x-1,th.h-46,x+th.w/(int)n+1,th.h-1);
  }}
}
/* The look of the moment and its backdrop. 0 = no memory. */
static int th_ground(N57Ui *u,const N57Model *m)
{
 unsigned long key;
 th.t=th_look(m);key=mix(mix(2166136261UL,th.t,sizeof *th.t),&u->width,sizeof u->width);
 if(!th.base || th.base_key!=key || th.w!=u->width || th.h!=u->height){
  const Theme *t=th.t;th_free();th.t=t;th.w=u->width;th.h=u->height;
  th.base=malloc((size_t)th.w*(size_t)th.h*4);if(!th.base)return 0;
  th.base_key=key;th_base();
 }
 return 1;
}
/* 1: the page is dressed. 0: no theme or no memory, the usual drawing follows. */
static int th_build(N57Ui *u,const N57Model *m)
{
 unsigned long key;unsigned i;
 th.front=NULL;th.stage=NULL;memset(th.dial,0,sizeof th.dial);memset(th.bar,0,sizeof th.bar);
 th.plain=0;
 if(!m->screens || !m->screens->theme.active || m->page>=TH_PAGES){if(th.base)th_free();return 0;}
 if(!n57_can_draw()){ /* the same page, of widgets */
  static ThPage none;
  th.t=th_look(m);th.w=u->width;th.h=u->height;th.plain=1;th.root=u->screen;th.front=&none;tp_base();th.live=1;th_tabs(m,m->page);
  if(m->page>=N57_PAGES && m->page-N57_PAGES<m->screens->pages && !m->screens->page[m->page-N57_PAGES].stock){
   u->user=m->screens->page+(m->page-N57_PAGES);th_layout(u,m,u->user);}
  th.live=0;return 1;
 }
 if(!th_ground(u,m))return 0;
 key=th_key(m);
 if(th_bake_page(u,m,m->page,key)){
  for(i=0;i<TH_PAGES;i++)if(i!=m->page)th_drop(th.page+i); /* short of memory: keep one page */
  if(th_bake_page(u,m,m->page,key)){th_free();return 0;}
 }
 th.front=th.page+m->page;
 th.stage=lv_obj_create(u->screen);lv_obj_remove_style_all(th.stage);lv_obj_set_size(th.stage,(lv_coord_t)th.w,(lv_coord_t)th.h);
 lv_obj_clear_flag(th.stage,LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_CLICKABLE);
 lv_obj_add_event_cb(th.stage,th_draw,LV_EVENT_DRAW_MAIN,NULL);lv_obj_add_event_cb(th.stage,th_draw,LV_EVENT_COVER_CHECK,NULL);
 if(m->page>=N57_PAGES && m->page-N57_PAGES<m->screens->pages && !m->screens->page[m->page-N57_PAGES].stock){
  u->user=m->screens->page+(m->page-N57_PAGES);th.live=1;th.making=th.page+m->page;th_layout(u,m,u->user);th.live=0;
 }
 return 1;
}
/* The dials of a page to come, a few rows at a time. 1 = one of them is not finished. */
static int th_dials(N57Ui *u,const N57Model *m,unsigned page)
{
 const N57UserPage *p;unsigned i,k=0;int g[4],more=0;
 if(page<N57_PAGES || page-N57_PAGES>=m->screens->pages)return 0;
 p=m->screens->page+(page-N57_PAGES);if(p->stock)return 0;
 n57_ui_grid(u,g);
 for(i=0;i<p->count && !more;i++)if(p->widget[i].kind==N57_W_GAUGE && !p->widget[i].badge && !p->widget[i].panel){
  const N57Widget *w=p->widget+i;N57UserUi s;const Theme *shared=th.t;Theme own;memset(&s,0,sizeof s);
  usual_range(m,w,&s.min,&s.max);s.min=(float)shown(m,w->signal[0],s.min);s.max=(float)shown(m,w->signal[0],s.max);
  th.scout=1;th.failed=0;th.t=th_mine(w,&own);th_gauge(u,m,w,&s,(int)k++,g[0]+w->x*g[2]+4,g[1]+w->y*g[3],w->w*g[2]-8,w->h*g[3]-8);
  more=th.scout==2;th.scout=0;th.t=shared;
 }
 return more;
}
/* One more page while nobody is turning the wheel. 1 = painted something. */
static int th_ahead(N57Ui *u,const N57Model *m)
{
 unsigned order[N57_TABS],count,i,at=0,d;unsigned long key;
 if(!th.front || th.plain || !m->screens)return 0;
 key=th_key(m);count=n57_page_order(m,order);
 for(i=0;i<count;i++)if(order[i]==m->page)at=i;
 for(d=1;d<count;d++)for(i=0;i<2;i++){
  unsigned p=order[(at+(i?count-d:d))%count];
  if(p<TH_PAGES && n57_visible(m,p) && th.page[p].key!=key){if(th.page[p].key==1 || th_kb()>TH_MAX_KB)return 0;
   if(!th.work.key && th_dials(u,m,p))return 2;
   {int rc=th_bake_step(u,m,p,key);if(rc>0)return 2;
    if(rc)th.page[p].key=1;}
   return 1;}
 }
 return 0;
}
static void th_update(N57Ui *u,const N57Model *m,uint32_t now)
{
 unsigned i,dials=0;char b[128];
 for(i=0;i<u->user->count;i++){
  const N57Widget *w=u->user->widget+i;N57UserUi *s=u->widget+i;unsigned id=w->signal[0];int valid;float v,part,charge;
  if(w->panel && (!u->panel_time || now-u->panel_time>=125u)){s2_render_block(u,m,w->panel,now);u->panel_time=now;}
  if(w->kind==N57_W_TEXT)continue;
  if(w->kind==N57_W_CHART){user_series(u,m,w,s);continue;}
  valid=n57_valid(m,id,now);v=valid?(float)n57_display_value(m,id):s->min;part=th_cl((v-s->min)/(s->max-s->min)),charge=valid?th_recover(s,w,v):0;
  if(s->value){
   if(!valid)strcpy(b,"--");
   else if(s->back_from>0 && v<0 && (!s->back || s->zero))strcpy(b,"0");
   else{value_text(m,id,1,b);if(s->back && s->name && b[0]=='-'){char c[sizeof b];size_t n=strlen(b);memcpy(c,b+1,n);memcpy(b,c,n);}} /* the word says that it is a charge */
   if(charge>0 && !s->zero)set_color(s->value,th_ink(th_mix(0xffffff,th_back_colour(th.t),0.72f)&0xffffffu));
   else set_color(s->value,th_ink(valid?th_own(w,OWN_VALUE,TH_WHITE):TH_GREY));
   if(strcmp(lv_label_get_text(s->value),b))lv_label_set_text(s->value,b);
  }
  if(w->kind==N57_W_GAUGE){
   ThDial *d=th.dial+dials++;
   if(!d->on)continue;
   if(charge>0 && !s->zero)part=-charge;
   part=glide(&s->glide,part,m->sample[id].stamp,now,!valid || TH_NO(d->at) || !u->ease);
   th_turn(d,valid?part:TH_NONE);
  }else if(th.bar[i].on)th_level(th.bar+i,!valid?0:charge>0 && !s->zero?-charge:blink(u,m,w,s,valid,part,0.86f,now));
 }
}
/* Called after every update: a page is painted ahead once the wheel has been still for a while. */
static void th_idle(N57Ui *u,const N57Model *m)
{
 static unsigned still;static unsigned last;
 if(!th.front)return;
 if(last!=m->page){last=m->page;still=0;return;}
 if(++still<8u)return;
 {int did=th_ahead(u,m);still=did==2?7u:did?6u:0u;}
}
