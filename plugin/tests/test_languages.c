/* Every language of the app: each text can be written by the fonts, and the Settings page fits. Host only.
 * test_languages <width> <screens file with a theme> */
#define main run_ui_test
#include "test_ui.c"
#undef main
#include "../src/ui.c"
static void writable(const char *s)
{
 char plain[192];const char *p=s;lv_font_glyph_dsc_t d;unsigned i;
 static const lv_font_t *const fonts[]={&th_font_18,&th_font_22,&th_font_30,&th_font_52};
 while(*p){uint32_t c=tx_next(&p);for(i=0;i<4;i++)if(!tx_holder(fonts[i],c,&d)){printf("no glyph %04lx in %s\n",(unsigned long)c,s);assert(0);}}
 no_accents(s,plain,sizeof plain);assert(*plain || !*s);
 for(p=plain;*p;p++)if((unsigned char)*p>126){printf("not ASCII: %s\n",s);assert(0);}
}
/* The labels of the rows of Settings and the note above the tabs: none is cut. */
static void uncut(lv_obj_t *o)
{
 unsigned i;
 if(lv_obj_check_type(o,&lv_label_class)){
  lv_point_t z;lv_txt_get_size(&z,lv_label_get_text(o),lv_obj_get_style_text_font(o,0),lv_obj_get_style_text_letter_space(o,0),0,LV_COORD_MAX,LV_TEXT_FLAG_NONE);
  if(z.x>lv_obj_get_width(o)){printf("cut in language %u: %s (%d of %d)\n",language,lv_label_get_text(o),z.x,lv_obj_get_width(o));if(!getenv("LIST"))assert(0);}
 }
 for(i=0;i<lv_obj_get_child_cnt(o);i++)uncut(lv_obj_get_child(o,(int)i));
}
int main(int argc,char **argv)
{
 static lv_disp_draw_buf_t buffer;static lv_disp_drv_t drv;static N57Ui ui;static N57Model m;static N57Screens pages;static char text[N57_SCREENS_BYTES+1u];
 lv_disp_t *display;unsigned i,j,k,line,theme;char name[128],b[128];FILE *f;size_t n;const char *status[]={"Sin respuesta de la ECU / poner contacto","Trabajo ECU rechazado / reintentando identificacion","Registro detenido: almacenamiento no disponible"};
 setvbuf(stdout,0,_IONBF,0);assert(argc==3);width=(unsigned)atoi(argv[1]);height=480;
 assert(N57_LANGUAGES==WORDS && N57_LANGUAGES==sizeof translations[0].to/sizeof(char*)+1u);
 for(i=0;i<sizeof translations/sizeof *translations;i++)for(j=0;j<N57_LANGUAGES-1u;j++){assert(translations[i].to[j] && *translations[i].to[j]);writable(translations[i].to[j]);}
 /* A longer text comes before one that it begins with, or it would never be found. */
 for(i=0;i<sizeof translations/sizeof *translations;i++)for(j=0;j<i;j++){size_t len=strlen(translations[j].es);assert(strncmp(translations[i].es,translations[j].es,len) || letter(translations[i].es[len]));}
 for(language=0;language<N57_LANGUAGES;language++){
  writable(n57_language_name[language]);
  for(i=0;i<34;i++){assert(*word_name(i) && strlen(word_name(i))<N57_NAME);writable(word_name(i));}
  assert(*word_name(N57_BATTERY) && strlen(word_name(N57_BATTERY))<N57_NAME);writable(word_name(N57_BATTERY));assert(!*word_name(N57_DPF_DIFF_RAW));
  for(i=0;i<8;i++)for(j=0;j<5;j++){assert(word_block[language][i][j]);writable(word_block[language][i][j]);}
  for(i=0;i<4;i++)writable(word_drive_e[language][i]);
  for(i=0;i<=S2_MEDIA;i++){assert(s2_text[i][language]);writable(s2_text[i][language]);}
  for(i=0;i<2;i++)writable(word_down[language][i]);
 }
 language=N57_GERMAN;assert(!strcmp(no_accents("Größe Öl",b,sizeof b),"Groesse Oel"));language=N57_POLISH;assert(!strcmp(no_accents("ŻÓŁĆ źdźbło",b,sizeof b),"ZOLC zdzblo"));
 language=N57_FRENCH;assert(!strcmp(no_accents("Échappement à 20 \xc2\xb0""C",b,sizeof b),"Echappement a 20 \xc2\xb0""C"));
 pixels=calloc(width*height,4);assert(pixels);lv_init();lv_disp_draw_buf_init(&buffer,pixels,NULL,width*height);
 lv_disp_drv_init(&drv);drv.hor_res=(lv_coord_t)width;drv.ver_res=(lv_coord_t)height;drv.flush_cb=flush;drv.draw_buf=&buffer;drv.direct_mode=1;display=lv_disp_drv_register(&drv);
 f=fopen(argv[2],"rb");assert(f);n=fread(text,1,sizeof text,f);fclose(f);assert(!n57_screens_parse(text,n,&pages,&line) && pages.theme.active);
 for(theme=0;theme<2;theme++){
  assert(!n57_ui_init(&ui,(int)width,(int)height));
  n57_init(&m,1);n57_demo(&m,1000);strcpy(m.identity,"DDE / D73N57B0 N57");m.imported=7;m.set=2;if(theme)m.screens=&pages;
  strcpy(m.screens_note,width<1280?"linea 12, palabra desconocida":"linea 12, encima de otro elemento");for(i=0;i<3;i++)m.limits[i]=2;
  for(k=0;k<=N57_LANGUAGES;k++){
   m.tongue=k;m.cic=2;m.page=N57_SETTINGS;m.selected=15;
   for(j=0;j<3;j++){strcpy(m.status,status[j]);n57_ui_update(&ui,&m,1000);lv_refr_now(display);uncut(ui.screen);if(!theme)fits(ui.screen);
    for(i=0;i<N57_SETTINGS_ITEMS;i++){lv_area_t row,l;if(!ui.settings[i]){assert(!n57_setting_visible(&m,i));continue;}lv_obj_get_coords(ui.settings[i],&row);lv_obj_get_coords(lv_obj_get_child(ui.settings[i],0),&l);assert(l.y1>=row.y1 && l.y2<=row.y2);}}
   n57_language_row(&m,b,sizeof b);{char want[192];assert(has_text(ui.screen,shown_text(b,want,sizeof want)));}
   snprintf(name,sizeof name,"out/preview/settings-%u-%u-%u.ppm",theme,k,width);image(name);
   if(!theme)for(i=N57_DRIVE;i<=N57_DPF;i++){m.page=i;n57_ui_update(&ui,&m,1000);lv_refr_now(display);if(width>=1280)uncut(ui.screen);snprintf(name,sizeof name,"out/preview/language-%u-%u-%u.ppm",i,k,width);image(name);}
  }
  /* The wheel button goes through all of them and back to the one of the CIC. */
  m.page=N57_SETTINGS;m.selected=15;m.tongue=0;for(k=1;k<=N57_LANGUAGES+1u;k++){assert(n57_key(&m,8,1,1)==N57_CMD_NONE);assert(m.tongue==k%(N57_LANGUAGES+1u));}
  {lv_obj_t *blank=lv_obj_create(NULL);lv_scr_load(blank);}
  n57_ui_finish(&ui);
 }
 lv_disp_remove(display);free(pixels);puts("languages: every text can be written, Settings fits OK");return 0;
}
