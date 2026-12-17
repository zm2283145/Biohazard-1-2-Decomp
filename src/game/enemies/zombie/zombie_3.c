/* BOTH GAMES | game > enemies > zombie > zombie_3.c */
/* GAME.BIN: changing an enemy's motion, with the blend time that suits the change. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"

/* A target as test_actor_related_target_vertical_and_state_action_admission_candidate sees it. */
typedef struct {
    u8 unk0[8];
    u8 act;             /* 0x008 */
    u8 unk9[0x38 - 0x9];
    f32 pos[3];         /* 0x038 */
    u8 unk44[0xBA0 - 0x44];
    s32 status;         /* 0xBA0 */
} Target;

extern u8 D_0023BF7C;           /* frames per game frame (1, or 2 at 30 fps) */
extern void (*D_006E57A0[])(Thing *t);
extern void (*D_006E5770[])(Thing *t);
extern u8 D_0071A069[][0x60];   /* per enemy set (D_0071A030 + 0x39): its tries */
extern void (*D_006E5740[])(Thing *t);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);

/* Starts action act, step step on t (the old pair kept in unkBE8), and picks the motion change
   that suits it. */
void func_006782F0(Thing *t);

void func_00679510(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);   /* > 0: the motion has ended */
void publish_actor_category_dependent_c36_event_selector_candidate(Thing *t, s32 n);
void func_00665240(Thing *t);
s32 Zombie_RunScriptOp(Thing *t);
s32 flGetHierarchySI(const f32 *pos, s8 group);
void Nav_GetNodePos(u8 *route, u8 node);
s16 func_00346C50(const f32 *from, const f32 *to);
u8 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(Thing *t, s16 turn, s16 step);
s32 func_00605BB0(Thing *t, u8 a);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start, f32 blend);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 se);
void configure_one_animation_track_from_category_motion_descriptor_candidate(Thing *t, s16 motion, s8 layer, f32 start, f32 blend);

void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_006782F0(t);
    if ((u8)act == 2 && ((u32)(u8)step <= 2 || (u8)step == 8)) {
        publish_actor_category_dependent_c36_event_selector_candidate(t, 5);
        return;
    }
    if (t->unkBE8[0] == 4) {
        if (t->unkBE8[1] == 8 || t->unkBE8[1] == 10 || t->unkBE8[1] == 11) {
            publish_actor_category_dependent_c36_event_selector_candidate(t, 4);
        } else {
            publish_actor_category_dependent_c36_event_selector_candidate(t, 3);
        }
    } else {
        publish_actor_category_dependent_c36_event_selector_candidate(t, 0);
    }
}

#ifdef VERSION_F2
extern void (*D_00726DD0[])(Thing *t);
#endif
/* Unless test_actor_room_owner_authority_when_session_submode_requires_it_candidate hands t to its kind's handler (D_006E5770), action 1 step 0 (0x18 for kind
   6, 0x19 for 9) and func_006782F0. */
void route_actor_authority_to_alternate_control_bank_or_local_default_candidate(Thing *t) {
    if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) == 0) {
        t->unkBE8[0] = t->act[0];
        t->unkBE8[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        if (t->unk4 == 6) {
            t->act[0] = 1;
            t->act[1] = 0x18;
        } else if (t->unk4 == 9) {
            t->act[0] = 1;
            t->act[1] = 0x19;
        } else {
            t->act[0] = 1;
            t->act[1] = 0;
        }
        func_006782F0(t);
    } else {
#ifdef VERSION_F2
        D_00726DD0[t->unk4](t);
#else
        D_006E5770[t->unk4](t);
#endif
    }
}

#ifdef VERSION_F2
extern void (*D_00726E00[])(Thing *t);
#endif
/* A thing that isn't ours to run waits (action 2 step 7 for kind 6, 1 step 0x19 for kind 9, else
   1 step 0); ours runs its kind's handler from D_006E57A0. */
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t) {
    if (!test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t)) {
        t->unkBE8[0] = t->act[0];
        t->unkBE8[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        if (t->unk4 == 6) {
            t->act[0] = 2;
            t->act[1] = 7;
        } else if (t->unk4 == 9) {
            t->act[0] = 1;
            t->act[1] = 0x19;
        } else {
            t->act[0] = 1;
            t->act[1] = 0;
        }
        func_006782F0(t);
    } else {
#ifdef VERSION_F2
        D_00726E00[t->unk4](t);
#else
        D_006E57A0[t->unk4](t);
#endif
    }
}

/* Turns t by turn when it is within step either way (1), else by step towards it (0). */
u8 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(Thing *t, s16 turn, s16 step) {
    u8 r;

    if (turn <= step && turn >= -step) {
        t->rot[1] += turn;
        r = 1;
    } else {
        if (turn > 0) {
            t->rot[1] += step;
        } else {
            t->rot[1] -= step;
        }
        r = 0;
    }
    return r;
}

/* Tries func_00665240 until Zombie_RunScriptOp says it worked, counting the tries (unkD7B, kept in
   its enemy set too); unkC36 0x34. */
void func_006651B0(Thing *t) {
    s8 done = 0;

    while (!done) {
        func_00665240(t);
        done = Zombie_RunScriptOp(t);
        t->unkD7B++;
    }
    t->unkD78 = 0;
    D_0071A069[t->set][0] = t->unkD7B;
    t->unkC36 = 0x34;
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Starts motion (mode 1: configure_one_animation_track_from_category_motion_descriptor_candidate's way); the same motion just runs on. */
void func_00678E60(Thing *t, s32 motion, s8 mode) {
    f32 start;
    f32 blend = 10.0f * (f32)(u32)D_0023BF7C;
    s16 cur = t->unk520;

    start = 0.0f;
    if (cur != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        } else if (t->act[0] == 1) {
            if ((motion > 0 && motion <= 3) || (cur > 0 && cur < 4)) {
                blend = 20.0f * (f32)(u32)D_0023BF7C;
            } else if (motion == 8) {
                blend = 5.0f * (f32)(u32)D_0023BF7C;
            } else if (t->act[1] == 6 && (cur == 8 || cur == 12 || cur == 14)) {
                blend = 20.0f * (f32)(u32)D_0023BF7C;
            } else if (cur == 8 && (motion == 0x66 || motion == 0x67)) {
                blend = 15.0f * (f32)(u32)D_0023BF7C;
            } else if ((cur == 0x66 || cur == 0x67) && motion == 5) {
                blend = 15.0f * (f32)(u32)D_0023BF7C;
            }
        } else if (t->act[0] == 4) {
            if ((cur == 0x36 && motion == 0x33) || (cur == 0x37 && motion == 0x32)) {
                blend = 20.0f;
            } else {
                blend = 10.0f;
            }
        } else if (t->act[0] == 5) {
            if (t->unkBE8[0] == 4 && (t->unkBE8[1] == 10 || t->unkBE8[1] == 11) && (cur == 0x32 || cur == 0x33)) {
                blend = 0.0f;
            } else if ((cur == 0x57 && motion == 0x58) || (cur == 0x58 && motion == 0x68)) {
                blend = 10.0f;
            }
        } else if (t->act[0] == 2) {
            if (cur == 0x6B && motion == 0x6F) {
                blend = 0.0f;
            }
            if (cur == 0x6F && motion == 0x70) {
                blend = 0.0f;
            }
            if (cur == 0x70 && motion == 0x6C) {
                blend = 0.0f;
            }
        }
        if (cur == 7 && motion == 5) {
            start = 62.0f;
        } else if (motion == 8 && t->unkC37) {
            start = 56.0f;
        }
        switch (mode) {
        case 1:
            configure_one_animation_track_from_category_motion_descriptor_candidate(t, motion, 1, start, blend);
            break;
        default:
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, start, blend);
            break;
        }
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}
/* Starts motion from frame start: blend -5 (action 1 step 11) or 5 (action 1) per game frame,
   none otherwise. */
#ifdef NON_MATCHING   /* 7 words: the original also loads 5 for a last act[0] test that does nothing */
#pragma opt_propagation off
#pragma opt_propagation reset
#endif

#ifdef VERSION_F2
extern u8 D_0071A05A[];
#endif
/* Sound 0x32 for t, or (found) its route from the node at its feet and sound 0x1E. */
#ifdef VERSION_F2
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Thing *t, s32 flag) {
    FIELD(t, u8, 0xC48) = 0;
    D_0071A05A[FIELD(t, u8, 0xBB0) * 0x60] = 0;
    if (flag == 0) {
#else
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Thing *t, s32 found) {
    t->unkC2B = 0;
    if (found == 0) {
#endif
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
    } else {
#ifdef VERSION_F2
        Nav_GetNodePos((u8 *)t + 0xC60, flGetHierarchySI(t->pos, -1));
#else
        Nav_GetNodePos(t->unkC44, flGetHierarchySI(t->pos, -1));
#endif
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x1E);
    }
}

/* Whether t is down (unk544) and its set's entry is 1. */
s32 test_actor_nonpositive_health_and_roster_status_one_candidate(Thing *t) {
    if (FIELD(t, s16, 0x544) > 0) {
        return 0;
    }
    return D_0071A074[t->set * 0x60] == 1;
}

/* t's colour back to opaque white. */
void reset_actor_four_target_selection_bytes_to_ff_candidate_0067A880(Thing *t) {
    t->color[2] = 0xFF;
    t->color[1] = 0xFF;
    t->color[0] = 0xFF;
    t->color[3] = 0xFF;
}

/* route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260 for another state: the old action is kept first; a thing that isn't ours waits
   (action 1 step 0x18 for kind 6, 0x19 for kind 9, else 0), ours runs D_006E5740. */
void save_actor_prior_state_then_route_initial_authority_bank_candidate(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (!test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t)) {
        if (t->unk4 == 6) {
            t->act[0] = 1;
            t->act[1] = 0x18;
        } else if (t->unk4 == 9) {
            t->act[0] = 1;
            t->act[1] = 0x19;
        } else {
            t->act[0] = 1;
            t->act[1] = 0;
        }
        func_006782F0(t);
    } else {
        D_006E5740[t->unk4](t);
    }
}

/* Whether t can go for its target: known for long enough (unkBF8 >= 4000), t not idle or in
   action 2, the target not more than 100 above it, not in a state that rules it out (status
   0x22000178) and not in action 5. */
s32 test_actor_related_target_vertical_and_state_action_admission_candidate(Thing *t) {
    Target *p = t->target;

    if (p == NULL) {
        return 0;
    }
    if (t->unkBF8[(u8)t->unkC25][t->unkC26] <= 3999) {
        return 0;
    }
    if (t->act[0] == 0) {
        return 0;
    }
    if (t->act[0] == 2) {
        return 0;
    }
    if ((s32)(t->pos[1] + 100.0f) < (s32)p->pos[1]) {
        return 0;
    }
    if ((p->status & 0x22000178) || p->act == 5) {
        return 0;
    }
    return 1;
}

/* turn_actor_yaw_by_signed_error_with_bounded_step_candidate with the turn from t's heading to the direction of pos. */
void turn_actor_toward_world_position_with_bounded_step_candidate(Thing *t, f32 *pos, s16 a) {
    turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, func_00346C50(t->pos, pos) - t->rot[1], a);
}

/* Sets t's unkC36 for event n (0 ours only, by unkBA4; kind 6 has its own), unless unkB9C. */
void publish_actor_category_dependent_c36_event_selector_candidate(Thing *t, s32 n) {
    u8 m;

    switch ((s8)n) {
    case 0:
        if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) && t->unkB9C == 0) {
            if (t->unkBA4 != 0) {
                if (t->unk4 == 6) {
                    m = 0x2C;
                } else {
                    m = 0x29;
                }
            } else {
                if (t->unk4 == 6) {
                    m = 0x2B;
                } else {
                    m = 0x28;
                }
            }
        } else {
            return;
        }
        break;
    case 1:
        if (t->unkB9C != 0) {
            return;
        }
        if (t->unk4 == 6) {
            m = 0x2D;
        } else {
            m = 0x2A;
        }
        break;
    case 3:
        if (t->unkB9C != 0) {
            return;
        }
        m = 0xA;
        break;
    case 4:
        if (t->unkB9C != 0) {
            return;
        }
        if (t->unk4 == 6) {
            m = 0x21;
        } else {
            m = 0x1F;
        }
        break;
    case 5:
        if (t->unkB9C != 0) {
            return;
        }
        if (t->unk4 == 6) {
            m = 0x2F;
        } else {
            m = 0x2E;
        }
        break;
    default:
        return;
    }
    t->unkC36 = m;
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* func_00678E60 from frame start, with fewer special blends. */
void func_00679280(Thing *t, s32 motion, s8 mode, f32 start) {
    f32 blend = 10.0f * (f32)D_0023BF7C;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (t->act[0] == 2) {
            if (t->act[1] == 10) {
                blend = 0.0f;
            }
        } else if (t->act[0] == 5 && cur == 0x5B && motion == 5) {
            blend = 10.0f;
        }
        switch (mode) {
        case 1:
            configure_one_animation_track_from_category_motion_descriptor_candidate(t, motion, 1, start, blend);
            break;
        default:
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, start, blend);
            break;
        }
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* func_00678E60 without blending. */
void func_00679370(Thing *t, s32 motion, s8 mode) {
    f32 start = 0.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (cur == 7 && motion == 5) {
            start = 62.0f;
        } else if (motion == 8 && t->unkC37) {
            start = 56.0f;
        }
        switch (mode) {
        case 1:
            configure_one_animation_track_from_category_motion_descriptor_candidate(t, motion, 1, start, 0.0f);
            break;
        default:
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, start, 0.0f);
            break;
        }
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* Action 3: step 6 (kind 6), 8 (9), else by its 0x140 (0: 2, 1: 3, 2: func_00679510), with unkBA3. */
void enter_actor_primary_three_alternate_response_from_type_and_byte140_candidate(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unk4 == 6) {
        t->act[1] = 6;
        t->unkBA3 = 2;
    } else if (t->unk4 == 9) {
        t->act[1] = 8;
        t->unkBA3 = 1;
    } else {
        switch (FIELD(t, u8, 0x140)) {
        case 0:
            t->act[1] = 2;
            t->unkBA3 = 1;
            break;
        case 1:
            t->act[1] = 3;
            t->unkBA3 = 1;
            break;
        case 2:
            func_00679510(t);
            if (FIELD(t, u8, 0xB1F) == 0) {
                t->unkBA3 = 2;
            } else {
                t->unkBA3 = 1;
            }
            break;
        }
    }
}

/* route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260 when func_00605BB0 says so for unkD55; else action 1 (step 0x19 with unk4 at 9,
   else 0). */
void route_actor_target_gate_to_controlled_reset_or_category_idle_candidate(Thing *t) {
    if (func_00605BB0(t, t->unkD55)) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
    } else if (t->unk4 == 9) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x19);
    } else {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0);
    }
}

/* Brings both pushes' v back toward 0 by 200: up (from below) when unkD45 is 1, else down. */
void decay_two_actor_incline_response_halves_toward_zero_by_sign_mode_candidate(Thing *t) {
    if (t->unkD45 == 1) {
        t->pushA.v += 200;
        if (t->pushA.v > 0) {
            t->pushA.v = 0;
        }
        t->pushB.v += 200;
        if (t->pushB.v > 0) {
            t->pushB.v = 0;
        }
    } else {
        t->pushA.v -= 200;
        if (t->pushA.v < 0) {
            t->pushA.v = 0;
        }
        t->pushB.v -= 200;
        if (t->pushB.v < 0) {
            t->pushB.v = 0;
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/zombie/zombie_11_f2.c. */
/* Whether t is in action 3 at step 2, 3, 4, 6 or 8. */
static s32 test_actor_primary_three_substates_two_three_four_six_eight_candidate(Thing *t) {
    if (t->act[0] != 3) {
        return 0;
    }
    if (t->act[1] == 2) {
        return 1;
    }
    if (t->act[1] == 3) {
        return 1;
    }
    if (t->act[1] == 4) {
        return 1;
    }
    if (t->act[1] == 6) {
        return 1;
    }
    return t->act[1] == 8;
}

/* NOT USED BY FILE 2: its own is in game/enemies/zombie/zombie_11_f2.c. */
/* Whether t is neither in action 3 at step 2, 3, 4, 6 or 8 nor in action 4 at step 0, 2 or 7 to 11. */
s32 test_actor_state_outside_specific_primary_three_four_actions_candidate(Thing *t) {
    if (test_actor_primary_three_substates_two_three_four_six_eight_candidate(t)) {
        return 0;
    }
    if (t->act[0] == 4) {
        if (t->act[1] == 0) {
            return 0;
        }
        if (t->act[1] == 2) {
            return 0;
        }
        if (t->act[1] == 7) {
            return 0;
        }
        if (t->act[1] == 8) {
            return 0;
        }
        if (t->act[1] == 9) {
            return 0;
        }
        if (t->act[1] == 10) {
            return 0;
        }
        if (t->act[1] == 11) {
            return 0;
        }
    }
    return 1;
}
