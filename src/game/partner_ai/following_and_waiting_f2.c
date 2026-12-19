/* FILE 2 ONLY | game > partner ai > following_and_waiting_f2.c */
/* SINGLE.BIN, File 2 only, the computer-controlled partner: walking to a place and staying there, and staying beside
   the lead player. */
#include "partner_ai_file2.h"

s32 evaluate_single_policy_interruption_mask(DrawObjFull *obj, u32 mask);
void func_006370E0(DrawObjFull *o, s32 a, s32 b);

/* The thinking step towards the place it stands at: heads there, waits near it, and ends when
   evaluate_single_policy_interruption_mask allows.
   File 2 only. */
s32 run_partner_go_to_place_step(DrawObjFull *o) {
    Vec3 to;
    Vec3 pos;
    f32 dist;

    pos = *(Vec3 *)o->pos;
    if (find_nearest_kind7_zone(&pos.x) == NULL) {
        o->thinkStep[3] = 0xFF;
    } else {
        if (o->motionKind == 0x2B) {
            return 0;
        }
        dist = flvecCalcDistance(o->pos, &pos.x);
    }
    switch (o->thinkStep[3]) {
    case 0:
        *(u16 *)o->unk1046 = gOptions.halfRate ? 0x96 : 0x12C;
        if (dist <= 80.0f) {
            o->thinkStep[3] = 2;
            func_006370E0(o, 1, 0);
        } else {
            o->thinkStep[3]++;
            to = pos;
            if (set_single_actor_navigation_destination(o, &to.x, o->room) == -1) {
                set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
                return 0;
            }
            set_single_actor_action_and_clear_substates(o, 2);
        }
        break;
    case 1:
        o->navResult = advance_single_actor_navigation(o);
        if (o->navResult < 0) {
            set_single_actor_action_and_clear_substates(o, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
            return 0;
        }
        if (dist <= 80.0f) {
            o->thinkStep[3]++;
            func_006370E0(o, 1, 0);
        } else if (o->navResult == 1 && o->aiStep == 0) {
            o->thinkStep[3] = 0;
        }
        break;
    case 2:
        if (o->motionKind != 0x2B) {
            o->thinkStep[3] = 0xFF;
        }
        break;
    }
    if (o->thinkStep[3] == 0xFF) {
        o->thinkStep[3] = 0;
        return 1;
    }
    if (o->thinkStep[3] >= 2) {
        return 0;
    }
    if (evaluate_single_policy_interruption_mask(o, 0x0EF01004) != 0) {
        o->thinkStep[3] = 0;
        return 1;
    }
    return 0;
}

/* The partner's step beside the lead: while what the lead does matches unkFFC[3], goes to him, remarks on
   arriving and waits there up to 300 frames.
   File 2 only. */
s32 run_partner_beside_lead_step(DrawObjFull *o) {
    s32 wait;
    DrawObjFull *lead = gPlayers;
    f32 dist = D_00386110[o->kind][lead->kind].dist;
    f32 near;
    Vec3 to;
    Vec3 pos;

    FIELD(o, u16, 0x10D4) = WAIT_FRAMES(0x708, 0xE10);
    wait = 0;
    switch (o->thinkStep[3]) {
    case 0:     /* match: listed, so the 1 below isn't shared with the compare */
    default:
        if (!(lead->status & 8)) {
            wait = 1;
        }
        near = 80.0f;
        break;
    case 1:
        if (lead->motionKind != 0x30 || !(lead->flags & 0x1000000)) {
            wait = 1;
        }
        near = 80.0f;
        break;
    case 2:
        if (lead->motionKind != 0x25) {
            wait = 1;
        }
        near = 100.0f;
        break;
    case 3:
        if (lead->condition != 2) {
            wait = 1;
        }
        if (o->motionKind == 0x16) {
            set_single_actor_goal_and_clear_nested_state_candidate(o, 2);
            return 0;
        }
        near = 80.0f;
        break;
    }
    if (o->room != lead->room) {
        wait = 1;
    }
    if (wait) {
        set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
        set_single_actor_action_and_clear_substates(o, 0);
        return 0;
    }
    switch (o->thinkStep[0]) {
    case 0:
        o->thinkTimer[0] = 300;
        if (dist <= near) {
            o->thinkStep[0] = 2;
            Partner_QueueAdLib(o, 0xD);
            set_single_actor_action_and_clear_substates(o, 7);
            o->moveSubStep[3] = o->thinkStep[3];
        } else {
            o->thinkStep[0]++;
            pos = *(Vec3 *)lead->pos;
            to = pos;
            if (set_single_actor_navigation_destination(o, &to.x, lead->room) == -1) {
                set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
                return 0;
            }
            set_single_actor_action_and_clear_substates(o, 2);
        }
        break;
    case 1:
        o->navResult = advance_single_actor_navigation(o);
        if (o->navResult < 0) {
            set_single_actor_action_and_clear_substates(o, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
            return 0;
        }
        if (dist <= near) {
            o->thinkStep[0]++;
            Partner_QueueAdLib(o, 0xD);
            set_single_actor_action_and_clear_substates(o, 7);
            o->moveSubStep[3] = o->thinkStep[3];
        } else if (o->navResult == 1 && o->aiStep == 0) {
            o->thinkStep[0] = 0;
        }
        break;
    case 2:
        if (!(dist <= near)) {
            o->thinkStep[0] = 0;
        }
        break;
    }
    if (test_single_actor_goal_interruption_mask(o, 0xFBE)) {
        wait = 1;
    }
    if (o->thinkTimer[0] == 0) {
        wait = 1;
    } else {
        o->thinkTimer[0]--;
    }
    if (lead->room != o->room) {
        wait = 1;
    }
    if (wait) {
        set_single_actor_action_and_clear_substates(o, 0);
        set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
    }
    return 0;
}
