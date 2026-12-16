/* BOTH GAMES | game > enemies > regis licker > regis_licker.c */
/* Regis Licker (type 20). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"
#include "item.h"
#include "job.h"
#include "options.h"
#include "vu0.h"
#include "regis_licker.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(Thing *t);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 bank, s32 a);
extern f32 D_006F4DC8[][3];
extern void (*jtbl_006D64A8[])(Thing *t);
extern void (*jtbl_006D64C0[])(Thing *t);
extern void (*jtbl_006D64D0[])(Thing *t);

void select_related_actor_motion_or_tick_when_already_selected_candidate(Thing *t, s32 motion, f32 start);

u8 tick_related_actor_blended_motion_and_consume_root_delta_candidate_00580E50(DrawObjFull *o, f32 speed);
extern void (*jtbl_23A850)(Thing *t);

/* Runs the handler for the actor's sub-action from the idle table jtbl_006D64A8. */
void dispatch_related_actor_idle_turn_and_timed_wait_with_embedded_idle_policy_candidate(Thing *t) {
    jtbl_006D64A8[t->act[1]](t);
}

/* Idles in motion 0 until the wait ends, then moves the actor to action 1, sub-action 1 when a target within 400 units
   is admitted. */
void func_0057F400(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (t->unkE > 0) {
            t->unkE--;
        } else if (Thing_PickTarget(t, 0xFA)) {
            if (test_and_apply_related_actor_interaction_admission_candidate(t, t->target, 0x10000, 0xE, 400.0f)) {
                set_related_actor_action_and_initialize_transition_candidate(t, 1, 1);
            }
        }
        break;
    }
}

/* Starts motion 0 on the related actor, counts down its wait, then returns it to action 1. */
void suppress_contact_queue(Thing *t) {
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (--t->unkE < 0) {
            set_related_actor_action_and_initialize_transition_candidate(t, 1, 0);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Runs the handler for the actor's sub-action from the attack table jtbl_006D64C0. */
void dispatch_related_actor_attack_and_apply_pitch_blended_joint_scale_candidate(Thing *t) {
    jtbl_006D64C0[t->act[1]](t);
}

/* Plays an attack aimed up or down by the pitch blend, stretching the matrix of one model part by the scale at 0xC40,
   then goes back to action 1. */
void func_0057F680(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        RegisLicker_AimTongueSlash(t);
        t->parts[33] &= 0xFE;
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x3E, 1);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, D_006F4DC8[t->unkBA1][0]) > 0) {
            set_related_actor_action_and_initialize_transition_candidate(t, 1, 0);
        }
        if (FIELD(t, f32, VER(0xC40, 0xC5C)) != 1.0f) {
            flmatScaleFactor33((Mat44 *)(*(u8 **)((u8 *)t->model + 0x890) + 0x40), 1.0f, 1.0f,
                               FIELD(t, f32, VER(0xC40, 0xC5C)));
        }
        break;
    case 2:
        if (tick_related_actor_blended_motion_and_consume_root_delta_candidate_00580E50((DrawObjFull *)t, D_006F4DC8[t->unkBA1][0]) > 0) {
            set_related_actor_action_and_initialize_transition_candidate(t, 1, 0);
        }
        if (FIELD(t, f32, VER(0xC40, 0xC5C)) != 1.0f) {
            flmatScaleFactor33((Mat44 *)(*(u8 **)((u8 *)t->model + 0x890) + 0x40), 1.0f, 1.0f,
                               FIELD(t, f32, VER(0xC40, 0xC5C)));
        }
        break;
    }
}

/* Sets bit 0x10 of the actor's set record and runs the handler for its sub-action from jtbl_006D64D0. */
void related_actor_variant_motion_dispatch_with_class_flag_candidate(Thing *t) {
    D_0071A075[t->set * 0x60] |= 0x10;
    jtbl_006D64D0[t->act[1]](t);
}

/* Plays a reaction motion (0xB + act[3]), then picks the next action by health. */
void func_00580100(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(t, t->act[3] + 0xB, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            finish_related_actor_reaction_by_health_candidate(t);
        }
        break;
    }
}

/* Sets the actor's 0x301 flags and runs the handler for its sub-action from jtbl_23A850. */
void func_00580290(Thing *t) {
    t->unk32 = 0xFF;
    t->unkC94 |= 0x301;
    (&jtbl_23A850)[t->act[1]](t);
}

#ifdef VERSION_F1
/* Action 2, step 1: shoots its tongue toward the target's bone with motion 5, rotates the head bone toward the goal
   and switches to step 2 if the target is snared. */
void RegisLicker_TongueSnare(Thing *t) {
    RegisVec3 baseAxis = D_006D64F0;
    f32 dir[3];
    RegisVec3 headPos;
    Mat44 m;
    f32 q[4];
    Thing *target = t->target;
    f32 dist;

    if (target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(t, 5, 0.0f);
        activate_actor_animation_track_banks(t);
        *(RegisVec3 *)t->goalPos = *(RegisVec3 *)((RegisBones *)target->model)->targetBone->world[3];
        t->vel[0] = (t->pos[0] - t->goalPos[0]) / 38.0f * D_0023BF7C;
        t->vel[1] = 0.0f;
        t->vel[2] = (t->pos[2] - t->goalPos[2]) / 38.0f * D_0023BF7C;
        headPos = *(RegisVec3 *)((RegisBones *)t->model)->headBone->world[3];
        dist = flvecCalcDistance(headPos.v, t->goalPos);
        if (!(dist <= 300.0f)) {
            dist = 300.0f;
        }
        t->unkC40 = dist / (headPos.v[1] - t->goalPos[1]);
        t->grabAnswer = 0;
        t->contactFlags &= ~1;
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x3F, 1);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, D_006F4DC8[t->speedRow][0]) > 0) {
            RegisLicker_ChooseNextAction(t);
        } else if (t->grabAnswer == 1 && Thing_TakeCandidateTarget(t) != 0) {
            set_related_actor_action_and_initialize_transition_candidate(t, 2, 2);
        }
        headPos = *(RegisVec3 *)((RegisBones *)t->model)->headBone->world[3];
        func_00340410(dir, t->goalPos, headPos.v);
        if (dir[0] != 0.0f || dir[1] != 0.0f || dir[2] != 0.0f) {
            flvecRotY(dir, D_00239E18 * (f32)(s32)(u16)(-t->rot[1]) / 65536.0f);
            flvecNormalize(dir);
            build_direction_pair_quaternion_from_normalized_sum_candidate(baseAxis.v, dir, q);
            flQuatCnv(q, &m);
            flmatMul33_2(((RegisBones *)t->model)->headBone->local, &m);
        }
        if (!(t->motionTracks[0].frame < 40.0f)) {
            func_003404F0(t->goalPos, t->goalPos, t->vel);
        }
        if (t->unkC40 != 1.0f) {
            f32 s;
            f32 f = t->motionTracks[0].frame;

            if (f <= 36.0f) {
                s = 1.0f + (t->unkC40 - 1.0f) / 36.0f * f;
            } else {
                s = t->unkC40 - (t->unkC40 - 1.0f) / 36.0f * (f - 36.0f);
            }
            s /= t->scale[2];
            flmatScaleFactor33((Mat44 *)((RegisBones *)t->model)->scaleBone->local, 1.0f, 1.0f, s);
        }
        break;
    }
}

/* Action 2, step 2: holds the snared victim in motion 6 while scaling its tongue, then finishes the pull in
   motion 7. */
void RegisLicker_PullHeldVictim(Thing *t) {
    Thing *target = t->target;
    s16 diff;
    s32 absDiff;
    s16 step;
    RegisTask *task;
    f32 s;

    if (target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(t, 6, 0.0f);
        activate_actor_animation_track_banks(t);
        t->timer1 = 4;
        ((RegisView *)t)->unkD32 = 1;
        break;
    case 1:
        if (D_003065AA[0] == 2 && D_003065AA[1] == 0x23) {
            diff = -t->rot[1];
            absDiff = diff < 0 ? -diff : diff;
            step = absDiff / 2;
            if (step != 0) {
                t->rot[1] += S16_ClampAbs(diff, step);
            }
        }
        if (t->grabAnswer == 4 || ((RegisView *)target)->grabMotion != 0xB0) {
            t->act[2]++;
            select_related_actor_motion_or_tick_when_already_selected_candidate(t, 7, 0.0f);
        } else if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2 && --t->timer1 <= 0) {
            t->act[2]++;
            target->grabAnswer = 0x63;
            select_related_actor_motion_or_tick_when_already_selected_candidate(t, 7, 0.0f);
        }
        if (t->motionTracks[0].frame == 10.0f) {
            task = create_callback_task(t, task_copy_anchor_matrices_and_delay_offset_for_f6_motion_windows_candidate);
            if (task != NULL) {
                ((RegisView *)t)->unkD32 = 0;
                task->kind = 0x23;
            }
        }
        t->unkC40 = (((RegisBones *)t->model)->headBone->world[3][1] -
                     ((RegisBones *)target->model)->targetBone->world[3][1]) /
                    50.0f / t->scale[1];
        flmatScaleFactor33((Mat44 *)((RegisBones *)t->model)->scaleBone->local, 1.0f, 1.0f, t->unkC40);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                RegisLicker_ChooseNextAction(t);
            } else {
                set_related_actor_action_and_initialize_transition_candidate(t, 4, 0);
            }
        }
        if (t->motionTracks[0].frame == 34.0f) {
            ((RegisView *)t)->unkD32 = 1;
        }
        s = t->unkC40 - t->motionTracks[0].frame * ((t->unkC40 - 1.0f) / t->motionTracks[0].endFrame);
        s /= t->scale[2];
        flmatScaleFactor33((Mat44 *)((RegisBones *)t->model)->scaleBone->local, 1.0f, 1.0f, s);
        break;
    }
}

/* Action 2, step 3: chains motions 8, 9 and 10 with paired hit descriptors (0x58/0x84, then 0x59/0x85). */
void RegisLicker_TripleSlash(Thing *t) {
    t->noHitTimer = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(t, 8, 0.0f);
        activate_actor_animation_track_banks(t);
        t->timer1 = 2;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2 && --t->timer1 <= 0) {
            t->act[2]++;
        }
        break;
    case 2:
        t->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(t, 9, 0.0f);
        activate_actor_animation_track_banks(t);
        t->contactFlags &= ~1;
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x58, 1);
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x84, 1);
        t->timer0 = 0;
        t->timer1 = 2;
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2 && --t->timer1 <= 0) {
            t->act[2]++;
            t->contactFlags |= 1;
        }
        break;
    case 4:
        t->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(t, 10, 0.0f);
        t->contactFlags &= ~1;
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x59, 1);
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x85, 1);
        return;
    case 5:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            RegisLicker_ChooseNextAction(t);
        }
        break;
    }
}
#endif
