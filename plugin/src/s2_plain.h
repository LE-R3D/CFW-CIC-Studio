/* The themes made of widgets only: meters, bars, boxes and labels. For a host that lacks the drawing calls of host.h;
 * the CIC paints the same pages with s2_theme.h. Included by s2_theme.h, whose layout it shares. */
#define TP_CELLS 40
/* What a dial shows: cells of the ring, inner rim, needle. */
typedef struct {lv_obj_t *meter,*hand;lv_meter_indicator_t *cell[2][TP_CELLS],*rim,*needle[3];short from[TP_CELLS],to[TP_CELLS],end[TP_CELLS];int n;} TpDial;
static TpDial tp_dial[N57_USER_GAUGES];
static lv_obj_t *tp_track[N57_USER_WIDGETS];
/* The nearest font of LVGL: th_font_* needs calls that this host may not have. */
static const lv_font_t *tp_font(const lv_font_t *f)
{
 TxFont *t=tx_mine(f);
 if(!th.plain)return f;
 if(t)return t->px<18?&lv_font_montserrat_14:t->px<27?&lv_font_montserrat_20:t->px<37?&lv_font_montserrat_28:t->px<48?&lv_font_montserrat_40:&lv_font_montserrat_48;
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
 lv_obj_t *o;lv_meter_scale_t *q;int i,fine=R>=120?10:5,n=div*(t->shape==SHAPE_BEADS?3:5),row=t->shape==SHAPE_LINES;
 memset(d,0,sizeof *d);if(row)n=30;else if(t->shape && n>20)n=20; /* that host draws about a hundred arcs of a meter */
 if(n>TP_CELLS)n=TP_CELLS;
 d->n=n;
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
  int smooth=t->shape==SHAPE_RIBBON || t->shape==SHAPE_TWIN || t->shape==SHAPE_GROW,gap=smooth?0:t->shape==SHAPE_BEADS?160/n:t->shape==SHAPE_LINES?380/n:t->shape?110/n:1;
  int from=i*1000/n+gap,to=(i+1)*1000/n-gap,hot=((float)i+0.5f)/(float)n>z2;float at=((float)i+0.5f)/(float)n;
  px in=hot?0xff3b22:th_ramp(t,th_cl(at*0.72f+0.24f)),out=hot?0xff3b22:th_ramp(t,th_cl(at*0.72f+0.09f));
  in=th_mix(in,t->c[C_HOT],0.16f*(float)t->glow/100.0f);out=th_mix(out,0,0.22f);
  {/* two rows: width of each, and where its outer side is */
   float w0=band*0.5f,o0=edge,w1=band*0.5f+1,o1=inner+band*0.5f+0.5f;px dark=th_mix(0x0c0e10,out,hot?0.30f:0.17f);
   switch(t->shape){
   case SHAPE_RIBBON:o0-=band*0.19f;w0=w1=band*0.31f+1;o1=inner+band*0.5f+0.5f;break;
   case SHAPE_TWIN:w0=band*0.30f;w1=band*0.17f;o1=inner+w1;break;
   case SHAPE_BEADS:o0-=band*0.1f;w0=w1=band*0.4f+1;o1=inner+band*0.5f+0.5f;break;
   case SHAPE_GROW:w0=w1=band*(0.07f+0.43f*at)+1;o1=o0-w0+1;break;
   case SHAPE_LINES:w0=band*0.66f;break;
   default:break;
   }
   if(t->shape==SHAPE_TWIN){if(!i){tp_arc(o,q,w0,o0,r,dark,0,1000);tp_arc(o,q,w1,o1,r,dark,0,1000);}}
   else if(t->shape)tp_arc(o,q,row?band*0.66f:o0-o1+w1,o0,r,dark,from,to);
   else tp_arc(o,q,band,edge,r,dark,from,to);
   d->cell[0][i]=tp_arc(o,q,w0,o0,r,out,from,from);d->cell[1][i]=row?NULL:tp_arc(o,q,w1,o1,r,in,from,from);
  }
  d->from[i]=(short)from;d->to[i]=(short)to;d->end[i]=(short)from;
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
 TpDial *d=tp_dial+k;int v,i;
 if(at<0)at=at<-1.5f?-1:0; /* below zero the needle rests; the word and the figure tell it */
 v=at<0?0:(int)(at*1000.0f+0.5f);
 for(i=0;i<d->n;i++){
  int from=d->from[i],to=d->to[i],end=v<from?from:v<to?v:to;
  if(end==d->end[i])continue;
  d->end[i]=(short)end;lv_meter_set_indicator_end_value(d->meter,d->cell[0][i],end);if(d->cell[1][i])lv_meter_set_indicator_end_value(d->meter,d->cell[1][i],end);
 }
 lv_meter_set_indicator_end_value(d->meter,d->rim,v);
 for(i=0;i<3 && at>=0;i++)lv_meter_set_indicator_value(d->hand,d->needle[i],v);
 if((at<0)!=(int)lv_obj_has_flag(d->hand,LV_OBJ_FLAG_HIDDEN)){
  if(at<0)lv_obj_add_flag(d->hand,LV_OBJ_FLAG_HIDDEN);else lv_obj_clear_flag(d->hand,LV_OBJ_FLAG_HIDDEN);
 }
}
/* Bars and shift lights: the unlit cells are one row of boxes, the lit ones appear over them. */
/* Cell i of n of a shape of #L3D. */
static lv_obj_t *tp_part(int x,int y,int w,int h,int i,int n,px c)
{
 int a=x+w*i/n,b=x+w*(i+1)/n,k;
 switch(th.t->shape){
 case SHAPE_RIBBON:return tp_box(a,y,b-a,h,c,1,0);
 case SHAPE_TWIN:{lv_obj_t *o=tp_box(a,y,b-a,h,0,0.004f,0),*r=th.root;if(o){th.root=o;k=h/4>1?h/4:2;tp_box(0,0,b-a,k,c,1,0);tp_box(0,h-k,b-a,k,c,1,0);th.root=r;}return o;}
 case SHAPE_LINES:return tp_box(a,i%5?y+h*2/5:y,2,i%5?h-h*2/5:h,c,1,0);
 case SHAPE_BEADS:k=b-a-1<h?b-a-1:h;return tp_box((a+b-k)/2,y+(h-k)/2,k,k,c,1,k/2);
 case SHAPE_GROW:k=2+(h-2)*(i+1)/n;return tp_box(a,y+h-k,b-a,k,c,1,0);
 default:return tp_box(a+1,y,b-a-2,h,c,1,0);
 }
}
static int tp_cells(int slot,int x,int y,int w,int h,int steps,float z2,int blocks)
{
 int i,n=blocks?steps:24;lv_obj_t *all,*root=th.root;
 if(n>68)n=68;
 if(th.t->shape){
  n=steps>68?68:steps;
  for(i=0;i<n;i++)tp_part(x,y,w,h,i,n,th_ink(th_mix(0x20262b,((float)i+0.5f)/(float)n>z2?0xff3b22:th.t->c[C_MID],0.14f)&0xffffffu));
 }
 for(i=0;i<n && blocks && !th.t->shape;i++)tp_box(x+w*i/n+1,y,w*(i+1)/n-w*i/n-2,h,th_mix(0x20262b,((float)i+0.5f)/(float)n>z2?0xff3b22:th.t->c[C_MID],0.12f),1,0);
 if(!blocks && !th.t->shape)tp_box(x,y,w,h,th_ink(0x20262b),1,h/2);
 all=tp_box(x,y,w,h,0,0.004f,0);tp_track[slot]=all;if(!all)return 1;
 th.root=all;
 for(i=0;i<n;i++){
  float at=((float)i+0.5f)/(float)n;px c=at>z2?0xff3b22:th_ramp(th.t,0.2f+0.8f*at);
  lv_obj_t *o=th.t->shape?tp_part(0,0,w,h,i,n,th_ink(th_mix(c,0,0.12f)&0xffffffu)):tp_box(w*i/n+blocks,0,w*(i+1)/n-w*i/n-2*blocks,h,th_ink(th_mix(c,0,0.12f)&0xffffffu),1,0);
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
/* The driveline of rounded boxes: x, y, w, h in thousandths of its length, from its axis; radius; light; when: 1 xDrive, 2 sDrive,
 * 4, 8, 16 the engine, 32 a shaft that drives. */
static void tp_drive(int cx,int top,int ch,int W)
{
 static const short part[][7]={
  {-255,9,65,186,18,11,0},{190,9,65,186,18,11,0},{-255,805,65,186,18,11,0},{190,805,65,186,18,11,0},          /* wheels */
  {-96,25,192,9,4,22,0},{-98,25,10,150,4,20,0},{88,25,10,150,4,20,0},{-96,168,192,9,4,20,0},
  {-96,818,192,9,4,22,0},{-98,818,10,160,4,20,0},{88,818,10,160,4,20,0},{-96,970,192,9,4,22,0},              /* frames */
  {-190,95,96,12,4,15,2},{94,95,96,12,4,15,2},{-172,95,76,13,3,60,33},{70,95,102,13,3,60,33},
  {-172,892,102,13,3,60,32},{70,892,102,13,3,60,32},{-68,130,16,335,4,60,33},                                /* shafts */
  {-192,84,36,36,18,14,0},{156,84,36,36,18,14,0},{-192,881,36,36,18,14,0},{156,881,36,36,18,14,0},
  {-11,540,22,295,4,60,33},{-11,480,22,355,4,60,34},{-34,668,68,10,4,22,0},{-12,680,24,14,3,88,0},
  {-66,280,132,42,14,62,0},{-52,315,104,115,18,70,0},{-36,425,72,42,10,56,0},                                /* gearbox */
  {-56,330,112,6,3,88,0},{-54,364,108,6,3,88,0},{-52,398,104,6,3,88,0},{-14,466,28,22,4,88,2},
  {-90,467,130,46,8,62,1},{-26,512,52,18,6,80,1},{-84,72,56,60,26,76,1},{-10,95,80,13,4,66,1},               /* transfer case, front axle */
  {-24,828,48,54,14,70,0},{-62,880,124,38,8,58,0},{-44,852,88,86,34,80,0},                                    /* rear axle */
  {-104,78,22,186,8,60,8},{62,90,14,178,6,20,8},{66,196,40,24,10,66,8},{-55,66,112,214,8,74,8},{-44,72,86,202,8,9,8},
  {-104,128,22,136,8,60,4},{62,140,14,128,6,20,4},{66,196,40,24,10,66,4},{-55,118,112,162,8,74,4},{-44,124,86,150,8,9,4},
  {-122,148,18,116,6,20,16},{104,148,18,116,6,20,16},{-80,104,160,176,10,64,16},{-24,116,48,148,6,44,16},
  {-104,108,54,166,8,9,16},{50,112,54,166,8,9,16},{-15,140,30,30,15,90,16},{-15,216,30,30,15,90,16}};
 px accent=th.t->c[C_ACCENT];unsigned k,e=th_engine_of(th.t),is=(th_sdrive(th.t)?2u:1u)|4u<<e;int i,j;
 for(i=0;i<9;i++){int a=W*(10-i)/21,b=ch*(10-i)/19;if(a>b)a=b+(a-b)/2;tp_box(cx-a,top+ch/2-b,2*a,2*b,th_ink(th.t->c[C_MID]&0xffffffu),0.02f,a<b?a:b);} /* light on the ground */
 for(k=0;k<sizeof part/sizeof *part;k++){
  const short *q=part[k];unsigned when=(unsigned)q[6];int x0=q[0]*ch/1000,x1=(q[0]+q[2])*ch/1000,y0=q[1]*ch/1000,y1=(q[1]+q[3])*ch/1000;
  if(((when&3u) && !(when&3u&is)) || ((when&28u) && !(when&28u&is)))continue;
  tp_box(cx+x0,top+y0,x1-x0,y1-y0,th_ink(th_metal((float)q[5]/100.0f,when&32u?accent:th.t->c[C_CAR])&0xffffffu),1,q[4]*ch/1000);
 }
 for(j=0;j<(e==2?2:1);j++)for(i=0;i<(e==1?6:4);i++){ /* the caps over the cylinders */
  int d=ch*22/1000,x=cx+(e==2?(j?1:-1)*ch*78/1000:0),y=top+(e==1?ch*(94+31*i):e==2?ch*(135+37*i):ch*(148+34*i))/1000;
  tp_box(x-d/2,y-d/2,d,d,th_ink(th_metal(0.88f,th.t->c[C_CAR])&0xffffffu),1,d/2);tp_box(x-d/4,y-d/4,d/2,d/2,0x101214,1,d/4);
 }
}
