/* Other drawings of the ring of a dial and of a bar (#L3D). Only the painting ahead changes: what a needle or a level costs does not.
 * Included by s2_theme.h. 0 is the drawing of the theme, and never comes here. */
#define TH_FRAC(v) ((v)-(float)(int)(v))
/* A point of the ring: q across it, 0 inside, 1 outside; per: length of the scale there, in pixels; inner, band: radius inside, width of the ring.
 * How much of it is ring, and its two colours. */
static float th_dial_shape(const Theme *t,float turn,float q,float per,float inner,float band,int div,int hot,px *lit,px *dim)
{
 float glow=(float)t->glow/100.0f,n,cell,at=turn,f,e,k=1,shade=0.30f*(1-q),light=0;px L,D;
 switch(t->shape){
 case SHAPE_BLOCKS:case SHAPE_SLANT:
  n=(float)div*(t->shape==SHAPE_BLOCKS?8.0f:6.0f);cell=per/n;f=turn*n+(t->shape==SHAPE_SLANT?(q-0.5f)*0.9f:0);
  if(f<0 || f>=n)return 0;
  at=((float)(int)f+0.5f)/n;f=TH_FRAC(f)*cell;e=cell*0.13f<1.2f?1.2f:cell*0.13f;k=th_cl(f-e+0.5f)*th_cl(cell-e-f+0.5f);
  shade=0.24f*(1-q);light=0.22f*glow*th_cl(1-th_abs(q-0.7f)*4);break;
 case SHAPE_RIBBON:
  e=th_abs(q-0.5f)*2;k=th_cl((0.62f-e)*band*0.5f+0.5f);shade=0.10f;light=0.40f*glow*th_cl(1-e*2.2f);break;
 case SHAPE_TWIN:
  k=th_cl((q-0.70f)*band+0.5f);e=th_cl((0.17f-q)*band+0.5f);k=k>e?k:e;shade=0;light=q>0.5f?0.25f*glow:0;break;
 case SHAPE_LINES:{
  float w=per/(float)(div*50)<3.6f?1.1f:1.5f,major;n=(float)(div*10);
  f=turn*n+0.5f;e=th_abs(TH_FRAC(f)-0.5f)*per/n;f=turn*(float)div+0.5f;major=th_abs(TH_FRAC(f)-0.5f)*per/(float)div;
  k=th_cl(w-e+0.5f)*th_cl((q-0.34f)*band+0.5f);e=th_cl(w+0.7f-major+0.5f);k=k>e?k:e;shade=0;light=0.18f*glow;break;}
 case SHAPE_BEADS:{
  float r;per*=(inner+0.5f*band)/(inner+q*band); /* as many of them at every height of the ring */
  n=(float)(int)(per/(band*0.74f));n=n<6?6:n;cell=per/n;r=cell<band?cell*0.42f:band*0.42f;
  f=turn*n;at=((float)(int)f+0.5f)/n;f=(TH_FRAC(f)-0.5f)*cell;e=(q-0.5f)*band;e=th_sqrt(f*f+e*e);
  k=th_cl(r-e+0.5f);shade=0;light=0.38f*glow*th_cl(1-e/r*1.3f);break;}
 case SHAPE_GROW:
  e=1-(0.14f+0.86f*turn);k=th_cl((q-e)*band+0.5f);shade=0.38f*(1-q);light=0.30f*glow*th_cl(1-(1-q)*band*0.22f);break;
 default:break;
 }
 L=hot?0xff3b22:th_ramp(t,th_cl(at*0.80f+0.20f));D=th_mix(0x0c0e10,L,hot?0.34f:0.20f);
 L=th_mix(L,0,shade);*lit=th_mix(L,t->c[C_HOT],light);*dim=D;return k;
}
/* A bar is taller than the line of the theme, so that its shape can be seen. */
static int th_bar_height(const Theme *t,int usual,int H){int h=H/7;return !t->shape?usual:h<10?10:h>22?22:h;}
static int th_bar_steps(const Theme *t,int w,int h,int usual)
{
 int cell=t->shape==SHAPE_BEADS?h+3:t->shape==SHAPE_LINES?5:h<14?9:h*2/3;
 if(!t->shape)return usual;
 if(t->shape==SHAPE_RIBBON || t->shape==SHAPE_TWIN || t->shape==SHAPE_GROW)return w/2;
 return w/cell<4?4:w/cell;
}
static int th_bar_slant(const Theme *t,int h){return t->shape==SHAPE_SLANT?h*3/5:0;}
/* A point of a bar of w x h: across and down, in pixels. */
static float th_bar_shape(const Theme *t,float x,float y,float w,float h,int steps,float z2,px *lit,px *dim)
{
 float cell=w/(float)steps,at=x/w,k=1,f=TH_FRAC(x/cell)*cell,e,shade=0.34f*y/h,light=0,glow=(float)t->glow/100.0f;px L;
 if(x<0 || x>=w)return 0;
 switch(t->shape){
 case SHAPE_BLOCKS:case SHAPE_SLANT:at=((float)(int)(x/cell)+0.5f)/(float)steps;k=th_cl(f-0.5f)*th_cl(cell-1-f);light=y<2?0.35f:0;break;
 case SHAPE_RIBBON:{ /* a tube of glass */
  float r=h*0.5f,dx=x<r?r-x:x>w-r?x-w+r:0,dy=y-r;k=th_cl(r-th_sqrt(dx*dx+dy*dy)+0.5f);e=(y/h-0.30f)*5;shade=0.45f*y/h;light=0.45f*th_cl(1-e*e);break;}
 case SHAPE_TWIN:e=h*0.24f;k=th_cl(e-y+0.5f)+th_cl(y-(h-e)+0.5f);if(k>1)k=1;shade=0;light=0.2f*glow;break;
 case SHAPE_LINES:{int i=(int)(x/cell);e=i%5?h*0.42f:0;k=th_cl(1.6f-th_abs(f-cell*0.5f))*th_cl(y-e+0.5f);shade=0;light=i%5?0:0.25f;break;}
 case SHAPE_BEADS:{float r=(cell<h?cell:h)*0.5f-0.5f,dx=f-cell*0.5f,dy=y-h*0.5f;at=((float)(int)(x/cell)+0.5f)/(float)steps;e=th_sqrt(dx*dx+dy*dy);k=th_cl(r-e+0.5f);shade=0;light=0.40f*glow*th_cl(1-e/r*1.2f);break;}
 case SHAPE_GROW:e=h*(1-(0.16f+0.84f*at));k=th_cl(y-e+0.5f);shade=0.40f*(y-e)/h;light=y-e<2?0.35f:0;break;
 default:break;
 }
 L=at>z2?0xff3b22:th_ramp(t,0.2f+0.8f*at);*dim=th_mix(0x20262b,L,at>z2?0.30f:0.14f);*lit=th_mix(th_mix(L,0,shade),t->c[C_HOT],light);return k;
}
