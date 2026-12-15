/* BOTH GAMES | game > enemies > queen leech > queen_leech.c */
/* Queen leech (type 19). */

#include "common.h"
#include "thing.h"
#include "ver.h"
#include "object.h"
#include "script.h"
#include "gamedecl.h"

extern void (*jtbl_006FB890[])(Thing *t);
extern void (*jtbl_006FB8B0[])(Thing *t);
extern u8 D_0023BF7C;

typedef struct {
    f32 speed;
    f32 col1;
    f32 unk8;
} SpeedRow;

/* The waits of an actor that watches for its target (0x18 higher in File 2). */
typedef struct {
    u8 pad0[VER(0xCE8, 0xD00)];
    s32 unkCE8; /* 0xCE8 */
    s16 unkCEC; /* 0xCEC */
    s16 unkCEE; /* 0xCEE */
    s16 unkCF0; /* 0xCF0 */
    u8 padCF2;
    s8 unkCF3; /* 0xCF3 */
} WaitView;

extern SpeedRow D_006F4DC0[];
extern s16 D_006FBA98[16];
extern s32 D_0023BF8C;
extern DrawObjFull D_00476DD0[];
void func_0068DF20(Thing *t, s32 motion, u32 blend, s32 unused, f32 start);
void func_0068DF90(Thing *t, s32 mode);
void func_0068E6C0(Thing *t);
void clear_active_byte_zero_for_both_actor_animation_track_banks(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 range);
s32 gate_related_actor_admission_by_room_owner_authority_candidate(f32 range, Thing *t, s32 a, s32 b, s32 c);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
s32 Char_IsOutOfGame(DrawObjFull *p, s32 a);

typedef struct {
    s16 frame;
    u16 pad[2];
} MotionRow;

extern SpeedRow D_006F4DC8[];
extern MotionRow D_006FBA74[];
extern u8 D_0023AFE8[8];
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

extern EnemySet D_0071A030[];
extern void (*jtbl_006FB8C0[])(Thing *);
extern s32 D_0023BF88;

extern s16 D_0023AFF0[4];
u8 func_0068E490(Thing *t, f32 dist);

/* Runs the handler for the actor's current substate. */
void func_0068C840(Thing *t) {
    jtbl_006FB890[t->act[1]](t);
}

/* Idle state of an enemy that looks for a target: plays motions 2 and 3, then hands over once it has a target the room
   lets it go for. */
void func_0068CA30(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x3D;
    case 0:
        t->act[2] = 1;
        if ((u16)t->layers[0].frame != 0x66) {
            func_0068DF20(t, 2, 0xA, 0, 0.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            break;
        }
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed) > 0) {
            t->act[2]++;
            func_0068DF20(t, 3, 0xA, 0, 0.0f);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            func_0068DF90(t, 0);
        }
        if (Thing_PickTarget(t, 0xFA) != 0) {
            if (gate_related_actor_admission_by_room_owner_authority_candidate(1100.0f, t, D_0023BF8C, 0x2AA8,
                                                                               0) != 0) {
                func_0068E6C0(t);
                return;
            }
        }
        break;
    }
}

/* Waiting state of an enemy that watches its target: arms the wait, starts motion 6 and hands over once a target
   is picked and the room allows it. */
void func_0068CBE0(Thing *t) {
    WaitView *v = (WaitView *)t;

    if (((s16 *)t->unkBF8)[t->unkC26] < 0xFA) {
        func_0068DF90(t, 1);
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x40;
    case 0:
        t->act[2] = 1;
        v->unkCE8 = 3;
        v->unkCEC = 0xA / D_0023BF7C;
        if (D_006FBA98[0] != (u16)t->layers[0].frame) {
            func_0068DF20(t, 6, 0xA, 0, 0.0f);
        }
        return;
    case 1:
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].col1);
        if (Thing_PickTarget(t, 0xFA) != 0) {
            if (gate_related_actor_admission_by_room_owner_authority_candidate(1100.0f, t, D_0023BF8C, 0x2AA8,
                                                                               0) != 0) {
                func_0068E6C0(t);
                return;
            }
        }
        break;
    }
}

/* Runs the handler for the actor's current substate. */
void dispatch_primary_two_and_tick_motion_c(Thing *t) {
    jtbl_006FB8B0[t->act[1]](t);
}

/* Idle step of an enemy: starts the motion its substate selects (or keeps ticking it when already playing),
   arms its wait and a random byte, then ticks until the motion ends. */
void func_0068D430(Thing *t) {
    WaitView *v = (WaitView *)t;
    u8 motion;

    if (t->act[1] == 3) {
        v->unkCF3 = 1;
    }
    switch (t->act[2]) {
    default:
        return;
    case 0xFF:
        t->act[2] = 0;
        t->unkC36 = 0x4A;
    case 0:
        t->act[2]++;
        if (t->act[1] == 3) {
            v->unkCF3 = 2;
        }
        motion = D_0023AFE8[t->act[1]];
        if ((u16)t->layers[0].frame == D_006FBA74[motion].frame) {
            tick_actor_animation_tracks_candidate(t, D_006F4DC8[t->unkBA1].speed);
        } else {
            func_0068DF20(t, motion, 0xA, 0, 0.0f);
        }
        v->unkCE8 = 2;
        v->unkCEC = 0xA / D_0023BF7C;
        t->unkC37 = random_number(1) & 7;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, D_006F4DC8[t->unkBA1].speed);
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            if (t->act[1] == 0) {
                v->unkCEE = 0x168 / D_0023BF7C;
            }
            func_0068DF90(t, 0);
        }
        break;
    }
}

/* Sets bit 4 of byte 0x45 of the actor's enemy set, saves its word at 0x11C and runs the handler for its current
   substate. */
void func_0068D7F0(Thing *t) {
    D_0071A030[t->set].unk45 |= 0x10;
    D_0023BF88 = FIELD(t, s32, 0x11C);
    jtbl_006FB8C0[t->act[1]](t);
}

/* Looks for one of the four players the actor can pick that is in the game and close enough, and enters the action
   chosen by func_0068E490 with that player as its target. */
s32 func_0068E370(Thing *t) {
    s16 i;
    DrawObjFull *p;
    u8 r;

    if (!(test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) & 0xFF)) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        p = &D_00476DD0[t->unkBB6[i]];
        if (p->unkBA0 == VER(0x178, 0x1C8)) {
            continue;
        }
        if (Char_IsOutOfGame(p, 0) == 0) {
            r = func_0068E490(t, t->unkBD4);
            if (r != 0xFF) {
                t->act[0] = 2;
                t->act[1] = r;
                t->act[2] = 0xFF;
                t->act[3] = 0;
                t->unkC26 = i;
                t->target = &D_00476DD0[t->unkBB6[i]];
                return 1;
            }
        }
    }
    return 0;
}

/* Rates how far the target stands from the actor: returns the action step to take (1, 2 or 3), 0 when none or 0xFF
   when the target is too far (or the room does not allow it). */
u8 func_0068E490(Thing *t, f32 dist) {
    WaitView *v = (WaitView *)t;
    u16 motion;

    if (!(test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) & 0xFF)) {
        return 0xFF;
    }
    if (t->pos[2] < 0xF14) {
        return 2;
    }
    if (!(dist <= 0x44C)) {
        return 0xFF;
    }
    motion = t->layers[0].frame;
    if ((u32)(motion - 0x66) <= 1U || motion == 0x70) {
        if (dist <= 700.0f) {
            return 1;
        }
        if (dist <= 900.0f) {
            return 3;
        }
        return 0xFF;
    }
    if (v->unkCEE == 0 && dist <= 700.0f) {
        return 0;
    }
    if (v->unkCF0 <= 0) {
        return 2;
    }
    return 0;
}

/* Puts the actor in its idle action with a random wait when its room authority check fails; returns 1 if it did. */
s32 enter_idle_action_with_random_timer_when_global_640640_disallows_candidate(Thing *t) {
    if (!(test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) & 0xFF)) {
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->unkE = D_0023AFF0[random_number(1) & 3];
        t->unkE = t->unkE / D_0023BF7C;
        return 1;
    }
    return 0;
}

/* Clears how the actor was hit (byte 0x140) when byte 0x148 is not 2 and it plays motion 0x66, 0xC8, 0xC9 or 0xD3. */
void clear_reaction_selector140(Thing *t) {
    u16 m;

    if (t->parts2[8] != 2) {
        m = t->layers[0].frame;
        if (m == 0x66 || (u32)(m - 0xC8) <= 1U || m == 0xD3) {
            t->parts2[0] = 0;
        }
    }
}

/* Tells whether the actor's byte 0xCC2 (its saved action, or that it saved a target) is 1. */
s32 test_saved_primary_cc2_equals_one(u8 *o) {
    return FIELD(o, u8, VER(0xCC2, 0xCDA)) == 1;
}
