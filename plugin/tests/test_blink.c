/* The rev bar in its red zone, with every way of drawing it: argv: width, file, page, first rpm of the red zone. Page 99: the
 * Driving page of the app, in its presentation 1. Host only. */
#define main run_upstream_test
#include "test_ui.c"
#undef main
static N57Ui ui;static N57Model m;static N57Screens pages;static lv_disp_t *display;
static unsigned char kept[1280*480*4];static unsigned box[4];
static void at(double rpm,uint32_t t)
{
 assert(!n57_sample(&m,N57_RPM,rpm,t,N57_DEMO));n57_ui_update(&ui,&m,t);lv_refr_now(display);
 {static unsigned char part[1280*480*4];memcpy(part,pixels,width*height*4); /* what was drawn again is all that had to be */
  lv_obj_invalidate(ui.screen);lv_refr_now(display);assert(!memcmp(part,pixels,width*height*4));}
}
static unsigned changed(void)
{
 unsigned i,n=0;box[0]=box[1]=9999;box[2]=box[3]=0;
 for(i=0;i<width*height;i++)if(memcmp(kept+4*i,pixels+4*i,4)){unsigned x=i%width,y=i/width;n++;
  if(x<box[0])box[0]=x;
  if(x>box[2])box[2]=x;
  if(y<box[1])box[1]=y;
  if(y>box[3])box[3]=y;}
 return n;
}
/* Pixels that change between the two halves of a blink, 170 ms each, at this engine speed. */
static unsigned blinks(double rpm,uint32_t t)
{
 unsigned n,seen[4];t=t/340*340;at(rpm,t);at(rpm,t+1);memcpy(kept,pixels,width*height*4);
 at(rpm,t+169);assert(!changed());at(rpm,t+170);n=changed();memcpy(seen,box,sizeof box);at(rpm,t+339);assert(changed()==n);at(rpm,t+340);assert(!changed());memcpy(box,seen,sizeof box);return n;
}
int main(int argc,char **argv)
{
 static lv_disp_draw_buf_t buffer;static lv_disp_drv_t drv;static char text[N57_SCREENS_BYTES+1u];
 unsigned line,page,n;double red;FILE *f;size_t size;
 assert(argc==5);width=(unsigned)atoi(argv[1]);height=480;page=(unsigned)atoi(argv[3]);red=atof(argv[4]);
 f=fopen(argv[2],"rb");assert(f);size=fread(text,1,sizeof text,f);fclose(f);assert(!n57_screens_parse(text,size,&pages,&line));
 pixels=calloc(width*height,4);assert(pixels);
 lv_init();lv_disp_draw_buf_init(&buffer,pixels,NULL,width*height);lv_disp_drv_init(&drv);drv.hor_res=(lv_coord_t)width;drv.ver_res=(lv_coord_t)height;
 drv.flush_cb=flush;drv.draw_buf=&buffer;drv.direct_mode=1;display=lv_disp_drv_register(&drv);
 assert(!n57_ui_init(&ui,(int)width,(int)height));ui.ease=0;n57_init(&m,1);strcpy(m.identity,"DDE / D73N57B0");
 if(page==99){m.page=N57_DRIVE;m.layout=1;}else{m.screens=&pages;m.page=N57_PAGES+page;}
 n57_demo(&m,33600);
 assert(!blinks(red-150,34000));
 n=blinks(red+20,35000);assert(n>300);printf("%s page %u, %u wide: %u pixels blink, from %u,%u to %u,%u\n",argv[2],page,width,n,box[0],box[1],box[2],box[3]);
 assert(box[3]-box[1]<120);           /* the bar and nothing else */
 assert(blinks(red-20,36000)>300);  /* no hesitation at the edge */
 assert(!blinks(red-250,37000));assert(!blinks(red-20,38000));
 assert(blinks(5100,39000)>300);
 if(getenv("BLINK_PPM")){at(red+20,34000);image("out/preview/blink-on.ppm");at(red+20,34170);image("out/preview/blink-off.ppm");}
 n57_ui_update(&ui,&m,60000);lv_refr_now(display);memcpy(kept,pixels,width*height*4);
 n57_ui_update(&ui,&m,60170);lv_refr_now(display);assert(!changed()); /* no value, no blinking */
 n57_ui_finish(&ui);return 0;
}
