/* BOTH GAMES | game > enemies > thanatos > thanatos.c */
/* Thanatos Tyrant (type 43). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"
#include "object.h"
#include "script.h"
#include "vu0.h"
#include "thanatos.h"

/* The parts of an actor that the cell counter touches. */
typedef struct {
    u8 pad0[0x16C];
    u8 tracksCell;  /* 0x16C: the actor's time in one cell is being counted */
    u8 pad16D[VER(0xD54, 0xD6C) - 0x16D];
    s16 cellFrames; /* 0xD54 */
} CellCounterView;

/* A value (0x1B4) with its step, its limit and whether it runs. */
typedef struct {
    u8 pad0[0x1B4];
    f32 value;
    u8 pad1[VER(0xC68, 0xC84) - 0x1B8];
    f32 step;
    u8 pad2[VER(0xC78, 0xC94) - VER(0xC6C, 0xC88)];
    f32 limit;
    u8 pad3[4];
    s8 active;
    s8 count;
} RampView;

extern EnemySet D_0071A030[];
extern void (*jtbl_00707B20[])(Thing *);

extern s16 D_00707EBE[];
extern u8 D_0023B2E8[8];
extern u8 D_0023B2D8[8];
extern u8 D_0023B2E0[8];
s32 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(Thing *t, u8 kind);
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006C4410(Thing *t);

/* A wait of the actor's. */
typedef struct {
    u8 pad[VER(0xD52, 0xD6A)];
    s16 timer; /* 0xD52 */
} TimerView;
extern u8 D_0023BF7C;

/* Counts the frames the actor stays inside one 8 by 8 cell of the room grid: the count restarts at 0 when it is not
   tracked or when it steps into another cell, and the result is kept to 15 bits. */
s16 count_frames_in_same_cell(Thing *t) {
    CellCounterView *c = (CellCounterView *)t;
    s32 x, prevX, z, prevZ;

    if (c->tracksCell == 0) {
        return c->cellFrames = 0;
    }
    x = (s32)t->pos[0];
    prevX = (s32)t->prevPos[0];
    z = (s32)t->pos[2];
    prevZ = (s32)t->prevPos[2];
    if ((x & ~7) != (prevX & ~7)) {
        return c->cellFrames = 0;
    }
    if ((z & ~7) != (prevZ & ~7)) {
        return c->cellFrames = 0;
    }
    c->cellFrames++;
    return c->cellFrames & 0x7FFF;
}

/* Steps the value at 0x1B4 toward its limit and stops there. */
void func_006BEDC0(Thing *t) {
    RampView *r = (RampView *)t;

    if (r->active != 0) {
        if (--r->count <= 0) {
            r->count = 1;
            r->value += r->step;
            if (r->step > 0.0f) {
                if (r->value >= r->limit) {
                    r->active = 0;
                    r->value = r->limit;
                }
            } else if (r->value <= r->limit) {
                r->active = 0;
                r->value = r->limit;
            }
        }
    }
}

/* Tests whether the first motion layer is inside the strike window of one of four motions (the frame range where
   the blow lands). */
s32 func_006C1150(Thing *t) {
    switch ((u16)t->layers[0].frame) {
    case 0x12C:
        if (t->layers[0].unk0 >= 30.0f && t->layers[0].unk0 <= 44.0f) {
            return 1;
        }
        break;
    case 0xCB:
        if (t->layers[0].unk0 >= 16.0f && t->layers[0].unk0 <= 32.0f) {
            return 1;
        }
        break;
    case 0x12D:
        if (t->layers[0].unk0 >= 158.0f && t->layers[0].unk0 <= 168.0f) {
            return 1;
        }
        break;
    case 0x139:
        if (t->layers[0].unk0 >= 16.0f && t->layers[0].unk0 <= 36.0f) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Sets bit 4 of byte 0x45 of the actor's enemy set, saves its word at 0x11C and runs the handler for its current
   substate. */
void func_006C3BD0(Thing *t) {
    D_0071A030[t->set].unk45 |= 0x10;
    D_0023BFF0 = t->partner;
    jtbl_00707B20[t->act[1]](t);
}

/* Reacts to a hit: starts a motion chosen by byte 0xB1F (turning the actor around when one motion had passed frame 40),
   then plays it and hands over to the next action. */
void func_006C3C20(Thing *t) {
    switch (t->act[2]) {
    case 0:
        dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(t, t->kind);
    case 0xFF:
        if (D_00707EBE[0] == (u16)t->layers[0].frame && !(t->layers[0].unk0 < 40.0f)) {
            t->rot[1] += (s16)0x8000;
            flmatInit33((f32 *)(FIELD(t->model, u8 *, 0x824) + 0x40));
            func_006C4300(t, D_0023B2E8[FIELD(t, u8, VER(0xB1F, 0xB37))], 0, 0.0f, 10.0f);
        } else {
            func_006C4300(t, D_0023B2D8[FIELD(t, u8, VER(0xB1F, 0xB37))], 0, 0.0f, 10.0f);
        }
        if (t->act[2] == 0xFF) {
            t->unkC36 = 0x3E;
        }
        t->act[2] = 1;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            if (t->unkC94 & 0x20) {
                t->unkC36 = 0x58;
            }
            func_006C4410(t);
        }
        break;
    }
}

/* Reacts to a hit: starts a motion chosen by byte 0xB1F (turning the actor around when one motion had passed frame 40),
   then plays it and hands over to the next action. */
void tick_actor_6f18a0_alternate_directional(Thing *t) {
    switch (t->act[2]) {
    case 0:
        dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(t, t->kind);
    case 0xFF:
        if (D_00707EBE[0] == (u16)t->layers[0].frame && !(t->layers[0].unk0 < 40.0f)) {
            t->rot[1] += (s16)0x8000;
            flmatInit33((f32 *)(FIELD(t->model, u8 *, 0x824) + 0x40));
            func_006C4300(t, D_0023B2E8[FIELD(t, u8, VER(0xB1F, 0xB37))], 0, 0.0f, 10.0f);
        } else {
            func_006C4300(t, D_0023B2E0[FIELD(t, u8, VER(0xB1F, 0xB37))], 0, 0.0f, 10.0f);
        }
        if (t->act[2] == 0xFF) {
            t->unkC36 = 0x3E;
        }
        t->act[2] = 1;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            if (t->unkC94 & 0x20) {
                t->unkC36 = 0x58;
            }
            func_006C4410(t);
        }
        break;
    }
}

/* Every five seconds shows the actor's first four model parts, or only three of them once event flag 0x77 or 0x78 is
   set. */
/* match: the flags are read by address; as D_0048AD90[3] the address is loaded once and kept, two instructions
   fewer. */
void func_006C4B00(Thing *t) {
    TimerView *v = (TimerView *)t;
    s16 i;

    if (--v->timer <= 0) {
        v->timer = 0x12C / D_0023BF7C;
        for (i = 0; i < 4; i++) {
            t->parts[i] = 1;
        }
        if (*(u32 *)VER(0x48AD9C, 0x48FFFC) & 0x800000) {
            t->parts[3] = 0;
        }
        if (*(u32 *)VER(0x48AD9C, 0x48FFFC) & 0x1000000) {
            t->parts[3] = 0;
        }
    }
}

/* Puts the actor in action 7 or 4 (0xB in File 2) by its definition. */
void enter_actor_6f18a0_primary_four_or_seven(Thing *t) {
    if (t->def != 0) {
        t->act[0] = 7;
    } else {
        t->act[0] = VER(4, 0xB);
    }
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
}

typedef struct {
    u8 pad0[0x10];
    s16 holdTimer;                      /* 0x10: hold countdown in motion 0x19 */
    u8 pad12[VER(0xC2A, 0xC47) - 0x12];
    u8 diffParam;                       /* 0xC2A: difficulty timer scale selector */
    u8 padC2B[VER(0xC36, 0xC54) - VER(0xC2B, 0xC48)];
    s8 netEvent;                        /* 0xC36: network event code */
} ThanatosStaggerView;

typedef struct {
    u8 pad0[0x824];
    u8 *bone1;                          /* 0x824: skeleton bone 1 */
} ThanatosBone1Model;

/* Plays stagger motions 0xC and 0x13, holds motion 0x19 for a difficulty-scaled duration, and recovers in 0x18. */
// src: BEHAVIOUR (action 3 staged stagger and hold)
void Thanatos_StaggerAndHold(Thing *t) {
    ThanatosStaggerView *v = (ThanatosStaggerView *)t;

    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(t, t->kind);
    case 0xFF:
        if (D_00707EBE[0] == (u16)t->layers[0].frame) {
            if (!(t->layers[0].unk0 < 40.0f)) {
                t->rot[1] = t->rot[1] - 0x8000;
                flmatInit33((f32 *)(((ThanatosBone1Model *)t->model)->bone1 + 0x40));
            }
        }
        func_006C4300(t, 0xC, 0, 0.0f, 10.0f);
        clear_active_byte_zero_for_both_actor_animation_track_banks((DrawObjFull *)t);
        if (t->act[2] == 0xFF) {
            v->netEvent = 0x3E;
        }
        t->act[2] = 1;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) != 0) {
            t->act[2]++;
            func_006C4300(t, 0x13, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) != 0) {
            t->act[2]++;
            v->holdTimer = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(
                t, v->diffParam);
            func_006C4300(t, 0x19, 0, 0.0f, 10.0f);
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--v->holdTimer <= 0) {
            t->act[2]++;
            func_006C4300(t, 0x18, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 4:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            func_006C4410(t);
        }
        break;
    }
}
