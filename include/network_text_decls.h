#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > network_text_decls.h */
#ifndef NETWORK_TEXT_DECLS_H
#define NETWORK_TEXT_DECLS_H

#include "common.h"
#include "netwk_cnfwork.h"

/* net_common_w.tex + 1 and net_common_w.tex2: start_net_screens's code differs when it reaches them
   through the struct. */
extern s32 D_0068C704[], D_0068C740[];
extern u8 **D_005E5C20[];
void set_font_glyph_sizes();
extern u8 **D_005E69A0[];
typedef struct NcmPage {
s16 x;
s16 y;
s16 font;
s16 col;     /* the text colour (MH1's ncm_pos_col_tbl) */
s16 col2;    /* the colour of the % codes */
s16 spacing;
} NcmPage;
extern NcmPage D_005E5E90[]; /* the help pages and their lines, each list ended by a null pointer */
extern NcmPage D_005E69E0[]; /* the same for the short pages */

extern u32 gNetTextColours[];      /* the text colours */
extern char *D_005E6A88[];   /* the slot names ncm_str_disp_sub puts in for %s, %1 and %2 */
extern char D_005F7F88[];    /* "%3d" */
extern char D_005F7F90[];    /* a full-width % */
char *strchr(const char *, int);
char *strncat(char *, const char *, int);
char *strcpy(char *, const char *);
int sprintf(char *, const char *, ...);
void Text_WidenToDoubleByte(u8 *src, u8 *dst);
void set_active_font_cursor_xy_second_entry(s32 x, s32 y);
void set_second_font_clut(s32 clut);
void set_second_font_color(u32 color);
void draw_formatted_default_font_text(const char *fmt, ...);
#ifdef VERSION_F2
extern char D_005F6BB8[];    /* "%v" */
extern char f2_D_005F6BC0[]; /* "%c.%s" */
extern s8 D_006357DC[];      /* the letter %v draws before the dot */
extern char D_006357DD[];    /* and the text after it */
char *strstr(const char *, const char *);
s32 measure_text_width(const u8 *s);
#endif

#endif

#else
/* BOTH GAMES | include > network_text_decls.h */
#ifndef NETWORK_TEXT_DECLS_H
#define NETWORK_TEXT_DECLS_H

#include "common.h"
#include "netwk_cnfwork.h"

/* net_common_w.tex + 1 and net_common_w.tex2: start_net_screens's code differs when it reaches them
   through the struct. */
extern s32 D_0068C704[], D_0068C740[];
extern u8 **D_005E5C20[];
void set_font_glyph_sizes();
extern u8 **D_005E69A0[];
typedef struct NcmPage {
s16 x;
s16 y;
s16 font;
s16 col;     /* the text colour (MH1's ncm_pos_col_tbl) */
s16 col2;    /* the colour of the % codes */
s16 spacing;
} NcmPage;
extern NcmPage D_005E5E90[]; /* the help pages and their lines, each list ended by a null pointer */
extern NcmPage D_005E69E0[]; /* the same for the short pages */

extern u32 D_005E6AA0[];      /* the text colours */
extern char *D_005E6A88[];   /* the slot names ncm_str_disp_sub puts in for %s, %1 and %2 */
extern char D_005F7F88[];    /* "%3d" */
extern char D_005F7F90[];    /* a full-width % */
char *strchr(const char *, int);
char *strncat(char *, const char *, int);
char *strcpy(char *, const char *);
int sprintf(char *, const char *, ...);
void Text_WidenToDoubleByte(u8 *src, u8 *dst);
void set_active_font_cursor_xy_second_entry(s32 x, s32 y);
void set_second_font_clut(s32 clut);
void set_second_font_color(u32 color);
void draw_formatted_default_font_text(const char *fmt, ...);
#ifdef VERSION_F2
extern char D_005F6BB8[];    /* "%v" */
extern char f2_D_005F6BC0[]; /* "%c.%s" */
extern s8 D_006357DC[];      /* the letter %v draws before the dot */
extern char D_006357DD[];    /* and the text after it */
char *strstr(const char *, const char *);
s32 measure_text_width(const u8 *s);
#endif

#endif

#endif
