/* FILE 2 ONLY | game > enemies > licker > licker_f2.c */
/* Licker (type 0). */

#include "common.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamedecl.h"
#include "options.h"
#include "rwork.h"
#include "savedtarget.h"
#include "item.h"
#include "talkcond.h"
#include "actor_f2.h"
#include "effect.h"
#include "job.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "vu0.h"

extern f32 D_006F4DC0[][3];

s8 tick_actor_animation_tracks_candidate(ActorD *a, f32 speed);
void activate_actor_animation_track_banks(ActorD *a);
s16 S16_ClampAbs(s16 v, s16 limit);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(ActorD *a, s32 motion, f32 start);
void choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(ActorD *a);
void tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(ActorD *a);
void func_003404F0(f32 *out, f32 *a, f32 *b);

extern EnemySet D_0071A030[];
extern f32 D_006F4DC8[][3];
extern void (*jtbl_0071D8C0[])(ActorD *a);
extern void (*jtbl_0071D8D0[])(ActorD *a);
extern void (*jtbl_0071D8F0[])(ActorD *a);
extern void (*jtbl_0071D920[])(ActorD *a);
void attach_contact_descriptor_from_three_banks_to_owner_packet(ActorD *a, s32 x, s32 y);
void route_actor_61c3e0_health_or_motion_completion_candidate(ActorD *a);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(ActorD *a, s32 x, s32 y);
void func_006050D0(ActorD *a);
extern u8 D_24B1D0;
void conditionally_encode_actor_action_and_flush_changed_record_candidate(ActorD *a, s32 action);

/* Turn step handler: starts motion 0xA or 0xB by the fourth action byte, turns toward the target until the timer at 0xE
   runs out and then chooses the next action; steps 10 and 11 run the phases with motions 15 to 17. */
void func_005F93E0(ActorD *a) {
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->act[3] != 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0xA, 0.0f);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0xB, 0.0f);
        }
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        left = a->unkE - 1;
        a->unkE = left;
        if (left < 0) {
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(a);
        } else {
            a->rot[1] += S16_ClampAbs(a->unkBF4, a->unkBF6);
        }
        tick_actor_animation_tracks_candidate(a, D_006F4DC0[a->unkBB8.byte[1]][0]);
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(a);
        break;
    }
}

/* The same step handler, kept twice by the original program. */
void func_005F9600(ActorD *a) {
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->act[3] != 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0xA, 0.0f);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0xB, 0.0f);
        }
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        left = a->unkE - 1;
        a->unkE = left;
        if (left < 0) {
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(a);
        } else {
            a->rot[1] += S16_ClampAbs(a->unkBF4, a->unkBF6);
        }
        tick_actor_animation_tracks_candidate(a, D_006F4DC0[a->unkBB8.byte[1]][0]);
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(a);
        break;
    }
}

/* Glides the actor to a stored point over 20 steps with motion 6 or 7, then restores the action bytes saved in the
   actor. */
void glide_actor_with_motion_to_stored_point(ActorD *a) {
    a->unk546 = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkCD4 = 20;
        a->unkCC8[0] /= a->unkCD4;
        a->unkCC8[1] /= a->unkCD4;
        a->unkCC8[2] /= a->unkCD4;
        a->unkCD8 /= a->unkCD4;
        if (a->unkCE2 != 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 7, 0.0f);
            activate_actor_animation_track_banks(a);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 6, 0.0f);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        func_003404F0(a->pos, a->unkCC8, a->pos);
        a->rot[1] += a->unkCD8;
        if (--a->unkCD4 <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)((SavedTargetThing *)a)->savedPos;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA;
            a->act[1] = a->unkCDB;
            a->act[2] = a->unkCDC;
            a->act[3] = a->unkCDD;
            a->unkC = a->unkCDE;
            a->unkE = a->unkCE0;
        }
        break;
    }
}

/* Runs the handler for the actor's current step; on the first tick it shows the actor with full colour. */
void dispatch_step_5FA290(ActorD *a) {
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->unkF4[a->unkBC4.byte[0]] = 0;
    }
    jtbl_0071D8C0[a->act[1]](a);
}

/* Starts one of two motions with a contact descriptor, waits for the animation (timed from a table) and then picks the
   next descriptor action. */
void play_contact_motion_then_choose(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk115 &= 0xFE;
        if (a->act[3] != 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0x18, 0.0f);
            attach_contact_descriptor_from_three_banks_to_owner_packet(a, 4, 1);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0x19, 0.0f);
            attach_contact_descriptor_from_three_banks_to_owner_packet(a, 5, 1);
        }
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, D_006F4DC8[a->unkBB8.byte[1]][0]) > 0) {
            a->unk115 |= 1;
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(a);
        }
        break;
    case 0xC:
        a->act[2] = 0;
        break;
    }
}

/* Runs the handler for the actor's current step after flagging its enemy set (0x10), marking it when it has no health
   left and, on the first tick, showing it with full colour. */
void dispatch_step_5FAB00(ActorD *a) {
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
        a->unkF4[a->unkBC4.byte[0]] = 0;
    }
    jtbl_0071D8D0[a->act[1]](a);
}

/* Plays a motion chosen by the action's variant, waits for the animation to end, then routes to the health or motion
   follow-up. */
void play_variant_motion_then_route(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, a->act[3] + 0x1F, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            route_actor_61c3e0_health_or_motion_completion_candidate(a);
        }
        break;
    }
}

/* Runs the handler for the actor's current step after marking it when it has no health left and, on the first tick,
   showing it with full colour. */
void dispatch_step_5FB3B0(ActorD *a) {
    if (a->unk540 <= 0) {
        a->unk32 = 0xFF;
    }
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unkBB8.byte[3] = 0;
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->unkF4[a->unkBC4.byte[0]] = 0;
    }
    jtbl_0071D8F0[a->act[1]](a);
}

/* Starts motion 0x29 (turning the actor around first when it was playing motion 0x23), waits for the animation, then
   starts action 4 step 3, or step 2 when the actor has no health left. */
void play_turn_motion_then_transition(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->unk520 == 0x23) {
            a->rot[1] += 0x8000;
        }
        a->pos[1] = *(f32 *)&a->unkD44;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0x29, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            if (a->unk540 > 0) {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(a, 4, 3);
            } else {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(a, 4, 2);
            }
        }
        break;
    }
}

/* Step handler: step 0 starts motion 0x2C and activates the track banks, step 1 counts the timer at 0xE down and hands
   over to action 4, step 1 when it runs out; step 5 restarts motion 0x2C. */
void func_005FB7A0(ActorD *a) {
    s16 left;

    a->unkCB0 |= 0x201;
    a->unk546 |= 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0x2C, 0.0f);
        activate_actor_animation_track_banks(a);
        func_006050D0(a);
        break;
    case 1:
        left = a->unkE - 1;
        a->unkE = left;
        if (left < 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(a, 4, 1);
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    case 5:
        a->act[2] = 1;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0x2C, 0.0f);
        activate_actor_animation_track_banks(a);
        break;
    }
}

/* The same step handler with motion 0x30, handing over to action 4, step 5. */
void func_005FBBF0(ActorD *a) {
    s16 left;

    a->unkCB0 |= 0x201;
    a->unk546 |= 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0x30, 0.0f);
        activate_actor_animation_track_banks(a);
        func_006050D0(a);
        break;
    case 1:
        left = a->unkE - 1;
        a->unkE = left;
        if (left < 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(a, 4, 5);
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    case 5:
        a->act[2] = 1;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0x30, 0.0f);
        activate_actor_animation_track_banks(a);
        break;
    }
}

/* Fades the dead actor out over a second: its colour bytes scale down with the time left; when the time is up it starts
   action 5 step 1 and sets its enemy set's byte 0x2A to 2. */
void fade_out_hidden_actor(ActorD *a) {
    s16 span;
    u8 fade;

    a->unk32 = 0xFF;
    a->unkCB0 |= 0x201;
    a->unk546 |= 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk540 = 0;
        span = 60 / D_24B1D0;
        a->unkC = span;
        a->unkE = span;
        break;
    case 1:
        if (--a->unkE <= 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(a, 5, 1);
            a->unkC48 = 2;
            D_0071A030[a->unkBB0].unk2A = 2;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32);
        } else {
            fade = a->unkE * 255 / a->unkC;
            a->unkCE6 = fade;
            a->unkCE5 = fade;
            a->unkCE4 = fade;
            a->unkCE7 = fade;
        }
        break;
    }
    tick_actor_animation_tracks_candidate(a, 0.0f);
}

/* Runs the handler for the actor's current step after setting the actor's flags and, on the first tick, its full
   colour. */
void dispatch_step_5FBE10(ActorD *a) {
    a->unk32 = 0xFF;
    a->unkBBC.byte[1] = 1;
    a->unkCB0 |= 0x301;
    if (a->act[2] == 0) {
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->unkF4[a->unkBC4.byte[0]] = 0;
    }
    jtbl_0071D920[a->act[1]](a);
}

/* Step handler that does nothing. */
void do_nothing_step(ActorD *a) {
}

/* Empty function. */
void func_005FBE90(void) {
}

/* Empty function. */
void func_005FBEA0(void) {
}

/* Empty function. */
void func_005FBEB0(void) {
}

/* Hides the actor and sets its flags for a state that does nothing else. */
void hide_actor_with_flags(ActorD *a) {
    a->unk546 |= 0x1F;
    a->unkBBC.byte[1] = 1;
    a->unkC9E = 1;
    a->visible = 0;
}

#pragma push
/* match: common-subexpression removal off, so field addresses are not kept in saved registers (as in the shared
   copy). */
#pragma opt_common_subs off
/* Builds the actor's matrix from its rotation, applies its pending offsets to its position and clears them. */
void func_005FD3D0(Thing *t) {
    f32 *m = t->mtx;
    f32 v[4];
    f32 q[16];

    flmatInit(m);
    func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
    if (t->unkBA3) {
        flQuatCnv(&FIELD(t, f32, 0xD30), q);
        flmatMul33_2(m, q);
    }
    flvecApplyMat33(v, &FIELD(t, f32, 0xD8), m);
    t->pos[0] += v[0] + FIELD(t, f32, 0xE4);
    t->pos[1] += v[1] + FIELD(t, f32, 0xE8);
    t->pos[2] += v[2] + FIELD(t, f32, 0xEC);
    FIELD(t, f32, 0xE0) = 0.0f;
    FIELD(t, f32, 0xDC) = 0.0f;
    FIELD(t, f32, 0xD8) = 0.0f;
    FIELD(t, f32, 0xEC) = 0.0f;
    FIELD(t, f32, 0xE8) = 0.0f;
    FIELD(t, f32, 0xE4) = 0.0f;
    m[12] = t->pos[0];
    m[13] = t->pos[1];
    m[14] = t->pos[2];
}

/* Builds the actor's matrix from its rotation, applies its pending offsets to its position and clears them. */
void func_0062ECA0(Thing *t) {
    f32 *m = t->mtx;
    f32 v[4];
    f32 q[16];

    flmatInit(m);
    func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
    if (t->unkBA3) {
        flQuatCnv(&FIELD(t, f32, 0xD30), q);
        flmatMul33_2(m, q);
    }
    flvecApplyMat33(v, &FIELD(t, f32, 0xD8), m);
    t->pos[0] += v[0] + FIELD(t, f32, 0xE4);
    t->pos[1] += v[1] + FIELD(t, f32, 0xE8);
    t->pos[2] += v[2] + FIELD(t, f32, 0xEC);
    FIELD(t, f32, 0xE0) = 0.0f;
    FIELD(t, f32, 0xDC) = 0.0f;
    FIELD(t, f32, 0xD8) = 0.0f;
    FIELD(t, f32, 0xEC) = 0.0f;
    FIELD(t, f32, 0xE8) = 0.0f;
    FIELD(t, f32, 0xE4) = 0.0f;
    m[12] = t->pos[0];
    m[13] = t->pos[1];
    m[14] = t->pos[2];
}
#pragma pop
