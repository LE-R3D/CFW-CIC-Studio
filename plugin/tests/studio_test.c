/* Host-only test and precision previews. Uses the pinned LVGL SDK, never a vehicle. */
#define main run_upstream_test
#include "test_ui.c"
#undef main
#include <time.h>
/* S2_DRIVE=1: made-up xDrive and timing values, for the pictures. S2_E=<index>: those of an E series. */
static void demo(N57Model *m,uint32_t now)
{
 unsigned i;
 n57_demo(m,now);
 if(getenv("S2_BACK"))n57_sample(m,N57_TORQUE,atof(getenv("S2_BACK"))*(0.75+0.25*((now/100)%5)/4.0),m->sample[N57_RPM].stamp,m->sample[N57_RPM].source); /* the car drives the engine */
 if(!getenv("S2_DRIVE"))return;
 m->drive.mode=getenv("S2_DSC")?atoi(getenv("S2_DSC")):3;m->drive.target=182;m->drive.mask=7;for(i=0;i<3;i++)m->drive.when[i]=now;
 if(getenv("S2_E")){m->drive_e=1;m->drive.vtg=(unsigned)strtoul(getenv("S2_E"),0,16);m->drive.mode=164;m->drive.protection=getenv("S2_CLUTCH")?atoi(getenv("S2_CLUTCH")):2;if(m->drive.vtg==0xad0u||m->drive.vtg==S2_NONE)m->drive.mask=0;}
 m->timing[0]=5.92f;m->timing[1]=15.84f;m->timing[2]=2.94f;m->brake_g=-1.02f;
}
static void run_page(lv_disp_t *display,N57Ui *ui,N57Model *m,unsigned i,unsigned iter,const char *prefix)
{
 char path[256];unsigned k,t=33600,delta=0,peak=0,worst=0;unsigned long total=0;clock_t t0=0;
 static unsigned char snapshot[1280*480*4];
 m->page=i<N57_USER_PAGES?N57_PAGES+i:N57_USER_LIST+i-N57_USER_PAGES;m->most=m->page>=N57_USER_LIST;ui->ease=0;if(getenv("S2_REBUILD"))ui->key=0;
 demo(m,t);n57_tick(m,t);n57_ui_update(ui,m,t);lv_refr_now(display);
 snprintf(path,sizeof path,"out/preview/%s-%u-%u.ppm",prefix,width,i);image(path);
 sent=0;presents=0;
 for(k=0;k<8;k++){n57_ui_update(ui,m,t);lv_refr_now(display);}
 assert(!sent && !presents);
 for(k=0;k<iter;k++){
  clock_t start;
  t+=100;demo(m,t);n57_tick(m,t);sent=0;
  start=clock();n57_ui_update(ui,m,t);lv_refr_now(display);t0+=clock()-start;total+=sent;
  if((k%5)==0){
   unsigned j,changed=0;memcpy(snapshot,pixels,width*height*4);
   lv_obj_invalidate(ui->screen);lv_refr_now(display);
   for(j=0;j<width*height;j++)if(memcmp(snapshot+4*j,pixels+4*j,4)){
    unsigned ch;
    assert(snapshot[4*j+3]==pixels[4*j+3]);
    for(ch=0;ch<3;ch++){
     unsigned err=(unsigned)abs((int)snapshot[4*j+ch]-(int)pixels[4*j+ch]);
     if(err>peak)peak=err;
    }
    changed++;
   }
   if(changed>worst)worst=changed;
   delta+=changed;
  }
 }
 /* LVGL 8 rounds a few subpixel samples differently at the diagonal of a
  * clipped arc. Count every differing pixel, independently bound each
  * colour component and the number affected per comparison. */
 assert(worst<=5 && peak<=8);
 if(iter)printf("%s %u %u frames=%u area=%.3f%% host_us=%.2f diff_px=%u max_px=%u peak_channel=%u\n",prefix,width,i,iter,100.0*total/(iter*width*height),1e6*t0/CLOCKS_PER_SEC/iter,delta,worst,peak);
}
static unsigned children(lv_obj_t *o)
{
 unsigned i,n=lv_obj_get_child_cnt(o),total=n;
 for(i=0;i<n;i++)total+=children(lv_obj_get_child(o,(int)i));
 return total;
}
static void navigate(lv_disp_t *display,N57Ui *ui,N57Model *m,const char *prefix)
{
 unsigned counts[N57_USER_PAGES]={0},i,page=0,count=m->screens->pages,top=0;
 clock_t total=0;double traffic=0;int force=getenv("S2_REBUILD")!=NULL;
 assert(count>1);
 for(i=0;i<count+300u;i++){
  unsigned t=33600+i*150,live;
  clock_t start;
  page=(page+((i/(2*count))%2?count-1:1))%count;
  demo(m,t);n57_tick(m,t);m->page=N57_PAGES+page;
  if(force)ui->key=0;
  sent=presents=0;start=clock();
  n57_ui_update(ui,m,t);lv_refr_now(display);
  if(i>=count){total+=clock()-start;traffic+=sent;}
  if(m->screens->theme.active && i%7==3){ /* what was left alone between two pages is right */
   static unsigned char kept[1280*480*4];memcpy(kept,pixels,width*height*4);
   lv_obj_invalidate(ui->screen);lv_refr_now(display);assert(!memcmp(kept,pixels,width*height*4));
  }
  assert(presents && sent && ui->page==m->page);
  live=children(ui->screen);
  if(counts[page])assert(live==counts[page]);
  counts[page]=live;if(live>top)top=live;
  if(i%20==0)opaque();
 }
 printf("%s %u switches=300 host_ms=%.3f peak_children=%u mean_area=%.3f%% reused=%u\n",prefix,width,1000.0*total/CLOCKS_PER_SEC/300,top,100.*traffic/width/height/300,ui->reused);
}
int main(int argc,char **argv)
{
 static N57Ui ui;static N57Model m;static N57Screens pages;
 static lv_disp_draw_buf_t buffer;static lv_disp_drv_t drv;
 lv_disp_t *display;unsigned i,line;FILE *f;static char text[N57_SCREENS_BYTES+1u];size_t n;
 assert(argc==5);width=(unsigned)atoi(argv[1]);height=480;
 f=fopen(argv[2],"rb");assert(f);n=fread(text,1,sizeof text,f);fclose(f);
 assert(n<sizeof text);
 text[n]=0;
 if(strstr(text,"#CIC1 ")){
  char *position=strstr(text,"#CIC1 ")+6,backup=*position;
  *position='f';assert(n57_screens_parse(text,n,&pages,&line)==N57_SCREENS_RANGE && !pages.pages);
  *position='x';assert(n57_screens_parse(text,n,&pages,&line)==N57_SCREENS_RANGE && !pages.pages);
  *position=backup;
 }
 assert(!n57_screens_parse(text,n,&pages,&line));
 pixels=calloc(width*height,4);assert(pixels);
 lv_init();lv_disp_draw_buf_init(&buffer,pixels,NULL,width*height);
 lv_disp_drv_init(&drv);drv.hor_res=(lv_coord_t)width;drv.ver_res=(lv_coord_t)height;
 drv.flush_cb=flush;drv.draw_buf=&buffer;drv.direct_mode=1;display=lv_disp_drv_register(&drv);assert(display);
 assert(n57_ui_init(&ui,(int)width,(int)height)==0);
 n57_init(&m,1);
 {const char *l=getenv("S2_LANGUAGE");m.cic=l?(unsigned)(*l-'0'):2;} /* the pictures are in French */
 m.night=getenv("S2_NIGHT")!=NULL;
 strcpy(m.identity,"DDE / D73N57B0");m.screens=&pages;
 if(!strcmp(argv[4],"nav"))navigate(display,&ui,&m,argv[3]);
 else{
  for(i=0;i<pages.pages;i++)run_page(display,&ui,&m,i,(unsigned)atoi(argv[4]),argv[3]);
  for(i=0;i<pages.lists;i++)if(n57_list_drawn(&pages,i)){ /* and back to a page */
   m.selected=i*9;run_page(display,&ui,&m,N57_USER_PAGES+i,(unsigned)atoi(argv[4]),argv[3]);
   if(pages.pages)run_page(display,&ui,&m,0,0,"back");
  }
 }
 if(pages.theme.active)printf("%s theme pages=%u memory=%u kB\n",argv[3],ui.painted,ui.painted_kb);
 {lv_obj_t *blank=lv_obj_create(NULL);lv_scr_load(blank);}
 n57_ui_finish(&ui);lv_disp_remove(display);free(pixels);
 return 0;
}
