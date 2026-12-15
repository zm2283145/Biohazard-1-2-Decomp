/* BOTH GAMES | engine > drawing > fade.c */
/* Screen fades. */
#include "common.h"
#include "options.h"
#include "task.h"
#include "sce.h"
#include "ps2mem.h"
#include "message.h"
#include "sprite2d.h"

/* A fade to or from black: level goes 0..1 by speed each frame, alpha is level * 255. */
typedef struct {
    u8 state;       /* 0x00: 0 idle, 1 fading, 2 done (black) */
    u8 pad1[3];
    s32 fadeIn;     /* 0x04: 0 out (level falls), else in (level rises) */
    s32 unk8;       /* 0x08 */
    u32 color;      /* 0x0C */
    u8 alpha;       /* 0x10 */
    u8 pad11[3];
    f32 level;      /* 0x14 */
    f32 speed;      /* 0x18 */
} Fade;

extern Fade D_002F8800;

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

/* A colour whose alpha (top byte) moves toward a target's by step each frame. */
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

extern AlphaFade D_002F8820;
void Loading_Request(void);
void flSetRenderState(s32 cmd, u32 arg);
s32 disabled_feature_query_zero(s32 id);
void publish_combined_render_mode(s32 a, s32 b);
s32 net_flps0004(Rect2D *r);
s32 emit_full_viewport_color_packet(u8 mode, u32 c);
s32 func_00195970(u8 cmd, u32 arg);
extern FadeArea D_002172A0[];
extern u32 D_00239FA8[2];       /* fade colours */
void clear_pause_work__Fv(void);

/* Letterbox bars (top and bottom), fading in or out. */
typedef struct {
    u8 mode;            /* 0x00: 0 idle, 1 fading in, 2 fading out */
    s32 timer;          /* 0x04 */
    s32 duration;       /* 0x08 */
    Rect2D top;         /* 0x0C: top bar */
    Rect2D bottom;      /* 0x18 */
} Letterbox;

extern Letterbox D_002F8860;
void set_letterbox_rects(s32 top, s32 bottom);

/* A full-screen fade with a float level. */
typedef struct {
    u8 mode;            /* 0x00: 1 rising, 2 falling, 0x63 done */
    s32 wait;           /* 0x04 */
    u32 color;          /* 0x08 */
    f32 level;          /* 0x0C */
    f32 step;           /* 0x10 */
    Rect2D rect;        /* 0x14: the screen; its colour is the fade's with the level as alpha */
} LevelFade;

extern LevelFade D_002F8890;
extern Rect2D D_002F884C;
s32 disabled_feature_query_zero(s32 slot);
void draw_fullscreen_overlay(void);
extern u8 D_002F8840[0x18];     /* the message backdrop's state (the rectangle at +0xC) */
extern MsgAction *D_0023BD40;   /* the message backdrop's colour now (a kind-2 message action) */
void func_001BA180(void);

/* Steps the full-screen fade's level up or down each frame and updates its alpha. */
void advance_fullscreen_fade(void) {
    Fade *f = &D_002F8800;

    switch (D_002F8800.state) {
    case 0:
        break;
    case 1:
        if (f->fadeIn == 0) {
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

#pragma push
#pragma optimization_level 4
/* Steps the full-screen fade and the alpha fade of its target. */
void advance_both_fades(void) {
    AlphaFade *f = &D_002F8820;
    s32 a;

    advance_fullscreen_fade();
    switch (D_002F8820.state) {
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

/* Draw the fade to black over the whole screen. */
void draw_active_fullscreen_fade_rectangle(void) {
    Fade *f = &D_002F8800;
    Rect2D r;

    flSetRenderState(0x6C, 1);
    emit_full_viewport_color_packet(0, 0);
    func_00195970(0x6C, 0);
    if (disabled_feature_query_zero(0x58) == 0 && f->state != 0) {
        func_00195970(0x5F, 5);
        func_00195970(0x60, 0);
        publish_combined_render_mode(4, 5);
        r.x0 = 0;
        r.x1 = 640;
        r.y0 = 0;
        r.y1 = 448;
        r.color = (f->color & 0xFFFFFF) | (f->alpha << 24);
        net_flps0004(&r);
    }
}

/* Whether the full-screen fade is in its running state (1). */
s32 is_fullscreen_fade_advancing(void) {
    return D_002F8800.state == 1;
}

/* The brightness option: above 0x80 the screen is brightened (added white), below it darkened. */
void draw_brightness_tint(void) {
    u32 b = D_00306590.brightness;
    s32 c;
    Rect2D r;

    if (b == 0x80) {
        return;
    }
    if (b > 0x80) {
        publish_combined_render_mode(4, 1);
        b -= 0x80;
        c = 0xFF;
    } else {
        publish_combined_render_mode(4, 5);
        c = 0;
        b = 0x80 - b;
        b *= 2;
    }
    r.x1 = 640;
    r.y0 = 0;
    r.y1 = 448;
    r.x0 = 0;
    r.color = c | (c << 8 | (b << 24 | c << 16));
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    flSetRenderState(0x6C, 0);
    net_flps0004(&r);
}

/* The frame's screen effects: the fade to black, then the coloured fade over its area. */
void draw_screen_effects(void) {
    AlphaFade *f = &D_002F8820;
    Rect2D r;

    if (D_00306590.unk0 == 0) {
        draw_active_fullscreen_fade_rectangle();
    }
    Loading_Request();
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    flSetRenderState(0x6C, 0);
    if (disabled_feature_query_zero(0x58) == 0 && f->active != 0) {
        publish_combined_render_mode(4, 5);
        r.x0 = f->target->x;
        r.y0 = f->target->y;
        r.x1 = r.x0 + f->target->w;
        r.y1 = r.y0 + f->target->h;
        r.color = f->color;
        net_flps0004(&r);
    }
}

/* Start coloured fade `id` (1-based, D_002172A0). */
void func_001BA7A0(s32 id) {
    AlphaFade *f;
    FadeArea *a;
    u8 from;
    u8 to;

    f = &D_002F8820;
    D_002F8820.active = id;
    a = &D_002172A0[id - 1];
    D_002F8820.target = a;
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
    f->color = ((from & 0xFF) << 24) | (D_00239FA8[a->colorIndex] & 0xFFFFFF);
}

/* Stops the profile fade and clears the full-screen fade, then clears the pause work. */
void cancel_profile_fade_clear_fullscreen(void) {
    D_002F8820.state = 0;
    D_002F8820.active = 0;
    D_002F8820.mode = 0;
    D_002F8820.target = NULL;
    D_002F8820.frames = 0;
    clear_pause_work__Fv();
}

/* Task: each frame moves the black letterbox bars' alpha up or down over their set duration. */
void update_letterbox_bar_alpha(Task *t) {
    s32 a;

    if (t->step == 0) {
        t->step++;
        memset(&D_002F8860, 0, sizeof(Letterbox));
        set_letterbox_rects(0x40, 0x40);
        return;
    }
    switch (D_002F8860.mode) {
    case 0:
        break;
    case 2:
        if (D_002F8860.timer > 0) {
            D_002F8860.timer--;
        }
        if (D_002F8860.timer == 0) {
            D_002F8860.mode = 0;
            break;
        }
        a = D_002F8860.timer * 255 / D_002F8860.duration;
        D_002F8860.top.color &= 0xFFFFFF;
        D_002F8860.top.color |= (a & 0xFF) << 24;
        D_002F8860.bottom.color = D_002F8860.top.color;
        break;
    case 1:
        if (D_002F8860.timer > 0) {
            D_002F8860.timer--;
        }
        a = (D_002F8860.duration - D_002F8860.timer) * 255 / D_002F8860.duration;
        D_002F8860.top.color &= 0xFFFFFF;
        D_002F8860.top.color |= (a & 0xFF) << 24;
        D_002F8860.bottom.color = D_002F8860.top.color;
        break;
    }
}

/* match: setting each rectangle through this inline loads 640 before the first store, as the original does;
   written out, the constant is loaded later. */
static inline void SetRect(Rect2D *r, s32 x0, s32 y0, s32 x1, s32 y1) {
    r->y1 = y1;
    r->y0 = y0;
    r->x0 = x0;
    r->x1 = x1;
}

/* Bars of these heights at the top and bottom of the 640x448 screen. */
void set_letterbox_rects(s32 top, s32 bottom) {
    SetRect(&D_002F8860.top, 0, 0, 0x280, top);
    SetRect(&D_002F8860.bottom, 0, 0x1C0 - bottom, 0x280, 0x1C0);
}

/* The bars come in (out != 0: go) over frames. */
void start_letterbox_alpha_ramp(s32 frames, s32 out) {
    D_002F8860.timer = frames;
    D_002F8860.duration = frames;
    D_002F8860.top.color = 0;
    D_002F8860.bottom.color = 0;
    D_002F8860.mode = out == 0 ? 1 : 2;
}

/* Task: each frame moves the full-screen overlay's level toward 1.0 or 0.0 by its step, and ends the change when
   it gets there. */
void update_fullscreen_overlay_level(Task *t) {
    if (t->step == 0) {
        t->step = 1;
        memset(&D_002F8890, 0, sizeof(LevelFade));
        D_002F8890.rect.x0 = 0;
        D_002F8890.rect.x1 = 0x280;
        D_002F8890.rect.y1 = 0x1E0;
        D_002F8890.rect.y0 = 0;
        return;
    }
    switch (D_002F8890.mode) {
    case 0:
        break;
    case 1:
        D_002F8890.level += D_002F8890.step;
        if (!(D_002F8890.level <= 1.0f)) {
            D_002F8890.level = 1.0f;
            D_002F8890.mode = 0x63;
            D_002F8890.wait = 0x63;
        }
        break;
    case 2:
        D_002F8890.level += D_002F8890.step;
        if (D_002F8890.level < 0.0f) {
            D_002F8890.level = 0.0f;
            D_002F8890.wait = 0x63;
            D_002F8890.mode = 0;
        }
        break;
    default:
        if (D_002F8890.wait == 0) {
            D_002F8890.mode = 0;
        }
        break;
    }
}

/* Fades the screen in from color over frames (fewer at double speed). */
s32 start_float_overlay_rise(s16 frames, u32 color) {
    LevelFade *f = &D_002F8890;

    if (D_002F8890.mode != 2 && D_002F8890.mode != 1) {
        f->level = 0.0f;
    }
    frames = frames >> D_00306590.unkC;
    if (frames == 0) {
        frames = 1;
    }
    f->color = color;
    f->step = 1.0f / frames;
    D_002F8890.mode = 1;
    D_002F8890.wait = 1;
    return 1;
}

/* Fades the screen out to color over frames (fewer at double speed). */
s32 start_float_overlay_fall(s16 frames, u32 color) {
    LevelFade *f = &D_002F8890;

    if (D_002F8890.mode != 2 && D_002F8890.mode != 1) {
        f->level = 1.0f;
    }
    f->color = color;
    frames = frames >> D_00306590.unkC;
    if (frames == 0) {
        frames = 1;
    }
    f->step = -1.0f / frames;
    D_002F8890.mode = 2;
    D_002F8890.wait = 2;
    return 1;
}

/* Stops the full-screen overlay's change and clears its wait. */
void clear_float_overlay_state_and_status(void) {
    D_002F8890.mode = 0;
    D_002F8890.wait = 0;
}

/* Whether the fade is done. */
s32 test_float_overlay_status_equals_63(void) {
    return D_002F8890.wait == 0x63;
}

/* Drawing the fades. */

/* A kind-2 message action sets the backdrop's colour from now on. */
void publish_cutscene_color_track_type2(MsgAction *e) {
    if (e->kind == 2) {
        D_0023BD40 = e;
    }
}

/* The backdrop's colour: blended toward the next kind-2 action's by the time between them. */
#ifdef NON_MATCHING /* not matching, and not checked instruction by instruction: some offsets, constants or calls read
   differently from the original */
void func_001BA180(void) {
    MsgAction *n;
    s32 i;
    u32 t0;
    s32 d;
    f32 f;
    u32 c;

    if (D_0023BD40 == NULL) {
        return;
    }
    for (i = 1; i <= 32; i++) {
        n = &D_0023BD40[i];
        if (n->kind != 2) {
            continue;
        }
        if (n->time == 0xFFFF || D_0023BD40->time >= n->time) {
            n = NULL;
        }
        if (n == NULL) {
            c = D_0023BD40->bits[2] | (D_0023BD40->bits[1] << 8) | (D_0023BD40->bits[3] << 24) |
                (D_0023BD40->bits[0] << 16);
        } else {
            t0 = D_0023BD40->time >> 1;
            d = (n->time >> 1) - t0;
            if (d == 0) {
                f = 1.0f;
            } else {
                f = (f32)(D_0035FFD0.frames / 2 - t0) / (f32)d;
            }
            c = (s32)(D_0023BD40->bits[2] + f * (n->bits[2] - (f32)D_0023BD40->bits[2])) |
                ((s32)(D_0023BD40->bits[1] + f * (n->bits[1] - (f32)D_0023BD40->bits[1])) << 8) |
                ((s32)(D_0023BD40->bits[3] + f * (n->bits[3] - (f32)D_0023BD40->bits[3])) << 24) |
                ((s32)(D_0023BD40->bits[0] + f * (n->bits[0] - (f32)D_0023BD40->bits[0])) << 16);
        }
        D_002F884C.color = c;
        return;
    }
}
#endif

/* The full-screen rectangle behind messages, in this colour (drawn while D_0048BF60.unk28). */
void init_cutscene_fullscreen_color(u32 color) {
    memset(D_002F8840, 0, sizeof(D_002F8840));
    D_002F884C.color = color;
    D_0023BD40 = NULL;
    D_002F884C.x1 = 0x280;
    D_002F884C.y1 = 0x1E0;
    D_002F884C.x0 = 0;
    D_002F884C.y0 = 0;
}

#ifdef VERSION_F2
extern u8 D_48BF88[];
void draw_fade_overlay(void);   /* File 2's full-screen overlay, which differs */
/* Draws the screen-fade overlay blocks when the game is running and the fade colour is not transparent. */
void draw_gated_ui_overlay_blocks(void) {
    if (disabled_feature_query_zero(0x58) != 0) {
        return;
    }
    if (D_00306590.unk0 != 0 && *(s8 *)D_48BF88 != 0 && (D_002F884C.color & 0xFF000000)) {
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x6C, 0);
        publish_combined_render_mode(4, 5);
        net_flps0004(&D_002F884C);
    }
    if (D_002F8860.mode != 0) {
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x6C, 0);
        publish_combined_render_mode(4, 5);
        net_flps0004(&D_002F8860.top);
        net_flps0004(&D_002F8860.bottom);
    }
    draw_fade_overlay();
}
#else
/* Draws the screen-fade overlay blocks when the game is running and the fade colour is not transparent. */
void draw_gated_ui_overlay_blocks(void) {
    if (disabled_feature_query_zero(0x58) != 0) {
        return;
    }
    if (D_00306590.unk0 != 0 && *(s8 *)PS2_RAM(0x48BF88) != 0 && (D_002F884C.color & 0xFF000000)) {
        flSetRenderState(0x6C, 0);
        publish_combined_render_mode(4, 5);
        flSetRenderState(0x5E, 0x32);
        net_flps0004(&D_002F884C);
    }
    if (D_002F8860.mode != 0) {
        flSetRenderState(0x6C, 0);
        publish_combined_render_mode(4, 5);
        flSetRenderState(0x5E, 0x32);
        net_flps0004(&D_002F8860.top);
        net_flps0004(&D_002F8860.bottom);
    }
    draw_fullscreen_overlay();
}
#endif

/* Draws the full-screen overlay in its colour, with its level as the alpha, when it is shown and not zero. */
void draw_fullscreen_overlay(void) {
    LevelFade *f = &D_002F8890;
    u32 a;

    if (disabled_feature_query_zero(0x58) == 0 && D_002F8890.wait != 0) {
        a = 255.0f * f->level;
        if (a != 0) {
            flSetRenderState(0x6C, 0);
            f->rect.color = (f->color & 0xFFFFFF) | ((a & 0xFF) << 24);
            publish_combined_render_mode(4, 5);
            flSetRenderState(0x5E, 0x32);
            net_flps0004(&D_002F8890.rect);
        }
    }
}

/* Starts a fade of frames steps towards color: out when in is 0 (level from 1), in otherwise. */
void begin_fullscreen_fade(s32 in, u32 color, s32 frames) {
    Fade *f = &D_002F8800;

    if (in == 0) {
        f->state = 1;
        f->fadeIn = in;
        f->color = color;
        f->unk8 = frames + 1;
        f->alpha = 0xFF;
        f->level = 1.0f;
        f->speed = 1.0f / (f32)frames;
    } else {
        f->state = 1;
        f->fadeIn = in;
        f->color = color;
        f->unk8 = frames + 1;
        f->alpha = 0;
        f->level = 0.0f;
        f->speed = 1.0f / (f32)frames;
    }
}
