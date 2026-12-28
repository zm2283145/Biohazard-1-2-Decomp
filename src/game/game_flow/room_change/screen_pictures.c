// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > game flow > room change > screen_pictures.c */
/* The sprites and pictures that the results, save notice and error screens draw. */

#include "common.h"
#include "scenarios.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"

#include "result_work.h"
#include "src/game/game_flow/room_change/game_phases.h"
extern ResultWork *gResultWork;

typedef struct {
    s32 tex;
    u16 u;
    u16 v;
    u16 w;
    u16 h;
} SpritePicW;          /* a picture: its texture (in gResultWork's table) and where in it */

typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} SpriteQuad;

typedef struct {
    s16 x0, y0, x1, y1;
    u32 color;
} SpriteBox;

typedef struct {
    u16 id;
    u8 unk2[10];
} Entry358F00;

/* What RoomChange_DrawSprites draws a picture at. */
typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 w;
    s16 h;
} SpriteAt;

extern Entry358F00 D_00358F00[];        /* ends with id 999 */
extern u8 D_006D9A78[];
extern SpritePicW D_006D98F0[];
void flSetRenderState(s32 cmd, u32 arg);
s32 Sprite2D_DrawTexRectScreen();
s32 Sprite2D_DrawRectScreen();
void RoomChange_DrawSprites(void *pic, SpriteAt *at, s32 n, u32 color, s32 a);
void func_001CFC50(void);

/* match: this function and its neighbours were built with size optimisation off (the default here is on). */
#pragma push
#pragma optimize_for_size off

SpriteQuad D_006D8F60 = {
    0, 0, 512, 448, 0xFFFFFFFF, 0, 0, 512, 448,
};

#ifdef VERSION_F2
SpritePicW D_006D8F80[120] = {
    { 0, 0, 0, 144, 24 },
    { 0, 0, 24, 224, 24 },
    { 0, 0, 48, 144, 24 },
    { 0, 0, 72, 144, 24 },
    { 0, 0, 96, 224, 24 },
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
    { 2, 40, 0, 19, 16 },
    { 2, 0, 16, 56, 16 },
    { 2, 0, 32, 36, 16 },
    { 2, 0, 48, 45, 16 },
    { 2, 0, 64, 56, 16 },
    { 2, 0, 80, 61, 16 },
    { 2, 41, 80, 20, 16 },
    { 2, 0, 96, 72, 16 },
    { 2, 0, 112, 54, 16 },
    { 2, 0, 128, 53, 16 },
    { 2, 0, 144, 53, 16 },
    { 2, 0, 160, 76, 16 },
    { 2, 112, 160, 141, 24 },
    { 2, 160, 0, 48, 32 },
    { 2, 160, 32, 48, 32 },
    { 2, 160, 64, 48, 32 },
    { 2, 160, 96, 48, 32 },
    { 2, 208, 0, 48, 32 },
    { 2, 208, 32, 48, 32 },
    { 2, 208, 64, 48, 32 },
    { 2, 208, 96, 40, 32 },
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
    { 2, 0, 192, 220, 32 },
    { 2, 0, 224, 132, 32 },
    { 3, 64, 0, 32, 80 },
    { 3, 0, 0, 32, 128 },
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
    { 2, 88, 160, 24, 24 },
    { 3, 64, 0, 32, 32 },
    { 0, 0, 0, 0, 0 },
};
#else
SpritePicW D_006D8F80[120] = {
    { 0, 0, 0, 144, 24 },
    { 0, 0, 24, 224, 24 },
    { 0, 0, 48, 144, 24 },
    { 0, 0, 72, 144, 24 },
    { 0, 0, 96, 224, 24 },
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
    { 2, 40, 0, 19, 16 },
    { 2, 0, 16, 56, 16 },
    { 2, 0, 32, 36, 16 },
    { 2, 0, 48, 45, 16 },
    { 2, 0, 64, 56, 16 },
    { 2, 0, 80, 61, 16 },
    { 2, 41, 80, 20, 16 },
    { 2, 0, 96, 72, 16 },
    { 2, 0, 112, 54, 16 },
    { 2, 0, 128, 53, 16 },
    { 2, 0, 144, 53, 16 },
    { 2, 0, 160, 76, 16 },
    { 2, 112, 160, 141, 24 },
    { 2, 160, 0, 48, 32 },
    { 2, 160, 32, 48, 32 },
    { 2, 160, 64, 48, 32 },
    { 2, 160, 96, 48, 32 },
    { 2, 208, 0, 48, 32 },
    { 2, 208, 32, 48, 32 },
    { 2, 208, 64, 48, 32 },
    { 2, 208, 96, 40, 32 },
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
    { 2, 0, 192, 220, 32 },
    { 2, 0, 224, 132, 32 },
    { 3, 64, 0, 32, 80 },
    { 3, 0, 0, 32, 128 },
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
    { 2, 88, 160, 24, 24 },
    { 3, 64, 0, 32, 32 },
    { 0, 0, 0, 0, 0 },
};
#endif

ScreenSprite D_006D9A60[4] = {
    { 113, 0, 0, 432, 396, 160, 32 },
    { 16, 0, 0, 455, 400, 112, 24 },
    { 102, 0, 0, 439, 400, 146, 25 },
    { 0, 0, 0, 0, 0, 0, 0 },
};

char D_0070A7A0[48] = {
    "\144\141\164\141\134\162\157\155\134\163\143\145\156\145\134\160\151\164\137\164"
    "\145\170\134\105\162\162\157\162\056\164\155\062"
};

#ifndef VERSION_F2
char D_0070A7D0[32] = "demo/s413900a.adx";

char D_0070A7F0[32] = "demo/s414000a.adx";
#endif

char D_0070AC40[32] = {
    "\144\141\164\141\134\162\157\155\134\163\143\145\156\145\134\160\151\164\137\164"
    "\145\170\134\163\141\166\145\056\164\155\062"
};

/* Draws n entries of a sprite table in one colour: a picture from the results textures, or a plain box when the
   entry's kind is not 0.
   Both games. */
void ScreenSprites_Draw(ScreenSprite *s, s32 n, u32 color, s32 opaque) {
    /* match: the loop is written with gotos because that form compiles to the original. */
    u32 tex;
    SpriteBox b;
    SpriteQuad q;
    SpriteQuad *qp;
    SpritePicW *d;
    s32 i;

    i = 0;
    goto test;
loop: {
    if (s->kind == 0) {
        d = &D_006D8F80[s->id];
        tex = gResultWork->tex[d->tex];
        qp = &q;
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
    i++;
    s++;
}
test:
    if (i < n) {
        goto loop;
    }
}

#pragma pop

/* Returns the index of an id in D_00358F00, the list of custom NPC records (initialize_custom_actor reads it too;
   the single overlay has the same loop as find_single_picture_index), or 999 when it is not there.
   Both games. */
u16 NpcRecord_FindIndex(u16 id) {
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

/* Counts the first three entries that are set in the entry bits and whose state is not 2, into entryCount.
   Both games. */
void ResultScreen_CountEntries(void) {
    u16 i;

    gResultWork->entryCount = 0;
    for (i = 0; i < 3; i++) {
        if (gResultWork->entryBits & (1 << i)) {
            if (gResultWork->entryState[i] != 2) {
                gResultWork->entryCount++;
            }
        }
    }
}

/* Loads save.tm2 as resource 0x2600 unless that resource is already loaded (in session mode 1 the results pictures
   have taken it by then).
   Both games. */
void SaveNotice_LoadPicture(void) {
    void *buf;

    if (rescache_lookup_current(0x2600) == 0) {
        buf = (void *)gOptions.workMemory;
        if (gfx_decode_image_dispatch(D_0070AC40, buf, 1, 0) != 0) {
            rescache_alloc_load_variantA(0x2600, buf);
        }
    }
}

/* Draws the error picture when its texture (resource 0x4000) is loaded.
   Both games. */
void ErrorPicture_Draw(void) {
    u32 tex;

    tex = rescache_lookup_current(ERROR_PICTURE);
    if (tex != 0) {
        set_background_colour(0);
        begin_render_pass_once();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        flReloadTexture(1, &tex);
        flSetRenderState(4, tex);
        set_blend_mode(4, 5);
        Sprite2D_DrawTexRectScreen(&D_006D8F60);
    }
}

/* Draws the results screen's cursor picture and its two sprites and steps the cursor's animation.
   Both games. */
void ResultScreen_DrawCursor(void) {
    SpriteAt at;

    at.unk0 = 5;
    at.unk4 = gResultWork->cursorFrame;
    at.w = 0x20;
    at.h = 0x19;
    at.unk6 = 0;
    RoomChange_DrawSprites(D_006D9A78, &at, 1, 0xFF804000, 0);
    ScreenSprites_Draw(D_006D9A60, 2, -1, 0);
    gResultWork->cursorFrame = (gResultWork->cursorFrame + 1) & 0x1F;
}

/* Draws a 32 by 32 picture of the picture table with the cursor's animation and steps it.
   Both games. */
void ResultScreen_DrawPictureCursor(u16 n) {
    SpriteAt at;

    at.unk0 = 5;
    at.unk4 = gResultWork->cursorFrame;
    at.w = 0x20;
    at.h = 0x20;
    at.unk6 = 0;
    RoomChange_DrawSprites(&D_006D98F0[n + 5], &at, 1, 0xFF804000, 0);
    gResultWork->cursorFrame = (gResultWork->cursorFrame + 1) & 0x1F;
}

/* Loads the error picture (Error.tm2) as resource 0x4000 unless it is loaded already.
   Both games. SLES_515.89 does not have it, nor ErrorPicture_Release: the disc keeps one picture under the save
   picture's key (ERROR_PICTURE), and the save notice's two functions load and release it (see below). */
void ErrorPicture_Load(void) {
    void *buf;

    func_001CFC50();
    if (rescache_lookup_current(0x4000) == 0) {
        buf = (void *)gOptions.workMemory;
        if (gfx_decode_image_dispatch(D_0070A7A0, buf, 1, 0) != 0) {
            rescache_alloc_load_variantA(0x4000, buf);
        }
    }
}

#ifdef VERSION_F1_PAL
/* SLES_515.89's code calls the save notice's functions where the Japanese code calls these two. */
void SaveNotice_ReleasePicture(void);
#define ErrorPicture_Load SaveNotice_LoadPicture
#define ErrorPicture_Release SaveNotice_ReleasePicture
#endif

#ifdef VERSION_F1
extern u8 gBootInfo[];
extern u32 gCtrl[];
extern s8 D_0048C029[];
extern char D_0070A7D0[];
extern char D_0070A7F0[];

void GamePhase_ScenarioEndOnline(void);
void clear_frame_callbacks(void);
void func_003419C0(void);
void func_008244F0(s32 a);
void ErrorPicture_Release(void);
void ErrorPicture_Draw(void);
void Movie_PlayGameOver(void);
s32 Movie_GetState(void);
void restore_channel_level_and_unpause(s32 a);
s32 Movie_IsRunning(void);
void Movie_Destroy(void);
void Movie_PlayContinue(void);
s32 query_stream_channel_start_ready(s32 a);
void Movie_PlayEnding(s32 a);
void conditionally_release_stream_start_wait(s32 a);

#ifdef VERSION_F1_PAL
/* SLES_515.89's main program: the subtitles of the second ending movie. The Japanese disc has none.
   They are written out in regional/text/captions_pal_f1.c. */
void prepare_captions(void);   /* 0x1B6380: clears the subtitle work and picks the chosen language's lines */
void start_captions(void);     /* 0x1B63F0: called when the movie starts */
void run_captions(void);     /* 0x1B6400: once a frame while the movie runs */
void draw_queued_messages(void);
void register_unique_render_callback_up(void (*f)(void));
void unregister_render_callback(void (*f)(void));
void clear_message_queue(void);
void set_background_colour(s32 c);
s32 func_0034B080(u16 scenario);
#endif

/* Phase 12, how a scenario ends: online delegates to GamePhase_ScenarioEndOnline; offline plays the game-over,
   continue or ending movies (skippable with a button press), stops sound and streams, and enters phase 13 (results).
   File 1 only. */
void GamePhase_ScenarioEnd(void) {
    GameState *g;

#ifdef VERSION_F1_PAL
    /* SLES_515.89 has no online play, so no hand-over; it sets the background colour instead. */
    set_background_colour(0);
#else
    if (get_session_mode_byte() == 1) {
        GamePhase_ScenarioEndOnline();
        return;
    }
#endif
    g = &gGame;
    switch (gGame.step) {
    case 0:
#ifdef VERSION_F1_PAL
        /* SLES_515.89 notes the scenario and its file in the boot information, where the Japanese disc takes the
           scenario back from it. */
        gBootInfo[3] = gOptions.scenario;
        gBootInfo[6] = func_0034B080(gOptions.scenario);
#elif defined(VERSION_F1_US)
        /* The US discs make the session call here, and not where this phase is entered. */
        route_session_op_810AC0_or_812B80();
#else
        gOptions.scenario = gBootInfo[3];
#endif
        if (g->unkA6 != 0 && g->unkA7 != 0) {
            clear_frame_callbacks();
            g->step = 3;
            break;
        }
        if (gBootInfo[0x21] == 0) {
            D_00306659[0] = 3;
        }
        clear_frame_callbacks();
        switch (gOptions.scenario) {
        case 0x29:
            g->step = 10;
            stop_three_stream_channels();
            break;
        case 0x23:
            g->step = 6;
            stop_three_stream_channels();
            break;
        default:
            g->timer = 30;
            g->step = 9;
            break;
        }
        break;
    case 1:
        if (LevelFade_IsDone() != 0) {
            set_background_colour(0);
            g->step++;
        }
        break;
    case 2:
        flSndAllStop();
        stop_three_stream_channels();
        func_003419C0();
        GamePhase_Enter(13);
        break;
    case 3:
        gGame.msgCount = 1;
        Movie_PlayGameOver();
        g->timer = 150;
        g->step++;
        break;
    case 4:
        g->timer--;
        if (Movie_GetState() == 2 || g->timer <= 0) {
            restore_channel_level_and_unpause(1);
            AreaFade_ResetAndClearPause();
            g->timer = 0;
            g->step++;
        }
        break;
    case 5:
        if (Movie_IsRunning() == 0) {
            Movie_Destroy();
            g->timer = 30;
            g->step = 9;
        } else if (gCtrl[0] & 0x8000) {
            stop_three_stream_channels();
            Movie_Destroy();
            g->timer = 30;
            g->step = 9;
        }
        break;
    case 6:
        Movie_PlayContinue();
        g->timer = 150;
        AreaFade_ResetAndClearPause();
        g->step++;
        break;
    case 7:
        g->timer--;
        if (Movie_GetState() == 2 || g->timer <= 0) {
            restore_channel_level_and_unpause(1);
            g->timer = 0;
            g->step++;
        }
        break;
    case 8:
        if (Movie_IsRunning() == 0) {
            Movie_Destroy();
            g->timer = 30;
            g->step++;
        } else if (gCtrl[0] & 0x8000) {
            stop_three_stream_channels();
            gOptions.unk3C = 0;
            Movie_Destroy();
            g->timer = 30;
            g->step++;
        }
        break;
    case 9:
        if (--g->timer <= 0) {
            flSndAllStop();
            stop_three_stream_channels();
            func_003419C0();
            route_session_op_810AC0_or_812B80();
            GamePhase_Enter(13);
        }
        break;
    case 10:
        prepare_stream_channel_afs_start(1, 0, (s32)D_0070A7D0, 0);
        g->timer = 150;
        g->step++;
        /* fallthrough */
    case 11:
        g->timer--;
        if (query_stream_channel_start_ready(1) != 0 || g->timer == 0) {
            Movie_PlayEnding(0);
            g->timer = 150;
            g->step++;
        }
        break;
    case 12:
        g->timer--;
        if (Movie_GetState() == 2 || g->timer == 0) {
            conditionally_release_stream_start_wait(1);
            g->step++;
        }
        break;
    case 13:
        if (Movie_IsRunning() == 0) {
            gOptions.unk3C = 0;
            Movie_Destroy();
            g->timer = 10;
            g->step++;
        } else if (gCtrl[0] & 0x8000) {
            stop_three_stream_channels();
            gOptions.unk3C = 0;
            Movie_Destroy();
            g->timer = 10;
            g->step++;
        }
        break;
    case 14:
        if (--g->timer == 0) {
#ifdef VERSION_F1_PAL
            /* SLES_515.89 shows the second ending movie with subtitles in the chosen language. */
            prepare_captions();
            register_unique_render_callback_up(draw_queued_messages);
#endif
            prepare_stream_channel_afs_start(1, 0, (s32)D_0070A7F0, 0);
            g->timer = 150;
            g->step++;
        }
        break;
    case 15:
        g->timer--;
        if (query_stream_channel_start_ready(1) == 1 || g->timer == 0) {
            Movie_PlayEnding(1);
            g->timer = 150;
            g->step++;
        }
        break;
    case 16:
        g->timer--;
        if (Movie_GetState() == 2 || g->timer == 0) {
#ifdef VERSION_F1_PAL
            start_captions();
#endif
            conditionally_release_stream_start_wait(1);
            g->step++;
        }
        break;
    case 17:
        if (Movie_IsRunning() == 0) {
            gOptions.unk3C = 0;
            Movie_Destroy();
            g->timer = 30;
            g->step = 9;
#ifdef VERSION_F1_PAL
        } else {
            run_captions();
            if (gCtrl[0] & 0x8000) {
                unregister_render_callback(draw_queued_messages);
                clear_message_queue();
                gOptions.unk3C = 0;
                Movie_Destroy();
                g->timer = 30;
                g->step = 9;
            }
        }
#else
        } else if (gCtrl[0] & 0x8000) {
            gOptions.unk3C = 0;
            Movie_Destroy();
            g->timer = 30;
            g->step = 9;
        }
#endif
        break;
    }
}

#ifdef VERSION_F1_US
s32 count_pending_send_bytes(void);     /* regional/network/session.c */
#endif

/* Online scenario-end phase: handles disconnection error screens (Error.tm2) as well as the game-over, continue and
   ending movies before advancing to results (phase 13) or leaving the game (phase 15).
   File 1 only. */
void GamePhase_ScenarioEndOnline(void) {
    GameState *g = &gGame;

    switch (gGame.step) {
    case 0:
#ifdef VERSION_F1_US
        /* The US discs wait here until what is still to be sent has gone, unless the line is down, and then make
           the session call that the Japanese disc makes where this phase is entered. */
        if (D_0048C029[0] >= 0 && count_pending_send_bytes() != 0) {
            break;
        }
        route_session_op_810AC0_or_812B80();
#endif
        gOptions.scenario = gBootInfo[3];
        if (D_0048C029[0] < 0) {
            if ((s8)g->unk_C8[1] == -2) {
                clear_frame_callbacks();
                g->step = 3;
                break;
            }
        } else {
            func_008244F0(2);
        }
        if (g->unkA6 != 0 && g->unkA7 != 0) {
            clear_frame_callbacks();
            g->step = 3;
            break;
        }
        clear_frame_callbacks();
        switch (gOptions.scenario) {
        case 0x29:
            g->step = 13;
            stop_three_stream_channels();
            return;
        case 0x23:
            g->step = 6;
            stop_three_stream_channels();
            break;
        default:
            g->timer = 30;
            g->step = 11;
            break;
        }
        break;
    case 1:
        if (LevelFade_IsDone() != 0) {
            set_background_colour(0);
            g->step++;
        }
        break;
    case 2:
        flSndAllStop();
        stop_three_stream_channels();
        func_003419C0();
        GamePhase_Enter(13);
        break;
    case 3:
        if (D_0048C029[0] < 0) {
            ErrorPicture_Load();
            g->timer = 150;
            g->step = 9;
            AreaFade_Start(10);
        } else {
            gGame.msgCount = 1;
            Movie_PlayGameOver();
            g->timer = 150;
            g->step++;
        }
        break;
    case 4:
        g->timer--;
        if (Movie_GetState() == 2 || g->timer <= 0) {
            restore_channel_level_and_unpause(1);
            AreaFade_ResetAndClearPause();
            g->timer = 0;
            g->step++;
        }
        break;
    case 5:
        if (Movie_IsRunning() == 0) {
            Movie_Destroy();
            g->timer = 30;
            g->step = 11;
        } else if (gCtrl[0] & 0x8000) {
            stop_three_stream_channels();
            gOptions.unk3C = 0;
            Movie_Destroy();
            g->timer = 30;
            g->step = 11;
        }
        break;
    case 6:
        Movie_PlayContinue();
        g->timer = 150;
        AreaFade_ResetAndClearPause();
        g->step++;
        break;
    case 7:
        g->timer--;
        if (Movie_GetState() == 2 || g->timer <= 0) {
            restore_channel_level_and_unpause(1);
            g->timer = 0;
            g->step++;
        }
        break;
    case 8:
        if (Movie_IsRunning() == 0) {
            Movie_Destroy();
            g->timer = 30;
            g->step = 11;
        } else if (gCtrl[0] & 0x8000) {
            stop_three_stream_channels();
            gOptions.unk3C = 0;
            Movie_Destroy();
            g->timer = 30;
            g->step = 11;
        }
        break;
    case 9:
        if (g->timer != 0) {
            g->timer--;
        }
        if (g->timer < 31 && ((gCtrl[0] & 0xFFF0) || g->timer == 0)) {
            g->step++;
            AreaFade_Start(9);
            g->timer = 10;
        }
        ErrorPicture_Draw();
        break;
    case 10:
        if (--g->timer == 0) {
            ErrorPicture_Release();
            g->step++;
        } else {
            ErrorPicture_Draw();
        }
        break;
    case 11:
        if (--g->timer <= 0) {
            flSndAllStop();
            stop_three_stream_channels();
            func_003419C0();
            g->timer = 0;
            g->step++;
        }
        break;
    case 12:
        if (D_0048C029[0] == -2) {
            LevelFade_Stop();
            AreaFade_ResetAndClearPause();
            Backdrop_Init(0);
            Letterbox_Start(1, 1);
            func_001CFC50();
            GamePhase_Enter(15);
        } else {
            GamePhase_Enter(13);
        }
        break;
    case 13:
        prepare_stream_channel_afs_start(1, 0, (s32)D_0070A7D0, 0);
        g->timer = 150;
        g->step++;
        /* fallthrough */
    case 14:
        g->timer--;
        if (query_stream_channel_start_ready(1) != 0 || g->timer == 0) {
            Movie_PlayEnding(0);
            g->timer = 150;
            g->step++;
        }
        break;
    case 15:
        g->timer--;
        if (Movie_GetState() == 2 || g->timer == 0) {
            conditionally_release_stream_start_wait(1);
            g->step++;
        }
        break;
    case 16:
        if (Movie_IsRunning() == 0) {
            gOptions.unk3C = 0;
            Movie_Destroy();
            g->timer = 10;
            g->step++;
        } else if (gCtrl[0] & 0x8000) {
            stop_three_stream_channels();
            gOptions.unk3C = 0;
            Movie_Destroy();
            g->timer = 10;
            g->step++;
        }
        break;
    case 17:
        if (--g->timer == 0) {
            prepare_stream_channel_afs_start(1, 0, (s32)D_0070A7F0, 0);
            g->timer = 150;
            g->step++;
        }
        break;
    case 18:
        if (--g->timer == 0) {
            Movie_PlayEnding(1);
            g->timer = 150;
            g->step++;
        }
        break;
    case 19:
        g->timer--;
        if (Movie_GetState() == 2 || g->timer == 0) {
            conditionally_release_stream_start_wait(1);
            g->step++;
        }
        break;
    case 20:
        if (Movie_IsRunning() == 0) {
            gOptions.unk3C = 0;
            Movie_Destroy();
            g->timer = 30;
            g->step = 11;
        } else if (gCtrl[0] & 0x8000) {
            gOptions.unk3C = 0;
            Movie_Destroy();
            g->timer = 30;
            g->step = 11;
        }
        break;
    }
}
#endif

