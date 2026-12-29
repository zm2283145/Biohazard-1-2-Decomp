// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | menus > results > sgltext.c */
/* SINGLE.BIN: the offline mode's text screen (a chapter list, the chapter's pages of text and what has been
   collected), drawn with 2D sprites. Its work (0x320 bytes) is gSglText. Start with init_single_text_screen, which
   sets the work up; run_results_screen (results_f1.c, results_f2.c) then calls the draw_* functions page by page:
   draw_single_item_list_page is the item list page, draw_results_note a note found. get_results_chapter_line and
   get_results_note_text decode the text; draw_single_sprites and draw_single_sprites_one_picture are the sprite
   routines every page uses, and draw_animated_cursor draws the animated cursor. In this folder "facts" are the
   lines of the message table that the list page shows, and "notes" are the entries of newfact.dat. */
#include "common.h"
#include "game.h"
#include "sgltext.h"
#include "options.h"

typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} SpriteQuad;

/* D_00358F00's entry (as GAME.BIN's, gametask.c). */
typedef struct {
    u16 id;
    u8 unk2[10];
} Entry358F00;

#ifdef VERSION_F2
#define NOTES 17
#else
#define NOTES 15
#endif

#ifdef VERSION_F2
SglPicture D_0083A2A0[118] = {
    { 0, 0, 0, 160, 24 },
    { 0, 0, 24, 256, 24 },
    { 0, 0, 48, 160, 24 },
    { 0, 0, 72, 160, 24 },
    { 0, 0, 96, 256, 24 },
    { 0, 0, 120, 96, 24 },
    { 0, 0, 144, 144, 24 },
    { 0, 0, 168, 174, 16 },
    { 0, 0, 184, 64, 16 },
    { 0, 88, 184, 112, 16 },
    { 0, 88, 200, 112, 16 },
    { 0, 0, 200, 16, 24 },
    { 0, 16, 200, 16, 24 },
    { 0, 32, 200, 16, 24 },
    { 0, 216, 120, 32, 24 },
    { 0, 48, 200, 32, 24 },
    { 0, 0, 224, 120, 24 },
    { 0, 64, 184, 16, 16 },
    { 0, 192, 16, 64, 16 },
    { 0, 192, 0, 64, 16 },
    { 0, 224, 48, 32, 24 },
    { 0, 224, 72, 32, 24 },
    { 1, 0, 24, 160, 32 },
    { 1, 0, 24, 16, 32 },
    { 1, 146, 24, 14, 32 },
    { 1, 16, 24, 128, 32 },
    { 1, 0, 0, 80, 24 },
    { 1, 0, 0, 16, 24 },
    { 1, 66, 0, 14, 24 },
    { 1, 16, 0, 48, 24 },
    { 1, 80, 0, 16, 24 },
    { 1, 146, 0, 14, 24 },
    { 1, 96, 0, 48, 24 },
    { 1, 0, 224, 120, 24 },
    { 1, 0, 56, 176, 20 },
    { 1, 0, 56, 16, 20 },
    { 1, 162, 56, 14, 20 },
    { 1, 16, 56, 144, 20 },
    { 1, 0, 80, 176, 19 },
    { 1, 0, 80, 16, 19 },
    { 1, 162, 80, 14, 19 },
    { 1, 16, 80, 144, 19 },
    { 1, 0, 104, 176, 19 },
    { 1, 0, 104, 16, 19 },
    { 1, 162, 104, 14, 19 },
    { 1, 16, 104, 144, 19 },
    { 1, 176, 56, 24, 20 },
    { 1, 176, 80, 24, 19 },
    { 1, 176, 104, 24, 19 },
    { 1, 160, 128, 32, 32 },
    { 1, 160, 160, 32, 32 },
    { 1, 192, 128, 32, 32 },
    { 1, 192, 160, 32, 32 },
    { 1, 224, 0, 32, 97 },
    { 1, 224, 0, 32, 80 },
    { 1, 184, 128, 16, 32 },
    { 1, 184, 160, 16, 32 },
    { 1, 160, 0, 32, 32 },
    { 1, 160, 24, 32, 32 },
    { 1, 192, 0, 32, 32 },
    { 1, 192, 24, 32, 32 },
    { 1, 184, 0, 16, 32 },
    { 1, 184, 24, 16, 32 },
    { 1, 184, 16, 16, 16 },
    { 2, 0, 0, 59, 16 },
    { 2, 41, 0, 18, 16 },
    { 2, 0, 16, 61, 16 },
    { 2, 0, 32, 48, 16 },
    { 2, 0, 48, 51, 16 },
    { 2, 0, 64, 66, 16 },
    { 2, 0, 80, 66, 16 },
    { 2, 41, 80, 25, 16 },
    { 2, 0, 96, 59, 16 },
    { 2, 0, 112, 54, 16 },
    { 2, 0, 128, 52, 16 },
    { 2, 0, 144, 52, 16 },
    { 2, 0, 160, 88, 16 },
    { 2, 112, 160, 141, 24 },
    { 2, 160, 0, 48, 32 },
    { 2, 160, 32, 48, 32 },
    { 2, 160, 64, 48, 32 },
    { 2, 160, 96, 48, 32 },
    { 2, 208, 0, 48, 32 },
    { 2, 208, 32, 48, 32 },
    { 2, 208, 64, 48, 32 },
    { 2, 208, 96, 48, 32 },
    { 2, 0, 176, 40, 16 },
    { 2, 64, 0, 16, 80 },
    { 2, 80, 0, 16, 80 },
    { 2, 96, 0, 16, 80 },
    { 2, 72, 80, 64, 80 },
    { 2, 112, 0, 16, 32 },
    { 2, 128, 0, 16, 32 },
    { 2, 144, 0, 16, 32 },
    { 2, 112, 32, 20, 48 },
    { 2, 140, 32, 20, 48 },
    { 2, 112, 32, 16, 48 },
    { 2, 128, 32, 16, 48 },
    { 2, 144, 32, 16, 48 },
    { 2, 0, 192, 256, 32 },
    { 2, 0, 224, 144, 32 },
    { 3, 64, 0, 32, 16 },
    { 3, 64, 0, 32, 32 },
    { 4, 0, 0, 176, 32 },
    { 4, 0, 80, 208, 176 },
    { 4, 0, 32, 72, 16 },
    { 1, 0, 192, 80, 32 },
    { 1, 112, 192, 80, 32 },
    { 1, 80, 192, 32, 32 },
    { 1, 0, 128, 160, 32 },
    { 1, 0, 128, 32, 32 },
    { 1, 128, 128, 32, 32 },
    { 1, 32, 128, 96, 32 },
    { 1, 0, 160, 160, 32 },
    { 1, 0, 160, 32, 32 },
    { 1, 128, 160, 32, 32 },
    { 1, 32, 160, 96, 32 },
    { 3, 64, 0, 32, 16 },
};
#else
SglPicture D_0083A2A0[118] = {
    { 0, 0, 0, 160, 24 },
    { 0, 0, 24, 256, 24 },
    { 0, 0, 48, 160, 24 },
    { 0, 0, 72, 160, 24 },
    { 0, 0, 96, 256, 24 },
    { 0, 0, 120, 96, 24 },
    { 0, 0, 144, 144, 24 },
    { 0, 0, 168, 174, 16 },
    { 0, 0, 184, 64, 16 },
    { 0, 144, 184, 112, 16 },
    { 0, 144, 200, 112, 16 },
    { 0, 0, 200, 16, 24 },
    { 0, 16, 200, 16, 24 },
    { 0, 32, 200, 16, 24 },
    { 0, 216, 120, 32, 24 },
    { 0, 48, 200, 32, 24 },
    { 0, 0, 224, 120, 24 },
    { 0, 64, 184, 16, 16 },
    { 0, 88, 200, 56, 16 },
    { 0, 88, 184, 56, 16 },
    { 0, 224, 48, 32, 24 },
    { 0, 224, 72, 32, 24 },
    { 1, 0, 24, 160, 32 },
    { 1, 0, 24, 16, 32 },
    { 1, 146, 24, 14, 32 },
    { 1, 16, 24, 128, 32 },
    { 1, 0, 0, 80, 24 },
    { 1, 0, 0, 16, 24 },
    { 1, 66, 0, 14, 24 },
    { 1, 16, 0, 48, 24 },
    { 1, 80, 0, 16, 24 },
    { 1, 146, 0, 14, 24 },
    { 1, 96, 0, 48, 24 },
    { 1, 0, 224, 120, 24 },
    { 1, 0, 56, 176, 20 },
    { 1, 0, 56, 16, 20 },
    { 1, 162, 56, 14, 20 },
    { 1, 16, 56, 144, 20 },
    { 1, 0, 80, 176, 19 },
    { 1, 0, 80, 16, 19 },
    { 1, 162, 80, 14, 19 },
    { 1, 16, 80, 144, 19 },
    { 1, 0, 104, 176, 19 },
    { 1, 0, 104, 16, 19 },
    { 1, 162, 104, 14, 19 },
    { 1, 16, 104, 144, 19 },
    { 1, 176, 56, 24, 20 },
    { 1, 176, 80, 24, 19 },
    { 1, 176, 104, 24, 19 },
    { 1, 160, 128, 32, 32 },
    { 1, 160, 160, 32, 32 },
    { 1, 192, 128, 32, 32 },
    { 1, 192, 160, 32, 32 },
    { 1, 224, 0, 32, 97 },
    { 1, 224, 0, 32, 80 },
    { 1, 184, 128, 16, 32 },
    { 1, 184, 160, 16, 32 },
    { 1, 160, 0, 32, 32 },
    { 1, 160, 24, 32, 32 },
    { 1, 192, 0, 32, 32 },
    { 1, 192, 24, 32, 32 },
    { 1, 184, 0, 16, 32 },
    { 1, 184, 24, 16, 32 },
    { 1, 184, 16, 16, 16 },
    { 2, 0, 0, 59, 16 },
    { 2, 41, 0, 18, 16 },
    { 2, 0, 16, 61, 16 },
    { 2, 0, 32, 48, 16 },
    { 2, 0, 48, 51, 16 },
    { 2, 0, 64, 66, 16 },
    { 2, 0, 80, 66, 16 },
    { 2, 41, 80, 25, 16 },
    { 2, 0, 96, 59, 16 },
    { 2, 0, 112, 54, 16 },
    { 2, 0, 128, 52, 16 },
    { 2, 0, 144, 52, 16 },
    { 2, 0, 160, 88, 16 },
    { 2, 112, 160, 141, 24 },
    { 2, 160, 0, 48, 32 },
    { 2, 160, 32, 48, 32 },
    { 2, 160, 64, 48, 32 },
    { 2, 160, 96, 48, 32 },
    { 2, 208, 0, 48, 32 },
    { 2, 208, 32, 48, 32 },
    { 2, 208, 64, 48, 32 },
    { 2, 208, 96, 48, 32 },
    { 2, 0, 176, 40, 16 },
    { 2, 64, 0, 16, 80 },
    { 2, 80, 0, 16, 80 },
    { 2, 96, 0, 16, 80 },
    { 2, 72, 80, 64, 80 },
    { 2, 112, 0, 16, 32 },
    { 2, 128, 0, 16, 32 },
    { 2, 144, 0, 16, 32 },
    { 2, 112, 32, 20, 48 },
    { 2, 140, 32, 20, 48 },
    { 2, 112, 32, 16, 48 },
    { 2, 128, 32, 16, 48 },
    { 2, 144, 32, 16, 48 },
    { 2, 0, 192, 256, 32 },
    { 2, 0, 224, 144, 32 },
    { 3, 64, 0, 32, 16 },
    { 3, 64, 0, 32, 32 },
    { 4, 0, 0, 176, 32 },
    { 4, 0, 80, 208, 176 },
    { 4, 0, 32, 72, 16 },
    { 1, 0, 192, 80, 32 },
    { 1, 112, 192, 80, 32 },
    { 1, 80, 192, 32, 32 },
    { 1, 0, 128, 160, 32 },
    { 1, 0, 128, 32, 32 },
    { 1, 128, 128, 32, 32 },
    { 1, 32, 128, 96, 32 },
    { 1, 0, 160, 160, 32 },
    { 1, 0, 160, 32, 32 },
    { 1, 128, 160, 32, 32 },
    { 1, 32, 160, 96, 32 },
    { 3, 64, 0, 32, 16 },
};
#endif
SglSprite D_0083A880[2] = {
    { 113, 0, 0, 432, 396, 160, 32 },
    { 16, 0, 0, 455, 401, 112, 24 },
};
#ifdef VERSION_F1_PAL   /* the texts and pictures come in the chosen language */
extern u8 gOptionsLanguage[];
extern char *D_00206A50[];              /* per language, the letters its file names end with */
/* A sprite as three pairs of halfwords (picture, place, size), the way it is copied. */
typedef struct {
    SglPos p[3];
} SpritePairs;
extern SpritePairs D_0072B320;          /* the note's title */
extern SglSprite D_0072B32C[];
extern s32 D_0072B340[];                /* per language, the title's width on the screen */
extern s32 D_0072B360[];                /* and in its picture */
#define NOTE_TITLE 103
#define CURSOR_SPRITES 5
#define TEXT_LENGTH(s) measure_text_width(s)
s32 measure_text_width(const char *s);
char **get_results_page_text(s32 n);
s32 load_event_list_text(void *to);
s32 load_nwfact_text(void *to);
u8 *func_006AF580(void);
void func_006AF590(void);
void func_006AFDE0(s32 n);
#else
#define CURSOR_SPRITES 2
#define TEXT_LENGTH(s) strlen(s)
#endif
extern Entry358F00 D_00358F00[];        /* ends with id 999 */

extern u8 *gOptionsWorkMemory[];            /* (Options) work buffer */
extern SglText *D_003065F4[];       /* (Options) work memory */
extern u8 *D_003065FC[];            /* (Options) work memory */
#ifdef VERSION_F2
extern s32 D_0083B010[8];
#else
s32 D_0083B010[8] = { 0x0, 0x10500, 0x20a00, 0x30f00, 0x35400, 0x45900, 0x0, 0x0 };
#endif            /* where each picture is in result.tex */
extern u8 D_0048BF88[];
extern u8 D_0048C00C[];
extern u8 D_0048C00D[];
extern u8 D_0048C00E[];
extern u8 D_0048C02A[];
#ifdef VERSION_F2
extern char D_0083B600[];
#else
char D_0083B600[] = "data\\rom\\scene\\pit_tex\\result.tex";
#endif           /* "data\rom\scene\pit_tex\result.tex" */
#ifdef VERSION_F2
extern char D_0083B630[];
#else
char D_0083B630[] = "data\\rom\\scene\\item_msg\\evelist.dat";
#endif           /* "data\rom\scene\item_msg\evelist.dat" */
#ifdef VERSION_F2
extern char D_0083B660[];
#else
char D_0083B660[] = "data\\rom\\scene\\item_msg\\spitem.dat";
#endif           /* "data\rom\scene\item_msg\spitem.dat" */
#ifdef VERSION_F2
extern char D_0083B690[];
#else
char D_0083B690[] = "data\\rom\\scene\\item_msg\\newfact.dat";
#endif           /* "data\rom\scene\item_msg\newfact.dat" */
extern SglSprite D_0083ABB8[];
SglSprite D_0083AF00[1] = {
    { 104, 0, 0, 216, 128, 208, 176 },
};
#ifdef VERSION_F2
extern SglSprite D_0083A840[5];
#else
SglSprite D_0083A840[5] = {
    { 0, 0, 0, 88, 24, 200, 24 },
    { 1, 0, 0, 88, 24, 320, 24 },
    { 2, 0, 0, 88, 24, 200, 24 },
    { 3, 0, 0, 88, 24, 200, 24 },
    { 4, 0, 0, 88, 24, 320, 24 },
};
#endif          /* per chapter, its title */
#ifdef VERSION_F2
extern SglSprite D_0083A8B0[22];
#else
SglSprite D_0083A8B0[22] = {
    { 57, 0, 0, 32, 46, 32, 32 },
    { 58, 0, 0, 32, 369, 32, 32 },
    { 59, 0, 0, 576, 46, 32, 32 },
    { 60, 0, 0, 576, 369, 32, 32 },
    { 61, 0, 0, 64, 46, 512, 32 },
    { 62, 0, 0, 64, 369, 512, 32 },
    { 63, 0, 0, 32, 78, 576, 291 },
    { 49, 0, 0, 32, 46, 32, 32 },
    { 50, 0, 0, 32, 369, 32, 32 },
    { 51, 0, 0, 576, 46, 32, 32 },
    { 52, 0, 0, 576, 369, 32, 32 },
    { 53, 0, 0, 32, 78, 32, 97 },
    { 53, 0, 0, 32, 175, 32, 97 },
    { 53, 0, 0, 32, 272, 32, 97 },
    { 53, 0, 1, 576, 78, 32, 97 },
    { 53, 0, 1, 576, 175, 32, 97 },
    { 53, 0, 1, 576, 272, 32, 97 },
    { 55, 0, 0, 64, 46, 512, 32 },
    { 56, 0, 0, 64, 369, 512, 32 },
    { 106, 0, 0, 24, 21, 80, 32 },
    { 107, 0, 0, 536, 21, 80, 32 },
    { 108, 0, 0, 104, 21, 432, 32 },
};
#endif
extern SglSprite D_0083AC30[];
extern SglSprite D_0083AC48[];
#ifdef VERSION_F2
extern SglSprite D_0083AC90[44];
#else
SglSprite D_0083AC90[44] = {
    { 23, 0, 0, 392, 64, 16, 32 },
    { 24, 0, 0, 560, 64, 16, 32 },
    { 25, 0, 0, 408, 64, 152, 32 },
    { 23, 0, 0, 56, 96, 16, 32 },
    { 24, 0, 0, 560, 96, 16, 32 },
    { 25, 0, 0, 72, 96, 488, 32 },
    { 23, 0, 0, 56, 128, 16, 32 },
    { 24, 0, 0, 560, 128, 16, 32 },
    { 25, 0, 0, 72, 128, 488, 32 },
    { 23, 0, 0, 56, 160, 16, 32 },
    { 24, 0, 0, 560, 160, 16, 32 },
    { 25, 0, 0, 72, 160, 488, 32 },
    { 23, 0, 0, 56, 192, 16, 32 },
    { 24, 0, 0, 560, 192, 16, 32 },
    { 25, 0, 0, 72, 192, 488, 32 },
    { 23, 0, 0, 56, 224, 16, 32 },
    { 24, 0, 0, 560, 224, 16, 32 },
    { 25, 0, 0, 72, 224, 488, 32 },
    { 26, 0, 0, 56, 281, 88, 24 },
    { 73, 0, 0, 70, 286, 59, 16 },
    { 35, 0, 0, 56, 307, 16, 20 },
    { 37, 0, 0, 72, 307, 232, 20 },
    { 39, 0, 0, 56, 326, 16, 19 },
    { 41, 0, 0, 72, 326, 232, 19 },
    { 39, 0, 0, 56, 345, 16, 19 },
    { 41, 0, 0, 72, 345, 232, 19 },
    { 43, 0, 0, 56, 364, 16, 19 },
    { 45, 0, 0, 72, 364, 232, 19 },
    { 46, 0, 0, 304, 307, 24, 20 },
    { 47, 0, 0, 304, 326, 24, 19 },
    { 47, 0, 0, 304, 345, 24, 19 },
    { 48, 0, 0, 304, 364, 24, 19 },
    { 37, 0, 0, 328, 307, 232, 20 },
    { 36, 0, 0, 560, 307, 16, 20 },
    { 41, 0, 0, 328, 326, 232, 19 },
    { 40, 0, 0, 560, 326, 16, 19 },
    { 41, 0, 0, 328, 345, 232, 19 },
    { 40, 0, 0, 560, 345, 16, 19 },
    { 45, 0, 0, 328, 364, 232, 19 },
    { 44, 0, 0, 560, 364, 16, 19 },
    { 9, 0, 0, 48, 400, 123, 16 },
    { 8, 0, 0, 192, 400, 70, 16 },
    { 12, 0, 0, 516, 24, 16, 24 },
    { 14, 0, 0, 516, 24, 32, 24 },
};
#endif
extern SglSprite D_0083AEA0[];          /* the arrow up */
extern SglSprite D_0083AEAC[];          /* and down */
extern SglPos D_0083AEC0[];             /* text places: the item share, five items, six facts */
extern u32 D_0023B9A0;
extern u32 D_0023B9A4;
extern u8 D_0048AEA9[];                 /* facts collected */
extern u16 D_0048AC10[];
#ifdef VERSION_F2
extern char D_0083B760[];
#else
char D_0083B760[] = "\222B\220\254\227\246\201@  %3d\201\223";
#endif               /* the item share's format */

u32 strlen(const char *s);
void set_blend_mode(s32 a, s32 b);
void flSetRenderState(s32 state, u32 value);
s32 flReloadTexture();
s32 Sprite2D_DrawTexRectScreen();
s32 Sprite2D_DrawRectScreen();
void draw_single_sprites(SglSprite *s, s32 n, u32 color, s32 opaque);
void draw_single_sprites_one_picture(SglSprite *s, SglPicture *pic, s32 n, u32 color, s32 opaque);
void *memset(void *p, s32 c, u32 n);
void set_current_asset_registry_key(s32 base);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 byNumber);
void lz_decompress_halfwords(u8 *src, u8 *dst);
void rescache_alloc_load_variantA(s32 id, u32 addr);
s32 rescache_lookup_current(s32 id);
void load_item_message_files(s32 which);
void func_001D6CF0(void);
void func_0034BBC0(s32 a);
void draw_menu_backdrop_and_border(void);
void set_font_square_size(s32 size);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_active_font_draw_order(s32 z);
void set_active_font_palette_index(s32 clut);
void set_active_font_packed_rgba(u32 color);
void draw_text_at_cursor(char *s);
char *get_results_note_text(s32 k);
void draw_animated_cursor(void);
u8 func_0034D570(void);
char *func_006AB9D0(u16 id);
char *get_results_chapter_line(s32 chapter, s32 line);
s32 sprintf(char *s, const char *fmt, ...);

#ifndef VERSION_F2
SglSprite D_0083AC30[2] = {
    { 101, 0, 0, 399, 69, 170, 22 },
    { 101, 0, 0, 63, 285, 66, 16 },
};

SglSprite D_0083AEA0[2] = {
    { 20, 0, 0, 566, 96, 32, 24 },
    { 21, 0, 0, 566, 232, 32, 24 },
};

SglPos D_0083AEC0[16] = {
    { 408, 71 },
    { 66, 103 },
    { 66, 135 },
    { 66, 167 },
    { 66, 199 },
    { 66, 231 },
    { 72, 309 },
    { 72, 327 },
    { 72, 346 },
    { 72, 364 },
    { 320, 309 },
    { 320, 327 },
    { 320, 346 },
    { 320, 364 },
    { 0, 0 },
    { 0, 0 },
};
#endif

/* Animated cursor. */
SglSprite D_0083A898[1] __attribute__((aligned(4))) = {
    { 102, 0, 0, 439, 400, 146, 25 },
};

#ifndef VERSION_F2
/* Six horizontal bars on the item list. */
SglSprite D_0083AC48[6] __attribute__((aligned(4))) = {
    { 101, 0, 0, 63, 101, 506, 22 },
    { 101, 0, 0, 63, 133, 506, 22 },
    { 101, 0, 0, 63, 165, 506, 22 },
    { 101, 0, 0, 63, 197, 506, 22 },
    { 101, 0, 0, 63, 229, 506, 22 },
    { 101, 0, 0, 63, 309, 506, 71 },
};
#endif

/* Frame around a collected note. */
SglSprite D_0083AF0C[21] __attribute__((aligned(4))) = {
    { 57, 0, 0, 126, 64, 32, 32 },
    { 58, 0, 0, 126, 336, 32, 32 },
    { 59, 0, 0, 482, 64, 32, 32 },
    { 60, 0, 0, 482, 336, 32, 32 },
    { 61, 0, 0, 158, 64, 326, 32 },
    { 62, 0, 0, 158, 336, 326, 32 },
    { 63, 0, 0, 134, 96, 368, 240 },
    { 49, 0, 0, 126, 64, 32, 32 },
    { 50, 0, 0, 126, 336, 32, 32 },
    { 51, 0, 0, 482, 64, 32, 32 },
    { 52, 0, 0, 482, 336, 32, 32 },
    { 54, 0, 0, 126, 96, 32, 80 },
    { 54, 0, 0, 126, 176, 32, 80 },
    { 54, 0, 0, 126, 256, 32, 80 },
    { 54, 0, 1, 482, 96, 32, 80 },
    { 54, 0, 1, 482, 176, 32, 80 },
    { 54, 0, 1, 482, 256, 32, 80 },
    { 55, 0, 0, 158, 64, 326, 32 },
    { 56, 0, 0, 158, 336, 326, 32 },
    { 103, 0, 0, 232, 96, 176, 32 },
    { 105, 0, 0, 408, 320, 72, 16 },
};

/* Loads the screen's six pictures (result.tex).
   File 1 only. */
void load_result_texture_six_views(void) {
#ifdef VERSION_F1_PAL
    char name[0x100];
#endif
    u8 *buf;
    u8 *unpacked;
    u32 *t;
    s32 i;

    set_current_asset_registry_key(0x2600);
    buf = gOptionsWorkMemory[0];
    unpacked = (u8 *)((u32)buf + 0x100000);     /* match: integer arithmetic */
#ifdef VERSION_F1_PAL
    sprintf(name, D_0083B600, D_00206A50[gOptionsLanguage[0]]);
    if (gfx_decode_image_dispatch(name, buf, 1, 0) != 0) {
#else
    if (gfx_decode_image_dispatch(D_0083B600, buf, 1, 0) != 0) {
#endif
        lz_decompress_halfwords(buf, unpacked);
        for (t = gSglText->tex, i = 0; i < 6; i++, t++) {
            rescache_alloc_load_variantA(i + 0x2600, (u32)(unpacked + D_0083B010[i]));
            *t = rescache_lookup_current(i + 0x2600);
        }
#ifdef VERSION_F1_PAL
        func_006AF590();
        func_006AFDE0(-1);
#else
        D_0048C00E[0] = 0;
        D_0048C00C[0] = 0;
        D_0048C00D[0] = 0;
        D_0048BF88[0] = 0;
        D_0048C02A[0] = 0;
        load_item_message_files(0);
#endif
    }
}

/* Sets the screen up: its work, pictures and the three message files.
   File 1 only. */
void init_single_text_screen(void) {
    s32 n;

    gSglText = D_003065F4[0];
    memset(gSglText, 0, sizeof(SglText));
#ifdef VERSION_F1_PAL
    gSglText->text = (void *)D_003065FC[0];
    n = load_event_list_text(gSglText->text);
    gSglText->notes = (void *)((u8 *)gSglText->text + n);
    load_nwfact_text(gSglText->notes);
    func_001D6CF0();
    load_result_texture_six_views();
    gSglText->unk90 = func_006AF580();
    func_0034BBC0(0);
#else
    load_result_texture_six_views();
    gSglText->text = (void *)D_003065FC[0];
    n = gfx_decode_image_dispatch(D_0083B630, gSglText->text, 1, 0);
    gSglText->unk90 = (u8 *)gSglText->text + n;
    n = gfx_decode_image_dispatch(D_0083B660, gSglText->unk90, 1, 0);
    gSglText->notes = (void *)(gSglText->unk90 + n);
    gfx_decode_image_dispatch(D_0083B690, gSglText->notes, 1, 0);
    func_001D6CF0();
    func_0034BBC0(1);
#endif
}

/* Draws the results screen: its pictures, the share of items found, the five items from the top one
   with the arrows, and the new facts.
   File 1 only. */
void draw_single_item_list_page(void) {
    s32 i;
    s32 place;           /* in D_0083AEC0 */
    s32 x;
    s32 y;
    s32 end;
    s32 factPlace;
    char buf[0x100];
    s32 k;              /* an item, then a fact's index */
    char *line;
    s32 chapter;
#ifdef VERSION_F1_PAL
    char **texts;
#endif

    /* match: this declaration order. */
    flSetRenderState(0x6C, 0);
    draw_single_sprites(D_0083ABB8, 1, 0x30000060, 0);
    draw_menu_backdrop_and_border();
    flSetRenderState(0x6C, 0);
    draw_single_sprites(D_0083ABB8, 1, 0, 0);
    draw_single_sprites(D_0083A8B0, 0x16, 0xFFFFFFFF, 0);
    draw_single_sprites(&D_0083A840[gSglText->chapter], 1, 0xFFFFFFFF, 1);
    draw_single_sprites(D_0083AC30, 2, D_0023B9A0, 0);
    draw_single_sprites(D_0083AC48, 6, D_0023B9A4, 0);
    draw_single_sprites(D_0083AC90, 0x2C, 0xFFFFFFFF, 0);
    draw_animated_cursor();
    set_active_font_draw_order(-2);
    set_active_font_packed_rgba(0x80808080);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
#ifdef VERSION_F1_PAL
    texts = get_results_page_text(0);
    sprintf(buf, D_0083B760, texts[10], func_0034D570());
#else
    sprintf(buf, D_0083B760, func_0034D570());
#endif
    set_active_font_cursor_xy(D_0083AEC0[0].x, D_0083AEC0[0].y);
    draw_text_at_cursor(buf);
    set_font_square_size(0x12);
    i = gSglText->top;
    chapter = gSglText->chapter;
    for (place = 1, end = i + 5; i < end; place++, i++) {
        k = gSglText->items[i];
        if (k == -1) {
            break;
        }
        x = D_0083AEC0[place].x;
        y = D_0083AEC0[place].y;
        line = get_results_chapter_line(chapter, k);
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(line);
    }
    if (gSglText->top != 0) {
        draw_single_sprites(D_0083AEA0, 1, 0xFFFFFFFF, 0);
    }
    if (gSglText->top + 5 < gSglText->nitems) {
        draw_single_sprites(D_0083AEAC, 1, 0xFFFFFFFF, 0);
    }
    set_font_square_size(0x10);
    for (factPlace = 6, k = 0; k < D_0048AEA9[0]; factPlace++, k++) {
        set_active_font_cursor_xy(D_0083AEC0[factPlace].x, D_0083AEC0[factPlace].y);
        draw_text_at_cursor(func_006AB9D0(D_0048AC10[0x11F2 / 2 + k]));
    }
    flSetRenderState(0x6C, 1);
}

/* Line of chapter, decoded into the work's line buffer.
   Both games. */
char *get_results_chapter_line(s32 chapter, s32 line) {
    /* match: the offsets taken first and added to the pointer in turn give the original's registers. */
    s32 off = line * 0x40;
    s32 base = chapter * 0x1000;
    char *src = (char *)gSglText->text;
    char *dst = gSglText->line;
    s32 n;
    s32 i;
    src += base;
    src += off;
    n = strlen(src);

    for (i = 0; i < n; i++) {
        *dst++ = *src++ ^ 0xFF;
    }
    *dst = 0;
    return gSglText->line;
}

/* The x that centres n characters (10 wide) on the 0x280 wide screen.
   Both games. */
static inline s32 Centred(s32 n) {
    return (0x280 - n * 10) / 2;
}

/* Draws the note shown, centred line by line.
   Both games. */
void draw_results_note(void) {
    char line[0x100];
    s32 y;
    char *s;
    s32 n;
#ifdef VERSION_F1_PAL
    SglSprite title;
    s32 v;      /* its width, then its place */
#endif

    flSetRenderState(0x6C, 0);
    draw_single_sprites(D_0083ABB8, 1, 0x30000060, 0);
    draw_single_sprites(D_0083AF00, 1, 0xFFFFFFFF, 0);
    draw_menu_backdrop_and_border();
    flSetRenderState(0x6C, 0);
    draw_single_sprites(D_0083ABB8, 1, 0, 0);
#ifdef VERSION_F1_PAL
    draw_single_sprites(D_0083AF0C, 0x13, 0xFFFFFFFF, 0);
    D_0083A2A0[NOTE_TITLE].w = D_0072B360[gOptionsLanguage[0]];
    *(SpritePairs *)&title = D_0072B320;
    v = D_0072B340[gOptionsLanguage[0]];
    title.w = v;
    v = (0x280 - v) / 2;
    title.x = v;
    draw_single_sprites(&title, 1, 0xFFFFFFFF, 0);
    draw_single_sprites(D_0072B32C, 1, 0xFFFFFFFF, 0);
#elif defined(VERSION_F1_US)
    draw_single_sprites(&D_0083AF00[1], 0x15, 0xFFFFFFFF, 0);
#else
    draw_single_sprites(D_0083AF0C, 0x15, 0xFFFFFFFF, 0);
#endif
    set_active_font_draw_order(-2);
    set_active_font_packed_rgba(0x80808080);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    y = 0x90;
    for (s = get_results_note_text(gSglText->note), n = 0; *s != 0; s++) {
        if (*s == '\n') {
            line[n] = 0;
            set_active_font_cursor_xy(Centred(TEXT_LENGTH(line)), y);
            draw_text_at_cursor(line);
            y += 0x18;
            n = 0;
        } else {
            line[n] = *s;
            n++;
        }
    }
}

/* Note k (below NOTES), decoded into the work's buffer.
   Both games. */
char *get_results_note_text(s32 k) {
    /* match: as in get_results_chapter_line. */
    s32 off;
    char *src;
    char *dst;
    s32 n;
    s32 i;

    if (k < 0 || k > NOTES - 1) {
        return NULL;
    }
    off = k * 0x100;
    src = (char *)gSglText->notes;
    dst = gSglText->buf;
    src += off;
    n = strlen(src);
    for (i = 0; i < n; i++) {
        *dst++ = *src++ ^ 0xFF;
    }
    *dst = 0;
    return gSglText->buf;
}

/* Draws n sprites with their pictures (D_0083A2A0), tinted color (opaque: the other blend); as GAME.BIN's
   ScreenSprites_Draw.
   Both games. */
void draw_single_sprites(SglSprite *s, s32 n, u32 color, s32 opaque) {
    u32 tex;
    SglBox b;
    SpriteQuad q;
    SpriteQuad *qp;
    SglPicture *d;
    s32 i;

    for (i = 0; i < n; i++, s++) {
        if (s->kind == 0) {
            d = &D_0083A2A0[s->id];
#ifdef VERSION_F1_PAL
            qp = &q;
            if (s->id == 1) {   /* the title is wider in one language */
                if (gOptions.language == 1) {
                    d->w = 0xC8;
                } else {
                    d->w = 0xC0;
                }
            }
            tex = gSglText->tex[d->tex];
#else
            tex = gSglText->tex[d->tex];
            qp = &q;   /* match: the local's address is taken here, as the matching code has it; not retried without */
#endif
            if (tex != 0) {
                if (opaque == 0) {
                    set_blend_mode(4, 5);
                } else {
                    set_blend_mode(4, 1);
                }
                flSetRenderState(0x63, 0x10000);
                flSetRenderState(0x6C, 0);
                flReloadTexture(1, &tex);
                flSetRenderState(4, tex);
                qp->x = s->x;
                qp->y = s->y;
                qp->w = s->w;
                qp->h = s->h;
                qp->color = color;
                if (s->flip) {
                    qp->u0 = d->u + d->w - 1;
                    qp->u1 = d->u;
                    qp->v0 = d->v;
                    qp->v1 = d->v + d->h - 1;
                } else {
                    qp->u0 = d->u;
                    qp->u1 = d->u + d->w - 1;
                    qp->v0 = d->v;
                    qp->v1 = d->v + d->h - 1;
                }
                Sprite2D_DrawTexRectScreen(qp);
            }
        } else {
            set_blend_mode(4, 5);
            b.x0 = s->x;
            b.y0 = s->y;
            b.x1 = b.x0 + s->w;
            b.y1 = b.y0 + s->h;
            b.color = color;
            Sprite2D_DrawRectScreen(&b);
        }
    }
}

/* The same with one picture for all of them.
   Both games. */
void draw_single_sprites_one_picture(SglSprite *s, SglPicture *d, s32 n, u32 color, s32 opaque) {
    u32 tex;
    SglBox b;
    SpriteQuad q;
    SpriteQuad *qp;
    s32 i;

    for (i = 0; i < n; i++, s++) {
        if (s->kind == 0) {
            tex = gSglText->tex[d->tex];
            qp = &q;   /* match: the local's address is taken here, as the matching code has it; not retried without */
            if (tex != 0) {
                if (opaque == 0) {
                    set_blend_mode(4, 5);
                } else {
                    set_blend_mode(4, 1);
                }
                flSetRenderState(0x63, 0x10000);
                flSetRenderState(0x6C, 0);
                flReloadTexture(1, &tex);
                flSetRenderState(4, tex);
                qp->x = s->x;
                qp->y = s->y;
                qp->w = s->w;
                qp->h = s->h;
                qp->color = color;
                if (s->flip) {
                    qp->u0 = d->u + d->w - 1;
                    qp->u1 = d->u;
                    qp->v0 = d->v;
                    qp->v1 = d->v + d->h - 1;
                } else {
                    qp->u0 = d->u;
                    qp->u1 = d->u + d->w - 1;
                    qp->v0 = d->v;
                    qp->v1 = d->v + d->h - 1;
                }
                Sprite2D_DrawTexRectScreen(qp);
            }
        } else {
            set_blend_mode(4, 5);
            b.x0 = s->x;
            b.y0 = s->y;
            b.x1 = b.x0 + s->w;
            b.y1 = b.y0 + s->h;
            b.color = color;
            Sprite2D_DrawRectScreen(&b);
        }
    }
}

/* The index of id in D_00358F00; 999 when it is not there (as GAME.BIN's NpcRecord_FindIndex).
   Both games. */
u16 find_single_picture_index(u16 id) {
    u16 r = 999;
    u16 i;
    s32 cur;

    for (i = 0; (cur = D_00358F00[i].id) != 999; i++) {
        if (id == cur) {
            r = i;
            break;
        }
    }
    return r;
}

/* The animated cursor: the next 32-pixel frame of picture 5.
   Both games. */
void draw_animated_cursor(void) {
    SglPicture pic;

    pic.tex = 5;
    pic.u = gSglText->anim;
    pic.v = 0;
    pic.w = 0x20;
    pic.h = 0x20;
    draw_single_sprites_one_picture(D_0083A898, &pic, 1, 0xFF804000, 0);
    draw_single_sprites(D_0083A880, CURSOR_SPRITES, 0xFFFFFFFF, 0);
    gSglText->anim = (gSglText->anim + 1) & 0x1F;
}
