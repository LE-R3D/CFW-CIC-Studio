/* S2: native runs, precomputed bounds. One non-scrollable drawing object per logo. */
static void s2_draw_mark(lv_event_t *event)
{
 N57UserUi *s=lv_event_get_user_data(event);
 const N57Art *art=s->art;lv_area_t box;lv_draw_rect_dsc_t d;
 lv_draw_ctx_t *c=lv_event_get_draw_ctx(event);unsigned k,col=0,row=0;
 lv_obj_get_coords(lv_event_get_target(event),&box);
 lv_draw_rect_dsc_init(&d);d.bg_opa=LV_OPA_COVER;
 for(k=0;k<art->size;k++){
  unsigned run=s->mark[art->offset+k],next=col+1+(run&31u),which=run>>5;
  if(next>art->width || row>=art->height || which>4)break;
  if(which){
   lv_area_t span;
   span.x1=box.x1+s->xx[col];span.x2=box.x1+s->xx[next]-1;
   span.y1=box.y1+s->yy[row];span.y2=box.y1+s->yy[row+1]-1;
   if(span.y1>c->clip_area->y2)break;
   if(span.x2>=span.x1 && span.y2>=span.y1 && st_hits(c,span)){
    d.bg_color=lv_color_hex(s->ink[which-1]);lv_draw_rect(c,&d,&span);
   }
  }
  col=next;if(col==art->width){row++;col=0;}
 }
}
static void s2_badge(N57Ui *u,const N57Model *m,const N57Widget *w,N57UserUi *s,int x,int y,int W,int H)
{
 const N57Art *a=&m->screens->art[w->badge-1];unsigned i;
 int width=W*w->magnify/100,height=H*w->magnify/100;
 lv_obj_t *o=lv_obj_create(u->screen);lv_obj_remove_style_all(o);
 if((unsigned)width*a->height>(unsigned)height*a->width)width=height*a->width/a->height;
 else height=width*a->height/a->width;
 if(width<1)width=1;
 if(height<1)height=1;
 s->art=a;s->mark=m->screens->runs;memcpy(s->ink,w->ink,sizeof s->ink);
 for(i=0;i<=a->width;i++)s->xx[i]=(i*width+a->width/2)/a->width;
 for(i=0;i<=a->height;i++)s->yy[i]=(i*height+a->height/2)/a->height;
 lv_obj_set_size(o,width,height);lv_obj_set_pos(o,x+(W-width)/2,y+(H-height)/2);
 lv_obj_clear_flag(o,LV_OBJ_FLAG_SCROLLABLE);lv_obj_add_event_cb(o,s2_draw_mark,LV_EVENT_DRAW_MAIN,s);
}
static lv_obj_t *s2_line(lv_obj_t *p,int y,int width,const lv_font_t *font,unsigned rgb)
{
 lv_obj_t *o=raw_label(p,"",5,y,width-10,font,rgb);
 lv_obj_set_style_text_align(o,LV_TEXT_ALIGN_CENTER,0);return o;
}
static void s2_block(N57Ui *u,const N57Widget *w,int x,int y,int W,int H)
{
 unsigned i,accent=w->colored?w->color:0xff973c;
 int rows=w->panel==2?3:4,gap=(H-76)/rows;
 lv_obj_t *p=panel(u->screen,x,y,W,H);
 lv_obj_set_style_border_width(p,0,0);lv_obj_set_style_bg_color(p,lv_color_hex(0x10141c),0);
 bar(p,0,0,W,2,accent);
 u->block[0]=s2_line(p,12,W,st_font(0,1),accent);
 u->read_font=st_font(0,gap>62?2:1);
 for(i=0;i<4;i++){
  int at=46+(int)i*gap;
  if((int)i<rows)bar(p,12,at,W-24,1,0x262e39);else at=0;
  u->block[1+i*2]=s2_line(p,at+gap*28/100-8,W,st_font(0,0),0xa5b5c8);
  u->block[2+i*2]=s2_line(p,at+gap*70/100-u->read_font->line_height/2,W,u->read_font,0xfff6ec);
  if((int)i>=rows){lv_obj_add_flag(u->block[1+i*2],LV_OBJ_FLAG_HIDDEN);lv_obj_add_flag(u->block[2+i*2],LV_OBJ_FLAG_HIDDEN);}
 }
 u->block[9]=s2_line(p,H-23,W,st_font(0,0),0xacbacb);
 u->panel_id=0;
}
/* As set_text, for a text that is already in the right language. */
static void s2_set(lv_obj_t *o,const char *s){if(strcmp(lv_label_get_text(o),s))lv_label_set_text(o,s);}
/* s2_theme.h: with a theme its own fonts and shades, otherwise as before. */
static void th_show(lv_obj_t *o,const lv_font_t *font,unsigned rgb,char text[128]);
static int th_dressed(void),th_rear(void);static const lv_font_t *th_front_font(const N57Ui *u);
static void s2_render_block(N57Ui *u,const N57Model *m,unsigned id,uint32_t now)
{
 const S2Drive *d=&m->drive;unsigned i,ok=0;
 const char *tag="";
 char units[40],val[4][128]={"--","--","--","--"};
 if(id==0||id>8)return;
 if(u->panel_id!=id){
  for(i=0;i<5;i++)s2_set(u->block[i?2*i-1:0],page_word(block_word(id,i,m->drive_e)));
  if(!th_dressed() && u->user)for(i=0;i<u->user->count;i++)if(u->user->widget[i].panel==id){
   const N57Widget *w=u->user->widget+i;unsigned k;
   if(w->zoom[0])u->read_font=tx_fit(tx(u->read_font,w->zoom[0],"0"),"0",0,(u->height-170)/6);
   for(k=0;k<5;k++)if(w->label[k] || (k && w->zoom[1])){
    lv_obj_t *o=u->block[k?2*k-1:0];const char *s=id==2 && m->drive_e && (k==1 || k==3)?lv_label_get_text(o):tx_name(w,k,lv_label_get_text(o));
    const lv_font_t *f=tx_fit(tx(st_font(0,k?0:1),k?w->zoom[1]:0,s),s,lv_obj_get_width(o),0);
    s2_set(o,s);lv_obj_set_style_text_font(o,f,0);
   }
  }
  u->panel_id=id;
 }
 if(id==1||id==3||id==4){
  static const unsigned rows[][4]={{N57_BOOST,N57_OIL,N57_COOLANT,N57_RPM},
   {N57_OIL,N57_COOLANT,N57_IAT,N57_EGT_DPF},{N57_BOOST,N57_MAP,N57_BOOST_TARGET,N57_MAF}};
  const unsigned *keys=rows[id==1?0:id-2];
  for(i=0;i<4;i++)if(n57_valid(m,keys[i],now))value_text(m,keys[i],0,val[i]);
  tag=id==4?S2T(S2_INTAKE):S2T(S2_ENGINE);
 }else if(id==2 && !m->secondary && d->vtg==S2_NONE){val[3][0]=0;tag=page_word(word_drive_e[language][3]);
 }else if(id==2 && m->drive_e){
  unsigned state=(unsigned)d->protection&7,fault=(unsigned)d->protection>>3;
  val[3][0]=0;
  for(i=0;i<3;i++)if((d->mask&(1u<<i)) && now-d->when[i]<=8000u)ok|=1u<<i;
  if(ok&1)snprintf(val[0],128,"%d Nm",d->mode);
  if(ok&2)snprintf(val[1],128,"%d Nm",d->target);
  /* 1 starts, 2 is ready, 3 learns, 4 and 5 have a fault; of the faults, 1 to 5. The others say nothing. */
  if(ok&4){if(fault>5 || !state || state>5)ok&=~4u;else if(fault || state>3)snprintf(val[2],128,"%s %u",page_word(word_drive_e[language][2]),fault?fault:state);else strcpy(val[2],"OK");}
  if(!m->secondary && ok!=7 && d->vtg){snprintf(units,sizeof units,"VTG %04X",d->vtg&0xffffu);tag=units;}
  else tag=ok?S2T(S2_READ_ONLY):m->secondary?S2T(S2_SECONDARY):S2T(S2_NO_SIGNAL);
  ok&=~1u; /* no colour of the DSC */
 }else if(id==2){
  val[3][0]=0;
  for(i=0;i<3;i++)if((d->mask&(1u<<i)) && now-d->when[i]<=8000u)ok|=1u<<i;
  /* Short press of the button, or Sport+: traction (DTC). Long press: off. */
  if(ok&1 && !d->mode)ok&=~1u;
  if(ok&1)strcpy(val[0],d->mode==6?"OFF":d->mode==1 || d->mode==5?"DTC":"ON");
  if(ok&2)snprintf(val[1],128,"%d Nm",d->target);
  if(ok&4)strcpy(val[2],d->protection?S2T(S2_ACTIVE):S2T(S2_INACTIVE));
  /* What is missing and why: the numbers of the units that answered tell whether the list has them. */
  if(!m->secondary && (d->dsc || d->vtg) && !((ok&1) && ((ok&6)==6 || (th_dressed() && th_rear()))))
   {char a[8]="--",b[8]="--";if(d->dsc)snprintf(a,8,"%06X",d->dsc&0xffffffu);if(d->vtg)snprintf(b,8,"%06X",d->vtg&0xffffffu);
    snprintf(units,sizeof units,"ICM %s   VTG %s",a,b);tag=units;}
  else tag=ok?S2T(S2_READ_ONLY):m->secondary?S2T(S2_SECONDARY):S2T(S2_NO_SIGNAL);
 }else if(id==7){
  static const unsigned keys[]={N57_REGEN,N57_SOOT,N57_DPF_DIFF,N57_REGEN_DISTANCE};
  for(i=0;i<4;i++)if(n57_valid(m,keys[i],now))value_text(m,keys[i],0,val[i]);
  tag=S2T(S2_FILTER);
 }else if(id==8){
  if(n57_valid(m,N57_RAIL,now))value_text(m,N57_RAIL,0,val[0]);
  for(i=0;i<3;i++){
   unsigned a=N57_CORR1+2*i;
   char l[128]="--",r[128]="--";
   if(n57_valid(m,a,now))value_text(m,a,1,l);
   if(n57_valid(m,a+1,now))value_text(m,a+1,1,r);
   snprintf(val[i+1],128,"%.12s  /  %.12s",l,r);
  }
  tag=S2T(S2_CORRECTIONS);
 }else if(id==5){
  for(i=0;i<3;i++)if(m->timing[i]>0)snprintf(val[i],128,"%.2f s",(double)m->timing[i]);
  if(m->brake_g<0)snprintf(val[3],128,"%.2f g",(double)m->brake_g);
  tag=m->fast?S2T(S2_BEST):S2T(S2_LAST);
 }else{
  for(i=0;m->screens&&i<m->screens->pages;i++){
   unsigned target=m->screens->page[i].panel;
   if(target==1)strcpy(val[0],"Sport");
   if(target==5)strcpy(val[1],S2T(S2_TIMING));
  }
  strcpy(val[2],S2T(S2_LIST));strcpy(val[3],S2T(S2_MEDIA));
  tag=S2T(S2_BACK);
 }
 for(i=0;i<4;i++){
  lv_obj_t *o=u->block[2+i*2];unsigned rgb=0xfff6ec;
  if(!strcmp(val[i],"--")||!strcmp(val[i],"--  /  --"))rgb=MUTED;
  if(id==2 && !i && (ok&1))rgb=d->mode==6?0xff5a4a:d->mode==1 || d->mode==5?0xffaa47:0x5ce1ab;
  th_show(o,id==2 && i==1 && th_dressed()?th_front_font(u):u->read_font,rgb,val[i]);
 }
 s2_set(u->block[9],tag);
}
