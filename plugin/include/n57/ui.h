#ifndef N57_UI_H
#define N57_UI_H
#include "screens.h"
#include "lvgl/lvgl.h"
#include "host.h"
/* A needle between two values of the ECU. It goes at an even speed from one to the next, in the time that they take to come,
 * whatever the number of pictures a second. In parts of the scale. */
typedef struct {int on;float at,aim,from,to;uint32_t start,last,stamp;unsigned span;} N57Glide;
/* How the engine speed moves, to warn before the red zone. rate: rpm per ms; ahead: rpm to add to the last value. */
typedef struct {int on;float value,rate,ahead;uint32_t stamp;} N57Rev;
typedef struct {unsigned on;uint32_t since;} N57Red;
/* What a widget of the user has on the screen (screens.h). */
typedef struct {
 lv_obj_t *objects[8];unsigned roots;
 const N57Art *art;const unsigned char *mark;unsigned ink[4];short xx[241],yy[81];
 lv_obj_t *value,*bar,*gauge,*chart,*seg[24];
 lv_meter_indicator_t *needle;lv_chart_series_t *series[3];const lv_font_t *font;
 float min,max,scale,needle_at;int cached,decimals; /* in the unit on screen; scale: integers of the dial per unit */
 N57Glide glide;
 N57Red red; /* a rev bar in its red zone: it blinks */
 unsigned segments,lit,drawn,every,points,split; /* split: the unit has its own label */
 float lo[3],hi[3];lv_obj_t *digit[3][5];unsigned char axis_of[3],marks; /* a chart with #L3C: scale and numbers of each curve; axis_of: the curve whose scale it shares */
 lv_obj_t *name;const lv_font_t *name_font[2];const char *names[2];float back_from;int back,zero,name_y; /* torque and power below zero (s2_theme.h) */
} N57UserUi;
#define N57_NO_VALUE -1e9f
typedef struct {
 lv_obj_t *tabs[N57_TABS],*settings[N57_SETTINGS_ITEMS],*block[10];
 const lv_font_t *read_font;
 unsigned panel_id,tab_ids[N57_TABS],tabs_n,choice,redraws,reused;
 uint32_t panel_time;
 unsigned painted,painted_kb; /* theme: decorations painted so far, memory held */
 lv_obj_t *screen,*status,*values[N57_SIGNALS],*gauge[2],*chart,*detail,*fps;
 lv_meter_indicator_t *needle[2];
 unsigned gauge_id[2];int dial_min[2],dial_max[2];float dial_scale[2]; /* signal and range of each dial */
 lv_chart_series_t *series[3];
 const lv_font_t *value_fonts[N57_SIGNALS];
 lv_obj_t *bars[N57_SIGNALS]; /* level bars of the Driving presentations */
 float bar_min[N57_SIGNALS],bar_max[N57_SIGNALS];
 lv_obj_t *seg[24]; /* RPM shift lights */
 unsigned seg_count,seg_lit;N57Red seg_red;N57Rev rev;
 unsigned page,detail_id;int width,height;
 unsigned long key,chart_key; /* rebuild / chart refresh only when these change */
 int needle_value[2];
 char fps_text[16];
 N57Glide glide[2];
 unsigned ease; /* 1: needles glide every frame; 0: jump to each sample (slow frames) */ /* eased needle position, value units */
 const N57UserPage *user;N57UserUi widget[N57_USER_WIDGETS]; /* page of the user in front, or NULL */
 float trace[N57_DPF_DIFF_FLT][N57_HISTORY]; /* one value a second, for the charts of the user */
 unsigned trace_head,trace_count,trace_bank,traced;N57Mask trace_mask;uint32_t trace_stamp;
} N57Ui;
int n57_ui_init(N57Ui *ui,int width,int height);
void n57_ui_update(N57Ui *ui,const N57Model *model,uint32_t now);
void n57_ui_fps(N57Ui *ui,unsigned tenths); /* measured overlay frame rate x10 */
void n57_ui_finish(N57Ui *ui);
/* Cells of the pages of the user: left, top, width and height of one, in pixels. */
void n57_ui_grid(const N57Ui *ui,int out[4]);
#endif
