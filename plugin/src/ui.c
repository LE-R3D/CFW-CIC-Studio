#include "n57/ui.h"
#include <stdio.h>
#include <string.h>
#include "text.h"
/* The renderer owns one LVGL display on its UI thread. */
static unsigned language; /* N57_ENGLISH... of text.h */
#ifdef N57_PRODUCTION
#define SOURCE_LABEL(model,live) (live)
#else
#define SOURCE_LABEL(model,live) ((model)->demo?"DEMO":(live))
#endif
/* Racing: carbon black, white figures, red highlights. Flat fills only: gradients are
   recomputed for every repainted line on the CIC CPU. */
#define BG 0x040405
#define BG2 0x131317
#define PANEL 0x18191e
#define PANEL2 0x0b0b0e
#define EDGE 0x2b2d34
#define LINE 0x3a3d46
#define HOT 0xff2a2a
#define SEG_OFF 0x23252b
#define TEXT 0xf2f6fb
#define MUTED 0x8293a8
#define AMBER 0xffb347
#define CYAN 0x4fc3ff
#define GREEN 0x46d39a
#define RED 0xff5a5a
#define SELECT 0x2a1416
#include "face.h"
/* jump: the value is shown at once. stamp: of the sample, a new one tells that a new value has come. */
static float glide(N57Glide *g,float to,uint32_t stamp,uint32_t now,int jump)
{
 float part,dt;
 if(jump || !g->on){
  unsigned span=g->on && g->span?g->span:160u;
  g->on=1;g->at=g->aim=g->from=g->to=to;g->start=g->last=now;g->stamp=stamp;g->span=span;return to;
 }
 part=(float)(now-g->start)/(1.15f*(float)g->span); /* a little longer, so that it is still moving when the next one is late */
 g->aim=part>=1?g->to:g->from+(g->to-g->from)*part;
 if(stamp!=g->stamp){
  uint32_t gap=stamp-g->stamp;
  if(gap>500u)gap=500u;
  if(gap<40u)gap=40u;
  g->span=(3u*g->span+gap+2u)/4u;g->stamp=stamp;
  g->from=g->aim;g->to=to;g->start=now;
 }else if(to!=g->to){g->from=g->aim;g->to=to;g->start=now;}
 dt=(float)(now-g->last);g->last=now;
 if(dt>200)dt=200;
 g->at+=(g->aim-g->at)*dt/(dt+35); /* takes the edge off each change of speed */
 if(g->aim==g->to && g->at-g->to<0.0004f && g->to-g->at<0.0004f)g->at=g->to;
 return g->at;
}
/* Where the engine speed is going. The last value is some 100 ms old when it is seen and a driver needs a moment more, so
 * the warning goes by the speed of `lead` tenths of a second later. A slow rise is not anticipated: it would only waver. */
static void rev_track(N57Rev *r,const N57Model *m,uint32_t now)
{
 const N57Sample *s=&m->sample[N57_RPM];float age,part;uint32_t gap=s->stamp-r->stamp;
 if(!n57_valid(m,N57_RPM,now)){memset(r,0,sizeof *r);return;}
 if(!r->on || gap>=400u){r->rate=0;r->on=1;r->value=(float)s->value;r->stamp=s->stamp;}
 else if(gap){r->rate=0.35f*r->rate+0.65f*((float)s->value-r->value)/(float)gap;r->value=(float)s->value;r->stamp=s->stamp;}
 age=(float)(now-s->stamp);if(age>250)age=250;
 part=(r->rate-0.2f)/0.4f;part=part<0?0:part>1?1:part; /* from 200 rpm a second on, whole from 600 */
 r->ahead=r->rate<0?r->rate*age:part*r->rate*(age+100.0f*(float)m->lead);
 if(r->ahead>2000)r->ahead=2000;
}
/* The rev bar in its red zone, or about to enter it: 1 = all lit, 2 = out, a tenth of a second each, beginning at once with
 * all lit; 0 = as usual. It stays a little below the zone too, so that it does not hesitate at the edge. */
static int red_out(N57Red *red,const N57Rev *r,float part,float from,float ahead,uint32_t now)
{
 if(part<0)red->on=0;
 else if(part+ahead>=from){if(!red->on){red->on=1;red->since=now;}}
 else if(red->on && part+ahead<from-0.02f && (r->rate<0 || now-red->since>=300u))red->on=0;
 return !red->on?0:(now-red->since)/100u&1u?2:1;
}
static const char *pages[]={"Conduccion","Motor","DPF","Graficas","Ajustes"};
/* Petrol engines have no particulate filter: the DPF slot shows mixture, ignition and boost control. */
static const char *page_name(const N57Model *m,unsigned i)
{return i==N57_DPF && !(m->available&N57_FILTER_MASK)?"Gasolina":pages[i];}
static void boost_ticks(lv_event_t *event)
{
 lv_obj_draw_part_dsc_t *d=lv_event_get_draw_part_dsc(event);
 if(d && d->type==LV_METER_DRAW_PART_TICK && d->text){
  double value=(double)d->value/100.0;
  /* LVGL 8.3 meter owns a 16-byte local label buffer. */
  snprintf(d->text,16,"%.1f",value);
 }
}
/* s2_theme.h: a dressed page has a font with accents. */
static const lv_font_t *page_font(const lv_font_t *f);
static int page_accents(void);
/* In ASCII, for the fonts of LVGL: Latin letters without their accents, the rest as it is. */
static const char *no_accents(const char *s,char *out,size_t cap)
{
 static const char latin[]="AAAAAAACEEEEIIIIDNOOOOOxOUUUUYPsaaaaaaaceeeeiiiidnooooo/ouuuuypy"; /* U+00C0 on */
 static const char polish[][3]={"\x84""A","\x85""a","\x86""C","\x87""c","\x98""E","\x99""e"},more[][3]={"\x81""L","\x82""l","\x83""N","\x84""n","\x9a""S","\x9b""s","\xb9""Z","\xba""z","\xbb""Z","\xbc""z"};
 size_t n=0;unsigned i;
 while(*s && n+2<cap){
  unsigned char c=(unsigned char)*s++,d=(unsigned char)*s;
  if(c==0xc3 && (d&0xc0)==0x80){
   out[n++]=latin[d&63];s++;
   if(d==0x9f)out[n++]='s'; /* ss */
   else if(language==N57_GERMAN && (d==0x84 || d==0x96 || d==0x9c || d==0xa4 || d==0xb6 || d==0xbc))out[n++]='e';
   continue;
  }
  if(c==0xc4)for(i=0;i<sizeof polish/sizeof *polish;i++)if((unsigned char)polish[i][0]==d){c=(unsigned char)polish[i][1];s++;break;}
  if(c==0xc5)for(i=0;i<sizeof more/sizeof *more;i++)if((unsigned char)more[i][0]==d){c=(unsigned char)more[i][1];s++;break;}
  out[n++]=(char)c;
 }
 out[n]=0;return out;
}
/* The capital of a byte of UTF-8, before: the one in front of it. */
static unsigned char upper(unsigned char c,unsigned char before)
{
 if((c>='a' && c<='z') || (before==0xc3 && c>=0xa0 && c!=0xb7 && c!=0xbf))return c-32;
 if((before==0xc4 && (c==0x85 || c==0x87 || c==0x99)) || (before==0xc5 && (c==0x82 || c==0x84 || c==0x9b || c==0xba || c==0xbc)))return c-1;
 return c;
}
#include "s2_words.h"
static int th_writes(void);
static const char *page_word(const char *s)
{
 static char kept[8][64];static unsigned turn; /* more than one call uses at the same time */
 return th_writes()?s:no_accents(s,kept[turn=(turn+1u)%8u],sizeof kept[0]);
}
/* Translated, in the characters that the font of the page has. */
static const char *shown_text(const char *s,char *out,size_t cap)
{
 char all[192];
 if(page_accents())return display_text(s,language,out,cap);
 return no_accents(display_text(s,language,all,sizeof all),out,cap);
}
static lv_obj_t *label(lv_obj_t *p,const char *s,int x,int y,int w,const lv_font_t *font,unsigned color)
{
 char text[192];lv_obj_t *o=lv_label_create(p);lv_label_set_text(o,shown_text(s,text,sizeof text));
 {const lv_font_t *own=page_font(font);y+=(font->line_height-own->line_height)/2;font=own;}
 lv_obj_set_pos(o,x,y);
 lv_obj_set_width(o,w);lv_label_set_long_mode(o,LV_LABEL_LONG_CLIP);
 lv_obj_set_style_text_font(o,font,0);lv_obj_set_style_text_color(o,lv_color_hex(color),0);return o;
}
static lv_obj_t *panel(lv_obj_t *p,int x,int y,int w,int h)
{
 lv_obj_t *o=lv_obj_create(p);lv_obj_remove_style_all(o);lv_obj_set_pos(o,x,y);lv_obj_set_size(o,w,h);
 lv_obj_set_style_bg_color(o,lv_color_hex(PANEL),0);lv_obj_set_style_bg_opa(o,LV_OPA_COVER,0);
 lv_obj_set_style_border_color(o,lv_color_hex(EDGE),0);lv_obj_set_style_border_width(o,1,0);
 lv_obj_set_style_radius(o,4,0);lv_obj_clear_flag(o,LV_OBJ_FLAG_SCROLLABLE);return o;
}
static lv_obj_t *bar(lv_obj_t *p,int x,int y,int w,int h,unsigned color)
{
 lv_obj_t *o=lv_obj_create(p);lv_obj_remove_style_all(o);lv_obj_set_pos(o,x,y);lv_obj_set_size(o,w,h);
 lv_obj_set_style_bg_color(o,lv_color_hex(color),0);lv_obj_set_style_bg_opa(o,LV_OPA_COVER,0);
 lv_obj_set_style_radius(o,h<w?h/2:w/2,0);lv_obj_clear_flag(o,LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_CLICKABLE);return o;
}
/* Captions in capitals, after translation (labels stay in sync with display_text). */
static lv_obj_t *caps(lv_obj_t *o)
{
 char t[128];const char *s=lv_label_get_text(o);size_t i;
 for(i=0;s[i] && i<sizeof t-1;i++)t[i]=(char)upper((unsigned char)s[i],i?(unsigned char)s[i-1]:0);
 t[i]=0;
 lv_label_set_text(o,t);lv_obj_set_style_text_letter_space(o,1,0);return o;
}
static unsigned accent(unsigned id)
{
 if(id==N57_POWER || id==N57_TORQUE || id==N57_RPM)return HOT;
 if(id==N57_COOLANT || id==N57_OIL || id==N57_IAT || id==N57_EGT || id==N57_EGT_DPF)return RED;
 if(id==N57_BOOST || id==N57_MAP || id==N57_BOOST_TARGET || id==N57_MAF || id==N57_WASTEGATE || id==N57_FUEL_LOW)return CYAN;
 if(id==N57_IGNITION || id==N57_THROTTLE || id==N57_BATTERY)return AMBER;
 return GREEN;
}
static void card(N57Ui *u,unsigned id,int x,int y,int w,int h)
{
 lv_obj_t *p=panel(u->screen,x,y,w,h);
 bar(p,0,0,w,3,accent(id));lv_obj_set_style_radius(lv_obj_get_child(p,-1),0,0);
 caps(label(p,n57_definition[id].name,14,11,w-28,&lv_font_montserrat_14,MUTED));
 u->values[id]=label(p,"--",14,h<90?29:(h>130?h/2-12:38),w-30,
                      h<90?&lv_font_montserrat_28:&lv_font_montserrat_40,TEXT);
 u->value_fonts[id]=h<90?&lv_font_montserrat_28:&lv_font_montserrat_40;
}

static void meter(N57Ui *u,const N57Model *m,unsigned index,unsigned signal,int x,int y,int size);
/* Level bar under a value: 0..1000 of [min,max]; colour zones for RPM. */
static void level(N57Ui *u,lv_obj_t *p,unsigned id,int x,int y,int w,int h,float min,float max)
{
 lv_obj_t *b;
 if(id==N57_RPM){
  /* Shift lights: green, yellow, red segments; only changed segments repaint. */
  unsigned k,n=sizeof u->seg/sizeof *u->seg;int sw=(w-(int)(n-1)*4)/(int)n;
  for(k=0;k<n;k++){
   lv_obj_t *o=lv_obj_create(p);lv_obj_remove_style_all(o);
   lv_obj_set_pos(o,x+(int)k*(sw+4),y-h/2);lv_obj_set_size(o,sw,h*2);
   lv_obj_set_style_bg_color(o,lv_color_hex(SEG_OFF),0);lv_obj_set_style_bg_opa(o,LV_OPA_COVER,0);
   lv_obj_set_style_radius(o,2,0);u->seg[k]=o;
  }
  u->seg_count=n;u->seg_lit=0;u->bar_min[id]=min;u->bar_max[id]=max;return;
 }
 b=lv_bar_create(p);lv_obj_set_pos(b,x,y);lv_obj_set_size(b,w,h);
 lv_obj_set_style_bg_color(b,lv_color_hex(0x0a1018),LV_PART_MAIN);lv_obj_set_style_bg_opa(b,LV_OPA_COVER,LV_PART_MAIN);
 lv_obj_set_style_radius(b,1,LV_PART_MAIN);lv_obj_set_style_radius(b,1,LV_PART_INDICATOR);
 lv_obj_set_style_bg_opa(b,LV_OPA_COVER,LV_PART_INDICATOR);
 lv_obj_set_style_bg_color(b,lv_color_hex(id==N57_RPM?GREEN:accent(id)),LV_PART_INDICATOR);
 if(id==N57_RPM || id==N57_BOOST){
  if(id==N57_BOOST)lv_obj_set_style_bg_color(b,lv_color_hex(CYAN),LV_PART_INDICATOR);
 }
 lv_bar_set_range(b,0,1000);lv_bar_set_value(b,0,LV_ANIM_OFF);
 u->bars[id]=b;u->bar_min[id]=min;u->bar_max[id]=max;
}
static float rpm_max(const N57Model *m){return !strncmp(m->identity,"DME / ",6)?7500.0f:5000.0f;}
static void bar_card(N57Ui *u,const N57Model *m,unsigned id,int x,int y,int w,int h)
{
 lv_obj_t *p=panel(u->screen,x,y,w,h);int bh=h>120?16:10;
 const lv_font_t *f=h>150?&lv_font_montserrat_48:(h>100?&lv_font_montserrat_40:&lv_font_montserrat_28);
 bar(p,0,0,w,3,accent(id));lv_obj_set_style_radius(lv_obj_get_child(p,-1),0,0);
 caps(label(p,n57_definition[id].name,16,11,w-30,&lv_font_montserrat_14,MUTED));
 u->values[id]=label(p,"--",16,(h-bh-18-f->line_height)/2+16,w-30,f,TEXT);u->value_fonts[id]=f;
 level(u,p,id,16,h-bh-14,w-32,bh,id==N57_RPM?0.0f:(id==N57_BOOST?0.0f:(float)n57_definition[id].min),
       id==N57_RPM?rpm_max(m):(id==N57_BOOST?2.5f:id==N57_POWER?(m->units_cv?300.0f:220.0f):
       id==N57_TORQUE?(float)(n57_definition[id].max*0.8):id==N57_OIL || id==N57_COOLANT?130.0f:(float)n57_definition[id].max));
 if(id==N57_OIL || id==N57_COOLANT)u->bar_min[id]=40.0f;
}
/* Dial scales. Boost is drawn in hundredths of a bar: LVGL meters are integer. */
typedef struct {int min,max,edge[2];unsigned zone[3];float scale;} Dial;
static void dial_scale(const N57Model *m,unsigned id,Dial *d)
{
 static const Dial boost={0,300,{180,255},{CYAN,AMBER,RED},100.0f};
 static const Dial temperature={40,140,{70,120},{CYAN,GREEN,RED},1.0f};
 if(id==N57_RPM){
  d->min=0;d->max=!strncmp(m->identity,"DME / ",6)?10000:6000;
  d->edge[0]=d->max*60/100;d->edge[1]=d->max*85/100;
  d->zone[0]=GREEN;d->zone[1]=AMBER;d->zone[2]=RED;d->scale=1.0f;
 }else *d=id==N57_BOOST?boost:temperature;
}
static void drive_bars(N57Ui *u,const N57Model *m,const unsigned *ids,unsigned count,int top,int bottom)
{
 int gap=10,left=24,span=u->width-48;unsigned i,rows=(count+1)/2;
 int cw=(span-gap)/2,ch=(bottom-top-((int)rows-1)*gap)/(int)rows;
 for(i=0;i<count;i++) /* an odd last bar takes the whole row */
  bar_card(u,m,ids[i],left+(int)(i%2)*(cw+gap),top+(int)(i/2)*(ch+gap),i%2==0 && i+1==count?span:cw,ch);
}
static void drive_gauges(N57Ui *u,const N57Model *m,const unsigned *ids,unsigned count,int top,int bottom)
{
 static const unsigned dials[]={N57_RPM,N57_BOOST,N57_COOLANT,N57_OIL};
 unsigned dial[2],cards[N57_DRIVE_SLOTS],nd=0,nc=0,i,j;int w=u->width,size,under;
 for(i=0;i<4 && nd<2;i++)for(j=0;j<count;j++)if(ids[j]==dials[i]){dial[nd++]=dials[i];break;}
 if(!nd){drive_bars(u,m,ids,count,top,bottom);return;}
 for(j=0;j<count;j++)if(ids[j]!=dial[0] && (nd<2 || ids[j]!=dial[1]))cards[nc++]=ids[j];
 under=nd==2 && nc>2; /* cards below the dials, once the column on the right is full */
 size=bottom-top-(under?86:14);if(size>w*34/100)size=w*34/100;
 if(!nc){
  for(i=0;i<nd;i++)meter(u,m,i,dial[i],w*(int)(2*i+1)/(int)(2*nd)-size/2,top,size);
  return;
 }
 for(i=0;i<nd;i++)meter(u,m,i,dial[i],w*(i?38:4)/100,top,size);
 if(nd==2){
  int half=(bottom-top)/2;
  if(nc==1)card(u,cards[0],w*73/100,top,w*24/100,bottom-top-14);
  else for(i=0;i<2;i++)card(u,cards[i],w*73/100,top+(int)i*half,w*24/100,(bottom-top-14)/2);
  if(nc==3)card(u,cards[2],w*4/100,bottom-72,w*64/100,68);
  else if(nc>3)for(i=2;i<4;i++)card(u,cards[i],w*(i==2?4:38)/100,bottom-72,w*30/100,68);
 }else{ /* one dial: the cards share the rest of the screen */
  unsigned cols=nc>2?2u:1u,rows=(nc+cols-1)/cols;int x=w*40/100,cw=w*57/100/(int)cols,ch=(bottom-top-4)/(int)rows;
  for(i=0;i<nc;i++)card(u,cards[i],x+(int)(i%cols)*cw,top+(int)(i/cols)*ch,
                        cols==2 && i%2==0 && i+1==nc?2*cw-10:cw-10,ch-10);
 }
}
static void drive_layout(N57Ui *u,const N57Model *m,const unsigned *ids,unsigned count,int top,int bottom)
{
 int gap=10,left=24,span=u->width-48,hh=bottom-top;unsigned i;
 switch(m->layout){
 case 1:{ /* Digital: large RPM with shift bar, a second bar, up to four small cards */
  int big=count>2?hh*58/100:hh-gap,first=count>1?span*62/100:span,n=(int)count-2;
  bar_card(u,m,ids[0],left,top,first,big);
  if(count>1)bar_card(u,m,ids[1],left+first+gap,top,span*38/100-gap,big);
  for(i=2;i<count;i++){
   int k=(int)i-2;
   card(u,ids[i],left+span*k/n,top+big+gap,span/n-(k+1<n?gap:0),hh-big-gap);
  }
  break;}
 case 2:drive_bars(u,m,ids,count,top,bottom);break;
 case 3:{ /* Minimal: up to three large numbers */
  int n=count<3?(int)count:3,cw=(span-(n-1)*gap)/n;
  for(i=0;i<(unsigned)n;i++)bar_card(u,m,ids[i],left+(int)i*(cw+gap),top,cw,hh-gap);
  break;}
 default:drive_gauges(u,m,ids,count,top,bottom);
 }
}
static void meter(N57Ui *u,const N57Model *m,unsigned index,unsigned signal,int x,int y,int size)
{
 Dial d;
 lv_meter_scale_t *scale;lv_obj_t *o=lv_meter_create(u->screen);u->gauge[index]=o;
 dial_scale(m,signal,&d);u->gauge_id[index]=signal;
 u->dial_min[index]=d.min;u->dial_max[index]=d.max;u->dial_scale[index]=d.scale;
 lv_obj_set_pos(o,x,y);lv_obj_set_size(o,size,size);
 lv_obj_set_style_bg_opa(o,LV_OPA_TRANSP,0);lv_obj_set_style_border_width(o,0,0);
 lv_obj_set_style_pad_all(o,10,0);lv_obj_set_style_text_color(o,lv_color_hex(MUTED),0);
 lv_obj_set_style_text_font(o,&lv_font_montserrat_14,0);
 lv_obj_set_style_bg_color(o,lv_color_hex(HOT),LV_PART_INDICATOR);lv_obj_set_style_bg_opa(o,LV_OPA_COVER,LV_PART_INDICATOR);
 lv_obj_set_style_size(o,16,LV_PART_INDICATOR);lv_obj_set_style_radius(o,LV_RADIUS_CIRCLE,LV_PART_INDICATOR);
 scale=lv_meter_add_scale(o);lv_meter_set_scale_ticks(o,scale,41,2,8,lv_color_hex(LINE));
 lv_meter_set_scale_major_ticks(o,scale,5,3,14,lv_color_hex(TEXT),12);
 lv_meter_set_scale_range(o,scale,d.min,d.max,250,145);
 if(signal==N57_BOOST)lv_obj_add_event_cb(o,boost_ticks,LV_EVENT_DRAW_PART_BEGIN,NULL);
 {
  /* Static colour zones: drawn once, the needle repaints only its own area. */
  int edge[4];unsigned z;
  edge[0]=d.min;edge[1]=d.edge[0];edge[2]=d.edge[1];edge[3]=d.max;
  for(z=0;z<3;z++){
   lv_meter_indicator_t *arc=lv_meter_add_arc(o,scale,8,lv_color_hex(d.zone[z]),0);
   lv_meter_set_indicator_start_value(o,arc,edge[z]);lv_meter_set_indicator_end_value(o,arc,edge[z+1]);
  }
 }
 u->needle[index]=lv_meter_add_needle_line(o,scale,5,lv_color_hex(HOT),-14);
 face_keep(o,u->needle[index],HOT);
 u->values[signal]=label(u->screen,"--",x+10,y+size*3/5,size-20,&lv_font_montserrat_48,TEXT);
 u->value_fonts[signal]=&lv_font_montserrat_48;
 lv_obj_set_style_text_align(u->values[signal],LV_TEXT_ALIGN_CENTER,0);
 {lv_obj_t *l=label(u->screen,signal==N57_BOOST?"TURBO / BAR":n57_definition[signal].name,x+10,y+size*3/5+49,size-20,&lv_font_montserrat_14,MUTED);
 if(signal!=N57_RPM && signal!=N57_BOOST)caps(l);
 lv_obj_set_style_text_align(l,LV_TEXT_ALIGN_CENTER,0);}
}
static void set_text(lv_obj_t *o,const char *s){char text[192];s=shown_text(s,text,sizeof text);if(strcmp(lv_label_get_text(o),s))lv_label_set_text(o,s);}
static void set_color(lv_obj_t *o,unsigned rgb)
{lv_color_t c=lv_color_hex(rgb);if(lv_obj_get_style_text_color(o,0).full!=c.full)lv_obj_set_style_text_color(o,c,0);}
static const char *unit_text(const N57Model *m,unsigned i)
{
 const char *unit=n57_display_unit(m,i);
 static char kept[16];
 return !strcmp(unit,"CV") || !strcmp(unit,"mg/ciclo")?display_text(unit,language,kept,sizeof kept):unit;
}
/* A valid value as text; plain: without the unit. */
static int two_places(unsigned i){return i==N57_BOOST || (i>=N57_CORR1 && i<=N57_CORR6) || i==N57_LAMBDA1 || i==N57_LAMBDA2 || i==N57_FUEL_LOW;}
static int one_place(unsigned i){return i==N57_IGNITION || i==N57_BATTERY;}
static void number_text(unsigned i,double value,char b[128]){snprintf(b,128,two_places(i)?"%.2f":one_place(i)?"%.1f":"%.0f",value);}
static void value_text(const N57Model *m,unsigned i,int plain,char b[128])
{
 double value=n57_display_value(m,i);int two=two_places(i);
 if(i==N57_REGEN)snprintf(b,128,"%s",value>=0.5?S2T(S2_ACTIVE):S2T(S2_INACTIVE));
 else if(plain)number_text(i,value,b);
 else snprintf(b,128,two?"%.2f %s":one_place(i)?"%.1f %s":"%.0f %s",value,unit_text(m,i));
}
#include "s2_text.h"
/* The largest font up to the given one that fits. Unchanged: no repaint, no refit. */
static void put_value(lv_obj_t *o,const lv_font_t *font,const char *b)
{
 static const lv_font_t *const smaller[]={&lv_font_montserrat_40,&lv_font_montserrat_28,&lv_font_montserrat_20,&lv_font_montserrat_14};
 lv_point_t size;unsigned f;
 if(!strcmp(lv_label_get_text(o),b))return;
 lv_label_set_text(o,b);
 if(tx_mine(font))font=tx_fit(font,b,lv_obj_get_width(o),0);
 else for(f=0;;f++){
  lv_txt_get_size(&size,b,font,0,0,LV_COORD_MAX,LV_TEXT_FLAG_NONE);
  if(size.x<=lv_obj_get_width(o) || f==4)break;
  if(smaller[f]->line_height<font->line_height)font=smaller[f];
 }
 if(lv_obj_get_style_text_font(o,0)!=font)lv_obj_set_style_text_font(o,font,0);
}
#define PAGE_TOP 8              /* above it nothing, below it the tabs */
#define PAGE_BOTTOM(height) ((height)-50)
#include "screens_ui.h"
static unsigned long mix(unsigned long h,const void *p,size_t n);
#include "s2_theme.h"
static void build_page(N57Ui *u,const N57Model *m)
{
 int w=u->width,h=u->height,top=PAGE_TOP,bottom=PAGE_BOTTOM(h);unsigned i,tabs=0,tab=0,order[N57_TABS],count=n57_page_order(m,order);int themed;
 u->tabs_n=0;u->panel_id=0;u->choice=m->selected;memset(u->settings,0,sizeof u->settings);u->redraws++;
 lv_obj_clean(u->screen);memset(u->values,0,sizeof u->values);memset(u->gauge,0,sizeof u->gauge);
 memset(u->needle,0,sizeof u->needle);
 memset(u->value_fonts,0,sizeof u->value_fonts);memset(u->bars,0,sizeof u->bars);
 memset(u->seg,0,sizeof u->seg);u->seg_count=u->seg_lit=0;memset(&u->seg_red,0,sizeof u->seg_red);
 u->user=NULL;memset(u->widget,0,sizeof u->widget);
 memset(u->series,0,sizeof u->series);u->chart=NULL;u->fps=NULL;u->detail=NULL;u->page=m->page;u->detail_id=m->detail;
 /* No header: the whole screen above the tabs is data. The identity is in Settings. */
 for(i=0;i<count;i++)tabs+=n57_visible(m,order[i]);
 tx_open(m);themed=th_build(u,m);
 for(i=0;i<count && !themed;i++)if(n57_visible(m,order[i])){
  unsigned page=order[i];
  int x=(int)tab++*w/(int)tabs;lv_obj_t *p=panel(u->screen,x+3,h-43,w/(int)tabs-6,39);
  lv_obj_set_style_bg_color(p,lv_color_hex(m->page==page?SELECT:BG),0);
  if(m->page!=page)lv_obj_set_style_border_width(p,0,0);
  {lv_obj_t *t=page>=N57_PAGES && m->screens->page[page-N57_PAGES].label?
    named(p,m->screens->names+m->screens->page[page-N57_PAGES].label,2,10,w/(int)tabs-10,&lv_font_montserrat_14,0,m->page==page?TEXT:MUTED):caps(page>=N57_PAGES?
    raw_label(p,m->screens->page[page-N57_PAGES].title,2,10,w/(int)tabs-10,&lv_font_montserrat_14,m->page==page?TEXT:MUTED):
    label(p,page_name(m,page),2,10,w/(int)tabs-10,&lv_font_montserrat_14,m->page==page?TEXT:MUTED));
   lv_obj_set_style_text_align(t,LV_TEXT_ALIGN_CENTER,0);}
  u->tabs[u->tabs_n]=p;u->tab_ids[u->tabs_n++]=page;
  bar(p,0,36,w/(int)tabs-6,3,HOT);lv_obj_set_style_radius(lv_obj_get_child(p,-1),0,0);
  if(m->page!=page)lv_obj_add_flag(lv_obj_get_child(p,-1),LV_OBJ_FLAG_HIDDEN);
 }

 if(m->page>=N57_PAGES){if(!themed)user_build(u,m);}
 else if(m->page==N57_DRIVE){
  unsigned ids[N57_DRIVE_SLOTS],count=n57_drive_signals(m,ids);
  if(count)drive_layout(u,m,ids,count,top,bottom);
 }else if(m->page<=N57_DPF){
  static const unsigned engine[]={N57_MAP,N57_BOOST_TARGET,N57_RAIL,N57_RAIL_TARGET,N57_IAT,N57_MAF,N57_INJECTION,N57_PEDAL,N57_CORR1,N57_CORR2,N57_CORR3,N57_CORR4,N57_CORR5,N57_CORR6,N57_BATTERY};
  static const unsigned dpf[]={N57_REGEN,N57_SOOT,N57_ASH,N57_DPF_DIFF,N57_EGT,N57_EGT_DPF,N57_REGEN_DISTANCE,
   N57_IGNITION,N57_LAMBDA1,N57_LAMBDA2,N57_THROTTLE,N57_WASTEGATE,N57_FUEL_LOW};
  const unsigned *list=m->page==N57_ENGINE?engine:dpf;
  unsigned ids[15],count=0,n=m->page==N57_ENGINE?15u:13u;
  for(i=0;i<n && count<15u;i++)if(m->available>>list[i]&1u)ids[count++]=list[i];
  if(!count)return;
  {
   unsigned cols=count<=6?3u:(w>=1100?5u:4u),rows=(count+cols-1)/cols;
   int ch=(bottom-top)/(int)rows;
   for(i=0;i<count;i++){
    unsigned left=count-(i/cols)*cols;
    int cw=(w-48)/(int)(left<cols?left:cols);
    card(u,ids[i],24+(int)(i%cols)*cw,top+(int)(i/cols)*ch,cw-8,ch-8);
   }
  }
 }else if(m->page==N57_CHARTS){
  static const unsigned colors[]={AMBER,0x6bbaff,0x6ed6b6};
  u->chart=lv_chart_create(u->screen);lv_obj_set_pos(u->chart,26,top+45);lv_obj_set_size(u->chart,w-52,bottom-top-55);
  lv_obj_set_style_bg_color(u->chart,lv_color_hex(PANEL),0);lv_obj_set_style_border_width(u->chart,0,0);
  /* Explicit styles: this app does not load LVGL's default theme. */
  lv_obj_set_style_bg_opa(u->chart,LV_OPA_COVER,LV_PART_MAIN);
  lv_obj_set_style_line_width(u->chart,1,LV_PART_MAIN);
  lv_obj_set_style_line_opa(u->chart,LV_OPA_COVER,LV_PART_MAIN);
  lv_obj_set_style_line_width(u->chart,2,LV_PART_ITEMS);
  lv_obj_set_style_line_opa(u->chart,LV_OPA_COVER,LV_PART_ITEMS);
  lv_obj_set_style_line_color(u->chart,lv_color_hex(LINE),LV_PART_MAIN);
  lv_obj_set_style_size(u->chart,0,LV_PART_INDICATOR);
  lv_chart_set_point_count(u->chart,N57_HISTORY);lv_chart_set_range(u->chart,LV_CHART_AXIS_PRIMARY_Y,0,1000);
  lv_chart_set_div_line_count(u->chart,5,6);
  for(i=0;i<3;i++){
   if((i && m->favorites[i]==m->favorites[0]) || (i==2 && m->favorites[i]==m->favorites[1]))continue;
   label(u->screen,n57_definition[m->favorites[i]].name,26+(int)i*(w-52)/3,top,(w-52)/3,&lv_font_montserrat_14,colors[i]);
   u->series[i]=lv_chart_add_series(u->chart,lv_color_hex(colors[i]),LV_CHART_AXIS_PRIMARY_Y);
  }
  label(u->screen,"Escala normalizada 0-100%  /  ventana de 5 minutos",26,top+23,w-52,&lv_font_montserrat_14,MUTED);
 }else {
  const char *items[N57_SETTINGS_ITEMS];static const char *layouts[]={"Presentacion: relojes","Presentacion: digital","Presentacion: barras","Presentacion: minima"};char limits[3][96],import[128],ecu[160],tongue[48],set[64];items[0]=m->units_cv?"Potencia: CV":"Potencia: kW";
  snprintf(import,sizeof import,"%s%s%s","Importar pantallas del USB",m->screens_note[0]?": ":"",m->screens_note);
  items[9]=import;items[10]="Volver a las pantallas de serie";items[11]=m->night?"Modo noche: activado":"Modo noche: desactivado";n57_set_row(m,set,sizeof set);items[13]=set;items[14]=n57_lead_name[m->lead/2u%5u];items[12]=m->eco?"Fluidez: 30 imagenes/s":"Fluidez: maxima";
  items[8]=layouts[m->layout%N57_LAYOUTS];
  snprintf(ecu,sizeof ecu,"%s: %.95s",m->secondary?"Centralita secundaria (13)":"Centralita principal (12)",m->identity);
  items[7]=ecu;n57_language_row(m,tongue,sizeof tongue);items[15]=tongue;
  items[1]=m->logging?"Registro CSV: activado":"Registro CSV: desactivado";
  items[2]="Exportar registros a USB";items[3]="Reiniciar maximos de sesion";
  for(i=0;i<3;i++){
   static const char *names[]={"Aviso personal refrigerante","Aviso personal aceite","Aviso personal turbo"};
   if(m->limits[i]>0)snprintf(limits[i],sizeof limits[i],"%s: %.1f %s",names[i],m->limits[i],i==2?"bar":"C");
   else snprintf(limits[i],sizeof limits[i],"%s: desactivado",names[i]);
   items[4+i]=limits[i];
  }
  {unsigned rows=0;tab=0;
  for(i=0;i<N57_SETTINGS_ITEMS;i++)rows+=n57_setting_visible(m,i)!=0;
  for(i=0;i<N57_SETTINGS_ITEMS;i++)if(n57_setting_visible(m,i)){
   int row=(bottom-top)/(int)(rows>12u?rows:12u); /* all must fit between header and tabs */
   int tall=row-(rows>15u?1:3);lv_obj_t *p=panel(u->screen,24,top+(int)tab++*row,w-48,tall),*l;
   u->settings[i]=p;lv_obj_set_style_bg_color(p,lv_color_hex(th_tone(m->selected==i?SELECT:PANEL)),0);
   if(th.front)lv_obj_set_style_border_color(p,lv_color_hex(th_tone(SELECT)),0);
   l=label(p,items[i],18,(tall-24)/2,w-84,&lv_font_montserrat_20,th_tone(m->selected==i?HOT:TEXT));
   if(tall<28)lv_obj_set_pos(l,18,(tall-page_font(&lv_font_montserrat_20)->line_height)/2-1); /* 1: the border; many rows: the letters just fit */
  }}
 }
 if(m->detail){
  lv_obj_t *p=panel(u->screen,24,top,w-48,bottom-top-8);u->detail=p;
  char meta[128];
  label(p,n57_definition[m->selected].name,20,20,w-88,&lv_font_montserrat_28,HOT);
  u->values[m->selected]=label(p,"--",20,78,w-88,&lv_font_montserrat_48,TEXT);
  u->value_fonts[m->selected]=&lv_font_montserrat_48;
  if(m->peak_valid[m->selected])snprintf(meta,sizeof meta,"Maximo de sesion: %.2f %s",m->peaks[m->selected]*
   (m->selected==N57_POWER && m->units_cv?1.3596216173:1.0),n57_display_unit(m,m->selected));
  else strcpy(meta,"Sin maximo registrado");
  label(p,meta,20,144,w-88,&lv_font_montserrat_20,MUTED);
  snprintf(meta,sizeof meta,"Origen: %s  /  favorito %u de 3",SOURCE_LABEL(m,m->sample[m->selected].source==N57_CIC?"CIC":"Diagnosis"),m->favorite_slot+1);
  label(p,meta,20,182,w-88,&lv_font_montserrat_14,MUTED);
  label(p,"Arriba/abajo: indicador   Der: asignar favorito   Izq: cambiar hueco",20,bottom-top-67,w-88,&lv_font_montserrat_14,MUTED);
 }
}
/* build_page may return early; the status pill always exists, n57_ui_update relies on it. */
static void add_status(N57Ui *u,const N57Model *m)
{
 /* Status pill above the tabs: only for alerts and missing data. */
 u->status=label(u->screen,m->status,u->width/2-320,u->height-84,640,&lv_font_montserrat_14,TEXT);
 lv_obj_set_style_text_align(u->status,LV_TEXT_ALIGN_CENTER,0);
 lv_obj_set_style_bg_color(u->status,lv_color_hex(PANEL2),0);lv_obj_set_style_bg_opa(u->status,LV_OPA_COVER,0);
 lv_obj_set_style_border_color(u->status,lv_color_hex(EDGE),0);lv_obj_set_style_border_width(u->status,1,0);
 lv_obj_set_style_pad_ver(u->status,5,0);lv_obj_set_style_radius(u->status,4,0);
 lv_obj_add_flag(u->status,LV_OBJ_FLAG_HIDDEN);
}
#include "s2_nav.h"
static void build(N57Ui *u,const N57Model *m)
{
 build_page(u,m);add_status(u,m);
}
/* FNV-1a over everything build() draws that is not refreshed in place. */
static unsigned long mix(unsigned long h,const void *p,size_t n)
{const unsigned char *b=p;while(n--){h^=*b++;h*=16777619UL;h&=0xffffffffUL;}return h;}
static unsigned long build_key(const N57Model *m)
{
 unsigned long h=2166136261UL;
 h=mix(h,&m->secondary,sizeof m->secondary);
 h=mix(h,&m->screens_serial,sizeof m->screens_serial);h=mix(h,m->screens_note,strlen(m->screens_note));
 h=mix(h,&m->available,sizeof m->available);
 h=mix(h,&m->cic,sizeof m->cic);h=mix(h,&m->tongue,sizeof m->tongue);
 h=mix(h,&m->detail,sizeof m->detail);
 if(m->detail)h=mix(h,&m->selected,sizeof m->selected);
 h=mix(h,&m->demo,sizeof m->demo);if(m->drive_e)h=mix(h,&m->drive_e,sizeof m->drive_e);
 h=mix(h,m->favorites,sizeof m->favorites);h=mix(h,&m->favorite_slot,sizeof m->favorite_slot);
 h=mix(h,&m->units_cv,sizeof m->units_cv);h=mix(h,&m->layout,sizeof m->layout);h=mix(h,&m->night,sizeof m->night);h=mix(h,&m->eco,sizeof m->eco);h=mix(h,&m->lead,sizeof m->lead);h=mix(h,&m->set,sizeof m->set);h=mix(h,&m->imported,sizeof m->imported);h=mix(h,&m->logging,sizeof m->logging);
 h=mix(h,m->limits,sizeof m->limits);h=mix(h,m->identity,strlen(m->identity));
 if(m->detail && m->selected<N57_SIGNALS){
  h=mix(h,&m->peak_valid[m->selected],sizeof(unsigned));h=mix(h,&m->peaks[m->selected],sizeof(double));
  h=mix(h,&m->sample[m->selected].source,sizeof(unsigned));
 }
 return h;
}
#include "s2_list.h"
int n57_ui_init(N57Ui *u,int w,int h)
{
 memset(u,0,sizeof *u);if(w<640 || h<400 || w>2048 || h>1024)return -1;
 u->width=w;u->height=h;u->ease=1;u->page=999;u->detail_id=999;
 u->screen=lv_obj_create(NULL);lv_obj_set_style_bg_color(u->screen,lv_color_hex(BG),0);

 lv_obj_set_style_bg_opa(u->screen,LV_OPA_COVER,0);lv_obj_clear_flag(u->screen,LV_OBJ_FLAG_SCROLLABLE);
 lv_scr_load(u->screen);return 0;
}
void n57_ui_update(N57Ui *u,const N57Model *m,uint32_t now)
{
 unsigned i;char b[128];
 language=n57_language(m);
 if(m->page>=N57_USER_LIST){s2_list(u,m,now);return;}
 /* Settings and detail contain selection/identity text: rebuild on update. */
 {
  /* Rebuilding repaints the whole 1280x480 overlay: only when its content changed. */
  unsigned long key=build_key(m);
  if(u->page!=m->page || u->detail_id!=m->detail || u->key!=key){
   if(u->key!=key || !s2_reuse(u,m)){th_keep_begin(u,m);build(u,m);}
   u->key=key;u->chart_key=0;u->needle_value[0]=u->needle_value[1]=-1;
   /* Resolve newly built geometry before fitting text or updating chart points. */
   lv_obj_update_layout(u->screen);th_keep_end(u,m);
  }
 }
 {
  unsigned alert=n57_alert(m,now);
  if(m->page==N57_SETTINGS && m->selected!=u->choice)s2_select_setting(u,m->selected);
  set_text(u->status,alert?(alert&1u?"AVISO PERSONAL / refrigerante":(alert&2u?"AVISO PERSONAL / aceite":"AVISO PERSONAL / turbo")):m->status);
  set_color(u->status,alert?TEXT:MUTED);
  {lv_color_t bg=lv_color_hex(alert?HOT:PANEL2);
   if(lv_obj_get_style_bg_color(u->status,0).full!=bg.full)lv_obj_set_style_bg_color(u->status,bg,0);}
  /* Clearing or setting the flag repaints even when it does not change. */
  {int hide=!(alert || !m->available);
   if(hide!=(int)lv_obj_has_flag(u->status,LV_OBJ_FLAG_HIDDEN)){
    if(hide)lv_obj_add_flag(u->status,LV_OBJ_FLAG_HIDDEN);else lv_obj_clear_flag(u->status,LV_OBJ_FLAG_HIDDEN);
   }}
 }
 for(i=0;i<N57_SIGNALS;i++)if(u->values[i]){
  if(n57_valid(m,i,now)){
   value_text(m,i,u->gauge[0] && (i==N57_RPM || i==N57_BOOST),b);
   set_color(u->values[i],i==N57_POWER?HOT:TEXT);
  }else {strcpy(b,"--");set_color(u->values[i],MUTED);}
  put_value(u->values[i],u->value_fonts[i],b);
 }
 user_trace(u,m,now);rev_track(&u->rev,m,now);
 if(u->user && th.front)th_update(u,m,now);else if(u->user)user_update(u,m,now);
 th_idle(u,m);
 for(i=0;i<N57_SIGNALS;i++)if(u->bars[i]){
  float v=n57_valid(m,i,now)?(float)n57_display_value(m,i):u->bar_min[i];
  float f=(v-u->bar_min[i])/(u->bar_max[i]-u->bar_min[i]);
  int pos=f<0?0:(f>1?1000:(int)(f*1000.0f));
  if(lv_bar_get_value(u->bars[i])!=pos)lv_bar_set_value(u->bars[i],pos,LV_ANIM_OFF);
 }
 if(u->seg_count){
  float v=n57_valid(m,N57_RPM,now)?(float)m->sample[N57_RPM].value:0.0f;
  float f=(v-u->bar_min[N57_RPM])/(u->bar_max[N57_RPM]-u->bar_min[N57_RPM]);
  unsigned lit=f<=0?0u:(f>=1?u->seg_count:(unsigned)(f*(float)u->seg_count+0.5f)),k;
  {int red=red_out(&u->seg_red,&u->rev,f<0?0:f,0.85f,u->rev.ahead/(u->bar_max[N57_RPM]-u->bar_min[N57_RPM]),now);if(red)lit=red==1?u->seg_count:0;}
  if(lit!=u->seg_lit){
   for(k=0;k<u->seg_count;k++)if((k<lit)!=(k<u->seg_lit)){
    unsigned c=k<lit?(k*100u<u->seg_count*60u?GREEN:(k*100u<u->seg_count*85u?0xffd21f:HOT)):SEG_OFF;
    lv_obj_set_style_bg_color(u->seg[k],lv_color_hex(c),0);
   }
   u->seg_lit=lit;
  }
 }
 if(u->gauge[0]){
  unsigned g;
  for(g=0;g<2 && u->gauge[g];g++){
   unsigned id=u->gauge_id[g];int valid=n57_valid(m,id,now),value,cached;
   float target=valid?(float)m->sample[id].value*u->dial_scale[g]:0.0f;
   if(target<(float)u->dial_min[g])target=(float)u->dial_min[g];
   if(target>(float)u->dial_max[g])target=(float)u->dial_max[g];
   /* Ease toward the latest sample: ECU data arrives 5 to 10 times a second, the needle moves every frame. */
   {float whole=(float)(u->dial_max[g]-u->dial_min[g]);
    target=(float)u->dial_min[g]+whole*glide(&u->glide[g],(target-(float)u->dial_min[g])/whole,m->sample[id].stamp,now,u->needle_value[g]<0 || !valid || !u->ease);}
   value=(int)(target+0.5f);cached=valid?value:-2;
   if(u->needle_value[g]==cached)continue;
   if((u->needle_value[g]==-2)!=(cached==-2) || u->needle_value[g]==-1){
    /* visibility change: the indicator opacity is not part of the needle's own invalidation */
    u->needle[g]->opa=valid?LV_OPA_COVER:LV_OPA_TRANSP;lv_obj_invalidate(u->gauge[g]);
   }
   u->needle_value[g]=cached;
   lv_meter_set_indicator_value(u->gauge[g],u->needle[g],value); /* invalidates old+new needle only */
  }
 }
 if(u->chart){
  unsigned long ck=mix(mix(2166136261UL,&m->history_stamp,sizeof m->history_stamp),&m->history_count,sizeof m->history_count);
  ck=mix(ck,m->favorites,sizeof m->favorites);
  if(ck==u->chart_key)return;
  u->chart_key=ck;
 }
 if(u->chart){
  unsigned series,j;
  for(series=0;series<3;series++){
   const N57Definition *def=&n57_definition[m->favorites[series]];
   lv_coord_t *points;
   if(!u->series[series])continue;
   points=lv_chart_get_y_array(u->chart,u->series[series]);
   for(j=0;j<N57_HISTORY;j++){
    if(j<N57_HISTORY-m->history_count)points[j]=LV_CHART_POINT_NONE;
    else {
     unsigned index=(m->history_head+N57_HISTORY-m->history_count+j-(N57_HISTORY-m->history_count))%N57_HISTORY;
     const N57Point *p=&m->history[index];
     points[j]=(p->valid&(1u<<series))?(lv_coord_t)((p->value[series]-def->min)*1000.0/(def->max-def->min)):LV_CHART_POINT_NONE;
    }
   }
  }
  lv_chart_refresh(u->chart);
 }
}
void n57_ui_fps(N57Ui *u,unsigned tenths)
{
 snprintf(u->fps_text,sizeof u->fps_text,"%u.%u fps",tenths/10u,tenths%10u);
 if(u->fps)lv_label_set_text(u->fps,u->fps_text);
}
void n57_ui_finish(N57Ui *u)
{
 th_free();
 if(u->screen){
  if(lv_scr_act()==u->screen)lv_scr_load(lv_obj_create(NULL));
  lv_obj_del(u->screen);u->screen=NULL;
 }
}
