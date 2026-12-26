// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > held_and_struggle_steps_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's characters who are held, thrown or struggle: the steps, and the checks that end them. */

#include "common.h"
#include "enums/actor_type.h"
#include "held_and_struggle_steps_f2.h"
#include "ctrl_bits.h"

/* Stands the character up again: action 1, step 0, with its standing motion.
   File 2 only. */
static inline void stand_again(DrawObjFull *o, f32 blend) {
    ActorF2 *a = (ActorF2 *)o;

    a->motionKind = 0;
    o->actionFlags &= ~1;
    a->act[0] = 1;
    a->act[1] = 0;
    a->act[2] = 1;
    a->act[3] = 0;
    Char_SaveStart(o);
    Char_StartMotion(o, 0x2050, 0.0f, blend);
    activate_actor_animation_track_banks(o);
}

/* Starts a step of an action.
   File 2 only. */
static inline void start_step(DrawObjFull *o, s32 action, s32 step) {
    o->act[0] = action;
    o->act[1] = step;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
}

/* Motion kinds 0x27 and 0x31: is thrown down, in one of two ways, then gets up or stands again.
   Runs as entry 214 of the table that Char_RunKindStep reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_StepThrownDown(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->status |= 0x2000;
    if (o->act[3] == 0) {
        o->noHitTimer = 0xFF;
    }
    if (Char_TakeMotionChange(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (o->act[3] == 0) {
            o->motionKind = 0x27;
        } else {
            o->motionKind = 0x31;
        }
        ((ActorF2 *)o)->unkD14 = 1;
        Char_SaveStart(o);
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006D57D0[o->act[3] != 0 ? 13 : 10]);
        break;
    case 2:
        if ((s8)tick_actor_animation_tracks_candidate((ActorF2 *)o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        if (((ActorF2 *)o)->motionTracks >= 300.0f) {
            o->noHitTimer = 0xFF;
        }
        break;
    case 0xFF:
        o->noHitTimer = 0xFF;
        or_primary_animation_track_flags_82(o);
        if (o->act[3] != 0) {
            stand_again(o, 10.0f);
        } else {
            start_step(o, 1, 0xCD);
        }
        break;
    }
}

/* Step 0x81's check: mashing frees the character, to the side its wall leaves open. Up and down go on to steps 0x82 and
   0x83. Returns 1 for a new step.
   Runs as entry 129 of the table that Char_RunActionOneChecks reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Char_CheckStruggleFree(DrawObjFull *o) {
    u8 before;
    u32 cur;

    if (Char_CheckNothingAfterStickFlick(o) != 0) {
        return 1;
    }
    if (lookup_actor_current_descriptor_motion_variant_entry_candidate(o, 0x304) != 0 || lookup_actor_current_descriptor_motion_variant_entry_candidate(o, 0x311) != 0) {
        if (((ActorF2 *)o)->unkBB4 != 0) {
            o->ctrl.cur &= ~0xF;
            o->ctrl.pressed &= ~0xF;
        }
        switch (o->act[2]) {
        case 0:
            if (o->motionKind != 0x31) {
                o->struggle = 30;
                o->timer3 = gOptionsHalfRate[0] != 0 ? 15 : 30;
            }
            break;
        case 1:
        case 2:
            before = (u8)o->struggle;
            if (o->timer3-- <= 0) {
                o->timer3 = gOptionsHalfRate[0] != 0 ? 15 : 30;
                o->struggle = 30;
            }
            if ((s8)reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                start_step(o, 1, 0xD6);
                if (Char_FindSideOfRoomModel(o, 0) == 4) {
                    o->act[3] = 1;
                } else {
                    o->act[3] = 0;
                }
                return 1;
            }
            if (o->struggle != before) {
                o->timer3 = gOptionsHalfRate[0] != 0 ? 15 : 30;
            }
            break;
        }
    }
    cur = o->ctrl.cur;
    if (cur & 8) {
        start_step(o, 1, 0x82);
        return 1;
    }
    if (cur & 4) {
        start_step(o, 1, 0x83);
        return 1;
    }
    return 0;
}

/* Step 0xC8's check: a player nearby who helps, mashing, or the time running out ends it, the last by the scenario.
   Returns 1 for a new step.
   Runs as entry 200 of the table that Char_RunActionOneChecks reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Char_CheckHeldByMany(DrawObjFull *o) {
    u8 i;
    u8 before;

    for (i = 0; i < 8; i++) {
        if (gPlayers[i].act[0] == 1 && gPlayers[i].act[1] == 0xC3 && gPlayers[i].act[2] < 3) {
            start_step(o, 1, 0xC4);
            return 1;
        }
    }
    switch (o->act[2]) {
    case 0:
        o->struggle = 60;
        switch (gOptionsScenario[0]) {
        case 6:
        default:
            o->timer3 = gOptionsHalfRate[0] != 0 ? 600 : 1200;
            break;
        case 40:
            o->timer3 = gOptionsHalfRate[0] != 0 ? 300 : 600;
            break;
        }
        break;
    case 1:
    case 2:
        before = (u8)o->struggle;
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        if (o->struggle <= 0) {
            start_step(o, 1, 0xC6);
        } else {
            if (o->struggle != before) {
                o->act[2] = 1;
            }
            if (o->timer3-- == 0) {
                switch (gOptionsScenario[0]) {
                case 6:
                default:
                    start_step(o, 1, 0xCA);
                    return 1;
                case 40:
                    start_step(o, 1, 0x84);
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}

/* Answers a hit by the motion kind the character is in: a new step for one who is held, crawls or hangs, or no health
   left. Returns 1 when that was all.
   Runs when Char_TakePendingHit calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Char_AnswerHitByMotion(DrawObjFull *o) {
    switch (o->motionKind) {
    case 0xB:
        if (o->act[1] == 0x47) {
            ((ActorF2 *)o)->hitStrength = 2;
            start_step(o, 3, 0);
            return 1;
        }
        break;
    case 0x31:
        start_step(o, 3, 0x15);
        return 1;
    case 0x41:
        if (o->act[0] == 2 && o->act[1] == 0x20) {
            ((ActorF2 *)o)->hitFlags &= ~8;
            start_step(o, 3, 0x16);
            return 1;
        }
        break;
    case 0x27:
        start_step(o, 3, 0x14);
        return 1;
    case 0x30:
        if (o->act[1] == 0xC5) {
            start_step(o, 1, 0xC7);
            return 1;
        }
        if (o->act[1] == 0xC8) {
            switch (gOptionsScenario[0]) {
            case 1:
            case 6:
            case 30:
                start_step(o, 1, 0xCA);
                return 1;
            case 40:
            default:
                start_step(o, 1, 0x84);
                return 1;
            }
        }
        break;
    case 0x28:
        o->hp = 0;
        return 1;
    case 0x1A:
        start_step(o, 3, 0x12);
        return 1;
    }
    return 0;
}

/* Motion kind 0x43: goes to its spot, plays a motion with the item in its hand put away, and stands again.
   Runs as entry 225 of the table that Char_RunKindStep reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Char_UseHandItemAtDoorSpot(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o) != 0) {
        stand_again(o, 10.0f);
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x43;
        ((ActorF2 *)o)->unkD14 = 1;
        Char_SaveStart(o);
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        o->moveStart[0] = ((ActorF2 *)o)->standPos[0];
        o->moveStart[2] = ((ActorF2 *)o)->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = ((ActorF2 *)o)->standHeading;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0) != 0) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        o->motionKind = 0x43;
        ((ActorF2 *)o)->unkBC0 = 1.0f;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, ((ActorF2 *)o)->unkBB2 == 2 ? -16.0f : -8.0f, D_24A380);
        set_resource_instance_high_flag(o->handItem, 0);
        break;
    case 2:
        if ((s8)tick_actor_animation_tracks_candidate((ActorF2 *)o, ((ActorF2 *)o)->unkBC0) > 0) {
            o->act[2]++;
        }
        break;
    case 3:
        set_resource_instance_high_flag(o->handItem, 1);
        stand_again(o, 20.0f);
        break;
    }
}
#endif

/* Step 0x4A's check of a player: what it may go on to, from nothing at all to a walk or a turn. Returns 1 for a new
   step.
   Runs as entry 74 of the table that Char_RunActionOneChecks reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Char_PrioritizeControls(DrawObjFull *o) {
    if (o->type != ACTOR_TYPE_PLAYER) {
        return 0;
    }
    if (is_locally_controlled_actor(o) == 1 && D_4912BE[0] == o->kind + 1) {
        return 0;
    }
    if (Char_CheckNothingAfterStickFlick(o) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingAfterCondition(o) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && check_action_button_for_local_player(o) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    if (!(o->status & 0x28) && (o->ctrl.pressed & CTRL_AIM_ANY)) {
        start_step(o, 1, 0x59);
        return 1;
    }
    if ((o->ctrl.pressed & CTRL_RUN) && (o->ctrl.cur & CTRL_BACK)) {
        start_step(o, 1, 0x5A);
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckRun(o, 1) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckWalk(o, 1) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckBackAway(o, 1) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 1) != 0) {
        return 1;
    }
    return 0;
}
#endif
