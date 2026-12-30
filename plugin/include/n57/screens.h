#ifndef N57_SCREENS_H
#define N57_SCREENS_H
/* The screens file (screens.txt) made with the web editor. Format: docs/screens.md.
 * Pure text to structure: no files, no LVGL. The app, its tests and the web editor share this code. */
#include "core.h"
#define N57_SCREENS_BYTES 98304u /* largest file, with the characters that it brings */
#define N57_SCREENS_PLAIN 16384u /* the same without the lines of characters (#L3G), as Live Monitor */
#define N57_NAME 96u             /* a name of the user, UTF-8 */
#define N57_NAMES_BYTES 8192u
#define N57_GLYPHS 320u          /* characters that a file can bring */
#define N57_GLYPH_BYTES 65536u
#define N57_GLYPH_EM 32          /* their size, in pixels */
#define N57_GRID_COLS 12u
#define N57_GRID_ROWS 6u
#define N57_USER_PAGES 8u
#define N57_USER_WIDGETS 12u
#define N57_USER_GAUGES 2u /* per page: the dials are the slowest thing to paint */
#define N57_USER_LISTS 6u
#define N57_USER_VALUES 20u
#define N57_TITLE 24u      /* page titles and texts: ASCII, the fonts of the graphic view have nothing else */
#define N57_LIST_TITLE 48u /* UTF-8, painted by BMW */
enum N57WidgetKind { N57_W_GAUGE, N57_W_NUMBER, N57_W_BAR, N57_W_SHIFT, N57_W_CHART, N57_W_TEXT, N57_W_KINDS };
enum N57ScreensError {
 N57_SCREENS_OK, N57_SCREENS_BIG, N57_SCREENS_HEADER, N57_SCREENS_WORD, N57_SCREENS_SIGNAL,
 N57_SCREENS_NUMBER, N57_SCREENS_PLACE, N57_SCREENS_OVERLAP, N57_SCREENS_RANGE, N57_SCREENS_MANY,
 N57_SCREENS_TITLE, N57_SCREENS_EMPTY, N57_SCREENS_ORDER, N57_SCREENS_ERRORS
};
typedef struct {
 struct N57Style {unsigned char active,shape,sweep,weight,div,sub,light,ramp,pivot,needle,thick,reach,heel,center,face,size,label,ticks,frame,radius,border,align,rim;unsigned low,middle,high,pointer,digits,tick,legend,base,edge;} style;
 unsigned char badge,magnify,panel;unsigned ink[4];
 /* What this element has of its own under a theme (#L3E). bezel, needle: 2, ring: 0, glow: 101 = as the theme.
  * has: a bit per colour given: low, middle, high, light, value, name, frame. */
 struct N57Own {unsigned char active,size,name,unit,scale,bezel,ring,glow,needle,frame,has;unsigned c[7];} own;
 unsigned char kind,x,y,w,h;           /* cells */
 unsigned char count,signal[3];        /* a chart has up to three */
 unsigned char ranged,zoned,colored;   /* 0 = the usual one for the signal */
 unsigned color;                       /* RRGGBB */
 float min,max,zone[2];                /* in the unit on screen; power always in kW */
 char text[N57_TITLE];
 unsigned short label[5];              /* names of the user, in N57Screens.names; 0 = the usual one. Of a panel: its title and rows */
 unsigned char shape;                  /* drawing of the ring of a dial or of a bar, (#L3D); 0 = the usual one */
 /* Of a chart (#L3C): the seconds it covers, the size of its numbers in hundredths (0 = none) and, per curve, its scale:
  * 0 the usual one, 1 as the values go, 2 lo to hi. */
 /* tall (#L3H): the part of the height, in hundredths, that a curve of mode 1 fills, 0 = as usual; thick: its line in pixels, 0 = 2. */
 struct N57Axis {unsigned char active,size,mode[3],tall,thick;unsigned short seconds;float lo[3],hi[3];} axis;
 unsigned char zoom[3];                /* value, name and unit, in hundredths of their usual size; 0 = as usual */
} N57Widget;
typedef struct {
 char title[N57_TITLE];unsigned short label;
 unsigned char panel;
 unsigned char stock,page;             /* stock: the page (enum N57Page) of the app itself */
 unsigned char count;N57Widget widget[N57_USER_WIDGETS];
} N57UserPage;
typedef struct { char title[N57_LIST_TITLE];unsigned short titled; /* the title of the user, when he writes it in other letters */ unsigned char count,signal[N57_USER_VALUES];unsigned short label[N57_USER_VALUES]; } N57UserList;
typedef struct {unsigned width,height,offset,size,colors,col,row,complete;} N57Art;
/* A character that the fonts of the app lack: 4 bits a pixel, without padding. */
typedef struct {unsigned code,at;unsigned char adv,w,h;signed char x,y;} N57Glyph;
typedef struct N57Screens {
 /* Optional look of all the pages (#L3T). c: top, bottom, low, middle, high, accent, light, metal. */
 struct N57Theme {unsigned char active,style,weave,bezel,glow,ring,needle,car;unsigned c[8];unsigned char shape;} theme,night; /* night: optional (#L3N) */
 unsigned signature,logos,pool;N57Art art[8];unsigned char runs[7800];
 unsigned pages,lists;                 /* 0 = keep the ones of the app */
 N57UserPage page[N57_USER_PAGES];
 N57UserList list[N57_USER_LISTS];
 unsigned alerts;double alert[3];      /* bit per alert given: coolant, oil, boost */
 char names[N57_NAMES_BYTES];unsigned names_used;
 unsigned glyphs,ink_used;N57Glyph glyph[N57_GLYPHS];unsigned char ink[N57_GLYPH_BYTES];
} N57Screens;
/* Name of a signal in the file; NULL for those that are never on screen. */
const char *n57_signal_key(unsigned id);
/* 1: the list has letters that the font of BMW may lack, so the app draws it itself. */
int n57_list_drawn(const N57Screens *s,unsigned list);
/* Index of a name, or -1. */
int n57_signal_find(const char *name);
/* 0 = accepted. Otherwise the reason, *line (from 1) where it is, and *out is left empty. */
int n57_screens_parse(const char *text,size_t size,N57Screens *out,unsigned *line);
/* Spanish source text of a reason, translated like every other text of the app. */
const char *n57_screens_error(int code);
/* 1: the file has a day look, so a night one can be chosen. */
/* The values of N57Widget.shape. */
enum {SHAPE_USUAL,SHAPE_BLOCKS,SHAPE_RIBBON,SHAPE_TWIN,SHAPE_LINES,SHAPE_BEADS,SHAPE_GROW,SHAPE_SLANT,SHAPES};
static inline int n57_theme_night(const N57Screens *s){return s && s->theme.active && (s->theme.style!=2 || s->night.active);}
#endif
