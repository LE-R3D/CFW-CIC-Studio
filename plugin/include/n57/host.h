#ifndef N57_HOST_H
#define N57_HOST_H
/* What the graphic view asks of the app host beyond the calls of Live Monitor. CFW 0.12.0 has all of them. They are weak: a
 * host with fewer, such as an emulator of the widgets alone, still starts the app and gets the same pages made of
 * widgets (src/s2_plain.h) instead of painted ones. */
#include "lvgl/lvgl.h"
#pragma weak lv_canvas_create
#pragma weak lv_canvas_draw_text
#pragma weak lv_canvas_set_buffer
#pragma weak lv_disp_enable_invalidation
#pragma weak lv_draw_arc
#pragma weak lv_draw_arc_dsc_init
#pragma weak lv_draw_label
#pragma weak lv_draw_label_dsc_init
#pragma weak lv_draw_line
#pragma weak lv_draw_line_dsc_init
#pragma weak lv_draw_rect
#pragma weak lv_draw_rect_dsc_init
#pragma weak lv_draw_triangle
#pragma weak lv_event_get_code
#pragma weak lv_event_get_draw_ctx
#pragma weak lv_event_get_target
#pragma weak lv_event_set_cover_res
#pragma weak lv_font_get_bitmap_fmt_txt
#pragma weak lv_font_get_glyph_dsc_fmt_txt
#pragma weak lv_obj_get_coords
#pragma weak lv_obj_invalidate_area
#pragma weak lv_timer_ready
#pragma weak lv_trigo_sin
static inline int n57_can_draw(void)
{
#ifdef N57_PLAIN
 return 0;
#else
 return lv_canvas_create && lv_canvas_draw_text && lv_canvas_set_buffer && lv_disp_enable_invalidation && lv_draw_arc &&
  lv_draw_arc_dsc_init && lv_draw_label && lv_draw_label_dsc_init && lv_draw_line && lv_draw_line_dsc_init && lv_draw_rect &&
  lv_draw_rect_dsc_init && lv_draw_triangle && lv_event_get_code && lv_event_get_draw_ctx && lv_event_get_target &&
  lv_event_set_cover_res && lv_font_get_bitmap_fmt_txt && lv_font_get_glyph_dsc_fmt_txt && lv_obj_get_coords &&
  lv_obj_invalidate_area && lv_trigo_sin;
#endif
}
#endif
