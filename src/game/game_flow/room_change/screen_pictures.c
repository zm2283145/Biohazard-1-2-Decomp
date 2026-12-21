// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > game flow > room change > screen_pictures.c */
/* The sprites and pictures that the results, save notice and error screens draw. */

#include "common.h"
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

extern SpritePicW D_006D8F80[];
extern Entry358F00 D_00358F00[];        /* ends with id 999 */
extern char D_0070AC40[];
extern SpriteQuad D_006D8F60;
extern u8 D_006D9A78[];
extern ScreenSprite D_006D9A60[];
extern SpritePicW D_006D98F0[];
extern char D_0070A7A0[];
void flSetRenderState(s32 cmd, u32 arg);
s32 Sprite2D_DrawTexRectScreen();
s32 Sprite2D_DrawRectScreen();
void RoomChange_DrawSprites(void *pic, SpriteAt *at, s32 n, u32 color, s32 a);
void func_001CFC50(void);

/* match: this function and its neighbours were built with size optimisation off (the default here is on). */
#pragma push
#pragma optimize_for_size off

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
   Both games. */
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
