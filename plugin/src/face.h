/* The face of an LVGL dial (zones, ticks, numbers) never changes while the dial exists, but LVGL works it out again, with
 * its masks, wherever the needle passes. It is kept once drawn: later only that copy, the needle and its hub are drawn. The
 * pixels are the same. Without memory, or on a host that lacks the calls, LVGL draws all of it as before. */
typedef struct {uint32_t *data;int w,h;const lv_meter_indicator_t *needle;unsigned color;} Face;
static const lv_area_t *face_area(const lv_obj_t *o){return &o->coords;}
static void face_needle(lv_obj_t *o,lv_draw_ctx_t *c,const Face *f)
{
 /* as draw_needles() and lv_meter_event() of LVGL 8.3 */
 const lv_meter_indicator_t *n=f->needle;const lv_meter_scale_t *s=n->scale;const lv_area_t *k=face_area(o);
 int pad=lv_obj_get_style_pad_left(o,0)+lv_obj_get_style_border_width(o,0),edge=(k->x2-k->x1+1-2*pad)/2,out,angle;
 int32_t from=s->rotation,to=s->rotation+s->angle_range,v=n->end_value;lv_point_t mid,end;lv_draw_line_dsc_t d;lv_draw_rect_dsc_t r;lv_area_t hub;
 mid.x=(lv_coord_t)(k->x1+pad+edge);mid.y=(lv_coord_t)(k->y1+pad+edge);
 angle=(int)(v>=s->max?to:v<=s->min?from:(v-s->min)*(to-from)/(s->max-s->min)+from);out=edge+s->r_mod+n->type_data.needle_line.r_mod;
 end.x=(lv_coord_t)((lv_trigo_sin((int16_t)(angle+90))*out)/LV_TRIGO_SIN_MAX+mid.x);
 end.y=(lv_coord_t)((lv_trigo_sin((int16_t)angle)*out)/LV_TRIGO_SIN_MAX+mid.y);
 lv_draw_line_dsc_init(&d);d.color=n->type_data.needle_line.color;d.width=(lv_coord_t)n->type_data.needle_line.width;
 d.opa=n->opa>LV_OPA_MAX?LV_OPA_COVER:(lv_opa_t)((LV_OPA_COVER*n->opa)>>8);
 lv_draw_line(c,&d,&mid,&end);
 lv_draw_rect_dsc_init(&r);r.radius=LV_RADIUS_CIRCLE;r.bg_color=lv_color_hex(f->color);r.bg_opa=LV_OPA_COVER;
 hub.x1=(lv_coord_t)(mid.x-8);hub.y1=(lv_coord_t)(mid.y-8);hub.x2=(lv_coord_t)(mid.x+8);hub.y2=(lv_coord_t)(mid.y+8);
 lv_draw_rect(c,&r,&hub);
}
/* Between the frame and the copy, the part that is being drawn. */
static void face_copy(lv_obj_t *o,lv_draw_ctx_t *c,Face *f,int keep)
{
 const lv_area_t *k=face_area(o),*z=c->clip_area,*b=c->buf_area;int bw=b->x2-b->x1+1,y;
 int x0=z->x1>k->x1?z->x1:k->x1,x1=z->x2<k->x2?z->x2:k->x2,y0=z->y1>k->y1?z->y1:k->y1,y1=z->y2<k->y2?z->y2:k->y2;
 if(x1<x0)return;
 for(y=y0;y<=y1;y++){
  uint32_t *screen=(uint32_t*)c->buf+(y-b->y1)*bw+x0-b->x1,*own=f->data+(y-k->y1)*f->w+x0-k->x1;
  memcpy(keep?own:screen,keep?screen:own,(size_t)(x1-x0+1)*4u);
 }
}
static int face_holds(const lv_area_t *in,const lv_area_t *out)
{return in->x1>=out->x1 && in->y1>=out->y1 && in->x2<=out->x2 && in->y2<=out->y2;}
static void face_event(lv_event_t *e)
{
 lv_obj_t *o=lv_event_get_target(e);Face *f=lv_event_get_user_data(e);lv_event_code_t code=lv_event_get_code(e);
 if(code==LV_EVENT_DELETE){free(f->data);free(f);return;}
 if(code==LV_EVENT_COVER_CHECK){
  if(f->data && face_holds(((lv_cover_check_info_t*)e->param)->area,face_area(o))){lv_event_set_cover_res(e,LV_COVER_RES_COVER);e->stop_processing=1;}
  return;
 }
 if(code==LV_EVENT_DRAW_MAIN && f->data){
  lv_draw_ctx_t *c=lv_event_get_draw_ctx(e);
  face_copy(o,c,f,0);face_needle(o,c,f);e->stop_processing=1;return;
 }
 if(code==LV_EVENT_DRAW_PART_BEGIN && !f->data){ /* the face is on the frame and the needle comes now */
  const lv_obj_draw_part_dsc_t *d=lv_event_get_draw_part_dsc(e);const lv_area_t *k=face_area(o);
  if(d && d->part==LV_PART_INDICATOR && d->type==LV_METER_DRAW_PART_NEEDLE_LINE && face_holds(k,d->draw_ctx->clip_area) && face_holds(k,d->draw_ctx->buf_area)){
   f->w=k->x2-k->x1+1;f->h=k->y2-k->y1+1;f->data=malloc((size_t)f->w*(size_t)f->h*4u);
   if(f->data)face_copy(o,d->draw_ctx,f,1);
  }
 }
}
static void face_keep(lv_obj_t *o,const lv_meter_indicator_t *needle,unsigned color)
{
 Face *f;
 if(!n57_can_draw() || !needle || (f=calloc(1,sizeof *f))==NULL)return;
 f->needle=needle;f->color=color;lv_obj_add_event_cb(o,face_event,(lv_event_code_t)(LV_EVENT_ALL|LV_EVENT_PREPROCESS),f);
}
