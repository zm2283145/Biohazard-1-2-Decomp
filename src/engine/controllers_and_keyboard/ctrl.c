/* BOTH GAMES | engine > controllers and keyboard > ctrl.c */
/* Each player's controls as the game logic reads them: button history, sticks as angles, menu
   auto-repeat. */
#include "common.h"
#include "pad.h"
#include "options.h"
#include "ctrl.h"
#include "object.h"

extern s8 gPlayerCount;           /* players */
extern Ctrl gMenuPad;         /* menus: player 1 with repeat */
extern Ctrl D_00306410[4];
extern Ctrl gCtrl[4];
extern f32 gSinCosPi;          /* pi */
extern f32 D_00239CA4;          /* 0x10000 / 360 */

/* Confirm/cancel/... buttons for each button layout (three words a layout, each read through its own symbol). */
typedef struct {
    u32 v;
    u8 pad[8];
} BtnMapWord;

extern BtnMapWord D_002168C0[], D_002168C4[], D_002168C8[];

/* The pads' words and halfwords (D_00306410's fields, stride 0x30) through their own symbols. */
typedef struct {
    u32 v;
    u8 pad[0x2C];
} PadWord;

typedef struct {
    s16 v;
    u8 pad[0x2E];
} PadHalf;

extern PadWord D_00306418[];

extern PadHalf D_00306430[], D_00306432[], D_00306434[], D_00306436[], D_00306438[], D_0030643A[], D_0030643C[],
    D_0030643E[];

s32 get_session_mode_byte(void);
s32 is_session_offline(void);
extern s8 gCharacterPads[8];        /* per character: its pad */
extern u8 gGamePlayerNo[];         /* our player number */

extern u32 D_48C020[];          /* (SUBMAIN.BIN) menu buttons */

BtnMapWord D_002168C0[6] = {
    {256, {0x10, 0, 0, 0, 0x20, 0, 0, 0}}, {16, {0, 1, 0, 0, 0x20, 0, 0, 0}}, {256, {0x20, 0, 0, 0, 0x10, 0, 0, 0}},
    {16, {0x20, 0, 0, 0, 0, 1, 0, 0}},     {32, {0, 1, 0, 0, 0x10, 0, 0, 0}}, {32, {0x10, 0, 0, 0, 0, 1, 0, 0}},
};

#ifndef VERSION_F2
f32 D_00239CA4 = 182.04445f;
#endif

/* Radians to the game's angle units (0x10000 a turn).
   Both games. */
// src: MH1 0x00173320
u32 flConvertRtoS(f32 rad) {
    f32 deg = (180.0f * rad) / gSinCosPi;

    if (deg < 0.0f) {
        deg += 360.0f;
    }
    return D_00239CA4 * deg;
}

/* Gives player i's three dead zones (what flPADConfigSetACRtoXX stored).
   Both games. */
void get_player_dead_zones(s32 i, s16 *x, s16 *y, s16 *z) {
    *x = gPadDeadZones[i].x;
    *y = gPadDeadZones[i].y;
    *z = gPadDeadZones[i].z;
}

/* An axis past the dead zone, rescaled to reach 127.
   Both games. */
s16 rescale_axis_past_dead_zone(f32 scale, s16 v, s16 dead) {
    s16 sign = 1;

    if (v) {
        if (v < 0) {
            v = -v;
            sign = -1;
        }
        if (v < dead) {
            v = 0;
        }
        if (v) {
            v = (s32)(scale * (v - (dead - 1)));
        }
        v *= sign;
    }
    return v;
}

/* A stick with the player's dead zone applied.
   Both games. */
void apply_stick_dead_zone(s32 player, s32 which, PadStick *out) {
    s16 unused;
    s16 dead;
    s16 dead2;
    f32 scale;
    s32 d;

    *out = (&D_0023BABC[player].right)[which];
    get_player_dead_zones(player, &unused, &dead, &dead2);
    if (which != 0) {
        dead = dead2;
    }
    d = dead - 1;
    scale = 127.0f / (127.0f - d);
    if (out->mag != 0) {
        out->mag = (u32)(scale * ((s16)(s32)out->mag - d));
    }
    out->x = rescale_axis_past_dead_zone(scale, out->x, dead);
    out->y = rescale_axis_past_dead_zone(scale, out->y, dead);
}

#define CTRL_CLEAR(c)   \
    (c).cur = 0;        \
    (c).pressed = 0;    \
    (c).released = 0;   \
    (c).rmag = 0;       \
    (c).lmag = 0;       \
    (c).rangle = 0;     \
    (c).langle = 0;     \
    (c).rx = 0;         \
    (c).ry = 0;         \
    (c).lx = 0;         \
    (c).ly = 0;

/* Shifts the controller's button history and copies the new input into it; the angles turn from radians into the
   game's units, a quarter turn back. A macro for the same reason as CTRL_CLEAR. */
#define CTRL_UPDATE(c, in)                                                  \
    (c).prev[2] = (c).prev[1];                                              \
    (c).prev[1] = (c).prev[0];                                              \
    (c).prev[0] = (c).cur;                                                  \
    (c).cur = (in).cur;                                                     \
    (c).pressed = (in).pressed;                                             \
    (c).released = (in).released;                                           \
    (c).rx = (in).right.x;                                                  \
    (c).ry = (in).right.y;                                                  \
    (c).lx = (in).left.x;                                                   \
    (c).ly = (in).left.y;                                                   \
    (c).rmag = (in).right.mag;                                              \
    (c).lmag = (in).left.mag;                                               \
    (c).rangle = (flConvertRtoS((in).right.rad) & 0xFFFF) - 0x4000;         \
    (c).langle = (flConvertRtoS((in).left.rad) & 0xFFFF) - 0x4000;

#pragma push
/* match: the function needs -O4 (as padread.c's pad readers); at -O3 the input's index is not kept across the
   if. */
#pragma optimization_level 4
/* Updates every player's Ctrl from the pad input; a pad that is not connected is cleared first, but its fields are
   overwritten from the empty port right after, so only the button history ends up zero. The two apply_stick_dead_zone
   calls fill a local array that nothing reads (an oddity of the original, kept for the match).
   Both games. */
void update_player_ctrls(void) {
    s32 i;
    PadStick sticks[2];
#ifndef VERSION_F2_PAL
    PadStick *left = &sticks[1];
#endif

    for (i = 0; i < gPlayerCount; i++) {
        if (gPadInputPorts[i].status != 1) {
            CTRL_CLEAR(gCtrl[i]);
            CTRL_CLEAR(D_00306410[i]);
        }
        CTRL_UPDATE(gCtrl[i], gPadInputPorts[i]);
        apply_stick_dead_zone(i, 0, &sticks[0]);
#ifdef VERSION_F2_PAL
        apply_stick_dead_zone(i, 1, &sticks[1]);
#else
        apply_stick_dead_zone(i, 1, left);
#endif
        CTRL_UPDATE(D_00306410[i], D_0023BABC[i]);
    }
}
#pragma pop

/* Menu auto-repeat for the directions (0xF000F): 13 frames after the press, then every 3.
   Both games. */
void repeat_menu_directions(Ctrl *c) {
    c->repeat = 0;
    if (c->pressed & 0xF000F) {
        c->repeatTimer = 12;
        c->repeat = c->pressed;
        return;
    }
    if (c->cur & 0xF000F) {
        if (--c->repeatTimer < 0) {
            c->repeatTimer = 2;
            c->repeat = c->cur;
        }
    } else {
        c->repeatTimer = 12;
    }
    c->repeat = c->repeat | (c->pressed & 0x8FF0);
}

#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
/* What the shoulder and trigger buttons do in each button layout. The western discs map 0x200 as well. */
typedef struct {
    u32 act100;
    u32 act200;
    u32 act10;
    u32 act20;
} ButtonType;

extern ButtonType gButtonTypes[];
#define MAPPED_BUTTONS 0x330
#else
#define MAPPED_BUTTONS 0x130
#endif

/* Copies a player's controls for this frame into the player's Ctrl, mapping confirm/cancel/... by the button layout.
   Online (mode 1) only our own character is driven, from pad 0. Offline (mode 0) characters use pad 0 and NPC partners
   are skipped. In any other mode the pad comes from the per-character table gCharacterPads.
   Both games. */
void copy_mapped_input_to_actor(DrawObjFull *p) {
    Ctrl *c;
    u32 cur;
    u32 mapped;
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    u32 act200;
#endif
    u32 act100;
    u32 act10;
    u32 act20;
    s8 pad;
    s32 n;

    pad = 0;
    if (get_session_mode_byte() == 1) {
        if (p->kind != gGamePlayerNo[0]) {
            return;
        }
    } else if (is_session_offline() == 0) {
        pad = gCharacterPads[p->kind];
    } else if (p->isNpc) {
        return;
    }
    n = pad;
    if (n == -1) {
        return;
    }
    c = &p->ctrl;
    c->prev[2] = c->prev[1];
    c->prev[1] = c->prev[0];
    c->prev[0] = c->cur;
    cur = D_00306418[n].v;
    mapped = 0;
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    act100 = gButtonTypes[gOptions.buttonType].act100;
    act200 = gButtonTypes[gOptions.buttonType].act200;
    act10 = gButtonTypes[gOptions.buttonType].act10;
    act20 = gButtonTypes[gOptions.buttonType].act20;
#else
    act100 = D_002168C0[gOptions.buttonType].v;
    act10 = D_002168C4[gOptions.buttonType].v;
    act20 = D_002168C8[gOptions.buttonType].v;
#endif
    if (cur & 0x100) {
        mapped |= act100;
    }
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    if (cur & 0x200) {
        mapped |= act200;
    }
#endif
    if (cur & 0x10) {
        mapped |= act10;
    }
    if (cur & 0x20) {
        mapped |= act20;
    }
    c->cur = (cur & ~MAPPED_BUTTONS) | mapped;
    c->pressed = c->cur & ~c->prev[0];
    c->released = c->prev[0] & ~c->cur;
    c->rx = D_00306434[n].v;
    c->ry = D_00306436[n].v;
    c->lx = D_0030643C[n].v;
    c->ly = D_0030643E[n].v;
    c->rmag = D_00306430[n].v;
    c->lmag = D_00306438[n].v;
    c->rangle = D_00306432[n].v;
    c->langle = D_0030643A[n].v;
}

/* Builds the shared menu controller state from player 1's Ctrl, keeping three frames of history, folds the stick
   direction bits (16 to 19) into the d-pad bits and writes the menu button word at D_48C020 (SUBMAIN.BIN).
   Both games. */
void build_menu_input_snapshot(void) {
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    u32 v;
    u32 t0;
    u32 t3;
    u32 t1;
    u32 t2;
    u32 pressed;
#else
    u32 v;
    u32 pressed;
    u32 t2;
    u32 t0;
    u32 t1;
#endif

    gMenuPad.prev[2] = gMenuPad.prev[1];
    gMenuPad.prev[1] = gMenuPad.prev[0];
    gMenuPad.prev[0] = gMenuPad.cur;
    gMenuPad.cur = gCtrl[0].cur;
    gMenuPad.rx = gCtrl[0].rx;
    gMenuPad.ry = gCtrl[0].ry;
    gMenuPad.pressed = gMenuPad.cur & ~gMenuPad.prev[0];
    gMenuPad.released = gMenuPad.prev[0] & ~gMenuPad.cur;
    gMenuPad.lx = gCtrl[0].lx;
    gMenuPad.ly = gCtrl[0].ly;
    gMenuPad.rmag = gCtrl[0].rmag;
    gMenuPad.lmag = gCtrl[0].lmag;
    gMenuPad.rangle = gCtrl[0].rangle;
    gMenuPad.langle = gCtrl[0].langle;
    repeat_menu_directions(&gMenuPad);
    gMenuPad.pressed |= (gMenuPad.pressed & 0xF0000) >> 16;
    gMenuPad.cur |= (gMenuPad.cur & 0xF0000) >> 16;
    pressed = gMenuPad.pressed;
    gMenuPad.repeat |= (gMenuPad.repeat & 0xF0000) >> 16;
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    t0 = gButtonTypes[gOptions.buttonType].act100;
    t3 = gButtonTypes[gOptions.buttonType].act200;
    t1 = gButtonTypes[gOptions.buttonType].act10;
    t2 = gButtonTypes[gOptions.buttonType].act20;
#else
    t0 = D_002168C0[gOptions.buttonType].v;
    t1 = D_002168C4[gOptions.buttonType].v;
    t2 = D_002168C8[gOptions.buttonType].v;
#endif
    v = 0;
    if (pressed & 0x100) {
        v |= t0;
    }
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    if (pressed & 0x200) {
        v |= t3;
    }
#endif
    if (pressed & 0x10) {
        v |= t1;
    }
    if (pressed & 0x20) {
        v |= t2;
    }
    D_48C020[0] = (pressed & ~MAPPED_BUTTONS) | v;
}
