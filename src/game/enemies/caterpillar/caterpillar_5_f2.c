/* FILE 2 ONLY | game > enemies > caterpillar > caterpillar_5_f2.c */
/* Giant caterpillar (type 10). */

#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "enemy.h"
#include "gamedecl.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "job.h"

extern u8 D_24B1D0;
extern s8 D_24B1FC;
extern s16 D_0073C536[];
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void func_0069F480(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void func_0069E9E0(ActorF2 *a, s32 x);
void dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(ActorF2 *a, u8 kind);
void or_primary_animation_track_flags_82(ActorF2 *a);
void clear_active_byte_zero_for_both_actor_animation_track_banks(ActorF2 *a);
s16 sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(ActorF2 *a, u8 row);
s32 func_0069F630(ActorF2 *a, s8 x);
s32 func_0069F7A0(ActorF2 *a, f32 frame);

extern EnemySet D_0071A030[];
extern void (*jtbl_0073C660[])(Thing *);
extern s32 D_24B1F0;

extern Thing *D_24B1F4;

s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
extern s16 D_249FC8[4];
s32 func_0069F620(Thing *t);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);

/* Action handler: step 0 starts motion 3 unless it already plays and sets a timer of 120 ticks (over D_24B1D0), step 1
   counts it down and starts motion 4, and step 2 calls func_0069E9E0 when the motion ends or a player is in reach from
   frame 34 on. */
void func_0069B9C0(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    default:
        return;
    case 0xFF:
    case 0:
        if (D_0073C536[0] != a->unk1F2) {
            or_primary_animation_track_flags_82(a);
            func_0069F480(a, 3, 0, 0.0f, 10.0f);
        } else {
            tick_actor_animation_tracks_candidate(a, 1.0f);
        }
        a->unkC = 0x78 / D_24B1D0;
        if (a->act[2] == 0xFF) {
            a->unkC54 = 0x3B;
        }
        a->act[2] = 1;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        left = a->unkC - 1;
        a->unkC = left;
        if (left <= 0) {
            a->act[2]++;
            a->unk115 |= 1;
            func_0069F480(a, 4, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(a);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) != 0 || func_0069F7A0(a, 34.0f) != 0) {
            func_0069E9E0(a, 0);
        }
        break;
    }
}

/* Idle action handler: steps 0xFF and 0 start motion 0 (from frame 58 when motion 0x64 or 0x65 already plays); 0xFF
   also sets a timer of 60 ticks, 58 longer when the motion starts over. Step 1 plays it and calls func_0069E9E0 when
   the timer ends. */
void func_0069C870(ActorF2 *a) {
    u8 ticks;
    s16 left;
    f32 start;
    f32 blend;

    a->unkD89 = 1;
    switch (a->act[2]) {
    case 0xFF:
        a->act[2] = 1;
        a->unk115 |= 1;
        ticks = D_24B1D0;
        a->unkE = 0x3C / ticks;
        if (a->unk1F2 == 0x64 || a->unk1F2 == 0x65) {
            start = 58.0f;
            blend = 10.0f;
        } else {
            start = 0.0f;
            blend = 20.0f;
            a->unkE += (s16)(0x3A / ticks);
        }
        func_0069F480(a, 0, 0, start, blend);
        a->unkC54 = 0x3D;
        break;
    case 0:
        a->act[2] = 1;
        a->unk115 |= 1;
        if (a->unk1F2 == 0x64 || a->unk1F2 == 0x65) {
            start = 58.0f;
        } else {
            start = 0.0f;
        }
        func_0069F480(a, 0, 0, start, 10.0f);
        break;
    case 1:
        D_24B1FC = tick_actor_animation_tracks_candidate(a, 1.0f);
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            func_0069E9E0(a, 3);
        }
        break;
    }
}

/* Flags the actor's slot, remembers its value at 0x11C and runs the handler for its current substate. */
void func_0069D9D0(Thing *t) {
    D_0071A030[t->set].unk45 |= 0x10;
    D_24B1F0 = FIELD(t, s32, 0x11C);
    jtbl_0073C660[t->act[1]](t);
}

/* Action handler: starts motion 0x1A in step 3 of the action and 0x16 otherwise, then plays it until the track's flag
   0x40 is set. Then it goes to action 1 step 5 toward the point at 0xD30 when byte 0xD85 is set and func_0069F630
   agrees, or calls func_0069E9E0. */
void func_0069DA30(ActorF2 *a) {
    switch (a->act[2]) {
    case 0:
        dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(a, a->kind);
    case 0xFF:
        or_primary_animation_track_flags_82(a);
        if (a->act[1] == 3) {
            func_0069F480(a, 0x1A, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(a);
        } else {
            func_0069F480(a, 0x16, 0, 0.0f, 5.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(a);
        }
        if (a->act[2] == 0xFF) {
            a->unkC54 = 0x3E;
        }
        a->act[2] = 1;
        a->unk10 = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(a, a->unkC47);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (a->unk1F1 & 0x40) {
            if (a->unkD85 != 0 && func_0069F630(a, a->unkD87) != 0) {
                a->act[0] = 1;
                a->act[1] = 5;
                a->act[2] = 0xFF;
                a->act[3] = 0;
                *(Vec3 *)a->unkC60 = *(Vec3 *)((ActorAltF2 *)a)->unkD30;
                a->unkD7A = a->unk540 - 0x4B0;
            } else {
                if (a->unkCB0 & 0x20) {
                    a->unkC54 = 0x58;
                }
                func_0069E9E0(a, 0);
            }
        }
        break;
    }
}

/* Tells whether the line from the actor to the one in D_24B1F4 is blocked on grid 0. */
s32 func_0069F0D0(Thing *t) {
    s32 hit;

    return Coll_IsBlockedOnGrid0(t->pos, D_24B1F4->pos, 0x20FFFF, 0, &hit) != 0;
}

/* When the actor's check passes, puts it in action 5 with a random wait and returns 1. */
s32 func_0069F590(Thing *t) {
    if ((u8)func_0069F620(t) == 0) {
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->unkE = D_249FC8[random_number(1) & 3];
        t->unkE = t->unkE / D_24B1D0;
        return 1;
    }
    return 0;
}

/* Whether this player owns the actor's room, where the session asks for an owner. */
s32 func_0069F620(Thing *t) {
    return test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t);
}
