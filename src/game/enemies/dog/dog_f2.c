/* FILE 2 ONLY | game > enemies > dog > dog_f2.c */
/* Cerberus, the zombie dog (type 2). */

#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "vu0.h"
#include "options.h"
#include "rwork.h"
#include "enemy.h"
#include "gamecond.h"
#include "item.h"
#include "savedtarget.h"
#include "actor_f2.h"

extern EnemySet D_0071A030[];
extern void (*jtbl_0071C5D0[])(ActorD *a);
extern void (*jtbl_0071C5F0[])(ActorD *a);
extern void (*jtbl_0071C610[])(ActorD *a);
s32 get_first_room_owner(u16 slot);
s8 tick_actor_animation_tracks_candidate(ActorD *a, f32 speed);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(ActorD *a, s32 action);
void func_005DE500(ActorD *a);
void save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(ActorD *a, s32 x, s32 y);
void select_health_and_runtime_slot_flag_terminal_transition_candidate(ActorD *a);
void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(ActorD *a, s32 motion, f32 start);

/* The record an actor's link at 0x11C points to. */
typedef struct LinkTarget {
    u8 pad0[3];
    s8 kind; /* 0x03 */
} LinkTarget;
s16 Thing_GetPlayerBackAngle(ActorD *a, s32 kind);
void clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate(ActorD *a);

/* A relocation record: a heading and a position in whole units. */
typedef struct RelocDesc {
    u8 pad0[2];
    u16 yaw; /* 0x02 */
    s32 x; /* 0x04 */
    s32 y; /* 0x08 */
    s32 z; /* 0x0C */
} RelocDesc;
extern u8 D_00386310[];
RelocDesc *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 room, u16 variant, s32 slot);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);

/* Runs the handler for the actor's current step after flagging its enemy set (0x10), marking it when it has no health
   left and, on the first tick, showing it with full colour. */
void dispatch_step_5DCAD0(ActorD *a) {
    if (a->unk540 <= 0) {
        a->unk32 = 0xFF;
    }
    D_0071A030[a->unkBB0].unk45 |= 0x10;
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->unk1A8 = *(s32 *)0x249CB0;
    }
    jtbl_0071C5D0[a->act[1]](a);
}

/* Plays a motion chosen by the action's variant, waits for the animation to end, then switches to the follow-up
   action. */
void play_variant_motion_then_follow_up(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(a, a->act[3] + 0x17, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            func_005DE500(a);
        }
        break;
    }
}

/* For an actor that holds someone (0x11C): step 0 starts motion 0x1A and turns the actor to that player's back, step 1
   plays the animation and makes the terminal transition when it ends. */
void func_005DCBF0(ActorD *a) {
    LinkTarget *target = a->unk11C;

    if (target != NULL) {
        switch (a->act[2]) {
        case 0:
            a->act[2]++;
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(a, 0x1A, 0.0f);
            a->rot[1] = Thing_GetPlayerBackAngle(a, target->kind);
            return;
        case 1:
            if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
                select_health_and_runtime_slot_flag_terminal_transition_candidate(a);
            }
            break;
        }
    }
}

/* Runs the handler for the actor's current step; on the first tick it shows the actor with full colour. An actor with
   no health left is marked at 0x32. */
void dispatch_step_5DCFB0(ActorD *a) {
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->unk1A8 = *(s32 *)0x249CB0;
    }
    if (a->unk540 <= 0) {
        a->unk32 = 0xFF;
    }
    jtbl_0071C5F0[a->act[1]](a);
}

/* Plays motion 0x1F with the actor's flags set, waits for the animation to end, then picks the health-dependent
   follow-up. */
void play_motion_then_pick_follow_up(ActorD *a) {
    a->unkCB0 |= 0x201;
    a->unk546 |= 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(a, 0x1F, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            select_health_and_runtime_slot_flag_terminal_transition_candidate(a);
        }
        break;
    }
}

/* Plays motion 0x22 with the actor's flags set, waits for the animation to end, then picks the health-dependent
   follow-up. */
void play_motion_22_then_pick_follow_up(ActorD *a) {
    a->unkCB0 |= 0x201;
    a->unk546 |= 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(a, 0x22, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            select_health_and_runtime_slot_flag_terminal_transition_candidate(a);
        }
        break;
    }
}

/* Runs the handler for the actor's current step after setting the actor's flags and, on the first tick, its full
   colour. */
void dispatch_step_5DD7D0(ActorD *a) {
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x301;
    if (a->act[2] == 0) {
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->unk1A8 = *(s32 *)0x249CB0;
    }
    jtbl_0071C610[a->act[1]](a);
}

/* Holds the actor hidden: step 0 hides it, step 1 starts action 5 step 1 once we own its room and the flag of its enemy
   set is raised. */
void hold_hidden_until_slot_armed(ActorD *a) {
    a->unk546 |= 5;
    a->unkBBC.byte[1] = 1;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 0;
        break;
    case 1:
        if (D_0048BF7D[0] == get_first_room_owner(a->unk1E2)) {
            if (D_0071A030[a->unkBB0].unk2E != 0) {

                a->unkC48 = 2;
                D_0071A030[a->unkBB0].unk2A = 2;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32);
                save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(a, 5, 1);
            }
        }
        break;
    }
}

/* Waits hidden: step 0 hides the actor; step 1, once we own the room and its enemy set's timer (D_00386310) is off,
   looks up a relocation record for the room, variant and the actor's byte at 0xBCD and moves the actor there; without a
   record it goes to step 0xFF. */
void relocate_actor_to_room_record(ActorD *a) {
    RelocDesc *d;

    a->unk546 |= 5;
    a->unkBBC.byte[1] = 1;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 0;
        a->unkC4C = 0;
        break;
    case 1:
        if (D_0048BF7D[0] == get_first_room_owner(a->unk1E2) &&
            D_00386310[a->unkBB0] == 0xFF) {
            d = lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(a->unk1E2, D_00306590.unk1E,
                                                                                       a->unkBCD);
            if (d != NULL) {
                a->pos[0] = d->x;
                a->pos[1] = d->y;
                a->pos[2] = d->z;
                a->rot[1] = d->yaw;
                a->unkC48 = 4;
                D_0071A030[a->unkBB0].unk2A = 4;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32);
                save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(a, 5, 3);
                return;
            }
            a->act[2] = 0xFF;
        }
        break;
    }
}

/* Chooses the actor's next idle step: after step 4 of action 1 it goes to step 5, otherwise to step 0 (7 times in 10)
   or step 1. Step 0 straight after step 1 starts at phase 10. */
void func_005DDF60(ActorD *a) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[0] = 1;
    a->act[2] = 0;
    a->act[3] = 0;
    if (a->unkBFC == 1 && a->unkBFD == 4) {
        a->act[1] = 5;
        a->act[3] = 0;
    } else if ((u16)((s32)random_number(1) % 10) < 7) {
        a->act[1] = 0;
        if (a->unkBFC == 1 && a->unkBFD == 1) {
            a->act[2] = 10;
        }
    } else {
        a->act[1] = 1;
    }
    clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate(a);
    a->unkC54 = 1;
}

/* Chooses the actor's random variant byte in step 0: 0 or 1 in action 1, 0 to 2 in action 3. */
void func_005DE670(ActorD *a) {
    if (a->act[0] == 1 && a->act[1] == 0) {
        a->act[3] = random_number(1) & 1;
    } else if (a->act[0] == 3 && a->act[1] == 0) {
        a->act[3] = random_number(1) % 3;
    }
}

/* Tells whether the actor is blocked when it moves `dist` along its direction vector at 0xC0 (the segment is tested on
   grid 0 with the 0x2FFFF mask); false for no distance or a zero vector. */
s32 func_005DEE60(ActorD *a, f32 dist) {
    Vec3 end;
    s32 hit;
    f32 len;

    if (dist == 0.0f) {
        return 0;
    }
    len = flvecCalcLength(a->unkC0);
    if (len <= 0.0f) {
        return 0;
    }
    func_003405D0((f32 *)&end, a->unkC0, dist / len);
    func_003404F0((f32 *)&end, (f32 *)&end, a->pos);
    return Coll_IsBlockedOnGrid0(a->pos, (f32 *)&end, 0x2FFFF, 0, &hit) != 0;
}
