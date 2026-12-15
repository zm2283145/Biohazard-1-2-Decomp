/* BOTH GAMES | game > enemies > crow > crow.c */
/* The crow (enemy type 5).
 *
 * It stands or flies: t->unkBA5 is set in the air. t->act[0] is its action, t->act[1] the step of that action and
 * t->act[2] where in the step it is. Its actions (D_006D7F90) and the steps that are in this file:
 *
 *   action 1  moving: steps 0 to 2 and 6 rest in one motion each, 7 takes off, 10 func_005B1600 climbs away,
 *             13 func_005B1E70 glides to the pose another machine sent
 *   action 2  attacking (func_005B2000)
 *   action 3  hurt: steps 0 func_005B2FE0, 1 and 2 tick_motion_chain
 *   action 4  down (func_005B3980)
 *   action 5  away: steps 0 and 1 func_005B3A80, 3 hide_variant_e_actor */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"

extern void (*D_006D7FB0[])(Thing *t);
void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 Thing_PickTarget(Thing *t, s32 range);

void func_005B4600(Thing *t, s32 motion, f32 start);
void activate_actor_animation_track_banks(Thing *t);
void set_variant_e_action_and_initialize_transition_candidate(Thing *t, s32 act, s32 step);
void choose_variant_e_state7_or_rotate_followup_candidate(Thing *t);
void rotate_variant_e_followup_state_using_category_cycle_candidate(Thing *t);
s16 func_00603480(void);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);

void apply_root_translation(Thing *t);
extern void (*jtbl_006D8000[])(Thing *t);
extern void (*jtbl_006D7FE8[])(Thing *t);
extern void (*jtbl_006D8020[])(Thing *t);
extern void (*jtbl_23A930)(Thing *t);
#ifndef VERSION_F2
void func_3404F0(f32 *out, f32 *a, f32 *b);
#endif

extern DrawObjFull D_00476DD0[];
extern Npc D_003E8230[];

s8 Thing_Notices(Thing *t, DrawObjFull *target, u32 range, s32 a, f32 far);
void initialize_variant_e_transition_counters_candidate(Thing *t);
extern EnemySet D_0071A030[];
extern u8 D_0023BF7C;

/* Action 1: looks for its target and runs the step. */
void dispatch_variant_e_primary_one_after_shared_target_work_candidate(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 0xA);
    D_006D7FB0[t->act[1]](t);
}

/* Action 1, step 0. Stands in motion 0 until its timer runs out, then goes on to another step. When it notices
   someone it waits out a reaction time and goes for them if they are still there; unk12 sends it off at once. */
void variant_e_idle_motion0(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = func_00603480();
        func_005B4600(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (t->unk12 != 0) {
            choose_variant_e_state7_or_rotate_followup_candidate(t);
            break;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            n = t->unkE - 1;
            t->unkE = n;
            if (n < 0) {
                rotate_variant_e_followup_state_using_category_cycle_candidate(t);
            }
            break;
        }
        if (Thing_PickTarget(t, 0xFA)) {
            t->act[2]++;
            *(s16 *)t->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->unkC86);
        }
        break;
    case 2:
        if (t->unk12 != 0) {
            choose_variant_e_state7_or_rotate_followup_candidate(t);
        } else {
            n = *(s16 *)t->unkC - 1;
            *(s16 *)t->unkC = n;
            if (n < 0) {
                if (Thing_PickTarget(t, 0xFA)) {
                    choose_variant_e_state7_or_rotate_followup_candidate(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Action 1, step 1. As step 0, but plays motion 1 once instead of waiting for a timer. */
void variant_e_motion1_boundary(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005B4600(t, 1, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (t->unk12 != 0) {
            choose_variant_e_state7_or_rotate_followup_candidate(t);
            break;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            rotate_variant_e_followup_state_using_category_cycle_candidate(t);
            break;
        }
        if (Thing_PickTarget(t, 0xFA)) {
            t->act[2]++;
            *(s16 *)t->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->unkC86);
        }
        break;
    case 2:
        if (t->unk12 != 0) {
            choose_variant_e_state7_or_rotate_followup_candidate(t);
        } else {
            n = *(s16 *)t->unkC - 1;
            *(s16 *)t->unkC = n;
            if (n < 0) {
                if (Thing_PickTarget(t, 0xFA)) {
                    choose_variant_e_state7_or_rotate_followup_candidate(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Action 1, step 2. As step 1, with motion 2. */
void variant_e_motion2_boundary(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005B4600(t, 2, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (t->unk12 != 0) {
            choose_variant_e_state7_or_rotate_followup_candidate(t);
            break;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            rotate_variant_e_followup_state_using_category_cycle_candidate(t);
            break;
        }
        if (Thing_PickTarget(t, 0xFA)) {
            t->act[2]++;
            *(s16 *)t->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->unkC86);
        }
        break;
    case 2:
        if (t->unk12 != 0) {
            choose_variant_e_state7_or_rotate_followup_candidate(t);
        } else {
            n = *(s16 *)t->unkC - 1;
            *(s16 *)t->unkC = n;
            if (n < 0) {
                if (Thing_PickTarget(t, 0xFA)) {
                    choose_variant_e_state7_or_rotate_followup_candidate(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Action 1, step 6. As step 0, with motion 6. */
void variant_e_motion6(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = func_00603480();
        func_005B4600(t, 6, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (t->unk12 != 0) {
            choose_variant_e_state7_or_rotate_followup_candidate(t);
            break;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            n = t->unkE - 1;
            t->unkE = n;
            if (n < 0) {
                rotate_variant_e_followup_state_using_category_cycle_candidate(t);
            }
            break;
        }
        if (Thing_PickTarget(t, 0xFA)) {
            t->act[2]++;
            *(s16 *)t->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->unkC86);
        }
        break;
    case 2:
        if (t->unk12 != 0) {
            choose_variant_e_state7_or_rotate_followup_candidate(t);
        } else {
            n = *(s16 *)t->unkC - 1;
            *(s16 *)t->unkC = n;
            if (n < 0) {
                if (Thing_PickTarget(t, 0xFA)) {
                    choose_variant_e_state7_or_rotate_followup_candidate(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Action 1, step 7. Takes off: plays motion 7 up to frame 20 and goes on to step 8. */
void variant_e_motion7_frame20_pause(Thing *t) {
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005B4600(t, 7, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->layers[0].unk0 < 20.0f)) {
            t->unkC82 = 0;
            set_variant_e_action_and_initialize_transition_candidate(t, 1, 8);
        }
        break;
    }
}

/* Action 1, step 10. Climbs 2.5 a frame, nose up, to 1500 above its floor value (pushB.unk6), then goes to action 5,
   step 3 (hidden). */
void func_005B1600(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA5 = 1;
        t->unkCC = 0.0f;
        t->unkD4 = 0.0f;
        t->unkD0 = 2.5f;
        break;
    case 1:
        t->unkC82 = 1;
        if (!(t->pos[1] < (f32)0x5DC + t->pushB.unk6)) {
            t->act[0] = 5;
            t->act[1] = 3;
            t->act[2] = 0;
            t->act[3] = 0;
            return;
        }
        apply_root_translation(t);
        /* @bug: the limit is tested against 0 and not against the height, so it never levels out before the end. */
        if ((f32)0x6A4 + t->pushB.unk6) {
            t->pos[1] += t->unkD0;
            n = t->rot[0] - 0x400;
            t->rot[0] = n;
            if (n < -0xFFF) {
                t->rot[0] = -0x1000;
            }
        } else {
            n = t->rot[0] + 0x400;
            t->rot[0] = n;
            if (n >= 0) {
                t->rot[0] = 0;
            }
        }
        n = t->rot[2];
        if (n > 0) {
            n -= 0x400;
            t->rot[2] = n;
            if (n <= 0) {
                t->rot[2] = 0;
            }
        } else {
            n += 0x400;
            t->rot[2] = n;
            if (n >= 0) {
                t->rot[2] = 0;
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}
#ifndef VERSION_F2

/* Action 1, step 13. Glides to the pose another machine sent over 20 frames, then takes its position, heading, action
   and timers. */
void func_005B1E70(Thing *t) {
    t->unk54A = 5;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkCBC = 20;
        t->unkCB0[0] /= t->unkCBC;
        t->unkCB0[1] /= t->unkCBC;
        t->unkCB0[2] /= t->unkCBC;
        t->unkCC0 /= t->unkCBC;
        func_005B4600(t, 7, 20.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_3404F0(t->pos, t->unkCB0, t->pos);
        t->rot[1] += t->unkCC0;
        if (--t->unkCBC <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)t->unkCA4;
            t->rot[1] = t->unkCBE;
            t->act[0] = t->unkCC2[0];
            t->act[1] = t->unkCC2[1];
            t->act[2] = t->unkCC2[2];
            t->act[3] = t->unkCC2[3];
            *(s16 *)t->unkC = t->unkCC6;
            t->unkE = t->unkCC8;
        }
        break;
    }
}
#endif

/* Action 2: runs the step (jtbl_006D7FE8). */
void func_005B2000(Thing *t) {
    jtbl_006D7FE8[t->act[1]](t);
}

/* Takes the player or NPC the thing's contact record names (its type and number at 0x117 and 0x118) as its target;
   returns 0 when there is none. */
s32 resolve_variant_e_contact_actor(Thing *o) {
    void *p;

    switch (o->parts[35]) {
    case 0:
        p = &D_00476DD0[o->parts[36]];
        break;
    case 1:
        p = &D_003E8230[o->parts[36]];
        break;
    default:
        p = NULL;
        break;
    }
    if (p == NULL) {
        o->unkB1E = 0;
        return 0;
    }
    o->unkC26 = o->unkB1D;
    o->unkB24 = p;
    o->target = p;
    return 1;
}

/* Action 3: raises flag 0x10 of its set and runs the step (jtbl_006D8000). */
void dispatch_variant_e_reaction_state_and_embedded_motion10_candidate(Thing *t) {
    D_0071A030[t->set].unk45 |= 0x10;
    jtbl_006D8000[t->act[1]](t);
}

/* Action 3, step 0. Plays motion 0x10, then takes to the air (action 1, step 8) with motion 7 from frame 20. */
void func_005B2FE0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005B4600(t, 0x10, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_005B4600(t, 7, 20.0f);
            activate_actor_animation_track_banks(t);
            set_variant_e_action_and_initialize_transition_candidate(t, 1, 8);
        }
        break;
    }
}

/* Action 3, steps 1 and 2. Plays motions 0x18, 0x14 and 0x16 one after another, then takes to the air like step 0. */
void tick_motion_chain(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005B4600(t, 0x18, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            func_005B4600(t, 0x14, 0.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            func_005B4600(t, 0x16, 0.0f);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_005B4600(t, 7, 20.0f);
            activate_actor_animation_track_banks(t);
            set_variant_e_action_and_initialize_transition_candidate(t, 1, 8);
        }
        break;
    }
}

/* Action 4: marks it as down (flags 0x201) and runs the step (jtbl_23A930). */
void func_005B3980(Thing *t) {
    t->unk54A |= 4;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    (&jtbl_23A930)[t->act[1]](t);
}

/* Loops motion 0x15; step 5 starts it again. */
void func_005B39C0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005B4600(t, 0x15, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 5:
        t->act[2] = 1;
        func_005B4600(t, 0x15, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    }
}

/* Action 5: runs the step (jtbl_006D8020). */
void func_005B3A60(Thing *t) {
    jtbl_006D8020[t->act[1]](t);
}

/* Action 5, steps 0 and 1. Hidden until its set starts, then flies in circles with motion 7, turning at the rate in
   unkBAC[5]. */
void func_005B3A80(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->visible = 1;
            func_005B4600(t, 7, 20.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        t->rot[1] += (s16)((s8)t->unkBAC[5] << 8);
        break;
    }
}

/* Action 5, step 3. Hides it, takes it out of play and marks its set (3). */
void hide_variant_e_actor(Thing *o) {
    o->visible = 0;
    o->unk54A = 0x1F;
    o->unk32 = 0xFF;
    o->unkBA5 = 1;
    o->unkC94 |= 0x209;
    o->unkC2B = 3;
    D_0071A030[o->set].unk2A = 3;
}

/* Chooses what to do about its target. It keeps flying (action 1, step 8) when the target has one of the status bits
   0x2000178, is in action 5 or is not noticed within 800; else it attacks (action 2), with step 0 ten times in 16 and
   step 1 otherwise. With unk12 set it climbs away (action 1, step 10). */
void choose_variant_e_action(Thing *t) {
    DrawObjFull *target = t->target;

    if (target != NULL) {
        t->unkBE8[0] = t->act[0];
        t->unkBE8[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        if (t->unk12 != 0) {
            t->act[0] = 1;
            t->act[1] = 0xA;
        } else if ((target->unkBA0 & 0x2000178) || target->act[0] == 5) {
            t->act[0] = 1;
            t->act[1] = 8;
        } else if (!Thing_Notices(t, target, 0x10000, 10, 800.0f)) {
            t->act[0] = 1;
            t->act[1] = 8;
        } else if ((random_number(1) & 0xF) < 10) {
            t->act[0] = 2;
            t->act[1] = 0;
        } else {
            t->act[0] = 2;
            t->act[1] = 1;
        }
        initialize_variant_e_transition_counters_candidate(t);
        t->unkC36 = 1;
    }
}

/* Does nothing: it reads the sub-step of a moving enemy with a target and drops it.
   match: the read stays only as a volatile one; the function is static so its callers keep their registers. */
static void variant_e_transition_field_reads_without_state_mutation(Thing *t) {
    if (t->target != NULL) {
        if (t->act[0] == 1) {
            *(volatile u8 *)&t->act[2];
        }
    }
}

/* Sets the timers a step starts with: action 1 lasts a random time at step 0 and 2 to 10 seconds at step 8. */
void initialize_variant_e_transition_counters_candidate(Thing *t) {
    t->unkE = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = func_00603480();
            break;
        case 8:
            t->unkE = ((random_number(1) % 9) + 2) * 60 / D_0023BF7C;
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
        break;
    }
    variant_e_transition_field_reads_without_state_mutation(t);
}

/* Starts action 3 for a hit of strength k (0 to 2): steps 0 to 2 on the ground, 3 to 5 in the air. */
void func_005B4530(Thing *t, u8 k) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (k) {
    case 0:
        if (t->unkBA5 != 0) {
            t->act[1] = 3;
        } else {
            t->act[1] = 0;
        }
        break;
    case 1:
        if (t->unkBA5 != 0) {
            t->act[1] = 4;
        } else {
            t->act[1] = 1;
        }
        break;
    case 2:
        if (t->unkBA5 != 0) {
            t->act[1] = 5;
        } else {
            t->act[1] = 2;
        }
        break;
    }
}

/* Starts action 3 at step 6 on the ground, or 7 in the air. */
void func_005B45C0(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unkBA5 != 0) {
        t->act[1] = 7;
    } else {
        t->act[1] = 6;
    }
}

/* Shows one of the first two model parts and hides the other, by the motion and, for three motions, its frame. */
void set_variant_e_flags(Thing *t) {
    switch ((u16)t->layers[0].frame) {
    case 0x96:
        if (t->layers[0].unk0 < 10.0f) {
            t->parts[0] = 0;
            t->parts[1] = 1;
        } else {
            t->parts[0] = 1;
            t->parts[1] = 0;
        }
        break;
    case 0x12C:
    case 0x12D:
        if (t->layers[0].unk0 < 1.0f) {
            t->parts[0] = 0;
            t->parts[1] = 1;
        } else {
            t->parts[0] = 1;
            t->parts[1] = 0;
        }
        break;
    case 0x64:
    case 0x65:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x69:
    case 0x6A:
        t->parts[0] = 0;
        t->parts[1] = 1;
        break;
    default:
        t->parts[0] = 1;
        t->parts[1] = 0;
        break;
    }
}

/* Moves the crow by its motion's step, turned by its heading and scaled. */
void apply_root_translation(Thing *t) {
    Mat44 rot;
    Mat44 scale;
    f32 move[3];

    flmatInit((f32 *)&rot);
    func_00340310(0, t->rot[1], 0, (f32 *)&rot);
    if (!(t->unk54A & 8)) {
        flmatMakeScale((f32 *)&scale, t->scale[0], 1.0f, t->scale[2]);
        flmatMul2((f32 *)&rot, (f32 *)&scale);
    }
    t->unk54A &= 0xFFF7;
    flvecApplyMat33(move, t->unk4E4, (f32 *)&rot);
    move[0] *= t->unkF0;
    move[1] *= t->unkF0;
    move[2] *= t->unkF0;
    t->pos[0] += move[0];
    t->pos[1] += move[1];
    t->pos[2] += move[2];
}
