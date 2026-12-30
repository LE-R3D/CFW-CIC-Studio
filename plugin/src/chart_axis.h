/* The scales of a chart with #L3C: seconds on the screen, numbers of time and of value, and a scale that follows the values. */
typedef struct {int left,top,right,bottom,step,rows,width;const lv_font_t *f;int column[3];} ChartBox; /* in the widget; column: right edge of the numbers of a curve on the left, left edge on the right */
static int ax_joins(const N57Widget *w,unsigned i) /* the earlier curve with the same unit and the same way of choosing the scale */
{
 unsigned j;const N57Definition *a=&n57_definition[w->signal[i]];
 for(j=0;j<i;j++){
  const N57Definition *b=&n57_definition[w->signal[j]];
  if(strcmp(a->unit,b->unit) || w->axis.mode[i]!=w->axis.mode[j])continue;
  if(w->axis.mode[i]==1 || (w->axis.mode[i]==2?w->axis.lo[i]==w->axis.lo[j] && w->axis.hi[i]==w->axis.hi[j]:a->min==b->min && a->max==b->max))return (int)j;
 }
 return (int)i;
}
static float ax_usual(unsigned id,int high)
{
 const N57Definition *d=&n57_definition[id];
 return high?(float)d->max:(float)d->min;
}
static void ax_number(char *b,size_t cap,float v,float step)
{
 int dec=0;float left=step; /* the decimals that the step has, up to two */
 while(dec<2 && step<100){float near=left-(float)(int)(left+0.5f);if(near<0.01f && near>-0.01f)break;left*=10;dec++;}
 if(v<0.0001f && v>-0.0001f)v=0;
 snprintf(b,cap,"%.*f",dec,(double)v);
}
/* A step of 1, 2, 2.5 or 5 and their tens that covers from lo to hi in rows, from a multiple of it. */
static void ax_nice(float *lo,float *hi,int rows)
{
 static const float nice[]={1,2,2.5f,5};float a=*lo,b=*hi,ten=0.01f,step=0,from=0;int i,k;
 for(k=0;k<9;k++,ten*=10)for(i=0;i<4;i++){
  long n;
  step=nice[i]*ten;if(step*(float)rows<b-a)continue;
  n=(long)(a/step);if((float)n*step>a+step*0.001f)n--;
  from=(float)n*step;
  if(from+step*(float)rows>=b-step*0.001f){*lo=from;*hi=from+step*(float)rows;return;}
 }
}
/* From lo to hi with no more room than asked for: a step of two digits, which is less round. unit: the least that the numbers have room for. */
static void ax_close(float *lo,float *hi,int rows,float unit)
{
 float step=(*hi-*lo)/(float)rows,a=*lo;long n;
 while(step/unit>=100)unit*=10;
 n=(long)(a/unit);if((float)n*unit>a)n--;
 a=(float)n*unit;
 n=(long)((*hi-a)/(float)rows/unit);while(a+(float)n*unit*(float)rows<*hi-unit*0.001f)n++;
 if(unit<0.5f && n%10==0)n++; /* the step tells how many decimals the numbers have */
 *lo=a;*hi=a+(float)n*unit*(float)rows;
}
/* Room for the widest number of a curve. */
static int ax_width(const N57Widget *w,unsigned i,const lv_font_t *f)
{
 const N57Definition *d=&n57_definition[w->signal[i]];char b[24];lv_point_t z;int most=0;unsigned k;
 if(w->axis.mode[i]==2)for(k=0;k<=4;k++){
  float all=w->axis.hi[i]-w->axis.lo[i];
  ax_number(b,sizeof b,w->axis.lo[i]+all*(float)k/4,all/4);lv_txt_get_size(&z,b,f,0,0,LV_COORD_MAX,LV_TEXT_FLAG_NONE);if(z.x>most)most=z.x;
 }else{
  if(w->axis.tall && w->axis.mode[i]==1)strcpy(b,d->max>999?"8888":d->max>99?"888.8":d->min<0?"-8.88":"88.88");
  else strcpy(b,d->max>999?"8888":d->max>99?d->min<0?"-888":"888":d->min<0?"-8.8":"88.8");
  lv_txt_get_size(&z,b,f,0,0,LV_COORD_MAX,LV_TEXT_FLAG_NONE);most=z.x;
 }
 return most+2;
}
/* Where everything goes. Also without the objects: the theme paints the grid before. */
static void ax_box(const N57Widget *w,int width,int height,const lv_font_t *base,ChartBox *o)
{
 unsigned i,size=w->axis.size;int all;lv_point_t z;
 for(;;size=size*85u/100u){ /* smaller when the numbers would take more than half of the width */
  o->f=tx_fit(tx(base,size,"0"),"0",0,(height-34)/4);
  for(i=0,all=0;i<w->count && size;i++)if(ax_joins(w,i)==(int)i)all+=ax_width(w,i,o->f)+6;
  if(all<=width/2 || size<48u)break;
 }
 o->width=width;o->top=36;o->left=8;o->right=width-10;o->bottom=height-10;
 for(i=0;i<3;i++)o->column[i]=0;
 if(w->axis.size){
  o->bottom=height-o->f->line_height-4;o->top=30+o->f->line_height/2;
  for(i=w->count;i--;)if(ax_joins(w,i)==(int)i){ /* the first on the left, the others on the right, from the edge inwards */
   int digits=ax_width(w,i,o->f)+6;
   if(i){o->right-=digits;o->column[i]=o->right+6;}else{o->left=8+digits;o->column[0]=o->left-6;}
  }
 }
 o->rows=o->bottom-o->top>=4*(o->f->line_height+2) || !w->axis.size?4:2;
 /* seconds between two numbers of time */
 o->step=w->axis.seconds>=240?60:w->axis.seconds>=90?30:w->axis.seconds>=45?15:10;
 lv_txt_get_size(&z,"-300 s",o->f,0,0,LV_COORD_MAX,LV_TEXT_FLAG_NONE);
 while(w->axis.size && o->step<(int)w->axis.seconds && (o->right-o->left)*o->step/(int)w->axis.seconds<z.x+z.x/2)o->step*=2;
}
static void ax_time(char *b,size_t cap,int s,int step)
{if(!s)strcpy(b,"0");else if(step%60)snprintf(b,cap,"-%d s",s);else snprintf(b,cap,"-%d min",s/60);}
static void ax_labels(lv_obj_t *p,const N57Widget *w,N57UserUi *s,const ChartBox *o,const unsigned *colour,unsigned grey)
{
 unsigned i;int k;
 if(!w->axis.size)return;
 for(i=0;i<w->count;i++)if(s->axis_of[i]==i)for(k=0;k<=o->rows;k++){
  int y=o->bottom-(o->bottom-o->top)*k/o->rows-o->f->line_height/2,left=!i;
  lv_obj_t *l=raw_label(p,"",left?0:o->column[i],y,left?o->column[i]:o->width-o->column[i],o->f,colour[i]);
  if(left)lv_obj_set_style_text_align(l,LV_TEXT_ALIGN_RIGHT,0);
  s->digit[i][k]=l;
 }
 s->marks=(unsigned char)o->rows;
 for(k=0;k<=(int)w->axis.seconds;k+=o->step){
  char b[24];lv_point_t z;int x=o->right-(o->right-o->left)*k/(int)w->axis.seconds;ax_time(b,sizeof b,k,o->step);
  lv_txt_get_size(&z,b,o->f,0,0,LV_COORD_MAX,LV_TEXT_FLAG_NONE);
  if(x-z.x/2<o->left)x=o->left+z.x/2; /* clear of the last number of value */
  if(x+z.x/2>o->right)x=o->right-z.x/2;
  raw_label(p,b,x-z.x/2-1,o->bottom+3,z.x+4,o->f,grey);
 }
}
/* New points: the scales, then their numbers. value: of a curve, i seconds ago. */
static float ax_value(const N57Ui *u,unsigned id,unsigned ago)
{return ago>=u->trace_count?N57_NO_VALUE:u->trace[id][(u->trace_head+N57_HISTORY-1u-ago)%N57_HISTORY];}
static void ax_scale(const N57Ui *u,const N57Model *m,const N57Widget *w,N57UserUi *s)
{
 unsigned i,j,k;
 for(i=0;i<w->count;i++)if(s->axis_of[i]==i){
  unsigned id=w->signal[i];float per=(float)shown(m,id,1),lo=0,hi=0;int rows=s->marks?s->marks:4,first=1,row;
  if(w->axis.mode[i]!=1){lo=w->axis.mode[i]?w->axis.lo[i]:ax_usual(id,0);hi=w->axis.mode[i]?w->axis.hi[i]:ax_usual(id,1);lo*=per;hi*=per;}
  else{
   float least=(float)(n57_definition[id].max-n57_definition[id].min)*(w->axis.tall?0.01f:0.02f)*per;
   for(k=i;k<w->count;k++)if(s->axis_of[k]==i)for(j=0;j<=w->axis.seconds;j++){
    float v=ax_value(u,w->signal[k],j);if(v==N57_NO_VALUE)continue;
    v*=per;if(first || v<lo)lo=v;if(first || v>hi)hi=v;first=0;
   }
   if(first){if(s->hi[i]>s->lo[i])continue;lo=ax_usual(id,0)*per;hi=ax_usual(id,1)*per;}
   else{
    /* It grows at once and gets smaller only when half of it is empty, so it does not dance. */
    if(s->hi[i]>s->lo[i] && lo>=s->lo[i] && hi<=s->hi[i] && ((hi-lo)*(w->axis.tall?133.0f/(float)w->axis.tall:2)>=s->hi[i]-s->lo[i] || s->hi[i]-s->lo[i]<=least*(w->axis.tall?133.0f/(float)w->axis.tall:2.6f)))continue;
    if(hi-lo<least){float mid=(lo+hi)/2;int plus=lo>=0;lo=mid-least/2;hi=mid+least/2;if(plus && lo<0){hi-=lo;lo=0;}}
    if(w->axis.tall){
     float more=(hi-lo)*(100.0f/(float)w->axis.tall-1)/2;int plus=lo>=0;
     lo-=more;hi+=more;if(plus && lo<0){hi-=lo;lo=0;}
     ax_close(&lo,&hi,rows,n57_definition[id].max>999?1:n57_definition[id].max>99?0.1f:0.01f);
    }else ax_nice(&lo,&hi,rows);
   }
  }
  s->lo[i]=lo;s->hi[i]=hi;
  for(row=0;row<=rows && s->marks;row++){
   char b[24];ax_number(b,sizeof b,lo+(hi-lo)*(float)row/(float)rows,(hi-lo)/(float)rows);
   if(s->digit[i][row] && strcmp(lv_label_get_text(s->digit[i][row]),b))lv_label_set_text(s->digit[i][row],b);
  }
 }
}
