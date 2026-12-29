// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | menus > collection > collection_f1.c */
#include "common.h"
#include "menu_ver.h"
#include "syssave.h"
#include "demopages.h"
#include "options.h"

/* File 1's demo menus: text items drawn with draw_collection_layout_sprites. */

typedef struct {
    s16 id;             /* 0x0: the picture (font entry) */
    s8 kind;            /* 0x2: 0 a picture, else a filled box */
    s8 flip;            /* 0x3: mirrored */
    s16 x;              /* 0x4 */
    s16 y;              /* 0x6 */
    s16 w;              /* 0x8 */
    s16 h;              /* 0xA */
} MenuText;             /* 0xC */

typedef struct {
    s32 tex;            /* 0x0: its texture (rescache id - 0x2600) */
    u16 u, v, w, h;     /* 0x4 */
} MenuFont;             /* 0xC */

typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} Sprite2D;

typedef struct {
    s16 r[4];           /* x0, y0, x1, y1 */
    u32 c[1];
} Box2D;

void draw_collection_layout_sprites(MenuText *t, MenuFont *font, s32 n, u32 color);
s32 rescache_lookup_current(s32 id);
void set_blend_mode(s32 a, s32 b);
void flSetRenderState(s32 cmd, u32 arg);
s32 flReloadTexture(s32 n, s32 *handles);
s32 Sprite2D_DrawTexRectScreen(Sprite2D *s);
s32 Sprite2D_DrawRectScreen();
void create_text_message_unless_suppressed(s32 a, s32 x, s32 y, s32 b, s32 c, const char *text);

MenuFont gCollectionFonts[74] = {
    { 1, 0, 0, 512, 384 },
    { 0, 160, 16, 16, 40 },
    { 0, 176, 16, 48, 40 },
    { 0, 223, 16, 16, 40 },
    { 0, 0, 16, 104, 160 },
    { 0, 104, 16, 8, 160 },
    { 0, 112, 16, 24, 160 },
    { 0, 136, 16, 8, 104 },
    { 0, 144, 16, 8, 104 },
    { 0, 152, 16, 8, 104 },
    { 0, 0, 0, 104, 16 },
    { 0, 136, 0, 80, 12 },
    { 0, 136, 120, 200, 72 },
    { 0, 392, 0, 64, 16 },
    { 0, 256, 80, 128, 40 },
    { 0, 456, 0, 32, 16 },
    { 0, 320, 0, 72, 16 },
    { 0, 320, 16, 80, 16 },
    { 0, 320, 32, 60, 16 },
    { 0, 320, 48, 60, 16 },
    { 0, 320, 64, 60, 16 },
    { 0, 400, 16, 16, 24 },
    { 0, 416, 16, 16, 24 },
    { 0, 432, 16, 16, 24 },
    { 0, 448, 16, 16, 24 },
    { 0, 464, 16, 16, 24 },
    { 0, 480, 16, 16, 24 },
    { 0, 400, 40, 16, 24 },
    { 0, 416, 40, 16, 24 },
    { 0, 432, 40, 16, 24 },
    { 0, 448, 40, 16, 24 },
    { 0, 464, 40, 16, 24 },
    { 0, 384, 80, 16, 88 },
    { 0, 160, 56, 96, 32 },
    { 0, 160, 88, 96, 32 },
    { 0, 384, 48, 16, 16 },
    { 0, 384, 64, 8, 16 },
    { 0, 392, 64, 8, 16 },
    { 0, 400, 64, 8, 16 },
    { 0, 408, 64, 8, 16 },
    { 0, 416, 64, 8, 16 },
    { 0, 424, 64, 8, 16 },
    { 0, 432, 64, 8, 16 },
    { 0, 440, 64, 8, 16 },
    { 0, 448, 64, 8, 16 },
    { 0, 456, 64, 8, 16 },
    { 0, 464, 64, 8, 16 },
    { 0, 384, 48, 16, 16 },
    { 0, 456, 80, 40, 16 },
    { 0, 256, 0, 64, 64 },
    { 0, 400, 96, 16, 16 },
    { 0, 416, 96, 16, 16 },
    { 0, 432, 96, 16, 16 },
    { 0, 446, 96, 16, 16 },
    { 0, 464, 96, 16, 16 },
    { 0, 480, 96, 16, 16 },
    { 0, 496, 96, 16, 16 },
    { 0, 400, 112, 16, 16 },
    { 0, 416, 112, 16, 16 },
    { 0, 432, 112, 16, 16 },
    { 0, 446, 112, 16, 16 },
    { 0, 464, 112, 16, 16 },
    { 0, 480, 112, 16, 16 },
    { 0, 496, 112, 16, 16 },
    { 0, 496, 80, 16, 16 },
    { 0, 480, 40, 32, 32 },
    { 36, 0, 160, 232, 80 },
    { 36, 0, 0, 224, 160 },
    { 0, 448, 80, 8, 8 },
    { 0, 400, 80, 16, 16 },
    { 0, 416, 80, 16, 16 },
    { 0, 432, 80, 16, 16 },
    { 1, 336, 440, 56, 40 },
    { 0, 336, 136, 32, 17 },
};
MenuText gCollectionLayout[126] = {
    { 0, 0, 0, 0, 32, 640, 384 },
    { 1, 0, 0, 0, 32, 144, 40 },
    { 2, 0, 0, 144, 32, 48, 40 },
    { 3, 0, 0, 192, 32, 256, 40 },
    { 2, 0, 1, 448, 32, 48, 40 },
    { 1, 0, 1, 496, 32, 144, 40 },
    { 4, 0, 0, 16, 112, 104, 160 },
    { 5, 0, 0, 120, 112, 480, 160 },
    { 6, 0, 0, 600, 112, 24, 160 },
    { 7, 0, 0, 16, 296, 8, 104 },
    { 8, 0, 0, 24, 296, 360, 104 },
    { 9, 0, 0, 384, 296, 8, 104 },
    { 10, 0, 0, 16, 280, 104, 16 },
    { 12, 0, 0, 424, 328, 200, 72 },
    { 13, 0, 0, 432, 329, 64, 16 },
    { 14, 0, 0, 456, 352, 128, 40 },
    { 15, 0, 0, 576, 368, 32, 16 },
    { 16, 0, 0, 24, 281, 72, 16 },
    { 17, 0, 0, 24, 281, 80, 16 },
    { 18, 0, 0, 24, 281, 56, 16 },
    { 19, 0, 0, 24, 281, 60, 16 },
    { 20, 0, 0, 24, 281, 48, 16 },
    { 0, 0, 0, 560, 360, 16, 24 },
    { 10, 0, 0, 16, 97, 104, 16 },
    { 10, 0, 0, 96, 97, 104, 16 },
    { 10, 0, 0, 176, 97, 104, 16 },
    { 10, 0, 0, 256, 97, 104, 16 },
    { 10, 0, 0, 336, 97, 104, 16 },
    { 16, 0, 0, 24, 97, 72, 16 },
    { 17, 0, 0, 104, 97, 80, 16 },
    { 18, 0, 0, 184, 97, 56, 16 },
    { 19, 0, 0, 264, 97, 60, 16 },
    { 20, 0, 0, 344, 97, 48, 16 },
    { 11, 0, 0, 16, 101, 80, 12 },
    { 11, 0, 0, 96, 101, 80, 12 },
    { 11, 0, 0, 176, 101, 80, 12 },
    { 11, 0, 0, 256, 101, 80, 12 },
    { 11, 0, 0, 336, 101, 80, 12 },
    { 16, 0, 0, 24, 101, 54, 12 },
    { 17, 0, 0, 104, 101, 60, 12 },
    { 18, 0, 0, 184, 101, 42, 12 },
    { 19, 0, 0, 264, 101, 45, 12 },
    { 20, 0, 0, 344, 101, 36, 12 },
    { 47, 0, 0, 24, 117, 16, 16 },
    { 0, 0, 0, 48, 120, 8, 16 },
    { 48, 0, 0, 40, 160, 40, 16 },
    { 0, 0, 0, 72, 176, 8, 16 },
    { 49, 0, 0, 20, 134, 64, 44 },
    { 50, 0, 0, 94, 160, 16, 16 },
    { 50, 0, 1, 530, 160, 16, 16 },
    { 52, 0, 0, 94, 272, 16, 16 },
    { 52, 0, 1, 530, 272, 16, 16 },
    { 51, 0, 0, 110, 160, 420, 16 },
    { 54, 0, 0, 94, 176, 16, 96 },
    { 55, 0, 0, 530, 176, 16, 96 },
    { 53, 0, 0, 110, 272, 420, 16 },
    { 56, 0, 0, 110, 176, 420, 96 },
    { 57, 0, 0, 320, 272, 16, 16 },
    { 57, 0, 1, 568, 272, 16, 16 },
    { 59, 0, 0, 320, 288, 16, 16 },
    { 59, 0, 1, 568, 288, 16, 16 },
    { 58, 0, 0, 336, 272, 232, 16 },
    { 60, 0, 0, 336, 288, 232, 16 },
    { 64, 0, 0, 218, 254, 16, 16 },
    { 50, 0, 0, 44, 96, 16, 16 },
    { 50, 0, 1, 580, 96, 16, 16 },
    { 52, 0, 0, 44, 376, 16, 16 },
    { 52, 0, 1, 580, 376, 16, 16 },
    { 51, 0, 0, 60, 96, 520, 16 },
    { 54, 0, 0, 44, 104, 16, 272 },
    { 55, 0, 0, 580, 104, 16, 272 },
    { 53, 0, 0, 60, 376, 520, 16 },
    { 56, 0, 0, 60, 104, 520, 272 },
    { 66, 0, 0, 336, 112, 228, 108 },
    { 66, 0, 0, 336, 230, 228, 68 },
    { 50, 0, 0, 344, 304, 16, 16 },
    { 50, 0, 1, 584, 304, 16, 16 },
    { 52, 0, 0, 344, 392, 16, 16 },
    { 52, 0, 1, 584, 392, 16, 16 },
    { 51, 0, 0, 360, 304, 224, 16 },
    { 54, 0, 0, 344, 320, 16, 72 },
    { 55, 0, 0, 584, 320, 16, 72 },
    { 53, 0, 0, 360, 392, 224, 16 },
    { 56, 0, 0, 360, 320, 224, 72 },
    { 65, 0, 1, 24, 60, 32, 32 },
    { 65, 0, 0, 584, 60, 32, 32 },
    { 34, 0, 0, 488, 48, 96, 32 },
    { 31, 0, 0, 528, 52, 16, 24 },
    { 67, 0, 0, 96, 144, 224, 160 },
    { 67, 0, 1, 320, 144, 224, 160 },
    { 32, 0, 0, 512, 168, 16, 88 },
    { 64, 0, 1, 372, 169, 16, 16 },
    { 64, 0, 0, 420, 169, 16, 16 },
    { 64, 0, 1, 372, 193, 16, 16 },
    { 64, 0, 0, 420, 193, 16, 16 },
    { 64, 0, 1, 372, 217, 16, 16 },
    { 64, 0, 0, 420, 217, 16, 16 },
    { 64, 0, 1, 372, 241, 16, 16 },
    { 64, 0, 0, 420, 241, 16, 16 },
    { 67, 0, 0, 96, 144, 224, 160 },
    { 67, 0, 1, 320, 144, 224, 160 },
    { 32, 0, 0, 512, 168, 16, 88 },
    { 0, 0, 0, 560, 52, 16, 24 },
    { 68, 0, 0, 0, 0, 8, 8 },
    { 64, 0, 0, 280, 168, 16, 16 },
    { 0, 1, 0, 144, 170, 176, 17 },
    { 70, 0, 0, 136, 264, 16, 16 },
    { 71, 0, 0, 272, 264, 16, 16 },
    { 70, 0, 0, 136, 264, 16, 16 },
    { 71, 0, 0, 272, 264, 16, 16 },
    { 70, 0, 0, 296, 280, 16, 16 },
    { 71, 0, 0, 320, 280, 16, 16 },
    { 70, 0, 0, 136, 264, 16, 16 },
    { 71, 0, 0, 272, 264, 16, 16 },
    { 70, 0, 0, 296, 280, 16, 16 },
    { 71, 0, 0, 320, 280, 16, 16 },
    { 50, 0, 0, 120, 192, 16, 16 },
    { 50, 0, 1, 504, 192, 16, 16 },
    { 52, 0, 0, 120, 232, 16, 16 },
    { 52, 0, 1, 504, 232, 16, 16 },
    { 51, 0, 0, 136, 192, 368, 16 },
    { 54, 0, 0, 120, 208, 16, 24 },
    { 55, 0, 0, 504, 208, 16, 24 },
    { 53, 0, 0, 136, 232, 368, 16 },
    { 56, 0, 0, 136, 208, 368, 24 },
    { 0, 1, 0, 320, 170, 176, 17 },
};     /* the menus' texts */
extern char *gCollectionStrings[];

#ifdef VERSION_F1_PAL
/* The PAL disc keeps the collection's text and prompts per language. */
extern char ***D_0054D560[], ***D_0054D580[], ***D_0054D5A0[];
extern char **D_0054D5C0[], **D_0054D5E0[], **D_0054D600[], **D_0054D620[], **D_0054D640[], **D_0054D660[];
extern MenuText *D_0054D680[];

/* The lines that describe record n.
   PAL File 1 only. */
char **get_record_description(s32 n) {
    return D_0054D560[gOptions.language][n];
}

/* The lines that describe costume n.
   PAL File 1 only. */
char **get_costume_description(s32 n) {
    return D_0054D580[gOptions.language][n];
}

/* The lines that say how costume n is used.
   PAL File 1 only. */
char **get_costume_condition(s32 n) {
    return D_0054D5A0[gOptions.language][n];
}

/* The lines under a costume.
   PAL File 1 only. */
char **get_costume_note(void) {
    return D_0054D5C0[gOptions.language];
}

/* The names of the groups of movies.
   PAL File 1 only. */
static char **get_movie_group_names(void) {
    return D_0054D5E0[gOptions.language];
}

/* The names of the movies.
   PAL File 1 only. */
static char **get_movie_names(void) {
    return D_0054D600[gOptions.language];
}

/* The names of the sound tracks.
   PAL File 1 only. */
char **get_sound_track_names(void) {
    return D_0054D620[gOptions.language];
}

/* The collection's text.
   PAL File 1 only. */
char **get_collection_text(void) {
    return D_0054D640[gOptions.language];
}

/* The files of the prize pictures.
   PAL File 1 only. */
char **get_prize_picture_files(void) {
    return D_0054D660[gOptions.language];
}

/* The prompts' button pictures, from the nth on.
   PAL File 1 only. */
MenuText *get_collection_prompt_sprites(s32 n) {
    return D_0054D680[gOptions.language] + n;
}

#define COLLECTION_TEXT(n) text[n]
#define RECORD_DESCRIPTION(n) get_record_description(n)
#define COSTUME_DESCRIPTION(n) get_costume_description(n)
#define COSTUME_CONDITION(n) get_costume_condition(n)
#define COSTUME_NOTE get_costume_note()
#define MOVIE_GROUP_NAMES get_movie_group_names()
#define MOVIE_NAMES get_movie_names()
#define COLLECTION_BOUGHT get_collection_text()[5]
#define COLLECTION_UNIT get_collection_text()[14]
#define COLLECTION_PROMPTS(n) get_collection_prompt_sprites((n) - 106)
#else
#define COLLECTION_TEXT(n) gCollectionStrings[n]
#define RECORD_DESCRIPTION(n) D_0055F0B0[n]
#define COSTUME_DESCRIPTION(n) D_0055F610[n]
#define COSTUME_CONDITION(n) D_0055F880[n]
#define COSTUME_NOTE D_0055F900
#define MOVIE_GROUP_NAMES D_0055F910
#define MOVIE_NAMES D_0055F930
#define COLLECTION_BOUGHT D_0055FAB4[0]
#define COLLECTION_UNIT D_0055FAD8[0]
#define COLLECTION_PROMPTS(n) &gCollectionLayout[n]
#endif

/* Draws the collection menu's background sprites and its heading text.
   File 1 only. */
void draw_collection_background_and_heading(void *m) {
    draw_collection_layout_sprites(&gCollectionLayout[1], gCollectionFonts, 5, -1);
#ifdef VERSION_F1_PAL
    create_text_message_unless_suppressed(0, 0x140, 0x2A, 1, 0x18, get_collection_text()[0]);
#else
    create_text_message_unless_suppressed(0, 0x140, 0x2A, 1, 0x18, gCollectionStrings[0]);
#endif
}

/* A menu cursor's reset: state 2, step 2, frame 0.
   File 1 only. */
void return_collection_to_interactive(u8 *c) {
    c[1] = 2;
    c[2] = 2;
    c[3] = 0;
}

typedef struct {
    u8 unk0[0xC];
    s32 value;          /* 0xC */
} MenuNum;

/* value as decimal digits (strings 0x15 on), right to left from D_0055CF08's place.
   File 1 only. */
void draw_collection_reward_points_decimal(MenuNum *m) {
    MenuText t = gCollectionLayout[22];
    s32 v;
    s16 *x = &t.x;

    v = m->value;
    if (v < 0) {
        v = 0;
    }
    do {
        t.id = v % 10 + 0x15;
        draw_collection_layout_sprites(&t, gCollectionFonts, 1, -1);
        *x -= 0x10;
        v /= 10;
    } while (v > 0);
}

/* Draws n menu items: pictures from font, or boxes, in color.
   File 1 only. */
void draw_collection_layout_sprites(MenuText *t, MenuFont *font, s32 n, u32 color) {
    s32 tex;
    Box2D b;
    Sprite2D s;
    Sprite2D *sp;
    MenuFont *f;
    s32 i;
    s16 *y0;
    s16 *x1;
    s16 *y1;
    u32 *c;

    for (i = 0, y0 = &b.r[1], x1 = &b.r[2], y1 = &b.r[3], c = &b.c[0]; i < n; i++, t++) {
        if (t->kind == 0) {
            sp = &s;
            f = &font[t->id];
            tex = rescache_lookup_current(f->tex + 0x2600);
            if (tex == 0) {
                continue;
            }
            set_blend_mode(4, 5);
            flSetRenderState(0x63, 0x10000);
            flSetRenderState(0x6C, 0);
            flReloadTexture(1, &tex);
            flSetRenderState(4, tex);
            sp->x = t->x;
            sp->y = t->y;
            sp->w = t->w;
            sp->h = t->h;
            sp->color = color;
            if (t->flip) {
                sp->u0 = f->u + f->w - 1;
                sp->u1 = f->u;
                sp->v0 = f->v;
                sp->v1 = f->v + f->h - 1;
            } else {
                sp->u0 = f->u;
                sp->u1 = f->u + f->w - 1;
                sp->v0 = f->v;
                sp->v1 = f->v + f->h - 1;
            }
            Sprite2D_DrawTexRectScreen(sp);
        } else {
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
            Sprite2D_DrawRectScreen(&b);
        }
    }
}

extern void *D_0023BE40;        /* the demo work */
void stop_three_stream_channels(void);
void request_bank_twelve_sound_by_event(s32 id);

/* Clears the music stream pointer and stops the three stream channels.
   File 1 only. */
void func_0054BFE0(void) {
    D_0023BE40 = NULL;
    stop_three_stream_channels();
}

/* A menu cursor moved by up (4) or down (8) step at a time within 0..max-1; a sound when it moves.
   File 1 only. */
s32 func_0054A700(u16 keys, s32 cur, s32 max, s32 step) {
    s32 old = cur;

    if ((keys & 4) && cur - step >= 0) {
        cur -= step;
    }
    if ((keys & 8) && cur + step < max) {
        cur += step;
    }
    if (cur != old) {
        request_bank_twelve_sound_by_event(2);
    }
    return cur;
}

/* A menu's per-frame step: state D_005A4420[0] 0 runs dispatch_collection_state on it, 1 advances c[1]. */
extern u8 D_005A4420[];
void dispatch_collection_state(u8 *s);
void clear_message_queue(void);

/* Collection menu task: clears the text queue and runs the menu's current state.
   File 1 only. */
void run_collection_menu_task(s8 *c) {
    clear_message_queue();
    switch (D_005A4420[0]) {
    case 0:
        dispatch_collection_state(D_005A4420);
        break;
    case 1:
        c[1]++;
        break;
    }
}

/* A menu's state (D_005A4420; 0x48 bytes): its step and a frame count. */
typedef struct {
    u8 unk0;
    u8 unk1;            /* 0x01: the screen (D_0055FAF0) */
    u8 step;            /* 0x02 */
    u8 sub;             /* 0x03 */
    s8 unk4;            /* 0x04: which list (gRecordLists) */
    s8 unk5;            /* 0x05 */
    s16 unk6;           /* 0x06: the entry picked */
    s16 wait;           /* 0x08: frames left */
    u8 unkA[0xC - 0xA];
    s32 value;          /* 0x0C: the number shown (draw_collection_reward_points_decimal) */
    s16 unk10;          /* 0x10: the first entry of the page shown */
    s16 unk12;          /* 0x12: frames left (stops at 0) */
    u8 unk14[4];
    s32 low;            /* 0x18: value counts down to this */
    s32 rate;           /* 0x1C */
    s16 unk20;          /* 0x20: the pages in all the records seen (build_purchased_picture_page_counts) */
    s16 unk22;          /* 0x22: the page shown, among those */
    s16 unk24;          /* 0x24: the record shown */
    s16 unk26;          /* 0x26: its page */
    s8 unk28;           /* 0x28: the record list picked */
    s8 unk29;           /* 0x29: its record */
    s8 unk2A;           /* 0x2A: the first list shown */
    s8 unk2B;           /* 0x2B: the first record shown */
    s8 unk2C;           /* 0x2C: lists */
    s8 cursor;          /* 0x2D: unk6's line among the ones shown */
    s8 first;           /* 0x2E: the first line shown */
    s8 lines;           /* 0x2F */
    u8 unk30[0x35 - 0x30];
    s8 unk35;           /* 0x35 */
    u8 unk36;           /* 0x36: the points didn't cover a record */
    u8 unk37[2];
    s8 unk39;           /* 0x39: the picked line is not lit */
    s8 unk3A;           /* 0x3A: a record was bought */
    u8 unk3B;
    s32 music;          /* 0x3C: the menu's movie runs */
    s32 frames;         /* 0x40 */
    s32 paused;         /* 0x44 */
} MenuState;            /* 0x48 */

/* An entry of the records lists (0x14 bytes). */
typedef struct {
    s8 who;             /* 0x00: -1: all three */
    u8 unk1;
    u16 bit;            /* 0x02: its flag */
    s32 cost;           /* 0x04: the points to buy it */
    u8 unk8[0x10 - 8];
    u16 id;             /* 0x10 */
    u8 unk12[2];
} RecordEntry;

typedef struct {
    u16 id;
    u16 unk2;
} RecordLine;

extern u32 D_00305E54[][8];             /* gSystemSave.seen */
extern s32 gMenuPad[];                /* buttons pressed */
RecordEntry D_0055BEF0[16] = {
    { 0, 0, 0x9B, 1000, { 0x9E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 1, { 0x00, 0x00 } },
    { 0, 0, 0x9C, 1000, { 0x9F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 2, { 0x00, 0x00 } },
    { 0, 0, 0x9D, 1000, { 0xA0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 3, { 0x00, 0x00 } },
    { 0, 0, 0x9E, 1000, { 0xA1, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 4, { 0x00, 0x00 } },
    { 0, 0, 0x9F, 1000, { 0xA2, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 5, { 0x00, 0x00 } },
    { 0, 0, 0xA0, 2000, { 0xA3, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 6, { 0x00, 0x00 } },
    { 0, 0, 0xA1, 2000, { 0xA4, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 7, { 0x00, 0x00 } },
    { 0, 0, 0xA2, 2000, { 0xA5, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 8, { 0x00, 0x00 } },
    { 0, 0, 0xA3, 2000, { 0xA6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 9, { 0x00, 0x00 } },
    { 0, 0, 0xA4, 2000, { 0xA7, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 10, { 0x00, 0x00 } },
    { 0, 0, 0xA5, 2000, { 0xA8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 11, { 0x00, 0x00 } },
    { 0, 0, 0xA6, 2000, { 0xA9, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 12, { 0x00, 0x00 } },
    { 0, 0, 0xA7, 2000, { 0xAA, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 13, { 0x00, 0x00 } },
    { 0, 0, 0xA8, 2000, { 0xAB, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 14, { 0x00, 0x00 } },
    { 0, 0, 0xA9, 2000, { 0xAC, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 15, { 0x00, 0x00 } },
    { 0, 0, 0xAA, 2000, { 0xAD, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 16, { 0x00, 0x00 } },
};
extern RecordEntry *gRecordLists[];       /* per list */
extern RecordLine D_005A4080[];
extern void (*D_0055FAF0[])(u8 *s);     /* the screens' steps */
extern void (*D_0055FB80[])(MenuState *m);

typedef struct {
    u8 unk0[4];
    u16 pick;           /* 0x04: the records menu's line */
    u8 unk6[0x18 - 6];
    s32 tex[0x10];      /* 0x18 */
    s32 unk58;          /* 0x58 */
    u8 unk5C[4];
    s32 unk60;          /* 0x60 */
    u8 unk64[0x154 - 0x64];
    s32 wait;           /* 0x154: frames left */
    u8 unk158[4];
    s32 unk15C;         /* 0x15C */
} MenuWork;
typedef struct {
    s16 x;
    s16 y;
} MenuPos;
MenuText D_0055A5F0[9] = {
    { 2, 0, 0, 0, 32, 640, 384 },
    { 3, 0, 0, 0, 32, 144, 56 },
    { 4, 0, 0, 144, 32, 48, 56 },
    { 5, 0, 0, 192, 32, 256, 56 },
    { 4, 0, 1, 448, 32, 48, 56 },
    { 3, 0, 0, 496, 32, 144, 56 },
    { 37, 0, 0, 272, 418, 16, 16 },
    { 0, 1, 0, 160, 176, 320, 32 },
    { 0, 1, 0, 160, 216, 320, 32 },
};     /* the records menu's boxes and lines (the title's fonts) */
extern MenuPos D_0055A5A0[];
extern char *D_0055A5D0[];
extern u32 D_0023A448;            /* a box's colour, and the picked one's */
extern u32 D_0023A44C;
s32 strlen(const char *s);
extern void *D_0023BE40;        /* the demo work */
void func_0054BFF0(MenuText *t, s32 n, u32 color);
void set_font_square_size(s32 a);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_active_font_draw_order(s32 a);
void set_active_font_palette_index(s32 a);
void set_active_font_packed_rgba(u32 color);
void draw_text_at_cursor(char *s);
void Movie_StopAndDestroy(void);
void switch_file_source_hdd_or_disc(s32 install);
void AreaFade_Start(s32 n);
void stop_three_stream_channels(void);
void request_bank_twelve_sound_by_event(s32 id);
extern MenuPos D_0055A4A0[];        /* where each line's text goes */
extern MenuText D_0055A4B0[];       /* the boxes (6, one lit, the rest) */
extern MenuText D_0055A4F8[];
extern MenuText D_0055A504[];
extern MenuText D_0055A510[];
extern MenuText D_0055A51C[];
char *D_0055B1E0[4] = {
    "HDD SETTINGS", "DVD-ROM",
    "HDD", ":EXIT",
};          /* the lines' text */
extern char *D_0055B1F0[][2];       /* per setting: the two prompt lines (first) ... */
extern char *D_0055B1F4[][2];       /* ... and (second) */
extern u8 gFilesFromHddOption[];             /* the setting this screen changes */

/* The settings screens' view of the screen work (D_0023BE40). */
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 step;                /* 0x2 */
    u8 unk3;
    u8 unk4[2];
    u16 line;               /* 0x6: the picked line */
    u16 unk8;
    u16 unkA;
    u8 sound;               /* 0xC: mono or stereo */
    u8 bgmVol;              /* 0xD */
    u8 seVol;               /* 0xE */
    u8 padType;             /* 0xF: controller layout A to F */
    u8 vibration;           /* 0x10 */
    u8 brightness;          /* 0x11: being set */
    s8 adjustX;             /* 0x12: the screen position being set */
    s8 adjustY;             /* 0x13 */
    u8 savedBrightness;     /* 0x14: as it was on entry */
    u8 unk15;
    u8 unk16[0x15C - 0x16];
    s32 unk15C;             /* 0x15C */
    s32 timer;              /* 0x160: frames left in the step */
} SettingsScreenWork;

#define SUB ((SettingsScreenWork *)D_0023BE40)

/* Clears the sub-screen's step and cursor, back to the menu (static, defined before its callers: they keep v0
   free of their own temporaries across the call).
   File 1 only. */
static void func_00549AC0(void) {
    SUB->unk3 = 0;
    SUB->step = 0;
    SUB->unk1 = 0;
    SUB->unkA = 0;
    SUB->unk8 = 0;
    SUB->line = 0;
}

/* The disc or hard disk screen (where the game reads its files): fades in, Circle (0x10) takes the choice, left and
   right (4, 8) switch it, fades out and leaves; draws itself.
   File 1 only. */
void step_disc_source_screen(void *unused, u16 pressed);
void step_disc_source_screen(void *unused, u16 pressed) {
    s32 i;
    SettingsScreenWork *w = SUB;

    switch (w->step) {
    case 0:
        Movie_StopAndDestroy();
        stop_three_stream_channels();
        SUB->unk15C = 0;
        SUB->timer = 10;
        AreaFade_Start(10);
        SUB->step++;
        break;
    case 1:
        if (--w->timer == 0) {
            SUB->step++;
        }
        break;
    case 2:
        if (pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            switch_file_source_hdd_or_disc(gFilesFromHddOption[0]);
            SUB->step = 3;
        } else if (pressed & 8) {
            if (gFilesFromHddOption[0] == 1) {
                request_bank_twelve_sound_by_event(2);
                gFilesFromHddOption[0] = 0;
            }
        } else if (pressed & 4) {
            if (gFilesFromHddOption[0] == 0) {
                request_bank_twelve_sound_by_event(2);
                gFilesFromHddOption[0] = 1;
            }
        }
        break;
    case 3:
        w->timer = 10;
        AreaFade_Start(9);
        SUB->step++;
        break;
    case 4:
        if (--w->timer == 0) {
            func_00549AC0();
            return;
        }
        break;
    }
    func_0054BFF0(D_0055A4B0, 6, -1);
    func_0054BFF0(D_0055A4F8, 1, D_0023A44C);
    if (gFilesFromHddOption[0] == 0) {
        func_0054BFF0(D_0055A504, 1, -1);
    } else {
        func_0054BFF0(D_0055A510, 1, -1);
    }
    func_0054BFF0(D_0055A51C, 0xA, -1);
    set_active_font_draw_order(-2);
    set_font_square_size(0x18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    for (i = 0; i < 4; i++) {
        if (gFilesFromHddOption[0] == 1) {
            if (i == 1) {
                continue;
            }
        } else if (i == 2) {
            continue;
        }
        set_active_font_cursor_xy(D_0055A4A0[i].x, D_0055A4A0[i].y);
        draw_text_at_cursor(D_0055B1E0[i]);
    }
    set_font_square_size(0x14);
    set_active_font_cursor_xy(0x88, 0xD4);
    draw_text_at_cursor(D_0055B1F0[gFilesFromHddOption[0]][0]);
    draw_text_at_cursor(D_0055B1F4[gFilesFromHddOption[0]][0]);
}


#ifdef VERSION_F1_PAL
char **get_records_page_labels(void);       /* 0x1B5CA0 */
char **get_records_button_labels(void);     /* 0x1B5CC0 */
s32 measure_text_width(char *s);
void func_1B5090(char *s);
#define RECORD_LABELS text
#define RECORD_TEXT(s) func_1B5090(s)
#define RECORD_TEXT_WIDTH(s) measure_text_width(s)
#else
#define RECORD_LABELS D_0055A5D0
#define RECORD_TEXT(s) draw_text_at_cursor(s)
#define RECORD_TEXT_WIDTH(s) strlen(s)
#endif

/* The records menu drawn: its boxes, the picked line lit, title and prompts (as File 2's
   draw_records_menu).
   File 1 only. */
void func_00552410(void *work) {
    MenuText box;
    s32 i;
    s32 x;
    s32 y;
    s32 w;
#ifdef VERSION_F1_PAL
    char **text;
#endif

    func_0054BFF0(D_0055A5F0, 7, -1);
    for (i = 0; i < 2; i++) {
        box = D_0055A5F0[i + 7];
        if (i == ((MenuWork *)D_0023BE40)->pick) {
            func_0054BFF0(&box, 1, D_0023A44C);
        } else {
            func_0054BFF0(&box, 1, D_0023A448);
        }
    }
#ifdef VERSION_F1_PAL
    text = get_records_page_labels();
#endif
    set_active_font_draw_order(-2);
    set_font_square_size(0x18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    set_active_font_cursor_xy(D_0055A5A0[0].x, D_0055A5A0[0].y);
    RECORD_TEXT(RECORD_LABELS[0]);
    for (i = 1; i < 3; i++) {
        char **line;

        x = 0xA0;
        y = D_0055A5A0[i].y;
        line = &RECORD_LABELS[i];
        w = RECORD_TEXT_WIDTH(*line);
        x += (0x140 - w * 12) / 2;
        set_active_font_cursor_xy(x, y);
        RECORD_TEXT(*line);
    }
#ifndef VERSION_F1_PAL
    set_active_font_cursor_xy(D_0055A5A0[6].x, D_0055A5A0[6].y);
    draw_text_at_cursor(D_0055A5D0[6]);
#endif
}

/* Clears the collection menu's state.
   File 1 only. */
void clear_collection_menu_context(void) {
    memset(D_005A4420, 0, sizeof(MenuState));
}

/* Steps of the menu's state machine.
   File 1 only. */
void begin_collection_catalogue_ten_update(MenuState *m) {
    m->step++;
    m->wait = 10;
}

/* Counts a wait down and moves the collection menu to its next step when it ends.
   File 1 only. */
void finish_collection_catalogue_delay(MenuState *m) {
    if (--m->wait <= 0) {
        m->step++;
    }
}

/* Moves the collection menu to the next step and sets a one-frame wait.
   File 1 only. */
void initialize_collection_purchase_dialogue(MenuState *m) {
    m->step++;
    m->wait = 1;
    m->unk35 = 0;
}

/* Counts a wait down and, when it ends, moves the purchase dialogue on with "no" as the default answer.
   File 1 only. */
void finish_collection_purchase_delay(MenuState *m) {
    if (--m->wait <= 0) {
        m->step++;
        m->sub = 0;
        m->unk5 = 1;
    }
}

/* Counts a wait down and then returns the menu to step 3 once the not-enough-points notice has been shown.
   File 1 only. */
void finish_collection_insufficient_points(MenuState *m) {
    if (--m->wait <= 0) {
        m->step = 3;
        m->unk36 = 0;
    }
}

/* Counts a wait down and moves the purchase dialogue on to its next step.
   File 1 only. */
void finish_collection_purchase_close_delay(MenuState *m) {
    if (--m->wait <= 0) {
        m->step++;
        m->sub = 0;
    }
}

/* Counts the cursor's blink timer down to zero.
   File 1 only. */
void tick_collection_cursor_blink_countdown(MenuState *m) {
    if (m->unk12 != 0) {
        if (--m->unk12 <= 0) {
            m->unk12 = 0;
        }
    }
}

/* A menu's fade (bytes at 0x30): in (1) fades from black and holds, else fades out; 1 when it is done. */
typedef struct {
    u8 unk0[0x30];
    u8 state;           /* 0x30 */
    s8 hold;            /* 0x31 */
    s8 wait;            /* 0x32 */
    u8 alpha;           /* 0x33 */
    u8 unk34;
    u8 mode;            /* 0x35 */
} MenuFade;

/* File 1 only. */
u8 animate_collection_modal_open_or_close(MenuFade *f, s32 in) {
    u8 done = 0;

    if (in) {
        switch (f->state) {
        case 0:
            f->state++;
            f->hold = 0;
            f->wait = 0;
            f->alpha = 0;
            f->mode = 1;
            request_bank_twelve_sound_by_event(6);
            break;
        case 1:
            if (f->alpha >= 0xDF) {
                f->state++;
                f->alpha = 0xFF;
                f->mode = 0;
            } else {
                f->alpha += 0x20;
            }
            break;
        case 2:
            if (++f->wait >= 3) {
                f->state++;
                f->wait = 3;
            }
            break;
        case 3:
            if (++f->hold >= 4) {
                f->alpha = 0;
                done = 1;
            }
            break;
        }
    } else {
        switch (f->state) {
        case 0:
            f->state++;
            f->hold = 4;
            f->wait = 3;
            f->alpha = 0xFF;
            f->mode = 0;
            request_bank_twelve_sound_by_event(5);
            break;
        case 1:
            if (--f->hold <= 0) {
                f->state++;
                f->hold = 0;
            }
            break;
        case 2:
            if (--f->wait <= 0) {
                f->state++;
                f->wait = 0;
                f->mode = 1;
            }
            break;
        case 3:
            if (f->alpha <= 0x40) {
                f->alpha = 0;
                done = 1;
                f->mode = 2;
            } else {
                f->alpha -= 0x20;
            }
            break;
        }
    }
    return done;
}

/* Draws n menu items like draw_collection_layout_sprites, with the title's fonts (D_00559690, textures from the demo work's list
   at 0x18; entry 2 is left out while its 0x15C is set). */
MenuFont D_00559690[58] = {
    { 0, 0, 0, 512, 384 },
    { 0, 336, 384, 176, 128 },
    { 1, 0, 0, 512, 384 },
    { 1, 0, 384, 16, 56 },
    { 1, 16, 384, 48, 56 },
    { 1, 64, 384, 16, 56 },
    { 1, 80, 384, 160, 40 },
    { 1, 80, 432, 16, 16 },
    { 1, 96, 432, 16, 16 },
    { 1, 112, 432, 16, 16 },
    { 1, 128, 432, 16, 16 },
    { 1, 144, 432, 48, 16 },
    { 1, 192, 432, 40, 16 },
    { 1, 248, 448, 8, 32 },
    { 1, 0, 448, 124, 32 },
    { 1, 128, 448, 48, 24 },
    { 1, 176, 448, 48, 24 },
    { 1, 0, 480, 128, 16 },
    { 1, 128, 472, 24, 24 },
    { 1, 0, 496, 16, 16 },
    { 1, 16, 496, 16, 16 },
    { 1, 32, 496, 16, 16 },
    { 1, 48, 496, 16, 16 },
    { 1, 144, 496, 16, 16 },
    { 1, 160, 496, 16, 16 },
    { 1, 176, 496, 16, 16 },
    { 1, 192, 496, 16, 16 },
    { 1, 208, 496, 16, 16 },
    { 1, 224, 496, 16, 16 },
    { 1, 240, 496, 16, 16 },
    { 0, 248, 464, 16, 16 },
    { 0, 264, 464, 16, 16 },
    { 0, 280, 464, 16, 8 },
    { 0, 296, 432, 16, 16 },
    { 0, 312, 432, 16, 16 },
    { 0, 297, 449, 16, 16 },
    { 0, 313, 449, 16, 16 },
    { 0, 297, 465, 16, 16 },
    { 0, 313, 465, 16, 16 },
    { 1, 224, 448, 24, 32 },
    { 1, 256, 408, 104, 24 },
    { 1, 360, 408, 16, 16 },
    { 1, 376, 408, 16, 16 },
    { 1, 392, 408, 16, 16 },
    { 1, 408, 408, 8, 16 },
    { 1, 424, 384, 88, 24 },
    { 1, 416, 408, 88, 24 },
    { 1, 256, 432, 72, 24 },
    { 1, 328, 432, 48, 24 },
    { 1, 376, 432, 112, 24 },
    { 1, 192, 472, 32, 16 },
    { 1, 232, 432, 16, 16 },
    { 1, 240, 416, 16, 16 },
    { 1, 152, 472, 40, 16 },
    { 1, 488, 432, 21, 21 },
    { 2, 0, 0, 256, 256 },
    { 1, 80, 432, 6, 16 },
    { 0, 280, 432, 16, 16 },
};

/* File 1 only. */
void func_0054BFF0(MenuText *t, s32 n, u32 color) {
    s32 tex;
    Box2D b;
    Sprite2D s;
    Sprite2D *sp;
    MenuFont *f;
    s32 i;
    s16 *y0;
    s16 *x1;
    s16 *y1;
    u32 *c;

    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    flSetRenderState(0x6C, 0);
    for (i = 0, y0 = &b.r[1], x1 = &b.r[2], y1 = &b.r[3], c = &b.c[0]; i < n; i++, t++) {
        if (t->kind == 0) {
            f = &D_00559690[t->id];
            sp = &s;
            if (((MenuWork *)D_0023BE40)->unk15C != 0 && t->id == 2) {
                continue;
            }
            tex = ((MenuWork *)D_0023BE40)->tex[f->tex];
            if (tex == 0) {
                continue;
            }
            set_blend_mode(4, 5);
            flSetRenderState(0x63, 0x10000);
            flSetRenderState(0x6C, 0);
            flReloadTexture(1, &tex);
            flSetRenderState(4, tex);
            sp->x = t->x;
            sp->y = t->y;
            sp->w = t->w;
            sp->h = t->h;
            sp->color = color;
            if (t->flip) {
                sp->u0 = f->u + f->w - 1;
                sp->u1 = f->u;
                sp->v0 = f->v;
                sp->v1 = f->v + f->h - 1;
            } else {
                sp->u0 = f->u;
                sp->u1 = f->u + f->w - 1;
                sp->v0 = f->v;
                sp->v1 = f->v + f->h - 1;
            }
            Sprite2D_DrawTexRectScreen(sp);
        } else {
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
            Sprite2D_DrawRectScreen(&b);
        }
    }
}

extern DemoPages *D_0023BE44;
MenuText D_0055A250[16] = {
    { 2, 0, 0, 0, 32, 640, 384 },
    { 3, 0, 0, 0, 32, 144, 56 },
    { 4, 0, 0, 144, 32, 48, 56 },
    { 5, 0, 0, 192, 32, 256, 56 },
    { 4, 0, 1, 448, 32, 48, 56 },
    { 3, 0, 0, 496, 32, 144, 56 },
    { 23, 0, 0, 64, 96, 16, 16 },
    { 23, 0, 1, 560, 96, 16, 16 },
    { 25, 0, 0, 64, 296, 16, 16 },
    { 25, 0, 1, 560, 296, 16, 16 },
    { 24, 0, 0, 80, 96, 480, 16 },
    { 27, 0, 0, 64, 112, 16, 184 },
    { 28, 0, 0, 560, 112, 16, 184 },
    { 26, 0, 0, 80, 296, 480, 16 },
    { 29, 0, 0, 80, 112, 480, 184 },
    { 0, 0, 0, 0, 0, 0, 0 },
};
extern char *D_0023A780;        /* the page's heading */
void set_font_square_size(s32 a);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_active_font_draw_order(s32 a);
void set_active_font_palette_index(s32 a);
void set_active_font_packed_rgba(u32 color);
void draw_text_at_cursor(char *s);
s32 strlen(const char *s);

void func_0054CDD0(void);
void func_0054CEC0(void);
/* The demo's task work: the title's, with the demo work after it. */
typedef struct {
    u8 unk0;
    s8 sub;             /* 0x01 */
    u8 unk2[0x18 - 2];
    s32 tex[4];         /* 0x18: the title's textures */
    u8 unk28[0x58 - 0x28];
    u16 pressed;        /* 0x58: buttons pressed (sticks too) */
    u16 held;           /* 0x5A: passed on with pressed */
    u8 unk5C[0x224 - 0x5C];
    u8 demo[0x188];     /* 0x224: D_0023BE40 */
} DemoTask;
extern u8 *gOptionsWorkMemory[];            /* (Options) work buffer */
void AreaFade_Start(s32 n);
void load_download_sound_bank(void);
void load_start_sound_bank(void);
void flSndAllStop(void);
void AreaFade_ResetAndClearPause(void);
void clear_session_byte_3243CD(void);
void return_to_main_menu();
void func_0054BFE0(void);

/* The options screen's work (D_0023BE40, at the task's 0x224). */
typedef struct {
    u8 unk0;
    u8 step;            /* 0x01 */
    s8 unk2;
    u8 unk3;
    u16 cursor;         /* 0x04: the picked line */
    u8 unk6[0x18 - 6];
    s32 unk18;          /* 0x18: the textures */
    s32 unk1C;
    s32 unk20;
    u8 unk24[0x154 - 0x24];
    s32 timer;          /* 0x154: frames left in the step */
    u8 unk158[4];
    s32 unk15C;
    u8 unk160[0x168 - 0x160];
    s32 itemCount;      /* 0x168: lines to pick from */
    s32 extended;       /* 0x16C: set when the longer list is shown */
    u8 unk170[0x17C - 0x170];
    s32 unk17C;         /* 0x17C: frames counted while unk15C is set (and flag 0x52 clear) */
    s32 unk180;
    u8 unk184[4];
#ifdef VERSION_F1_PAL
    s32 language;       /* 0x188: the language when the screen was opened */
    s32 shownLanguage;  /* 0x18C: the language whose pictures are loaded */
#endif
} OptionWork;           /* 0x188 */

#define OPT ((OptionWork *)D_0023BE40)

extern u8 D_003065A1[];
extern u8 gUnsavedChanges[];
s32 disabled_feature_query_zero(s32 id);
void func_001C0940(s32 a, s32 b);
s32 func_001C0C20(void);
void Movie_Destroy(void);
void Movie_StartOptionsLoop(void);
void func_005498E0(void);
void step_options_menu(DemoTask *w, u16 pressed, u16 held);

#ifdef VERSION_F1_PAL
void release_assets_by_key_range(s32 base, s32 n);
void flCompact(void);
void load_demo_common_texture(void);
extern volatile u8 gOptionsLanguage[];  /* match: gOptions.language, read again after gUnsavedChanges is set */
void load_language_title_pictures(void *pictures);     /* 0x1BC5B0 */
#endif

/* The options screen: sets its work up from the task (picking itemCount and extended by flag 0x52 and D_003065A1),
   runs it (step_options_menu); while unk15C is set it counts frames, calling Movie_Destroy after 108000 and
   Movie_StartOptionsLoop ten later, over again. It leaves through func_001C0940 when gUnsavedChanges is set.
   File 1 only. */
void func_00549690(DemoTask *w) {
    u16 pressed = w->pressed;
    u16 held = w->held;

    switch (w->sub) {
    default:
        return;
    case 0:
        D_0023BE40 = w->demo;
        gUnsavedChanges[0] = 0;
        memset(D_0023BE40, 0, sizeof(OptionWork));
        func_005498E0();
        OPT->unk18 = w->tex[0];
        OPT->unk1C = w->tex[1];
        OPT->unk20 = w->tex[3];
#ifdef VERSION_F1_PAL
        OPT->shownLanguage = gOptions.language;
        OPT->language = gOptions.language;
        OPT->itemCount = 7;
        OPT->extended = 1;
#else
        if (disabled_feature_query_zero(0x52) != 0) {
            OPT->itemCount = 6;
        } else if (D_003065A1[0] >= 2) {
            OPT->itemCount = 7;
            OPT->extended = 1;
        } else {
            OPT->itemCount = 6;
            OPT->extended = 0;
        }
#endif
        w->sub++;
        break;
    case 1:
        step_options_menu(w, pressed, held);
        if (disabled_feature_query_zero(0x52) == 0) {
            if (OPT->unk15C != 0) {
                OPT->unk17C++;
                switch (OPT->unk180) {
                case 0:
                    if (OPT->unk17C >= 108000) {
                        Movie_Destroy();
                        OPT->unk180 = 1;
                    }
                    break;
                case 1:
                    if (OPT->unk17C >= 108010) {
                        Movie_StartOptionsLoop();
                        OPT->unk17C = 0;
                        OPT->unk180 = 0;
                    }
                    break;
                }
            } else {
                OPT->unk17C = 0;
                OPT->unk180 = 0;
            }
        }
        break;
    case 2:
#ifdef VERSION_F1_PAL
        if (OPT->language != gOptionsLanguage[0]) {
            gUnsavedChanges[0] = 1;
        }
#endif
        if (gUnsavedChanges[0] != 0) {
            w->sub++;
            func_001C0940(1, 1);
        } else {
#ifdef VERSION_F1_PAL
            if (OPT->shownLanguage != gOptionsLanguage[0]) {
                release_assets_by_key_range(0, 10);
                flCompact();
                w->sub = 4;
                break;
            }
#endif
            func_0054BFE0();
            return_to_main_menu(w);
        }
        break;
    case 3:
        if (func_001C0C20() == 0) {
#ifdef VERSION_F1_PAL
            if (OPT->language != gOptions.language) {
                release_assets_by_key_range(0, 10);
                flCompact();
                w->sub++;
                break;
            }
#endif
            func_0054BFE0();
            return_to_main_menu(w);
        }
        break;
#ifdef VERSION_F1_PAL
    case 4:
        /* the language changed: its pictures are loaded before the title comes back */
        load_demo_common_texture();
        load_language_title_pictures(&w->unk2[0xE]);
        func_0054BFE0();
        return_to_main_menu(w);
        break;
#endif
    }
}
MenuText D_00559950[6] = {
    { 2, 0, 0, 0, 32, 640, 384 },
    { 3, 0, 0, 0, 32, 144, 56 },
    { 4, 0, 0, 144, 32, 48, 56 },
    { 5, 0, 0, 192, 32, 256, 56 },
    { 4, 0, 1, 448, 32, 48, 56 },
    { 3, 0, 0, 496, 32, 144, 56 },
};
MenuText D_00559998[] = {
    { 0, 1, 0, 496, 32, 144, 56 },
};
s16 D_005599B0[6][4] = {
    { 192, 136, 256, 32 },
    { 208, 176, 224, 32 },
    { 192, 216, 256, 32 },
    { 208, 256, 224, 32 },
    { 240, 296, 160, 32 },
    { 240, 336, 160, 32 },
};
s16 D_00559A00[8][4] = {
    { 192, 116, 256, 32 },
    { 208, 156, 224, 32 },
    { 192, 196, 256, 32 },
    { 208, 236, 224, 32 },
    { 240, 276, 160, 32 },
    { 214, 316, 208, 32 },
    { 240, 356, 160, 32 },
    { 0, 0, 0, 0 },
};
extern s16 D_005599E0[][2];
extern s16 D_00559A40[][2];
extern char *D_0055B050[];
char *D_0055B070[8] = {
    "OPTIONS", "CONTROLLER SETTINGS",
    "SOUND SETTINGS", "BRIGHTNESS ADJUST",
    "SCREEN ADJUST", "SAVE/LOAD",
    "EXIT", 0,
};
void Frame_RunSystemFrames(s32 n);
void Movie_StopAndDestroy(void);
void step_pad_settings_screen(DemoTask *w, u16 pressed, u16 held);
void step_sound_settings_screen(DemoTask *w, u16 pressed, u16 held);
void step_brightness_screen(DemoTask *w, u16 pressed, u16 held);
void step_position_screen(DemoTask *w, u16 pressed, u16 held);
void step_save_data_screen(DemoTask *w, u16 pressed, u16 held);

extern MenuText D_00559950[];
extern s16 D_005599B0[][4];
extern s16 D_00559A00[][4];
extern s16 D_005599E0[][2];
extern s16 D_00559A40[][2];
extern char *D_0055B050[];
extern char *D_0055B070[];
void Frame_RunSystemFrames(s32 n);
void Movie_StopAndDestroy(void);
void step_pad_settings_screen(DemoTask *w, u16 pressed, u16 held);
void step_sound_settings_screen(DemoTask *w, u16 pressed, u16 held);
void step_brightness_screen(DemoTask *w, u16 pressed, u16 held);
void step_position_screen(DemoTask *w, u16 pressed, u16 held);
void step_save_data_screen(DemoTask *w, u16 pressed, u16 held);

/* The options screen's step: fades in, lets the player pick a line (0x10 jumps to the last line or takes it, 0x20 backs
   out, up and down move), fades out, then runs the picked line's own screen. Steps 2 to 4 draw the lines and their
   texts.
   File 1 only. */
/* match: level 4 for the delay slots; goto draw shares the one copy of the drawing between steps 2 to 4; the empty
   last cases make the jump tables one entry longer; the cast copies the template a halfword pair at a time. */
#pragma push
#pragma optimization_level 4
void step_options_menu(DemoTask *w, u16 pressed, u16 held) {
    MenuText label;
    s32 i;
    s16 *box;

    switch (OPT->step) {
    case 0:
        if (OPT->unk15C == 0) {
            Movie_StartOptionsLoop();
            OPT->unk15C = 1;
            AreaFade_Start(8);
            OPT->timer = 16;
            OPT->step++;
            return;
        } else {
            AreaFade_Start(10);
            OPT->timer = 10;
            OPT->step += 2;
            return;
        }
    case 1:
        if (--OPT->timer == 0) {
            OPT->timer = 20;
            OPT->step++;
        }
        AreaFade_Start(8);
        return;
    case 2:
        if (--OPT->timer == 0) {
            OPT->step++;
        }
        goto draw;
    case 3:
        if (pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            if (OPT->cursor != OPT->itemCount - 1) {
                OPT->cursor = OPT->itemCount - 1;
            } else {
                OPT->timer = 20;
                AreaFade_Start(7);
                OPT->step++;
                OPT->unk2 = 0;
                goto draw;
            }
        }
        if (pressed & PAD_OK) {
            request_bank_twelve_sound_by_event(4);
            OPT->timer = 10;
            AreaFade_Start(9);
            OPT->step++;
            OPT->unk2 = 0;
        } else {
            s32 keys = pressed | held;
            if ((keys & 1) && OPT->cursor != 0) {
                request_bank_twelve_sound_by_event(2);
                OPT->cursor--;
            } else if ((keys & 2) && OPT->cursor != OPT->itemCount - 1) {
                request_bank_twelve_sound_by_event(2);
                OPT->cursor++;
            }
        }
    draw:
        func_0054BFF0(D_00559950, 6, -1);
        label = *(MenuText *)D_00559998;
        box = OPT->extended == 0 ? D_005599B0[0] : D_00559A00[0];
        for (i = 0; i < OPT->itemCount; i++) {
            label.x = box[0];
            label.y = box[1];
            label.w = box[2];
            label.h = box[3];
            box += 4;
            if (i == OPT->cursor && OPT->step != 0) {
                func_0054BFF0(&label, 1, D_0023A44C);
            } else {
                func_0054BFF0(&label, 1, D_0023A448);
            }
        }
        set_active_font_draw_order(-2);
        set_font_square_size(0x18);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        if (OPT->extended == 0) {
            for (i = 0; i < OPT->itemCount + 1; i++) {
                set_active_font_cursor_xy(D_005599E0[i][0], D_005599E0[i][1]);
                draw_text_at_cursor(D_0055B070[i]);
            }
            return;
        } else {
            for (i = 0; i < OPT->itemCount + 1; i++) {
                set_active_font_cursor_xy(D_00559A40[i][0], D_00559A40[i][1]);
                draw_text_at_cursor(D_0055B050[i]);
            }
            return;
        }
    case 4:
        if (--OPT->timer == 0) {
            if (OPT->cursor == OPT->itemCount - 1) {
                Movie_StopAndDestroy();
                OPT->unk15C = 0;
                Frame_RunSystemFrames(3);
                AreaFade_ResetAndClearPause();
                w->sub++;
                return;
            } else {
                OPT->step++;
                return;
            }
        }
        goto draw;
    case 5:
        if (OPT->extended == 0) {
            switch (OPT->cursor) {
            case 0:
                step_pad_settings_screen(w, pressed, held);
                break;
            case 1:
                step_sound_settings_screen(w, pressed, held);
                break;
            case 2:
                step_brightness_screen(w, pressed, held);
                break;
            case 3:
                step_position_screen(w, pressed, held);
                break;
            case 4:
                step_save_data_screen(w, pressed, held);
                break;
            case 5:
                break;
            }
        } else {
            switch (OPT->cursor) {
            case 0:
                step_pad_settings_screen(w, pressed, held);
                break;
            case 1:
                step_sound_settings_screen(w, pressed, held);
                break;
            case 2:
                step_brightness_screen(w, pressed, held);
                break;
            case 3:
                step_position_screen(w, pressed, held);
                break;
            case 4:
                step_save_data_screen(w, pressed, held);
                break;
            case 5:
                step_disc_source_screen(w, pressed);
                break;
            case 6:
                break;
            }
        }
        break;
    }
}
#pragma pop
#undef OPT


/* A text's place and width. */
typedef struct {
    s16 x, y, w;
} TextSpan;

MenuText D_00559AE0[52] = {
    { 2, 0, 0, 0, 32, 640, 384 },
    { 3, 0, 0, 0, 32, 144, 56 },
    { 4, 0, 0, 144, 32, 48, 56 },
    { 5, 0, 0, 192, 32, 256, 56 },
    { 4, 0, 1, 448, 32, 48, 56 },
    { 3, 0, 0, 496, 32, 144, 56 },
    { 0, 1, 0, 0, 88, 640, 208 },
    { 0, 1, 0, 248, 330, 144, 32 },
    { 0, 1, 0, 192, 362, 256, 32 },
    { 37, 0, 0, 112, 416, 16, 16 },
    { 53, 0, 0, 272, 416, 40, 16 },
    { 20, 0, 0, 248, 338, 16, 16 },
    { 21, 0, 0, 376, 338, 16, 16 },
    { 20, 0, 0, 376, 370, 16, 16 },
    { 21, 0, 0, 432, 370, 16, 16 },
    { 1, 0, 0, 232, 124, 176, 128 },
    { 55, 0, 0, 176, 120, 296, 296 },
    { 0, 1, 0, 157, 92, 148, 24 },
    { 0, 1, 0, 21, 132, 148, 24 },
    { 0, 1, 0, 67, 196, 112, 24 },
    { 0, 1, 0, 93, 260, 148, 24 },
    { 0, 1, 0, 165, 292, 148, 24 },
    { 0, 1, 0, 333, 92, 148, 24 },
    { 0, 1, 0, 477, 132, 148, 24 },
    { 0, 1, 0, 461, 164, 112, 24 },
    { 0, 1, 0, 397, 196, 112, 24 },
    { 0, 1, 0, 521, 196, 112, 24 },
    { 0, 1, 0, 461, 228, 112, 24 },
    { 0, 1, 0, 397, 260, 148, 24 },
    { 0, 1, 0, 325, 292, 148, 24 },
    { 6, 0, 0, 152, 88, 160, 40 },
    { 6, 0, 0, 16, 128, 160, 40 },
    { 14, 0, 0, 64, 192, 120, 32 },
    { 6, 0, 0, 88, 256, 160, 40 },
    { 6, 0, 0, 160, 288, 160, 40 },
    { 6, 0, 1, 328, 88, 160, 40 },
    { 6, 0, 1, 472, 128, 160, 40 },
    { 14, 0, 0, 456, 160, 120, 32 },
    { 14, 0, 0, 392, 192, 120, 32 },
    { 14, 0, 0, 516, 192, 120, 32 },
    { 14, 0, 0, 456, 224, 120, 32 },
    { 6, 0, 1, 392, 256, 160, 40 },
    { 6, 0, 1, 320, 288, 160, 40 },
    { 7, 0, 0, 28, 156, 20, 16 },
    { 8, 0, 0, 100, 284, 20, 16 },
    { 9, 0, 0, 600, 156, 20, 16 },
    { 10, 0, 0, 520, 284, 20, 16 },
    { 11, 0, 0, 166, 316, 60, 16 },
    { 12, 0, 0, 424, 316, 50, 16 },
    { 51, 0, 0, 164, 116, 20, 16 },
    { 52, 0, 0, 456, 116, 20, 16 },
    { 0, 0, 0, 0, 0, 0, 0 },
};       /* the screen's boxes */
extern u32 D_00559D50[];            /* the layout diagram's colour, per layout */
TextSpan D_00559A60[21] = {
    { 157, 92, 148 },
    { 21, 132, 148 },
    { 67, 196, 112 },
    { 93, 260, 148 },
    { 165, 292, 148 },
    { 333, 92, 148 },
    { 477, 132, 148 },
    { 461, 164, 112 },
    { 397, 196, 112 },
    { 521, 196, 112 },
    { 461, 228, 112 },
    { 397, 260, 148 },
    { 325, 292, 148 },
    { 208, 50, 146 },
    { 272, 336, 146 },
    { 352, 336, 146 },
    { 208, 368, 146 },
    { 396, 368, 146 },
    { 392, 368, 146 },
    { 130, 414, 146 },
    { 320, 414, 146 },
};       /* each line's place */
extern char *D_0055B090[];          /* the lines */
extern char **D_0055B140[];         /* each layout's three button lines */

s32 func_0054A610(u16 pad, s32 cur, s32 n, s32 step);
s32 func_0054A680(u16 pad, s32 cur, s32 n, s32 step);
void func_0054A0C0(void);
void start_vibration_pattern_ungated(s32 a, s32 b);

/* step_pad_settings_screen: step controller settings screen.
   The controller settings screen: Circle (0x10) accepts, 0x4000 restores the defaults, up and down pick a line,
   left and right change it (turning vibration on rumbles the pad); on leaving, changes are kept and applied.
   File 1 only. */
void step_pad_settings_screen(DemoTask *w, u16 pressed, u16 held) {
    char **line;
    s32 off;
    s32 x;
    s32 y;
    s32 width;
    char *s;
    s32 i;
    MenuText *t;
    s32 k;
    u8 *step = &SUB->step;

    switch (*step) {
    case 0:
        SUB->timer = 10;
        AreaFade_Start(10);
        SUB->step++;
        break;
    case 1:
        if (--SUB->timer == 0) {
            SUB->step++;
        }
        break;
    case 2:
        if (pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            SUB->step++;
        } else if (pressed & 0x4000) {
            request_bank_twelve_sound_by_event(4);
            SUB->padType = 0;
            SUB->vibration = 1;
        } else {
            s32 pad = held | pressed;
            s32 v = func_0054A610(pad, SUB->line, 2, 1);

            if (v != SUB->line) {
                SUB->line = v;
            } else {
                switch (SUB->line) {
                case 0:
                    v = func_0054A680(pad, SUB->padType, 6, 1);
                    if (v != SUB->padType) {
                        SUB->padType = v;
                    }
                    break;
                case 1:
                    v = func_0054A700(pad, SUB->vibration, 2, 1);
                    if (v != SUB->vibration) {
                        SUB->vibration = v;
                        if (SUB->vibration == 1) {
                            start_vibration_pattern_ungated(0, 2);
                        }
                    }
                    break;
                }
            }
        }
        break;
    case 3:
        SUB->timer = 10;
        AreaFade_Start(9);
        SUB->step++;
        break;
    case 4:
        if (--SUB->timer == 0) {
            u8 x;
            SettingsScreenWork *cur;

            cur = SUB;
            x = cur->padType;

            if (gOptions.buttonType != x || gOptions.vibration != cur->vibration) {
                gOptions.buttonType = x;
                gOptions.vibration = cur->vibration;
                func_0054A0C0();
                gUnsavedChanges[0] = 1;
                func_00549AC0();
            } else {
                func_00549AC0();
            }
        }
        return;
    }
    for (k = 0, t = D_00559AE0; k < 52; k++, t++) {
        if (k == 0x2C || k == 0x2E || (k == 0xD && SUB->vibration == 0) || (k == 0xE && SUB->vibration == 1)) {
            continue;
        }
        if (t->kind == 0) {
            func_0054BFF0(t, 1, -1);
        } else if (k >= 7 && k < 9) {
            if (k - 7 == SUB->line) {
                func_0054BFF0(t, 1, D_0023A44C);
            } else {
                func_0054BFF0(t, 1, D_0023A448);
            }
        } else if (k >= 0x11 && k < 0x1E) {
            func_0054BFF0(t, 1, D_00559D50[SUB->padType]);
        } else {
            func_0054BFF0(t, 1, D_0023A448);
        }
    }
    set_active_font_draw_order(-2);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    for (i = 0; i < 8; i++) {
        s = D_0055B090[i];
        x = D_00559A60[i].x;
        y = D_00559A60[i].y;
        width = D_00559A60[i].w;
        off = (width - strlen(s) * 10) / 2;
        set_active_font_cursor_xy(x + off, y + 2);
        draw_text_at_cursor(s);
    }
    {
        char **buttons = D_0055B140[SUB->padType];

        for (; i < 11; i++) {
            x = D_00559A60[i].x;
            y = D_00559A60[i].y;
            width = D_00559A60[i].w;
            line = &buttons[i] - 8;   /* match: entry i - 8, with the offset applied after the index */
            off = (width - strlen(*line) * 10) / 2;
            set_active_font_cursor_xy(x + off, y + 2);
            draw_text_at_cursor(*line);
        }
    }
    for (; i < 13; i++) {
        s = D_0055B090[i - 3];
        x = D_00559A60[i].x;
        y = D_00559A60[i].y;
        width = D_00559A60[i].w;
        off = (width - strlen(s) * 10) / 2;
        set_active_font_cursor_xy(x + off, y + 2);
        draw_text_at_cursor(s);
    }
    set_font_square_size(0x18);
    for (; i < 21; i++) {
        char letter[8];

        s = D_0055B090[i - 3];
        if (i == 0x11 && SUB->vibration == 0) {
            continue;
        }
        if (i == 0x12 && SUB->vibration == 1) {
            continue;
        }
        set_active_font_cursor_xy(D_00559A60[i].x, D_00559A60[i].y);
        if (i == 0xF) {
            letter[0] = (s8)SUB->padType + 'A';
            letter[1] = '\0';
            draw_text_at_cursor(letter);
        } else {
            draw_text_at_cursor(s);
        }
    }
}

/* A box as three pairs of halfwords (position, size, colour), copied to move it. */
typedef struct {
    struct {
        s16 a, b;
    } p[3];
} BoxPairs;

MenuText D_00559FA0[22] = {
    { 2, 0, 0, 0, 32, 640, 384 },
    { 3, 0, 0, 0, 32, 144, 56 },
    { 4, 0, 0, 144, 32, 48, 56 },
    { 5, 0, 0, 192, 32, 256, 56 },
    { 4, 0, 1, 448, 32, 48, 56 },
    { 3, 0, 0, 496, 32, 144, 56 },
    { 0, 1, 0, 0, 88, 640, 208 },
    { 0, 1, 0, 344, 128, 104, 32 },
    { 0, 1, 0, 184, 128, 104, 32 },
    { 0, 1, 0, 144, 176, 168, 32 },
    { 0, 1, 0, 144, 224, 168, 32 },
    { 20, 0, 0, 328, 136, 16, 16 },
    { 21, 0, 0, 448, 136, 16, 16 },
    { 13, 0, 0, 368, 200, 8, 8 },
    { 13, 0, 0, 384, 196, 8, 12 },
    { 13, 0, 0, 400, 192, 8, 16 },
    { 13, 0, 0, 416, 188, 8, 20 },
    { 13, 0, 0, 432, 184, 8, 24 },
    { 13, 0, 0, 448, 180, 8, 28 },
    { 13, 0, 0, 464, 176, 8, 32 },
    { 37, 0, 0, 112, 418, 16, 16 },
    { 53, 0, 0, 272, 418, 40, 16 },
};       /* the sound screen's boxes: 13 lines, 7 volume bar steps, 2 more */
MenuPos D_0055A0B0[12] = {
    { 242, 50 },
    { 206, 132 },
    { 360, 132 },
    { 348, 132 },
    { 168, 180 },
    { 168, 228 },
    { 320, 184 },
    { 480, 184 },
    { 320, 232 },
    { 480, 232 },
    { 130, 414 },
    { 320, 414 },
};        /* each line's place */
extern char *D_0055B190[];          /* the lines */

s32 request_stream_or_prior_transition(s32 a, s32 b, s32 c);
void stop_three_stream_channels(void);
void apply_stereo_mono_option(s32 sound);
void apply_bgm_volume(s32 vol);
void apply_se_volume(s32 vol);

/* The sound screen: Circle (0x10) accepts, 0x4000 restores the defaults; up and down pick output, music and
   effect volume, left and right change them (applied at once); on leaving, changes are kept.
   File 1 only. */
/* match: the pointer to the step and boxY's place among the locals fix the register order, as does x declared
   before cur in the last step. */
void step_sound_settings_screen(DemoTask *w, u16 pressed, u16 held) {
    MenuText *t;
    s16 *boxY;              /* the copied box's y, moved down for the second bar */
    s32 i;
    BoxPairs box;
    u8 *step = &SUB->step;

    switch (*step) {
    case 0:
        SUB->timer = 0x14;
        AreaFade_Start(8);
        request_stream_or_prior_transition(0, 0x3C, 0);
        SUB->step++;
        break;
    case 1:
        if (--SUB->timer == 0) {
            SUB->step++;
        }
        break;
    case 2:
        (*step)++;
        /* falls through */
    case 3:
        if (pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            stop_three_stream_channels();
            SUB->step++;
        } else if (pressed & 0x4000) {
            request_bank_twelve_sound_by_event(4);
            SUB->sound = 0;
            SUB->seVol = 7;
            SUB->bgmVol = 7;
            apply_stereo_mono_option(SUB->sound);
            apply_bgm_volume(SUB->bgmVol);
            apply_se_volume(SUB->seVol);
        } else {
            s32 pad = held | pressed;
            s32 v = func_0054A610(pad, SUB->line, 3, 1);

            if (v != SUB->line) {
                SUB->line = v;
            } else {
                switch (SUB->line) {
                case 0:
                    v = func_0054A680(pad, SUB->sound, 2, 1);
                    if (v != SUB->sound) {
                        SUB->sound = v;
                        apply_stereo_mono_option(SUB->sound);
                    }
                    break;
                case 1:
                    v = func_0054A700(pad, SUB->bgmVol, 8, 1);
                    if (SUB->bgmVol != v) {
                        SUB->bgmVol = v;
                        apply_bgm_volume(SUB->bgmVol);
                    }
                    break;
                case 2:
                    v = func_0054A700(pad, SUB->seVol, 8, 1);
                    if (SUB->seVol != v) {
                        SUB->seVol = v;
                        apply_se_volume(SUB->seVol);
                    }
                    break;
                case 3:
                    break;
                }
            }
        }
        break;
    case 4:
        SUB->timer = 10;
        AreaFade_Start(9);
        SUB->step++;
        break;
    case 5:
        if (--SUB->timer == 0) {
            u8 x;
            SettingsScreenWork *cur;

            stop_three_stream_channels();
            cur = SUB;
            x = cur->sound;
            if (gOptions.sound != x || gOptions.seVol != cur->seVol || gOptions.bgmVol != cur->bgmVol) {
                gOptions.sound = x;
                gOptions.seVol = SUB->seVol;
                gOptions.bgmVol = SUB->bgmVol;
                func_0054A0C0();
                gUnsavedChanges[0] = 1;
                func_00549AC0();
                return;
            }
            func_00549AC0();
            return;
        }
        break;
    }
    for (i = 0, t = D_00559FA0; i < 13; i++, t++) {
        if (t->kind == 0) {
            func_0054BFF0(t, 1, -1);
        } else if (i >= 8 && i < 11) {
            if (i - 8 == SUB->line) {
                func_0054BFF0(t, 1, D_0023A44C);
            } else {
                func_0054BFF0(t, 1, D_0023A448);
            }
        } else {
            func_0054BFF0(t, 1, D_0023A448);
        }
    }
    for (boxY = &box.p[1].b; i < 20; i++, t++) {
        box = *(BoxPairs *)t;
        if (i - 13 < SUB->bgmVol) {
            func_0054BFF0((MenuText *)&box, 1, -1);
        } else {
            func_0054BFF0((MenuText *)&box, 1, 0xFF404040);
        }
        *boxY += 0x30;
        func_0054BFF0((MenuText *)&box, 1, 0xFF404040);
        if (i - 13 < SUB->seVol) {
            func_0054BFF0((MenuText *)&box, 1, -1);
        } else {
            func_0054BFF0((MenuText *)&box, 1, 0xFF404040);
        }
    }
    for (; i < 22; i++, t++) {
        box = *(BoxPairs *)t;
        func_0054BFF0((MenuText *)&box, 1, -1);
    }
    set_active_font_draw_order(-2);
    set_font_square_size(0x18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    for (i = 0; i < 12; i++) {
        if (i == 2 && SUB->sound != 0) {
            continue;
        }
        if (i == 3 && SUB->sound == 0) {
            continue;
        }
        set_active_font_cursor_xy(D_0055A0B0[i].x, D_0055A0B0[i].y);
        draw_text_at_cursor(D_0055B190[i]);
    }
}

s32 sprintf(char *buf, const char *fmt, ...);
void func_0054C240(void);
void Brightness_DrawTint(void);
void step_brightness_screen(DemoTask *w, u16 pressed, u16 held);

MenuText D_00559D70[20] = {
    { 3, 0, 0, 0, 32, 144, 56 },
    { 4, 0, 0, 144, 32, 48, 56 },
    { 5, 0, 0, 192, 32, 256, 56 },
    { 4, 0, 1, 448, 32, 48, 56 },
    { 3, 0, 0, 496, 32, 144, 56 },
    { 23, 0, 0, 122, 240, 16, 16 },
    { 23, 0, 1, 504, 240, 16, 16 },
    { 25, 0, 0, 122, 288, 16, 16 },
    { 25, 0, 1, 504, 288, 16, 16 },
    { 24, 0, 0, 136, 240, 368, 16 },
    { 27, 0, 0, 122, 256, 16, 32 },
    { 28, 0, 0, 504, 256, 16, 32 },
    { 26, 0, 0, 136, 288, 368, 16 },
    { 29, 0, 0, 136, 256, 368, 32 },
    { 17, 0, 0, 128, 352, 128, 16 },
    { 17, 0, 0, 256, 352, 128, 16 },
    { 17, 0, 0, 384, 352, 128, 16 },
    { 18, 0, 0, 310, 320, 24, 24 },
    { 37, 0, 0, 112, 418, 16, 16 },
    { 53, 0, 0, 272, 418, 40, 16 },
};       /* the brightness screen's boxes */

extern MenuPos D_00559E60[];        /* each line's place */
extern char *D_0055B160[];          /* the lines */
extern f32 D_00239CC4;              /* how far the marker moves per step */
extern char D_00560E88[], D_00560E90[], D_00560E98[];

void Movie_StopAndDestroy(void);

/* How far the brightness marker moves for v steps.
   File 1 only. */
static inline s32 MarkerTravel(s32 v) {
    return D_00239CC4 * v;
}

/* The brightness screen: left and right (4, 8) set the brightness (two a step below 0x80 and from it, one above),
   shown as it goes; Circle (0x10) keeps it, 0x4000 resets it to 0x80.
   File 1 only. */
void step_brightness_screen(DemoTask *w, u16 pressed, u16 held) {
    s32 i;
    BoxPairs box;
    s32 v;
    MenuText *t;
    char buf[0x10];
    s32 old;
    s32 pad;
    u8 *step = &SUB->step;

    switch (*step) {
    case 0:
        Movie_StopAndDestroy();
        SUB->unk15C = 0;
        SUB->timer = 10;
        AreaFade_Start(10);
        SUB->step++;
        break;
    case 1:
        if (--SUB->timer == 0) {
            SUB->step++;
        }
        break;
    case 2:
        SUB->unk15 = 0;
        SUB->savedBrightness = gOptions.brightness;
        SUB->step++;
        break;
    case 3:
        if (pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            SUB->step++;
        } else if (pressed & 0x4000) {
            request_bank_twelve_sound_by_event(4);
            SUB->brightness = 0x80;
        } else {
            pad = held | pressed;
            if (pad & 4) {
                u8 *level = &SUB->brightness;

                old = *level - 0x80;
                if (old == 0) {
                    *level -= 2;
                } else if (old > 0) {
                    if (*level - 1 > 0x38) {
                        (*level)--;
                    }
                } else {
                    if (*level - 2 > 0x38) {
                        *level -= 2;
                    }
                }
                if (old != SUB->brightness - 0x80) {
                    request_bank_twelve_sound_by_event(2);
                }
            } else if (pad & 8) {
                u8 *level = &SUB->brightness;

                old = *level - 0x80;
                if (old == 0) {
                    (*level)++;
                } else if (old > 0) {
                    if (*level + 1 < 0xA4) {
                        (*level)++;
                    }
                } else {
                    if (*level + 2 < 0xA4) {
                        *level += 2;
                    }
                }
                if (old != SUB->brightness - 0x80) {
                    request_bank_twelve_sound_by_event(2);
                }
            }
        }
        break;
    case 4:
        SUB->timer = 10;
        AreaFade_Start(9);
        SUB->step++;
        break;
    case 5:
        if (--SUB->timer == 0) {
            SettingsScreenWork *cur = SUB;

            if (cur->savedBrightness != gOptions.brightness) {
                gOptions.brightness = cur->brightness;
                func_0054A0C0();
                gUnsavedChanges[0] = 1;
                func_00549AC0();
                return;
            }
            gOptions.brightness = cur->savedBrightness;
            func_00549AC0();
            return;
        }
        break;
    }
    gOptions.brightness = SUB->brightness;
#ifdef VERSION_F1_US
    func_0054C240();    /* the US discs do this before the sprites, and write two more texts below */
#endif
    for (t = D_00559D70, i = 0; i < 17; i++, t++) {
        if (t->kind == 0) {
            func_0054BFF0(t, 1, -1);
        } else if (i == 5) {
            func_0054BFF0(t, 1, D_0023A44C);
        } else {
            func_0054BFF0(t, 1, D_0023A448);
        }
    }
    box = *(BoxPairs *)t;
    t++;
    v = SUB->brightness - 0x80;
    if (v != 0) {
        if (v > 0) {
            s32 d = MarkerTravel(v);

            box.p[1].a += d;
        } else {
            s32 d = MarkerTravel(-v / 2);

            box.p[1].a -= d;
        }
    }
    func_0054BFF0((MenuText *)&box, 1, -1);
    for (i = 0; i < 2; i++, t++) {
        func_0054BFF0(t, 1, -1);
    }
#ifndef VERSION_F1_US
    func_0054C240();
#endif
    set_active_font_draw_order(-2);
    set_font_square_size(0x18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    for (i = 0; i < JP_US(5, 7); i++) {
        set_active_font_cursor_xy(D_00559E60[i].x, D_00559E60[i].y);
        draw_text_at_cursor(D_0055B160[i]);
    }
    if (v == 0) {
        sprintf(buf, D_00560E88, v);
    } else if (v > 0) {
        sprintf(buf, D_00560E90, v);
    } else {
        sprintf(buf, D_00560E98, v / 2);
    }
    set_active_font_cursor_xy(0x20C, 0x158);
    draw_text_at_cursor(buf);
    Brightness_DrawTint();
}

MenuText D_00559E80[22] = {
    { 2, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 64, 32, 512, 384 },
    { 3, 0, 0, 0, 32, 144, 56 },
    { 4, 0, 0, 144, 32, 48, 56 },
    { 5, 0, 0, 192, 32, 256, 56 },
    { 4, 0, 1, 448, 32, 48, 56 },
    { 3, 0, 0, 496, 32, 144, 56 },
    { 23, 0, 0, 256, 192, 16, 16 },
    { 23, 0, 1, 368, 192, 16, 16 },
    { 25, 0, 0, 256, 304, 16, 16 },
    { 25, 0, 1, 368, 304, 16, 16 },
    { 24, 0, 0, 272, 192, 96, 16 },
    { 27, 0, 0, 256, 208, 16, 96 },
    { 28, 0, 0, 368, 208, 16, 96 },
    { 26, 0, 0, 272, 304, 96, 16 },
    { 29, 0, 0, 272, 208, 96, 96 },
    { 19, 0, 0, 312, 200, 16, 16 },
    { 20, 0, 0, 264, 248, 16, 16 },
    { 21, 0, 0, 360, 248, 16, 16 },
    { 22, 0, 0, 312, 296, 16, 16 },
    { 37, 0, 0, 112, 418, 16, 16 },
    { 53, 0, 0, 272, 418, 40, 16 },
};       /* the screen position screen's boxes */
/* Locations of the three screen adjustment labels. */
MenuPos D_00559F88[] = { { 242, 50 }, { 130, 414 }, { 320, 414 } };
extern char *D_0055B178[];          /* the lines */
extern char D_00560ED8[], D_00560EE0[], D_00560EE8[];   /* the sideways offset: zero, positive, negative */
extern char D_00560EF0[], D_00560EF8[], D_00560F00[];   /* the same, up and down */

char *strcpy(char *dst, const char *src);
void set_screen_adjust(s32 x, s32 y);

/* The screen position screen: the directions (held: 8 right, 4 left, 2 down, 1 up) move the picture, 0x4000 centres
   it, Circle (0x10) keeps it.
   File 1 only. */
void step_position_screen(DemoTask *w, u16 pressed, u16 held) {
    s32 i;
    MenuText *t;
    char buf[0x10];
    s32 v;

    switch (SUB->step) {
    case 0:
        Movie_StopAndDestroy();
        SUB->unk15C = 0;
        SUB->timer = 10;
        AreaFade_Start(10);
        SUB->step++;
        break;
    case 1:
        if (--SUB->timer == 0) {
            SUB->step++;
        }
        break;
    case 2:
        if (pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            SUB->step++;
        } else {
            if (pressed & 0x4000) {
                request_bank_twelve_sound_by_event(4);
                SUB->adjustX = 0;
                SUB->adjustY = 0;
            }
            if (held & 8) {
                if (SUB->adjustX < 10) {
                    SUB->adjustX++;
                    request_bank_twelve_sound_by_event(2);
                }
            }
            if (held & 4) {
                if (SUB->adjustX > -10) {
                    SUB->adjustX--;
                    request_bank_twelve_sound_by_event(2);
                }
            }
            if (held & 2) {
                if (SUB->adjustY < 10) {
                    SUB->adjustY += 2;
                    request_bank_twelve_sound_by_event(2);
                }
            }
            if (held & 1) {
                if (SUB->adjustY > -10) {
                    SUB->adjustY -= 2;
                    request_bank_twelve_sound_by_event(2);
                }
            }
            set_screen_adjust(SUB->adjustX, SUB->adjustY);
        }
        break;
    case 3:
        SUB->timer = 10;
        AreaFade_Start(9);
        SUB->step++;
        break;
    case 4:
        if (--SUB->timer == 0) {
            s8 x;
            SettingsScreenWork *cur = SUB;

            x = cur->adjustX;
            if (x != gOptions.adjustX || cur->adjustY != gOptions.adjustY) {
                gOptions.adjustX = x;
                gOptions.adjustY = cur->adjustY;
                func_0054A0C0();
                gUnsavedChanges[0] = 1;
                func_00549AC0();
                return;
            }
            func_00549AC0();
            return;
        }
        break;
    }
    for (i = 0, t = D_00559E80; i < 22; i++, t++) {
        if (t->kind == 0) {
            func_0054BFF0(t, 1, -1);
        } else {
            func_0054BFF0(t, 1, D_0023A448);
        }
    }
    set_active_font_draw_order(-2);
    set_font_square_size(0x18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    for (i = 0; i < 3; i++) {
        set_active_font_cursor_xy(D_00559F88[i].x, D_00559F88[i].y);
        draw_text_at_cursor(D_0055B178[i]);
    }
    set_active_font_cursor_xy(0x120, 0xE8);
    v = SUB->adjustX;
    if (v == 0) {
        strcpy(buf, D_00560ED8);
    } else if (v > 0) {
        sprintf(buf, D_00560EE0, v);
    } else {
        sprintf(buf, D_00560EE8, v);
    }
    draw_text_at_cursor(buf);
    set_active_font_cursor_xy(0x120, 0x108);
    v = SUB->adjustY;
    if (v == 0) {
        strcpy(buf, D_00560EF0);
    } else if (v > 0) {
        sprintf(buf, D_00560EF8, v / 2);
    } else {
        sprintf(buf, D_00560F00, v / 2);
    }
    draw_text_at_cursor(buf);
}

MenuText D_0055A0E0[6] = {
    { 2, 0, 0, 0, 32, 640, 384 },
    { 3, 0, 0, 0, 32, 144, 56 },
    { 4, 0, 0, 144, 32, 48, 56 },
    { 5, 0, 0, 192, 32, 256, 56 },
    { 4, 0, 1, 448, 32, 48, 56 },
    { 3, 0, 0, 496, 32, 144, 56 },
};       /* the save data screen's boxes, then its three line boxes, */
MenuText D_0055A128[3] __attribute__((aligned(4))) = {
    { 0, 1, 0, 240, 136, 160, 32 },
    { 0, 1, 0, 240, 200, 160, 32 },
    { 0, 1, 0, 200, 264, 240, 32 },
};
/* The auto save mark, on or off, and the frame. */
MenuText D_0055A14C[1] __attribute__((aligned(4))) = {
    { 20, 0, 0, 360, 272, 16, 16 },
};
MenuText D_0055A158[1] __attribute__((aligned(4))) = {
    { 21, 0, 0, 424, 272, 16, 16 },
};
MenuText D_0055A164[1] __attribute__((aligned(4))) = {
    { 37, 0, 0, 272, 418, 16, 16 },
};
MenuText D_0055A170[16] = {
    { 2, 0, 0, 0, 32, 640, 384 },
    { 3, 0, 0, 0, 32, 144, 56 },
    { 4, 0, 0, 144, 32, 48, 56 },
    { 5, 0, 0, 192, 32, 256, 56 },
    { 4, 0, 1, 448, 32, 48, 56 },
    { 3, 0, 0, 496, 32, 144, 56 },
    { 23, 0, 0, 96, 128, 16, 16 },
    { 23, 0, 1, 528, 128, 16, 16 },
    { 25, 0, 0, 96, 280, 16, 16 },
    { 25, 0, 1, 528, 280, 16, 16 },
    { 24, 0, 0, 112, 128, 416, 16 },
    { 27, 0, 0, 96, 144, 16, 136 },
    { 28, 0, 0, 528, 144, 16, 136 },
    { 26, 0, 0, 112, 280, 416, 16 },
    { 29, 0, 0, 112, 144, 416, 136 },
    { 0, 0, 0, 0, 0, 0, 0 },
};       /* the message's boxes */
extern MenuPos D_0055A230[];        /* each line's place */
extern char *D_0055B1C0[];          /* the lines */
extern u8 gAutosaveOn[];             /* auto save is on */

void func_001C0940(s32 slot, s32 task);
s32 func_001C0C20(void);
void func_005498E0(void);

#ifdef VERSION_F1_US
/* The DNAS data loading of src/engine/starting_up/bootinit.c, which the US discs also run after a load here. */
void PatchLoadinDNAS_Init(void);
s32 func_001D99C0(void);            /* runs it one step; not 0 once it is done */
#endif

/* The save data screen: save, load, or auto save on and off (left and right on the third line); Circle (0x10)
   leaves. Saving and loading show a message while the memory card task runs.
   File 1 only. */
void step_save_data_screen(DemoTask *w, u16 pressed, u16 held) {
    s32 i;
    MenuText *t;

    switch (SUB->step) {
    case 0:
        Movie_StopAndDestroy();
        SUB->unk15C = 0;
        SUB->timer = 10;
        AreaFade_Start(10);
        SUB->step++;
        break;
    case 1:
        if (--SUB->timer == 0) {
            SUB->step++;
        }
        break;
    case 2:
        if (pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            SUB->step = 8;
        } else if (pressed & PAD_OK) {
            switch (SUB->line) {
            case 0:
                request_bank_twelve_sound_by_event(4);
                SUB->step = 3;
                SUB->unk3 = 0;
                break;
            case 1:
                request_bank_twelve_sound_by_event(4);
                SUB->step = 4;
                SUB->unk3 = 1;
                break;
            case 2:
                break;
            }
        } else if (held & 1) {
            SettingsScreenWork *cur = SUB;

            if (cur->line != 0) {
                cur->line--;
                request_bank_twelve_sound_by_event(2);
            }
        } else if (held & 2) {
            if (SUB->line <= 1) {
                request_bank_twelve_sound_by_event(2);
                SUB->line++;
            }
        } else if (SUB->line == 2) {
            if (pressed & 8) {
                if (gAutosaveOn[0] == 0) {
                    gAutosaveOn[0] = 1;
                    request_bank_twelve_sound_by_event(2);
                    SUB->step = 6;
                }
            } else if (pressed & 4) {
                if (gAutosaveOn[0] == 1) {
                    gUnsavedChanges[0] = 1;
                    gAutosaveOn[0] = 0;
                    request_bank_twelve_sound_by_event(2);
                }
            }
        }
        break;
    case 3:
        func_001C0940(1, 1);
        SUB->step = 5;
        break;
    case 4:
        func_001C0940(1, 2);
        SUB->step = 7;
        break;
    case 5:
        if (func_001C0C20() == 0) {
            func_005498E0();
            SUB->step = 2;
        }
        break;
    case 6:
        func_001C0940(1, 3);
        SUB->step = 5;
        break;
    case 7:
        if (func_001C0C20() == 0) {
            func_005498E0();
#ifdef VERSION_F1_US
            /* The US discs load the DNAS data again after a load, before going back to the list. */
            SUB->step = 10;
            PatchLoadinDNAS_Init();
#else
            SUB->step = 2;
#endif
        }
        break;
    case 8:
        SUB->timer = 10;
        AreaFade_Start(9);
        SUB->step++;
        break;
    case 9:
        if (--SUB->timer == 0) {
            func_00549AC0();
            return;
        }
        break;
#ifdef VERSION_F1_US
    case 10:
        if (func_001D99C0() != 0) {
            SUB->step = 2;
        }
        break;
#endif
    }
    switch (SUB->step) {
    case 0:
    case 1:
    case 2:
    case 8:
    case 9:
        func_0054BFF0(D_0055A0E0, 6, -1);
        for (i = 6, t = D_0055A128; i < 9; i++, t++) {
            if (i - 6 == SUB->line) {
                func_0054BFF0(t, 1, D_0023A44C);
            } else {
                func_0054BFF0(t, 1, D_0023A448);
            }
        }
        if (gAutosaveOn[0] == 1) {
            func_0054BFF0(D_0055A14C, 1, -1);
        } else {
            func_0054BFF0(D_0055A158, 1, -1);
        }
        func_0054BFF0(D_0055A164, 1, -1);
        set_active_font_draw_order(-2);
        set_font_square_size(0x18);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        for (i = 0; i < 7; i++) {
            if (gAutosaveOn[0] == 1) {
                if (i == 4) {
                    continue;
                }
            } else if (i == 5) {
                continue;
            }
            set_active_font_cursor_xy(D_0055A230[i].x, D_0055A230[i].y);
            draw_text_at_cursor(D_0055B1C0[i]);
        }
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
#ifdef VERSION_F1_US
    case 10:
#endif
        func_0054BFF0(D_0055A170, 0xF, -1);
        set_active_font_draw_order(-2);
        set_font_square_size(0x18);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_cursor_xy(D_0055A230[0].x, D_0055A230[0].y);
        draw_text_at_cursor(D_0055B1C0[SUB->line + 1]);
        break;
    }
}

#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
void set_active_font_no_shadow(s32 a);
#endif

#ifdef VERSION_F1_PAL
#define func_0054C370 run_no_demo_page
/* The PAL disc has no network, so no demo page questions either: nothing.
   PAL File 1 only. */
static void run_no_demo_page(DemoPages *p, DemoTask *w) {
}
#endif

/* The demo screen's pages: sets its work up, runs the pages (func_0054C370) until page 100, then
   goes back to the title.
   File 1 only. */
void func_0054CBB0(DemoTask *w) {
    u16 pressed = w->pressed;

    switch (w->sub) {
    case 0:
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
        set_active_font_no_shadow(1);   /* the US and PAL discs draw these pages' text without its shadow */
#endif
        D_0023BE40 = w->demo;
        memset(D_0023BE40, 0, sizeof(OptionWork));
        ((MenuWork *)D_0023BE40)->tex[0] = w->tex[0];
        ((MenuWork *)D_0023BE40)->tex[1] = w->tex[1];
        ((MenuWork *)D_0023BE40)->tex[2] = w->tex[2];
        ((MenuWork *)D_0023BE40)->tex[3] = w->tex[3];
        ((MenuWork *)D_0023BE40)->unk58 = 0;
        ((MenuWork *)D_0023BE40)->unk60 = 0;
        AreaFade_Start(10);
        ((MenuWork *)D_0023BE40)->wait = 10;
        w->sub++;
        break;
    case 1:
        if (--((MenuWork *)D_0023BE40)->wait == 0) {
            load_download_sound_bank();
            request_bank_twelve_sound_by_event(0);
            D_0023BE44 = (DemoPages *)gOptionsWorkMemory[0];
            memset(D_0023BE44, 0, 0x30);
            w->sub++;
        }
        break;
    case 2:
        D_0023BE44->pressed = pressed;
        func_0054C370(D_0023BE44, w);
        if (D_0023BE44->page == 100) {
            w->sub++;
        }
        break;
    case 3:
        AreaFade_Start(9);
        ((MenuWork *)D_0023BE40)->wait = 10;
        w->sub++;
        break;
    case 4:
        if (--((MenuWork *)D_0023BE40)->wait == 0) {
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
            set_active_font_no_shadow(0);
#endif
            flSndAllStop();
            AreaFade_ResetAndClearPause();
            load_start_sound_bank();
            clear_session_byte_3243CD();
            return_to_main_menu(w);
            func_0054BFE0();
            return;
        }
        break;
    }
    if (w->sub >= 2) {
        if (D_0023BE44->page >= 3 && D_0023BE44->page < 11) {
            func_0054CEC0();
        } else {
            func_0054CDD0();
        }
    }
}

/* Draws the page's boxes (6 once past page 10, 15 before) and its heading centred.
   File 1 only. */
void func_0054CDD0(void) {
    MenuText *t;
    s32 i;
    s32 width;

    t = D_0055A250;
    if (D_0023BE44->page > 10) {
        for (i = 0; i < 6; i++, t++) {
            func_0054BFF0(t, 1, -1);
        }
    } else {
        for (i = 0; i < 15; i++, t++) {
            func_0054BFF0(t, 1, -1);
        }
    }
    set_active_font_draw_order(-2);
    set_font_square_size(0x18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    width = strlen(D_0023A780);
    set_active_font_cursor_xy((0x280 - width * 12) / 2, 0x32);
    draw_text_at_cursor(D_0023A780);
}

typedef struct {
    s16 x;
    s16 y;
} PagePos;
MenuText D_0055A310[16] = {
    { 2, 0, 0, 0, 32, 640, 384 },
    { 3, 0, 0, 0, 32, 144, 56 },
    { 4, 0, 0, 144, 32, 48, 56 },
    { 5, 0, 0, 192, 32, 256, 56 },
    { 4, 0, 1, 448, 32, 48, 56 },
    { 3, 0, 0, 496, 32, 144, 56 },
    { 23, 0, 0, 64, 96, 16, 16 },
    { 23, 0, 1, 560, 96, 16, 16 },
    { 25, 0, 0, 64, 176, 16, 16 },
    { 25, 0, 1, 560, 176, 16, 16 },
    { 24, 0, 0, 80, 96, 480, 16 },
    { 27, 0, 0, 64, 112, 16, 64 },
    { 28, 0, 0, 560, 112, 16, 64 },
    { 26, 0, 0, 80, 176, 480, 16 },
    { 29, 0, 0, 80, 112, 480, 64 },
    { 0, 0, 0, 0, 0, 0, 0 },
};
MenuText D_0055A3D0[4] = {
    { 30, 0, 0, 64, 200, 16, 16 },
    { 31, 0, 0, 80, 200, 480, 16 },
    { 30, 0, 1, 560, 200, 16, 16 },
    { 32, 0, 0, 68, 204, 0, 8 },
};
extern f32 D_00239CC8;
extern PagePos D_0023A450[2];
extern char *D_0023A784;
char **get_hdd_install_msg_group(s32 a);
void func_0054D050(void);

/* A page of the demo: its boxes, the bar (page 10 has none), the two prompts and the heading.
   File 1 only. */
void func_0054CEC0(void) {
    MenuText bar;
    MenuText *t;
    f32 len;
    s32 i;
    s32 width;
    char **msg;

    set_active_font_draw_order(-2);
    set_font_square_size(0x12);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    func_0054BFF0(D_0055A310, 0xF, -1);
    if (D_0023BE44->page != 10) {
        len = D_0023BE44->percent;
        if (len < 0.0f) {
            len = 0.0f;
        }
        for (t = D_0055A3D0, i = 0; i < 3; i++, t++) {
            func_0054BFF0(t, 1, -1);
        }
        bar = *t;
        bar.w = D_00239CC8 * len;
        func_0054BFF0(&bar, 1, -1);
        func_0054D050();
        msg = get_hdd_install_msg_group(9);
        set_active_font_cursor_xy(D_0023A450[0].x, D_0023A450[0].y);
        draw_text_at_cursor(msg[0]);
        set_active_font_cursor_xy(D_0023A450[1].x, D_0023A450[1].y);
        draw_text_at_cursor(msg[1]);
    }
    set_font_square_size(0x18);
    width = strlen(D_0023A784);
    set_active_font_cursor_xy((0x280 - width * 12) / 2, 0x32);
    draw_text_at_cursor(D_0023A784);
}

/* A count as a page shows it (at most 9999).
   File 1 only. */
static inline s32 PageCount(s32 n) {
    /* match: written as a self-assigning ternary the branch keeps its delay slot empty. */
    n = n > 9999 ? 9999 : n;
    return n;
}

extern char gRecordPageLines[][0x100];    /* the record page's lines */
extern char *D_002167B0[];           /* per scenario, two pieces of its name */
extern char *D_00216790[];
extern char *D_00216770[];
char *D_0055B200[4] = {
    "(EASY)", "(NORMAL)",
    "(HARD)", "(VERY HARD)",
};           /* the four columns' headings */
extern u8 D_00306645[];
extern f32 D_00239CC0;
char D_00560FA0[] = "<c1>\201y\212\356\226{\203f\201[\203^(\221\215\215\207)\201z<c0>";
char D_00560FC0[] = "<c2>\201\203\203v\203\214\203C\216\236\212\324\201\204<c0>";
char D_00560FD8[] = "%4d\216\236\212\324%2d\225\252";
char D_00560FF0[] = "<c2>\201\203\203\212\203U\203\213\203g\203|\203C\203\223\203g\201\204<c0>";
char D_00561010[] = "%7d\203|\203C\203\223\203g";
char D_00561020[] = "<c2>\201\203\203L\203\203\203\211\203N\203^\201[\216g\227p\227\246\201\204<c0>";
char D_00561040[] = "KEVIN =%3d\201\223       MARK  =%3d\201\223       JIM   =%3d\201\223";
char D_00561080[] = "GEORGE=%3d\201\223       DAVID =%3d\201\223       ALYSSA=%3d\201\223";
char D_005610C0[] = "YOKO  =%3d\201\223       CINDY =%3d\201\223       \202\273\202\314\221\274=%3d\201\223";
char D_00561100[] = "<c2>\201\203\210\332\223\256\213\227\227\243\201\204<c0>";
extern char D_00561118[];
char D_00561120[] = "<c2>\201\203\220\266\221\266\227\246\201\204<c0>";
extern char D_00561138[];
char D_00561140[] = "<c2>\201\203\214\222\215N\217\363\221\324\201\204<c0>";
char D_00561158[] = "FINE     %3d\201\223";
char D_00561168[] = "CAUTION  %3d\201\223";
char D_00561178[] = "DANGER   %3d\201\223";
char D_00561188[] = "POISON   %3d\201\223";
char D_00561198[] = "BLEED    %3d\201\223";
char D_005611B0[] =
    "<c2>\201\203\203Q\201[\203\200\217I\227\271\216\236\202\314\225\275\213\317\212\264\220\365\227\246\201\204<c0>";
char D_005613B0[] = "<c1>\201y\220\355\223\254\201\225\213\246\227\315\203f\201[\203^(\221\215\215\207)\201z<c0>";
char D_005613E0[] = "<c2>\201\203\211\361\225\234\203A\203C\203e\203\200\216g\227p\211\361\220\224\201\204<c0>";
extern char D_00561408[];
char D_00561410[] =
    "<c2>\201\203\225\220\212\355\203J\203e\203S\203\212\201[\226\210\202\314\216g\227p\227\246\201\204<c0>";
char D_00561438[] = "\221\305\214\202    %3d\201\223";
char D_00561448[] = "\217e\211\316\212\355  %3d\201\223";
char D_00561458[] = "\221f\216\350    %3d\201\223";
char D_00561468[] = "\202\273\202\314\221\274  %3d\201\223";
char D_00561480[] =
    "<c2>\201\203\225m\216\200\217\363\221\324\202\314\222\207\212\324\202\360\217\225\202\257\213N\202\261\202\265"
    "\202\275\211\361\220\224\201\204<c0>";
char D_005614B0[] =
    "<c2>\201\203\225m\216\200\217\363\221\324\202\251\202\347\217\225\202\257\202\304\202\340\202\347\202\301\202"
    "\275\211\361\220\224\201\204<c0>";
char D_005614E0[] = "<c2>\201\203\203A\203C\203e\203\200\214\360\212\267\201\204<c0>";
char D_00561500[] = "\203A\203C\203e\203\200\215\267\202\265\217o\202\265  %4d\211\361";
char D_00561520[] = "\203A\203C\203e\203\200\216\363\202\257\216\346\202\350  %4d\211\361";
char D_00561540[] =
    "<c2>\201\203\222\315\202\334\202\352\202\304\202\242\202\351\222\207\212\324\202\360\217\225\202\257\202\275"
    "\211\361\220\224\201\204<c0>";
char D_005611E0[] = "<c1>\201y\203V\203i\203\212\203I\203v\203\214\203C\203f\201[\203^\201z<c0>";
char D_00561210[] = "<c2>\201\203\203V\203i\203\212\203I\226\210\202\314\203N\203\212\203A\211\361\220\224\201\204<c0>";
char D_00561240[] = "%s %s %4d\211\361/%4d\211\361";
char D_00561260[] =
    "<c2>\201\203\203L\203\203\203\211\203N\203^\201[\225\312\203V\203i\203\212\203I\203N\203\212\203A\203f\201["
    "\203^\201\204<c0>";
char D_00561290[] = "<c3>%s %s %s<c0>";
char D_005612B0[] = "KEVIN =%4d\211\361       MARK  =%4d\211\361       JIM   =%4d\211\361";
char D_005612F0[] = "GEORGE=%4d\211\361       DAVID =%4d\211\361       ALYSSA=%4d\211\361";
char D_00561330[] = "YOKO  =%4d\211\361       CINDY =%4d\211\361       \202\273\202\314\221\274=%4d\211\361";
char D_00561370[] = "<c2>\201\203\203V\203i\203\212\203I\222B\220\254\215\200\226\332\201\204<c0>";
char D_00561390[] = "<c3>%s %s<c0>";
extern char D_005613A0[];
char D_005617C0[] = "<c1>\201y\203X\203y\203V\203\203\203\213\203A\203C\203e\203\200\203f\201[\203^\201z<c0>";
char D_005617F0[] =
    "<c2>\201\203\212e\203V\203i\203\212\203I\226\210\202\314\212l\223\276SP\203A\203C\203e\203\200\201\204<c0>";
char D_00561820[] =
    "<c2>\201\203\203L\203\203\203\211\203N\203^\201[\226\210\202\314\212l\223\276SP\203A\203C\203e\203\200\201\204"
    "<c0>";
char D_00561850[] = "<c3>KEVIN<c0>";
char D_00561860[] = "<c3>MARK<c0>";
char D_00561870[] = "<c3>JIM<c0>";
char D_00561880[] = "<c3>GEORGE<c0>";
char D_00561890[] = "<c3>DAVID<c0>";
char D_005618A0[] = "<c3>ALYSSA<c0>";
char D_005618B0[] = "<c3>YOKO<c0>";
char D_005618C0[] = "<c3>CINDY<c0>";
s32 sprintf(char *s, const char *f, ...);
char *decode_event_list_text(s32 file, s32 item);  /* an item's name */
char *decode_description_name(s32 n);                /* a description's name */
void func_0034D2B0(u8 n, u8 *out);
void func_0034D3C0(u8 n, u8 *out);
void func_0034D120(u8 n, u8 *out);
s8 func_0034D020(u8 n);
u8 func_0034D4C0(u8 n);

/* match: a count capped at 9999, read twice (a local instead changes the register use). */
#define CAP9999(n) ((n) > 9999 ? 9999 : (n))

/* A bit per description found, for D_00306645. */
#define FOUND(n) (gSystemSave.unk24[D_00306645[0]][(n) / 32] & (1 << ((n) % 32)))

/* A group of 20 descriptions: its heading, then the ones found. */
#define FOUND_GROUP(heading, first)                                                 \
    strcpy(gRecordPageLines[line], heading);                                              \
    for (j = (first); j < (first) + 20; j++) {                                      \
        if (FOUND(j)) {                                                             \
            line++;                                                                 \
            sprintf(gRecordPageLines[line], D_005613A0, decode_description_name(j));                \
        }                                                                           \
    }

#ifndef VERSION_F1_PAL    /* the PAL disc's pages: regional/menus/records_pages_f1.c */
/* The record pages, each filling gRecordPageLines's lines for one file's block of the save and returning how
   many there are. First: the play time, the money, the share of each kind of enemy beaten, the
   distance, the items, the shares of func_0034D120 and func_0034D4C0.
   File 1 only. */
#pragma push
#pragma optimization_level 4
static inline s32 PlayPage(s32 file) {
    u8 pct[9];
    u32 t;
    s32 h;
    s32 m;
    u32 money;
    f32 dist;

    memset(gRecordPageLines, 0, 0x40000);
    strcpy(gRecordPageLines[0], D_00560FA0);
    strcpy(gRecordPageLines[1], D_00560FC0);
    t = gSystemSave.file[file].unk0;
    t = t > 0x405F7DFFU ? 0x405F7DFF : t;
    h = (s32)t / 108000;
    m = (s32)(t - h * 108000) / 1800;
    sprintf(gRecordPageLines[2], D_00560FD8, h, m);
    strcpy(gRecordPageLines[4], D_00560FF0);
    money = gSystemSave.unk41B4;
    money = money > 9999999U ? 9999999 : money;
    sprintf(gRecordPageLines[5], D_00561010, money);
    strcpy(gRecordPageLines[7], D_00561020);
    func_0034D2B0(file, pct);
    sprintf(gRecordPageLines[8], D_00561040, pct[0], pct[1], pct[2]);
    sprintf(gRecordPageLines[9], D_00561080, pct[3], pct[4], pct[5]);
    sprintf(gRecordPageLines[10], D_005610C0, pct[6], pct[7], pct[8]);
    strcpy(gRecordPageLines[12], D_00561100);
#ifdef VERSION_F1_US
    /* The US discs show the distance in miles. */
    dist = 0.62f * ((f32)gSystemSave.file[file].unk4 / (f32)100000);
#else
    dist = (f32)gSystemSave.file[file].unk4 / (f32)100000;
#endif
    if (dist > 9999.999f) {
        dist = 9999.999f;
    }
    sprintf(gRecordPageLines[13], D_00561118, dist);
    strcpy(gRecordPageLines[15], D_00561120);
    sprintf(gRecordPageLines[16], D_00561138, func_0034D020(file));
    strcpy(gRecordPageLines[18], D_00561140);
    func_0034D120(file, pct);
    sprintf(gRecordPageLines[19], D_00561158, pct[0]);
    sprintf(gRecordPageLines[20], D_00561168, pct[1]);
    sprintf(gRecordPageLines[21], D_00561178, pct[2]);
    sprintf(gRecordPageLines[22], D_00561188, pct[3]);
    sprintf(gRecordPageLines[23], D_00561198, pct[4]);
    strcpy(gRecordPageLines[25], D_005611B0);
    sprintf(gRecordPageLines[26], D_00561138, func_0034D4C0(file));
    return 27;
}

/* Returns the first play-record page (calls PlayPage with 1).
   File 1 only. */
s32 func_0054D8D0(void) {
    return PlayPage(1);
}
#pragma pop

/* Each of the five scenarios' two counts, its records' nine counts in four columns, and its items.
   File 1 only. */
static inline s32 ScenarioPage(s32 file) {
    s32 v[9];
    s32 line;
    s32 i;
    s32 j;
    s32 k;

    memset(gRecordPageLines, 0, 0x40000);
    line = 0;
    strcpy(gRecordPageLines[0], D_005611E0);
    line++;
    strcpy(gRecordPageLines[line], D_00561210);
    for (i = 0; i <= 4; i++) {
        if (gSystemSave.file[file].unk1CC8[i >> 5] & (1 << (i % 32))) {
            s32 a;
            s32 b;

            line++;
            a = CAP9999(gSystemSave.file[file].record[i].unk2);
            b = CAP9999(gSystemSave.file[file].record[i].unk0);
            sprintf(gRecordPageLines[line], D_00561240, D_002167B0[i], D_00216790[i], a, b);
        }
    }
    line += 2;
    strcpy(gRecordPageLines[line], D_00561260);
    for (i = 0; i <= 4; i++) {
        if (gSystemSave.file[file].unk1CC8[i >> 5] & (1 << (i % 32))) {
            for (j = 0; j < 4; j++) {
                for (k = 0; k < 9; k++) {
                    v[k] = CAP9999(gSystemSave.file[file].record[i].count[k][j]);
                }
                line++;
                sprintf(gRecordPageLines[line], D_00561290, D_002167B0[i], D_00216770[i], D_0055B200[j]);
                line++;
                sprintf(gRecordPageLines[line], D_005612B0, v[0], v[1], v[2]);
                line++;
                sprintf(gRecordPageLines[line], D_005612F0, v[3], v[4], v[5]);
                line++;
                sprintf(gRecordPageLines[line], D_00561330, v[6], v[7], v[8]);
            }
            line++;
        }
    }
    strcpy(gRecordPageLines[line + 2], D_00561370);
    line += 3;
    for (i = 0; i <= 4; i++) {
        if (gSystemSave.file[file].unk1CC8[i >> 5] & (1 << (i % 32))) {
            sprintf(gRecordPageLines[line], D_00561390, D_002167B0[i], D_00216770[i]);
            line++;
            for (j = 0; j < 64; j++) {
                if (gSystemSave.itemBits[i][j >> 5] & (1 << (j & 0x1F))) {
                    sprintf(gRecordPageLines[line], D_005613A0, decode_event_list_text(i, j));
                    line++;
                }
            }
        }
        line++;
    }
    return line;
}

/* Returns the single-player scenario clear records page.
   File 1 only. */
s32 format_single_play_scenario_clear(void) {
    return ScenarioPage(1);
}

/* The use of items (func_0034D3C0's shares) and the file's six counts.
   File 1 only. */
static inline s32 ItemPage(s32 file) {
    u8 pct[4];

    memset(gRecordPageLines, 0, 0x40000);
    strcpy(gRecordPageLines[0], D_005613B0);
    strcpy(gRecordPageLines[1], D_005613E0);
    sprintf(gRecordPageLines[2], D_00561408, PageCount(gSystemSave.file[file].unk1CBC[0]));
    strcpy(gRecordPageLines[4], D_00561410);
    func_0034D3C0(file, pct);
    sprintf(gRecordPageLines[5], D_00561438, pct[0]);
    sprintf(gRecordPageLines[6], D_00561448, pct[1]);
    sprintf(gRecordPageLines[7], D_00561458, pct[2]);
    sprintf(gRecordPageLines[8], D_00561468, pct[3]);
    strcpy(gRecordPageLines[10], D_00561480);
    sprintf(gRecordPageLines[11], D_00561408, PageCount(gSystemSave.file[file].unk1CBC[1]));
    strcpy(gRecordPageLines[13], D_005614B0);
    sprintf(gRecordPageLines[14], D_00561408, PageCount(gSystemSave.file[file].unk1CBC[2]));
    strcpy(gRecordPageLines[16], D_005614E0);
    sprintf(gRecordPageLines[17], D_00561500, PageCount(gSystemSave.file[file].unk1CBC[3]));
    sprintf(gRecordPageLines[18], D_00561520, PageCount(gSystemSave.file[file].unk1CBC[4]));
    strcpy(gRecordPageLines[20], D_00561540);
    sprintf(gRecordPageLines[21], D_00561408, PageCount(gSystemSave.file[file].unk1CBC[5]));
    return 22;
}

/* Returns the single-player battle records page.
   File 1 only. */
s32 format_single_play_battle(void) {
    return ItemPage(1);
}

char D_00561570[] = "<c1>\201y\203X\203y\203V\203\203\203\213\203f\201[\203^\201z<c0>";
char D_00561590[] =
    "<c2>\201\203\225\220\212\355\226\242\216g\227p\202\305\203N\203\212\203A\202\265\202\275\203V\203i\203\212\203"
    "I\201\204<c0>";
extern char D_005615C0[];
char D_005615D0[] =
    "<c2>\201\203\203m\201[\203_\203\201\201[\203W\202\305\203N\203\212\203A\202\265\202\275\203V\203i\203\212\203I"
    "\201\204<c0>";
char D_00561600[] = "<c2>\201\203\215\305\221\254\203N\203\212\203A\203^\203C\203\200(EASY)\201\204<c0>";
char D_00561630[] = "%s %s\201@%4d\216\236\212\324%2d\225\252%2d\225b";
char D_00561650[] = "<c2>\201\203\215\305\221\254\203N\203\212\203A\203^\203C\203\200(NORMAL)\201\204<c0>";
char D_00561680[] = "<c2>\201\203\215\305\221\254\203N\203\212\203A\203^\203C\203\200(HARD)\201\204<c0>";
char D_005616B0[] = "<c2>\201\203\215\305\221\254\203N\203\212\203A\203^\203C\203\200(VERY HARD)\201\204<c0>";
char D_005616E0[] = "<c2>\201\203\215\305\215\202\203\212\203U\203\213\203g\203|\203C\203\223\203g(EASY)\201\204<c0>";
char D_00561710[] = "%s %s\201@%7d\203|\203C\203\223\203g";
char D_00561730[] = "<c2>\201\203\215\305\215\202\203\212\203U\203\213\203g\203|\203C\203\223\203g(NORMAL)\201\204<c0>";
char D_00561760[] = "<c2>\201\203\215\305\215\202\203\212\203U\203\213\203g\203|\203C\203\223\203g(HARD)\201\204<c0>";
char D_00561790[] =
    "<c2>\201\203\215\305\215\202\203\212\203U\203\213\203g\203|\203C\203\223\203g(VERY HARD)\201\204<c0>";

/* A line per scenario of file f listed whose records have any of mask's flags. */
#define FLAG_LINES(f, mask)                                                         \
    for (i = 0; i <= 4; i++) {                                                      \
        if (gSystemSave.file[f].unk1CC8[i >> 5] & (1 << (i % 32))) {                 \
            if (gSystemSave.file[f].record[i].unk94 & (mask)) {                      \
                line++;                                                             \
                sprintf(gRecordPageLines[line], D_005615C0, D_002167B0[i], D_00216770[i]); \
            }                                                                       \
        }                                                                           \
    }

/* A heading, then each of file f's listed scenarios' time k, column c, as hours, minutes and seconds (at most 99 hours). */
#define TIME_LINES(f, heading, k, c)                                                \
    line += 2;                                                                      \
    strcpy(gRecordPageLines[line], heading);                                              \
    for (i = 0; i <= 4; i++) {                                                      \
        if (gSystemSave.file[f].unk1CC8[i >> 5] & (1 << (i % 32))) {                 \
            t = gSystemSave.file[f].record[i].unk4[k][c];                            \
            t = t > 100 * 108000 - 1U ? 100 * 108000 - 1 : t;                       \
            h = (s32)t / 108000;                                                    \
            t -= h * 108000;                                                        \
            m = (s32)t / 1800;                                                      \
            line++;                                                                 \
            sprintf(gRecordPageLines[line], D_00561630, D_002167B0[i], D_00216790[i], h, m, \
                    (s32)(t - m * 1800) / 30);                                      \
        }                                                                           \
    }

/* A heading, then each of file f's listed scenarios' amount k, column c (at most 9999999). */
#define AMOUNT_LINES(f, heading, k, c)                                              \
    line += 2;                                                                      \
    strcpy(gRecordPageLines[line], heading);                                              \
    for (i = 0; i <= 4; i++) {                                                      \
        if (gSystemSave.file[f].unk1CC8[i >> 5] & (1 << (i % 32))) {                 \
            t = gSystemSave.file[f].record[i].unk24[k][c];                           \
            t = t > 9999999U ? 9999999 : t;                                         \
            line++;                                                                 \
            sprintf(gRecordPageLines[line], D_00561710, D_002167B0[i], D_00216790[i], t); \
        }                                                                           \
    }

/* Page 4 of file 1's records: the scenarios with either set of flags, their four times and four
   amounts.
   File 1 only. */
s32 format_single_play_special_achievement(void) {
    s32 line;
    s32 i;
    u32 t;
    s32 h;
    s32 m;

    memset(gRecordPageLines, 0, 0x40000);
    line = 0;
    strcpy(gRecordPageLines[line], D_00561570);
    line++;
    strcpy(gRecordPageLines[line], D_00561590);
    FLAG_LINES(1, 0xF);
    line += 2;
    strcpy(gRecordPageLines[line], D_005615D0);
    FLAG_LINES(1, 0xF0);
    TIME_LINES(1, D_00561600, 0, 0);
    TIME_LINES(1, D_00561650, 1, 0);
    TIME_LINES(1, D_00561680, 2, 0);
    TIME_LINES(1, D_005616B0, 3, 0);
    AMOUNT_LINES(1, D_005616E0, 0, 0);
    AMOUNT_LINES(1, D_00561730, 1, 0);
    AMOUNT_LINES(1, D_00561760, 2, 0);
    AMOUNT_LINES(1, D_00561790, 3, 0);
    return line + 1;
}

/* The descriptions found: each scenario's 20 (from 160), then the first 160 in eight groups.
   File 1 only. */
static inline s32 FoundPage(s32 file) {
    s32 line;
    s32 i;
    s32 j;
    s32 first;

    memset(gRecordPageLines, 0, 0x40000);
    line = 0;
    strcpy(gRecordPageLines[0], D_005617C0);
    strcpy(gRecordPageLines[1], D_005617F0);
    line += 2;
    for (i = 0; i <= 4; i++) {
        if (gSystemSave.file[file].unk1CC8[i >> 5] & (1 << (i % 32))) {
            sprintf(gRecordPageLines[line], D_00561390, D_002167B0[i], D_00216770[i]);
            line++;
            first = i * 20 + 160;
            for (j = first; j < first + 20; j++) {
                if (FOUND(j)) {
                    sprintf(gRecordPageLines[line], D_005613A0, decode_description_name(j));
                    line++;
                }
            }
            line++;
        }
    }
    strcpy(gRecordPageLines[line], D_00561820);
    line++;
    FOUND_GROUP(D_00561850, 0);
    line += 2;
    FOUND_GROUP(D_00561860, 20);
    line += 2;
    FOUND_GROUP(D_00561870, 40);
    line += 2;
    FOUND_GROUP(D_00561880, 60);
    line += 2;
    FOUND_GROUP(D_00561890, 80);
    line += 2;
    FOUND_GROUP(D_005618A0, 100);
    line += 2;
    FOUND_GROUP(D_005618B0, 120);
    line += 2;
    FOUND_GROUP(D_005618C0, 140);
    return line + 1;
}

/* Returns the single-player special item records page.
   File 1 only. */
s32 format_single_play_special_item(void) {
    return FoundPage(1);
}

/* File 0's pages.
   File 1 only. */
#pragma push
#pragma optimization_level 4
s32 func_0054F660(void) {
    return PlayPage(0);
}
#pragma pop

/* Returns the network-play scenario clear records page.
   File 1 only. */
s32 format_network_play_scenario_clear(void) {
    return ScenarioPage(0);
}

/* Returns the network-play battle records page.
   File 1 only. */
s32 format_network_play_battle(void) {
    return ItemPage(0);
}

char D_005618D0[] =
    "<c2>\201\203\215\305\221\254\203N\203\212\203A\203^\203C\203\200(\203t\203\212\201[\203\202\201[\203h:EASY)"
    "\201\204<c0>";
char D_00561900[] =
    "<c2>\201\203\215\305\221\254\203N\203\212\203A\203^\203C\203\200(\203t\203\212\201[\203\202\201[\203h:NORMAL)"
    "\201\204<c0>";
char D_00561940[] =
    "<c2>\201\203\215\305\221\254\203N\203\212\203A\203^\203C\203\200(\203t\203\212\201[\203\202\201[\203h:HARD)"
    "\201\204<c0>";
char D_00561970[] =
    "<c2>\201\203\215\305\221\254\203N\203\212\203A\203^\203C\203\200(\203t\203\212\201[\203\202\201[\203h:VERY HAR"
    "D)\201\204<c0>";
char D_005619B0[] =
    "<c2>\201\203\215\305\221\254\203N\203\212\203A\203^\203C\203\200(\203V\203i\203\212\203I\203\202\201[\203h:EAS"
    "Y)\201\204<c0>";
char D_005619F0[] =
    "<c2>\201\203\215\305\221\254\203N\203\212\203A\203^\203C\203\200(\203V\203i\203\212\203I\203\202\201[\203h:NOR"
    "MAL)\201\204<c0>";
char D_00561A30[] =
    "<c2>\201\203\215\305\221\254\203N\203\212\203A\203^\203C\203\200(\203V\203i\203\212\203I\203\202\201[\203h:HAR"
    "D)\201\204<c0>";
char D_00561A70[] =
    "<c2>\201\203\215\305\221\254\203N\203\212\203A\203^\203C\203\200(\203V\203i\203\212\203I\203\202\201[\203h:VER"
    "Y HARD)\201\204<c0>";
char D_00561AB0[] =
    "<c2>\201\203\215\305\215\202\203\212\203U\203\213\203g\203|\203C\203\223\203g(\203t\203\212\201[\203\202\201["
    "\203h:EASY)\201\204<c0>";
char D_00561AF0[] =
    "<c2>\201\203\215\305\215\202\203\212\203U\203\213\203g\203|\203C\203\223\203g(\203t\203\212\201[\203\202\201["
    "\203h:NORMAL)\201\204<c0>";
char D_00561B30[] =
    "<c2>\201\203\215\305\215\202\203\212\203U\203\213\203g\203|\203C\203\223\203g(\203t\203\212\201[\203\202\201["
    "\203h:HARD)\201\204<c0>";
char D_00561B70[] =
    "<c2>\201\203\215\305\215\202\203\212\203U\203\213\203g\203|\203C\203\223\203g(\203t\203\212\201[\203\202\201["
    "\203h:VERY HARD)\201\204<c0>";
char D_00561BB0[] =
    "<c2>\201\203\215\305\215\202\203\212\203U\203\213\203g\203|\203C\203\223\203g(\203V\203i\203\212\203I\203\202"
    "\201[\203h:EASY)\201\204<c0>";
char D_00561BF0[] =
    "<c2>\201\203\215\305\215\202\203\212\203U\203\213\203g\203|\203C\203\223\203g(\203V\203i\203\212\203I\203\202"
    "\201[\203h:NORMAL)\201\204<c0>";
char D_00561C30[] =
    "<c2>\201\203\215\305\215\202\203\212\203U\203\213\203g\203|\203C\203\223\203g(\203V\203i\203\212\203I\203\202"
    "\201[\203h:HARD)\201\204<c0>";
char D_00561C70[] =
    "<c2>\201\203\215\305\215\202\203\212\203U\203\213\203g\203|\203C\203\223\203g(\203V\203i\203\212\203I\203\202"
    "\201[\203h:VERY HARD)\201\204<c0>";

/* Page 4 of file 0's records: as format_single_play_special_achievement, with each time and amount in two columns.
   File 1 only. */
s32 format_network_play_special_records(void) {
    s32 line;
    s32 i;
    u32 t;
    s32 h;
    s32 m;

    memset(gRecordPageLines, 0, 0x40000);
    line = 0;
    strcpy(gRecordPageLines[line], D_00561570);
    line++;
    strcpy(gRecordPageLines[line], D_00561590);
    FLAG_LINES(0, 0xF);
    line += 2;
    strcpy(gRecordPageLines[line], D_005615D0);
    FLAG_LINES(0, 0xF0);
    TIME_LINES(0, D_005618D0, 0, 1);
    TIME_LINES(0, D_00561900, 1, 1);
    TIME_LINES(0, D_00561940, 2, 1);
    TIME_LINES(0, D_00561970, 3, 1);
    TIME_LINES(0, D_005619B0, 0, 0);
    TIME_LINES(0, D_005619F0, 1, 0);
    TIME_LINES(0, D_00561A30, 2, 0);
    TIME_LINES(0, D_00561A70, 3, 0);
    AMOUNT_LINES(0, D_00561AB0, 0, 1);
    AMOUNT_LINES(0, D_00561AF0, 1, 1);
    AMOUNT_LINES(0, D_00561B30, 2, 1);
    AMOUNT_LINES(0, D_00561B70, 3, 1);
    AMOUNT_LINES(0, D_00561BB0, 0, 0);
    AMOUNT_LINES(0, D_00561BF0, 1, 0);
    AMOUNT_LINES(0, D_00561C30, 2, 0);
    AMOUNT_LINES(0, D_00561C70, 3, 0);
    return line + 1;
}

/* Returns the network-play special item records page.
   File 1 only. */
s32 format_network_play_special_item(void) {
    return FoundPage(0);
}
#endif

/* Bit `bit` of player who's (-1: the first) two 256-bit sets. */
extern u32 D_00305DF4[][8];
extern u32 D_00305E54[][8];

#ifdef VERSION_F1_PAL
typedef struct {
    u8 unk0[0x235C];
    u32 found[2][8];
} PalFoundSave;
#endif

/* 1 when who (-1: the first) has bit in D_00305DF4.
   File 1 only. */
s32 test_collection_entry_available_bit(s8 who, u16 bit) {
    u8 w;
    u32 word;

    if (who == -1) {
        w = 0;
    } else {
        w = who;
    }
#ifdef VERSION_F1_PAL
    word = ((PalFoundSave *)&gSystemSave)->found[w][(u32)bit >> 5];
#else
    word = D_00305DF4[w][(u32)bit >> 5];
#endif
    if (word & (1 << (bit & 0x1F))) {
        return 1;
    }
    return 0;
}

/* match: these sit above test_collection_entry_purchased_bit's body (as in the original), so they keep their values in saved
   registers across the call. */
static s32 test_collection_entry_purchased_bit(s8 who, u16 bit);

extern s32 D_003063F8[];        /* buttons repeating */
extern u16 D_0055B2F0[];         /* per list: its entries */
s32 test_collection_entry_available_bit(s8 who, u16 bit);

/* The records list's controls: up and down move the entry (a page of 16 from unk10), left and right jump
   eight, L1 and R1 change the list; 0x20 opens the record seen or the one bought (a window of its own per
   list), 0x10 leaves.
   File 1 only. */
void handle_collection_grid_category(MenuState *m) {
    s16 to;
    s16 top;
    u16 n;
    s32 repeat;         /* match: read inside the first test, then reused */
    RecordEntry *list;

    if (gMenuPad[0] & 4 || (repeat = D_003063F8[0]) & 4) {
        if (--m->unk6 < 0) {
            m->unk6 = 0;
        } else {
            request_bank_twelve_sound_by_event(0);
        }
        if (m->unk10 > m->unk6) {
            m->unk10 -= 8;
        }
    } else if (gMenuPad[0] & 8 || repeat & 8) {
        if (++m->unk6 >= D_0055B2F0[m->unk4]) {
            m->unk6 = D_0055B2F0[m->unk4] - 1;
        } else {
            request_bank_twelve_sound_by_event(0);
        }
        if (m->unk10 + 0x10 <= m->unk6) {
            m->unk10 += 8;
        }
    } else if (gMenuPad[0] & 1 || repeat & 1) {
        to = m->unk6 - 8;
        if (to < 0) {
            to = 0;
            if (m->unk6 / 8 * 8 == 0) {
                to = m->unk6;
            } else {
                request_bank_twelve_sound_by_event(0);
            }
        } else {
            request_bank_twelve_sound_by_event(0);
        }
        m->unk6 = to;
        if (m->unk10 > m->unk6) {
            m->unk10 -= 8;
        }
    } else if (gMenuPad[0] & 2 || repeat & 2) {
        n = D_0055B2F0[m->unk4];
        to = m->unk6 + 8;
        if (to >= n) {
            to = n - 1;
            if (to / 8 * 8 == m->unk6 / 8 * 8) {
                to = m->unk6;
            } else {
                request_bank_twelve_sound_by_event(0);
            }
        } else {
            request_bank_twelve_sound_by_event(0);
        }
        m->unk6 = to;
        if (m->unk10 + 0x10 <= m->unk6) {
            m->unk10 += 8;
        }
    } else if (gMenuPad[0] & 0x800) {
        request_bank_twelve_sound_by_event(2);
        if (--m->unk4 < 0) {
            m->unk4 = 4;
        }
        n = D_0055B2F0[m->unk4];
        if (m->unk6 >= n) {
            if (n > 0) {
                m->unk6 = n - 1;
            } else {
                m->unk6 = 0;
            }
        }
        if (D_0055B2F0[m->unk4] < 0x10) {
            m->unk10 = 0;
        } else {
            top = m->unk6 / 8 * 8;
            if (top + 8 >= D_0055B2F0[m->unk4]) {
                m->unk10 = top - 8;
            } else {
                m->unk10 = top;
            }
        }
    } else if (gMenuPad[0] & 0x400) {
        request_bank_twelve_sound_by_event(2);
        if (++m->unk4 > 4) {
            m->unk4 = 0;
        }
        n = D_0055B2F0[m->unk4];
        if (m->unk6 >= n) {
            if (n > 0) {
                m->unk6 = n - 1;
            } else {
                m->unk6 = 0;
            }
        }
        if (D_0055B2F0[m->unk4] < 0x10) {
            m->unk10 = 0;
        } else {
            top = m->unk6 / 8 * 8;
            if (top + 8 >= D_0055B2F0[m->unk4]) {
                m->unk10 = top - 8;
            } else {
                m->unk10 = top;
            }
        }
    }
    if (gMenuPad[0] & PAD_OK) {
        list = gRecordLists[m->unk4];
        if (test_collection_entry_purchased_bit(list[m->unk6].who, list[m->unk6].bit)) {
            switch (m->unk4) {
            case 0:
                m->unk1 = 4;
                break;
            case 1:
                m->unk1 = 5;
                break;
            case 2:
                m->unk1 = 6;
                break;
            case 3:
                m->unk1 = 7;
                break;
            }
            m->step = 0;
            m->sub = 0;
        } else if (D_0055B2F0[m->unk4] > 0 && test_collection_entry_available_bit(list[m->unk6].who, list[m->unk6].bit)) {
            m->unk1 = 3;
            m->step = 0;
            m->sub = 0;
        }
        request_bank_twelve_sound_by_event(1);
    } else if (gMenuPad[0] & PAD_BACK) {
        m->unk1 = 8;
        m->step = 0;
        request_bank_twelve_sound_by_event(7);
    }
}

/* A record's pictures (D_0055CA30 by its id): its pages and each page's picture. */
typedef struct {
    s16 pages;              /* 0x0 */
    s16 moves;              /* 0x2: 0 the first page is shown by itself */
    s16 pic[1];             /* 0x4 */
} RecordPics;
typedef struct {
    s16 page;
    s16 unk2;
} RecordPage;
extern RecordPics *D_0055CA30[];
extern RecordPage D_005A4082[];
s32 play_collection_picture_sound(s32 i);
void draw_collection_sixteen_entry_grid_with_lock_and_price_state(MenuState *m);
void build_purchased_sound_collection_rows(MenuState *m);
void draw_collection_sound_browser_track_rows(MenuState *m);
void draw_collection_animated_modal_frame(MenuFade *f, u8 k);
u8 animate_collection_modal_open_or_close(MenuFade *f, s32 in);
void request_bank_twelve_sound_by_event(s32 id);
void start_ADXT_archive_member(s32 a, s32 b, s32 c);
void configure_stream_channel_level_ramp(s32 a, s32 b, s32 c);
extern s32 gMenuPad[];
extern s32 D_003063F8[];

/* The record window: opens, picks a record (unk2D from unk2E) and turns its pages (D_005A4082), shows one
   (a movie or a picture) with 0x20, and closes.
   File 1 only. */
void run_collection_purchased_soundtrack(MenuState *m) {
    s32 pad;
    RecordPics *r;

    switch (m->step) {
    case 0:
        m->step++;
        m->sub = 0;
        m->wait = 5;
        m->unk30[3] = 0;
        m->unk30[4] = 0;
        m->unk39 = 0;
        build_purchased_sound_collection_rows(m);
        break;
    case 1:
        if (--m->wait <= 0) {
            m->step++;
            m->sub = 0;
        }
        break;
    case 2:
        if (m->sub == 0) {
            m->sub++;
            m->unk30[0] = 0;
        }
        if (animate_collection_modal_open_or_close((MenuFade *)m, 0)) {
            m->step++;
            m->sub = 0;
        }
        break;
    case 3:
        switch (m->sub) {
        case 0:
            pad = gMenuPad[0] | D_003063F8[0];
            if (pad & 1) {
                if (m->cursor > 0) {
                    m->cursor--;
                    request_bank_twelve_sound_by_event(0);
                } else {
                    m->cursor = 0;
                }
                if (m->first > m->cursor) {
                    if (--m->first < 0) {
                        m->first = 0;
                    }
                }
            } else if (pad & 2) {
                if (m->cursor < m->lines - 1) {
                    m->cursor++;
                    request_bank_twelve_sound_by_event(0);
                } else {
                    m->cursor = m->lines - 1;
                }
                if (m->first + 4 <= m->cursor) {
                    m->first++;
                }
            }
            r = D_0055CA30[(s16)D_005A4080[m->cursor].id];
            pad = gMenuPad[0] | D_003063F8[0];
            if (pad & 4) {
                request_bank_twelve_sound_by_event(2);
                if (--D_005A4082[m->cursor].page < 0) {
                    D_005A4082[m->cursor].page = r->pages - 1;
                }
            } else if (pad & 8) {
                request_bank_twelve_sound_by_event(2);
                if (++D_005A4082[m->cursor].page >= r->pages) {
                    D_005A4082[m->cursor].page = 0;
                }
            }
            if (gMenuPad[0] & PAD_OK) {
                request_bank_twelve_sound_by_event(1);
                m->unk30[4] = 1;
                r = D_0055CA30[(s16)D_005A4080[m->cursor].id];
                if (r->moves == 0) {
                    m->sub++;
                    m->unk39 = 1;
                    configure_stream_channel_level_ramp(0, 0, 0xA);
                    m->wait = 0xF;
                } else {
                    play_collection_picture_sound(r->pic[D_005A4082[m->cursor].page]);
                }
            } else if (gMenuPad[0] & PAD_BACK) {
                request_bank_twelve_sound_by_event(7);
                m->step++;
                m->sub = 0;
                m->wait = 5;
            }
            break;
        case 1:
            if (--m->wait <= 0) {
                m->sub++;
                play_collection_picture_sound(D_0055CA30[(
                        s16)D_005A4080[m->cursor].id]->pic[D_005A4082[m->cursor].page]);
            }
            break;
        case 2:
            if (gMenuPad[0] & 0x30) {
                m->sub++;
                m->wait = 0xF;
                configure_stream_channel_level_ramp(0, 0, 0x14);
            }
            break;
        case 3:
            if (--m->wait <= 0) {
                m->sub = 0;
                m->unk39 = 0;
            }
            break;
        }
        break;
    case 4:
        if (--m->wait <= 0) {
            m->step++;
            m->sub = 0;
            if (m->unk30[4]) {
                play_collection_picture_sound(0);
            }
        }
        break;
    case 5:
        if (m->sub == 0) {
            m->sub++;
            m->unk30[0] = 0;
        }
        if (animate_collection_modal_open_or_close((MenuFade *)m, 1)) {
            if (m->unk30[4]) {
                start_ADXT_archive_member(0, 0x43, 0);
            }
            return_collection_to_interactive((u8 *)m);
        }
        break;
    }
    draw_collection_background_and_heading(m);
    draw_collection_sixteen_entry_grid_with_lock_and_price_state(m);
    draw_collection_reward_points_decimal((MenuNum *)m);
    draw_collection_sound_browser_track_rows(m);
    draw_collection_animated_modal_frame((MenuFade *)m, 4);
}

s16 D_0055C410[32][5] = {
    { 0, 0, -1, -1, -1 },
    { 0, 1, -1, -1, -1 },
    { 0, 2, -1, -1, -1 },
    { 0, 3, -1, -1, -1 },
    { 0, 4, -1, -1, -1 },
    { 0, 5, -1, -1, -1 },
    { 0, 6, -1, -1, -1 },
    { 0, 7, -1, -1, -1 },
    { 1, 5, -1, -1, -1 },
    { 1, 6, -1, -1, -1 },
    { 1, 7, -1, -1, -1 },
    { 22, -1, -1, -1, -1 },
    { 25, -1, -1, -1, -1 },
    { 57, 58, 59, 60, -1 },
    { 61, 62, 63, -1, -1 },
    { 56, -1, -1, -1, -1 },
    { 41, -1, -1, -1, -1 },
    { 29, 30, -1, -1, -1 },
    { 10, -1, -1, -1, -1 },
    { 78, 79, 80, -1, -1 },
    { 81, 82, -1, -1, -1 },
    { 46, 47, -1, -1, -1 },
    { 48, 49, -1, -1, -1 },
    { 67, -1, -1, -1, -1 },
    { 11, -1, -1, -1, -1 },
    { 28, -1, -1, -1, -1 },
    { 83, -1, -1, -1, -1 },
    { 64, 65, -1, -1, -1 },
    { 6, -1, -1, -1, -1 },
    { 68, 69, 70, 71, 84 },
    { 85, 86, 87, 88, 89 },
    { 0, 0, 0, 0, 0 },
};     /* per record id: for bits below 0xC a bit and its byte in gSystemSave.unk4; else
                                   up to five bits of the words at unk4 + 8 (-1 ends) */
/* The save's words from 0xC, as the records mark them. */
typedef struct {
    u8 unk0[0xC];
    u32 unkC[6];
} SaveWords;

void load_start_sound_bank(void);
void AreaFade_ResetAndClearPause(void);
void unregister_render_callback(void (*fn)(void));
void draw_queued_messages(void);
void func_001C0940(s32 a, s32 b);
s32 func_001C0C20(void);

/* Leaving the records: marks what the records seen unlock (the second and fifth lists), then saves.
   File 1 only. */
void apply_purchased_collection_unlocks(MenuState *m) {
    RecordEntry *list;
    u16 *bit;
    RecordEntry *e;
    u16 i;
    u16 k;
    s16 n;
    s32 v;
    u16 *id;

    switch (m->step) {
    case 0:
        list = gRecordLists[1];
        for (i = 0; i < 31; i++) {
            e = &list[i];
            bit = &e->bit;      /* match: bit and id read through pointers */
            if (test_collection_entry_purchased_bit(e->who, e->bit)) {
                if (*bit < 0xC) {
                    gSystemSave.unk4[D_0055C410[e->id][1]] |= (u8)(1 << D_0055C410[e->id][0]);
                } else {
                    for (id = &e->id, k = 0; k < 5; k++) {
                        v = D_0055C410[*id][k];
                        if (v < 0) {
                            break;
                        }
                        n = v;
                        ((SaveWords *)&gSystemSave)->unkC[n >> 5] |= 1 << (n % 32);
                    }
                }
            }
        }
        list = gRecordLists[4];
        for (i = 0; i < 4; i++) {
            e = &list[i];
            bit = &e->bit;
            if (test_collection_entry_purchased_bit(e->who, e->bit)) {
                switch (*bit) {
                case 0xAB:
                    gSystemSave.unk4[JP_PAL_F1(0x1F, 0x1B)] |= 4;
                    break;
                case 0xAC:
                    gSystemSave.unk4[JP_PAL_F1(0x1F, 0x1B)] |= 8;
                    break;
                case 0xAF:
                    gSystemSave.unk4[JP_PAL_F1(0x1B, 0x19)] |= 4;
                    break;
                case 0xB0:
                    gSystemSave.unk4[JP_PAL_F1(0x1B, 0x19)] |= 1;
                    break;
                }
            }
        }
        if (m->unk3A) {
            m->step++;
        } else {
            m->step = 3;
        }
        m->wait = 0xA;
        stop_three_stream_channels();
        load_start_sound_bank();
        unregister_render_callback(draw_queued_messages);
        AreaFade_ResetAndClearPause();
        break;
    case 1:
        if (--m->wait == 0) {
            func_001C0940(2, 1);
            m->step++;
        }
        break;
    case 2:
        if (!func_001C0C20()) {
            m->step++;
        }
        break;
    case 3:
        m->unk0++;
        m->step = 0;
        break;
    }
}

/* The same in D_00305E54 (the records seen). Static in the original (its callers keep registers over it); the
   callers still in asm reach it at its address.
   File 1 only. */
static s32 test_collection_entry_purchased_bit(s8 who, u16 bit) {
    u8 w;
    u32 word;

    if (who == -1) {
        w = 0;
    } else {
        w = who;
    }
    word = D_00305E54[w][(u32)bit >> 5];
    if (word & (1 << (bit & 0x1F))) {
        return 1;
    }
    return 0;
}

/* Draws n boxes (the items' places) shaded with four corner colours. */
typedef struct {
    s16 r[4];           /* x0, y0, x1, y1 */
    u32 c[4];
} Box4;
s32 Sprite2D_DrawGradientRect();

/* Draws a coloured rectangle for each of n menu text boxes.
   File 1 only. */
void func_00557AF0(MenuText *t, MenuFont *unused, s32 n, u32 c0, u32 c1, u32 c2, u32 c3) {
    Box4 b;
    s32 i;
    s16 *y0;
    s16 *x1;
    s16 *y1;
    u32 *p0;
    u32 *p1;
    u32 *p2;
    u32 *p3;

    for (i = 0, y0 = &b.r[1], x1 = &b.r[2], y1 = &b.r[3], p0 = &b.c[0], p1 = &b.c[1], p2 = &b.c[2], p3 = &b.c[3];
         i < n; i++, t++) {
        b.r[0] = t->x;
        *y0 = t->y;
        *x1 = b.r[0] + t->w;
        *y1 = *y0 + t->h;
        *p0 = c0;
        *p1 = c1;
        *p2 = c2;
        *p3 = c3;
        Sprite2D_DrawGradientRect(&b);
    }
}

/* A white box at D_0055FBC0[k] that shrinks to its centre as f closes (a quarter of its width per hold
   step, a third of its height per wait step, 2 high at last), drawn in f's alpha. */
typedef struct {
    u16 x, y, w, h;
} MenuRect;
extern MenuRect D_0055FBC0[];

/* The yes/no window over the records (unk35 2: with the cursor and the question).
   File 1 only. */
void draw_collection_return(MenuState *m) {
    MenuText t;
#ifdef VERSION_F1_PAL
    char **text;
#endif

    switch ((u8)m->unk35) {
    case 1:
        draw_collection_layout_sprites(&gCollectionLayout[116], gCollectionFonts, 9, -1);
        break;
    case 2:
        draw_collection_layout_sprites(&gCollectionLayout[116], gCollectionFonts, 9, -1);
        t = gCollectionLayout[63];
        t.y = 0xDC;
        if (m->unk5 != 0) {
            t.x += 0x80;
        }
        draw_collection_layout_sprites(&t, gCollectionFonts, 1, -1);
#ifdef VERSION_F1_PAL
        text = get_collection_text();
#endif
        create_text_message_unless_suppressed(0, 0x80, 0xC8, 1, 0x14, COLLECTION_TEXT(2));
        create_text_message_unless_suppressed(0, 0xEE, 0xDC, 1, 0x14, COLLECTION_TEXT(3));
        create_text_message_unless_suppressed(0, 0x16E, 0xDC, 1, 0x14, COLLECTION_TEXT(4));
        break;
    }
}

/* Draws the collection screen's popup frame, growing it from a thin line to its full size as it opens.
   File 1 only. */
#pragma push
#pragma optimization_level 4
void draw_collection_animated_modal_frame(MenuFade *f, u8 k) {
    MenuText t;
    u16 cw;
    u16 ch;
    u16 h;
    u16 x;
    u16 w;

    if (f->alpha != 0) {
        cw = D_0055FBC0[k].w;
        if (f->hold >= 4) {
            w = 0;
        } else {
            w = cw - (u16)(((u32)cw >> 2) * f->hold);
        }
        x = (u16)(((u32)cw >> 1) + D_0055FBC0[k].x) - ((u32)w >> 1);
        ch = D_0055FBC0[k].h;
        if (f->wait >= 3) {
            h = 2;
        } else {
            h = ch - (u16)(ch / 3 * f->wait);
        }
        t.y = (u16)(((u32)ch >> 1) + D_0055FBC0[k].y) - ((u32)h >> 1);
        t.w = w;
        t.x = x;
        t.h = h;
        t.id = 0;
        t.kind = 1;
        t.flip = 0;
        draw_collection_layout_sprites(&t, gCollectionFonts, 1, (f->alpha << 24) | 0xFFFFFF);
    }
}
#pragma pop

/* A list's scroll bar for page kind (0-4): its line count (0x158), the bar's share of 200 (13 lines show) and
   its step per line. */
typedef struct {
    u8 unk0[0x158];
    s32 lines;          /* 0x158 */
    u8 unk15C[0x170 - 0x15C];
    f32 bar;            /* 0x170 */
    f32 step;           /* 0x174 */
} MenuList;
s32 func_0054D8D0(void);
s32 format_single_play_battle(void);
s32 format_single_play_scenario_clear(void);
s32 format_single_play_special_achievement(void);
s32 format_single_play_special_item(void);

/* Builds the records page of a single-play category and sets its scroll bar from the number of lines.
   File 1 only. */
void build_single_play_record_page(MenuList *l, s32 kind) {
    s32 n;
    f32 r;

    switch (kind) {
    case 0:
        n = func_0054D8D0();
        break;
    case 1:
        n = format_single_play_battle();
        break;
    case 2:
        n = format_single_play_scenario_clear();
        break;
    case 3:
        n = format_single_play_special_achievement();
        break;
    case 4:
        n = format_single_play_special_item();
        break;
    }
    if (n <= 13) {
        r = 0.0f;
    } else {
        r = 13.0f / n;
    }
    if (n - 13 <= 0) {
        l->bar = 200.0f;
        l->step = 0.0f;
    } else {
        l->bar = 200.0f * r;
        l->step = (200.0f - l->bar) / ((f32)(n - 1) - 12.0f);
    }
    l->lines = (s16)n;
}

/* A list's scroll bar: n = shown - total lines (at least 1) pieces of text 103, 8 apart, from y plus pos's
   share of the free height. */

/* Draws the collection screen's scrollbar as a stack of segments at the scroll position.
   File 1 only. */
void draw_collection_segmented_scrollbar(void *w, s16 x, s16 y, s16 shown, s16 total, s16 pos, s16 height) {
    MenuText t = gCollectionLayout[103];
    s16 n;
    s16 i;
    s16 *ty;

    t.x = x;
    n = shown - total;
    if (n <= 0) {
        n = 1;
    }
    ty = &t.y;
    *ty = pos * ((f32)(height - n * 8) / total);
    *ty += y;
    for (i = 0; i < n; i++) {
        draw_collection_layout_sprites(&t, gCollectionFonts, 1, -1);
        *ty += 8;
    }
}

extern char D_005A3F80[];           /* the count being formatted */
extern char *D_0055FB40[];          /* its digits (full width) */
extern char *D_0055FB3C[];          /* and what goes before it */
char *D_0055FA50[18] = {
    "\203I\201[\203v\203j\203\223\203O", "\201@  \224\255\201@\201@\220\266",
    "\201@\201@\227\353\201@\201@\211\272", "\201@\201@\221\203\201@\201@\214A",
    "\201@\201@\215\226\201@\201@\211\212", "\201@\201@\214\210\201@\201@\210\323",
    "\201@\201@\220\355\201@\201@\223\254", " \202d\202s\202b\201@\202a\202f\202l",
    " \203P\203r\203\223\201@ VOICE", " \203}\201[\203N\201@ VOICE",
    "\201@\203W\203\200\201@  VOICE", "\203W\203\207\201[\203W  VOICE",
    "\203f\203r\203b\203g  VOICE", "\203A\203\212\203b\203T  VOICE",
    " \203\210\201[\203R\201@ VOICE", "\203V\203\223\203f\203B  VOICE",
    " \202d\202s\202b   VOICE", 0,
};          /* per record id: its name */
char *strcpy(char *to, const char *from);
char *strcat(char *to, const char *from);

/* A record's pages (14 bytes). */
typedef struct {
    s16 id;             /* the picture (D_0055DF90) */
    s16 n;              /* its sprites */
} PagePic;
typedef struct {
    u16 count;          /* 0x0: pages */
    PagePic page[3];    /* 0x2 */
} RecordPages;          /* 0xE */
extern RecordPages D_0055C0A0[];
MenuText D_0055DF90[62] = {
    { 0, 0, 0, 128, 32, 281, 384 },
    { 1, 0, 0, 128, 32, 281, 384 },
    { 2, 0, 0, 128, 32, 281, 384 },
    { 3, 0, 0, 128, 32, 281, 384 },
    { 4, 0, 0, 128, 32, 281, 384 },
    { 5, 0, 0, 128, 32, 281, 384 },
    { 6, 0, 0, 128, 32, 281, 384 },
    { 7, 0, 0, 128, 32, 281, 384 },
    { 8, 0, 0, 128, 32, 281, 384 },
    { 9, 0, 0, 128, 32, 281, 384 },
    { 10, 0, 0, 128, 32, 281, 384 },
    { 11, 0, 0, 128, 32, 281, 384 },
    { 12, 0, 0, 128, 32, 281, 384 },
    { 13, 0, 0, 128, 32, 281, 384 },
    { 14, 0, 0, 128, 32, 281, 384 },
    { 15, 0, 0, 128, 32, 281, 384 },
    { 16, 0, 0, 128, 32, 281, 384 },
    { 17, 0, 0, 128, 32, 281, 384 },
    { 18, 0, 0, 128, 32, 281, 384 },
    { 19, 0, 0, 128, 32, 281, 384 },
    { 20, 0, 0, 128, 32, 281, 384 },
    { 21, 0, 0, 128, 32, 281, 384 },
    { 22, 0, 0, 128, 32, 281, 384 },
    { 23, 0, 0, 128, 32, 281, 384 },
    { 24, 0, 0, 38, 128, 563, 208 },
    { 25, 0, 0, 38, 128, 563, 208 },
    { 26, 0, 0, 38, 128, 563, 208 },
    { 27, 0, 0, 128, 32, 246, 384 },
    { 28, 0, 0, 124, 32, 316, 384 },
    { 29, 0, 0, 96, 32, 475, 384 },
    { 30, 0, 0, 128, 32, 246, 384 },
    { 31, 0, 0, 38, 112, 563, 256 },
    { 32, 0, 0, 96, 32, 475, 384 },
    { 33, 0, 0, 96, 32, 352, 384 },
    { 34, 0, 0, 96, 32, 416, 384 },
    { 35, 0, 0, 124, 32, 316, 384 },
    { 36, 0, 0, 128, 32, 246, 384 },
    { 37, 0, 0, 38, 128, 563, 224 },
    { 38, 0, 0, 124, 32, 316, 384 },
    { 39, 0, 0, 38, 128, 563, 224 },
    { 40, 0, 0, 38, 112, 563, 256 },
    { 41, 0, 0, 38, 32, 563, 384 },
    { 42, 0, 0, 0, 96, 640, 256 },
    { 43, 0, 0, 0, 96, 640, 256 },
    { 44, 0, 0, 0, 96, 640, 256 },
    { 45, 0, 0, 0, 96, 640, 256 },
    { 46, 0, 0, 0, 96, 640, 256 },
    { 47, 0, 0, 0, 96, 640, 256 },
    { 48, 0, 0, 0, 96, 640, 256 },
    { 49, 0, 0, 0, 96, 640, 256 },
    { 50, 0, 0, 0, 96, 640, 256 },
    { 51, 0, 0, 0, 96, 640, 256 },
    { 52, 0, 0, 0, 96, 640, 256 },
    { 53, 0, 0, 0, 96, 640, 256 },
    { 54, 0, 0, 0, 96, 640, 256 },
    { 55, 0, 0, 0, 96, 640, 256 },
    { 56, 0, 0, 0, 96, 640, 256 },
    { 57, 0, 0, 0, 96, 640, 256 },
    { 58, 0, 0, 0, 96, 640, 256 },
    { 59, 0, 0, 0, 96, 640, 256 },
    { 60, 0, 0, 0, 96, 640, 256 },
    { 61, 0, 0, 0, 96, 640, 256 },
};
MenuFont D_0055DCA0[62] = {
    { 2, 0, 0, 256, 384 },
    { 2, 256, 0, 256, 384 },
    { 10, 0, 0, 256, 384 },
    { 3, 0, 0, 256, 384 },
    { 3, 256, 0, 256, 384 },
    { 10, 256, 0, 256, 384 },
    { 4, 0, 0, 256, 384 },
    { 4, 256, 0, 256, 384 },
    { 11, 0, 0, 256, 384 },
    { 5, 0, 0, 256, 384 },
    { 5, 256, 0, 256, 384 },
    { 11, 256, 0, 256, 384 },
    { 6, 0, 0, 256, 384 },
    { 6, 256, 0, 256, 384 },
    { 12, 0, 0, 256, 384 },
    { 7, 0, 0, 256, 384 },
    { 7, 256, 0, 256, 384 },
    { 12, 256, 0, 256, 384 },
    { 8, 0, 0, 256, 384 },
    { 8, 256, 0, 256, 384 },
    { 13, 0, 0, 256, 384 },
    { 9, 0, 0, 256, 384 },
    { 9, 256, 0, 256, 384 },
    { 13, 256, 0, 256, 384 },
    { 14, 0, 0, 512, 208 },
    { 15, 0, 0, 512, 208 },
    { 15, 0, 208, 512, 208 },
    { 16, 0, 0, 224, 384 },
    { 16, 224, 0, 288, 384 },
    { 17, 0, 0, 432, 384 },
    { 22, 0, 0, 224, 384 },
    { 19, 0, 0, 512, 256 },
    { 20, 0, 0, 432, 384 },
    { 18, 0, 0, 320, 384 },
    { 21, 0, 0, 384, 384 },
    { 22, 224, 0, 288, 384 },
    { 23, 0, 0, 224, 384 },
    { 24, 0, 0, 512, 224 },
    { 23, 224, 0, 288, 384 },
    { 24, 0, 224, 512, 224 },
    { 19, 0, 256, 512, 256 },
    { 25, 0, 0, 512, 384 },
    { 26, 0, 0, 512, 256 },
    { 26, 0, 256, 512, 256 },
    { 27, 0, 0, 512, 256 },
    { 27, 0, 256, 512, 256 },
    { 28, 0, 0, 512, 256 },
    { 28, 0, 256, 512, 256 },
    { 29, 0, 0, 512, 256 },
    { 29, 0, 256, 512, 256 },
    { 30, 0, 0, 512, 256 },
    { 30, 0, 256, 512, 256 },
    { 31, 0, 0, 512, 256 },
    { 31, 0, 256, 512, 256 },
    { 32, 0, 0, 512, 256 },
    { 32, 0, 256, 512, 256 },
    { 33, 0, 0, 512, 256 },
    { 33, 0, 256, 512, 256 },
    { 34, 0, 0, 512, 256 },
    { 34, 0, 256, 512, 256 },
    { 35, 0, 0, 512, 256 },
    { 35, 0, 256, 512, 256 },
};

/* A record's page drawn, with the page's number and the pages in all.
   File 1 only. */
void draw_record_page_fraction(MenuState *m) {
    MenuText t;
    s32 v;
    s16 *x;
    s16 x0;

    draw_collection_layout_sprites(&D_0055DF90[D_0055C0A0[m->unk24].page[m->unk26].id], D_0055DCA0,
                  D_0055C0A0[m->unk24].page[m->unk26].n, -1);
    draw_collection_layout_sprites(&gCollectionLayout[84], gCollectionFonts, 2, -1);
    draw_collection_layout_sprites(&gCollectionLayout[86], gCollectionFonts, 2, -1);
    t = gCollectionLayout[102];
    x = &t.x;
    v = m->unk20;
    x0 = *x;
    if (v <= 0) {
        v = 0;
    }
    do {
        t.id = v % 10 + 0x15;
        draw_collection_layout_sprites(&t, gCollectionFonts, 1, -1);
        *x -= 0x10;
        v /= 10;
    } while (v > 0);
    *x = x0 - 0x30;
    if (m->unk22 <= 0) {
        v = 0;
    } else {
        v = m->unk22;
    }
    do {
        t.id = v % 10 + 0x15;
        draw_collection_layout_sprites(&t, gCollectionFonts, 1, -1);
        *x -= 0x10;
        v /= 10;
    } while (v > 0);
}

MenuText D_0055E400[32] = {
    { 0, 0, 0, 76, 112, 256, 256 },
    { 1, 0, 0, 76, 112, 256, 256 },
    { 2, 0, 0, 76, 112, 256, 256 },
    { 3, 0, 0, 76, 112, 256, 256 },
    { 4, 0, 0, 76, 112, 256, 256 },
    { 5, 0, 0, 76, 112, 256, 256 },
    { 6, 0, 0, 76, 112, 256, 256 },
    { 7, 0, 0, 76, 112, 256, 256 },
    { 8, 0, 0, 76, 112, 256, 256 },
    { 9, 0, 0, 76, 112, 256, 256 },
    { 10, 0, 0, 76, 112, 256, 256 },
    { 11, 0, 0, 76, 112, 256, 256 },
    { 12, 0, 0, 76, 112, 256, 256 },
    { 13, 0, 0, 76, 112, 256, 256 },
    { 14, 0, 0, 76, 112, 256, 256 },
    { 16, 0, 0, 76, 112, 256, 256 },
    { 15, 0, 0, 76, 112, 256, 256 },
    { 17, 0, 0, 76, 112, 256, 256 },
    { 18, 0, 0, 76, 112, 256, 256 },
    { 19, 0, 0, 76, 112, 256, 256 },
    { 20, 0, 0, 76, 112, 256, 256 },
    { 21, 0, 0, 76, 112, 256, 256 },
    { 22, 0, 0, 76, 112, 256, 256 },
    { 23, 0, 0, 76, 112, 256, 256 },
    { 24, 0, 0, 76, 112, 256, 256 },
    { 25, 0, 0, 76, 112, 256, 256 },
    { 26, 0, 0, 76, 112, 256, 256 },
    { 27, 0, 0, 76, 112, 256, 256 },
    { 28, 0, 0, 76, 112, 256, 256 },
    { 29, 0, 0, 76, 112, 256, 256 },
    { 30, 0, 0, 76, 112, 256, 256 },
    { 0, 0, 0, 0, 0, 0, 0 },
};       /* per record: its picture */
MenuFont D_0055E280[32] = {
    { 37, 0, 0, 256, 256 },
    { 38, 0, 0, 256, 256 },
    { 39, 0, 0, 256, 256 },
    { 40, 0, 0, 256, 256 },
    { 41, 0, 0, 256, 256 },
    { 42, 0, 0, 256, 256 },
    { 43, 0, 0, 256, 256 },
    { 44, 0, 0, 256, 256 },
    { 45, 0, 0, 256, 256 },
    { 46, 0, 0, 256, 256 },
    { 47, 0, 0, 256, 256 },
    { 48, 0, 0, 256, 256 },
    { 49, 0, 0, 256, 256 },
    { 50, 0, 0, 256, 256 },
    { 51, 0, 0, 256, 256 },
    { 53, 0, 0, 256, 256 },
    { 52, 0, 0, 256, 256 },
    { 54, 0, 0, 256, 256 },
    { 55, 0, 0, 256, 256 },
    { 56, 0, 0, 256, 256 },
    { 57, 0, 0, 256, 256 },
    { 58, 0, 0, 256, 256 },
    { 59, 0, 0, 256, 256 },
    { 60, 0, 0, 256, 256 },
    { 61, 0, 0, 256, 256 },
    { 62, 0, 0, 256, 256 },
    { 63, 0, 0, 256, 256 },
    { 64, 0, 0, 256, 256 },
    { 65, 0, 0, 256, 256 },
    { 66, 0, 0, 256, 256 },
    { 67, 0, 0, 256, 256 },
    { 0, 0, 0, 0, 0 },
};
extern char **D_0055F610[];         /* per record: its text's lines, NULL-ended */
extern char **D_0055F880[];         /* per record: its second text */
extern char *D_0055F900[];

extern char *D_0055FB28[];      /* before a line and the cost: full width spaces */
extern char **D_0055F0B0[];     /* per record bit: its text's lines, NULL ends */
extern char D_005A3F80[];
char *strcpy(char *to, const char *from);
char *strcat(char *to, const char *from);

/* The record's window over the records (unk35 2: with the yes/no cursor, the question, the record's text and
   cost), and the not-enough-points message (unk36).
   File 1 only. */
void draw_collection_purchase_yes_no_price(MenuState *m) {
#ifdef VERSION_F1_PAL
    char **text = get_collection_text();
#endif
    MenuText t;
    char tmp[0x100];
    char **line;
    s32 cost;
    s16 y;
    s16 x;
    RecordEntry *list;

    switch ((u8)m->unk35) {
    case 1:
        draw_collection_layout_sprites(&gCollectionLayout[48], gCollectionFonts, 9, -1);
        break;
    case 2:
        draw_collection_layout_sprites(&gCollectionLayout[48], gCollectionFonts, 9, -1);
        t = gCollectionLayout[63];
        if (m->unk5) {
            t.x += 0x80;
        }
        draw_collection_layout_sprites(&t, gCollectionFonts, 1, -1);
        create_text_message_unless_suppressed(0, 0x80, 0xE8, 1, 0x14, COLLECTION_TEXT(6));
        create_text_message_unless_suppressed(0, 0xEE, 0xFC, 1, 0x14, COLLECTION_TEXT(3));
        create_text_message_unless_suppressed(0, 0x16E, 0xFC, 1, 0x14, COLLECTION_TEXT(4));
        list = gRecordLists[m->unk4];
        for (line = RECORD_DESCRIPTION(list[m->unk6].bit), y = 0xA8; *line != NULL; line++, y += 0x14) {
            strcpy(D_005A3F80, D_0055FB28[0]);
            strcat(D_005A3F80 + 4, *line);
            create_text_message_unless_suppressed(0, 0x78, y, 1, 0x14, D_005A3F80);
        }
        create_text_message_unless_suppressed(0, 0x1E0, 0xA8, 1, 0x14, COLLECTION_TEXT(13));
        cost = list[m->unk6].cost;
        x = 0x1CC;
        if (cost <= 0) {
            cost = 0;
        }
        D_005A3F80[0] = 0;
        do {
            strcpy(tmp, D_005A3F80);
            strcpy(D_005A3F80, D_0055FB40[(s16)(cost % 10)]);
            strcat(D_005A3F80, tmp);
            x -= JP_PAL_F1(0x14, 0xA);
            cost /= 10;
        } while (cost > 0);
        strcpy(tmp, D_005A3F80);
        strcpy(D_005A3F80, D_0055FB28[0]);
        strcat(D_005A3F80, tmp);
        create_text_message_unless_suppressed(0, x, 0xA8, 0, 0x14, D_005A3F80);
        break;
    }
    if (m->unk36) {
        draw_collection_layout_sprites(&gCollectionLayout[57], gCollectionFonts, 6, -1);
        create_text_message_unless_suppressed(0, JP_US_PAL_F1(0x148, 0x12A, 0x10C), 0x114, 1, 0x14, COLLECTION_TEXT(1));
    }
}

/* The record window drawn (unk35 1: without its text).
   File 1 only. */
void draw_collection_costume_preview(MenuState *m) {
    char **line;
    s16 y;

    switch ((u8)m->unk35) {
    case 1:
        draw_collection_layout_sprites(&gCollectionLayout[64], gCollectionFonts, 0xB, -1);
        draw_collection_layout_sprites(&gCollectionLayout[129], gCollectionFonts, 1, -1);
        draw_collection_layout_sprites(&D_0055E400[m->unk6], D_0055E280, 1, -1);
        break;
    case 2:
        draw_collection_layout_sprites(&gCollectionLayout[64], gCollectionFonts, 0xB, -1);
        draw_collection_layout_sprites(&gCollectionLayout[129], gCollectionFonts, 1, -1);
        draw_collection_layout_sprites(&D_0055E400[m->unk6], D_0055E280, 1, -1);
        for (line = COSTUME_DESCRIPTION(m->unk6), y = 0x74; *line != NULL; line++, y += 0x14) {
            create_text_message_unless_suppressed(0, 0x158, y, 1, 0x14, *line);
        }
        for (line = COSTUME_CONDITION(m->unk6), y = 0xEA; *line != NULL; line++, y += 0x14) {
            create_text_message_unless_suppressed(0, 0x158, y, 1, 0x14, *line);
        }
        for (line = COSTUME_NOTE, y = 0x138; *line != NULL; line++, y += 0x14) {
            create_text_message_unless_suppressed(0, 0x158, y, 1, 0x14, *line);
        }
        break;
    }
}

/* The record list window (unk35 1: without its list): the picked line lit with its scroll bar,
   four records with the number of times each was seen, and the prompts.
   File 1 only. */
#pragma push
#pragma opt_loop_invariants off
void draw_collection_sound_browser_track_rows(MenuState *m) {
    RecordLine *r;
    s16 total;
    MenuText t;
    u16 i;
    s16 n;
    char num[0x100];
    s16 x;
    s32 y;
    s8 k;
#ifdef VERSION_F1_PAL
    char **text;
#endif

    switch ((u8)m->unk35) {
    case 1:
        draw_collection_layout_sprites(&gCollectionLayout[88], gCollectionFonts, 0xB, -1);
        break;
    case 2:
        draw_collection_layout_sprites(&gCollectionLayout[88], gCollectionFonts, 3, -1);
        if (m->unk39 == 0) {
            t = gCollectionLayout[105];
            t.y += (s16)((m->cursor - m->first) * 24);
            func_00557AF0(&t, gCollectionFonts, 1, 0, 0xFFFF0000, 0, 0xFFFF0000);
            t = gCollectionLayout[125];
            t.y += (s16)((m->cursor - m->first) * 24);
            func_00557AF0(&t, gCollectionFonts, 1, 0xFFFF0000, 0, 0xFFFF0000, 0);
        }
        draw_collection_layout_sprites(&gCollectionLayout[91], gCollectionFonts, 8, -1);
        total = m->lines - 4;
        if (total < 0) {
            total = 0;
        }
        draw_collection_segmented_scrollbar(m, 0x204, 0xB8, 7, total, m->first, 0x38);
        for (i = 0; i < 4; i++) {
            k = m->first + i;
            if (k >= m->lines) {
                break;
            }
#ifdef VERSION_F1_PAL
            /* the third language's names are longer */
            if (gOptions.language == 3) {
                r = &D_005A4080[k];
                y = i * 24 + 0xA9;
                create_text_message_unless_suppressed(0, 0x90, y, 1, 0x14, get_sound_track_names()[(s16)r->id]);
            } else {
                r = &D_005A4080[k];
                y = i * 24 + 0xA9;
                create_text_message_unless_suppressed(0, 0xAE, y, 1, 0x14, get_sound_track_names()[(s16)r->id]);
            }
#else
            r = &D_005A4080[k];
            y = i * 24 + 0xA9;
            create_text_message_unless_suppressed(0, 0xAE, y, 1, 0x14, D_0055FA50[(s16)r->id]);
#endif
            n = r->unk2;
            x = 0x1AA;
            if (n < 0) {
                n = 0;
            }
            n++;
            D_005A3F80[0] = 0;
            do {
                strcpy(num, D_005A3F80);
                strcpy(D_005A3F80, D_0055FB40[(s16)(n % 10)]);
                strcat(D_005A3F80, num);
                x -= JP_PAL_F1(0x14, 0xA);
                n /= 10;
            } while (n > 0);
            strcpy(num, D_005A3F80);
            strcpy(D_005A3F80, D_0055FB3C[0]);
            strcat(D_005A3F80, num);
            create_text_message_unless_suppressed(0, x, y, 0, 0x14, D_005A3F80);
        }
        draw_collection_layout_sprites(COLLECTION_PROMPTS(110), gCollectionFonts, 4, -1);
#ifdef VERSION_F1_PAL
        text = get_collection_text();
#endif
        create_text_message_unless_suppressed(0, 0x98, 0x108, 1, 0x12, COLLECTION_TEXT(7));
        create_text_message_unless_suppressed(0, JP_US_PAL_F1(0x128, 0x120, 0x134), 0x108, 1, 0x12, COLLECTION_TEXT(8));
        create_text_message_unless_suppressed(0, JP_WEST(0xBC, 0xB0), 0x118, 1, 0x12, COLLECTION_TEXT(18));
        create_text_message_unless_suppressed(0, JP_WEST(0x154, 0xA4), 0x118, 1, 0x12, COLLECTION_TEXT(10));
        break;
    }
}
#pragma pop

/* The same for the second set of pages. */
#ifndef VERSION_F1_PAL
s32 func_0054F660(void);
s32 format_network_play_battle(void);
s32 format_network_play_scenario_clear(void);
s32 format_network_play_special_records(void);
s32 format_network_play_special_item(void);
#endif

#ifdef VERSION_F1_PAL
/* The network-play pages, which the PAL disc leaves empty: the play record.
   PAL File 1 only. */
static s32 func_0054F660(void) {
    return 0;
}

/* The battle page.
   PAL File 1 only. */
static s32 format_network_play_battle(void) {
    return 0;
}

/* The scenario clear page.
   PAL File 1 only. */
static s32 format_network_play_scenario_clear(void) {
    return 0;
}

/* The special achievement page.
   PAL File 1 only. */
static s32 format_network_play_special_records(void) {
    return 0;
}

/* The special item page.
   PAL File 1 only. */
static s32 format_network_play_special_item(void) {
    return 0;
}
#endif

/* Builds the records page of a network-play category and sets its scroll bar from the number of lines.
   File 1 only. */
void build_network_play_record_page(MenuList *l, s32 kind) {
    s32 n;
    f32 r;

    switch (kind) {
    case 0:
        n = func_0054F660();
        break;
    case 1:
        n = format_network_play_battle();
        break;
    case 2:
        n = format_network_play_scenario_clear();
        break;
    case 3:
        n = format_network_play_special_records();
        break;
    case 4:
        n = format_network_play_special_item();
        break;
    }
    if (n <= 13) {
        r = 0.0f;
    } else {
        r = 13.0f / n;
    }
    if (n - 13 <= 0) {
        l->bar = 200.0f;
        l->step = 0.0f;
    } else {
        l->bar = 200.0f * r;
        l->step = (200.0f - l->bar) / ((f32)(n - 1) - 12.0f);
    }
    l->lines = (s16)n;
}

#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
extern MenuPos gUsRecordLabelPlaces[];  /* where the five labels go */
extern char *gUsRecordLabels[];         /* the five labels (US) */
#endif

/* The records screens' view of the screen work (D_0023BE40). */
typedef struct {
    u8 unk0;
    u8 step;                /* 0x1 */
    u8 unk2[2];
    u16 kind;               /* 0x4: single play, network play or the third */
    u16 page;               /* 0x6: its category, 0 to 4 */
    u16 scroll;             /* 0x8: the first line shown */
    u8 unkA[0x158 - 0xA];
    s32 lines;              /* 0x158 */
} RecordsScreenWork;

#define RECORDS ((RecordsScreenWork *)D_0023BE40)

typedef union {
    MenuList list;
    RecordsScreenWork records;
} DemoScreenWork;

extern MenuText D_0055A660[];
void draw_text_with_colour_tags(const char *s, s32 x, s32 y, s32 size);

void func_00552840(DemoScreenWork *work) {
    MenuText box;
    s32 line;
    s32 n;
    s32 y;
    s32 j;
    s32 first;
    s16 down;
    s32 i;
#ifdef VERSION_F1_PAL
    char **text;
    s32 x;
#endif

    func_0054BFF0(D_0055A660, 0x14, -1);
    for (i = 0; i < 5; i++) {
        if (i == (&((DemoScreenWork *)D_0023BE40)->records)->page) {
            box = D_0055A660[i + 0x14];
            func_0054BFF0(&box, 1, D_0023A44C);
        }
    }
    func_0054BFF0(&D_0055A660[JP_WEST(25, 30)], JP_WEST(0xA, 5), -1);
    box = D_0055A660[35];
    n = (s32)((DemoScreenWork *)D_0023BE40)->list.bar;
    if (n >= 0) {
        down = (f32)(u32)(&((DemoScreenWork *)D_0023BE40)->records)->scroll * ((DemoScreenWork *)D_0023BE40)->list.step;
        box.y = box.y + down;
        box.h = 0x10;
        for (;;) {
            func_0054BFF0(&box, 1, -1);
            if (n - 0x10 <= 0) {
                if (n <= 0) {
                    break;
                }
                box.h = n;
                n = 0;
            } else {
                n -= 0x10;
            }
            box.y += 0x10;
        }
    }
#ifdef VERSION_F1_PAL
    text = get_records_page_labels();
#endif
    set_active_font_draw_order(-2);
    set_font_square_size(0x18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    i = (&((DemoScreenWork *)D_0023BE40)->records)->kind;
#ifdef VERSION_F1_PAL
    n = measure_text_width(text[i + 1]);
    set_active_font_cursor_xy((0x280 - n * 12) / 2, D_0055A5A0[i + 8].y);
    func_1B5090(text[i + 1]);
#else
    set_active_font_cursor_xy(D_0055A5A0[i + 8].x, D_0055A5A0[i + 8].y);
    draw_text_at_cursor(D_0055A5D0[i + 1]);
#endif
    set_font_square_size(0x14);
    for (i = 4; i < 6; i++) {
        set_active_font_cursor_xy(D_0055A5A0[i].x, D_0055A5A0[i].y);
        RECORD_TEXT(RECORD_LABELS[i]);
    }
    set_font_square_size(0x14);
    y = 0x86;
    first = (&((DemoScreenWork *)D_0023BE40)->records)->scroll;
    set_active_font_cursor_xy(0x28, y);
    set_active_font_packed_rgba(0x80808080);
    draw_text_with_colour_tags(gRecordPageLines[0], 0x28, y, 0x14);
    y += 0x14;
    for (j = 1; j < 13; j++) {
        line = first + j;
        if (!(line < work->records.lines)) {
            break;
        }
        set_active_font_cursor_xy(0x28, y);
        set_active_font_packed_rgba(0x80808080);
        draw_text_with_colour_tags(gRecordPageLines[line], 0x28, y, 0x14);
        y += 0x14;
    }
#ifdef VERSION_F1_US
    /* The US discs write five labels of their own over the page. */
    for (i = 0; i < 5; i++) {
        set_active_font_cursor_xy(gUsRecordLabelPlaces[i].x, gUsRecordLabelPlaces[i].y);
        set_active_font_packed_rgba(0x80808080);
        draw_text_at_cursor(gUsRecordLabels[i]);
    }
#endif
#ifdef VERSION_F1_PAL
    /* The PAL disc centres them. */
    text = get_records_button_labels();
    set_font_square_size(0x12);
    set_active_font_packed_rgba(0x80808080);
    for (i = 0; i < 5; i++) {
        x = gUsRecordLabelPlaces[i].x;
        y = gUsRecordLabelPlaces[i].y;
        n = (0x68 - measure_text_width(text[i]) * 9) / 2;
        set_active_font_cursor_xy(x + n, y);
        func_1B5090(text[i]);
    }
#endif
}
void set_active_font_no_shadow(s32 a);

/* The records screen: the menu of the three record kinds (left and right pick, 0x20 opens, Circle (0x10) leaves),
   then the chosen page: 0x400 and 0x800 change the category, up and down scroll, Circle returns to the menu.
   File 1 only. */
void func_00551F80(DemoTask *w, u16 pressed, u16 held) {
    s32 pad;
    u8 *step = &RECORDS->step;

    switch (*step) {
    case 0:
        (*step)++;
#ifdef VERSION_F1_PAL
        /* The PAL disc has single-play records only, so it opens them without asking which. */
        RECORDS->page = 0;
        RECORDS->scroll = 0;
        RECORDS->step = 2;
        build_single_play_record_page((MenuList *)D_0023BE40, RECORDS->page);
        break;
#endif
        /* falls through */
    case 1:
        if (pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            set_active_font_no_shadow(0);
            return_to_main_menu(w);
            break;
        }
        if (pressed & PAD_OK) {
            request_bank_twelve_sound_by_event(4);
            RECORDS->page = 0;
            RECORDS->scroll = 0;
            switch (RECORDS->kind) {
            case 0:
                RECORDS->step = 2;
                build_single_play_record_page((MenuList *)D_0023BE40, RECORDS->page);
                break;
            case 1:
                RECORDS->step = 3;
                build_network_play_record_page((MenuList *)D_0023BE40, RECORDS->page);
                break;
            case 2:
                RECORDS->step = 4;
                build_single_play_record_page((MenuList *)D_0023BE40, RECORDS->page);
                break;
            }
        } else if ((held & 1) && RECORDS->kind != 0) {
            RECORDS->kind--;
            request_bank_twelve_sound_by_event(2);
        } else if ((held & 2) && RECORDS->kind != 1) {
            request_bank_twelve_sound_by_event(2);
            RECORDS->kind++;
        }
        func_00552410(D_0023BE40);
        break;
    case 2:
        if (pressed & PAD_BACK) {
#ifdef VERSION_F1_PAL
            request_bank_twelve_sound_by_event(1);
            set_active_font_no_shadow(0);
            return_to_main_menu(w);
            break;
#else
            *step = 1;
            request_bank_twelve_sound_by_event(1);
#endif
        }
        if (pressed & 0x400) {
            request_bank_twelve_sound_by_event(2);
            RECORDS->page++;
            if (RECORDS->page >= 5) {
                RECORDS->page = 0;
            }
            build_single_play_record_page((MenuList *)D_0023BE40, RECORDS->page);
            RECORDS->scroll = 0;
        } else if (pressed & 0x800) {
            request_bank_twelve_sound_by_event(2);
            if (RECORDS->page == 0) {
                RECORDS->page = 4;
            } else {
                RECORDS->page--;
            }
            build_single_play_record_page((MenuList *)D_0023BE40, RECORDS->page);
            RECORDS->scroll = 0;
        } else {
            pad = pressed | held;
            if ((pad & 1) && RECORDS->scroll != 0) {
                request_bank_twelve_sound_by_event(2);
                RECORDS->scroll--;
            } else if ((pad & 2) && RECORDS->scroll + 13 != RECORDS->lines) {
                request_bank_twelve_sound_by_event(2);
                RECORDS->scroll++;
            }
        }
        func_00552840((DemoScreenWork *)D_0023BE40);
        break;
    case 3:
        if (pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(1);
            RECORDS->step = 1;
        }
        if (pressed & 0x400) {
            request_bank_twelve_sound_by_event(2);
            RECORDS->page++;
            if (RECORDS->page >= 5) {
                RECORDS->page = 0;
            }
            build_network_play_record_page((MenuList *)D_0023BE40, RECORDS->page);
            RECORDS->scroll = 0;
        } else if (pressed & 0x800) {
            request_bank_twelve_sound_by_event(2);
            if (RECORDS->page == 0) {
                RECORDS->page = 4;
            } else {
                RECORDS->page--;
            }
            build_network_play_record_page((MenuList *)D_0023BE40, RECORDS->page);
            RECORDS->scroll = 0;
        } else {
            pad = pressed | held;
            if ((pad & 1) && RECORDS->scroll != 0) {
                request_bank_twelve_sound_by_event(2);
                RECORDS->scroll--;
            } else if ((pad & 2) && RECORDS->scroll + 13 != RECORDS->lines) {
                request_bank_twelve_sound_by_event(2);
                RECORDS->scroll++;
            }
        }
        func_00552840((DemoScreenWork *)D_0023BE40);
        break;
    case 4:
        if (pressed & PAD_BACK) {
            *step = 1;
        }
        func_00552840((DemoScreenWork *)D_0023BE40);
        break;
    }
}

/* A menu screen's step: fades in (state 0x30), then goes on.
   File 1 only. */
void open_collection_purchase_modal_animation(MenuState *m) {
    if (m->sub == 0) {
        m->sub++;
        ((MenuFade *)m)->state = 0;
    }
    if (animate_collection_modal_open_or_close((MenuFade *)m, 0)) {
        m->step++;
        m->sub = 0;
    }
}

/* Fades out, then resets the cursor.
   File 1 only. */
void close_collection_purchase_modal(MenuState *m) {
    if (m->sub == 0) {
        m->sub++;
        ((MenuFade *)m)->state = 0;
    }
    if (animate_collection_modal_open_or_close((MenuFade *)m, 1)) {
        return_collection_to_interactive((u8 *)m);
    }
}

MenuText D_0055D3E8[3] __attribute__((aligned(4))) = {
    { 73, 0, 0, 160, 424, 32, 16 },
    { 70, 0, 0, 336, 424, 16, 16 },
    { 71, 0, 0, 416, 424, 16, 16 },
};

/* The help line: three texts and three button pictures.
   File 1 only. */
void draw_collection_catalogue_navigation(MenuState *m) {
#ifdef VERSION_F1_PAL
    char **text;
#endif
    draw_collection_layout_sprites(D_0055D3E8, gCollectionFonts, 3, -1);
#ifdef VERSION_F1_PAL
    text = get_collection_text();
#endif
    /* The US and PAL discs put the three texts a little differently for their wider letters. */
    create_text_message_unless_suppressed(0, JP_US_PAL_F1(0xC8, 0xC0, 0x82), JP_WEST(0x1A8, 0x1A0), 1, 0x12, COLLECTION_TEXT(15));
    create_text_message_unless_suppressed(0, JP_US_PAL_F1(0x160, 0x168, 0x15A), JP_WEST(0x1A8, 0x1A0), 1, 0x12, COLLECTION_TEXT(16));
    create_text_message_unless_suppressed(0, JP_US_PAL_F1(0x1B8, 0x1BE, 0x1D4), JP_WEST(0x1A8, 0x1A0), 1, 0x12, COLLECTION_TEXT(17));
}

extern void (*D_0055FB68[])(MenuState *m);
extern char **D_0055F0B0[];     /* per record bit: its text's lines, NULL ends */
extern char *D_0055FAB4[];
extern char *D_0055FAD8[];      /* the cost's unit */
char *strcpy(char *to, const char *from);
char *strcat(char *to, const char *from);
void draw_collection_sixteen_entry_grid_with_lock_and_price_state(MenuState *m);

/* The record's page: its step, the menu's drawing, the record's text when it is bought or seen, a note
   when seen, and otherwise its cost in full width digits (up to six).
   File 1 only. */
void update_collection_catalogue(MenuState *m) {
    char **line;
    RecordEntry *list;
    s16 y;
    s16 x;
    s32 cost;
    u16 i;
    s32 limit;
    char out[0x40];
    char tmp[0x40];

    D_0055FB68[m->step](m);
    draw_collection_background_and_heading(m);
    draw_collection_sixteen_entry_grid_with_lock_and_price_state(m);
    draw_collection_reward_points_decimal((MenuNum *)m);
    draw_collection_catalogue_navigation(m);
    list = gRecordLists[m->unk4];
    line = RECORD_DESCRIPTION(list[m->unk6].bit);
    if (!test_collection_entry_available_bit(list[m->unk6].who, list[m->unk6].bit) && !test_collection_entry_purchased_bit(list[m->unk6].who, list[m->unk6].bit)) {
        return;
    }
    for (y = 0x12C; *line != NULL; line++, y += 0x14) {
        create_text_message_unless_suppressed(0, 0x1C, y, 1, 0x14, *line);
    }
    if (test_collection_entry_purchased_bit(list[m->unk6].who, list[m->unk6].bit)) {
        create_text_message_unless_suppressed(0, JP_WEST(0x124, 0x98), JP_WEST(0x168, 0x178), 1, 0x14, COLLECTION_BOUGHT);
    }
    cost = list[m->unk6].cost;
    for (limit = 1, i = 0; i < 6; i++) {
        limit *= 10;
    }
    if (!(cost < limit)) {
        cost = limit - 1;
    }
    out[0] = 0;
    x = 0x120;
    do {
        strcpy(tmp, out);
        strcpy(out, D_0055FB40[cost % 10]);
        strcat(out, tmp);
        x -= JP_PAL_F1(0x14, 0xA);
        cost /= 10;
    } while (cost > 0);
    strcat(out, COLLECTION_UNIT);
    create_text_message_unless_suppressed(0, x, 0x12C, 1, 0x14, out);
}

void clear_voice_archive_slot_bytes(void);
void start_ADXT_archive_member(s32 a, s32 b, s32 c);
void start_message_queue(void);
void AreaFade_Start(s32 n);
void Movie_StartOptionsLoop(void);
void Movie_StopAndDestroy(void);
void func_005549E0(void);
void build_purchased_picture_page_counts(MenuState *m);
void step_purchased_picture_pages(MenuState *m, s32 up);
void draw_collection_sixteen_entry_grid_with_lock_and_price_state(MenuState *m);
void draw_collection_purchase_yes_no_price(MenuState *m);
void draw_record_page_fraction(MenuState *m);
void set_collection_entry_purchased_bit(s8 who, u16 bit);
void draw_collection_animated_modal_frame(MenuFade *f, u8 k);
static s32 test_collection_entry_purchased_bit(s8 who, u16 bit);

/* Runs the screen's step, and while it shows the records (screens 2-7) restarts the movie every 30 minutes.
   File 1 only. */
void dispatch_collection_state(u8 *s) {
    MenuState *m = (MenuState *)s;

    tick_collection_cursor_blink_countdown(m);
    D_0055FAF0[m->unk1](s);
    if (m->unk1 >= 2 && m->unk1 < 8) {
        if (m->music) {
            m->frames++;
            if (!m->paused) {
                if (m->frames >= 0x1A5E0) {
                    Movie_StopAndDestroy();
                    m->paused = 1;
                }
            } else if (m->frames >= 0x1A5EA) {
                Movie_StartOptionsLoop();
                m->frames = 0;
                m->paused = 0;
            }
        } else {
            m->frames = 0;
            m->paused = 0;
        }
    }
}

/* Screen 0: starts the records: 30 frames, the save's number, sound and movie.
   File 1 only. */
void initialize_collection_menu_points(MenuState *m) {
    m->unk1++;
    m->wait = 30;
    m->unk3A = 0;
    m->value = gSystemSave.value;
    clear_voice_archive_slot_bytes();
    start_ADXT_archive_member(0, 0x43, 0);
    start_message_queue();
    AreaFade_Start(8);
    Movie_StartOptionsLoop();
    m->music = 1;
    m->frames = 0;
}

/* Screen 1: draws while the wait runs.
   File 1 only. */
void advance_collection_opening_delay(MenuState *m) {
    if (--m->wait <= 0) {
        m->unk1++;
    }
    draw_collection_background_and_heading(m);
    draw_collection_sixteen_entry_grid_with_lock_and_price_state(m);
    draw_collection_reward_points_decimal((MenuNum *)m);
    AreaFade_Start(8);
}

/* Runs the purchase dialogue's current step and draws the menu: background, heading, entry grid, points and, from
   step 2, the yes/no price box.
   File 1 only. */
void dispatch_collection_purchase_dialogue(MenuState *m) {
    D_0055FB80[m->step](m);
    draw_collection_background_and_heading(m);
    draw_collection_sixteen_entry_grid_with_lock_and_price_state(m);
    draw_collection_reward_points_decimal((MenuNum *)m);
    if (m->step >= 2) {
        draw_collection_purchase_yes_no_price(m);
        draw_collection_animated_modal_frame((MenuFade *)m, 0);
    }
}

/* Counts value down to low (button 0x20 at once); then marks the record picked as seen.
   File 1 only. */
void animate_collection_points_deduction(MenuState *m) {
    RecordEntry *e;

    if ((m->value -= m->rate) <= m->low || (gMenuPad[0] & PAD_OK)) {
        m->step = 6;
        m->wait = 10;
        gSystemSave.value = m->low;
        m->value = m->low;
        /* match: the address as integers keeps the original's operand order. */
        e = (RecordEntry *)((s32)gRecordLists[m->unk4] + m->unk6 * (s32)sizeof(RecordEntry));
        set_collection_entry_purchased_bit(e->who, e->bit);
        m->unk3A = 1;
    }
    request_bank_twelve_sound_by_event(3);
}

void draw_collection_sixteen_entry_grid_with_lock_and_price_state(MenuState *m);
void draw_collection_costume_preview(MenuState *m);
u8 animate_collection_modal_open_or_close(MenuFade *f, s32 in);

/* The records' buying question: left/right moves, 0x20 buys the entry when the points cover it
   (setting the count down's speed) or says they don't, 0x20 on "no" and 0x10 go back.
   File 1 only. */
void handle_collection_purchase_yes_no(MenuState *m) {
    if (gMenuPad[0] & 0xC) {
        m->unk5 ^= 1;
        request_bank_twelve_sound_by_event(0);
    }
    if (gMenuPad[0] & PAD_OK) {
        if (m->unk5 == 0) {
            RecordEntry *list = gRecordLists[m->unk4];

            if (m->value >= list[m->unk6].cost) {
                m->step++;
                m->low = gSystemSave.value - list[m->unk6].cost;
                m->value = gSystemSave.value;
                m->rate = list[m->unk6].cost / 37;
                if (m->rate < 7) {
                    m->rate = 7;
                } else if (m->rate % 10 < 2) {
                    m->rate += 2;
                }
                request_bank_twelve_sound_by_event(1);
            } else {
                m->step += 2;
                m->wait = JP_PAL_F1(30, 45);
                m->unk36 = 1;
                request_bank_twelve_sound_by_event(8);
            }
        } else {
            m->step = 6;
            m->sub = 0;
            m->wait = 5;
            request_bank_twelve_sound_by_event(7);
        }
    } else if (gMenuPad[0] & PAD_BACK) {
        m->step = 6;
        m->sub = 0;
        m->wait = 5;
        request_bank_twelve_sound_by_event(7);
    }
}

/* The records' message window: opens, waits for 0x10, closes, then back to screen 2.
   File 1 only. */
void run_collection_costume_information_modal(MenuState *m) {
    switch (m->step) {
    case 0:
        m->step++;
        m->wait = 5;
        m->unk30[3] = 0;
        break;
    case 1:
        if (--m->wait <= 0) {
            m->step++;
            m->sub = 0;
        }
        break;
    case 2:
        if (m->sub == 0) {
            m->sub++;
            m->unk30[0] = 0;
        }
        if (animate_collection_modal_open_or_close((MenuFade *)m, 0)) {
            m->step++;
            m->sub = 0;
        }
        break;
    case 3:
        if (gMenuPad[0] & PAD_BACK) {
            m->step++;
            m->sub = 0;
            m->wait = 5;
            request_bank_twelve_sound_by_event(7);
        }
        break;
    case 4:
        if (--m->wait <= 0) {
            m->step++;
            m->sub = 0;
        }
        break;
    case 5:
        if (m->sub == 0) {
            m->sub++;
            m->unk30[0] = 0;
        }
        if (animate_collection_modal_open_or_close((MenuFade *)m, 1)) {
            return_collection_to_interactive((u8 *)m);
        }
        break;
    }
    draw_collection_background_and_heading(m);
    draw_collection_sixteen_entry_grid_with_lock_and_price_state(m);
    draw_collection_reward_points_decimal((MenuNum *)m);
    draw_collection_costume_preview(m);
    draw_collection_animated_modal_frame((MenuFade *)m, 2);
}

void run_collection_prerecorded_movie(MenuState *m);
void draw_collection_sixteen_entry_grid_with_lock_and_price_state(MenuState *m);
void build_purchased_movie_groups(MenuState *m);
void draw_collection_movie_group_or_clip_list(MenuState *m);
void draw_collection_return(MenuState *m);
void draw_collection_animated_modal_frame(MenuFade *f, u8 k);
u8 animate_collection_modal_open_or_close(MenuFade *f, s32 in);
void request_bank_twelve_sound_by_event(s32 id);
void AreaFade_Start(s32 n);
void start_ADXT_archive_member(s32 a, s32 b, s32 c);
void configure_stream_channel_level_ramp(s32 a, s32 b, s32 c);
s32 func_00549210(s32 id);
s32 is_demo_stream_ready(void);
void func_00549640(void);
s32 is_demo_cutscene_done(void);
void Movie_StartOptionsLoop(void);
void Movie_StopAndDestroy(void);
extern s32 D_003063F8[];            /* buttons repeating */
extern u16 gOptionsScenario[];            /* the room */
/* The records' list window's lists (0x7A bytes each). */
typedef struct {
    s16 n;
    s16 id[0x3C];
} RecordList;
extern RecordList D_005A40C2[];

/* The groups shown (0x7A bytes each; D_005A40C2 views them from count). */
typedef struct {
    s16 id;                 /* 0x0: -1 free */
    s16 count;              /* 0x2 */
    s16 line[0x3B];         /* 0x4 */
} RecordGroup;
extern RecordGroup D_005A40C0[];
char *D_0055F910[8] = {
    "<p1>\203I\201[\203v\203j\203\223\203O", "<p1>\224\255\201@\201@\220\266",
    "<p1>\227\353\201@\201@\211\272", "<p1>\221\203\201@\201@\214A",
    "<p1>\215\226\201@\201@\211\212", "<p1>\214\210\201@\201@\210\323",
    "<p1>\203G\203s\203\215\201[\203O", 0,
};      /* per record group: its name */
extern char *D_0055F930[];      /* per record in a group: its name */
void draw_collection_segmented_scrollbar(void *w, s16 x, s16 y, s16 shown, s16 total, s16 pos, s16 height);
void func_00557AF0(MenuText *t, MenuFont *unused, s32 n, u32 c0, u32 c1, u32 c2, u32 c3);

/* The grouped records' window (unk35 2): while picking a group (steps 3 and 10), four groups' names, the
   cursor and the two prompts; while picking a record (step 8), four of the group's records.
   File 1 only. */
void draw_collection_movie_group_or_clip_list(MenuState *m) {
    MenuText t;
    s16 total;
    s32 from;
    u16 i;
    s32 first;
    u16 k;
    s32 id;
    s32 n;
#ifdef VERSION_F1_PAL
    char **text;
#endif

    switch ((u8)m->unk35) {
    case 1:
        draw_collection_layout_sprites(&gCollectionLayout[99], gCollectionFonts, 3, -1);
        break;
    case 2:
        draw_collection_layout_sprites(&gCollectionLayout[99], gCollectionFonts, 3, -1);
        if (m->step == 3 || m->step == 0xA) {
            total = m->unk2C - 4;
            if (total < 0) {
                total = 0;
            }
            draw_collection_segmented_scrollbar(m, 0x204, 0xB8, 7, total, m->unk2A, 0x38);
            first = m->unk2A;
            for (i = 0; i < 4; i++) {
                id = D_005A40C0[first + i].id;
                if (id == -1) {
                    break;
                }
                create_text_message_unless_suppressed(0, 0x12E, i * 24 + 0xA8, 1, 0x14, MOVIE_GROUP_NAMES[(s16)id]);
            }
            t = gCollectionLayout[105];
            t.y += (s16)((m->unk28 - m->unk2A) * 24);
            func_00557AF0(&t, gCollectionFonts, 1, 0, 0xFFFF0000, 0, 0xFFFF0000);
            t = gCollectionLayout[125];
            t.y += (s16)((m->unk28 - m->unk2A) * 24);
            func_00557AF0(&t, gCollectionFonts, 1, 0xFFFF0000, 0, 0xFFFF0000, 0);
            draw_collection_layout_sprites(COLLECTION_PROMPTS(106), gCollectionFonts, 2, -1);
#ifdef VERSION_F1_PAL
            text = get_collection_text();
#endif
            create_text_message_unless_suppressed(0, 0x98, 0x108, 1, 0x14, COLLECTION_TEXT(11));
            create_text_message_unless_suppressed(0, JP_US_PAL_F1(0x128, 0x120, 0x98), JP_PAL_F1(0x108, 0x118), 1, 0x14, COLLECTION_TEXT(8));
        } else if (m->step == 8) {
            total = D_005A40C2[m->unk28].n - 4;
            if (total < 0) {
                total = 0;
            }
            draw_collection_segmented_scrollbar(m, 0x204, 0xB8, 7, total, m->unk2B, 0x38);
            from = m->unk2B;
            for (k = 0; k < 4; k++) {
                n = from + k;
                if (!(n < D_005A40C0[m->unk28].count)) {
                    break;
                }
#ifdef VERSION_F1_PAL
                id = D_005A40C0[m->unk28].line[n];
                create_text_message_unless_suppressed(0, 0x100, k * 24 + 0xA8, 1, 0x14, MOVIE_NAMES[(s16)id]);
#else
                create_text_message_unless_suppressed(0, 0x100, k * 24 + 0xA8, 1, 0x14, MOVIE_NAMES[D_005A40C0[m->unk28].line[n]]);
#endif
            }
            t = gCollectionLayout[105];
            t.y += (s16)((m->unk29 - m->unk2B) * 24);
            func_00557AF0(&t, gCollectionFonts, 1, 0, 0xFFFF0000, 0, 0xFFFF0000);
            t = gCollectionLayout[125];
            t.y += (s16)((m->unk29 - m->unk2B) * 24);
            func_00557AF0(&t, gCollectionFonts, 1, 0xFFFF0000, 0, 0xFFFF0000, 0);
            draw_collection_layout_sprites(COLLECTION_PROMPTS(108), gCollectionFonts, 4, -1);
#ifdef VERSION_F1_PAL
            text = get_collection_text();
#endif
            create_text_message_unless_suppressed(0, 0x98, 0x108, 1, 0x12, COLLECTION_TEXT(7));
            create_text_message_unless_suppressed(0, JP_US_PAL_F1(0x128, 0x120, 0x134), 0x108, 1, 0x12, COLLECTION_TEXT(12));
            create_text_message_unless_suppressed(0, JP_WEST(0xE0, 0xB0), 0x118, 1, 0x12, COLLECTION_TEXT(9));
            create_text_message_unless_suppressed(0, JP_WEST(0x154, 0xA4), 0x118, 1, 0x12, COLLECTION_TEXT(JP_PAL_F1(10, 19)));
        }
        break;
    }
}

/* The records' list window: opens, picks a list (unk28, shown from unk2A), then one of its records
   (unk29 from unk2B), plays it (run_collection_prerecorded_movie), closes.
   File 1 only. */
void run_collection_purchased_movie_group(MenuState *m) {
    s32 pad;

    switch (m->step) {
    case 0:
        m->step++;
        m->sub = 0;
        m->wait = 5;
        m->unk30[3] = 0;
        m->unk30[4] = 0;
        build_purchased_movie_groups(m);
        break;
    case 1:
        if (--m->wait <= 0) {
            m->step++;
            m->sub = 0;
        }
        break;
    case 2:
        if (m->sub == 0) {
            m->sub++;
            m->unk30[0] = 0;
        }
        if (animate_collection_modal_open_or_close((MenuFade *)m, 0)) {
            m->step = 8;
            m->sub = 0;
        }
        break;
    case 3:
        pad = gMenuPad[0] | D_003063F8[0];
        if (pad & 1) {
            if (m->unk28 > 0) {
                m->unk28--;
                request_bank_twelve_sound_by_event(0);
            } else {
                m->unk28 = 0;
            }
            if (m->unk2A > m->unk28) {
                if (--m->unk2A < 0) {
                    m->unk2A = 0;
                }
            }
        } else if (pad & 2) {
            if (m->unk28 < m->unk2C - 1) {
                m->unk28++;
                request_bank_twelve_sound_by_event(0);
            } else {
                m->unk28 = m->unk2C - 1;
            }
            if (m->unk2A + 4 <= m->unk28) {
                m->unk2A++;
            }
        }
        if (gMenuPad[0] & PAD_OK) {
            m->step = 8;
            m->unk2B = 0;
            m->unk29 = 0;
            request_bank_twelve_sound_by_event(1);
        } else if (gMenuPad[0] & PAD_BACK) {
            request_bank_twelve_sound_by_event(7);
            m->step = 10;
            m->sub = 0;
            m->wait = 5;
        }
        break;
    case 8:
        pad = gMenuPad[0] | D_003063F8[0];
        if (pad & 1) {
            if (m->unk29 > 0) {
                m->unk29--;
                request_bank_twelve_sound_by_event(0);
            } else {
                m->unk29 = 0;
            }
            if (m->unk2B > m->unk29) {
                if (--m->unk2B < 0) {
                    m->unk2B = 0;
                }
            }
        } else if (pad & 2) {
            if (m->unk29 < D_005A40C2[m->unk28].n - 1) {
                m->unk29++;
                request_bank_twelve_sound_by_event(0);
            } else {
                m->unk29 = D_005A40C2[m->unk28].n - 1;
            }
            if (m->unk2B + 4 <= m->unk29) {
                m->unk2B++;
            }
        }
        if (gMenuPad[0] & PAD_OK) {
            m->step++;
            m->sub = 0;
            m->unk30[4] = 1;
            request_bank_twelve_sound_by_event(1);
        } else if (gMenuPad[0] & PAD_BACK) {
            m->step = 3;
            m->sub = 0;
            request_bank_twelve_sound_by_event(7);
        }
        break;
    case 9:
        run_collection_prerecorded_movie(m);
        break;
    case 10:
        if (--m->wait <= 0) {
            m->step++;
            m->sub = 0;
        }
        break;
    case 11:
        if (m->sub == 0) {
            m->sub++;
            m->unk30[0] = 0;
        }
        if (animate_collection_modal_open_or_close((MenuFade *)m, 1)) {
            if (m->unk30[4] != 0) {
                start_ADXT_archive_member(0, 0x43, 0);
            }
            return_collection_to_interactive((u8 *)m);
        }
        break;
    }
    if (m->step != 9) {
        draw_collection_background_and_heading(m);
        draw_collection_sixteen_entry_grid_with_lock_and_price_state(m);
        draw_collection_reward_points_decimal((MenuNum *)m);
        draw_collection_movie_group_or_clip_list(m);
        draw_collection_animated_modal_frame((MenuFade *)m, 3);
    }
}

/* The records' sound and movie player: stops the menu's movie, plays record unk28/unk29's, waits
   for it (or buttons 0x10 or 0x20), then restarts the menu's movie, back at screen 8.
   File 1 only. */
void run_collection_prerecorded_movie(MenuState *m) {
    s32 id = D_005A40C2[m->unk28].id[m->unk29];

    switch (m->sub) {
    case 0:
        stop_three_stream_channels();
        Movie_StopAndDestroy();
        m->music = 0;
        m->frames = 0;
        m->sub++;
        m->wait = 10;
        break;
    case 1:
        if (--m->wait == 0) {
            m->sub++;
        }
        break;
    case 2:
        if (func_00549210(id) == -1) {
            m->sub = 6;
        } else {
            m->sub++;
            m->wait = 0;
        }
        break;
    case 3:
        if (is_demo_stream_ready()) {
            m->sub++;
        } else {
            m->wait++;
            if (m->wait > 0x96) {
                func_00549640();
                m->wait = 10;
                m->sub = 4;
            }
        }
        break;
    case 4:
        if (is_demo_cutscene_done()) {
            m->wait = 10;
            m->sub++;
        } else if (gMenuPad[0] & 0x30) {
            func_00549640();
            m->wait = 10;
            m->sub++;
        }
        break;
    case 5:
        if (--m->wait == 0) {
            m->sub++;
            m->wait = 0x10;
            Movie_StartOptionsLoop();
            m->music = 1;
        }
        break;
    case 6:
        if (--m->wait == 0) {
            gOptionsScenario[0] = 0xFFFF;
            m->step = 8;
            m->sub = 0;
        }
        break;
    }
}

/* The records' yes/no screen: opens, moves between the answers, on "yes" goes on (else plays the
   leaving sound and goes back to screen 9 after 30 frames), closes on 0x10.
   File 1 only. */
void run_collection_exit_yes_no_modal(MenuState *m) {
    switch (m->step) {
    case 0:
        m->step++;
        m->sub = 0;
        m->unk5 = 1;
        m->wait = 5;
        break;
    case 1:
        if (--m->wait <= 0) {
            m->step++;
        }
        break;
    case 2:
        if (m->sub == 0) {
            m->sub++;
            m->unk30[0] = 0;
        }
        if (animate_collection_modal_open_or_close((MenuFade *)m, 0)) {
            m->step++;
            m->sub = 0;
        }
        break;
    case 3:
        if (gMenuPad[0] & 0xC) {
            m->unk5 ^= 1;
            request_bank_twelve_sound_by_event(0);
        }
        if (gMenuPad[0] & PAD_OK) {
            if (m->unk5 != 0) {
                m->step++;
                m->sub = 0;
                m->wait = 5;
                request_bank_twelve_sound_by_event(7);
            } else {
                m->step = 6;
                m->sub = 0;
                m->wait = 30;
                configure_stream_channel_level_ramp(0, 0, 10);
                request_bank_twelve_sound_by_event(1);
                AreaFade_Start(7);
            }
        } else if (gMenuPad[0] & PAD_BACK) {
            m->step++;
            m->sub = 0;
            m->wait = 5;
            request_bank_twelve_sound_by_event(7);
        }
        break;
    case 4:
        if (--m->wait <= 0) {
            m->step++;
            m->sub = 0;
        }
        break;
    case 5:
        if (m->sub == 0) {
            m->sub++;
            m->unk30[0] = 0;
        }
        if (animate_collection_modal_open_or_close((MenuFade *)m, 1)) {
            return_collection_to_interactive((u8 *)m);
        }
        break;
    case 6:
        if (--m->wait <= 0) {
            m->unk1 = 9;
            m->step = 0;
            m->sub = 0;
            Movie_StopAndDestroy();
        }
        break;
    }
    draw_collection_background_and_heading(m);
    draw_collection_sixteen_entry_grid_with_lock_and_price_state(m);
    draw_collection_reward_points_decimal((MenuNum *)m);
    draw_collection_return(m);
    draw_collection_animated_modal_frame((MenuFade *)m, 1);
}

/* The records list: up (8) and down (4) move, 0x10 goes back.
   File 1 only. */
void run_collection_purchased_picture_viewer(MenuState *m) {
    switch (m->step) {
    case 0:
        m->step++;
        build_purchased_picture_page_counts(m);
        break;
    case 1:
        if (gMenuPad[0] & 8) {
            request_bank_twelve_sound_by_event(4);
            step_purchased_picture_pages(m, 0);
        } else if (gMenuPad[0] & 4) {
            request_bank_twelve_sound_by_event(4);
            step_purchased_picture_pages(m, 1);
        } else if (gMenuPad[0] & PAD_BACK) {
            request_bank_twelve_sound_by_event(7);
            return_collection_to_interactive((u8 *)m);
        }
        break;
    }
    draw_record_page_fraction(m);
}

#ifdef VERSION_F1_PAL
/* The PAL save as far as these screens read it. */
typedef struct {
    u8 unk0[0x237C];
    u32 seen[8];            /* 0x237C: the records bought, one set for all characters */
    u32 unk239C;            /* 0x239C: the record page's money */
} PalSave;
#define PAL_SAVE ((PalSave *)&gSystemSave)
#endif

/* Marks record bit as seen by who (-1: all three).
   File 1 only. */
void set_collection_entry_purchased_bit(s8 who, u16 bit) {
#ifndef VERSION_F1_PAL
    u16 i;

#endif
    if (who == -1) {
#ifdef VERSION_F1_PAL
        PAL_SAVE->seen[(u32)bit >> 5] |= 1 << (bit & 0x1F);
#else
        for (i = 0; i < 3; i++) {
            gSystemSave.seen[i][(u32)bit >> 5] |= 1 << (bit & 0x1F);
        }
#endif
    } else {
        D_00305E54[who][bit / 32] |= 1 << (bit & 0x1F);
    }
}

/* The record pages' list: D_0055B2F0 entries in D_0055B300. */
extern u16 D_0055B2F0[];
RecordEntry D_0055B300[62] = {
    { 0, 0, 0xC, 500, { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 0, { 0x00, 0x00 } },
    { 0, 0, 0xD, 500, { 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 1, { 0x00, 0x00 } },
    { 0, 0, 0xE, 1000, { 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 2, { 0x00, 0x00 } },
    { 0, 0, 0xF, 500, { 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 3, { 0x00, 0x00 } },
    { 0, 0, 0x10, 500, { 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 4, { 0x00, 0x00 } },
    { 0, 0, 0x11, 1000, { 0x05, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 5, { 0x00, 0x00 } },
    { 0, 0, 0x12, 500, { 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 6, { 0x00, 0x00 } },
    { 0, 0, 0x13, 500, { 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 7, { 0x00, 0x00 } },
    { 0, 0, 0x14, 1000, { 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 8, { 0x00, 0x00 } },
    { 0, 0, 0x15, 500, { 0x09, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 9, { 0x00, 0x00 } },
    { 0, 0, 0x16, 500, { 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 10, { 0x00, 0x00 } },
    { 0, 0, 0x17, 1000, { 0x0B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 11, { 0x00, 0x00 } },
    { 0, 0, 0x18, 500, { 0x0C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 12, { 0x00, 0x00 } },
    { 0, 0, 0x19, 500, { 0x0D, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 13, { 0x00, 0x00 } },
    { 0, 0, 0x1A, 1000, { 0x0E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 14, { 0x00, 0x00 } },
    { 0, 0, 0x1B, 500, { 0x0F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 15, { 0x00, 0x00 } },
    { 0, 0, 0x1C, 500, { 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 16, { 0x00, 0x00 } },
    { 0, 0, 0x1D, 1000, { 0x11, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 17, { 0x00, 0x00 } },
    { 0, 0, 0x1E, 500, { 0x12, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 18, { 0x00, 0x00 } },
    { 0, 0, 0x1F, 500, { 0x13, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 19, { 0x00, 0x00 } },
    { 0, 0, 0x20, 1000, { 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 20, { 0x00, 0x00 } },
    { 0, 0, 0x21, 500, { 0x15, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 21, { 0x00, 0x00 } },
    { 0, 0, 0x22, 500, { 0x16, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 22, { 0x00, 0x00 } },
    { 0, 0, 0x23, 1000, { 0x17, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 23, { 0x00, 0x00 } },
    { 0, 0, 0x24, 1000, { 0x18, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 24, { 0x00, 0x00 } },
    { 0, 0, 0x25, 2000, { 0x19, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 25, { 0x00, 0x00 } },
    { 0, 0, 0x26, 2000, { 0x1A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 26, { 0x00, 0x00 } },
    { 0, 0, 0x27, 500, { 0x1B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 27, { 0x00, 0x00 } },
    { 0, 0, 0x28, 500, { 0x1C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 28, { 0x00, 0x00 } },
    { 0, 0, 0x29, 500, { 0x1D, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 29, { 0x00, 0x00 } },
    { 0, 0, 0x2A, 500, { 0x1E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 30, { 0x00, 0x00 } },
    { 0, 0, 0x2B, 500, { 0x1F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 31, { 0x00, 0x00 } },
    { 0, 0, 0x2C, 500, { 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 32, { 0x00, 0x00 } },
    { 0, 0, 0x2D, 500, { 0x21, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 33, { 0x00, 0x00 } },
    { 0, 0, 0x2E, 500, { 0x22, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 34, { 0x00, 0x00 } },
    { 0, 0, 0x2F, 500, { 0x23, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 35, { 0x00, 0x00 } },
    { 0, 0, 0x30, 500, { 0x24, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 36, { 0x00, 0x00 } },
    { 0, 0, 0x31, 2000, { 0x25, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 37, { 0x00, 0x00 } },
    { 0, 0, 0x32, 2000, { 0x26, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 38, { 0x00, 0x00 } },
    { 0, 0, 0x33, 2000, { 0x27, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 39, { 0x00, 0x00 } },
    { 0, 0, 0x34, 2000, { 0x28, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 40, { 0x00, 0x00 } },
    { 0, 0, 0x35, 2000, { 0x29, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 41, { 0x00, 0x00 } },
    { 0, 0, 0x36, 1500, { 0x2A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 42, { 0x00, 0x00 } },
    { 0, 0, 0x37, 1500, { 0x2B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 43, { 0x00, 0x00 } },
    { 0, 0, 0x38, 1500, { 0x2C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 44, { 0x00, 0x00 } },
    { 0, 0, 0x39, 1500, { 0x2D, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 45, { 0x00, 0x00 } },
    { 0, 0, 0x3A, 1500, { 0x2E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 46, { 0x00, 0x00 } },
    { 0, 0, 0x3B, 1500, { 0x2F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 47, { 0x00, 0x00 } },
    { 0, 0, 0x3C, 1500, { 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 48, { 0x00, 0x00 } },
    { 0, 0, 0x3D, 1500, { 0x31, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 49, { 0x00, 0x00 } },
    { 0, 0, 0x3E, 1500, { 0x32, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 50, { 0x00, 0x00 } },
    { 0, 0, 0x3F, 1500, { 0x33, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 51, { 0x00, 0x00 } },
    { 0, 0, 0x40, 1500, { 0x34, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 52, { 0x00, 0x00 } },
    { 0, 0, 0x41, 1500, { 0x35, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 53, { 0x00, 0x00 } },
    { 0, 0, 0x42, 1500, { 0x36, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 54, { 0x00, 0x00 } },
    { 0, 0, 0x43, 1500, { 0x37, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 55, { 0x00, 0x00 } },
    { 0, 0, 0x44, 1500, { 0x38, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 56, { 0x00, 0x00 } },
    { 0, 0, 0x45, 1500, { 0x39, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 57, { 0x00, 0x00 } },
    { 0, 0, 0x46, 1500, { 0x3A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 58, { 0x00, 0x00 } },
    { 0, 0, 0x47, 1500, { 0x3B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 59, { 0x00, 0x00 } },
    { 0, 0, 0x48, 1500, { 0x3C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 60, { 0x00, 0x00 } },
    { 0, 0, 0x49, 1500, { 0x3D, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, 61, { 0x00, 0x00 } },
};

/* Counts the pages of the records seen (unk20), and places the page shown (unk22) and record (unk24) on
   entry unk6, or on the first one seen.
   File 1 only. */
void build_purchased_picture_page_counts(MenuState *m) {
    u16 pages = 0;
    u16 before = 0;
    s32 here = 0;
    s32 found = 0;
    u16 i;
    u16 n;
    RecordEntry *e;

    m->unk22 = 0;
    m->unk26 = 0;
    n = D_0055B2F0[0];
    for (i = 0; i < n; i++) {
        e = &D_0055B300[i];
        if (test_collection_entry_purchased_bit(e->who, e->bit)) {
            pages += D_0055C0A0[e->id].count;
            if (!found) {
                m->unk24 = i;
                found = 1;
            }
            if (!here) {
                if (i == m->unk6) {
                    here = 1;
                    m->unk22 = before + 1;
                    m->unk24 = m->unk6;
                } else {
                    before += D_0055C0A0[e->id].count;
                }
            }
        }
    }
    m->unk20 = pages;
}

/* Turns to the page before (up) or after, moving to the next record seen when the record's pages run out.
   File 1 only. */
void step_purchased_picture_pages(MenuState *m, s32 up) {
    RecordEntry *e;
    u16 k;
    s16 j;
    u16 n;

    if (up) {
        e = &D_0055B300[m->unk24];
        if (--m->unk26 < 0) {
            n = D_0055B2F0[0];
            for (k = 0; k < n; k++) {
                j = m->unk24 - 1 - k;
                if (j < 0) {
                    j += (s16)n;
                }
                e = &D_0055B300[j];
                if (test_collection_entry_purchased_bit(e->who, e->bit)) {
                    m->unk24 = j;
                    break;
                }
            }
            m->unk26 = (s16)D_0055C0A0[e->id].count - 1;
        }
        if (--m->unk22 <= 0) {
            m->unk22 = m->unk20;
        }
    } else {
        e = &D_0055B300[m->unk24];
        if (++m->unk26 >= (s16)D_0055C0A0[e->id].count) {
            n = D_0055B2F0[0];
            for (k = 0; k < n; k++) {
                j = (m->unk24 + 1 + k) % n;
                e = &D_0055B300[j];
                if (test_collection_entry_purchased_bit(e->who, e->bit)) {
                    m->unk24 = j;
                    break;
                }
            }
            m->unk26 = 0;
        }
        if (++m->unk22 > m->unk20) {
            m->unk22 = 1;
        }
    }
}

typedef struct {
    s16 group;              /* 0x0 */
    s16 n;                  /* 0x2 */
    s16 line[3];            /* 0x4 */
} RecordPlace;
extern u16 D_0055B2F4[];
extern RecordEntry D_0055BA50[59];
extern RecordPlace D_0055C550[59];

/* Groups the unlocked entries of D_0055BA50, and places the cursor on entry unk6's line, four groups and
   four lines shown.
   File 1 only. */
void build_purchased_movie_groups(MenuState *m) {
    RecordEntry *e;
    RecordPlace *pl;
    s16 g;
    u16 k;
    s32 at;
    s16 n;
    s16 groups;
    u16 i;
    u16 j;
    RecordGroup *p;
    s16 *c;
    u16 total;

    for (i = 0; i < 7; i++) {
        D_005A40C0[i].id = -1;
        D_005A40C0[i].count = 0;
    }
    m->unk28 = 0;
    m->unk29 = 0;
    m->unk2A = 0;
    m->unk2B = 0;
    total = D_0055B2F4[0];
    for (i = 0; i < total; i++) {
        e = &D_0055BA50[i];
        if (test_collection_entry_purchased_bit(e->who, e->bit)) {
            g = -1;
            for (k = 0; k < 7; k++) {
                s16 grp = D_0055C550[e->id].group;
                s16 id = D_005A40C0[k].id;

                if (id == grp || id == -1) {
                    g = k;
                    D_005A40C0[g].id = grp;
                    break;
                }
            }
            if (g >= 0) {
                p = &D_005A40C0[g];
                c = &p->count;
                n = *c;
                if (i == m->unk6) {
                    m->unk28 = g;
                    m->unk29 = n;
                }
                for (j = 0; (at = j) < (pl = &D_0055C550[e->id])->n; j++) {
                    p->line[n++] = pl->line[at];
                }
                *c = n;
            }
        }
    }
    for (i = 0; i < 7; i++) {
        if (D_005A40C0[i].id == -1) {
            break;
        }
    }
    groups = i;
    if (groups < 4) {
        m->unk2A = 0;
    } else if (groups - m->unk28 >= 4) {
        m->unk2A = m->unk28;
    } else {
        m->unk2A = groups - 4;
    }
    m->unk2C = groups;
    n = D_005A40C0[m->unk28].count;
    if (n < 4) {
        m->unk2B = 0;
    } else if (n - m->unk29 >= 4) {
        m->unk2B = m->unk29;
    } else {
        m->unk2B = n - 4;
    }
}

/* Lists the unlocked entries of D_0055BEF0 and places the cursor on unk6, four lines shown.
   File 1 only. */
void build_purchased_sound_collection_rows(MenuState *m) {
    u16 i;
    u16 n;

    m->cursor = 0;
    for (n = 0, i = 0; i < 16; i++) {
        if (test_collection_entry_purchased_bit(D_0055BEF0[i].who, D_0055BEF0[i].bit)) {
            D_005A4080[n].id = D_0055BEF0[i].id;
            D_005A4080[n].unk2 = 0;
            if (i == m->unk6) {
                m->cursor = n;
            }
            n++;
        }
    }
    m->lines = n;
    if (n < 4) {
        m->first = 0;
    } else if (n - m->cursor >= 4) {
        m->first = m->cursor;
    } else {
        m->first = n - 4;
    }
}

MenuText D_0055D40C __attribute__((aligned(4))) = { 66, 0, 0, 336, 308, 228, 68 };
MenuText D_0055DC88 = { 0, 0, 0, 24, 136, 56, 40 };         /* a cell's picture */
MenuFont D_0055D420[179] = {
    { 0, 0, 192, 56, 40 },
    { 0, 56, 192, 56, 40 },
    { 0, 112, 192, 56, 40 },
    { 0, 168, 192, 56, 40 },
    { 0, 224, 192, 56, 40 },
    { 0, 280, 192, 56, 40 },
    { 0, 336, 192, 56, 40 },
    { 0, 392, 192, 56, 40 },
    { 0, 448, 192, 56, 40 },
    { 0, 0, 232, 56, 40 },
    { 0, 56, 232, 56, 40 },
    { 0, 112, 232, 56, 40 },
    { 0, 168, 232, 56, 40 },
    { 0, 224, 232, 56, 40 },
    { 0, 280, 232, 56, 40 },
    { 0, 336, 232, 56, 40 },
    { 0, 392, 232, 56, 40 },
    { 0, 448, 232, 56, 40 },
    { 0, 0, 272, 56, 40 },
    { 0, 56, 272, 56, 40 },
    { 0, 112, 272, 56, 40 },
    { 0, 168, 272, 56, 40 },
    { 0, 224, 272, 56, 40 },
    { 0, 280, 272, 56, 40 },
    { 0, 336, 272, 56, 40 },
    { 0, 392, 272, 56, 40 },
    { 0, 448, 272, 56, 40 },
    { 0, 0, 312, 56, 40 },
    { 0, 56, 312, 56, 40 },
    { 0, 112, 312, 56, 40 },
    { 0, 168, 312, 56, 40 },
    { 0, 224, 312, 56, 40 },
    { 0, 280, 312, 56, 40 },
    { 0, 336, 312, 56, 40 },
    { 0, 392, 312, 56, 40 },
    { 0, 448, 312, 56, 40 },
    { 0, 0, 352, 56, 40 },
    { 0, 56, 352, 56, 40 },
    { 0, 112, 352, 56, 40 },
    { 0, 168, 352, 56, 40 },
    { 0, 224, 352, 56, 40 },
    { 0, 280, 352, 56, 40 },
    { 0, 336, 352, 56, 40 },
    { 0, 392, 352, 56, 40 },
    { 0, 448, 352, 56, 40 },
    { 0, 0, 392, 56, 40 },
    { 0, 56, 392, 56, 40 },
    { 0, 112, 392, 56, 40 },
    { 0, 168, 392, 56, 40 },
    { 0, 224, 392, 56, 40 },
    { 0, 280, 392, 56, 40 },
    { 0, 336, 392, 56, 40 },
    { 0, 392, 392, 56, 40 },
    { 0, 448, 392, 56, 40 },
    { 0, 0, 432, 56, 40 },
    { 0, 56, 432, 56, 40 },
    { 0, 112, 432, 56, 40 },
    { 0, 168, 432, 56, 40 },
    { 0, 224, 432, 56, 40 },
    { 0, 280, 432, 56, 40 },
    { 0, 336, 432, 56, 40 },
    { 0, 392, 432, 56, 40 },
    { 0, 448, 432, 56, 40 },
    { 0, 0, 472, 56, 40 },
    { 0, 56, 472, 56, 40 },
    { 0, 112, 472, 56, 40 },
    { 0, 168, 472, 56, 40 },
    { 0, 224, 472, 56, 40 },
    { 0, 280, 472, 56, 40 },
    { 0, 336, 472, 56, 40 },
    { 0, 392, 472, 56, 40 },
    { 0, 448, 472, 56, 40 },
    { 1, 0, 0, 56, 40 },
    { 1, 56, 0, 56, 40 },
    { 1, 112, 0, 56, 40 },
    { 1, 168, 0, 56, 40 },
    { 1, 224, 0, 56, 40 },
    { 1, 280, 0, 56, 40 },
    { 1, 336, 0, 56, 40 },
    { 1, 392, 0, 56, 40 },
    { 1, 448, 0, 56, 40 },
    { 1, 0, 40, 56, 40 },
    { 1, 56, 40, 56, 40 },
    { 1, 112, 40, 56, 40 },
    { 1, 168, 40, 56, 40 },
    { 1, 224, 40, 56, 40 },
    { 1, 280, 40, 56, 40 },
    { 1, 336, 40, 56, 40 },
    { 1, 392, 40, 56, 40 },
    { 1, 448, 40, 56, 40 },
    { 1, 0, 80, 56, 40 },
    { 1, 56, 80, 56, 40 },
    { 1, 112, 80, 56, 40 },
    { 1, 168, 80, 56, 40 },
    { 1, 224, 80, 56, 40 },
    { 1, 280, 80, 56, 40 },
    { 1, 336, 80, 56, 40 },
    { 1, 392, 80, 56, 40 },
    { 1, 448, 80, 56, 40 },
    { 1, 0, 120, 56, 40 },
    { 1, 56, 120, 56, 40 },
    { 1, 112, 120, 56, 40 },
    { 1, 168, 120, 56, 40 },
    { 1, 224, 120, 56, 40 },
    { 1, 280, 120, 56, 40 },
    { 1, 336, 120, 56, 40 },
    { 1, 392, 120, 56, 40 },
    { 1, 448, 120, 56, 40 },
    { 1, 0, 160, 56, 40 },
    { 1, 56, 160, 56, 40 },
    { 1, 112, 160, 56, 40 },
    { 1, 168, 160, 56, 40 },
    { 1, 224, 160, 56, 40 },
    { 1, 280, 160, 56, 40 },
    { 1, 336, 160, 56, 40 },
    { 1, 392, 160, 56, 40 },
    { 1, 448, 160, 56, 40 },
    { 1, 0, 200, 56, 40 },
    { 1, 56, 200, 56, 40 },
    { 1, 112, 200, 56, 40 },
    { 1, 168, 200, 56, 40 },
    { 1, 224, 200, 56, 40 },
    { 1, 280, 200, 56, 40 },
    { 1, 336, 200, 56, 40 },
    { 1, 392, 200, 56, 40 },
    { 1, 448, 200, 56, 40 },
    { 1, 0, 240, 56, 40 },
    { 1, 56, 240, 56, 40 },
    { 1, 112, 240, 56, 40 },
    { 1, 168, 240, 56, 40 },
    { 1, 224, 240, 56, 40 },
    { 1, 280, 240, 56, 40 },
    { 1, 336, 240, 56, 40 },
    { 1, 392, 240, 56, 40 },
    { 1, 448, 240, 56, 40 },
    { 1, 0, 280, 56, 40 },
    { 1, 56, 280, 56, 40 },
    { 1, 112, 280, 56, 40 },
    { 1, 168, 280, 56, 40 },
    { 1, 224, 280, 56, 40 },
    { 1, 280, 280, 56, 40 },
    { 1, 336, 280, 56, 40 },
    { 1, 392, 280, 56, 40 },
    { 1, 448, 280, 56, 40 },
    { 1, 0, 320, 56, 40 },
    { 1, 56, 320, 56, 40 },
    { 1, 112, 320, 56, 40 },
    { 1, 168, 320, 56, 40 },
    { 1, 224, 320, 56, 40 },
    { 1, 280, 320, 56, 40 },
    { 1, 336, 320, 56, 40 },
    { 1, 392, 320, 56, 40 },
    { 1, 448, 320, 56, 40 },
    { 1, 0, 360, 56, 40 },
    { 1, 56, 360, 56, 40 },
    { 1, 112, 360, 56, 40 },
    { 1, 168, 360, 56, 40 },
    { 1, 224, 360, 56, 40 },
    { 1, 280, 360, 56, 40 },
    { 1, 336, 360, 56, 40 },
    { 1, 392, 360, 56, 40 },
    { 1, 448, 360, 56, 40 },
    { 1, 0, 400, 56, 40 },
    { 1, 56, 400, 56, 40 },
    { 1, 112, 400, 56, 40 },
    { 1, 168, 400, 56, 40 },
    { 1, 224, 400, 56, 40 },
    { 1, 280, 400, 56, 40 },
    { 1, 336, 400, 56, 40 },
    { 1, 392, 400, 56, 40 },
    { 1, 448, 400, 56, 40 },
    { 1, 0, 440, 56, 40 },
    { 1, 56, 440, 56, 40 },
    { 1, 112, 440, 56, 40 },
    { 1, 168, 440, 56, 40 },
    { 1, 224, 440, 56, 40 },
    { 1, 280, 440, 56, 40 },
    { 1, 392, 440, 56, 40 },
    { 1, 448, 440, 56, 40 },
};       /* the entries' pictures */

void draw_collection_category_tabs(MenuState *m);

/* The pictures list's page: sixteen cells (two rows of eight) from entry unk10, each with its picture (a lock until it
   is open), its number and its price, under the list's tabs, scroll bar and blinking cursor.
   File 1 only. */
void draw_collection_sixteen_entry_grid_with_lock_and_price_state(MenuState *m) {
    MenuText icon;
    MenuText frame;
    MenuText number;
    MenuText mark;
    MenuText price;
    u16 i;
    s16 k;
    u16 j;
    s16 *px;
    u16 *flag;
    s16 left;
    s32 div;
    s32 n;
    RecordEntry *e;

    draw_collection_layout_sprites(&gCollectionLayout[6], gCollectionFonts, 3, -1);
    draw_collection_category_tabs(m);
    draw_collection_layout_sprites(&gCollectionLayout[9], gCollectionFonts, 4, -1);
    draw_collection_layout_sprites(&gCollectionLayout[m->unk4 + 0x11], gCollectionFonts, 1, -1);
    draw_collection_layout_sprites(&gCollectionLayout[13], gCollectionFonts, 4, -1);
    if ((s16)D_0055B2F0[m->unk4] > 0) {
        s32 count = (s16)D_0055B2F0[m->unk4];
        s16 n = count;
        s16 rows = n / 8 + !!(n % 8) - 2;

        if (rows < 0) {
            rows = 0;
        }
        draw_collection_segmented_scrollbar(m, 0x25C, 0x8E, 0xC, rows, m->unk10 / 8, 0x60);
    }
    if (D_0055B2F0[m->unk4] > 0 && !(m->unk12 & 1)) {
        MenuText cursor = gCollectionLayout[47];
        s32 at = m->unk6 - m->unk10;

        if (at / 8 != 0) {
            cursor.y += 0x48;
        }
        cursor.x += (s16)(at % 8 * 0x48);
        draw_collection_layout_sprites(&cursor, gCollectionFonts, 1, -1);
    }
    icon = D_0055DC88;
    frame = gCollectionLayout[43];
    number = gCollectionLayout[44];
    mark = gCollectionLayout[45];
    price = gCollectionLayout[46];
    for (i = 0, k = m->unk10; i < 16; i++, k++) {

        if (k >= D_0055B2F0[m->unk4]) {
            break;
        }
        if (i == 8) {
            icon = D_0055DC88;
            icon.y += 0x48;
            frame = gCollectionLayout[43];
            frame.y += 0x48;
            number = gCollectionLayout[44];
            number.y += 0x48;
            mark = gCollectionLayout[45];
            mark.y += 0x48;
            price = gCollectionLayout[46];
            price.y += 0x48;
        }
        /* match: the entry's address in three steps, its byte offset in n (which holds the entry's number further
           down): the offset then gets its register before the list's number and the table's address do. */
        e = gRecordLists[m->unk4];
        n = k * (s32)sizeof(RecordEntry);
        e = (RecordEntry *)((s32)e + n);
        flag = &e->bit;
        if (test_collection_entry_available_bit(e->who, e->bit) || test_collection_entry_purchased_bit(e->who, *flag)) {
            icon.id = *flag;
            draw_collection_layout_sprites(&icon, D_0055D420, 1, -1);
        } else {
            icon.id = 0x48;
            draw_collection_layout_sprites(&icon, gCollectionFonts, 1, -1);
        }
        icon.x += 0x48;
        if (test_collection_entry_purchased_bit(e->who, *flag)) {
            draw_collection_layout_sprites(&mark, gCollectionFonts, 1, -1);
        }
        mark.x += 0x48;
        draw_collection_layout_sprites(&frame, gCollectionFonts, 1, -1);
        frame.x += 0x48;
        n = k + 1;
        if (n >= 999) {
            n = 999;
        }
        div = 100;
        left = number.x;
        for (j = 0; j < 3; j++) {
            number.id = n / div % 10 + 0x24;
            draw_collection_layout_sprites(&number, gCollectionFonts, 1, -1);
            div /= 10;
            number.x += 8;
        }
        number.x = left + 0x48;
        px = &price.x;
        left = *px;
        if (test_collection_entry_available_bit(e->who, *flag) || test_collection_entry_purchased_bit(e->who, *flag)) {
            s32 cost = e->cost;

            price.id = 0x2E;
            draw_collection_layout_sprites(&price, gCollectionFonts, 1, -1);
            *px -= 8;
            do {
                price.id = cost % 10 + 0x24;
                draw_collection_layout_sprites(&price, gCollectionFonts, 1, -1);
                *px -= 8;
                cost /= 10;
            } while (cost > 0);
        }
        *px = left + 0x48;
    }
}

extern u8 D_0055FBA0[2][5][2];     /* dim and lit tabs */

/* The list tabs: all five dim, then the picked list's two pictures lit.
   File 1 only. */
void draw_collection_category_tabs(MenuState *m) {
    s8 i;

    for (i = 4; i >= 0; i--) {
        draw_collection_layout_sprites(&gCollectionLayout[D_0055FBA0[0][i][0]], gCollectionFonts, 1, 0xFF808080);
        draw_collection_layout_sprites(&gCollectionLayout[D_0055FBA0[0][i][1]], gCollectionFonts, 1, 0xFF808080);
    }
    draw_collection_layout_sprites(&gCollectionLayout[D_0055FBA0[1][m->unk4][0]], gCollectionFonts, 1, -1);
    draw_collection_layout_sprites(&gCollectionLayout[D_0055FBA0[1][m->unk4][1]], gCollectionFonts, 1, -1);
}

extern u8 D_0055B0D8[];
extern u8 D_0055B0E8[];
extern u8 D_0055B0F8[];
extern u8 D_0055B108[];
extern u8 D_0055B118[];
extern u8 D_0055B128[];
extern u8 D_00560000[];
extern u8 D_00560AC0[];
extern u8 D_00560AD0[];
extern u8 D_00560AE8[];
extern u8 D_00560B00[];
extern u8 D_00560B18[];
extern u8 D_00560B28[];
extern u8 D_00560B38[];
extern u8 D_00560B48[];
extern u8 D_00560BE8[];
extern u8 D_00560C08[];
extern u8 D_00560C10[];
extern u8 D_00560CC8[];
extern u8 D_00560D08[];
extern u8 D_00563870[];
extern u8 D_005638D8[];
extern u8 D_00563D18[];
extern u8 D_00563D28[];
extern u8 D_00563D88[];
extern u8 D_00563DD8[];
extern u8 D_00563DE8[];
extern u8 D_00563DF8[];
extern u8 D_00563E08[];
extern u8 D_00563E18[];
extern u8 D_00563E28[];
extern u8 D_00563E38[];
extern u8 D_00563E48[];
extern u8 D_00563E58[];
extern u8 D_00563E68[];
extern u8 D_00563E78[];
extern u8 D_00563E88[];
extern u8 D_00570000[];
extern u8 D_00570056[];
extern u8 D_00580000[];
extern u8 D_00590000[];
extern u8 D_00590058[];
extern u8 D_005A0000[];

s16 D_005599E0[8][2] = {
    { 278, 50 },
    { 206, 140 },
    { 236, 180 },
    { 218, 220 },
    { 242, 260 },
    { 266, 300 },
    { 296, 340 },
    { 0, 0 },
};

s16 D_00559A40[8][2] = {
    { 278, 50 },
    { 206, 120 },
    { 236, 160 },
    { 218, 200 },
    { 242, 240 },
    { 266, 280 },
    { 248, 320 },
    { 296, 360 },
};

u32 D_00559D50[8] = {
    0x80000080u, 0x80800000u, 0x80008000u, 0x80008080u, 0x80808000u, 0x80800080u,
    0x00000000u, 0x00000000u,
};

MenuPos D_00559E60[8] = {
    { 218, 50 },
    { 128, 248 },
    { 128, 270 },
    { 130, 414 },
    { 320, 414 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
};

MenuPos D_0055A230[8] = {
    { 266, 50 },
    { 266, 142 },
    { 266, 206 },
    { 212, 270 },
    { 380, 270 },
    { 388, 270 },
    { 290, 414 },
    { 0, 0 },
};

MenuPos D_0055A4A0[4] = {
    { 254, 50 },
    { 276, 142 },
    { 300, 142 },
    { 290, 414 },
};

MenuText D_0055A4B0[8] = {
    { 2, 0, 0, 0, 32, 640, 384 },
    { 3, 0, 0, 0, 32, 144, 56 },
    { 4, 0, 0, 144, 32, 48, 56 },
    { 5, 0, 0, 192, 32, 256, 56 },
    { 4, 0, 1, 448, 32, 48, 56 },
    { 3, 0, 0, 496, 32, 144, 56 },
    { 0, 1, 0, 220, 136, 200, 32 },
    { 20, 0, 0, 236, 144, 16, 16 },
};

MenuText D_0055A510[12] = {
    { 21, 0, 0, 392, 144, 16, 16 },
    { 37, 0, 0, 272, 418, 16, 16 },
    { 23, 0, 0, 96, 196, 16, 16 },
    { 23, 0, 1, 528, 196, 16, 16 },
    { 25, 0, 0, 96, 276, 16, 16 },
    { 25, 0, 1, 528, 276, 16, 16 },
    { 24, 0, 0, 112, 196, 416, 16 },
    { 27, 0, 0, 96, 212, 16, 64 },
    { 28, 0, 0, 528, 212, 16, 64 },
    { 26, 0, 0, 112, 276, 416, 16 },
    { 29, 0, 0, 112, 212, 416, 64 },
    { 0, 0, 0, 0, 0, 0, 0 },
};

MenuPos D_0055A5A0[8] = {
    { 242, 50 },
    { 192, 180 },
    { 192, 220 },
    { 160, 260 },
    { 224, 412 },
    { 384, 412 },
    { 290, 414 },
    { 0, 0 },
};

u32 D_0055A5C0[4] = {
    0x003200E0U, 0x003200DAU, 0x003200C2U, 0x00000000U,
};

char D_005609C8[] = "CHARACTER LOG";

char D_005609E0[32] = "SINGLE PLAY DATA";

char D_00560A00[32] = "NETWORK PLAY DATA";

char D_00560A20[24] = "NETWORK PERSONAL RANK";

char D_00560A38[] = "\201F\203y\201[\203W\221\227\202\350";    /* Next page */

char D_00560A48[] = "\201F\226\337\202\351";    /* Back */

u32 D_00560A50[8] = {
    0x58454681U, 0x00005449U, 0x422D3345U, 0x4D5F6F69U, 0x612E7869U, 0x00007864U, 0x00000000U, 0x00000000U,
};

char *D_0055A5D0[8] = {
    (char *)D_005609C8, (char *)D_005609E0, (char *)D_00560A00, (char *)D_00560A20, (char *)D_00560A38,
    (char *)D_00560A48, (char *)D_00560A50, NULL,
};

MenuText D_0055A660[36] = {
    { 2, 0, 0, 0, 32, 640, 384 },
    { 3, 0, 0, 0, 32, 144, 56 },
    { 4, 0, 0, 144, 32, 48, 56 },
    { 5, 0, 0, 192, 32, 256, 56 },
    { 4, 0, 1, 448, 32, 48, 56 },
    { 3, 0, 0, 496, 32, 144, 56 },
    { 23, 0, 0, 32, 128, 16, 16 },
    { 23, 0, 1, 592, 128, 16, 16 },
    { 25, 0, 0, 32, 384, 16, 16 },
    { 25, 0, 1, 592, 384, 16, 16 },
    { 24, 0, 0, 48, 128, 544, 16 },
    { 27, 0, 0, 32, 144, 16, 240 },
    { 28, 0, 0, 592, 144, 16, 240 },
    { 26, 0, 0, 48, 384, 544, 16 },
    { 29, 0, 0, 48, 144, 544, 240 },
    { 40, 0, 0, 36, 96, 104, 24 },
    { 40, 0, 0, 150, 96, 104, 24 },
    { 40, 0, 0, 264, 96, 104, 24 },
    { 40, 0, 0, 378, 96, 104, 24 },
    { 40, 0, 0, 492, 96, 104, 24 },
    { 0, 1, 0, 37, 97, 100, 20 },
    { 0, 1, 0, 151, 97, 100, 20 },
    { 0, 1, 0, 265, 97, 100, 20 },
    { 0, 1, 0, 379, 97, 100, 20 },
    { 0, 1, 0, 493, 97, 100, 20 },
    { 48, 0, 0, 62, 96, 52, 24 },
    { 46, 0, 0, 149, 96, 96, 24 },
    { 47, 0, 0, 278, 96, 79, 24 },
    { 45, 0, 0, 381, 96, 96, 24 },
    { 49, 0, 0, 486, 96, 123, 24 },
    { 50, 0, 0, 192, 414, 32, 16 },
    { 37, 0, 0, 368, 414, 16, 16 },
    { 41, 0, 0, 584, 136, 16, 16 },
    { 42, 0, 0, 584, 152, 16, 216 },
    { 43, 0, 0, 584, 368, 16, 16 },
    { 44, 0, 0, 588, 153, 8, 16 },
};

char *D_0055B050[8] = {
    (char *)D_00560AC0, (char *)D_00560AD0, (char *)D_00560AE8, (char *)D_00560B00, (char *)D_00560B18,
    (char *)D_00560B28, (char *)D_00560B38, (char *)D_00560B48,
};

char D_00560B50[16] = "\203A\203s\201[\203\213\203V\203t\203g";

char D_00560B60[16] = "\203\212\203\215\201[\203h";

char D_00560B70[16] = "\210\332\223\256/\221I\221\360";

char D_00560B80[16] = "\203I\203v\203V\203\207\203\223";

char D_00560B90[16] = "\221O\225\373\215\\\202\246";

char D_00560BA0[16] = "\203T\201[\203`\215\\\202\246";

char D_00560BB0[16] = "\203}\203b\203v\211\346\226\312";

char D_00560BC0[16] = "\203A\203s\201[\203\213";

char D_00560BD0[16] = "\203X\203e\201[\203^\203X";

char D_00560BE0[16] =
    "TYPE\0\0\0\0"
    "A";

char D_00560BF0[16] = "VIBRATION";

char D_00560C00[16] =
    "ON\0\0\0\0\0\0"
    "OFF";

char D_00560C20[24] = ":DEFAULT SETTING";

char D_00560C38[] = "\203A\203h\203\212\203u";    /* Ad-lib */

char D_00560C48[] = "\214\210\222\350/\215U\214\202";    /* Confirm / attack */

char D_00560C58[] = "\203_\203b\203V\203\205";    /* Dash */

char *D_0055B090[44] = {
    (char *)D_00560B50, (char *)D_00560B60, (char *)D_00560B70, (char *)D_00560B70, (char *)D_00560B80,
    (char *)D_00560B90, (char *)D_00560BA0, (char *)D_00560BB0, (char *)D_00560BC0, (char *)D_00560BD0,
    (char *)D_00560AD0, (char *)D_00560BE0, (char *)D_00560BE8, (char *)D_00560BF0, (char *)D_00560C00,
    (char *)D_00560C08, (char *)D_00560C10, (char *)D_00560C20, (char *)D_00560C38, (char *)D_00560C48,
    (char *)D_00560C58, NULL, (char *)D_00560C58, (char *)D_00560C48, (char *)D_00560C38, NULL, (char *)D_00560C38,
    (char *)D_00560C58, (char *)D_00560C48, NULL, (char *)D_00560C58, (char *)D_00560C38, (char *)D_00560C48, NULL,
    (char *)D_00560C48, (char *)D_00560C58, (char *)D_00560C38, NULL, (char *)D_00560C48, (char *)D_00560C38,
    (char *)D_00560C58, NULL, NULL, NULL,
};

char **D_0055B140[8] = {
    (char **)D_0055B0D8, (char **)D_0055B0E8, (char **)D_0055B0F8, (char **)D_0055B108, (char **)D_0055B118,
    (char **)D_0055B128, NULL, NULL,
};

char D_00560C70[48] = "\203o\201[\202\314\211\272\221\244\202\314\220F\202\252\202\335\202\246\202\310"
    "\202\255\202\310\202\351\227l\202\311";

char D_00560CA0[32] = "\226\276\202\351\202\263\202\360\222\262\220\256\202\265\202\304\202\255\202"
    "\276\202\263\202\242\201B";

char *D_0055B160[12] = {
    (char *)D_00560B00, (char *)D_00560C70, (char *)D_00560CA0, (char *)D_00560C10, (char *)D_00560C20, NULL,
    (char *)D_00560B18, (char *)D_00560C10, (char *)D_00560C20, NULL, NULL, NULL,
};

char D_00560CC0[16] =
    "SOUND\0\0\0"
    "STEREO";

char D_00560CD0[16] = "MONAURAL";

char D_00560CE0[16] = "BGM VOLUME";

char D_00560CF0[16] = "SE  VOLUME";

char D_00560D00[16] =
    "MIN\0\0\0\0\0"
    "MAX";

char *D_0055B190[12] = {
    (char *)D_00560AE8, (char *)D_00560CC0, (char *)D_00560CC8, (char *)D_00560CD0, (char *)D_00560CE0,
    (char *)D_00560CF0, (char *)D_00560D00, (char *)D_00560D08, (char *)D_00560D00, (char *)D_00560D08,
    (char *)D_00560C10, (char *)D_00560C20,
};

char D_00560D10[16] = "SAVE DATA";

char D_00560D20[16] = "LOAD DATA";

char D_00560D30[16] = "AUTO SAVE";

char *D_0055B1C0[8] = {
    (char *)D_00560B28, (char *)D_00560D10, (char *)D_00560D20, (char *)D_00560D30, (char *)D_00560C08,
    (char *)D_00560C00, (char *)D_00560C10, NULL,
};

char D_00560D50[48] = "\202c\202u\202c\201|\202q\202n\202l\202\251\202\347\203Q\201[\203\200\203f\201["
    "\203^\202\360\n";

char D_00560D80[32] = "\223\307\202\335\215\236\202\361\202\305\216g\227p\202\265\202\334\202\267\201B";

char D_00560DA0[48] = "\203n\201[\203h\203f\203B\203X\203N\203h\203\211\203C\203u\202\311\203C\203\223"
    "\203X\203g\201[\203\213\n";

char D_00560DD0[40] = "\202\263\202\352\202\304\202\242\202\351\203Q\201[\203\200\203f\201[\203^\202"
    "\360\216g\227p\202\265\202\334\202\267\201B";

char *D_0055B1F0[2][2] = {
    { (char *)D_00560D50, (char *)D_00560D80 },
    { (char *)D_00560DA0, (char *)D_00560DD0 },
};

u16 D_0055B2F0[8] = {
    62, 31, 59, 16, 4, 0, 0, 0,
};

u32 D_0055B7E0[156] = {
    0x0001FFFFU, 0x00002710U, 0x0000003EU, 0x00000000U, 0x00000000U, 0x0002FFFFU, 0x00002710U, 0x0000003FU,
    0x00000000U, 0x00000001U, 0x0003FFFFU, 0x00002710U, 0x00000040U, 0x00000000U, 0x00000002U, 0x0004FFFFU,
    0x00002710U, 0x00000041U, 0x00000000U, 0x00000003U, 0x0005FFFFU, 0x00002710U, 0x00000042U, 0x00000000U,
    0x00000004U, 0x0006FFFFU, 0x00002710U, 0x00000043U, 0x00000000U, 0x00000005U, 0x0007FFFFU, 0x00002710U,
    0x00000044U, 0x00000000U, 0x00000006U, 0x0008FFFFU, 0x00002710U, 0x00000045U, 0x00000000U, 0x00000007U,
    0x0009FFFFU, 0x00007530U, 0x00000046U, 0x00000000U, 0x00000008U, 0x000AFFFFU, 0x00007530U, 0x00000047U,
    0x00000000U, 0x00000009U, 0x000BFFFFU, 0x00007530U, 0x00000048U, 0x00000000U, 0x0000000AU, 0x004A0000U,
    0x00000FA0U, 0x00000049U, 0x00000000U, 0x0000000BU, 0x004B0000U, 0x00000BB8U, 0x0000004AU, 0x00000000U,
    0x0000000CU, 0x004C0000U, 0x00001388U, 0x0000004BU, 0x00000000U, 0x0000000DU, 0x004D0000U, 0x00001388U,
    0x0000004CU, 0x00000000U, 0x0000000EU, 0x004E0000U, 0x00001F40U, 0x0000004DU, 0x00000000U, 0x0000000FU,
    0x004F0000U, 0x00001388U, 0x0000004EU, 0x00000000U, 0x00000010U, 0x00500000U, 0x00000BB8U, 0x0000004FU,
    0x00000000U, 0x00000011U, 0x00510000U, 0x00000FA0U, 0x00000050U, 0x00000000U, 0x00000012U, 0x00520000U,
    0x00001770U, 0x00000051U, 0x00000000U, 0x00000013U, 0x00530000U, 0x00001388U, 0x00000052U, 0x00000000U,
    0x00000014U, 0x00540000U, 0x00001388U, 0x00000053U, 0x00000000U, 0x00000015U, 0x00550000U, 0x00001388U,
    0x00000054U, 0x00000000U, 0x00000016U, (u32)D_00560000, 0x00000DACU, 0x00000055U, 0x00000000U,
    0x00000017U, (u32)D_00570000, 0x00000BB8U, 0x00000056U, 0x00000000U, 0x00000018U, (u32)D_00580000,
    0x00002710U, 0x00000057U, 0x00000000U, 0x00000019U, (u32)D_00590000, 0x00000BB8U, 0x00000058U,
    0x00000000U, 0x0000001AU, (u32)D_005A0000, 0x00001F40U, 0x00000059U, 0x00000000U, 0x0000001BU,
    0x005B0000U, 0x00001388U, 0x0000005AU, 0x00000000U, 0x0000001CU, 0x005C0000U, 0x00002710U, 0x0000005BU,
    0x00000000U, 0x0000001DU, 0x00B10000U, 0x000186A0U, 0x0000009DU, 0x00000000U, 0x0000001EU, 0x00000000U,
};

RecordEntry D_0055BA50[59] = {
    { -1, 0xFF, 0, 500, { 0x5C, 0, 0, 0, 0, 0, 0, 0 }, 0, { 0, 0 } },
    { 0, 0, 93, 500, { 0x5D, 0, 0, 0, 0, 0, 0, 0 }, 1, { 0, 0 } },
    { 0, 0, 94, 500, { 0x5E, 0, 0, 0, 0, 0, 0, 0 }, 2, { 0, 0 } },
    { 0, 0, 95, 500, { 0x5F, 0, 0, 0, 0, 0, 0, 0 }, 3, { 0, 0 } },
    { 0, 0, 96, 500, { 0x60, 0, 0, 0, 0, 0, 0, 0 }, 4, { 0, 0 } },
    { 0, 0, 97, 500, { 0x61, 0, 0, 0, 0, 0, 0, 0 }, 5, { 0, 0 } },
    { 0, 0, 98, 500, { 0x62, 0, 0, 0, 0, 0, 0, 0 }, 6, { 0, 0 } },
    { 0, 0, 99, 500, { 0x63, 0, 0, 0, 0, 0, 0, 0 }, 7, { 0, 0 } },
    { 0, 0, 100, 500, { 0x64, 0, 0, 0, 0, 0, 0, 0 }, 8, { 0, 0 } },
    { 0, 0, 101, 500, { 0x65, 0, 0, 0, 0, 0, 0, 0 }, 9, { 0, 0 } },
    { 0, 0, 102, 500, { 0x66, 0, 0, 0, 0, 0, 0, 0 }, 10, { 0, 0 } },
    { 0, 0, 103, 500, { 0x67, 0, 0, 0, 0, 0, 0, 0 }, 11, { 0, 0 } },
    { 0, 0, 104, 500, { 0x68, 0, 0, 0, 0, 0, 0, 0 }, 12, { 0, 0 } },
    { 0, 0, 105, 500, { 0x69, 0, 0, 0, 0, 0, 0, 0 }, 13, { 0, 0 } },
    { 0, 0, 106, 500, { 0x6A, 0, 0, 0, 0, 0, 0, 0 }, 14, { 0, 0 } },
    { 0, 0, 107, 500, { 0x6B, 0, 0, 0, 0, 0, 0, 0 }, 15, { 0, 0 } },
    { 0, 0, 108, 500, { 0x6C, 0, 0, 0, 0, 0, 0, 0 }, 16, { 0, 0 } },
    { 0, 0, 109, 500, { 0x6D, 0, 0, 0, 0, 0, 0, 0 }, 17, { 0, 0 } },
    { 0, 0, 110, 500, { 0x6E, 0, 0, 0, 0, 0, 0, 0 }, 18, { 0, 0 } },
    { 0, 0, 111, 500, { 0x6F, 0, 0, 0, 0, 0, 0, 0 }, 19, { 0, 0 } },
    { 0, 0, 112, 500, { 0x70, 0, 0, 0, 0, 0, 0, 0 }, 20, { 0, 0 } },
    { 0, 0, 113, 500, { 0x71, 0, 0, 0, 0, 0, 0, 0 }, 21, { 0, 0 } },
    { 0, 0, 114, 500, { 0x72, 0, 0, 0, 0, 0, 0, 0 }, 22, { 0, 0 } },
    { 0, 0, 115, 500, { 0x73, 0, 0, 0, 0, 0, 0, 0 }, 23, { 0, 0 } },
    { 0, 0, 116, 500, { 0x74, 0, 0, 0, 0, 0, 0, 0 }, 24, { 0, 0 } },
    { 0, 0, 117, 500, { 0x75, 0, 0, 0, 0, 0, 0, 0 }, 25, { 0, 0 } },
    { 0, 0, 118, 500, { 0x76, 0, 0, 0, 0, 0, 0, 0 }, 26, { 0, 0 } },
    { 0, 0, 119, 500, { 0x77, 0, 0, 0, 0, 0, 0, 0 }, 27, { 0, 0 } },
    { 0, 0, 120, 500, { 0x78, 0, 0, 0, 0, 0, 0, 0 }, 28, { 0, 0 } },
    { 0, 0, 121, 500, { 0x79, 0, 0, 0, 0, 0, 0, 0 }, 29, { 0, 0 } },
    { 0, 0, 122, 500, { 0x7A, 0, 0, 0, 0, 0, 0, 0 }, 30, { 0, 0 } },
    { 0, 0, 123, 500, { 0x7B, 0, 0, 0, 0, 0, 0, 0 }, 31, { 0, 0 } },
    { 0, 0, 124, 500, { 0x7C, 0, 0, 0, 0, 0, 0, 0 }, 32, { 0, 0 } },
    { 0, 0, 125, 500, { 0x7D, 0, 0, 0, 0, 0, 0, 0 }, 33, { 0, 0 } },
    { 0, 0, 126, 500, { 0x7E, 0, 0, 0, 0, 0, 0, 0 }, 34, { 0, 0 } },
    { 0, 0, 127, 500, { 0x7F, 0, 0, 0, 0, 0, 0, 0 }, 35, { 0, 0 } },
    { 0, 0, 128, 500, { 0x80, 0, 0, 0, 0, 0, 0, 0 }, 36, { 0, 0 } },
    { 0, 0, 129, 500, { 0x81, 0, 0, 0, 0, 0, 0, 0 }, 37, { 0, 0 } },
    { 0, 0, 130, 500, { 0x82, 0, 0, 0, 0, 0, 0, 0 }, 38, { 0, 0 } },
    { 0, 0, 131, 500, { 0x83, 0, 0, 0, 0, 0, 0, 0 }, 39, { 0, 0 } },
    { 0, 0, 132, 500, { 0x84, 0, 0, 0, 0, 0, 0, 0 }, 40, { 0, 0 } },
    { 0, 0, 133, 500, { 0x85, 0, 0, 0, 0, 0, 0, 0 }, 41, { 0, 0 } },
    { 0, 0, 134, 500, { 0x86, 0, 0, 0, 0, 0, 0, 0 }, 42, { 0, 0 } },
    { 0, 0, 135, 500, { 0x87, 0, 0, 0, 0, 0, 0, 0 }, 43, { 0, 0 } },
    { 0, 0, 136, 500, { 0x88, 0, 0, 0, 0, 0, 0, 0 }, 44, { 0, 0 } },
    { 0, 0, 137, 500, { 0x89, 0, 0, 0, 0, 0, 0, 0 }, 45, { 0, 0 } },
    { 0, 0, 138, 500, { 0x8A, 0, 0, 0, 0, 0, 0, 0 }, 46, { 0, 0 } },
    { 0, 0, 178, 500, { 0xB2, 0, 0, 0, 0, 0, 0, 0 }, 47, { 0, 0 } },
    { 0, 0, 139, 500, { 0x8B, 0, 0, 0, 0, 0, 0, 0 }, 48, { 0, 0 } },
    { 0, 0, 140, 500, { 0x8C, 0, 0, 0, 0, 0, 0, 0 }, 49, { 0, 0 } },
    { 0, 0, 145, 500, { 0x91, 0, 0, 0, 0, 0, 0, 0 }, 50, { 0, 0 } },
    { 0, 0, 146, 500, { 0x92, 0, 0, 0, 0, 0, 0, 0 }, 51, { 0, 0 } },
    { 0, 0, 147, 500, { 0x93, 0, 0, 0, 0, 0, 0, 0 }, 52, { 0, 0 } },
    { 0, 0, 148, 500, { 0x94, 0, 0, 0, 0, 0, 0, 0 }, 53, { 0, 0 } },
    { 0, 0, 149, 500, { 0x95, 0, 0, 0, 0, 0, 0, 0 }, 54, { 0, 0 } },
    { 0, 0, 150, 500, { 0x96, 0, 0, 0, 0, 0, 0, 0 }, 55, { 0, 0 } },
    { 0, 0, 151, 500, { 0x97, 0, 0, 0, 0, 0, 0, 0 }, 56, { 0, 0 } },
    { 0, 0, 152, 500, { 0x98, 0, 0, 0, 0, 0, 0, 0 }, 57, { 0, 0 } },
    { 0, 0, 153, 500, { 0x99, 0, 0, 0, 0, 0, 0, 0 }, 58, { 0, 0 } },
};

u32 D_0055C030[20] = {
    0x00AB0000U, 0x000007D0U, 0x0000009DU, 0x00000000U, 0x00000000U, 0x00AC0000U, 0x00000BB8U, 0x0000009DU,
    0x00000000U, 0x00000000U, 0x00AF0000U, 0x00002710U, 0x0000009DU, 0x00000000U, 0x00000000U, 0x00B00000U,
    0x0000C350U, 0x0000009DU, 0x00000000U, 0x00000000U,
};

u32 D_0055C080[4] = {
    (u32)D_0055B300, (u32)D_0055B7E0, (u32)D_0055BA50, (u32)D_0055BEF0,
};

u32 D_0055C090[4] = {
    (u32)D_0055C030, 0x00000000U, 0x00000000U, 0x00000000U,
};

RecordPages D_0055C0A0[62] = {
    { 1, { { 0, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 1, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 2, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 3, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 4, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 5, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 6, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 7, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 8, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 9, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 10, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 11, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 12, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 13, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 14, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 15, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 16, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 17, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 18, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 19, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 20, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 21, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 22, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 23, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 24, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 25, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 26, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 27, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 28, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 29, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 30, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 31, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 32, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 33, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 34, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 35, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 36, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 37, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 38, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 39, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 40, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 41, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 42, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 43, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 44, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 45, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 46, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 47, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 48, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 49, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 50, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 51, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 52, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 53, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 54, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 55, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 56, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 57, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 58, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 59, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 60, 1 }, { 0, 0 }, { 0, 0 } } },
    { 1, { { 61, 1 }, { 0, 0 }, { 0, 0 } } },
};

RecordPlace D_0055C550[59] = {
    { 0, 1, { 0, 0, 0 } },
    { 1, 2, { 1, 2, 0 } },
    { 1, 2, { 3, 4, 0 } },
    { 1, 2, { 5, 6, 0 } },
    { 1, 2, { 7, 8, 0 } },
    { 1, 2, { 9, 10, 0 } },
    { 1, 2, { 11, 12, 0 } },
    { 1, 2, { 13, 14, 0 } },
    { 1, 2, { 15, 16, 0 } },
    { 1, 1, { 17, 0, 0 } },
    { 1, 1, { 18, 0, 0 } },
    { 2, 1, { 19, 0, 0 } },
    { 2, 1, { 20, 0, 0 } },
    { 2, 1, { 21, 0, 0 } },
    { 2, 1, { 22, 0, 0 } },
    { 2, 1, { 23, 0, 0 } },
    { 2, 1, { 24, 0, 0 } },
    { 2, 1, { 25, 0, 0 } },
    { 2, 1, { 26, 0, 0 } },
    { 2, 1, { 27, 0, 0 } },
    { 2, 1, { 28, 0, 0 } },
    { 2, 1, { 29, 0, 0 } },
    { 2, 1, { 30, 0, 0 } },
    { 2, 1, { 31, 0, 0 } },
    { 3, 1, { 32, 0, 0 } },
    { 3, 1, { 33, 0, 0 } },
    { 3, 1, { 34, 0, 0 } },
    { 3, 1, { 35, 0, 0 } },
    { 3, 1, { 36, 0, 0 } },
    { 3, 1, { 37, 0, 0 } },
    { 3, 1, { 38, 0, 0 } },
    { 3, 1, { 39, 0, 0 } },
    { 3, 1, { 40, 0, 0 } },
    { 3, 1, { 41, 0, 0 } },
    { 3, 1, { 42, 0, 0 } },
    { 3, 1, { 43, 0, 0 } },
    { 4, 1, { 44, 0, 0 } },
    { 4, 1, { 45, 0, 0 } },
    { 4, 1, { 46, 0, 0 } },
    { 4, 1, { 47, 0, 0 } },
    { 4, 1, { 48, 0, 0 } },
    { 4, 1, { 49, 0, 0 } },
    { 4, 1, { 50, 0, 0 } },
    { 4, 1, { 51, 0, 0 } },
    { 4, 1, { 52, 0, 0 } },
    { 4, 1, { 53, 0, 0 } },
    { 4, 1, { 54, 0, 0 } },
    { 5, 1, { 55, 0, 0 } },
    { 5, 1, { 56, 0, 0 } },
    { 5, 1, { 57, 0, 0 } },
    { 5, 1, { 62, 0, 0 } },
    { 5, 1, { 63, 0, 0 } },
    { 5, 1, { 64, 0, 0 } },
    { 5, 1, { 65, 0, 0 } },
    { 5, 1, { 66, 0, 0 } },
    { 5, 1, { 67, 0, 0 } },
    { 5, 1, { 68, 0, 0 } },
    { 5, 1, { 69, 0, 0 } },
    { 6, 1, { 70, 0, 0 } },
};

u32 D_0055C7A0[4] = {
    0x00000003U, 0x00030002U, 0x00000004U, 0x00000000U,
};

u32 D_0055C7B0[4] = {
    0x00000004U, 0x00060005U, 0x00080007U, 0x00000000U,
};

u32 D_0055C7C0[4] = {
    0x00000003U, 0x00160009U, 0x0000000AU, 0x00000000U,
};

u32 D_0055C7D0[4] = {
    0x00000003U, 0x000C000BU, 0x0000000DU, 0x00000000U,
};

u32 D_0055C7E0[4] = {
    0x00000005U, 0x000F000EU, 0x00110010U, 0x00000015U,
};

u32 D_0055C7F0[8] = {
    0x0000000CU, 0x001D001AU, 0x001C0019U, 0x0017001BU, 0x001E0018U, 0x0012001FU, 0x00140013U, 0x00000000U,
};

u32 D_0055C810[4] = {
    0x00000006U, 0x00210020U, 0x00230022U, 0x00250024U,
};

u32 D_0055C820[16] = {
    0x0001001EU, 0x00270026U, 0x00290028U, 0x002B002AU, 0x002D002CU, 0x002F002EU, 0x00310030U, 0x00330032U,
    0x00350034U, 0x00370036U, 0x00390038U, 0x003B003AU, 0x003D003CU, 0x003F003EU, 0x00410040U, 0x00430042U,
};

u32 D_0055C860[16] = {
    0x0001001EU, 0x00450044U, 0x00470046U, 0x00490048U, 0x004B004AU, 0x004D004CU, 0x004F004EU, 0x00510050U,
    0x00530052U, 0x00550054U, (u32)D_00570056, (u32)D_00590058, 0x005B005AU, 0x005D005CU, 0x005F005EU,
    0x00610060U,
};

u32 D_0055C8A0[16] = {
    0x0001001EU, 0x00630062U, 0x00650064U, 0x00670066U, 0x00690068U, 0x006B006AU, 0x006D006CU, 0x006F006EU,
    0x00710070U, 0x00730072U, 0x00750074U, 0x00770076U, 0x00790078U, 0x007B007AU, 0x007D007CU, 0x007F007EU,
};

u32 D_0055C8E0[16] = {
    0x0001001EU, 0x00810080U, 0x00830082U, 0x00850084U, 0x00870086U, 0x00890088U, 0x008B008AU, 0x008D008CU,
    0x008F008EU, 0x00910090U, 0x00930092U, 0x00950094U, 0x00970096U, 0x00990098U, 0x009B009AU, 0x009D009CU,
};

u32 D_0055C920[16] = {
    0x0001001EU, 0x009F009EU, 0x00A100A0U, 0x00A300A2U, 0x00A500A4U, 0x00A700A6U, 0x00A900A8U, 0x00AB00AAU,
    0x00AD00ACU, 0x00AF00AEU, 0x00B100B0U, 0x00B300B2U, 0x00B500B4U, 0x00B700B6U, 0x00B900B8U, 0x00BB00BAU,
};

u32 D_0055C960[16] = {
    0x0001001EU, 0x00BD00BCU, 0x00BF00BEU, 0x00C100C0U, 0x00C300C2U, 0x00C500C4U, 0x00C700C6U, 0x00C900C8U,
    0x00CB00CAU, 0x00CD00CCU, 0x00CF00CEU, 0x00D100D0U, 0x00D300D2U, 0x00D500D4U, 0x00D700D6U, 0x00D900D8U,
};

u32 D_0055C9A0[16] = {
    0x0001001EU, 0x00DB00DAU, 0x00DD00DCU, 0x00DF00DEU, 0x00E100E0U, 0x00E300E2U, 0x00E500E4U, 0x00E700E6U,
    0x00E900E8U, 0x00EB00EAU, 0x00ED00ECU, 0x00EF00EEU, 0x00F100F0U, 0x00F300F2U, 0x00F500F4U, 0x00F700F6U,
};

u32 D_0055C9E0[16] = {
    0x0001001EU, 0x00F900F8U, 0x00FB00FAU, 0x00FD00FCU, 0x00FF00FEU, 0x01010100U, 0x01030102U, 0x01050104U,
    0x01070106U, 0x01090108U, 0x010B010AU, 0x010D010CU, 0x010F010EU, 0x01110110U, 0x01130112U, 0x01150114U,
};

u32 D_0055CA20[4] = {
    0x00020005U, 0x01170116U, 0x01190118U, 0x0000011AU,
};

RecordPics *D_0055CA30[20] = {
    (RecordPics *)0x23a788, (RecordPics *)D_0055C7A0, (RecordPics *)D_0055C7B0, (RecordPics *)D_0055C7C0,
    (RecordPics *)D_0055C7D0, (RecordPics *)D_0055C7E0, (RecordPics *)D_0055C7F0, (RecordPics *)D_0055C810,
    (RecordPics *)D_0055C820, (RecordPics *)D_0055C860, (RecordPics *)D_0055C8A0, (RecordPics *)D_0055C8E0,
    (RecordPics *)D_0055C920, (RecordPics *)D_0055C960, (RecordPics *)D_0055C9A0, (RecordPics *)D_0055C9E0,
    (RecordPics *)D_0055CA20, NULL, NULL, NULL,
};

char *D_0055E580[4] = {
    "\116\117\056\202\117\202\117\202\120",
    "\102\111\117\110\101\132\101\122\104\040\117\125\124\102\122\105\101\113",
    "\203\111\201\133\203\166\203\152\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055E590[3] = {
    "\116\117\056\202\117\202\117\202\120",
    "\203\120\203\162\203\223\201\100\116\105\127\203\122\203\130\203\140\203\205\201\133\203\200",
    NULL,
};

char *D_0055E5A0[3] = {
    "\116\117\056\202\117\202\117\202\121",
    "\203\175\201\133\203\116\201\100\116\105\127\203\122\203\130\203\140\203\205\201\133\203\200",
    NULL,
};

char *D_0055E5B0[3] = {
    "\116\117\056\202\117\202\117\202\122",
    "\203\127\203\200\201\100\116\105\127\203\122\203\130\203\140\203\205\201\133\203\200",
    NULL,
};

char *D_0055E5C0[3] = {
    "\116\117\056\202\117\202\117\202\123",
    "\203\127\203\207\201\133\203\127\201\100\116\105\127\203\122\203\130\203\140\203\205\201\133\203\200",
    NULL,
};

char *D_0055E5D0[3] = {
    "\116\117\056\202\117\202\117\202\124",
    "\203\146\203\162\203\142\203\147\201\100\116\105\127\203\122\203\130\203\140\203\205\201\133\203\200",
    NULL,
};

char *D_0055E5E0[3] = {
    "\116\117\056\202\117\202\117\202\125",
    "\203\101\203\212\203\142\203\124\201\100\116\105\127\203\122\203\130\203\140\203\205\201\133\203\200",
    NULL,
};

char *D_0055E5F0[3] = {
    "\116\117\056\202\117\202\117\202\126",
    "\203\210\201\133\203\122\201\100\116\105\127\203\122\203\130\203\140\203\205\201\133\203\200",
    NULL,
};

char *D_0055E600[3] = {
    "\116\117\056\202\117\202\117\202\127",
    "\203\126\203\223\203\146\203\102\201\100\116\105\127\203\122\203\130\203\140\203\205\201\133\203\200",
    NULL,
};

char *D_0055E610[3] = {
    "\116\117\056\202\117\202\117\202\130",
    "\203\101\203\212\203\142\203\124\201\100\116\105\127\203\122\203\130\203\140\203\205\201\133\203\200",
    NULL,
};

char *D_0055E620[3] = {
    "\116\117\056\202\117\202\120\202\117",
    "\203\210\201\133\203\122\201\100\116\105\127\203\122\203\130\203\140\203\205\201\133\203\200",
    NULL,
};

char *D_0055E630[3] = {
    "\116\117\056\202\117\202\120\202\120",
    "\203\126\203\223\203\146\203\102\201\100\116\105\127\203\122\203\130\203\140\203\205\201\133\203\200",
    NULL,
};

char *D_0055E640[3] = {
    "\116\117\056\202\117\202\117\202\120",
    "\203\114\203\203\203\211\203\116\203\136\201\133\201\100\202\142\202\146\211\346\221\234",
    NULL,
};

char *D_0055E650[3] = {
    "\116\117\056\202\117\202\117\202\121",
    "\203\114\203\203\203\211\203\116\203\136\201\133\201\100\203\103\203\211\203\130\203\147",
    NULL,
};

char *D_0055E660[3] = {
    "\116\117\056\202\117\202\117\202\122",
    "\203\114\203\203\203\211\203\116\203\136\201\133\201\100\202\142\202\146\211\346\221\234",
    NULL,
};

char *D_0055E670[3] = {
    "\116\117\056\202\117\202\117\202\123",
    "\203\114\203\203\203\211\203\116\203\136\201\133\201\100\202\142\202\146\211\346\221\234",
    NULL,
};

char *D_0055E680[3] = {
    "\116\117\056\202\117\202\117\202\124",
    "\203\114\203\203\203\211\203\116\203\136\201\133\201\100\203\103\203\211\203\130\203\147",
    NULL,
};

char *D_0055E690[3] = {
    "\116\117\056\202\117\202\117\202\125",
    "\203\114\203\203\203\211\203\116\203\136\201\133\201\100\202\142\202\146\211\346\221\234",
    NULL,
};

char *D_0055E6A0[3] = {
    "\116\117\056\202\117\202\117\202\126",
    "\203\114\203\203\203\211\203\116\203\136\201\133\201\100\202\142\202\146\211\346\221\234",
    NULL,
};

char *D_0055E6B0[3] = {
    "\116\117\056\202\117\202\117\202\127",
    "\203\114\203\203\203\211\203\116\203\136\201\133\201\100\203\103\203\211\203\130\203\147",
    NULL,
};

char *D_0055E6C0[3] = {
    "\116\117\056\202\117\202\117\202\130",
    "\203\114\203\203\203\211\203\116\203\136\201\133\201\100\202\142\202\146\211\346\221\234",
    NULL,
};

char *D_0055E6D0[3] = {
    "\116\117\056\202\117\202\120\202\117",
    "\203\114\203\203\203\211\203\116\203\136\201\133\201\100\202\142\202\146\211\346\221\234",
    NULL,
};

char *D_0055E6E0[3] = {
    "\116\117\056\202\117\202\120\202\120",
    "\203\114\203\203\203\211\203\116\203\136\201\133\201\100\203\103\203\211\203\130\203\147",
    NULL,
};

char *D_0055E6F0[3] = {
    "\116\117\056\202\117\202\120\202\121",
    "\203\114\203\203\203\211\203\116\203\136\201\133\201\100\202\142\202\146\211\346\221\234",
    NULL,
};

char *D_0055E700[3] = {
    "\116\117\056\202\117\202\120\202\122",
    "\203\114\203\203\203\211\203\116\203\136\201\133\201\100\202\142\202\146\211\346\221\234",
    NULL,
};

char *D_0055E710[3] = {
    "\116\117\056\202\117\202\120\202\123",
    "\203\114\203\203\203\211\203\116\203\136\201\133\201\100\203\103\203\211\203\130\203\147",
    NULL,
};

char *D_0055E720[3] = {
    "\116\117\056\202\117\202\120\202\124",
    "\203\114\203\203\203\211\203\116\203\136\201\133\201\100\202\142\202\146\211\346\221\234",
    NULL,
};

char *D_0055E730[3] = {
    "\116\117\056\202\117\202\120\202\125",
    "\203\114\203\203\203\211\203\116\203\136\201\133\201\100\202\142\202\146\211\346\221\234",
    NULL,
};

char *D_0055E740[3] = {
    "\116\117\056\202\117\202\120\202\126",
    "\203\114\203\203\203\211\203\116\203\136\201\133\201\100\203\103\203\211\203\130\203\147",
    NULL,
};

char *D_0055E750[3] = {
    "\116\117\056\202\117\202\120\202\127",
    "\203\114\203\203\203\211\203\116\203\136\201\133\201\100\202\142\202\146\211\346\221\234",
    NULL,
};

char *D_0055E760[3] = {
    "\116\117\056\202\117\202\120\202\130",
    "\203\114\203\203\203\211\203\116\203\136\201\133\201\100\202\142\202\146\211\346\221\234",
    NULL,
};

char *D_0055E770[3] = {
    "\116\117\056\202\117\202\121\202\117",
    "\203\114\203\203\203\211\203\116\203\136\201\133\201\100\203\103\203\211\203\130\203\147",
    NULL,
};

char *D_0055E780[3] = {
    "\116\117\056\202\117\202\121\202\120",
    "\203\114\203\203\203\211\203\116\203\136\201\133\201\100\202\142\202\146\211\346\221\234",
    NULL,
};

char *D_0055E790[3] = {
    "\116\117\056\202\117\202\121\202\121",
    "\203\114\203\203\203\211\203\116\203\136\201\133\201\100\202\142\202\146\211\346\221\234",
    NULL,
};

char *D_0055E7A0[3] = {
    "\116\117\056\202\117\202\121\202\122",
    "\203\114\203\203\203\211\203\116\203\136\201\133\201\100\203\103\203\211\203\130\203\147",
    NULL,
};

char *D_0055E7B0[3] = {
    "\116\117\056\202\117\202\121\202\123",
    "\203\114\203\203\203\211\203\116\203\136\201\133\201\100\202\142\202\146\211\346\221\234",
    NULL,
};

char *D_0055E7C0[3] = {
    "\116\117\056\202\117\202\121\202\124",
    "\203\114\203\203\203\211\203\116\203\136\201\133\201\100\202\142\202\146\211\346\221\234",
    NULL,
};

char *D_0055E7D0[3] = {
    "\116\117\056\202\117\202\121\202\125",
    "\203\114\203\203\203\211\203\116\203\136\201\133\201\100\217\211\212\372\203\146\203\125\203\103\203\223\211\346",
    NULL,
};

char *D_0055E7E0[3] = {
    "\116\117\056\202\117\202\121\202\126",
    "\203\114\203\203\203\211\203\116\203\136\201\133\201\100\217\211\212\372\203\146\203\125\203\103\203\223\211\346",
    NULL,
};

char *D_0055E7F0[3] = {
    "\116\117\056\202\117\202\121\202\127",
    "\203\116\203\212\201\133\203\140\203\203\201\133\201\100\202\142\202\146\211\346\221\234",
    NULL,
};

char *D_0055E800[3] = {
    "\116\117\056\202\117\202\121\202\130",
    "\203\116\203\212\201\133\203\140\203\203\201\133\201\100\202\142\202\146\211\346\221\234",
    NULL,
};

char *D_0055E810[3] = {
    "\116\117\056\202\117\202\122\202\117",
    "\203\116\203\212\201\133\203\140\203\203\201\133\201\100\202\142\202\146\211\346\221\234",
    NULL,
};

char *D_0055E820[3] = {
    "\116\117\056\202\117\202\122\202\120",
    "\203\116\203\212\201\133\203\140\203\203\201\133\201\100\202\142\202\146\211\346\221\234",
    NULL,
};

char *D_0055E830[3] = {
    "\116\117\056\202\117\202\122\202\121",
    "\203\116\203\212\201\133\203\140\203\203\201\133\201\100\202\142\202\146\211\346\221\234",
    NULL,
};

char *D_0055E840[3] = {
    "\116\117\056\202\117\202\122\202\122",
    "\203\116\203\212\201\133\203\140\203\203\201\133\201\100\202\142\202\146\211\346\221\234",
    NULL,
};

char *D_0055E850[3] = {
    "\116\117\056\202\117\202\122\202\123",
    "\203\116\203\212\201\133\203\140\203\203\201\133\201\100\202\142\202\146\211\346\221\234",
    NULL,
};

char *D_0055E860[3] = {
    "\116\117\056\202\117\202\122\202\124",
    "\203\116\203\212\201\133\203\140\203\203\201\133\201\100\202\142\202\146\211\346\221\234",
    NULL,
};

char *D_0055E870[3] = {
    "\116\117\056\202\117\202\122\202\125",
    "\203\116\203\212\201\133\203\140\203\203\201\133\201\100\202\142\202\146\211\346\221\234",
    NULL,
};

char *D_0055E880[3] = {
    "\116\117\056\202\117\202\122\202\126",
    "\203\116\203\212\201\133\203\140\203\203\201\133\201\100\202\142\202\146\211\346\221\234",
    NULL,
};

char *D_0055E890[3] = {
    "\116\117\056\202\117\202\122\202\127",
    "\203\116\203\212\201\133\203\140\203\203\201\133\201\100\217\211\212\372\203\146\203\125\203\103\203\223\211\346",
    NULL,
};

char *D_0055E8A0[3] = {
    "\116\117\056\202\117\202\122\202\130",
    "\203\116\203\212\201\133\203\140\203\203\201\133\201\100\217\211\212\372\203\146\203\125\203\103\203\223\211\346",
    NULL,
};

char *D_0055E8B0[3] = {
    "\116\117\056\202\117\202\123\202\117",
    "\203\116\203\212\201\133\203\140\203\203\201\133\201\100\217\211\212\372\203\146\203\125\203\103\203\223\211\346",
    NULL,
};

char *D_0055E8C0[3] = {
    "\116\117\056\202\117\202\123\202\120",
    "\203\116\203\212\201\133\203\140\203\203\201\133\201\100\217\211\212\372\203\146\203\125\203\103\203\223\211\346",
    NULL,
};

char *D_0055E8D0[3] = {
    "\116\117\056\202\117\202\123\202\121",
    "\203\116\203\212\201\133\203\140\203\203\201\133\201\100\217\211\212\372\203\146\203\125\203\103\203\223\211\346",
    NULL,
};

char *D_0055E8E0[3] = {
    "\116\117\056\202\117\202\123\202\122",
    "\201\165\224\255\220\266\201\166\201\100\203\103\203\201\201\133\203\127\201\105\220\335\222\350\211\346\221\234",
    NULL,
};

char *D_0055E8F0[3] = {
    "\116\117\056\202\117\202\123\202\123",
    "\201\165\224\255\220\266\201\166\201\100\203\103\203\201\201\133\203\127\201\105\220\335\222\350\211\346\221\234",
    NULL,
};

char *D_0055E900[3] = {
    "\116\117\056\202\117\202\123\202\124",
    "\201\165\224\255\220\266\201\166\201\100\203\103\203\201\201\133\203\127\201\105\220\335\222\350\211\346\221\234",
    NULL,
};

char *D_0055E910[3] = {
    "\116\117\056\202\117\202\123\202\125",
    "\201\165\224\255\220\266\201\166\201\100\203\103\203\201\201\133\203\127\201\105\220\335\222\350\211\346\221\234",
    NULL,
};

char *D_0055E920[3] = {
    "\116\117\056\202\117\202\123\202\126",
    "\201\165\227\353\211\272\201\166\201\100\203\103\203\201\201\133\203\127\201\105\220\335\222\350\211\346\221\234",
    NULL,
};

char *D_0055E930[3] = {
    "\116\117\056\202\117\202\123\202\127",
    "\201\165\227\353\211\272\201\166\201\100\203\103\203\201\201\133\203\127\201\105\220\335\222\350\211\346\221\234",
    NULL,
};

char *D_0055E940[3] = {
    "\116\117\056\202\117\202\123\202\130",
    "\201\165\227\353\211\272\201\166\201\100\203\103\203\201\201\133\203\127\201\105\220\335\222\350\211\346\221\234",
    NULL,
};

char *D_0055E950[3] = {
    "\116\117\056\202\117\202\124\202\117",
    "\201\165\227\353\211\272\201\166\201\100\203\103\203\201\201\133\203\127\201\105\220\335\222\350\211\346\221\234",
    NULL,
};

char *D_0055E960[3] = {
    "\116\117\056\202\117\202\124\202\120",
    "\201\165\221\203\214\101\201\166\201\100\203\103\203\201\201\133\203\127\201\105\220\335\222\350\211\346\221\234",
    NULL,
};

char *D_0055E970[3] = {
    "\116\117\056\202\117\202\124\202\121",
    "\201\165\221\203\214\101\201\166\201\100\203\103\203\201\201\133\203\127\201\105\220\335\222\350\211\346\221\234",
    NULL,
};

char *D_0055E980[3] = {
    "\116\117\056\202\117\202\124\202\122",
    "\201\165\221\203\214\101\201\166\201\100\203\103\203\201\201\133\203\127\201\105\220\335\222\350\211\346\221\234",
    NULL,
};

char *D_0055E990[3] = {
    "\116\117\056\202\117\202\124\202\123",
    "\201\165\221\203\214\101\201\166\201\100\203\103\203\201\201\133\203\127\201\105\220\335\222\350\211\346\221\234",
    NULL,
};

char *D_0055E9A0[3] = {
    "\116\117\056\202\117\202\124\202\124",
    "\201\165\215\226\211\212\201\166\201\100\203\103\203\201\201\133\203\127\201\105\220\335\222\350\211\346\221\234",
    NULL,
};

char *D_0055E9B0[3] = {
    "\116\117\056\202\117\202\124\202\125",
    "\201\165\215\226\211\212\201\166\201\100\203\103\203\201\201\133\203\127\201\105\220\335\222\350\211\346\221\234",
    NULL,
};

char *D_0055E9C0[3] = {
    "\116\117\056\202\117\202\124\202\126",
    "\201\165\215\226\211\212\201\166\201\100\203\103\203\201\201\133\203\127\201\105\220\335\222\350\211\346\221\234",
    NULL,
};

char *D_0055E9D0[3] = {
    "\116\117\056\202\117\202\124\202\127",
    "\201\165\215\226\211\212\201\166\201\100\203\103\203\201\201\133\203\127\201\105\220\335\222\350\211\346\221\234",
    NULL,
};

char *D_0055E9E0[3] = {
    "\116\117\056\202\117\202\124\202\130",
    "\201\165\214\210\210\323\201\166\201\100\203\103\203\201\201\133\203\127\201\105\220\335\222\350\211\346\221\234",
    NULL,
};

char *D_0055E9F0[3] = {
    "\116\117\056\202\117\202\125\202\117",
    "\201\165\214\210\210\323\201\166\201\100\203\103\203\201\201\133\203\127\201\105\220\335\222\350\211\346\221\234",
    NULL,
};

char *D_0055EA00[3] = {
    "\116\117\056\202\117\202\125\202\120",
    "\201\165\214\210\210\323\201\166\201\100\203\103\203\201\201\133\203\127\201\105\220\335\222\350\211\346\221\234",
    NULL,
};

char *D_0055EA10[3] = {
    "\116\117\056\202\117\202\125\202\121",
    "\201\165\214\210\210\323\201\166\201\100\203\103\203\201\201\133\203\127\201\105\220\335\222\350\211\346\221\234",
    NULL,
};

char *D_0055EA20[3] = {
    "\116\117\056\202\117\202\120\202\121",
    "\201\165\224\255\220\266\201\166\223\157\217\352\202\314\202\155\202\157\202\142",
    NULL,
};

char *D_0055EA30[3] = {
    "\116\117\056\202\117\202\120\202\122",
    "\201\165\224\255\220\266\201\166\223\157\217\352\202\314\202\155\202\157\202\142",
    NULL,
};

char *D_0055EA40[3] = {
    "\116\117\056\202\117\202\120\202\123",
    "\201\165\224\255\220\266\201\166\223\157\217\352\202\314\202\155\202\157\202\142",
    NULL,
};

char *D_0055EA50[3] = {
    "\116\117\056\202\117\202\120\202\124",
    "\201\165\224\255\220\266\201\166\223\157\217\352\202\314\202\155\202\157\202\142",
    NULL,
};

char *D_0055EA60[3] = {
    "\116\117\056\202\117\202\120\202\125",
    "\201\165\224\255\220\266\201\166\223\157\217\352\202\314\202\155\202\157\202\142",
    NULL,
};

char *D_0055EA70[3] = {
    "\116\117\056\202\117\202\120\202\126",
    "\201\165\227\353\211\272\201\166\223\157\217\352\202\314\202\155\202\157\202\142",
    NULL,
};

char *D_0055EA80[3] = {
    "\116\117\056\202\117\202\120\202\127",
    "\201\165\227\353\211\272\201\166\223\157\217\352\202\314\202\155\202\157\202\142",
    NULL,
};

char *D_0055EA90[3] = {
    "\116\117\056\202\117\202\120\202\130",
    "\201\165\221\203\214\101\201\166\223\157\217\352\202\314\202\155\202\157\202\142",
    NULL,
};

char *D_0055EAA0[3] = {
    "\116\117\056\202\117\202\121\202\117",
    "\201\165\221\203\214\101\201\166\223\157\217\352\202\314\202\155\202\157\202\142",
    NULL,
};

char *D_0055EAB0[3] = {
    "\116\117\056\202\117\202\121\202\120",
    "\201\165\221\203\214\101\201\166\223\157\217\352\202\314\202\155\202\157\202\142",
    NULL,
};

char *D_0055EAC0[3] = {
    "\116\117\056\202\117\202\121\202\121",
    "\201\165\215\226\211\212\201\166\223\157\217\352\202\314\202\155\202\157\202\142",
    NULL,
};

char *D_0055EAD0[3] = {
    "\116\117\056\202\117\202\121\202\122",
    "\201\165\215\226\211\212\201\166\223\157\217\352\202\314\202\155\202\157\202\142",
    NULL,
};

char *D_0055EAE0[3] = {
    "\116\117\056\202\117\202\121\202\123",
    "\201\165\215\226\211\212\201\166\223\157\217\352\202\314\202\155\202\157\202\142",
    NULL,
};

char *D_0055EAF0[3] = {
    "\116\117\056\202\117\202\121\202\124",
    "\201\165\214\210\210\323\201\166\223\157\217\352\202\314\202\155\202\157\202\142",
    NULL,
};

char *D_0055EB00[3] = {
    "\116\117\056\202\117\202\121\202\125",
    "\201\165\214\210\210\323\201\166\223\157\217\352\202\314\202\155\202\157\202\142",
    NULL,
};

char *D_0055EB10[3] = {
    "\116\117\056\202\117\202\121\202\126",
    "\201\165\214\210\210\323\201\166\223\157\217\352\202\314\202\155\202\157\202\142",
    NULL,
};

char *D_0055EB20[3] = {
    "\116\117\056\202\117\202\121\202\127",
    "\201\165\214\210\210\323\201\166\223\157\217\352\202\314\202\155\202\157\202\142",
    NULL,
};

char *D_0055EB30[3] = {
    "\116\117\056\202\117\202\121\202\130",
    "\201\165\214\210\210\323\201\166\223\157\217\352\202\314\202\155\202\157\202\142",
    NULL,
};

char *D_0055EB40[3] = {
    "\116\117\056\202\117\202\122\202\117",
    "\203\211\203\116\201\133\203\223\203\126\203\145\203\102\202\314\216\163\226\257",
    NULL,
};

char *D_0055EB50[4] = {
    "\116\117\056\202\117\202\117\202\121",
    "\201\165\224\255\220\266\201\166\201\100\203\120\203\162\203\223",
    "\203\111\201\133\203\166\203\152\203\223\203\117\201\105\203\107\203\223\203\146\203\102\203\223"
    "\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055EB60[4] = {
    "\116\117\056\202\117\202\117\202\122",
    "\201\165\224\255\220\266\201\166\201\100\203\175\201\133\203\116",
    "\203\111\201\133\203\166\203\152\203\223\203\117\201\105\203\107\203\223\203\146\203\102\203\223"
    "\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055EB70[4] = {
    "\116\117\056\202\117\202\117\202\123",
    "\201\165\224\255\220\266\201\166\201\100\203\127\203\200",
    "\203\111\201\133\203\166\203\152\203\223\203\117\201\105\203\107\203\223\203\146\203\102\203\223"
    "\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055EB80[4] = {
    "\116\117\056\202\117\202\117\202\124",
    "\201\165\224\255\220\266\201\166\201\100\203\127\203\207\201\133\203\127",
    "\203\111\201\133\203\166\203\152\203\223\203\117\201\105\203\107\203\223\203\146\203\102\203\223"
    "\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055EB90[4] = {
    "\116\117\056\202\117\202\117\202\125",
    "\201\165\224\255\220\266\201\166\201\100\203\146\203\162\203\142\203\147",
    "\203\111\201\133\203\166\203\152\203\223\203\117\201\105\203\107\203\223\203\146\203\102\203\223"
    "\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055EBA0[4] = {
    "\116\117\056\202\117\202\117\202\126",
    "\201\165\224\255\220\266\201\166\201\100\203\101\203\212\203\142\203\124",
    "\203\111\201\133\203\166\203\152\203\223\203\117\201\105\203\107\203\223\203\146\203\102\203\223"
    "\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055EBB0[4] = {
    "\116\117\056\202\117\202\117\202\127",
    "\201\165\224\255\220\266\201\166\201\100\203\210\201\133\203\122",
    "\203\111\201\133\203\166\203\152\203\223\203\117\201\105\203\107\203\223\203\146\203\102\203\223"
    "\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055EBC0[4] = {
    "\116\117\056\202\117\202\117\202\130",
    "\201\165\224\255\220\266\201\166\201\100\203\126\203\223\203\146\203\102",
    "\203\111\201\133\203\166\203\152\203\223\203\117\201\105\203\107\203\223\203\146\203\102\203\223"
    "\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055EBD0[3] = {
    "\116\117\056\202\117\202\120\202\117",
    "\201\165\224\255\220\266\201\166\201\100\203\126\201\133\203\223\202\117\202\120\201\100\203\200"
    "\201\133\203\162\201\133",
    NULL,
};

char *D_0055EBE0[3] = {
    "\116\117\056\202\117\202\120\202\120",
    "\201\165\224\255\220\266\201\166\201\100\203\126\201\133\203\223\202\117\202\121\201\100\203\200"
    "\201\133\203\162\201\133",
    NULL,
};

char *D_0055EBF0[3] = {
    "\116\117\056\202\117\202\120\202\121",
    "\201\165\227\353\211\272\201\166\201\100\203\111\201\133\203\166\203\152\203\223\203\117\203\200"
    "\201\133\203\162\201\133",
    NULL,
};

char *D_0055EC00[3] = {
    "\116\117\056\202\117\202\120\202\122",
    "\201\165\227\353\211\272\201\166\201\100\203\126\201\133\203\223\202\117\202\120\201\100\203\200"
    "\201\133\203\162\201\133",
    NULL,
};

char *D_0055EC10[3] = {
    "\116\117\056\202\117\202\120\202\123",
    "\201\165\227\353\211\272\201\166\201\100\203\126\201\133\203\223\202\117\202\121\201\100\203\200"
    "\201\133\203\162\201\133",
    NULL,
};

char *D_0055EC20[3] = {
    "\116\117\056\202\117\202\120\202\124",
    "\201\165\227\353\211\272\201\166\201\100\203\126\201\133\203\223\202\117\202\122\201\100\203\200"
    "\201\133\203\162\201\133",
    NULL,
};

char *D_0055EC30[3] = {
    "\116\117\056\202\117\202\120\202\125",
    "\201\165\227\353\211\272\201\166\201\100\203\126\201\133\203\223\202\117\202\123\201\100\203\200"
    "\201\133\203\162\201\133",
    NULL,
};

char *D_0055EC40[4] = {
    "\116\117\056\202\117\202\120\202\126",
    "\201\165\227\353\211\272\201\166\201\100\203\120\203\162\203\223\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055EC50[4] = {
    "\116\117\056\202\117\202\120\202\127",
    "\201\165\227\353\211\272\201\166\201\100\203\175\201\133\203\116\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055EC60[4] = {
    "\116\117\056\202\117\202\120\202\130",
    "\201\165\227\353\211\272\201\166\201\100\203\127\203\200\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055EC70[4] = {
    "\116\117\056\202\117\202\121\202\117",
    "\201\165\227\353\211\272\201\166\201\100\203\127\203\207\201\133\203\127\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055EC80[4] = {
    "\116\117\056\202\117\202\121\202\120",
    "\201\165\227\353\211\272\201\166\201\100\203\146\203\162\203\142\203\147\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055EC90[4] = {
    "\116\117\056\202\117\202\121\202\121",
    "\201\165\227\353\211\272\201\166\201\100\203\101\203\212\203\142\203\124\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055ECA0[4] = {
    "\116\117\056\202\117\202\121\202\122",
    "\201\165\227\353\211\272\201\166\201\100\203\210\201\133\203\122\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055ECB0[4] = {
    "\116\117\056\202\117\202\121\202\123",
    "\201\165\227\353\211\272\201\166\201\100\203\126\203\223\203\146\203\102\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055ECC0[3] = {
    "\116\117\056\202\117\202\121\202\124",
    "\201\165\221\203\214\101\201\166\201\100\203\111\201\133\203\166\203\152\203\223\203\117\203\200"
    "\201\133\203\162\201\133",
    NULL,
};

char *D_0055ECD0[3] = {
    "\116\117\056\202\117\202\121\202\125",
    "\201\165\221\203\214\101\201\166\201\100\203\126\201\133\203\223\202\117\202\120\201\100\203\200"
    "\201\133\203\162\201\133",
    NULL,
};

char *D_0055ECE0[3] = {
    "\116\117\056\202\117\202\121\202\126",
    "\201\165\221\203\214\101\201\166\201\100\203\126\201\133\203\223\202\117\202\121\201\100\203\200"
    "\201\133\203\162\201\133",
    NULL,
};

char *D_0055ECF0[3] = {
    "\116\117\056\202\117\202\121\202\127",
    "\201\165\221\203\214\101\201\166\201\100\203\126\201\133\203\223\202\117\202\122\201\100\203\200"
    "\201\133\203\162\201\133",
    NULL,
};

char *D_0055ED00[4] = {
    "\116\117\056\202\117\202\121\202\130",
    "\201\165\221\203\214\101\201\166\201\100\203\120\203\162\203\223\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055ED10[4] = {
    "\116\117\056\202\117\202\122\202\117",
    "\201\165\221\203\214\101\201\166\201\100\203\175\201\133\203\116\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055ED20[4] = {
    "\116\117\056\202\117\202\122\202\120",
    "\201\165\221\203\214\101\201\166\201\100\203\127\203\200\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055ED30[4] = {
    "\116\117\056\202\117\202\122\202\121",
    "\201\165\221\203\214\101\201\166\201\100\203\127\203\207\201\133\203\127\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055ED40[4] = {
    "\116\117\056\202\117\202\122\202\122",
    "\201\165\221\203\214\101\201\166\201\100\203\146\203\162\203\142\203\147\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055ED50[4] = {
    "\116\117\056\202\117\202\122\202\123",
    "\201\165\221\203\214\101\201\166\201\100\203\101\203\212\203\142\203\124\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055ED60[4] = {
    "\116\117\056\202\117\202\122\202\124",
    "\201\165\221\203\214\101\201\166\201\100\203\210\201\133\203\122\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055ED70[4] = {
    "\116\117\056\202\117\202\122\202\125",
    "\201\165\221\203\214\101\201\166\201\100\203\126\203\223\203\146\203\102\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055ED80[3] = {
    "\116\117\056\202\117\202\122\202\126",
    "\201\165\215\226\211\212\201\166\201\100\203\126\201\133\203\223\202\117\202\120\201\100\203\200"
    "\201\133\203\162\201\133",
    NULL,
};

char *D_0055ED90[3] = {
    "\116\117\056\202\117\202\122\202\127",
    "\201\165\215\226\211\212\201\166\201\100\203\126\201\133\203\223\202\117\202\121\201\100\203\200"
    "\201\133\203\162\201\133",
    NULL,
};

char *D_0055EDA0[3] = {
    "\116\117\056\202\117\202\122\202\130",
    "\201\165\215\226\211\212\201\166\201\100\203\126\201\133\203\223\202\117\202\122\201\100\203\200"
    "\201\133\203\162\201\133",
    NULL,
};

char *D_0055EDB0[4] = {
    "\116\117\056\202\117\202\123\202\117",
    "\201\165\215\226\211\212\201\166\201\100\203\120\203\162\203\223\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055EDC0[4] = {
    "\116\117\056\202\117\202\123\202\120",
    "\201\165\215\226\211\212\201\166\201\100\203\175\201\133\203\116\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055EDD0[4] = {
    "\116\117\056\202\117\202\123\202\121",
    "\201\165\215\226\211\212\201\166\201\100\203\127\203\200\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055EDE0[4] = {
    "\116\117\056\202\117\202\123\202\122",
    "\201\165\215\226\211\212\201\166\201\100\203\127\203\207\201\133\203\127\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055EDF0[4] = {
    "\116\117\056\202\117\202\123\202\123",
    "\201\165\215\226\211\212\201\166\201\100\203\146\203\162\203\142\203\147\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055EE00[4] = {
    "\116\117\056\202\117\202\123\202\124",
    "\201\165\215\226\211\212\201\166\201\100\203\101\203\212\203\142\203\124\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055EE10[4] = {
    "\116\117\056\202\117\202\123\202\125",
    "\201\165\215\226\211\212\201\166\201\100\203\210\201\133\203\122\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055EE20[4] = {
    "\116\117\056\202\117\202\123\202\126",
    "\201\165\215\226\211\212\201\166\201\100\203\126\203\223\203\146\203\102\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055EE30[3] = {
    "\116\117\056\202\117\202\123\202\130",
    "\201\165\214\210\210\323\201\166\201\100\203\126\201\133\203\223\202\117\202\121\201\100\203\200"
    "\201\133\203\162\201\133",
    NULL,
};

char *D_0055EE40[3] = {
    "\116\117\056\202\117\202\124\202\117",
    "\201\165\214\210\210\323\201\166\201\100\203\126\201\133\203\223\202\117\202\122\201\100\203\200"
    "\201\133\203\162\201\133",
    NULL,
};

char *D_0055EE50[3] = {
    "\116\117\056\202\117\202\124\202\120",
    "\201\165\214\210\210\323\201\166\201\100\203\107\203\223\203\146\203\102\203\223\203\117\203\200"
    "\201\133\203\162\201\133",
    NULL,
};

char *D_0055EE60[3] = {
    "\116\117\056\202\117\202\124\202\121",
    "\201\165\214\210\210\323\201\166\201\100\203\107\203\223\203\146\203\102\203\223\203\117\203\200"
    "\201\133\203\162\201\133",
    NULL,
};

char *D_0055EE70[3] = {
    "\116\117\056\202\117\202\124\202\122",
    "\201\165\214\210\210\323\201\166\201\100\203\107\203\223\203\146\203\102\203\223\203\117\203\200"
    "\201\133\203\162\201\133",
    NULL,
};

char *D_0055EE80[3] = {
    "\116\117\056\202\117\202\124\202\123",
    "\201\165\214\210\210\323\201\166\201\100\203\107\203\223\203\146\203\102\203\223\203\117\203\200"
    "\201\133\203\162\201\133",
    NULL,
};

char *D_0055EE90[4] = {
    "\116\117\056\202\117\202\124\202\120",
    "\201\165\214\210\210\323\201\166\201\100\203\120\203\162\203\223\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055EEA0[4] = {
    "\116\117\056\202\117\202\124\202\121",
    "\201\165\214\210\210\323\201\166\201\100\203\175\201\133\203\116\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055EEB0[4] = {
    "\116\117\056\202\117\202\124\202\122",
    "\201\165\214\210\210\323\201\166\201\100\203\127\203\200\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055EEC0[4] = {
    "\116\117\056\202\117\202\124\202\123",
    "\201\165\214\210\210\323\201\166\201\100\203\127\203\207\201\133\203\127\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055EED0[4] = {
    "\116\117\056\202\117\202\124\202\124",
    "\201\165\214\210\210\323\201\166\201\100\203\146\203\162\203\142\203\147\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055EEE0[4] = {
    "\116\117\056\202\117\202\124\202\125",
    "\201\165\214\210\210\323\201\166\201\100\203\101\203\212\203\142\203\124\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055EEF0[4] = {
    "\116\117\056\202\117\202\124\202\126",
    "\201\165\214\210\210\323\201\166\201\100\203\210\201\133\203\122\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055EF00[4] = {
    "\116\117\056\202\117\202\124\202\127",
    "\201\165\214\210\210\323\201\166\201\100\203\126\203\223\203\146\203\102\201\100",
    "\203\107\203\223\203\146\203\102\203\223\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055EF10[3] = {
    "\116\117\056\202\117\202\124\202\130",
    "\203\107\203\163\203\215\201\133\203\117\203\200\201\133\203\162\201\133",
    NULL,
};

char *D_0055EF20[3] = {
    "\116\117\056\202\117\202\117\202\120",
    "\203\111\201\133\203\166\203\152\203\223\203\117\203\200\201\133\203\162\201\133\201\100\202\141\202\146\202\154",
    NULL,
};

char *D_0055EF30[3] = {
    "\116\117\056\202\117\202\117\202\120",
    "\201\165\224\255\220\266\201\166\201\100\202\141\202\146\202\154",
    NULL,
};

char *D_0055EF40[3] = {
    "\116\117\056\202\117\202\117\202\121",
    "\201\165\227\353\211\272\201\166\201\100\202\141\202\146\202\154",
    NULL,
};

char *D_0055EF50[3] = {
    "\116\117\056\202\117\202\117\202\122",
    "\201\165\221\203\214\101\201\166\201\100\202\141\202\146\202\154",
    NULL,
};

char *D_0055EF60[3] = {
    "\116\117\056\202\117\202\117\202\123",
    "\201\165\215\226\211\212\201\166\201\100\202\141\202\146\202\154",
    NULL,
};

char *D_0055EF70[3] = {
    "\116\117\056\202\117\202\117\202\124",
    "\201\165\214\210\210\323\201\166\201\100\202\141\202\146\202\154",
    NULL,
};

char *D_0055EF80[3] = {
    "\116\117\056\202\117\202\117\202\125",
    "\220\355\223\254\201\100\202\141\202\146\202\154",
    NULL,
};

char *D_0055EF90[3] = {
    "\116\117\056\202\117\202\117\202\126",
    "\202\144\202\163\202\142\201\100\202\141\202\146\202\154",
    NULL,
};

char *D_0055EFA0[3] = {
    "\116\117\056\202\117\202\117\202\127",
    "\203\120\203\162\203\223\201\100\202\165\202\117\202\150\202\142\202\144",
    NULL,
};

char *D_0055EFB0[3] = {
    "\116\117\056\202\117\202\117\202\130",
    "\203\175\201\133\203\116\201\100\202\165\202\117\202\150\202\142\202\144",
    NULL,
};

char *D_0055EFC0[3] = {
    "\116\117\056\202\117\202\120\202\117",
    "\203\127\203\200\201\100\202\165\202\117\202\150\202\142\202\144",
    NULL,
};

char *D_0055EFD0[3] = {
    "\116\117\056\202\117\202\120\202\120",
    "\203\127\203\207\201\133\203\127\201\100\202\165\202\117\202\150\202\142\202\144",
    NULL,
};

char *D_0055EFE0[3] = {
    "\116\117\056\202\117\202\120\202\121",
    "\203\146\203\162\203\142\203\147\201\100\202\165\202\117\202\150\202\142\202\144",
    NULL,
};

char *D_0055EFF0[3] = {
    "\116\117\056\202\117\202\120\202\122",
    "\203\101\203\212\203\142\203\124\201\100\202\165\202\117\202\150\202\142\202\144",
    NULL,
};

char *D_0055F000[3] = {
    "\116\117\056\202\117\202\120\202\123",
    "\203\210\201\133\203\122\201\100\202\165\202\117\202\150\202\142\202\144",
    NULL,
};

char *D_0055F010[3] = {
    "\116\117\056\202\117\202\120\202\124",
    "\203\126\203\223\203\146\203\102\201\100\202\165\202\117\202\150\202\142\202\144",
    NULL,
};

char *D_0055F020[3] = {
    "\116\117\056\202\117\202\120\202\125",
    "\202\144\202\163\202\142\201\100\202\165\202\117\202\150\202\142\202\144",
    NULL,
};

char *D_0055F030[4] = {
    "\116\117\056\202\117\202\117\202\120",
    "\042\123\111\116\107\114\105\042\202\305",
    "\201\165\202\147\202\140\202\161\202\143\201\166\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F040[4] = {
    "\116\117\056\202\117\202\117\202\121",
    "\042\123\111\116\107\114\105\042\202\305",
    "\201\165\126\105\122\131\040\110\101\122\104\201\166\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F050[3] = {
    "\116\117\056\202\117\202\117\202\122",
    "\201\165\105\130\124\122\101\040\123\103\105\116\101\122\111\117\201\166\201\100\203\166\203\214"
    "\203\103\211\302\224\134",
    NULL,
};

char *D_0055F060[4] = {
    "\116\117\056\202\117\202\117\202\123",
    "\202\267\202\327\202\304\202\314\203\126\203\151\203\212\203\111\202\305",
    "\201\165\120\101\122\124\116\105\122\201\100\123\105\114\105\103\124\201\166\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F070[4] = {
    "\116\117\056\202\117\202\117\202\122",
    "\042\123\111\116\107\114\105\042\202\305",
    "\201\165\116\117\040\120\101\122\124\116\105\122\201\166\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F080[4] = {
    "\116\117\056\202\117\202\117\202\123",
    "\042\123\111\116\107\114\105\042\202\305",
    "\201\165\111\116\106\111\116\111\124\131\201\166\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F090[3] = {
    "\116\117\056\202\117\202\122\202\120",
    "\201\110\201\110\201\110",
    NULL,
};

char *D_0055F0A0[3] = {
    "\116\117\056\202\117\202\123\202\127",
    "\201\165\214\210\210\323\201\166\201\100\203\126\201\133\203\223\202\117\202\120\201\100\203\200"
    "\201\133\203\162\201\133",
    NULL,
};

char **D_0055F0B0[180] = {
    D_0055E580, D_0055E590, D_0055E5A0, D_0055E5B0,
    D_0055E5C0, D_0055E5D0, D_0055E5E0, D_0055E5F0,
    D_0055E600, D_0055E610, D_0055E620, D_0055E630,
    D_0055E640, D_0055E650, D_0055E660, D_0055E670,
    D_0055E680, D_0055E690, D_0055E6A0, D_0055E6B0,
    D_0055E6C0, D_0055E6D0, D_0055E6E0, D_0055E6F0,
    D_0055E700, D_0055E710, D_0055E720, D_0055E730,
    D_0055E740, D_0055E750, D_0055E760, D_0055E770,
    D_0055E780, D_0055E790, D_0055E7A0, D_0055E7B0,
    D_0055E7C0, D_0055E7D0, D_0055E7E0, D_0055E7F0,
    D_0055E800, D_0055E810, D_0055E820, D_0055E830,
    D_0055E840, D_0055E850, D_0055E860, D_0055E870,
    D_0055E880, D_0055E890, D_0055E8A0, D_0055E8B0,
    D_0055E8C0, D_0055E8D0, D_0055E8E0, D_0055E8F0,
    D_0055E900, D_0055E910, D_0055E920, D_0055E930,
    D_0055E940, D_0055E950, D_0055E960, D_0055E970,
    D_0055E980, D_0055E990, D_0055E9A0, D_0055E9B0,
    D_0055E9C0, D_0055E9D0, D_0055E9E0, D_0055E9F0,
    D_0055EA00, D_0055EA10, D_0055EA20, D_0055EA30,
    D_0055EA40, D_0055EA50, D_0055EA60, D_0055EA70,
    D_0055EA80, D_0055EA90, D_0055EAA0, D_0055EAB0,
    D_0055EAC0, D_0055EAD0, D_0055EAE0, D_0055EAF0,
    D_0055EB00, D_0055EB10, D_0055EB20, D_0055EB30,
    D_0055EB40, D_0055EB50, D_0055EB60, D_0055EB70,
    D_0055EB80, D_0055EB90, D_0055EBA0, D_0055EBB0,
    D_0055EBC0, D_0055EBD0, D_0055EBE0, D_0055EBF0,
    D_0055EC00, D_0055EC10, D_0055EC20, D_0055EC30,
    D_0055EC40, D_0055EC50, D_0055EC60, D_0055EC70,
    D_0055EC80, D_0055EC90, D_0055ECA0, D_0055ECB0,
    D_0055ECC0, D_0055ECD0, D_0055ECE0, D_0055ECF0,
    D_0055ED00, D_0055ED10, D_0055ED20, D_0055ED30,
    D_0055ED40, D_0055ED50, D_0055ED60, D_0055ED70,
    D_0055ED80, D_0055ED90, D_0055EDA0, D_0055EDB0,
    D_0055EDC0, D_0055EDD0, D_0055EDE0, D_0055EDF0,
    D_0055EE00, D_0055EE10, D_0055EE20, D_0055EE30,
    D_0055EE40, D_0055EE50, D_0055EE60, D_0055EE70,
    D_0055EE80, D_0055EE90, D_0055EEA0, D_0055EEB0,
    D_0055EEC0, D_0055EED0, D_0055EEE0, D_0055EEF0,
    D_0055EF00, D_0055EF10, D_0055EF20, D_0055EF30,
    D_0055EF40, D_0055EF50, D_0055EF60, D_0055EF70,
    D_0055EF80, D_0055EF90, D_0055EFA0, D_0055EFB0,
    D_0055EFC0, D_0055EFD0, D_0055EFE0, D_0055EFF0,
    D_0055F000, D_0055F010, D_0055F020, D_0055F030,
    D_0055F040, D_0055F050, D_0055F060, D_0055F070,
    D_0055F080, D_0055F090, D_0055F0A0, NULL,
};

char *D_0055F380[4] = {
    "\040",
    "\113\105\126\111\116\072\102\201\151\113\105\126\111\116\040\164\171\160\145\201\152",
    "\203\211\203\142\203\114\201\133\203\112\203\105\203\173\201\133\203\103",
    NULL,
};

char *D_0055F390[4] = {
    "\040",
    "\115\101\122\113\072\102\201\151\115\101\122\113\040\164\171\160\145\201\152",
    "\203\124\203\223\203\146\201\133\203\131\203\164\203\100\201\133\203\125\201\133",
    NULL,
};

char *D_0055F3A0[4] = {
    "\040",
    "\112\111\115\072\102\201\151\112\111\115\040\164\171\160\145\201\152",
    "\203\157\203\130\203\120\203\142\203\147\203\130\203\136\201\133",
    NULL,
};

char *D_0055F3B0[4] = {
    "\040",
    "\107\105\117\122\107\105\072\102\201\151\107\105\117\122\107\105\040\164\171\160\145\201\152",
    "\203\147\203\104\203\213\201\133\203\145\203\223\203\137\201\133\203\154\203\130",
    NULL,
};

char *D_0055F3C0[4] = {
    "\040",
    "\104\101\126\111\104\072\102\201\151\104\101\126\111\104\040\164\171\160\145\201\152",
    "\203\101\201\133\203\157\203\223\203\131\203\101\203\103\203\215\203\152\201\133",
    NULL,
};

char *D_0055F3D0[4] = {
    "\040",
    "\101\114\131\123\123\101\072\102\201\151\101\114\131\123\123\101\040\164\171\160\145\201\152",
    "\203\130\203\175\201\133\203\147\203\214\203\103\203\137\201\133",
    NULL,
};

char *D_0055F3E0[4] = {
    "\040",
    "\131\117\113\117\072\102\201\151\131\117\113\117\040\164\171\160\145\201\152",
    "\203\130\203\166\203\212\203\223\203\117\203\164\203\211\203\217\201\133",
    NULL,
};

char *D_0055F3F0[4] = {
    "\040",
    "\103\111\116\104\131\072\102\201\151\103\111\116\104\131\040\164\171\160\145\201\152",
    "\203\212\203\211\203\142\203\116\203\130\203\172\203\212\203\146\201\133",
    NULL,
};

char *D_0055F400[4] = {
    "\040",
    "\101\114\131\123\123\101\072\103\201\151\101\114\131\123\123\101\040\164\171\160\145\201\152",
    "\203\176\203\142\203\150\203\151\203\103\203\147\203\122\201\133\203\213",
    NULL,
};

char *D_0055F410[4] = {
    "\040",
    "\131\117\113\117\072\103\201\151\131\117\113\117\040\164\171\160\145\201\152",
    "\203\201\203\202\203\212\203\101\203\213\203\140\203\101\201\133\203\131",
    NULL,
};

char *D_0055F420[4] = {
    "\040",
    "\103\111\116\104\131\072\103\201\151\103\111\116\104\131\040\164\171\160\145\201\152",
    "\203\164\203\100\203\152\201\133\201\225\203\157\203\152\201\133",
    NULL,
};

char *D_0055F430[4] = {
    "\040",
    "\102\117\102\201\151\115\101\122\113\040\164\171\160\145\201\152",
    "\201\140\203\175\201\133\203\116\202\314\227\106\220\154\201\140",
    NULL,
};

char *D_0055F440[4] = {
    "\040",
    "\127\111\114\114\201\151\112\111\115\040\164\171\160\145\201\152",
    "\201\140\112\047\163\102\101\122\223\130\210\365\201\140",
    NULL,
};

char *D_0055F450[5] = {
    "\122\101\131\115\117\116\104\201\151\113\105\126\111\116\040\164\171\160\145\201\152",
    "\101\122\124\110\125\122\201\151\107\105\117\122\107\105\040\164\171\160\145\201\152",
    "\101\101\122\117\116\201\151\115\101\122\113\040\164\171\160\145\201\152",
    "\104\117\122\111\101\116\201\151\107\105\117\122\107\105\040\164\171\160\145\201\152",
    NULL,
};

char *D_0055F470[5] = {
    "\105\114\114\111\117\124\124\201\151\115\101\122\113\040\164\171\160\145\201\152",
    "\105\122\111\103\201\151\104\101\126\111\104\040\164\171\160\145\201\152",
    "\110\101\122\122\131\201\151\107\105\117\122\107\105\040\164\171\160\145\201\152",
    "\201\140\203\211\203\116\201\133\203\223\216\163\214\170\201\140",
    NULL,
};

char *D_0055F490[4] = {
    "\040",
    "\131\117\113\117\072\104\201\151\131\117\113\117\040\164\171\160\145\201\152",
    "\201\140\112\047\163\102\101\122\201\100\225\317\221\225\216\236\201\140",
    NULL,
};

char *D_0055F4A0[4] = {
    "\040",
    "\115\117\116\111\103\101\201\151\101\114\131\123\123\101\040\164\171\160\145\201\152",
    "\201\140\203\101\203\223\203\165\203\214\203\211\214\244\213\206\217\212\210\365\201\140",
    NULL,
};

char *D_0055F4B0[5] = {
    "\040",
    "\123\103\110\117\114\101\122\061\201\151\107\105\117\122\107\105\040\164\171\160\145\201\152",
    "\123\103\110\117\114\101\122\062\201\151\107\105\117\122\107\105\040\164\171\160\145\201\152",
    "\201\140\203\101\203\223\203\165\203\214\203\211\214\244\213\206\217\212\210\365\201\140",
    NULL,
};

char *D_0055F4D0[4] = {
    "\040",
    "\110\125\122\123\110\201\151\107\105\117\122\107\105\040\164\171\160\145\201\152",
    "\201\140\203\211\203\116\201\133\203\223\225\141\211\100\210\343\216\164\201\140",
    NULL,
};

char *D_0055F4E0[5] = {
    "\104\117\103\124\117\122\061\201\151\107\105\117\122\107\105\040\164\171\160\145\201\152",
    "\104\117\103\124\117\122\062\201\151\107\105\117\122\107\105\040\164\171\160\145\201\152",
    "\104\117\103\124\117\122\063\201\151\107\105\117\122\107\105\040\164\171\160\145\201\152",
    "\201\140\203\211\203\116\201\133\203\223\225\141\211\100\210\343\216\164\201\140",
    NULL,
};

char *D_0055F500[5] = {
    "\040",
    "\116\125\122\123\105\061\201\151\103\111\116\104\131\040\164\171\160\145\201\152",
    "\116\125\122\123\105\062\201\151\101\114\131\123\123\101\040\164\171\160\145\201\152",
    "\201\140\203\211\203\116\201\133\203\223\225\141\211\100\212\305\214\354\216\155\201\140",
    NULL,
};

char *D_0055F520[5] = {
    "\040",
    "\104\101\116\116\131\201\151\113\105\126\111\116\040\164\171\160\145\201\152",
    "\104\101\116\116\131\072\102\201\151\113\105\126\111\116\040\164\171\160\145\201\152",
    "\201\140\203\211\203\116\201\133\203\223\217\301\226\150\217\220\210\365\201\140",
    NULL,
};

char *D_0055F540[5] = {
    "\040",
    "\107\111\114\114\201\151\115\101\122\113\040\164\171\160\145\201\152",
    "\107\111\114\114\072\102\201\151\115\101\122\113\040\164\171\160\145\201\152",
    "\201\140\203\211\203\116\201\133\203\223\217\301\226\150\217\220\210\365\201\140",
    NULL,
};

char *D_0055F560[4] = {
    "\040",
    "\106\111\122\105\115\101\116\201\151\107\105\117\122\107\105\040\164\171\160\145\201\152",
    "\201\140\203\211\203\116\201\133\203\223\217\301\226\150\217\220\210\365\201\140",
    NULL,
};

char *D_0055F570[4] = {
    "\040",
    "\120\105\124\105\122\201\151\112\111\115\040\164\171\160\145\201\152",
    "\201\140\203\127\203\207\201\133\203\127\202\314\227\106\220\154\201\140",
    NULL,
};

char *D_0055F580[4] = {
    "\040",
    "\107\122\105\107\201\151\107\105\117\122\107\105\040\164\171\160\145\201\152",
    "\201\140\214\263\203\101\203\223\203\165\203\214\203\211\214\244\213\206\210\365\201\140",
    NULL,
};

char *D_0055F590[4] = {
    "\040",
    "\106\122\101\116\113\201\151\107\105\117\122\107\105\040\164\171\160\145\201\152",
    "\201\140\203\211\203\116\201\133\203\223\221\345\212\167\213\263\210\365\201\140",
    NULL,
};

char *D_0055F5A0[5] = {
    "\040",
    "\125\102\103\123\061\201\151\113\105\126\111\116\040\164\171\160\145\201\152",
    "\125\102\103\123\062\201\151\113\105\126\111\116\040\164\171\160\145\201\152",
    "\201\140\125\102\103\123\221\340\210\365\201\140",
    NULL,
};

char *D_0055F5C0[4] = {
    "\040",
    "\125\056\123\056\123\056\061\201\151\113\105\126\111\116\040\164\171\160\145\201\152",
    "\201\140\125\056\123\056\123\056\223\301\216\352\225\224\221\340\210\365\201\140",
    NULL,
};

char *D_0055F5D0[6] = {
    "\115\101\116\061\201\151\107\105\117\122\107\105\040\164\171\160\145\201\152",
    "\115\101\116\062\201\151\107\105\117\122\107\105\040\164\171\160\145\201\152",
    "\115\101\116\063\201\151\104\101\126\111\104\040\164\171\160\145\201\152",
    "\115\101\116\064\201\151\115\101\122\113\040\164\171\160\145\201\152",
    "\115\101\116\065\201\151\113\105\126\111\116\040\164\171\160\145\201\152",
    NULL,
};

char *D_0055F5F0[6] = {
    "\115\162\056\122\105\104\201\151\113\105\126\111\116\040\164\171\160\145\201\152",
    "\115\162\056\102\114\125\105\201\151\107\105\117\122\107\105\040\164\171\160\145\201\152",
    "\115\162\056\107\122\105\105\116\201\151\112\111\115\040\164\171\160\145\201\152",
    "\115\162\056\107\117\114\104\201\151\115\101\122\113\040\164\171\160\145\201\152",
    "\115\162\056\102\114\101\103\113\201\151\104\101\126\111\104\040\164\171\160\145\201\152",
    NULL,
};

char **D_0055F610[32] = {
    D_0055F380, D_0055F390, D_0055F3A0, D_0055F3B0,
    D_0055F3C0, D_0055F3D0, D_0055F3E0, D_0055F3F0,
    D_0055F400, D_0055F410, D_0055F420, D_0055F430,
    D_0055F440, D_0055F450, D_0055F470, D_0055F490,
    D_0055F4A0, D_0055F4B0, D_0055F4D0, D_0055F4E0,
    D_0055F500, D_0055F520, D_0055F540, D_0055F560,
    D_0055F570, D_0055F580, D_0055F590, D_0055F5A0,
    D_0055F5C0, D_0055F5D0, D_0055F5F0, NULL,
};

char *D_0055F690[3] = {
    "\202\267\202\327\202\304\202\314\203\202\201\133\203\150\202\305",
    "\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F6A0[3] = {
    "\202\267\202\327\202\304\202\314\203\202\201\133\203\150\202\305",
    "\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F6B0[3] = {
    "\202\267\202\327\202\304\202\314\203\202\201\133\203\150\202\305",
    "\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F6C0[3] = {
    "\202\267\202\327\202\304\202\314\203\202\201\133\203\150\202\305",
    "\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F6D0[3] = {
    "\202\267\202\327\202\304\202\314\203\202\201\133\203\150\202\305",
    "\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F6E0[3] = {
    "\202\267\202\327\202\304\202\314\203\202\201\133\203\150\202\305",
    "\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F6F0[3] = {
    "\202\267\202\327\202\304\202\314\203\202\201\133\203\150\202\305",
    "\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F700[3] = {
    "\202\267\202\327\202\304\202\314\203\202\201\133\203\150\202\305",
    "\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F710[3] = {
    "\202\267\202\327\202\304\202\314\203\202\201\133\203\150\202\305",
    "\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F720[3] = {
    "\202\267\202\327\202\304\202\314\203\202\201\133\203\150\202\305",
    "\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F730[3] = {
    "\202\267\202\327\202\304\202\314\203\202\201\133\203\150\202\305",
    "\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F740[4] = {
    "\042\123\111\116\107\114\105\042",
    "\042\116\105\124\127\117\122\113\040\203\164\203\212\201\133\203\202\201\133\203\150\042",
    "\202\305\201\101\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F750[4] = {
    "\042\123\111\116\107\114\105\042",
    "\042\116\105\124\127\117\122\113\040\203\164\203\212\201\133\203\202\201\133\203\150\042",
    "\202\305\201\101\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F760[4] = {
    "\042\123\111\116\107\114\105\042",
    "\042\116\105\124\127\117\122\113\040\203\164\203\212\201\133\203\202\201\133\203\150\042",
    "\202\305\201\101\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F770[4] = {
    "\042\123\111\116\107\114\105\042",
    "\042\116\105\124\127\117\122\113\040\203\164\203\212\201\133\203\202\201\133\203\150\042",
    "\202\305\201\101\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F780[4] = {
    "\042\123\111\116\107\114\105\042",
    "\042\116\105\124\127\117\122\113\040\203\164\203\212\201\133\203\202\201\133\203\150\042",
    "\202\305\201\101\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F790[4] = {
    "\042\123\111\116\107\114\105\042",
    "\042\116\105\124\127\117\122\113\040\203\164\203\212\201\133\203\202\201\133\203\150\042",
    "\202\305\201\101\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F7A0[4] = {
    "\042\123\111\116\107\114\105\042",
    "\042\116\105\124\127\117\122\113\040\203\164\203\212\201\133\203\202\201\133\203\150\042",
    "\202\305\201\101\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F7B0[4] = {
    "\042\123\111\116\107\114\105\042",
    "\042\116\105\124\127\117\122\113\040\203\164\203\212\201\133\203\202\201\133\203\150\042",
    "\202\305\201\101\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F7C0[4] = {
    "\042\123\111\116\107\114\105\042",
    "\042\116\105\124\127\117\122\113\040\203\164\203\212\201\133\203\202\201\133\203\150\042",
    "\202\305\201\101\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F7D0[4] = {
    "\042\123\111\116\107\114\105\042",
    "\042\116\105\124\127\117\122\113\040\203\164\203\212\201\133\203\202\201\133\203\150\042",
    "\202\305\201\101\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F7E0[4] = {
    "\042\123\111\116\107\114\105\042",
    "\042\116\105\124\127\117\122\113\040\203\164\203\212\201\133\203\202\201\133\203\150\042",
    "\202\305\201\101\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F7F0[4] = {
    "\042\123\111\116\107\114\105\042",
    "\042\116\105\124\127\117\122\113\040\203\164\203\212\201\133\203\202\201\133\203\150\042",
    "\202\305\201\101\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F800[4] = {
    "\042\123\111\116\107\114\105\042",
    "\042\116\105\124\127\117\122\113\040\203\164\203\212\201\133\203\202\201\133\203\150\042",
    "\202\305\201\101\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F810[4] = {
    "\042\123\111\116\107\114\105\042",
    "\042\116\105\124\127\117\122\113\040\203\164\203\212\201\133\203\202\201\133\203\150\042",
    "\202\305\201\101\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F820[4] = {
    "\042\123\111\116\107\114\105\042",
    "\042\116\105\124\127\117\122\113\040\203\164\203\212\201\133\203\202\201\133\203\150\042",
    "\202\305\201\101\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F830[4] = {
    "\042\123\111\116\107\114\105\042",
    "\042\116\105\124\127\117\122\113\040\203\164\203\212\201\133\203\202\201\133\203\150\042",
    "\202\305\201\101\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F840[4] = {
    "\042\123\111\116\107\114\105\042",
    "\042\116\105\124\127\117\122\113\040\203\164\203\212\201\133\203\202\201\133\203\150\042",
    "\202\305\201\101\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F850[4] = {
    "\042\123\111\116\107\114\105\042",
    "\042\116\105\124\127\117\122\113\040\203\164\203\212\201\133\203\202\201\133\203\150\042",
    "\202\305\201\101\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F860[4] = {
    "\042\123\111\116\107\114\105\042",
    "\042\116\105\124\127\117\122\113\040\203\164\203\212\201\133\203\202\201\133\203\150\042",
    "\202\305\201\101\221\111\221\360\211\302\224\134",
    NULL,
};

char *D_0055F870[4] = {
    "\042\123\111\116\107\114\105\042",
    "\042\116\105\124\127\117\122\113\040\203\164\203\212\201\133\203\202\201\133\203\150\042",
    "\202\305\201\101\221\111\221\360\211\302\224\134",
    NULL,
};

char **D_0055F880[32] = {
    D_0055F690, D_0055F6A0, D_0055F6B0, D_0055F6C0,
    D_0055F6D0, D_0055F6E0, D_0055F6F0, D_0055F700,
    D_0055F710, D_0055F720, D_0055F730, D_0055F740,
    D_0055F750, D_0055F760, D_0055F770, D_0055F780,
    D_0055F790, D_0055F7A0, D_0055F7B0, D_0055F7C0,
    D_0055F7D0, D_0055F7E0, D_0055F7F0, D_0055F800,
    D_0055F810, D_0055F820, D_0055F830, D_0055F840,
    D_0055F850, D_0055F860, D_0055F870, NULL,
};

char D_00563818[] = "<c4>\201`\222\215\210\323\201`";    /* Caution */

char D_00563830[32] = "<c4>\223\257\202\266type\202\314\203L\203\203\203\211\223\257\216m\202\315";

char D_00563850[32] = "<c4>\210\352\217\217\202\311\203v\203\214\203C\202\305\202\253\202\334\202\271"
    "\202\361";

char *D_0055F900[4] = {
    (char *)D_00563818, (char *)D_00563830, (char *)D_00563850, NULL,
};

char D_005638F0[32] = "<p1> \203P\203r\203\223 \201@\203I\201[\203v\203j\203\223\203O";

char D_00563910[32] = "<p1> \203P\203r\203\223 \201@\203G\203\223\203f\203B\203\223\203O";

char D_00563930[32] = "<p1> \203}\201[\203N \201@\203I\201[\203v\203j\203\223\203O";

char D_00563950[32] = "<p1> \203}\201[\203N \201@\203G\203\223\203f\203B\203\223\203O";

char D_00563970[32] = "<p1>\201@\203W\203\200\201@\201@\203I\201[\203v\203j\203\223\203O";

char D_00563990[32] = "<p1>\201@\203W\203\200\201@\201@\203G\203\223\203f\203B\203\223\203O";

char D_005639B0[32] = "<p1>\203W\203\207\201[\203W\201@\203I\201[\203v\203j\203\223\203O";

char D_005639D0[32] = "<p1>\203W\203\207\201[\203W\201@\203G\203\223\203f\203B\203\223\203O";

char D_005639F0[32] = "<p1>\203f\203r\203b\203g\201@\203I\201[\203v\203j\203\223\203O";

char D_00563A10[32] = "<p1>\203f\203r\203b\203g\201@\203G\203\223\203f\203B\203\223\203O";

char D_00563A30[32] = "<p1>\203A\203\212\203b\203T\201@\203I\201[\203v\203j\203\223\203O";

char D_00563A50[32] = "<p1>\203A\203\212\203b\203T\201@\203G\203\223\203f\203B\203\223\203O";

char D_00563A70[32] = "<p1> \203\210\201[\203R \201@\203I\201[\203v\203j\203\223\203O";

char D_00563A90[32] = "<p1> \203\210\201[\203R \201@\203G\203\223\203f\203B\203\223\203O";

char D_00563AB0[32] = "<p1>\203V\203\223\203f\203B\201@\203I\201[\203v\203j\203\223\203O";

char D_00563AD0[32] = "<p1>\203V\203\223\203f\203B\201@\203G\203\223\203f\203B\203\223\203O";

char D_00563AF0[16] = "<p1>\203V\201[\203\223\202O\202P";

char D_00563B00[16] = "<p1>\203V\201[\203\223\202O\202Q";

char D_00563B10[16] = "<p1>\203V\201[\203\223\202O\202R";

char D_00563B20[16] = "<p1>\203V\201[\203\223\202O\202S";

char D_00563B30[32] = "<p1>\202r\202o\203G\203\223\203f\203B\203\223\203O\202O\202P";

char D_00563B50[32] = "<p1>\202r\202o\203G\203\223\203f\203B\203\223\203O\202O\202Q";

char D_00563B70[32] = "<p1>\202r\202o\203G\203\223\203f\203B\203\223\203O\202O\202R";

char D_00563B90[32] = "<p1>\202r\202o\203G\203\223\203f\203B\203\223\203O\202O\202S";

char *D_0055F930[72] = {
    (char *)D_00563870, (char *)D_005638F0, (char *)D_00563910, (char *)D_00563930, (char *)D_00563950,
    (char *)D_00563970, (char *)D_00563990, (char *)D_005639B0, (char *)D_005639D0, (char *)D_005639F0,
    (char *)D_00563A10, (char *)D_00563A30, (char *)D_00563A50, (char *)D_00563A70, (char *)D_00563A90,
    (char *)D_00563AB0, (char *)D_00563AD0, (char *)D_00563AF0, (char *)D_00563B00, (char *)D_00563870,
    (char *)D_00563AF0, (char *)D_00563B00, (char *)D_00563B10, (char *)D_00563B20, (char *)D_00563910,
    (char *)D_00563950, (char *)D_00563990, (char *)D_005639D0, (char *)D_00563A10, (char *)D_00563A50,
    (char *)D_00563A90, (char *)D_00563AD0, (char *)D_00563870, (char *)D_00563AF0, (char *)D_00563B00,
    (char *)D_00563B10, (char *)D_00563910, (char *)D_00563950, (char *)D_00563990, (char *)D_005639D0,
    (char *)D_00563A10, (char *)D_00563A50, (char *)D_00563A90, (char *)D_00563AD0, (char *)D_00563AF0,
    (char *)D_00563B00, (char *)D_00563B10, (char *)D_00563910, (char *)D_00563950, (char *)D_00563990,
    (char *)D_005639D0, (char *)D_00563A10, (char *)D_00563A50, (char *)D_00563A90, (char *)D_00563AD0,
    (char *)D_00563AF0, (char *)D_00563B00, (char *)D_00563B10, (char *)D_00563B30, (char *)D_00563B50,
    (char *)D_00563B70, (char *)D_00563B90, (char *)D_00563910, (char *)D_00563950, (char *)D_00563990,
    (char *)D_005639D0, (char *)D_00563A10, (char *)D_00563A50, (char *)D_00563A90, (char *)D_00563AD0,
    (char *)D_005638D8, NULL,
};

char D_00563CC0[16] = "<p1>COLLECTION";

char D_00563CD0[32] = "\203|\203C\203\223\203g\202\252\225s\221\253\202\265\202\304\202\242\202\334"
    "\202\267";

char D_00563CF0[40] = "<p1>\203g\203b\203v\203\201\203j\203\205\201[\202\311\226\337\202\350\202\334"
    "\202\267\202\251\201H";

u32 D_0055FAA0[4] = {
    (u32)D_00563CC0, (u32)D_00563CD0, (u32)D_00563CF0, (u32)D_00563D18,
};

u32 D_00563D20[8] = {
    0xA282A282U, 0x0000A682U, 0x3E31633CU, 0xFC936981U, 0xCF8DE88EU, 0x00006A81U, 0x00000000U, 0x00000000U,
};

char D_00563D40[24] = "<p1>\223\374\216\350\202\265\202\334\202\267\202\251\201H";

char D_00563D58[] = "\201F \215\304\201@\220\266";    /* Play */

u32 D_0055FAB0[4] = {
    (u32)D_00563D20, (u32)D_00563D28, (u32)D_00563D40, (u32)D_00563D58,
};

char D_00563D70[24] = "\201F\203E\203B\203\223\203h\203E\202\360\217\301\202\267";

char D_00563D90[16] = "\202\305\202r\202s\202n\202o";

char D_00563DA0[16] = "\201F\201@\214\210\201@\222\350";

u32 D_0055FAC0[4] = {
    (u32)D_00563D70, (u32)D_00563D88, (u32)D_00563D90, (u32)D_00563DA0,
};

u32 D_00563DD0[8] = {
    0x74504081U, 0x00000073U, 0xDA96808DU, 0xE882D890U, 0xA682D691U, 0x00000000U, 0xE892888CU, 0x00000000U,
};

char *D_0055FAD8[2] = {
    (char *)D_00563DD0, (char *)D_00563DD8,
};

u32 D_00563DF0[8] = {
    0xE982DF96U, 0x00000000U, 0x204D4742U, 0xB690C48DU, 0x00008692U, 0x00000000U, 0x3E30633CU, 0x00000000U,
};

u32 D_0055FAE0[4] = {
    (u32)D_00563DE8, (u32)D_00563DF0, (u32)D_00563DF8, 0x00000000U,
};

char D_00563E10[16] =
    "<c1>\0\0\0\0"
    "<c2>";

char D_00563E20[16] =
    "<c3>\0\0\0\0"
    "<c4>";

char D_00563E30[16] =
    "<c5>\0\0\0\0"
    "<c6>";

u32 D_00563E40[4] = {
    0x3E37633CU, 0x00000000U, 0x00004F82U, 0x00000000U,
};

void (*D_0055FAF0[20])(u8 *s) = {
    (void (*)(u8 *s))initialize_collection_menu_points, (void (*)(u8 *s))advance_collection_opening_delay,
    (void (*)(u8 *s))update_collection_catalogue, (void (*)(u8 *s))dispatch_collection_purchase_dialogue,
    (void (*)(u8 *s))run_collection_purchased_picture_viewer,
    (void (*)(u8 *s))run_collection_costume_information_modal, (void (*)(u8 *s))run_collection_purchased_movie_group,
    (void (*)(u8 *s))run_collection_purchased_soundtrack, (void (*)(u8 *s))run_collection_exit_yes_no_modal,
    (void (*)(u8 *s))apply_purchased_collection_unlocks, NULL, NULL, (void (*)(u8 *s))D_00563E08,
    (void (*)(u8 *s))D_00563E10, (void (*)(u8 *s))D_00563E18, (void (*)(u8 *s))D_00563E20,
    (void (*)(u8 *s))D_00563E28, (void (*)(u8 *s))D_00563E30, (void (*)(u8 *s))D_00563E38,
    (void (*)(u8 *s))D_00563E40,
};

u32 D_00563E50[4] = {
    0x00005082U, 0x00000000U, 0x00005182U, 0x00000000U,
};

u32 D_00563E60[4] = {
    0x00005282U, 0x00000000U, 0x00005382U, 0x00000000U,
};

u32 D_00563E70[4] = {
    0x00005482U, 0x00000000U, 0x00005582U, 0x00000000U,
};

u32 D_00563E80[4] = {
    0x00005682U, 0x00000000U, 0x00005782U, 0x00000000U,
};

u32 D_00563E90[4] = {
    0x00005882U, 0x00000000U, 0x00000000U, 0x00000000U,
};

char *D_0055FB40[16] = {
    (char *)D_00563E48, (char *)D_00563E50, (char *)D_00563E58, (char *)D_00563E60, (char *)D_00563E68,
    (char *)D_00563E70, (char *)D_00563E78, (char *)D_00563E80, (char *)D_00563E88, (char *)D_00563E90,
    (char *)begin_collection_catalogue_ten_update, (char *)finish_collection_catalogue_delay,
    (char *)handle_collection_grid_category, NULL, NULL, NULL,
};

void (*D_0055FB80[8])(MenuState *m) = {
    (void (*)(MenuState *m))initialize_collection_purchase_dialogue,
    (void (*)(MenuState *m))finish_collection_purchase_delay,
    (void (*)(MenuState *m))open_collection_purchase_modal_animation,
    (void (*)(MenuState *m))handle_collection_purchase_yes_no,
    (void (*)(MenuState *m))animate_collection_points_deduction,
    (void (*)(MenuState *m))finish_collection_insufficient_points,
    (void (*)(MenuState *m))finish_collection_purchase_close_delay,
    (void (*)(MenuState *m))close_collection_purchase_modal,
};

/* The five tabs each have two pictures, first dim and then lit. */
u8 D_0055FBA0[2][5][2] = {
    { { 33, 38 }, { 34, 39 }, { 35, 40 }, { 36, 41 }, { 37, 42 } },
    { { 23, 28 }, { 24, 29 }, { 25, 30 }, { 26, 31 }, { 27, 32 } },
};

MenuRect D_0055FBC0[8] = {
    { 94, 160, 452, 128 },
    { 120, 192, 400, 56 },
    { 44, 96, 552, 296 },
    { 96, 144, 448, 160 },
    { 96, 144, 448, 160 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
};

char D_00560E88[] = " %d";

char D_00560E90[16] = {
    43, 37, 100, 0, 0, 0, 0, 0, 37, 100, 0, 0, 0, 0, 0, 0,
};

char D_00560ED8[] = "X:00";

char D_00560EE0[16] =
    "X:+%d\0\0\0"
    "X:%d";

char D_00560EF0[16] =
    "Y:00\0\0\0\0"
    "Y:+%d";

char D_00560F00[16] = "Y:%d";

char D_00561118[] = "%4.3fkm";

char D_00561138[] = "%3d\201\223";    /* Full-width percent */

char D_005613A0[16] = "%s";

char D_00561408[] = "%4d\211\361";    /* Count */

char D_005615C0[16] = "%s %s";

char D_00563DB0[24] = "\201F\221O\202\314\215\200\226\332\202\311\226\337\202\351";

char D_00563DC8[] = "<c2>Pts";

u32 D_0055FAD0[2] = {
    (u32)D_00563DB0, (u32)D_00563DC8,
};

u8 D_00563D18[5] = {
    0x82, 0xCD, 0x82, 0xA2, 0,
};

u8 D_00563D88[7] = {
    0x8D, 0xC4, 0x90, 0xB6, 0x92, 0x86, 0,
};
