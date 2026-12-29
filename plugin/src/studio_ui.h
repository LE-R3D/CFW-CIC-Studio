#include "studio_draw.h"
static void st_gauge(N57Ui *u,const N57Model *m,const N57Widget *w,N57UserUi *s,int x,int y,int width,int height)
{
 static const int span[]={180,210,230,250,270};
 const Skin *d=&w->style;
 int big=height>325,cap=d->label?(big?32:22)*(w->zoom[1]>100?w->zoom[1]:100)/100:0,side=height-cap<width?height-cap:width;
 int r=side/2-((side/18)>10?side/18:10)-d->border,cx=width/2,cy=(height-cap)/2;
 int k,n=d->div*d->sub,inner=r-(int)d->weight*r/100,idx,div=d->div;
 int centered=d->needle==1 || d->needle==2;
 int below=centered && d->ticks && d->center && r<120 && d->sweep>=3;
 lv_obj_t *o,*l;
 const char *unit=unit_text(m,w->signal[0]);
 StudioDial *g=&st_dials[st_used++];
 memset(g,0,sizeof *g);g->d=d;g->r=r;g->cx=cx;g->cy=cy;g->span=span[d->sweep];g->look=w->shape>=SHAPE_BEADS?w->shape:0;g->start=270-g->span/2;
 if(d->shape==2 && !g->look)inner=r-16;
 if(r-inner<4)inner=r-4;
 /* Let small dials keep the end numbers clear of the main readout. */
 if(d->ticks){
  if(r<132 && div>4 && (div>5 || s->max>999 || s->min< -99 || s->max-s->min<=40))div=4;
  if(r<108 && g->span<230)div=3;
  if(div>5 && (s->max>999 || s->max-s->min<=40) && r<155)div=4;
  if(d->shape==2 || d->shape==3)n=div*d->sub;
 }
 g->heel=below?0:d->heel;
 g->inner=inner;g->n=n;g->angle=-1;
 for(k=0;k<n;k++){
  int a=g->start+g->span*k/n,b=g->start+g->span*(k+1)/n;
  st_make(g,g->arc+k,a,b,inner,r,st_ramp(w,(2*k+1)*50/n));
 }
 for(k=0;k<26;k++){
  int a=g->start+g->span,b=360-g->span;
  st_make(g,g->shoe+k,a+b*k/26,a+b*(k+1)/26,r-r*31/100,r,d->heel==1?d->edge:st_mix(d->base,d->tick,83-k*70/25));
 }
 if(d->ticks){
  int radius=inner-(r>=145?30:19)-(d->shape==2?3:0);
  if(g->heel && radius>r*56/100)radius=r*56/100;
  int digits=s->max-s->min<=4?2:s->max-s->min<=40?1:0;
  idx=r>=155 && d->ticks==2?2:r>=122?1:0;
  if(s->max>999 || s->min< -99 || digits>0 || r<136 || div>=7)idx=idx>0?idx-1:0;
  g->tickfont=st_font(d->face,idx);g->nt=div+1;
  for(k=0;k<=div;k++){
   lv_point_t z,pt;char *text=g->mark[k].text;int safe;
   lv_area_t *b=&g->mark[k].box;
   snprintf(text,16,"%.*f",digits,(double)s->min+((double)s->max-s->min)*k/div);
   lv_txt_get_size(&z,text,g->tickfont,0,0,LV_COORD_MAX,LV_TEXT_FLAG_NONE);
   safe=(g->heel && (k==0 || k==div)?r*69/100:inner)-z.x/2-5;
   pt=st_point(cx,cy,safe<radius && safe>0?safe:radius,g->start+g->span*k/div);
   b->x1=pt.x-z.x/2-1;b->x2=b->x1+z.x+2;b->y1=pt.y-z.y/2;b->y2=b->y1+z.y+2;
  }
 }
 if(d->frame)st_panel(u,d,x,y,width,height);
 /* Interior of the dial, behind its scale. */
 {int inner_diameter=2*r;
  lv_obj_t *disk=lv_obj_create(u->screen);lv_obj_remove_style_all(disk);
  lv_obj_set_size(disk,inner_diameter,inner_diameter);lv_obj_set_pos(disk,x+cx-r,y+cy-r);
  lv_obj_set_style_bg_color(disk,lv_color_hex(d->base),0);lv_obj_set_style_bg_opa(disk,LV_OPA_COVER,0);
  lv_obj_set_style_radius(disk,LV_RADIUS_CIRCLE,0);lv_obj_clear_flag(disk,LV_OBJ_FLAG_SCROLLABLE);
 }
 o=s->gauge=lv_obj_create(u->screen);lv_obj_remove_style_all(o);lv_obj_set_pos(o,x,y);lv_obj_set_size(o,width,height);
 lv_obj_clear_flag(o,LV_OBJ_FLAG_SCROLLABLE);lv_obj_add_event_cb(o,st_draw,LV_EVENT_DRAW_MAIN,g);
 s->cached=-1;s->scale=(float)g->span;
 if(d->label)st_caption(u->screen,w,x+6,y+height-cap,width-12,big?2:1,1);
 {
  int row=cy+(centered?12:0),space=inner*11/10,unit_index=r>=140 && d->center==0?3:r>=120 && d->center==0?2:r>=118?1:0;
  int max=r>=155?4:r>=123?3:r>=93?2:1;
  int size=st_size(d->size,max),valueh;
  const lv_font_t *vf=tx_fit(tx(st_font(d->face,size),w->zoom[0],"0"),"0",0,w->zoom[0]?inner:0),*uf;
  valueh=vf->line_height;
  if(!d->center && d->size)unit_index=st_size(d->size,max);
  if(below)row=cy+(inner-19)*(g->span==270?71:58)/100+10;
  if(d->center==0 && !*unit)unit=tx_name(w,0,st_name(w->signal[0]));
  if(d->center!=0){
   int top=centered?row:row-valueh/2-(d->center==1?9:0);
   s->font=vf;
   s->value=raw_label(u->screen,"--",x+cx-space/2,y+top,space,s->font,d->digits);
   lv_obj_set_style_text_align(s->value,LV_TEXT_ALIGN_CENTER,0);
   row=top+valueh+1;
  }
  if(d->center!=2 && *unit){
   lv_point_t z;
   while(unit_index>0){
    lv_txt_get_size(&z,unit,st_font(0,unit_index),0,0,LV_COORD_MAX,LV_TEXT_FLAG_NONE);
    if(z.x<=space)break;
    unit_index--;
   }
   uf=tx_fit(tx(st_font(0,unit_index),w->zoom[2],unit),unit,w->zoom[2]?space:0,0);
   if(!d->center && !centered)row-=uf->line_height/2;
   l=raw_label(u->screen,unit,x+cx-space/2,y+row,space,uf,d->center?d->legend:d->digits);
   if(!d->center){g->availability=l;g->unit=unit;g->known=-1;}
   lv_obj_set_style_text_align(l,LV_TEXT_ALIGN_CENTER,0);
  }
 }
}
static void st_move(N57Ui *u,N57UserUi *s,StudioDial *g,int valid,float part)
{
 int a,lit,k;lv_area_t o;
 float target=part*g->span;
 if(!valid || g->angle<0 || !u->ease)s->needle_at=target;
 else{float step=(target-s->needle_at)*0.45f;s->needle_at=step<0.5f && step> -0.5f?target:s->needle_at+step;}
 a=valid?g->start+(int)(s->needle_at+0.5f):-1;
 lit=valid?(int)(s->needle_at*g->n/g->span+0.5f):0;
 if(g->availability && !!valid!=g->known){
  g->known=!!valid;lv_label_set_text(g->availability,valid?g->unit:"--");
 }
 if(a==g->angle && lit==g->lit)return;
 lv_obj_get_coords(s->gauge,&o);
 if(g->angle>=0){lv_area_t b=st_pointer(g,o,NULL,g->angle);lv_obj_invalidate_area(s->gauge,&b);}
 if(a>=0){lv_area_t b=st_pointer(g,o,NULL,a);lv_obj_invalidate_area(s->gauge,&b);}
 if(g->d->light && lit!=g->lit){
  int lo=lit<g->lit?lit:g->lit,hi=lit>g->lit?lit:g->lit;
  /* Keep the display's invalidation queue bounded during big jumps. */
  if(hi-lo>6)lv_obj_invalidate(s->gauge);
  else for(k=lo;k<hi;k++){lv_area_t b=st_abs(g->arc[k].box,o);lv_obj_invalidate_area(s->gauge,&b);}
 }
 g->angle=a;g->lit=lit;
}
static const N57Model *st_model;
static const char *st_unit(unsigned id){return id==N57_REGEN?"":unit_text(st_model,id);}
static const char *st_widest(unsigned id,const N57UserUi *s)
{
 static char b[24];int i,two=id==N57_BOOST || (id>=N57_CORR1 && id<=N57_CORR6) || id==N57_LAMBDA1 || id==N57_LAMBDA2 || id==N57_FUEL_LOW;
 snprintf(b,sizeof b,two?"%.2f":id==N57_IGNITION?"%.1f":"%.0f",(double)(-s->min*10>s->max?s->min:s->max));
 for(i=0;b[i];i++)if(b[i]>='0' && b[i]<='9')b[i]='8';
 return b;
}
static void st_card(N57Ui *u,const N57Widget *w,N57UserUi *s,int x,int y,int width,int height)
{
 const Skin *d=&w->style;
 lv_obj_t *p=st_panel(u,d,x,y,width,height),*l;
 int edge=d->frame==1 || d->frame==2?d->border:0;
 int iw=width-2*edge,ih=height-2*edge;
 int pad=iw<140?8:13;
 if(w->kind==N57_W_SHIFT && w->shape && n57_can_draw()){st_track((int)(s-u->widget),p,w,9,9,iw-18,ih-18);return;}
 if(w->kind==N57_W_SHIFT){user_shift(p,s,9,9,iw-18,ih-18);return;}
 if(w->kind==N57_W_TEXT){
  int idx=st_size(d->size,ih>74?4:3);
  const lv_font_t *font=st_font(d->face,idx);lv_point_t z;
  if(w->label[0] || w->zoom[0]){
   const char *t=tx_name(w,0,w->text);font=tx_fit(tx(font,w->zoom[0],t),t,iw-6,ih);
   l=raw_label(p,t,3,(ih-font->line_height)/2,iw-6,font,d->digits);
   lv_obj_set_style_text_align(l,st_align(d),0);return;
  }
  for(;idx>0;idx--){
   lv_txt_get_size(&z,w->text,st_font(d->face,idx),0,0,LV_COORD_MAX,LV_TEXT_FLAG_NONE);
   if(z.x<=iw-6)break;
  }
  font=st_font(d->face,idx);
  l=raw_label(p,w->text,3,(ih-font->line_height)/2,iw-6,font,d->digits);
  lv_obj_set_style_text_align(l,st_align(d),0);return;
 }
 {int bh=w->kind==N57_W_BAR?(w->shape && n57_can_draw()?height>120?20:10:height>120?12:5):0;
  int top=d->label?(height>80?25:20)*(w->zoom[1]>100?w->zoom[1]:100)/100:3;
  int room=ih-top-(bh?bh+6:2),max=room>=52?4:room>=44?3:room>=30?2:room>=22?1:0;
  int idx=st_size(d->size,max);
  if(d->label)st_caption(p,w,pad,height>80?8:3,iw-pad*2,0,0);
  s->font=tx_fit(tx(st_font(d->face,idx),w->zoom[0],"0"),"0",0,w->zoom[0]?room+6:0);
  if(w->zoom[2] && *st_unit(w->signal[0])){ /* the unit apart: the widest value and the unit, together where the text goes */
   const char *unit=st_unit(w->signal[0]);const lv_font_t *uf=tx_fit(tx(st_font(0,idx>2?2:idx),w->zoom[2],unit),unit,(iw-pad*2)/2,room+6);
   int uw=tx_width(uf,unit)+8,vw,left;
   s->font=tx_fit(s->font,st_widest(w->signal[0],s),iw-pad*2-uw,0);vw=tx_width(s->font,st_widest(w->signal[0],s))+2;
   left=pad+(d->align==0?0:d->align==1?(iw-pad*2-vw-uw)/2:iw-pad*2-vw-uw);
   s->split=1;s->value=raw_label(p,"--",left,top+(room-s->font->line_height)/2,vw,s->font,d->digits);
   lv_obj_set_style_text_align(s->value,LV_TEXT_ALIGN_RIGHT,0);
   raw_label(p,unit,left+vw+6,top+(room-s->font->line_height)/2+(s->font->line_height-s->font->base_line)-(uf->line_height-uf->base_line),uw,uf,d->legend);
  }else{
  s->value=raw_label(p,"--",pad,top+(room-s->font->line_height)/2,iw-pad*2,s->font,d->digits);
  lv_obj_set_style_text_align(s->value,st_align(d),0);}
  if(bh && w->shape && n57_can_draw())st_track((int)(s-u->widget),p,w,pad,ih-bh-5,iw-pad*2,bh);
  else if(bh){
   lv_obj_t *b=s->bar=lv_bar_create(p);
   lv_obj_set_pos(b,pad,ih-bh-5);lv_obj_set_size(b,iw-pad*2,bh);
   lv_obj_set_style_bg_color(b,lv_color_hex(SEG_OFF),LV_PART_MAIN);lv_obj_set_style_bg_opa(b,LV_OPA_COVER,LV_PART_MAIN);
   lv_obj_set_style_bg_color(b,lv_color_hex(d->low),LV_PART_INDICATOR);lv_obj_set_style_bg_opa(b,LV_OPA_COVER,LV_PART_INDICATOR);
   lv_obj_set_style_radius(b,1,LV_PART_MAIN);lv_obj_set_style_radius(b,1,LV_PART_INDICATOR);
   lv_bar_set_range(b,0,1000);s->cached=-1;
  }
 }
}
