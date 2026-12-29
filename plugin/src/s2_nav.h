/* Keep objects that represent identical widgets. No cache of framebuffers.
 * If layout context, available signals, language, alert settings or screen version
 * change, n57_ui_update chooses a full rebuild first. */
static unsigned th_tone(unsigned rgb);
static void s2_select_setting(N57Ui *u,unsigned selected)
{
 unsigned i;
 for(i=0;i<N57_SETTINGS_ITEMS;i++)if(u->settings[i] && (i==u->choice || i==selected)){
  lv_obj_t *p=u->settings[i];
  lv_obj_set_style_bg_color(p,lv_color_hex(th_tone(i==selected?SELECT:PANEL)),0);
  set_color(lv_obj_get_child(p,0),th_tone(i==selected?HOT:TEXT));
 }
 u->choice=selected;
}
static void s2_tabs(N57Ui *u,unsigned selected)
{
 unsigned i;
 for(i=0;i<u->tabs_n;i++)if(u->tab_ids[i]==u->page||u->tab_ids[i]==selected){
  int on=u->tab_ids[i]==selected;
  lv_obj_t *p=u->tabs[i],*marker=lv_obj_get_child(p,-1);
  lv_obj_set_style_bg_color(p,lv_color_hex(on?SELECT:BG),0);
  lv_obj_set_style_border_width(p,on?1:0,0);
  set_color(lv_obj_get_child(p,0),on?TEXT:MUTED);
  if(on)lv_obj_clear_flag(marker,LV_OBJ_FLAG_HIDDEN);
  else lv_obj_add_flag(marker,LV_OBJ_FLAG_HIDDEN);
 }
}
/* A panel that another one can take over: as many rows, and none with a name or a size of its own. */
static int s2_shared(const N57Widget *a,const N57Widget *b)
{
 unsigned i;
 if((a->panel==2)!=(b->panel==2))return 0;
 for(i=0;i<5;i++)if(a->label[i]||b->label[i])return 0;
 for(i=0;i<3;i++)if(a->zoom[i]||b->zoom[i])return 0;
 return 1;
}
static int s2_reuse(N57Ui *u,const N57Model *m)
{
 const N57UserPage *old=u->user,*p;
 unsigned i,j,changed=0,past=0,future=0;
 if(!old||!m->screens||m->screens->theme.active||u->detail_id||m->detail||m->page<N57_PAGES||m->page-N57_PAGES>=m->screens->pages)return 0;
 p=m->screens->page+(m->page-N57_PAGES);
 if(p->stock)return 0;
 /* A busy, unrelated layout can invalidate overlapping regions several times.
  * Rebuild it once. Keep the two-dial path and pages with common large areas. */
 if(old->count+p->count>5){
  unsigned keep=0;
  for(i=0;i<old->count&&i<p->count;i++){
   const N57Widget *a=old->widget+i,*b=p->widget+i;
   if(!memcmp(a,b,sizeof *a))keep+=a->w*a->h;
  }
  if(keep<18)return 0;
 }
 for(i=0;i<old->count;i++)if(!u->widget[i].roots||u->widget[i].roots>8)return 0;
 for(i=0;i<old->count;i++){
  N57UserUi *s=u->widget+i;
  const N57Widget *a=old->widget+i,*b=i<p->count?p->widget+i:NULL;
  int same=b&&!memcmp(a,b,sizeof *a);
  if(a->panel&&b&&b->panel&&a->x==b->x&&a->y==b->y&&a->w==b->w&&a->h==b->h&&a->color==b->color&&a->colored==b->colored&&s2_shared(a,b))same=1;
  if(a->kind==N57_W_GAUGE && a->style.active){
   if(past!=future)same=0;
   past++;
  }
  if(b && b->kind==N57_W_GAUGE && b->style.active)future++;
  if(same)continue;
  for(j=0;j<s->roots;j++)lv_obj_del(s->objects[j]);
  memset(s,0,sizeof *s);changed=1;
 }
 s2_tabs(u,m->page);
 if(!changed && p->count==old->count){
  /* The most common path. Only the text rows of the centre change. */
  u->user=p;
 }else{
  lv_obj_del(u->status);user_build(u,m);add_status(u,m);
 }
 u->page=m->page;u->reused++;return 1;
}
