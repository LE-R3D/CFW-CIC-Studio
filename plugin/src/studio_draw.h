/* CIC Studio, optional custom pages only. UI thread. No assets, I/O, threads or new timers. */
typedef struct N57Style Skin;
static const lv_font_t *st_font(int face,int index)
{
 static const lv_font_t *const ui[]={&lv_font_montserrat_14,&lv_font_montserrat_20,&lv_font_montserrat_28,&lv_font_montserrat_40,&lv_font_montserrat_48};
 return face?&studio_faces[face-1][index]:ui[index];
}
static const char *st_name(unsigned id)
{
 /* In the order of the languages of text.h; the fonts have no accents. */
 static const char *const names[3][34]={
  {"RPM","Coolant","Oil","Intake","Atmosphere","Torque","Target boost","Rail","Target rail","Intake air","Air flow",
   "Injection","Exhaust","DPF inlet","DPF pressure","Soot","Ash","Regeneration","Since regen.","Pedal","Cylinder 1",
   "Cylinder 2","Cylinder 3","Cylinder 4","Cylinder 5","Cylinder 6","Ignition","Lambda 1","Lambda 2","Throttle",
   "Wastegate","Low pressure","Boost","Power"},
  {"RPM","Refrigerante","Aceite","Admision","Atmosferica","Par motor","Turbo objetivo","Rail","Rail objetivo",
   "Aire admision","Caudal aire","Inyeccion","Escape","Entrada DPF","Presion DPF","Hollin","Ceniza","Regeneracion",
   "Desde regen.","Acelerador","Cilindro 1","Cilindro 2","Cilindro 3","Cilindro 4","Cilindro 5","Cilindro 6","Avance",
   "Lambda 1","Lambda 2","Mariposa","Wastegate","Baja presion","Turbo","Potencia"},
  {"Regime","Eau","Huile","Admission","Atmosphere","Couple","Cible turbo","Rail","Cible rail","Air admis","Debit d'air",
   "Injection","Echappement","Entree FAP","Pression FAP","Suies","Cendres","Regeneration","Depuis regen.","Pedale",
   "Cylindre 1","Cylindre 2","Cylindre 3","Cylindre 4","Cylindre 5","Cylindre 6","Avance","Lambda 1","Lambda 2",
   "Papillon","Wastegate","Basse pression","Turbo","Puissance"}
 };
 return id<34u?names[language][id]:"";
}
static unsigned st_mix(unsigned a,unsigned b,int p)
{
 int shift;unsigned rgb=0;
 for(shift=0;shift<=16;shift+=8)rgb|=((((a>>shift)&255u)*(100-p)+((b>>shift)&255u)*p+50u)/100u)<<shift;
 return rgb;
}
static unsigned st_ramp(const N57Widget *w,int pos)
{
 const Skin *d=&w->style;
 if(d->ramp==0)return d->low;
 if(d->ramp==2){
  int from=60,to=85;
  if(w->zoned){from=(int)((w->zone[0]-w->min)*100/(w->max-w->min)+0.5f);to=(int)((w->zone[1]-w->min)*100/(w->max-w->min)+0.5f);}
  return pos<from?d->low:pos<to?d->middle:d->high;
 }
 return pos<=d->pivot?st_mix(d->low,d->middle,pos*100/d->pivot):st_mix(d->middle,d->high,(pos-d->pivot)*100/(100-d->pivot));
}
static lv_obj_t *st_panel(N57Ui *u,const Skin *d,int x,int y,int width,int height)
{
 lv_obj_t *o=panel(u->screen,x,y,width,height);
 lv_obj_set_style_bg_opa(o,d->frame?LV_OPA_COVER:LV_OPA_TRANSP,0);
 lv_obj_set_style_bg_color(o,lv_color_hex(d->base),0);
 lv_obj_set_style_border_width(o,d->frame==1 || d->frame==2?d->border:0,0);
 lv_obj_set_style_border_color(o,lv_color_hex(d->edge),0);
 lv_obj_set_style_radius(o,d->frame==2?d->radius:0,0);
 if(d->frame==3 || d->frame==4)bar(o,0,0,d->frame==3?width:d->border+2,d->frame==3?d->border+1:height,d->edge);
 return o;
}
static unsigned st_align(const Skin *d)
{return d->align==0?LV_TEXT_ALIGN_LEFT:d->align==1?LV_TEXT_ALIGN_CENTER:LV_TEXT_ALIGN_RIGHT;}
static int st_size(int desired,int max){return desired && desired<max?desired:max;}
static lv_obj_t *st_caption(lv_obj_t *p,const N57Widget *w,int x,int y,int width,int size,int centered)
{
 const Skin *d=&w->style;
 const char *name=st_name(w->signal[0]);lv_point_t a;lv_obj_t *t;
 if(!d->label)return NULL;
 if(w->label[0] || w->zoom[1]){
  const lv_font_t *own;name=tx_name(w,0,name);own=tx_fit(tx(st_font(0,size),w->zoom[1],name),name,width-6,0);
  t=raw_label(p,name,x,y,width,own,d->legend);if(d->label==2)caps(t);
  lv_obj_set_style_text_align(t,centered?LV_TEXT_ALIGN_CENTER:st_align(d),0);
  return t;
 }
 while(size>0){lv_txt_get_size(&a,name,st_font(0,size),0,0,LV_COORD_MAX,LV_TEXT_FLAG_NONE);if(a.x<=width-6)break;size--;}
 t=raw_label(p,name,x,y,width,st_font(0,size),d->legend);if(d->label==2)caps(t);
 lv_obj_set_style_text_align(t,centered?LV_TEXT_ALIGN_CENTER:st_align(d),0);
 return t;
}
/* Cache segment bounds and colours once and clip draws to the damaged area. */
typedef struct {int a,b;unsigned rgb,dim;lv_area_t box;} StudioArc;
typedef struct {
 lv_obj_t *availability;const char *unit;int known;const Skin *d;int r,cx,cy,inner,span,start,n,nt,angle,lit,heel,look;
 StudioArc arc[40],shoe[26];
 struct {lv_area_t box;char text[16];} mark[9];
 const lv_font_t *tickfont;
} StudioDial;
static StudioDial st_dials[N57_USER_GAUGES];
static unsigned st_used;
static lv_point_t st_point(int x,int y,int r,int a)
{
 lv_point_t p;
 p.x=(lv_coord_t)(x+((int32_t)lv_trigo_sin((int16_t)(a+90))*r)/32767);
 p.y=(lv_coord_t)(y+((int32_t)lv_trigo_sin((int16_t)a)*r)/32767);return p;
}
static lv_area_t st_bounds(lv_point_t p,lv_point_t q,int pad)
{
 lv_area_t b;
 b.x1=(p.x<q.x?p.x:q.x)-pad;b.x2=(p.x>q.x?p.x:q.x)+pad;
 b.y1=(p.y<q.y?p.y:q.y)-pad;b.y2=(p.y>q.y?p.y:q.y)+pad;return b;
}
static lv_area_t st_abs(lv_area_t b,lv_area_t o)
{b.x1+=o.x1;b.x2+=o.x1;b.y1+=o.y1;b.y2+=o.y1;return b;}
static void st_make(StudioDial *g,StudioArc *t,int a,int b,int r0,int r1,unsigned rgb)
{
 int cx=g->cx,cy=g->cy,r=(r0+r1)/2;
 t->a=a;t->b=b;t->rgb=rgb;t->dim=st_mix(g->d->base,rgb,37);
 t->box=st_bounds(st_point(cx,cy,r,a),st_point(cx,cy,r,b),(r1-r0)/2+5+(b-a)*(b-a)*r/25000);
}
static int st_hits(lv_draw_ctx_t *c,lv_area_t a)
{
 const lv_area_t *b=c->clip_area;
 return b && a.x1<=b->x2 && a.x2>=b->x1 && a.y1<=b->y2 && a.y2>=b->y1;
}
static void st_arc(lv_draw_ctx_t *c,lv_point_t p,int rad,int wide,int a,int b,unsigned color)
{
 lv_draw_arc_dsc_t d;
 if(wide<1 || rad<1 || b<=a)return;
 lv_draw_arc_dsc_init(&d);d.color=lv_color_hex(color);d.width=wide;
 lv_draw_arc(c,&d,&p,(uint16_t)rad,(uint16_t)(a%360),(uint16_t)(b%360));
}
static void st_line(lv_draw_ctx_t *c,lv_point_t p,lv_point_t q,int width,unsigned color)
{
 lv_draw_line_dsc_t d;lv_draw_line_dsc_init(&d);d.width=width;d.color=lv_color_hex(color);
 lv_draw_line(c,&d,&p,&q);
}
static lv_area_t st_pointer(const StudioDial *g,lv_area_t o,lv_draw_ctx_t *c,int a)
{
 const Skin *d=g->d;
 int cx=g->cx+o.x1,cy=g->cy+o.y1,r=g->r,reach=r*d->reach/100;
 if(d->needle==0 || d->needle==3)reach=g->inner-1+(r-g->inner+1+r/25)*(d->reach-81)/23;
 int size=(int)d->thick*r/180;
 int tail=d->needle==0?g->inner-r/14:d->needle==3?g->inner-4:0;
 lv_point_t p=st_point(cx,cy,tail,a),q=st_point(cx,cy,reach,a);
 lv_area_t box;
 if(size<2)size=2;
 box=st_bounds(p,q,size+4);
 if(!c || !st_hits(c,box))return box;
 if(d->needle==0 || d->needle==1){
  lv_draw_rect_dsc_t fill;
  lv_point_t base=d->needle==0?q:p;
  lv_point_t tri[3];
  tri[0]=d->needle==0?p:q;tri[1]=st_point(base.x,base.y,size,a+90);tri[2]=st_point(base.x,base.y,size,a-90);
  lv_draw_rect_dsc_init(&fill);fill.bg_color=lv_color_hex(d->pointer);fill.bg_opa=LV_OPA_COVER;
  lv_draw_triangle(c,&fill,tri);
  tri[1]=base;fill.bg_color=lv_color_hex(st_mix(d->pointer,0xffffff,55));lv_draw_triangle(c,&fill,tri);
 }else st_line(c,p,q,size,d->pointer);
 if(d->needle==1 || d->needle==2){
  st_arc(c,p,size+3,size+3,0,359,d->pointer);st_arc(c,p,size,size,0,359,d->base);
 }
 return box;
}
static void st_draw(lv_event_t *ev)
{
 StudioDial *g=lv_event_get_user_data(ev);const Skin *d=g->d;
 lv_draw_ctx_t *c=lv_event_get_draw_ctx(ev);lv_area_t o;lv_point_t p;
 int k,r=g->r,h=r-g->inner;
 lv_obj_get_coords(lv_event_get_target(ev),&o);p.x=g->cx+o.x1;p.y=g->cy+o.y1;
 if(d->rim)st_arc(c,p,r+4,d->rim==1?1:2,g->start-3,g->start+g->span+3,d->tick);
 if(d->rim==2)st_arc(c,p,r+2,1,g->start,g->start+g->span,d->edge);
 if(g->heel)for(k=0;k<26;k++){
  const StudioArc *t=&g->shoe[k];
  if(st_hits(c,st_abs(t->box,o)))st_arc(c,p,r,r*31/100,t->a,t->b,t->rgb);
 }
 for(k=0;k<g->n;k++){
  const StudioArc *t=&g->arc[k];unsigned color;
  int start=t->a,stop=t->b,major=k%d->sub==0;
  if(!st_hits(c,st_abs(t->box,o)))continue;
  color=d->light && k>=g->lit?t->dim:t->rgb;
  if(g->look){ /* the three that #CIC1 does not have */
   lv_point_t q=st_point(p.x,p.y,r-h/2,(start+stop)/2);int size=(stop-start)*(r-h/2)*42/5730;
   if(g->look==SHAPE_BEADS){if(size>h/2)size=h/2;if(size<2)size=2;st_arc(c,q,size,size,0,359,color);}
   else if(g->look==SHAPE_GROW)st_arc(c,p,r,3+(h-3)*(k+1)/g->n,start,stop,color);
   else st_line(c,st_point(p.x,p.y,r-h+1,start+(stop-start)/4),st_point(p.x,p.y,r-1,stop-(stop-start)/4),size>1?size*3/2:2,color);
  }else if(d->shape==0){
   st_arc(c,p,r,h,start,stop-1,color);
   if(h>=12)st_arc(c,p,r-h/2,h-h/2,start,stop-1,st_mix(color,d->base,13));
   st_arc(c,p,r,2,start,stop-1,st_mix(color,0xffffff,24));
  }else if(d->shape==1)st_arc(c,p,r,h,start,stop,color);
  else if(d->shape==2){
   st_arc(c,p,r,2,start,stop,color);
   st_line(c,st_point(p.x,p.y,r-3,start),st_point(p.x,p.y,r-(major?16:9),start),major?3:1,major?d->tick:color);
  }else if(d->shape==3)st_arc(c,p,r,major?h:h*8/10,start,stop-2,color);
  else{st_arc(c,p,r,3,start,stop,color);st_arc(c,p,r-6,h>9?h-6:3,start,stop-1,color);}
 }
 if(d->shape==2 && !g->look)st_line(c,st_point(p.x,p.y,r-3,g->start+g->span),st_point(p.x,p.y,r-16,g->start+g->span),3,d->tick);
 for(k=0;k<g->nt;k++){
  lv_area_t a=st_abs(g->mark[k].box,o);
  if(st_hits(c,a)){
   lv_draw_label_dsc_t l;lv_draw_label_dsc_init(&l);l.font=g->tickfont;l.color=lv_color_hex(d->tick);l.align=LV_TEXT_ALIGN_CENTER;
   lv_draw_label(c,&l,&a,g->mark[k].text,NULL);
  }
 }
 if(g->angle>=0)st_pointer(g,o,c,g->angle);
}
/* A bar or shift lights of a #CIC1 style with a shape of #L3D: cells drawn where the picture changes. */
typedef struct {lv_obj_t *o;const N57Widget *of;int w,h,n,lit,lean;} StudioTrack;
static StudioTrack st_tracks[N57_USER_WIDGETS];
static void st_block(lv_draw_ctx_t *c,int x0,int y0,int x1,int y1,int radius,unsigned color)
{
 lv_draw_rect_dsc_t d;lv_area_t a;
 if(x1<x0 || y1<y0)return;
 a.x1=(lv_coord_t)x0;a.y1=(lv_coord_t)y0;a.x2=(lv_coord_t)x1;a.y2=(lv_coord_t)y1;
 lv_draw_rect_dsc_init(&d);d.bg_color=lv_color_hex(color);d.bg_opa=LV_OPA_COVER;d.radius=(lv_coord_t)radius;lv_draw_rect(c,&d,&a);
}
static void st_track_draw(lv_event_t *ev)
{
 const StudioTrack *t=lv_event_get_user_data(ev);lv_draw_ctx_t *c=lv_event_get_draw_ctx(ev);
 const lv_area_t *clip=c->clip_area;lv_area_t o;int k,w=t->w-t->lean,h=t->h;
 lv_obj_get_coords(lv_event_get_target(ev),&o);
 for(k=0;k<t->n;k++){
  int x0=o.x1+w*k/t->n,x1=o.x1+w*(k+1)/t->n-1,y=o.y1,b=o.y1+h-1;unsigned color=st_ramp(t->of,(2*k+1)*50/t->n);
  if(x0>clip->x2 || x1+t->lean<clip->x1)continue;
  if(k>=t->lit)color=st_mix(t->of->style.base,color,24);
  switch(t->of->shape){
  case SHAPE_RIBBON:{ /* rounded at the ends of the whole bar */
   lv_area_t part=*clip;
   if(part.x1<x0)part.x1=(lv_coord_t)x0;
   if(part.x2>x1)part.x2=(lv_coord_t)x1;
   if(part.x1>part.x2)break;
   c->clip_area=&part;st_block(c,o.x1,y,o.x1+w-1,b,h/2,color);
   if(k<t->lit && h>=8)st_block(c,o.x1+h/2,y+h/5,o.x1+w-1-h/2,y+h/5+h/8,0,st_mix(color,0xffffff,40));
   c->clip_area=clip;break;}
  case SHAPE_TWIN:{int q=h/4>1?h/4:2;st_block(c,x0,y,x1,y+q-1,0,color);st_block(c,x0,b-q+1,x1,b,0,color);break;}
  case SHAPE_LINES:st_block(c,x0,k%5?y+h*2/5:y,x0+1,b,0,color);break;
  case SHAPE_BEADS:{int s=x1-x0<h?x1-x0:h;st_block(c,(x0+x1-s)/2+1,y+(h-s)/2,(x0+x1-s)/2+s,y+(h-s)/2+s-1,LV_RADIUS_CIRCLE,color);break;}
  case SHAPE_GROW:{int s=2+(h-2)*(k+1)/t->n;st_block(c,x0,b-s+1,x1,b,0,color);break;}
  case SHAPE_SLANT:{
   lv_draw_rect_dsc_t d;lv_point_t a[3];
   lv_draw_rect_dsc_init(&d);d.bg_color=lv_color_hex(color);d.bg_opa=LV_OPA_COVER;
   a[0].x=(lv_coord_t)x0;a[0].y=(lv_coord_t)b;a[1].x=(lv_coord_t)(x0+t->lean);a[1].y=(lv_coord_t)y;a[2].x=(lv_coord_t)(x1-2);a[2].y=(lv_coord_t)b;lv_draw_triangle(c,&d,a);
   a[0].x=(lv_coord_t)(x1-2+t->lean);a[0].y=(lv_coord_t)y;lv_draw_triangle(c,&d,a);break;}
  default:st_block(c,x0,y,x1-2,b,1,color);
  }
 }
}
static void st_track(int slot,lv_obj_t *p,const N57Widget *w,int x,int y,int width,int height)
{
 StudioTrack *t=st_tracks+slot;int cell=height<14?9:height<33?height*2/3:22;lv_obj_t *o=t->o=lv_obj_create(p);
 if(w->shape==SHAPE_RIBBON || w->shape==SHAPE_TWIN || w->shape==SHAPE_GROW)cell=4;
 if(w->shape==SHAPE_LINES)cell=6;
 if(w->shape==SHAPE_BEADS)cell=height<34?height+3:37;
 t->of=w;t->w=width;t->h=height;t->n=width/cell<4?4:width/cell;t->lit=0;t->lean=w->shape==SHAPE_SLANT?height*3/5:0;
 lv_obj_remove_style_all(o);lv_obj_set_pos(o,(lv_coord_t)x,(lv_coord_t)y);lv_obj_set_size(o,(lv_coord_t)width,(lv_coord_t)height);
 lv_obj_clear_flag(o,LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_CLICKABLE);lv_obj_add_event_cb(o,st_track_draw,LV_EVENT_DRAW_MAIN,t);
}
static void st_track_move(StudioTrack *t,int valid,float part)
{
 int lit=valid?(int)(part*(float)t->n+0.5f):0,lo=lit<t->lit?lit:t->lit,hi=lit<t->lit?t->lit:lit,w=t->w-t->lean;lv_area_t a;
 if(lo==hi)return;
 lv_obj_get_coords(t->o,&a);a.x2=(lv_coord_t)(a.x1+w*hi/t->n+t->lean+1);a.x1=(lv_coord_t)(a.x1+w*lo/t->n-1);
 t->lit=lit;lv_obj_invalidate_area(t->o,&a);
}
