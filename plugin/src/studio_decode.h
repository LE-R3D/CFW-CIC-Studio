/* CIC Studio, optional comment extensions. Skip unknown versions. */
static int studio_read(const char *s, N57Widget *w){
 struct N57Style *d=&w->style;unsigned i,v=0;
 unsigned char *field[]={&d->shape,&d->sweep,&d->weight,&d->div,&d->sub,&d->light,&d->ramp,&d->pivot,&d->needle,&d->thick,&d->reach,&d->heel,&d->center,&d->face,&d->size,&d->label,&d->ticks,&d->frame,&d->radius,&d->border,&d->align,&d->rim};
 unsigned *rgb[]={&d->low,&d->middle,&d->high,&d->pointer,&d->digits,&d->tick,&d->legend,&d->base,&d->edge};
 static const unsigned char lo[]={0,0,3,3,2,0,0,15,0,2,82,0,0,0,0,0,0,0,0,1,0,0}, hi[]={4,4,20,8,5,1,2,85,3,14,104,2,2,2,4,2,2,4,18,4,2,2};
 if(w->kind==N57_W_CHART || d->active || strlen(s)!= 98u)return N57_SCREENS_WORD;
 for(i=0;i<sizeof lo;i++){
  char tmp[7]="000000";tmp[4]=*s++;tmp[5]=*s++;
  if(color(tmp,&v)||v<lo[i]||v>hi[i])return N57_SCREENS_RANGE;
  *field[i]=(unsigned char)v;
 }
 for(i=0;i<sizeof rgb/sizeof *rgb;i++){
  char tmp[7];memcpy(tmp,s,6);tmp[6]=0;s+=6;if(color(tmp,rgb[i]))return N57_SCREENS_NUMBER;
 }
 d->active=1;return 0;
}
