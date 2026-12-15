// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > partner ai > fighting_steps.c */
/* SINGLE.BIN, the computer-controlled partner: the steps a plan of fighting_plans.c is made of: wait for an opening, go
   near the enemy or away from it, and attack so many times. */
#include "partner_ai.h"

s32 single_policy_optional_gate_always_false(DrawObjFull *obj, s32 k);
s32 dispatch_alt_task_with_status(DrawObjFull *obj, s32 k);
extern PartnerStep jtbl_00839C10[];
extern PartnerStep jtbl_00839C70[];
s32 Char_IsInFrontOf(DrawObjFull *t, DrawObjFull *obj, s32 mode);

#ifdef VERSION_F2   /* File 2 keeps a thing's def 0x18 higher (thing.h gives File 1's layout) */
#define THING_DEF(t) (*(u16 *)((u8 *)(t) + 0xBD2))
#else
#define THING_DEF(t) ((t)->def)
#endif

/* Thinking step 0xD (0x12C frames, 0x258 on normal) */
s32 run_nested_cond13_0feee004(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = 0;
        obj->unk1040 = D_00306590.unkC ? 0x12C : 0x258;
        obj->unk1044 = 0;
    case 1:
        if (dispatch_single_policy_condition_by_id(obj, 0xD)) {
            return 1;
        }
        if (single_actor_ready_for_policy_action_candidate(obj, 0) && evaluate_single_policy_interruption_mask(obj, 0xFEEE004)) {
            obj->unkFFC[2]++;
            obj->unkFFC[3] = 100;
        }
        break;
    case 2:
        if (dispatch_single_policy_condition_by_id(obj, 0xD)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

/* Thinking step 0x16 */
s32 run_nested_cond22_0efbd004(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x3C : 0x78;
        obj->unk1040 = D_00306590.unkC ? 0x1C2 : 0x384;
        obj->unk1044 = 0;
    case 1:
        if (dispatch_single_policy_condition_by_id(obj, 0x16)) {
            return 1;
        }
        if (single_actor_ready_for_policy_action_candidate(obj, 0) && !single_policy_optional_gate_always_false(obj, 2) && evaluate_single_policy_interruption_mask(obj, 0xEFBD004)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

/* Thinking step 2 (as step 1) */
s32 run_nested_alt_task2_random(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x12C : 0x258;
        obj->unk1044 = 0;
        obj->unk1048 |= (random_number(1) & 0xFFFF) % 100 < 70 ? 0x10 : 0;
    case 1:
        if (dispatch_alt_task_with_status(obj, 2)) {
            return 1;
        }
        if (single_actor_ready_for_policy_action_candidate(obj, 0) && evaluate_single_policy_interruption_mask(obj, 0xEF01004)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

/* Thinking step 1 */
s32 run_nested_alt_task1_random(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x12C : 0x258;
        obj->unk1044 = 0;
        obj->unk1048 |= (random_number(1) & 0xFFFF) % 100 < 70 ? 0x10 : 0;
    case 1:
        if (dispatch_alt_task_with_status(obj, 1)) {
            return 1;
        }
        if (single_actor_ready_for_policy_action_candidate(obj, 0) && evaluate_single_policy_interruption_mask(obj, 0xEF01004)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

/* A step that never finishes */
s32 single_policy_optional_gate_always_false(DrawObjFull *obj, s32 k) {
    return 0;
}

/* Runs step k of the table at 0x839C10 */
s32 dispatch_single_policy_condition_by_id(DrawObjFull *obj, s32 k) {
    return jtbl_00839C10[k](obj, k);
}

/* Runs step k of the table at 0x839C70; with flag 0x10, sets status bit 0x2000000 first */
s32 dispatch_alt_task_with_status(DrawObjFull *obj, s32 k) {
    if (obj->unk1048 & 0x10) {
#ifdef VERSION_F2
        obj->unkBA0 |= 0x8000;
#else
        obj->unkBA0 |= 0x2000000;
#endif
    }
    return jtbl_00839C70[k](obj, k);
}

/* Ends the current step: clears flag 4, keeps v, and switches to step 3. */
s32 start_single_actor_action_three_behavior(DrawObjFull *obj, s32 v) {
    obj->unk1048 &= ~4;
    obj->unk103F = v;
    set_single_actor_action_and_clear_substates(obj, 3);
    return 0;
}

/* Thinking step 1 (needs single_target_within_descriptor_reach first, else step 2 for 200 frames) */
s32 run_nested_cond1_0ef01004(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        if (!single_target_within_descriptor_reach(obj)) {
            obj->unk103B = 2;
            obj->unkFFC[1] = 200;
            break;
        }
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x3C : 0x78;
        obj->unk1040 = D_00306590.unkC ? 0x12C : 0x258;
        obj->unk1044 = 0;
    case 1:
        if (dispatch_single_policy_condition_by_id(obj, 1)) {
            return 1;
        }
        if (single_actor_ready_for_policy_action_candidate(obj, 0) && !single_policy_optional_gate_always_false(obj, 2) && evaluate_single_policy_interruption_mask(obj, 0xEF01004)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

/* Thinking step 2 (needs single_target_within_descriptor_reach first, else step 2 for 200 frames) */
s32 run_nested_cond2_0ef3d004(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        if (!single_target_within_descriptor_reach(obj)) {
            obj->unk103B = 2;
            obj->unkFFC[1] = 200;
            break;
        }
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x384 : 0x708;
        obj->unk1044 = 0;
    case 1:
        if (dispatch_single_policy_condition_by_id(obj, 2)) {
            return 1;
        }
        if (single_actor_ready_for_policy_action_candidate(obj, 0) && !single_policy_optional_gate_always_false(obj, 2) && evaluate_single_policy_interruption_mask(obj, 0xEF3D004)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

/* Thinking step 0x6: needs single_target_within_descriptor_reach (else step 2 for 200 frames); then on to its second stage */
s32 run_nested_cond6_0efbd004(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        if (!single_target_within_descriptor_reach(obj)) {
            obj->unk103B = 2;
            obj->unkFFC[1] = 200;
            break;
        }
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x384 : 0x708;
        obj->unk1044 = 0;
    case 1:
        if (dispatch_single_policy_condition_by_id(obj, 0x6)) {
            return 1;
        }
        if (single_actor_ready_for_policy_action_candidate(obj, 0) && evaluate_single_policy_interruption_mask(obj, 0xEFBD004)) {
            obj->unkFFC[2]++;
            obj->unkFFC[3] = 100;
        }
        break;
    case 2:
        if (dispatch_single_policy_condition_by_id(obj, 0x6)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

/* Thinking step 0x6: needs single_target_within_descriptor_reach (else step 2 for 200 frames); then on to its second stage */
s32 run_nested_cond6_0ef3d004(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        if (!single_target_within_descriptor_reach(obj)) {
            obj->unk103B = 2;
            obj->unkFFC[1] = 200;
            break;
        }
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x384 : 0x708;
        obj->unk1044 = 0;
    case 1:
        if (dispatch_single_policy_condition_by_id(obj, 0x6)) {
            return 1;
        }
        if (single_actor_ready_for_policy_action_candidate(obj, 0) && evaluate_single_policy_interruption_mask(obj, 0xEF3D004)) {
            obj->unkFFC[2]++;
            obj->unkFFC[3] = 100;
        }
        break;
    case 2:
        if (dispatch_single_policy_condition_by_id(obj, 0x6)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

/* Thinking step 0x6: needs single_target_within_descriptor_reach (else step 2 for 200 frames); then on to its second stage */
s32 run_nested_cond6_0efff004(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        if (!single_target_within_descriptor_reach(obj)) {
            obj->unk103B = 2;
            obj->unkFFC[1] = 200;
            break;
        }
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x384 : 0x708;
        obj->unk1044 = 0;
    case 1:
        if (dispatch_single_policy_condition_by_id(obj, 0x6)) {
            return 1;
        }
        if (single_actor_ready_for_policy_action_candidate(obj, 0) && evaluate_single_policy_interruption_mask(obj, 0xEFFF004)) {
            obj->unkFFC[2]++;
            obj->unkFFC[3] = 100;
        }
        break;
    case 2:
        if (dispatch_single_policy_condition_by_id(obj, 0x6)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

/* Thinking step 0xa */
s32 run_nested_cond10_0ef31004(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x384 : 0x708;
        obj->unk1044 = 0;
    case 1:
        if (dispatch_single_policy_condition_by_id(obj, 0xa)) {
            return 1;
        }
        if (single_actor_ready_for_policy_action_candidate(obj, 0) && !single_policy_optional_gate_always_false(obj, 2) && evaluate_single_policy_interruption_mask(obj, 0xEF31004)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

/* Thinking step 0xa: set up, then once set up (stage 1) looks for its chance */
s32 run_nested_cond10_0ef31004_alt(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x384 : 0x708;
        obj->unk1044 = 0;
        break;
    case 1:
        if (dispatch_single_policy_condition_by_id(obj, 0xa)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    if (obj->unkFFC[2] > 0) {
        if (single_actor_ready_for_policy_action_candidate(obj, 0)) {
            if (single_policy_optional_gate_always_false(obj, 2)) {
                return 0;
            }
            if (evaluate_single_policy_interruption_mask(obj, 0xEF31004)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Thinking step 0x15: set up, then once set up (stage 1) looks for its chance */
s32 run_nested_cond21_0ef0d004(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x384 : 0x708;
        obj->unk1044 = 0;
        break;
    case 1:
        if (dispatch_single_policy_condition_by_id(obj, 0x15)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    if (obj->unkFFC[2] > 0) {
        if (single_actor_ready_for_policy_action_candidate(obj, 0)) {
            if (single_policy_optional_gate_always_false(obj, 2)) {
                return 0;
            }
            if (evaluate_single_policy_interruption_mask(obj, 0xEF0D004)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Thinking step 0xa: set up, then once set up (stage 1) looks for its chance */
s32 run_nested_cond10_0ef31004_alt2(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x384 : 0x708;
        obj->unk1044 = 0;
        break;
    case 1:
        if (dispatch_single_policy_condition_by_id(obj, 0xa)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    if (obj->unkFFC[2] > 0) {
        if (single_actor_ready_for_policy_action_candidate(obj, 0)) {
            if (single_policy_optional_gate_always_false(obj, 2)) {
                return 0;
            }
            if (evaluate_single_policy_interruption_mask(obj, 0xEF31004)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Thinking step 3: set up, then stage 1 (a weapon that needs loading, flag 0x10) or 2 */
s32 run_nested_desc_cond3_1(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x384 : 0x708;
        obj->unk1044 = 0;
        if (D_006E5940[(u16)obj->unkCA8].flags & 0x10) {
            obj->unkFFC[2] = 1;
        } else {
            obj->unkFFC[2] = 2;
        }
        break;
    case 1:
        if (dispatch_single_policy_condition_by_id(obj, 3)) {
            return 1;
        }
        break;
    case 2:
        if (dispatch_single_policy_condition_by_id(obj, 1)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    if (obj->unkFFC[2] > 0) {
        if (single_actor_ready_for_policy_action_candidate(obj, 0)) {
            if (single_policy_optional_gate_always_false(obj, 2)) {
                return 0;
            }
            if (evaluate_single_policy_interruption_mask(obj, 0xEF0D004)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Thinking step 0x10: when waiting (unkFF6 3 or 4) stage 1 half the time, stage 2 30%, else step 4 for
   160 frames; otherwise stage 3 */
s32 run_nested_random_cond12_16(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x384 : 0x708;
        obj->unk1044 = 0;
        switch (obj->unkFF6) {
        case 3:
        case 4:
            if ((random_number(1) & 0xFFFF) % 100 < 50) {
                obj->unkFFC[2] = 1;
            } else if ((random_number(1) & 0xFFFF) % 100 < 80) {
                obj->unkFFC[2] = 2;
            } else {
                obj->unk103B = 4;
                obj->unkFFC[1] = 0xA0;
                obj->unkFFC[2] = 0;
            }
            break;
        default:
            obj->unkFFC[2] = 3;
            obj->unk1044 = D_00306590.unkC ? 0x5A : 0xB4;
            break;
        }
        break;
    case 1:
        if (dispatch_single_policy_condition_by_id(obj, 0x10)) {
            return 1;
        }
        break;
    case 2:
        if (dispatch_alt_task_with_status(obj, 2)) {
            return 1;
        }
        break;
    case 3:
        if (dispatch_single_policy_condition_by_id(obj, 0xC)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    if (obj->unkFFC[2] > 0) {
        if (single_actor_ready_for_policy_action_candidate(obj, 0)) {
            if (single_policy_optional_gate_always_false(obj, 2)) {
                return 0;
            }
            if (evaluate_single_policy_interruption_mask(obj, 0xEF31004)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Attack step: picks sub-step 1-4 by reach, the watched character and unk104C[4]; 1 when done. */
s32 run_nested_target_relation_conds(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x1C2 : 0x384;
        obj->unk1044 = 0;
        if (single_target_within_descriptor_reach(obj)) {
            if (!Char_IsInFrontOf(obj->unk1068, obj, 1)) {
                obj->unkFFC[2] = 1;
            } else if (obj->unk104C[4] >= 2) {
                obj->unkFFC[2] = 1;
            } else {
                obj->unkFFC[2] = 2;
            }
        } else if (!Char_IsInFrontOf(obj->unk1068, obj, 1)) {
            obj->unkFFC[2] = 3;
        } else if (obj->unk104C[4] >= 2) {
            obj->unkFFC[2] = 3;
        } else {
            obj->unkFFC[2] = 4;
        }
        break;
    case 1:
        if (dispatch_single_policy_condition_by_id(obj, 2)) {
            return 1;
        }
        break;
    case 2:
        if (dispatch_single_policy_condition_by_id(obj, 10)) {
            return 1;
        }
        break;
    case 3:
        if (dispatch_single_policy_condition_by_id(obj, 0x14)) {
            return 1;
        }
        break;
    case 4:
        if (dispatch_single_policy_condition_by_id(obj, 11)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    if (obj->unkFFC[2] > 0) {
        if (single_actor_ready_for_policy_action_candidate(obj, 0)) {
            if (single_policy_optional_gate_always_false(obj, 2)) {
                return 0;
            }
            if (evaluate_single_policy_interruption_mask(obj, 0xEF3D06C)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Attack step: picks sub-step 1-5 by the weapon (flag 0x10), unk104C[4] and chance; 1 when done. */
s32 run_nested_desc_random_tasks(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x384 : 0x708;
        obj->unk1044 = 0;
        if (D_006E5940[(u16)obj->unkCA8].flags & 0x10) {
            if (obj->unk104C[4] == 0) {
                obj->unkFFC[2] = 1;
            } else if ((random_number(1) & 0xFFFF) % 100 < 90) {
                obj->unkFFC[2] = 2;
            } else {
                obj->unkFFC[2] = 3;
            }
        } else {
            switch (obj->unk104C[4]) {
            case 0:
                obj->unkFFC[2] = 4;
                break;
            case 1:
                if ((random_number(1) & 0xFFFF) % 100 < 30) {
                    obj->unkFFC[2] = 3;
                } else {
                    obj->unkFFC[2] = 4;
                }
                break;
            case 2:
            default:
                if ((random_number(1) & 0xFFFF) % 100 < 30) {
                    obj->unkFFC[2] = 5;
                    obj->unk1042 = D_00306590.unkC ? 0x5A : 0xB4;
                } else {
                    obj->unkFFC[2] = 4;
                }
                break;
            }
        }
        break;
    case 1:
        if (dispatch_single_policy_condition_by_id(obj, 9)) {
            return 1;
        }
        break;
    case 2:
        if (dispatch_single_policy_condition_by_id(obj, 0x14)) {
            return 1;
        }
        break;
    case 3:
        if (dispatch_single_policy_condition_by_id(obj, 10)) {
            return 1;
        }
        break;
    case 4:
        if (dispatch_single_policy_condition_by_id(obj, 20)) {
            obj->unkFFC[2] = 3;
        }
        break;
    case 5:
        if (obj->unk1042 != 0) {
            obj->unk1042--;
            break;
        }
        return 1;
    default:
        return 1;
    }
    if (obj->unkFFC[2] > 0) {
        if (single_actor_ready_for_policy_action_candidate(obj, 0)) {
            if (single_policy_optional_gate_always_false(obj, 2)) {
                return 0;
            }
            if (evaluate_single_policy_interruption_mask(obj, 0xEFFDF04)) {
                return 1;
            }
        }
    }
    return 0;
}

/* The same with other odds. */
s32 run_nested_desc_random_tasks_alt(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x384 : 0x708;
        obj->unk1044 = 0;
        if (D_006E5940[(u16)obj->unkCA8].flags & 0x10) {
            if (obj->unk104C[4] == 0) {
                obj->unkFFC[2] = 1;
            } else if ((random_number(1) & 0xFFFF) % 100 < 70) {
                obj->unkFFC[2] = 2;
            } else {
                obj->unkFFC[2] = 3;
            }
        } else {
            switch (obj->unk104C[4]) {
            case 0:
                obj->unkFFC[2] = 4;
                break;
            case 1:
                if ((random_number(1) & 0xFFFF) % 100 < 50) {
                    obj->unkFFC[2] = 3;
                } else {
                    obj->unkFFC[2] = 4;
                }
                break;
            case 2:
            default:
                if ((random_number(1) & 0xFFFF) % 100 < 50) {
                    obj->unkFFC[2] = 5;
                    obj->unk1042 = D_00306590.unkC ? 0x5A : 0xB4;
                } else {
                    obj->unkFFC[2] = 4;
                }
                break;
            }
        }
        break;
    case 1:
        if (dispatch_single_policy_condition_by_id(obj, 9)) {
            return 1;
        }
        break;
    case 2:
        if (dispatch_single_policy_condition_by_id(obj, 0x14)) {
            return 1;
        }
        break;
    case 3:
        if (dispatch_single_policy_condition_by_id(obj, 10)) {
            return 1;
        }
        break;
    case 4:
        if (dispatch_single_policy_condition_by_id(obj, 15)) {
            obj->unkFFC[2] = 3;
        }
        break;
    case 5:
        if (obj->unk1042 != 0) {
            obj->unk1042--;
            break;
        }
        return 1;
    default:
        return 1;
    }
    if (obj->unkFFC[2] > 0) {
        if (single_actor_ready_for_policy_action_candidate(obj, 0)) {
            if (single_policy_optional_gate_always_false(obj, 2)) {
                return 0;
            }
            if (evaluate_single_policy_interruption_mask(obj, 0xEFFDF04)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Nothing to do: done. */
s32 single_task_step_immediate_complete(void) {
    return 1;
}

/* Sub-step: one attack (five with a weapon of flag 8) through step 4. */
s32 task_step_action4_1_or_5_units(DrawObjFull *obj) {
    switch (obj->unkFFC[3]) {
    case 0:
        obj->unkFFC[3]++;
    case 1:
        obj->unkFFC[3]++;
        obj->unk1042 = (D_006E5940[(u16)obj->unkCA8].flags & 8) ? 5 : 1;
        start_single_actor_action_three_behavior(obj, 4);
        break;
    }
    if (obj->unkFFC[3] == 0xFF || obj->unkFF8 == 0) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* The same with one to three attacks (times five with flag 8). */
s32 task_step_action4_random_units(DrawObjFull *obj) {
    switch (obj->unkFFC[3]) {
    case 0:
        obj->unkFFC[3]++;
    case 1:
        obj->unkFFC[3]++;
        obj->unk1042 = (random_number(1) & 0xFFFF) % 3 + 1;
        if (D_006E5940[(u16)obj->unkCA8].flags & 8) {
            obj->unk1042 *= 5;
        }
        start_single_actor_action_three_behavior(obj, 4);
        break;
    }
    if (obj->unkFFC[3] == 0xFF || obj->unkFF8 == 0) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* The same with three. */
s32 task_step_action4_3_or_15_units(DrawObjFull *obj) {
    switch (obj->unkFFC[3]) {
    case 0:
        obj->unkFFC[3]++;
    case 1:
        obj->unkFFC[3]++;
        obj->unk1042 = 3;
        if (D_006E5940[(u16)obj->unkCA8].flags & 8) {
            obj->unk1042 *= 5;
        }
        start_single_actor_action_three_behavior(obj, 4);
        break;
    }
    if (obj->unkFFC[3] == 0xFF || obj->unkFF8 == 0) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* Sub-step: attacks the watched thing 0x14 times (enemy type 0x2B with def 0), else 0x100. */
s32 task_step_action4_target_units(DrawObjFull *obj) {
    Thing *t = (Thing *)obj->unk1068;

    switch (obj->unkFFC[3]) {
    case 0:
        obj->unkFFC[3]++;
    case 1:
        obj->unkFFC[3]++;
        if (t->kind == 0x2B && THING_DEF(t) == 0) {
            obj->unk1042 = 0x14;
        } else {
            obj->unk1042 = 0x100;
        }
        start_single_actor_action_three_behavior(obj, 4);
        break;
    case 2:
        break;
    case 100:
        obj->unkFFC[3]++;
        start_single_actor_action_three_behavior(obj, 3);
        break;
    case 101:
        if (obj->unk1048 & 4) {
            obj->unkFFC[3] = 0xFF;
        }
        break;
    }
    if (obj->unkFFC[3] == 0xFF || obj->unkFF8 == 0) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* Sub-step: send_partner_near_enemy kind 2 (when it takes over: step 2 for 200 frames), then wait for poll_navigation_status. */
s32 single_task_step_route_request_mode_two(DrawObjFull *obj) {
    switch (obj->unkFFC[3]) {
    case 0:
        obj->unkFFC[3]++;
        obj->unk103B = 3;
        if (send_partner_near_enemy(obj, 2)) {
            obj->unk103B = 2;
            obj->unkFFC[1] = 200;
            obj->unkFFC[2] = 0;
            obj->unkFFC[3] = 0;
            return 0;
        }
        break;
    case 1:
        if (poll_navigation_status(obj, 0)) {
            obj->unkFFC[3] = 0xFF;
        }
        break;
    default:
        obj->unkFFC[3] = 0xFF;
        break;
    }
    if (obj->unkFFC[3] == 0xFF) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* The same with the caller's kind. */
s32 eft01_set(DrawObjFull *obj, s32 kind) {
    switch (obj->unkFFC[3]) {
    case 0:
        obj->unkFFC[3]++;
        obj->unk103B = 3;
        if (send_partner_near_enemy(obj, kind)) {
            obj->unk103B = 2;
            obj->unkFFC[1] = 200;
            obj->unkFFC[2] = 0;
            obj->unkFFC[3] = 0;
            return 0;
        }
        break;
    case 1:
        if (poll_navigation_status(obj, 0)) {
            obj->unkFFC[3] = 0xFF;
        }
        break;
    default:
        obj->unkFFC[3] = 0xFF;
        break;
    }
    if (obj->unkFFC[3] == 0xFF) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* eft01_set kind 0. */
s32 single_task_step_route_mode_zero_thunk(DrawObjFull *obj) {
    return eft01_set(obj, 0);
}

/* eft01_set kind 1. */
s32 single_task_step_route_mode_one_thunk(DrawObjFull *obj) {
    return eft01_set(obj, 1);
}

#ifdef VERSION_F2
/* eft01_set kind 2. */
s32 func_007E0410(DrawObjFull *obj) {
    return eft01_set(obj, 2);
}
#endif

/* Sub-step: start_route_to_unvisited_link, then wait for poll_navigation_status. */
s32 single_task_step_request_823040_and_wait(DrawObjFull *obj) {
    switch (obj->unkFFC[3]) {
    case 0:
        obj->unkFFC[3]++;
        obj->unk103B = 3;
        if (start_route_to_unvisited_link(obj, 1)) {
            obj->unkFFC[3] = 0xFF;
        }
        break;
    case 1:
        if (poll_navigation_status(obj, 1)) {
            obj->unkFFC[3] = 0xFF;
        }
        break;
    default:
        obj->unkFFC[3] = 0xFF;
        break;
    }
    if (obj->unkFFC[3] == 0xFF) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* Sub-step: watch the nearest thing and attack it (step 6) once, or five times with flag 8. */
s32 task_step_reference_target_action6(DrawObjFull *obj) {
    u8 n;

    switch (obj->unkFFC[3]) {
    case 0:
        obj->unkFFC[3]++;
        n = D_003840E0[D_00476DD0[0].kind][0];
        if (n == 0xFF) {
            obj->unkFFC[3] = 0xFF;
            break;
        }
#ifdef VERSION_F2   /* File 2's things are 0xDB0 bytes (thing.h gives File 1's) */
        obj->unk1068 = (DrawObjFull *)((u8 *)D_003FFCA0 + n * 0xDB0);
#else
        obj->unk1068 = (DrawObjFull *)&D_003FFCA0[n];
#endif
    case 1:
        obj->unkFFC[3]++;
        obj->unk1042 = (D_006E5940[(u16)obj->unkCA8].flags & 8) ? 5 : 1;
        start_single_actor_action_three_behavior(obj, 6);
        break;
    case 2:
        break;
    case 100:
        obj->unkFFC[3]++;
        start_single_actor_action_three_behavior(obj, 3);
        break;
    case 101:
        if (obj->unk1048 & 4) {
            obj->unkFFC[3] = 0xFF;
        }
        break;
    }
    if (obj->unkFFC[3] == 0xFF || obj->unkFF8 == 0) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* Sub-step: one attack (five with flag 8) through step 4. */
s32 task_step_action4_1_or_5_units_alt(DrawObjFull *obj) {
    switch (obj->unkFFC[3]) {
    case 0:
        obj->unkFFC[3]++;
    case 1:
        obj->unkFFC[3]++;
        obj->unk1042 = 1;
        if (D_006E5940[(u16)obj->unkCA8].flags & 8) {
            obj->unk1042 *= 5;
        }
        start_single_actor_action_three_behavior(obj, 4);
        break;
    }
    if (obj->unkFFC[3] == 0xFF || obj->unkFF8 == 0) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* The same on the thing already watched, while it is there. */
s32 task_step_active_target_action6(DrawObjFull *obj) {
    DrawObjFull *t = obj->unk1068;

    switch (obj->unkFFC[3]) {
    case 0:
        if (!t->active) {
            obj->unkFFC[3] = 0xFF;
            break;
        }
        obj->unkFFC[3]++;
    case 1:
        obj->unkFFC[3]++;
        obj->unk1042 = (D_006E5940[(u16)obj->unkCA8].flags & 8) ? 5 : 1;
        start_single_actor_action_three_behavior(obj, 6);
        break;
    case 2:
        break;
    case 100:
        obj->unkFFC[3]++;
        start_single_actor_action_three_behavior(obj, 3);
        break;
    case 101:
        if (obj->unk1048 & 4) {
            obj->unkFFC[3] = 0xFF;
        }
        break;
    }
    if (obj->unkFFC[3] == 0xFF || obj->unkFF8 == 0) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* single_task_step_route_request_mode_two with kind 3. */
s32 task_step_route_request_mode3(DrawObjFull *obj) {
    switch (obj->unkFFC[3]) {
    case 0:
        obj->unkFFC[3]++;
        obj->unk103B = 3;
        if (send_partner_near_enemy(obj, 3)) {
            obj->unk103B = 2;
            obj->unkFFC[1] = 200;
            obj->unkFFC[2] = 0;
            obj->unkFFC[3] = 0;
            return 0;
        }
        break;
    case 1:
        if (poll_navigation_status(obj, 0)) {
            obj->unkFFC[3] = 0xFF;
        }
        break;
    default:
        obj->unkFFC[3] = 0xFF;
        break;
    }
    if (obj->unkFFC[3] == 0xFF) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* eft01_set kind 5. */
s32 task_step_route_mode5_thunk_a(DrawObjFull *obj) {
    return eft01_set(obj, 5);
}

/* eft01_set kind 5. */
s32 task_step_route_mode5_thunk_b(DrawObjFull *obj) {
    return eft01_set(obj, 5);
}

/* eft01_set kind 6. */
s32 single_task_step_route_mode_six_thunk(DrawObjFull *obj) {
    return eft01_set(obj, 6);
}

/* Sub-step: one to three attacks (times five with flag 8) on the watched thing (step 6). */
s32 task_step_active_random_action6(DrawObjFull *obj) {
    DrawObjFull *t = obj->unk1068;

    switch (obj->unkFFC[3]) {
    case 0:
        if (!t->active) {
            obj->unkFFC[3] = 0xFF;
            break;
        }
        obj->unkFFC[3]++;
    case 1:
        obj->unkFFC[3]++;
        obj->unk1042 = (random_number(1) & 0xFFFF) % 3 + 1;
        if (D_006E5940[(u16)obj->unkCA8].flags & 8) {
            obj->unk1042 *= 5;
        }
        start_single_actor_action_three_behavior(obj, 6);
        break;
    }
    if (obj->unkFFC[3] == 0xFF || obj->unkFF8 == 0) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* Sub-step: step 5 on the watched thing, until its sub-step ends (flag 4). */
s32 task_step_active_target_action5(DrawObjFull *obj) {
    DrawObjFull *t = obj->unk1068;

    switch (obj->unkFFC[3]) {
    case 0:
        if (!t->active) {
            obj->unkFFC[3] = 0xFF;
            break;
        }
        obj->unkFFC[3]++;
    case 1:
        obj->unkFFC[3]++;
        start_single_actor_action_three_behavior(obj, 5);
        break;
    case 2:
        if (obj->unk1048 & 4) {
            obj->unkFFC[3] = 0xFF;
        }
        break;
    }
    if (obj->unkFFC[3] == 0xFF || obj->unkFF8 == 0) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* Sub-step: one to three shots (times five with flag 8) through step 7, with a time limit by the room. */
s32 task_step_action7_random_repeat(DrawObjFull *obj) {
    switch (obj->unkFFC[3]) {
    case 0:
        obj->unkFFC[3]++;
    case 1:
        obj->unkFFC[3]++;
        obj->unk1042 = (random_number(1) & 0xFFFF) % 3 + 1;
        if (D_006E5940[(u16)obj->unkCA8].flags & 8) {
            obj->unk1042 *= 5;
        }
        *(u16 *)obj->unk1046 = D_00306590.unkC ? 0x5A : 0xB4;
        start_single_actor_action_three_behavior(obj, 7);
        break;
    case 2:
        if (obj->unk1048 & 4) {
            obj->unkFFC[3] = 0xFF;
        }
        break;
    }
    if (obj->unkFFC[3] == 0xFF || obj->unkFF8 == 0) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* Nothing to do: done. */
s32 single_alternate_task_immediate_complete(void) {
    return 1;
}

/* Sub-step: moving step 2 until poll_navigation_status gives a result. */
s32 alt_task_resume_waypoint_a(DrawObjFull *obj) {
    switch (obj->unkFFC[3]) {
    case 0:
        obj->unkFFC[3]++;
        set_single_actor_action_and_clear_substates(obj, 2);
        break;
    case 1:
        if (poll_navigation_status(obj, 0)) {
            obj->unkFFC[3] = 0xFF;
        }
        break;
    default:
        obj->unkFFC[3] = 0xFF;
        break;
    }
    if (obj->unkFFC[3] == 0xFF) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* The same. */
s32 alt_task_resume_waypoint_b(DrawObjFull *obj) {
    switch (obj->unkFFC[3]) {
    case 0:
        obj->unkFFC[3]++;
        set_single_actor_action_and_clear_substates(obj, 2);
        break;
    case 1:
        if (poll_navigation_status(obj, 0)) {
            obj->unkFFC[3] = 0xFF;
        }
        break;
    default:
        obj->unkFFC[3] = 0xFF;
        break;
    }
    if (obj->unkFFC[3] == 0xFF) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* The same. */
s32 alt_task_resume_waypoint_c(DrawObjFull *obj) {
    switch (obj->unkFFC[3]) {
    case 0:
        obj->unkFFC[3]++;
        set_single_actor_action_and_clear_substates(obj, 2);
        break;
    case 1:
        if (poll_navigation_status(obj, 0)) {
            obj->unkFFC[3] = 0xFF;
        }
        break;
    default:
        obj->unkFFC[3] = 0xFF;
        break;
    }
    if (obj->unkFFC[3] == 0xFF) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}
