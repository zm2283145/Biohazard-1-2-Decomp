/* BOTH GAMES | engine > drawing > fade.c */
/* The covers drawn over the picture, five in all. They are stepped once a frame from the task loop and drawn when the
   frame's overlays are drawn:
   - the full-screen fade (gFullscreenFade): one colour over the whole screen, its alpha stepping up or down, used
     for the black-outs;
   - the area fade (gAlphaFade): a colour whose alpha moves toward a target inside a rectangle of the gFadeAreas table;
   - the letterbox bars: a bar at the top and one at the bottom of the screen, fading in or out;
   - the backdrop: the rectangle behind messages, in the colour the message's colour keys give;
   - the level fade (gLevelFade): a second full-screen cover, driven by a float level, that the room changes use.
   Rectangles are drawn by Sprite2D_DrawRectScreen in 640x448 screen coordinates. */
#include "common.h"
#include "capcom/render_state.h"
#include "options.h"
#include "task.h"
#include "sce.h"
#include "ps2mem.h"
#include "message.h"
#include "sprite2d.h"

/* The full-screen fade: the cover's level goes between 0 and 1 by speed each frame, and its alpha is level * 255. */
typedef struct {
    u8 state;       /* 0x00: 0 idle, 1 fading, 2 done (the cover is fully opaque) */
    u8 pad1[3];
    s32 toColour;   /* 0x04: 0: the cover starts opaque and fades away, so the picture appears; else: the picture
                       fades to the colour */
    s32 unk8;       /* 0x08: set to frames + 1; nothing in this file reads it */
    u32 color;      /* 0x0C */
    u8 alpha;       /* 0x10 */
    u8 pad11[3];
    f32 level;      /* 0x14 */
    f32 speed;      /* 0x18 */
} Fade;

extern Fade gFullscreenFade;

typedef struct {
    u8 unk0;
    u8 colorIndex;  /* 0x01 */
    u8 pad2[2];
    s16 x;          /* 0x04 */
    s16 y;
    s16 w;
    s16 h;
    u8 from;        /* 0x0C: alpha */
    u8 to;          /* 0x0D */
    s16 frames;     /* 0x0E */
} FadeArea;

/* The area fade: a colour whose alpha (top byte) moves toward the target area's by step each frame. */
typedef struct {
    u8 state;       /* 0x00: 0 idle, 1 running */
    u8 pad1[3];
    s16 active;     /* 0x04 */
    s16 mode;       /* 0x06: 1 alpha falls to the target, 2 rises */
    u8 pad8[4];
    u32 color;      /* 0x0C */
    s16 step;       /* 0x10 */
    s16 frames;     /* 0x12 */
    FadeArea *target; /* 0x14 */
} AlphaFade;

extern AlphaFade gAlphaFade;
void Loading_Request(void);
void flSetRenderState(s32 cmd, u32 arg);
s32 disabled_feature_query_zero(s32 id);
void set_blend_mode(s32 a, s32 b);
s32 Sprite2D_DrawRectScreen(Rect2D *r);
s32 Sprite2D_FillScreenRect(u8 mode, u32 c);
s32 Render_ApplyState(u8 cmd, u32 arg);
extern FadeArea gFadeAreas[];
extern u32 gFadeColours[2];       /* fade colours */
void clear_fullscreen_fade(void);

/* The letterbox bars (top and bottom), fading in or out. */
typedef struct {
    u8 mode;            /* 0x00: 0 idle, 1 fading in, 2 fading out */
    s32 timer;          /* 0x04 */
    s32 duration;       /* 0x08 */
    Rect2D top;         /* 0x0C: top bar */
    Rect2D bottom;      /* 0x18 */
} Letterbox;

extern Letterbox gLetterbox;
void Letterbox_SetBars(s32 top, s32 bottom);

/* The level fade: a full-screen cover whose alpha is a float level between 0 and 1. */
typedef struct {
    u8 mode;            /* 0x00: 0 idle, 1 level rising to 1, 2 level falling to 0, 99 (LEVEL_FADE_DONE) finished */
    s32 wait;           /* 0x04: 0 nothing to draw, 1 and 2 fading, 99 (LEVEL_FADE_DONE) finished */
    u32 color;          /* 0x08 */
    f32 level;          /* 0x0C */
    f32 step;           /* 0x10 */
    Rect2D rect;        /* 0x14: the screen; its colour is the fade's with the level as alpha */
} LevelFade;

/* Both the mode and the wait of the level fade hold this when it has reached its end. */
#define LEVEL_FADE_DONE 99

extern LevelFade gLevelFade;
extern Rect2D gBackdropRect;
s32 disabled_feature_query_zero(s32 slot);
void LevelFade_Draw(void);
extern u8 gBackdrop[0x18];     /* the message backdrop's state (the rectangle at +0xC) */
extern MsgAction *D_0023BD40;   /* the message backdrop's colour now (a kind-2 message action) */
void Backdrop_UpdateColour(void);

#ifdef VERSION_F2
FadeArea gFadeAreas[10] = {
    { 0, 0, { 4, 5 }, 0, 0, 640, 480, 0, 0xA0, 1000 },
    { 0, 0, { 4, 5 }, 0, 0, 640, 480, 0xA0, 0xFF, 200 },
    { 0, 0, { 4, 5 }, 0, 0, 640, 480, 0, 0xFF, 32 },
    { 0, 1, { 4, 5 }, 0, 0, 640, 480, 0xFF, 0, 8 },
    { 0, 0, { 4, 5 }, 0, 0, 640, 480, 0, 0xFF, 64 },
    { 0, 0, { 4, 5 }, 0, 0, 640, 480, 0xFF, 0, 32 },
    { 0, 0, { 4, 5 }, 0, 0, 640, 480, 0, 0xFF, 16 },
    { 0, 0, { 4, 5 }, 0, 0, 640, 480, 0xFF, 0, 16 },
    { 0, 0, { 4, 5 }, 0, 0, 640, 480, 0, 0xFF, 8 },
    { 0, 0, { 4, 5 }, 0, 0, 640, 480, 0xFF, 0, 8 },
};
#else
FadeArea gFadeAreas[10] = {
    { 0, 0, { 4, 5 }, 0, 0, 640, 480, 0, 0xA0, 1000 },
    { 0, 0, { 4, 5 }, 0, 0, 640, 480, 0xA0, 0xFF, 200 },
    { 0, 0, { 4, 5 }, 0, 0, 640, 480, 0, 0xFF, 32 },
    { 0, 1, { 4, 5 }, 0, 0, 640, 480, 0xFF, 0, 4 },
    { 0, 0, { 4, 5 }, 0, 0, 640, 480, 0, 0xFF, 64 },
    { 0, 0, { 4, 5 }, 0, 0, 640, 480, 0xFF, 0, 32 },
    { 0, 0, { 4, 5 }, 0, 0, 640, 480, 0, 0xFF, 16 },
    { 0, 0, { 4, 5 }, 0, 0, 640, 480, 0xFF, 0, 16 },
    { 0, 0, { 4, 5 }, 0, 0, 640, 480, 0, 0xFF, 8 },
    { 0, 0, { 4, 5 }, 0, 0, 640, 480, 0xFF, 0, 8 },
};
#endif

u32 gFadeColours[2] = {
    0xFF000000U, 0xFFFFFFFFU,
};

/* Steps the full-screen fade's level down (the cover fades away) or up (the picture fades to the colour) each frame and
   updates its alpha. At the top it stops with the cover opaque (state 2); at the bottom it goes idle.
   Both games. */
void FullFade_Step(void) {
    Fade *f = &gFullscreenFade;

    switch (gFullscreenFade.state) {
    case 0:
        break;
    case 1:
        if (f->toColour == 0) {
            if ((f->level -= f->speed) <= 0.0f) {
                f->state = 0;
                f->level = 0.0f;
            }
            f->alpha = 255.0f * f->level;
        } else {
            if (!((f->level += f->speed) < 1.0f)) {
                f->state = 2;
                f->level = 1.0f;
            }
            f->alpha = 255.0f * f->level;
        }
        break;
    case 2:
        break;
    }
}

/* match: built at optimization level 4 while the rest of the file is at level 3 (12 words differ without it). */
#pragma push
#pragma optimization_level 4
/* Steps the full-screen fade, then the area fade: its alpha moves by step toward the target area's, and it ends when it
   arrives (mode 1) or goes on holding the target alpha (mode 2).
   Both games. */
void Fade_StepFullAndArea(void) {
    AlphaFade *f = &gAlphaFade;
    s32 a;

    FullFade_Step();
    switch (gAlphaFade.state) {
    case 0:
        if (f->active == 0) {
            break;
        }
        f->state++;
    case 1:
        if (f->active == 0) {
            f->state = 0;
            f->target = NULL;
            break;
        }
        switch (f->mode) {
        case 0:
            f->active = 0;
            break;
        case 1:
            a = (f->color & 0xFF000000) >> 24;
            if (a != f->target->to) {
                a += f->step;
                if (a < f->target->to) {
                    a = f->target->to;
                }
                f->color = (a << 24) | (f->color & 0xFFFFFF);
            } else {
                f->active = 0;
            }
            break;
        case 2:
            a = (f->color & 0xFF000000) >> 24;
            if (a != f->target->to) {
                a += f->step;
                if (f->target->to < a) {
                    a = f->target->to;
                }
                f->color = (a << 24) | (f->color & 0xFFFFFF);
            }
            break;
        }
        break;
    }
}
#pragma pop

/* Queues the screen-clear rectangle (colour 0, mode 0: it clears the depth buffer), then, unless the feature is off or
   the full-screen fade is idle, draws a rectangle of the fade's colour over the whole screen with the fade's alpha.
   File 1 only. */
void FullFade_ClearAndDraw(void) {
    Fade *f = &gFullscreenFade;
    Rect2D r;

    flSetRenderState(RS_ZWRITE, 1);
    Sprite2D_FillScreenRect(0, 0);
    Render_ApplyState(RS_ZWRITE, 0);
    if (disabled_feature_query_zero(0x58) == 0 && f->state != 0) {
        Render_ApplyState(RS_ALPHA_TEST, RS_CMP_NOTEQUAL);
        Render_ApplyState(RS_ALPHA_REF, 0);
        set_blend_mode(4, 5);
        r.x0 = 0;
        r.x1 = 640;
        r.y0 = 0;
        r.y1 = 448;
        r.color = (f->color & 0xFFFFFF) | (f->alpha << 24);
        Sprite2D_DrawRectScreen(&r);
    }
}

/* Whether the full-screen fade is in its running state (1).
   Both games. */
s32 FullFade_IsRunning(void) {
    return gFullscreenFade.state == 1;
}

/* The brightness option: above 0x80 the screen is brightened (added white), below it darkened.
   File 1 only. */
void Brightness_DrawTint(void) {
    u32 b = gOptions.brightness;
    s32 c;
    Rect2D r;

    if (b == 0x80) {
        return;
    }
    if (b > 0x80) {
        set_blend_mode(4, 1);
        b -= 0x80;
        c = 0xFF;
    } else {
        set_blend_mode(4, 5);
        c = 0;
        b = 0x80 - b;
        b *= 2;
    }
    r.x1 = 640;
    r.y0 = 0;
    r.y1 = 448;
    r.x0 = 0;
    r.color = c | (c << 8 | (b << 24 | c << 16));
    flSetRenderState(RS_ALPHA_TEST, RS_CMP_NOTEQUAL);
    flSetRenderState(RS_ALPHA_REF, 0);
    flSetRenderState(RS_ZWRITE, 0);
    Sprite2D_DrawRectScreen(&r);
}

/* The frame's screen effects: the full-screen fade (outside the game only), then the area fade over its rectangle.
   File 1 only. */
void Fade_DrawFullAndArea(void) {
    AlphaFade *f = &gAlphaFade;
    Rect2D r;

    if (gOptions.inGame == 0) {
        FullFade_ClearAndDraw();
    }
    Loading_Request();
    flSetRenderState(RS_ALPHA_TEST, RS_CMP_NOTEQUAL);
    flSetRenderState(RS_ALPHA_REF, 0);
    flSetRenderState(RS_ZWRITE, 0);
    if (disabled_feature_query_zero(0x58) == 0 && f->active != 0) {
        set_blend_mode(4, 5);
        r.x0 = f->target->x;
        r.y0 = f->target->y;
        r.x1 = r.x0 + f->target->w;
        r.y1 = r.y0 + f->target->h;
        r.color = f->color;
        Sprite2D_DrawRectScreen(&r);
    }
}

/* Starts area fade `id` (1-based, an index into gFadeAreas): the colour's alpha goes from the area's `from` to its `to`
   over its `frames`, in the colour gFadeColours picks for the area.
   Both games. */
void AreaFade_Start(s32 id) {
    AlphaFade *f;
    FadeArea *a;
    u8 from;
    u8 to;

    f = &gAlphaFade;
    gAlphaFade.active = id;
    a = &gFadeAreas[id - 1];
    gAlphaFade.target = a;
    from = a->from;
    to = a->to;
    if (to < from) {
        f->mode = 1;
        f->step = from - to;
    } else {
        f->mode = 2;
        f->step = to - from;
    }
    f->frames = a->frames;
    f->step = f->step / f->frames;
    if (f->mode == 1) {
        f->step = -f->step;
    }
    f->color = ((from & 0xFF) << 24) | (gFadeColours[a->colorIndex] & 0xFFFFFF);
}

/* Resets the area fade to idle with no target, then clears the pause work. It leaves the full-screen fade alone.
   Both games. */
void AreaFade_ResetAndClearPause(void) {
    gAlphaFade.state = 0;
    gAlphaFade.active = 0;
    gAlphaFade.mode = 0;
    gAlphaFade.target = NULL;
    gAlphaFade.frames = 0;
    clear_fullscreen_fade();
}

/* Task: each frame moves the black letterbox bars' alpha up (mode 1) or down (mode 2) over their set duration. On its
   first run it only clears the bars' state and sets bars 64 high.
   Both games. */
void Letterbox_Update(Task *t) {
    s32 a;

    if (t->step == 0) {
        t->step++;
        memset(&gLetterbox, 0, sizeof(Letterbox));
        Letterbox_SetBars(64, 64);
        return;
    }
    switch (gLetterbox.mode) {
    case 0:
        break;
    case 2:
        if (gLetterbox.timer > 0) {
            gLetterbox.timer--;
        }
        if (gLetterbox.timer == 0) {
            gLetterbox.mode = 0;
            break;
        }
        a = gLetterbox.timer * 255 / gLetterbox.duration;
        gLetterbox.top.color &= 0xFFFFFF;
        gLetterbox.top.color |= (a & 0xFF) << 24;
        gLetterbox.bottom.color = gLetterbox.top.color;
        break;
    case 1:
        if (gLetterbox.timer > 0) {
            gLetterbox.timer--;
        }
        a = (gLetterbox.duration - gLetterbox.timer) * 255 / gLetterbox.duration;
        gLetterbox.top.color &= 0xFFFFFF;
        gLetterbox.top.color |= (a & 0xFF) << 24;
        gLetterbox.bottom.color = gLetterbox.top.color;
        break;
    }
}

/* match: setting each rectangle through this inline loads 640 before the first store, as the original does;
   written out, the constant is loaded later.
   Both games. */
static inline void SetRect(Rect2D *r, s32 x0, s32 y0, s32 x1, s32 y1) {
    r->y1 = y1;
    r->y0 = y0;
    r->x0 = x0;
    r->x1 = x1;
}

/* Bars of these heights at the top and bottom of the 640x448 screen.
   Both games. */
void Letterbox_SetBars(s32 top, s32 bottom) {
    SetRect(&gLetterbox.top, 0, 0, 640, top);
    SetRect(&gLetterbox.bottom, 0, 448 - bottom, 640, 448);
}

/* Starts the bars: they fade in over `frames` (out == 0) or fade out (out != 0).
   Both games. */
void Letterbox_Start(s32 frames, s32 out) {
    gLetterbox.timer = frames;
    gLetterbox.duration = frames;
    gLetterbox.top.color = 0;
    gLetterbox.bottom.color = 0;
    gLetterbox.mode = out == 0 ? 1 : 2;
}

/* Task: each frame moves the level fade's level by its step, toward 1.0 (mode 1) or 0.0 (mode 2). On arriving it sets
   LEVEL_FADE_DONE (at 1.0 the cover stays up until it is cleared; at 0.0 it goes idle). On its first run it only
   clears the state and sets the rectangle to the screen.
   Both games. */
void LevelFade_Update(Task *t) {
    if (t->step == 0) {
        t->step = 1;
        memset(&gLevelFade, 0, sizeof(LevelFade));
        gLevelFade.rect.x0 = 0;
        gLevelFade.rect.x1 = 640;
        gLevelFade.rect.y1 = 480;
        gLevelFade.rect.y0 = 0;
        return;
    }
    switch (gLevelFade.mode) {
    case 0:
        break;
    case 1:
        gLevelFade.level += gLevelFade.step;
        if (!(gLevelFade.level <= 1.0f)) {
            gLevelFade.level = 1.0f;
            gLevelFade.mode = LEVEL_FADE_DONE;
            gLevelFade.wait = LEVEL_FADE_DONE;
        }
        break;
    case 2:
        gLevelFade.level += gLevelFade.step;
        if (gLevelFade.level < 0.0f) {
            gLevelFade.level = 0.0f;
            gLevelFade.wait = LEVEL_FADE_DONE;
            gLevelFade.mode = 0;
        }
        break;
    default:
        if (gLevelFade.wait == 0) {
            gLevelFade.mode = 0;
        }
        break;
    }
}

/* Fades the picture out to the colour: the level rises from 0 to 1 over `frames` (halved at double rate), so the cover
   grows. The rooms call it when leaving. A fade already running goes on from its level.
   Both games. */
s32 LevelFade_ToColour(s16 frames, u32 color) {
    LevelFade *f = &gLevelFade;

    if (gLevelFade.mode != 2 && gLevelFade.mode != 1) {
        f->level = 0.0f;
    }
    frames = frames >> gOptions.halfRate;
    if (frames == 0) {
        frames = 1;
    }
    f->color = color;
    f->step = 1.0f / frames;
    gLevelFade.mode = 1;
    gLevelFade.wait = 1;
    return 1;
}

/* Fades the picture in from the colour: the level falls from 1 to 0 over `frames` (halved at double rate), so the cover
   goes. The rooms call it after loading. A fade already running goes on from its level.
   Both games. */
s32 LevelFade_FromColour(s16 frames, u32 color) {
    LevelFade *f = &gLevelFade;

    if (gLevelFade.mode != 2 && gLevelFade.mode != 1) {
        f->level = 1.0f;
    }
    f->color = color;
    frames = frames >> gOptions.halfRate;
    if (frames == 0) {
        frames = 1;
    }
    f->step = -1.0f / frames;
    gLevelFade.mode = 2;
    gLevelFade.wait = 2;
    return 1;
}

/* Stops the level fade at once and clears its wait.
   Both games. */
void LevelFade_Stop(void) {
    gLevelFade.mode = 0;
    gLevelFade.wait = 0;
}

/* Whether the level fade has reached its end (its wait is LEVEL_FADE_DONE).
   File 1 only. */
s32 LevelFade_IsDone(void) {
    return gLevelFade.wait == LEVEL_FADE_DONE;
}

/* Drawing the fades. */

/* Remembers a message action of kind 2 (a colour key) as the one the backdrop's colour starts from; other kinds are
   ignored.
   Both games. */
void Backdrop_RememberColourKey(MsgAction *e) {
    if (e->kind == 2) {
        D_0023BD40 = e;
    }
}

/* The backdrop's colour: blended toward the next kind-2 action's by the time between them.
   Both games. */
void Backdrop_UpdateColour(void) {
    MsgAction *k = D_0023BD40;
    MsgAction *n;
    MsgAction *next;
    s32 i;
    s32 d;
    s32 t0;
    f32 f;

    if (k == NULL) {
        return;
    }
    i = 1;
    do {
        n = &k[i];
        if (n->kind == 2) {
            if (n->time != 0xFFFF && k->time < n->time) {
                next = n;
            } else {
                next = NULL;
            }
            goto found;
        }
    } while (++i <= 32);
#ifdef VERSION_F2
    next = NULL; /* File 2 uses the key's own colour when no next key follows; File 1 keeps the last colour */
#else
    return;
#endif
found:
    if (next == NULL) {
        gBackdropRect.color = (k->bits[3] << 24) | (k->bits[0] << 16) | (k->bits[1] << 8) | k->bits[2];
        return;
    }
    t0 = k->time / 2;
    d = next->time / 2 - t0;
    if (d == 0) {
        f = 1.0f;
    } else {
        f = (f32)(gMsgWork.frames / 2 - t0) / (f32)d;
    }
    gBackdropRect.color = ((s32)(k->bits[3] + f * (next->bits[3] - (f32)k->bits[3])) << 24) |
                          ((s32)(k->bits[0] + f * (next->bits[0] - (f32)k->bits[0])) << 16) |
                          ((s32)(k->bits[1] + f * (next->bits[1] - (f32)k->bits[1])) << 8) |
                          (s32)(k->bits[2] + f * (next->bits[2] - (f32)k->bits[2]));
}

/* Clears the backdrop and sets it up as a 640x480 rectangle of this colour with no colour key. It does not set the
   flag that lets it be drawn (see Backdrop draw).
   Both games. */
void Backdrop_Init(u32 color) {
    memset(gBackdrop, 0, sizeof(gBackdrop));
    gBackdropRect.color = color;
    D_0023BD40 = NULL;
    gBackdropRect.x1 = 640;
    gBackdropRect.y1 = 480;
    gBackdropRect.x0 = 0;
    gBackdropRect.y0 = 0;
}

#ifdef VERSION_F2
extern u8 D_48BF88[];
void draw_fade_overlay(void);   /* File 2's full-screen overlay, which differs */
/* Draws, unless the feature is off: the backdrop rectangle (when the game is running, the byte at 0x48BF88 is set and
   its colour is not transparent), the letterbox bars (when they are up), then the level fade. File 2 sets the blend
   family too, and draws its own level fade.
   File 2 only. */
void Backdrop_DrawBarsAndFade(void) {
    if (disabled_feature_query_zero(0x58) != 0) {
        return;
    }
    if (gOptions.inGame != 0 && *(s8 *)D_48BF88 != 0 && (gBackdropRect.color & 0xFF000000)) {
        flSetRenderState(RS_BLEND_OP, 0);
        flSetRenderState(RS_ALPHA_TEST, RS_CMP_NOTEQUAL);
        flSetRenderState(RS_ALPHA_REF, 0);
        flSetRenderState(RS_ZWRITE, 0);
        set_blend_mode(4, 5);
        Sprite2D_DrawRectScreen(&gBackdropRect);
    }
    if (gLetterbox.mode != 0) {
        flSetRenderState(RS_BLEND_OP, 0);
        flSetRenderState(RS_ALPHA_TEST, RS_CMP_NOTEQUAL);
        flSetRenderState(RS_ALPHA_REF, 0);
        flSetRenderState(RS_ZWRITE, 0);
        set_blend_mode(4, 5);
        Sprite2D_DrawRectScreen(&gLetterbox.top);
        Sprite2D_DrawRectScreen(&gLetterbox.bottom);
    }
    draw_fade_overlay();
}
#else
extern u8 D_48BF88[];

/* Draws, unless the feature is off: the backdrop rectangle (when the game is running, the byte at 0x48BF88 is set and
   its colour is not transparent), the letterbox bars (when they are up), then the level fade.
   File 1 only. */
void Backdrop_DrawBarsAndFade(void) {
    if (disabled_feature_query_zero(0x58) != 0) {
        return;
    }
    if (gOptions.inGame != 0 && *(s8 *)D_48BF88 != 0 && (gBackdropRect.color & 0xFF000000)) {
        flSetRenderState(RS_ZWRITE, 0);
        set_blend_mode(4, 5);
        flSetRenderState(RS_BLEND, RS_BLEND_ALPHA);
        Sprite2D_DrawRectScreen(&gBackdropRect);
    }
    if (gLetterbox.mode != 0) {
        flSetRenderState(RS_ZWRITE, 0);
        set_blend_mode(4, 5);
        flSetRenderState(RS_BLEND, RS_BLEND_ALPHA);
        Sprite2D_DrawRectScreen(&gLetterbox.top);
        Sprite2D_DrawRectScreen(&gLetterbox.bottom);
    }
    LevelFade_Draw();
}
#endif

/* Draws the level fade's cover over the screen in its colour, with the level as the alpha, when it has a wait set
   and the level is not zero.
   File 1 only. */
void LevelFade_Draw(void) {
    LevelFade *f = &gLevelFade;
    u32 a;

    if (disabled_feature_query_zero(0x58) == 0 && gLevelFade.wait != 0) {
        a = 255.0f * f->level;
        if (a != 0) {
            flSetRenderState(RS_ZWRITE, 0);
            f->rect.color = (f->color & 0xFFFFFF) | ((a & 0xFF) << 24);
            set_blend_mode(4, 5);
            flSetRenderState(RS_BLEND, RS_BLEND_ALPHA);
            Sprite2D_DrawRectScreen(&gLevelFade.rect);
        }
    }
}

/* Starts the full-screen fade over `frames` steps in `color`. toColour == 0: the cover starts fully opaque and fades
   away, so the picture appears; otherwise the cover starts clear and the picture fades to the colour.
   Both games. */
void FullFade_Start(s32 toColour, u32 color, s32 frames) {
    Fade *f = &gFullscreenFade;

    if (toColour == 0) {
        f->state = 1;
        f->toColour = toColour;
        f->color = color;
        f->unk8 = frames + 1;
        f->alpha = 0xFF;
        f->level = 1.0f;
        f->speed = 1.0f / (f32)frames;
    } else {
        f->state = 1;
        f->toColour = toColour;
        f->color = color;
        f->unk8 = frames + 1;
        f->alpha = 0;
        f->level = 0.0f;
        f->speed = 1.0f / (f32)frames;
    }
}
