/* BOTH GAMES | game > enemies > g mutant > g_mutant.c */
/* G-Mutant (type 29). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "relation.h"
#include "room.h"
#include "thing.h"
#include "game.h"
#include "talkcond.h"
#include "gamedecl.h"
#include "job.h"
#include "savedtarget.h"
#include "zonerec.h"

extern Thing D_003FFCA0[50];
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);

extern void (*D_006E0500[])(Thing *);
extern void (*D_006E0550[])(Thing *);
extern u8 D_006E0710[][6];
extern s32 D_0023BF24;

/* The route pattern bytes of an actor (0xD23: which pattern, 0xD24: its cursor). */
typedef struct {
    u8 pad[VER(0xD23, 0xD3B)];
    u8 pattern;
    u8 cursor;
} PatternView;

s32 Thing_PickTarget(Thing *t, s32 range);
void select_actor_state_five_pattern_and_random_route_hold(Thing *t);
s32 pulse_and_reset_actor_c39_counter_after_clock_scaled_threshold_candidate(Thing *t);

/* A thing that looks for the players (from 0xD10; File 2: 0xD28). */
typedef struct {
    u8 pad[VER(0xD10, 0xD28)];
    s16 found;          /* 0xD10: it has seen a player */
    s16 cooldown;       /* 0xD12: frames before it looks again */
    u8 padD14[VER(0xD26, 0xD3E) - VER(0xD14, 0xD2C)];
    s8 slot;            /* 0xD26: which player */
} ProbeView;

extern u8 D_00476DD0[];
extern s16 D_0023BF30;
extern f32 D_0023BF20;

s8 gate_related_actor_admission_by_room_owner_authority_candidate(Thing *t, void *p, s32 a, s32 b, f32 c);
void func_00658760(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void select_actor_state_one_pattern_with_health_weighted_rejection(Thing *t);

extern void (*jtbl_006E0520[])(Thing *t);
void func_00658520(Thing *t);

typedef struct {
    s8 hit;
    u8 id;
} HpStep;
extern HpStep D_0023AD10[4];
extern u8 D_0023ACD8[8];
extern u8 D_0023ACE0[8];

s32 test_primary_motion_matches_two_owned(Thing *t);
void func_00659BF0(Thing *t);
extern s16 D_006DF5F0[];
extern s16 D_006DF5F6[];

/* Whether one of the 50 things is of kind 0x1E and in action 5. */
s32 test_any_type1e_primary_five_record_in_fifty_slot_actor_pool_candidate(void) {
    s32 found = 0;
    s32 i;
    Thing *t = D_003FFCA0;

    for (i = 0; i < 50; i++, t = (Thing *)((u8 *)t + VER(0xD90, 0xDB0))) {
        if (t->active != 0 && t->kind == 0x1E && t->act[0] == 5) {
            found = 1;
            break;
        }
    }
    return found;
}

/* Puts the first thing of kind 0x1E in action 5 at pos with a heading and a wait; returns 1 when there was one. */
s32 activate_first_type1e_primary_five_pool_record_at_position_yaw_countdown_candidate(f32 *pos, s16 yaw,
                                                                                       s16 countdown) {
    s32 found = 0;
    s32 i;
    Thing *t = D_003FFCA0;

    for (i = 0; i < 50; i++, t = (Thing *)((u8 *)t + VER(0xD90, 0xDB0))) {
        if (t->active != 0 && t->kind == 0x1E && t->act[0] == 5) {
            found = 1;
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 1;
            *(Vec3 *)t->pos = *(Vec3 *)pos;
            t->rot[1] = yaw;
            t->unkE = countdown;
            break;
        }
    }
    return found;
}

/* Puts the actor in action 1 when its room authority check fails; returns 1 if it did. */
s32 func_00656040(Thing *t) {
    if ((u8)test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) == 0) {
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        return 1;
    }
    return 0;
}

/* Looks for a target and starts pattern 0 at its last step for it, otherwise runs the handler for the actor's
   current phase. */
void func_00656330(Thing *t) {
    s32 r;

    t->parts[33] |= 1;
    r = Thing_PickTarget(t, 0xFA);
    if (r != 0) {
        ((PatternView *)t)->pattern = 0;
        ((PatternView *)t)->cursor = 6;
        select_actor_state_five_pattern_and_random_route_hold(t);
    } else {
        D_006E0500[t->act[1]](t);
    }
}

/* Frees every motion layer and plays motion 0 (bank motion 0x6E), then picks the next pattern when it ends. */
void func_006563B0(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x43;
    case 0:
        t->act[2] = 1;
        for (D_0023BF30 = 0; D_0023BF30 < t->anims->per; D_0023BF30++) {
            t->layers[D_0023BF30].unk10[0xB] = 0;
        }
        if ((u16)t->layers[0].frame != 0x6E) {
            func_00658760(t, 0, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            select_actor_state_one_pattern_with_health_weighted_rejection(t);
        }
        break;
    }
}

/* The same with motion 1 (bank motion 0x69), at the speed D_0023BF20. */
void func_00656820(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x43;
    case 0:
        t->act[2] = 1;
        for (D_0023BF30 = 0; D_0023BF30 < t->anims->per; D_0023BF30++) {
            t->layers[D_0023BF30].unk10[0xB] = 0;
        }
        if ((u16)t->layers[0].frame != 0x69) {
            func_00658760(t, 1, 0, 0.0f, 15.0f);
            break;
        }
    case 1:
        if (tick_actor_animation_tracks_candidate(t, D_0023BF20) > 0) {
            select_actor_state_one_pattern_with_health_weighted_rejection(t);
        }
        break;
    }
}

/* The same as func_00656820, but the animation runs at speed 1, or stands still while D_0023BF20 is below 1, and any
   result ends it. */
void tick_wait_then_pick_pattern_b(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x43;
    case 0:
        t->act[2] = 1;
        for (D_0023BF30 = 0; D_0023BF30 < t->anims->per; D_0023BF30++) {
            t->layers[D_0023BF30].unk10[0xB] = 0;
        }
        if ((u16)t->layers[0].frame != 0x69) {
            func_00658760(t, 1, 0, 0.0f, 15.0f);
            break;
        }
    case 1:
        if (tick_actor_animation_tracks_candidate(t, (D_0023BF20 >= 1.0f))) {
            select_actor_state_one_pattern_with_health_weighted_rejection(t);
        }
        break;
    }
}

/* Tells whether the actor's current frame lies in one of the windows of its action (0xA, the action may be
   interrupted) or outside them (0). */
s32 test_frame_in_open_window(Thing *t) {
    f32 f;

    switch ((u16)t->layers[0].frame) {
    case 0x6E:
        f = t->layers[0].unk0;
        if (f == 0.0f) {
            return 0xA;
        }
        if (f >= 112.0f && f <= 130.0f) {
            return 0xA;
        }
        if (f >= 190.0f && f <= 212.0f) {
            return 0xA;
        }
        if (f >= 368.0f && f <= 426.0f) {
            return 0xA;
        }
        return 0;
    case 0x73:
        f = t->layers[0].unk0;
        if (f >= 0.0f && f <= 14.0f) {
            return 0xA;
        }
        if (f >= 142.0f && f <= 196.0f) {
            return 0xA;
        }
        return 0;
    default:
        return 0xA;
    }
}

/* Runs the handler for the actor's current substate. */
void func_00656C80(Thing *t) {
    jtbl_006E0520[t->act[1]](t);
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Starts motion 7, then picks the actor's next state when the animation ends. */
void func_00656CA0(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 0;
        t->unkC36 = 0x41;
    case 0:
        t->act[2]++;
        t->parts[33] = 0;
        func_00658760(t, 7, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, D_0023BF20) > 0) {
            t->parts[33] |= 1;
            if (t->act[0] == 1) {
                select_actor_state_one_pattern_with_health_weighted_rejection(t);
                return;
            }
            func_00658520(t);
        }
        break;
    }
}

/* Plays motion 6, then hands over to the next action. */
void func_00656E60(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x41;
    case 0:
        t->act[2] = 1;
        func_00658760(t, 6, 0, 0.0f, 7.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, D_0023BF20) > 0) {
            func_00658520(t);
        }
        break;
    }
}

/* Sets the actor's flags, runs the handler for its current phase and asks for event 0x59 when its counter runs out. */
void func_00657A40(Thing *t) {
    t->unk32 = 0xFF;
    t->parts[33] |= 1;
    t->unkC94 |= 0x201;
    D_0023BF24 = FIELD(t, s32, 0x11C);
    D_006E0550[t->act[1]](t);
    if (pulse_and_reset_actor_c39_counter_after_clock_scaled_threshold_candidate(t) != 0) {
        t->unkC36 = 0x59;
    }
}

/* When a move is pending and the actor's motion matches, steps through an eight-entry motion table and starts the
   next motion. */
void func_00659410(Thing *t) {
    if (t->unkD2C != 0 && test_primary_motion_matches_two_owned(t) != 0) {
        func_00659BF0(t);
        t->unkD1C[0xB]++;
        t->unkD1C[0xB] &= 7;
        if (FIELD(t, u8, VER(0xB1F, 0xB37)) == 1) {
            func_00658760(t, D_0023ACD8[t->unkD1C[0xB]], 1, 0.0f, 0.0f);
        } else {
            func_00658760(t, D_0023ACE0[t->unkD1C[0xB]], 1, 0.0f, 0.0f);
        }
    }
    t->unkD2C = 0;
}

/* Picks one of four patterns at random when the phase is 0xFF, and steps the pattern's cursor. */
/* @bug: the cursor is cleared while it is below 5, so it never gets past 0. */
void resolve_state_one_pattern_sentinel_and_update_literal_cursor(Thing *t) {
    PatternView *v = (PatternView *)t;

    if (t->act[1] == 0xFF) {
        v->pattern = random_number(1) & 3;
        v->cursor = 0;
        t->act[1] = D_006E0710[v->pattern][0];
    }
    v->cursor++;
    if (v->cursor < 5) {
        v->cursor = 0;
    }
}

/* Looks behind the actor (its heading turned half a circle) for one of the four players; returns the first one it
   notices and waits 180 frames before looking again, else -1. */
s8 func_00659E20(Thing *t) {
    ProbeView *v = (ProbeView *)t;
    u8 *p;

    if (v->cooldown > 0) {
        v->cooldown--;
        return -1;
    }
    p = D_00476DD0;
    t->rot[1] ^= -0x8000;
    for (D_0023BF30 = 0; D_0023BF30 < 4; D_0023BF30++) {
        if (gate_related_actor_admission_by_room_owner_authority_candidate(t, p, 0x5550, 0x35, 500.0f)) {
            v->found = 1;
            v->cooldown = 0xB4;
            v->slot = D_0023BF30;
            t->rot[1] ^= -0x8000;
            return D_0023BF30;
        }
        p += VER(0x10E0, 0x1100);
    }
    t->rot[1] ^= -0x8000;
    return -1;
}

/* Returns the id of the damage stage the actor is in, from its health percentage. */
u8 func_00659F10(Thing *t) {
    s8 left;

    left = (u32)(t->hp * 100) / (u32)t->maxHp;
    D_0023BF30 = 0;
    while (D_0023BF30 < 3) {
        left -= D_0023AD10[D_0023BF30].hit;
        if (left <= 0) {
            return D_0023AD10[D_0023BF30].id;
        }
        D_0023BF30++;
    }
    return D_0023AD10[D_0023BF30].id;
}

/* Tells whether the actor's current motion is one of two reaction motions. */
s32 test_primary_motion_matches_two_owned(Thing *t) {
    u16 id = t->layers[0].frame;

    if (D_006DF5F0[0] == id) {
        return 1;
    }
    return D_006DF5F6[0] == id;
}
