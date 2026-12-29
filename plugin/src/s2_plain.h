/* The themes made of widgets only: meters, bars, boxes and labels. For a host that lacks the drawing calls of host.h;
 * the CIC paints the same pages with s2_theme.h. Included by s2_theme.h, whose layout it shares. */
#define TP_CELLS 40
/* What a dial shows: cells of the ring, inner rim, needle. */
typedef struct {lv_obj_t *meter,*hand;lv_meter_indicator_t *cell[2][TP_CELLS],*rim,*needle[3];short end[TP_CELLS];int n;} TpDial;
static TpDial tp_dial[N57_USER_GAUGES];
static lv_obj_t *tp_track[N57_USER_WIDGETS];
/* The nearest font of LVGL: th_font_* needs calls that this host may not have. */
static const lv_font_t *tp_font(const lv_font_t *f)
{
 if(!th.plain)return f;
 return f==&th_font_18?&lv_font_montserrat_14:f==&th_font_22?&lv_font_montserrat_20:f==&th_font_30?&lv_font_montserrat_28:
  f==&th_font_46?&lv_font_montserrat_40:f==&th_font_78 || f==&th_font_124?&lv_font_montserrat_48:f;
}
static int tp_shift(const lv_font_t *f){return (f->line_height-tp_font(f)->line_height)/2;}
/* Those fonts have the degree sign but no accents. */
static const char *tp_ascii(const char *s,char *out,size_t cap)
{
 static const char low[]="AAAAAAACEEEEIIIIDNOOOOOxOUUUUYPsaaaaaaaceeeeiiiidnooooo/ouuuuypy";size_t n=0;
 while(*s && n+1<cap){
  unsigned char c=(unsigned char)*s++;
  if(c==0xc3 && (*s&0xc0)==0x80)c=(unsigned char)low[*s++&63];
  out[n++]=(char)c;
 }
 out[n]=0;return out;
}
static lv_obj_t *tp_box(int x,int y,int w,int h,px c,float a,int radius)
{
 lv_obj_t *o;
 if(w<1 || h<1 || a<=0)return NULL;
 o=lv_obj_create(th.root);lv_obj_remove_style_all(o);lv_obj_set_pos(o,(lv_coord_t)x,(lv_coord_t)y);lv_obj_set_size(o,(lv_coord_t)w,(lv_coord_t)h);
 lv_obj_set_style_bg_color(o,lv_color_hex(c&0xffffffu),0);lv_obj_set_style_bg_opa(o,(lv_opa_t)(th_cl(a)*255.0f),0);
 if(radius)lv_obj_set_style_radius(o,(lv_coord_t)radius,0);
 lv_obj_clear_flag(o,LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_CLICKABLE);return o;
}
static void tp_frame(int x,int y,int w,int h,px c,int fill)
{
 if(fill)tp_box(x,y,w,h,c,0.20f,9);
 {lv_obj_t *o=tp_box(x,y,w,h,c,0.004f,9);if(o){lv_obj_set_style_border_width(o,1,0);lv_obj_set_style_border_color(o,lv_color_hex(c&0xffffffu),0);}}
}
/* A hairline that fades at both ends. */
static void tp_hline(int x0,int x1,int y,px c,float a)
{int q=(x1-x0)/8;tp_box(x0,y,q,1,c,a*0.45f,0);tp_box(x0+q,y,x1-x0-2*q,1,c,a,0);tp_box(x1-q,y,q,1,c,a*0.45f,0);}
static void tp_vline(int x,int y0,int y1,px c,float a)
{int q=(y1-y0)/8;tp_box(x,y0,1,q,c,a*0.45f,0);tp_box(x,y0+q,1,y1-y0-2*q,c,a,0);tp_box(x,y1-q,1,q,c,a*0.45f,0);}
static void tp_base(void)
{
 const Theme *t=th.t;int i,n=20,dark=t->style==2;unsigned from=dark?th_mix(0,t->c[C_LOW],0.10f):t->c[C_TOP],to=dark?0:t->c[C_BOTTOM];
 for(i=0;i<n;i++){float q=((float)i+0.5f)/(float)n,k=1-(1-q)*(1-q);tp_box(0,th.h*i/n,th.w,th.h*(i+1)/n-th.h*i/n,th_mix(0,th_mix(from,to,k),0.86f),1,0);}
}
static lv_meter_indicator_t *tp_arc(lv_obj_t *o,lv_meter_scale_t *s,float width,float out,int r,px c,int from,int to)
{
 lv_meter_indicator_t *k=lv_meter_add_arc(o,s,(uint16_t)(width+0.5f),lv_color_hex(th_ink(c&0xffffffu)),(int16_t)(out-(float)r-0.5f));
 lv_meter_set_indicator_start_value(o,k,from);lv_meter_set_indicator_end_value(o,k,to);return k;
}
static lv_obj_t *tp_meter(int cx,int cy,int r)
{
 lv_obj_t *o=lv_meter_create(th.root);lv_obj_remove_style_all(o);
 lv_obj_set_pos(o,(lv_coord_t)(cx-r),(lv_coord_t)(cy-r));lv_obj_set_size(o,(lv_coord_t)(2*r),(lv_coord_t)(2*r));return o;
}
static void tp_gauge(int k,int cx,int cy,int r,int div,float z2)
{
 const Theme *t=th.t;TpDial *d=tp_dial+k;float R=(float)r,s=R/174.0f,edge=R-24*s,inner=edge-R*(float)t->ring/100.0f,band=edge-inner;
 lv_obj_t *o;lv_meter_scale_t *q;int i,fine=R>=120?10:5,n=div*5;
 memset(d,0,sizeof *d);if(n>TP_CELLS)n=TP_CELLS;d->n=n;
 tp_box(cx-r,cy-r,2*r,2*r,th_ink(0x090b0d),1,r);
 o=d->meter=tp_meter(cx,cy,r);
 if(t->bezel){ /* metal rim: brighter towards the top */
  q=lv_meter_add_scale(o);lv_meter_set_scale_ticks(o,q,0,0,0,lv_color_hex(0));lv_meter_set_scale_major_ticks(o,q,0,0,0,lv_color_hex(0),0);lv_meter_set_scale_range(o,q,0,36,360,0);
  for(i=0;i<36;i++){float u=0.5f-0.5f*th_sin(((float)i+0.5f)*10);tp_arc(o,q,7*s,R,r,th_mix(0x14171a,0xaeb8c1,0.12f+0.6f*u*u),i,i+1);}
 }
 q=lv_meter_add_scale(o);lv_meter_set_scale_ticks(o,q,0,0,0,lv_color_hex(0));lv_meter_set_scale_major_ticks(o,q,0,0,0,lv_color_hex(0),0);lv_meter_set_scale_range(o,q,0,1000,(uint32_t)TH_SWEEP,(uint32_t)TH_START);
 tp_arc(o,q,2,inner,r,0x39424a,0,1000);d->rim=tp_arc(o,q,2,inner,r,t->c[C_HIGH],0,0);
 tp_arc(o,q,band,edge,r,0x050607,0,1000);
 for(i=0;i<n;i++){
  int from=i*1000/n+1,to=(i+1)*1000/n-1,hot=((float)i+0.5f)/(float)n>z2;float at=((float)i+0.5f)/(float)n;
  px in=hot?0xff3b22:th_ramp(t,th_cl(at*0.72f+0.24f)),out=hot?0xff3b22:th_ramp(t,th_cl(at*0.72f+0.09f));
  in=th_mix(in,t->c[C_HOT],0.16f*(float)t->glow/100.0f);out=th_mix(out,0,0.22f);
  tp_arc(o,q,band,edge,r,th_mix(0x0c0e10,out,hot?0.30f:0.17f),from,to);
  d->cell[0][i]=tp_arc(o,q,band*0.5f,edge,r,out,from,from);d->cell[1][i]=tp_arc(o,q,band*0.5f+1,inner+band*0.5f+0.5f,r,in,from,from);
  d->end[i]=(short)from;
 }
 {int R2=(int)(edge+12*s);lv_obj_t *m=tp_meter(cx,cy,R2);
  q=lv_meter_add_scale(m);lv_meter_set_scale_range(m,q,0,1000,(uint32_t)TH_SWEEP,(uint32_t)TH_START);
  lv_meter_set_scale_ticks(m,q,(uint16_t)(div*fine+1),1,(uint16_t)(6*s+0.5f),lv_color_hex(th_ink(0x77828c)));lv_meter_set_scale_major_ticks(m,q,0,0,0,lv_color_hex(0),0);
  q=lv_meter_add_scale(m);lv_meter_set_scale_range(m,q,0,1000,(uint32_t)TH_SWEEP,(uint32_t)TH_START);
  lv_meter_set_scale_ticks(m,q,(uint16_t)(div+1),2,(uint16_t)(10*s+0.5f),lv_color_hex(th_ink(0x9aa5ae)));lv_meter_set_scale_major_ticks(m,q,0,0,0,lv_color_hex(0),0);}
 /* The needle starts at the middle: the face, lit from above, lies over that part of it. */
 {lv_obj_t *m=d->hand=tp_meter(cx,cy,r);int a=(int)(inner-9*s);
  q=lv_meter_add_scale(m);lv_meter_set_scale_ticks(m,q,0,0,0,lv_color_hex(0));lv_meter_set_scale_major_ticks(m,q,0,0,0,lv_color_hex(0),0);
  lv_meter_set_scale_range(m,q,0,1000,(uint32_t)TH_SWEEP,(uint32_t)TH_START);
  d->needle[0]=lv_meter_add_needle_line(m,q,(uint16_t)(11*s+1),lv_color_hex(0x050607),(int16_t)(-11*s));
  d->needle[1]=lv_meter_add_needle_line(m,q,(uint16_t)(7*s+1),lv_color_hex(th_ink(th_mix(t->c[C_HOT],0,0.22f)&0xffffffu)),(int16_t)(-13*s));
  d->needle[2]=lv_meter_add_needle_line(m,q,(uint16_t)(4*s+1),lv_color_hex(th_ink(0xffffff)),(int16_t)(-13*s));
  lv_obj_add_flag(m,LV_OBJ_FLAG_HIDDEN);
  tp_box(cx-a,cy-a,2*a,2*a,th_ink(0x0a0c0e),1,a);
  for(i=0;i<5;i++){a=(int)((inner-9*s)*(1-0.17f*(float)i));tp_box(cx-a,cy-a,2*a,2*a,th_ink(th_mix(t->c[C_TOP],0,0.25f)&0xffffffu),0.09f,a);}
 }
}
/* at: 0..1, or -1 without a value. */
static void tp_turn(int k,float at)
{
 TpDial *d=tp_dial+k;int v=at<0?0:(int)(at*1000.0f+0.5f),i;
 for(i=0;i<d->n;i++){
  int from=i*1000/d->n+1,to=(i+1)*1000/d->n-1,end=v<from?from:v<to?v:to;
  if(end==d->end[i])continue;
  d->end[i]=(short)end;lv_meter_set_indicator_end_value(d->meter,d->cell[0][i],end);lv_meter_set_indicator_end_value(d->meter,d->cell[1][i],end);
 }
 lv_meter_set_indicator_end_value(d->meter,d->rim,v);
 for(i=0;i<3 && at>=0;i++)lv_meter_set_indicator_value(d->hand,d->needle[i],v);
 if((at<0)!=(int)lv_obj_has_flag(d->hand,LV_OBJ_FLAG_HIDDEN)){
  if(at<0)lv_obj_add_flag(d->hand,LV_OBJ_FLAG_HIDDEN);else lv_obj_clear_flag(d->hand,LV_OBJ_FLAG_HIDDEN);
 }
}
/* Bars and shift lights: the unlit cells are one row of boxes, the lit ones appear over them. */
static int tp_cells(int slot,int x,int y,int w,int h,int steps,float z2,int blocks)
{
 int i,n=blocks?steps:24;lv_obj_t *all,*root=th.root;
 if(n>68)n=68;
 for(i=0;i<n && blocks;i++)tp_box(x+w*i/n+1,y,w*(i+1)/n-w*i/n-2,h,th_mix(0x20262b,((float)i+0.5f)/(float)n>z2?0xff3b22:th.t->c[C_MID],0.12f),1,0);
 if(!blocks)tp_box(x,y,w,h,th_ink(0x20262b),1,h/2);
 all=tp_box(x,y,w,h,0,0.004f,0);tp_track[slot]=all;if(!all)return 1;
 th.root=all;
 for(i=0;i<n;i++){
  float at=((float)i+0.5f)/(float)n;px c=at>z2?0xff3b22:th_ramp(th.t,0.2f+0.8f*at);
  lv_obj_t *o=tp_box(w*i/n+blocks,0,w*(i+1)/n-w*i/n-2*blocks,h,th_ink(th_mix(c,0,0.12f)&0xffffffu),1,0);
  if(o)lv_obj_add_flag(o,LV_OBJ_FLAG_HIDDEN);
 }
 th.root=root;return n;
}
static void tp_level(int slot,int from,int to)
{
 int i;
 for(i=from<to?from:to;i<(from<to?to:from);i++){
  lv_obj_t *o=lv_obj_get_child(tp_track[slot],i);
  if(!o)continue;
  if(i<to)lv_obj_clear_flag(o,LV_OBJ_FLAG_HIDDEN);else lv_obj_add_flag(o,LV_OBJ_FLAG_HIDDEN);
 }
}
/* A logo as boxes, one row of them per line of the screen; what stays the same from row to row is one box. */
static void tp_badge(const N57Model *m,const N57Widget *w,int x,int y,int W,int H)
{
 const N57Art *a=&m->screens->art[w->badge-1];const unsigned char *run=m->screens->runs+a->offset;
 static struct {short from,to,top;unsigned char ink;} open[12],now[12];
 int aw=(int)a->width,ah=(int)a->height,bw=W*w->magnify/100,bh=H*w->magnify/100,row=-1,line,i,j,n=0,opened=0;unsigned k=0;
 if(bw*ah>bh*aw)bw=bh*aw/ah;else bh=bw*ah/aw;
 if(bw<1 || bh<1)return;
 x+=(W-bw)/2;y+=(H-bh)/2;
 for(line=0;line<=bh;line++){
  int want=line*ah/bh+ah/bh/2;
  if(line==bh)n=0;
  else while(row<want && row<ah-1 && k<a->size){ /* the row of the drawing under the middle of this line */
   int col=0;n=0;row++;
   while(col<aw && k<a->size){
    int len=1+(run[k]&31),from=col*bw/aw,to;unsigned ink=run[k++]>>5;col+=len;to=(col<aw?col:aw)*bw/aw;
    if(!ink || ink>4 || to<=from)continue;
    if(n && now[n-1].ink==ink && now[n-1].to==from)now[n-1].to=(short)to;
    else if(n<12){now[n].from=(short)from;now[n].to=(short)to;now[n].ink=(unsigned char)ink;n++;}
   }
  }
  for(j=0;j<n;j++)now[j].top=(short)line;
  for(i=0;i<opened;i++){
   for(j=0;j<n;j++)if(now[j].from==open[i].from && now[j].to==open[i].to && now[j].ink==open[i].ink)break;
   if(j<n)now[j].top=open[i].top;
   else tp_box(x+open[i].from,y+open[i].top,open[i].to-open[i].from,line-open[i].top,th_ink(w->ink[open[i].ink-1]),1,0);
  }
  memcpy(open,now,sizeof open);opened=n;
 }
}
/* A car seen from above, of rounded boxes: x, y, w, h in thousandths of its length, from its axis; radius; light. */
static void tp_car(int cx,int top,int ch,int W)
{
 static const short part[][6]={
  {-224,60,448,870,150,20},{-218,8,436,984,140,34},{-206,16,412,966,130,52},    /* outline, sides */
  {-262,268,60,34,16,46},{202,268,60,34,16,46},                                 /* mirrors */
  {-150,40,300,230,70,62},{-92,48,184,215,50,70},                               /* bonnet */
  {-206,40,62,54,26,96},{144,40,62,54,26,96},                                   /* headlights */
  {-176,268,352,130,60,6},{-158,286,316,60,34,16},                              /* windscreen */
  {-190,350,26,430,13,8},{164,350,26,430,13,8},                                 /* side windows */
  {-154,372,308,420,46,58},{-118,404,236,250,30,9},{-104,414,208,90,22,16},     /* roof and its glass */
  {-150,800,300,84,34,8},{-132,808,264,30,15,18},                               /* rear window */
  {-150,892,300,82,36,64}};                                                     /* tailgate */
 px body=th.t->c[C_CAR],line=th_ink(th.t->c[C_HIGH]&0xffffffu);unsigned k;
 int i,j,cw=ch*2*TH_CAR_W/TH_CAR_H,half=ch*9/200;
 for(i=0;i<9;i++){int a=W*(10-i)/21,b=ch*(10-i)/19;if(a>b)a=b+(a-b)/2;tp_box(cx-a,top+ch/2-b,2*a,2*b,th_ink(th.t->c[C_MID]&0xffffffu),0.02f,a<b?a:b);} /* light on the ground */
 for(k=0;k<sizeof part/sizeof *part;k++){
  const short *q=part[k];float l=(float)q[5]/100.0f;int x0=q[0]*ch/1000,x1=(q[0]+q[2])*ch/1000,y0=q[1]*ch/1000,y1=(q[1]+q[3])*ch/1000;
  if(q[0]<-215 && k<2){x0=-cw*48/100;x1=-x0;}
  tp_box(cx+x0,top+y0,x1-x0,y1-y0,th_ink((l<0.55f?th_mix(0x07090b,body,l/0.55f):th_mix(body,0xffffff,(l-0.55f)/0.45f))&0xffffffu),1,q[4]*ch/1000);
 }
 for(i=0;i<2;i++)for(j=0;j<2;j++){
  int ay=top+ch*(i?80:19)/100,wx=cx+(j?1:-1)*cw*52/100;
  if(!j)tp_box(cx-cw*52/100+4,ay-1,cw*104/100-8,3,line,0.9f,1);
  tp_box(wx-4,ay-half-4,9,2*half+8,th_ink(th.t->c[i?C_HIGH:C_MID]&0xffffffu),0.95f,4);
  tp_box(cx+(j?cw*22/100:-cw*40/100),top+ch*94/100,cw*18/100,ch*22/1000,th_ink(0xd7231d),0.95f,3);
 }
 tp_box(cx-1,top+ch*19/100,3,ch*61/100,line,0.9f,1);
}
