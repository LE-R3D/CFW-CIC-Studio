/* A list of the user with letters that the font of BMW may lack (n57_list_drawn): the whole screen, in the look of the pages. Included
 * by ui.c. Lists in Latin letters are rows of the BMW menu, as ever. */
#define LIST_ROWS 7u
#define LIST_TOP 72
/* Its place is kept here: a host of widgets alone may not tell it. */
typedef struct {lv_obj_t *o;const lv_font_t *f;int x,y,w;} ListText;
static struct {lv_obj_t *mark,*thumb;int mark_x,mark_y,thumb_y;ListText head,at,state,name[LIST_ROWS],value[LIST_ROWS],most[LIST_ROWS];const lv_font_t *font,*small;unsigned first;int row,rail;unsigned bright,grey,hot;} ls;
/* Every character can be drawn; a file made by hand may lack some. */
static int list_able(const char *s)
{
 lv_font_glyph_dsc_t d;
 while(*s){uint32_t c=tx_next(&s);if(c>=0x80 && !tx_holder(&th_font_30,c,&d) && !tx_brought(c))return 0;}
 return 1;
}
static void list_ground(lv_event_t *e)
{
 if(lv_event_get_code(e)==LV_EVENT_COVER_CHECK){lv_event_set_cover_res(e,LV_COVER_RES_COVER);return;}
 {
  lv_draw_ctx_t *c=lv_event_get_draw_ctx(e);const lv_area_t *k=c->clip_area;int bw=lv_area_get_width(c->buf_area),y;
  px *out=(px*)c->buf-c->buf_area->y1*bw-c->buf_area->x1;
  int x0=k->x1<0?0:k->x1,y0=k->y1<0?0:k->y1,x1=k->x2>=th.w?th.w-1:k->x2,y1=k->y2>=th.h?th.h-1:k->y2;
  if(!th.base || x1<x0)return;
  for(y=y0;y<=y1;y++)memcpy(out+y*bw+x0,th.base+y*th.w+x0,(size_t)(x1-x0+1)*4);
 }
}
static ListText list_text(N57Ui *u,int x,int y,int w,int align,const lv_font_t *f,unsigned rgb)
{
 ListText t;t.o=raw_label(u->screen,"",x,y,w,f,rgb);t.f=f;t.x=x;t.y=y;t.w=w;
 lv_obj_set_style_text_align(t.o,align?LV_TEXT_ALIGN_RIGHT:LV_TEXT_ALIGN_LEFT,0);return t;
}
/* In its place and in the middle of the row, whatever its font. What does not change is not repainted. */
static void list_put(ListText *t,const char *s,const lv_font_t *f,int middle,unsigned rgb)
{
 if(strcmp(lv_label_get_text(t->o),s)){
  int y;
  f=tx_fit(tx(f,0,s),s,t->w,0);y=middle-f->line_height/2;lv_label_set_text(t->o,s);
  if(t->f!=f){lv_obj_set_style_text_font(t->o,f,0);t->f=f;}
  if(t->y!=y){lv_obj_set_pos(t->o,(lv_coord_t)t->x,(lv_coord_t)y);t->y=y;}
 }
 set_color(t->o,rgb);
}
static const N57UserList *list_of(const N57Model *m)
{return m->screens && m->page-N57_USER_LIST<m->screens->lists?m->screens->list+(m->page-N57_USER_LIST):NULL;}
static void list_build(N57Ui *u,const N57Model *m,const N57UserList *l)
{
 unsigned i,many=l->count>LIST_ROWS;int W=u->width,left=W/20,right=W-left,themed;lv_obj_t *o;const char *title;
 lv_obj_clean(u->screen);tx_open(m);memset(&ls,0,sizeof ls);
 u->user=NULL;memset(u->widget,0,sizeof u->widget);memset(u->values,0,sizeof u->values);memset(u->bars,0,sizeof u->bars);
 memset(u->gauge,0,sizeof u->gauge);memset(u->series,0,sizeof u->series);u->seg_count=u->tabs_n=u->panel_id=0;u->chart=u->fps=u->detail=NULL;
 th.front=NULL;th.stage=NULL;memset(th.dial,0,sizeof th.dial);memset(th.bar,0,sizeof th.bar);
 themed=m->screens->theme.active;
 if(themed && n57_can_draw() && th_ground(u,m)){
  o=lv_obj_create(u->screen);lv_obj_remove_style_all(o);lv_obj_set_size(o,(lv_coord_t)W,(lv_coord_t)u->height);
  lv_obj_clear_flag(o,LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_CLICKABLE);
  lv_obj_add_event_cb(o,list_ground,LV_EVENT_DRAW_MAIN,NULL);lv_obj_add_event_cb(o,list_ground,LV_EVENT_COVER_CHECK,NULL);
 }else if(themed && !n57_can_draw()){th.t=th_look(m);th.w=W;th.h=u->height;th.plain=1;th.root=u->screen;tp_base();}
 else if(themed)th.t=th_look(m);
 ls.font=themed?&th_font_30:&lv_font_montserrat_28;ls.small=themed?&th_font_22:&lv_font_montserrat_20;
 ls.bright=themed?th_ink(TH_WHITE):TEXT;ls.grey=themed?th_ink(TH_GREY):MUTED;ls.hot=themed?th_ink(th.t->c[C_ACCENT]&0xffffffu):HOT;
 ls.row=(u->height-LIST_TOP-16)/(int)LIST_ROWS;
 title=l->titled && list_able(m->screens->names+l->titled)?m->screens->names+l->titled:l->title;
 ls.state=list_text(u,W/2,8,right-W/2-(many?96:0),1,ls.small,ls.grey);
 ls.head=list_text(u,left,8,W/2-left-16,0,ls.font,ls.hot);list_put(&ls.head,title,ls.font,34,ls.hot);
 if(many)ls.at=list_text(u,right-90,8,90,1,ls.small,ls.grey);
 bar(u->screen,left,LIST_TOP-10,right-left,1,themed?th_ink(0x3a424a):LINE);
 ls.mark=lv_obj_create(u->screen);lv_obj_remove_style_all(ls.mark);lv_obj_set_size(ls.mark,(lv_coord_t)(right-left),(lv_coord_t)(ls.row-4));
 ls.mark_x=left;ls.mark_y=ls.thumb_y=LIST_TOP;lv_obj_set_pos(ls.mark,(lv_coord_t)left,LIST_TOP);lv_obj_clear_flag(ls.mark,LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_CLICKABLE);
 lv_obj_set_style_bg_color(ls.mark,lv_color_hex(ls.hot),0);lv_obj_set_style_bg_opa(ls.mark,LV_OPA_20,0);
 lv_obj_set_style_border_color(ls.mark,lv_color_hex(ls.hot),0);lv_obj_set_style_border_width(ls.mark,2,0);lv_obj_set_style_radius(ls.mark,5,0);
 for(i=0;i<LIST_ROWS && i<l->count;i++){
  int y=LIST_TOP+(int)i*ls.row,w=right-left;
  ls.name[i]=list_text(u,left+20,y,w*52/100,0,ls.font,ls.bright);
  ls.most[i]=list_text(u,left+w*54/100,y,w*22/100,1,ls.small,ls.grey);
  ls.value[i]=list_text(u,left+w*77/100,y,w*23/100-20,1,ls.font,ls.bright);
 }
 if(many){
  ls.rail=(int)LIST_ROWS*ls.row-4;
  bar(u->screen,right+14,LIST_TOP,4,ls.rail,themed?th_ink(0x2a3036):PANEL);
  ls.thumb=bar(u->screen,right+14,LIST_TOP,4,ls.rail*(int)LIST_ROWS/(int)l->count,ls.hot);
 }
 u->status=NULL;u->page=m->page;u->detail_id=m->detail;u->redraws++;
}
static void s2_list(N57Ui *u,const N57Model *m,uint32_t now)
{
 static const unsigned watched[]={N57_COOLANT,N57_OIL,N57_BOOST};
 const N57UserList *l=list_of(m);unsigned i,at,alert=n57_alert(m,now);unsigned long key=build_key(m);char b[128],s[160];
 if(!l)return;
 if(u->page!=m->page || u->key!=key){list_build(u,m,l);u->key=key;lv_obj_update_layout(u->screen);}
 at=m->selected<l->count?m->selected:l->count-1u;
 if(at<ls.first)ls.first=at;
 if(at>=ls.first+LIST_ROWS)ls.first=at-LIST_ROWS+1u;
 {int y=LIST_TOP+(int)(at-ls.first)*ls.row;if(ls.mark_y!=y){lv_obj_set_pos(ls.mark,(lv_coord_t)ls.mark_x,(lv_coord_t)y);ls.mark_y=y;}}
 if(ls.thumb){
  int y=LIST_TOP+ls.rail*(int)ls.first/(int)l->count;
  if(ls.thumb_y!=y){lv_obj_set_pos(ls.thumb,(lv_coord_t)(u->width-u->width/20+14),(lv_coord_t)y);ls.thumb_y=y;}
  snprintf(b,sizeof b,"%u / %u",at+1u,(unsigned)l->count);list_put(&ls.at,b,ls.small,34,ls.grey);
 }
 for(i=0;i<LIST_ROWS && i<l->count;i++){
  unsigned k=ls.first+i,id=l->signal[k],j,warn=0;int middle=LIST_TOP+(int)i*ls.row+(ls.row-4)/2;
  const char *own=l->label[k]?m->screens->names+l->label[k]:NULL;
  list_put(&ls.name[i],own && list_able(own)?own:word_name(id),ls.font,middle,ls.bright);
  for(j=0;j<3;j++)if(watched[j]==id && (alert>>j&1u))warn=1;
  if(!n57_valid(m,id,now))strcpy(s,"--");
  else {value_text(m,id,1,b);snprintf(s,sizeof s,id==N57_REGEN?"%s":"%s %s",b,th_unit(m,id));}
  list_put(&ls.value[i],s,ls.font,middle,!strcmp(s,"--")?ls.grey:warn?ls.hot:ls.bright);
  s[0]=0;
  if(m->most && id!=N57_REGEN && m->peak_valid[id]){number_text(id,shown(m,id,m->peaks[id]),b);snprintf(s,sizeof s,"max. %s %s",b,th_unit(m,id));}
  list_put(&ls.most[i],s,ls.small,middle,ls.grey);
 }
 {
  const char *t=!m->available?m->status:alert&1u?"AVISO PERSONAL / refrigerante":alert&2u?"AVISO PERSONAL / aceite":alert?"AVISO PERSONAL / turbo":"";
  list_put(&ls.state,display_text(t,language,b,sizeof b),ls.small,34,alert?ls.hot:ls.grey);
 }
}
