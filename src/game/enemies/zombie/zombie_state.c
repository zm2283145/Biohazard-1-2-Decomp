/* BOTH GAMES | game > enemies > zombie > zombie_state.c */
/* Zombie (type 1), both games: changing the zombie's state and motion: entering an action and step, ending an action to
   go back to idling, starting a motion (Zombie_SetMotion and its variants), turning the zombie, telling the other players
   what it did and testing whether it can chase its target. Zombie_ChooseActionByTargetHeight picks a grab by where the
   target is. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "enemy_ai.h"

/* A target as Zombie_CanChaseTarget sees it. */
typedef struct {
    u8 unk0[8];
    u8 act;             /* 0x008 */
    u8 unk9[0x38 - 0x9];
    f32 pos[3];         /* 0x038 */
    u8 unk44[VER(0xBA0, 0xBA0) - VER(0x44, 0x44)];
    s32 status;         /* 0xBA0 */
} Target;

extern u8 gFrameStep;           /* frames per game frame (1, or 2 at 30 fps) */
extern void (*D_006E57A0[])(Thing *t);
extern void (*D_006E5770[])(Thing *t);
extern u8 D_0071A069[][0x60];   /* per enemy set (gEnemySets + 0x39): its tries */
extern void (*D_006E5740[])(Thing *t);

/* Starts action act, step step on t (the old pair kept in unkBE8), and picks the motion change
   that suits it. */
void Zombie_SetWait();

void Zombie_PickStagger(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);   /* > 0: the motion has ended */
void Enemy_SetEventCode(Thing *t, s32 n);
void Zombie_ReadScriptCommand();
s32 Zombie_RunScriptOp(Thing *t);
s32 flGetHierarchySI(const f32 *pos, s8 group);
s16 func_00346C50(const f32 *from, const f32 *to);
u8 Enemy_TurnYawLimited(Thing *t, s16 turn, s16 step);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start, f32 blend);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 se);
void Enemy_StartMotionOnTrack(Thing *t, s16 motion, s8 layer, f32 start, f32 blend);

#ifndef VERSION_F2
void Zombie_ChooseActionKind4();
void Zombie_ChooseActionKind5();
void Zombie_ChooseBaseAction();
void Zombie_ChooseChaseStepByDistance();
void Zombie_ChooseHomeAction();
void Zombie_ChooseMarkStep();
void Zombie_ChoosePatrolStepBySlope();
void Zombie_ChooseStartStep();
void Zombie_ChooseStepByMode();
void Zombie_ChooseStepRandomly();
void Zombie_ChooseWalkStepBySlope();
void Zombie_EnterFollowRoute();
void Zombie_EnterGoToTarget();
#endif
void Zombie_ChooseActionKind6();
void Zombie_ChooseIdleStep();
void Zombie_ChooseLieOrSlowWalk();
void Zombie_ChooseStateByHomeDistance();
#ifdef VERSION_F2
void Zombie_ChooseFollowRoute();
void Zombie_ChooseIdleOrPatrol();
void Zombie_ChooseIdleOrWalk();
void func_00684F40();
#endif

#ifdef VERSION_F2
/* Enemy_SaveStateAndEndAction */
void (*D_006E5740[11])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_ChooseIdleOrPatrol, (void (*)(Enemy *t))Zombie_ChooseIdleOrPatrol,
    (void (*)(Enemy *t))Zombie_ChooseIdleOrPatrol, (void (*)(Enemy *t))Zombie_ChooseFollowRoute,
    (void (*)(Enemy *t))Zombie_ChooseIdleOrWalk, (void (*)(Enemy *t))Zombie_ChooseIdleOrPatrol,
    (void (*)(Enemy *t))Zombie_ChooseActionKind6, (void (*)(Enemy *t))Zombie_ChooseStateByHomeDistance,
    (void (*)(Enemy *t))func_00684F40, (void (*)(Enemy *t))Zombie_ChooseLieOrSlowWalk,
    (void (*)(Enemy *t))Zombie_ChooseIdleStep,
};
#else
/* Enemy_SaveStateAndEndAction */
void (*D_006E5740[11])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_ChooseWalkStepBySlope, (void (*)(Enemy *t))Zombie_ChooseStepByMode,
    (void (*)(Enemy *t))Zombie_ChooseMarkStep, (void (*)(Enemy *t))Zombie_EnterFollowRoute,
    (void (*)(Enemy *t))Zombie_ChooseStepRandomly, (void (*)(Enemy *t))Zombie_ChooseIdleStep,
    (void (*)(Enemy *t))Zombie_ChooseActionKind6, (void (*)(Enemy *t))Zombie_ChooseStateByHomeDistance,
    (void (*)(Enemy *t))Zombie_ChoosePatrolStepBySlope, (void (*)(Enemy *t))Zombie_ChooseLieOrSlowWalk,
    (void (*)(Enemy *t))Zombie_ChooseStartStep,
};

/* Zombie_StartWander */
void (*D_006E5770[11])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_ChooseBaseAction, (void (*)(Enemy *t))Zombie_ChooseStepByMode,
    (void (*)(Enemy *t))Zombie_ChooseMarkStep, (void (*)(Enemy *t))Zombie_EnterFollowRoute,
    (void (*)(Enemy *t))Zombie_EnterGoToTarget, (void (*)(Enemy *t))Zombie_ChooseActionKind5,
    (void (*)(Enemy *t))Zombie_ChooseActionKind6, (void (*)(Enemy *t))Zombie_ChooseHomeAction,
    (void (*)(Enemy *t))Zombie_ChooseBaseAction, (void (*)(Enemy *t))Zombie_ChooseChaseStepByDistance,
    (void (*)(Enemy *t))Zombie_ChooseBaseAction,
};

/* Enemy_EndAction */
void (*D_006E57A0[11])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_ChooseBaseAction, (void (*)(Enemy *t))Zombie_ChooseStepByMode,
    (void (*)(Enemy *t))Zombie_ChooseMarkStep, (void (*)(Enemy *t))Zombie_EnterFollowRoute,
    (void (*)(Enemy *t))Zombie_ChooseActionKind4, (void (*)(Enemy *t))Zombie_ChooseActionKind5,
    (void (*)(Enemy *t))Zombie_ChooseActionKind6, (void (*)(Enemy *t))Zombie_ChooseHomeAction,
    (void (*)(Enemy *t))Zombie_ChooseBaseAction, (void (*)(Enemy *t))Zombie_ChooseChaseStepByDistance,
    (void (*)(Enemy *t))Zombie_ChooseBaseAction,
};
#endif

#ifdef VERSION_F2
void Zombie_ChooseChase();
void Zombie_ChooseHomeAction();
void Zombie_ChooseReachStep();
void Zombie_ChooseReactStep();
void Zombie_ChooseWanderStep();
#endif

#ifdef VERSION_F2
/* Zombie_StartWander */
void (*gZombieChoosersOnWander[11])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_ChooseWanderStep, (void (*)(Enemy *t))Zombie_ChooseWanderStep, (void (*)(Enemy *t))Zombie_ChooseWanderStep,
    (void (*)(Enemy *t))Zombie_ChooseFollowRoute, (void (*)(Enemy *t))Zombie_ChooseChase,
    (void (*)(Enemy *t))Zombie_ChooseWanderStep, (void (*)(Enemy *t))Zombie_ChooseActionKind6,
    (void (*)(Enemy *t))Zombie_ChooseHomeAction, (void (*)(Enemy *t))Zombie_ChooseWanderStep,
    (void (*)(Enemy *t))Zombie_ChooseReachStep, (void (*)(Enemy *t))Zombie_ChooseWanderStep,
};

/* Enemy_EndAction */
void (*gZombieChoosersAfterAction[11])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_ChooseWanderStep, (void (*)(Enemy *t))Zombie_ChooseWanderStep, (void (*)(Enemy *t))Zombie_ChooseWanderStep,
    (void (*)(Enemy *t))Zombie_ChooseFollowRoute, (void (*)(Enemy *t))Zombie_ChooseReactStep,
    (void (*)(Enemy *t))Zombie_ChooseWanderStep, (void (*)(Enemy *t))Zombie_ChooseActionKind6,
    (void (*)(Enemy *t))Zombie_ChooseHomeAction, (void (*)(Enemy *t))Zombie_ChooseWanderStep,
    (void (*)(Enemy *t))Zombie_ChooseReachStep, (void (*)(Enemy *t))Zombie_ChooseWanderStep,
};
#endif

/* Enters action `act`, step `step`: keeps the old action as the previous one, clears its sub-steps and tells the
   other players.
   Both games. */
void Enemy_EnterState(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    Zombie_SetWait(t);
    if ((u8)act == 2 && ((u32)(u8)step <= 2 || (u8)step == 8)) {
        Enemy_SetEventCode(t, 5);
        return;
    }
    if (t->prevAct[0] == 4) {
        if (t->prevAct[1] == 8 || t->prevAct[1] == 10 || t->prevAct[1] == 11) {
            Enemy_SetEventCode(t, 4);
        } else {
            Enemy_SetEventCode(t, 3);
        }
    } else {
        Enemy_SetEventCode(t, 0);
    }
}

#ifdef VERSION_F2
extern void (*D_00726DD0[])(Thing *t);
#endif
/* Starts wandering: when the zombie is not run by this console it goes to its idle step for its kind and sets its
   wait; otherwise it runs the start function of its kind.
   Both games. */
void Zombie_StartWander(Thing *t) {
    if (Enemy_IsRunByThisMachine(t) == 0) {
        t->prevAct[0] = t->act[0];
        t->prevAct[1] = t->act[1];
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
        Zombie_SetWait(t);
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
/* Ends the current action: when the zombie is not run by this console it waits (a grab pose for kind 6, lying and
   waiting for kind 9, else idling); otherwise it runs the end function of its kind.
   Both games. */
void Enemy_EndAction(Thing *t) {
    if (!Enemy_IsRunByThisMachine(t)) {
        t->prevAct[0] = t->act[0];
        t->prevAct[1] = t->act[1];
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
        Zombie_SetWait(t);
    } else {
#ifdef VERSION_F2
        D_00726E00[t->unk4](t);
#else
        D_006E57A0[t->unk4](t);
#endif
    }
}

/* Turns the zombie toward a heading by at most one step; returns 1 when it has reached the heading, else 0.
   Both games. */
u8 Enemy_TurnYawLimited(Thing *t, s16 turn, s16 step) {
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

/* Kind 1 (scripted zombies): runs the next command of its script, trying again until one is accepted and counting
   the tries.
   File 1 only. */
void Zombie_RunScriptCommand(Thing *t) {
    s8 done = 0;

    while (!done) {
        Zombie_ReadScriptCommand(t);
        done = Zombie_RunScriptOp(t);
        t->unkD7B++;
    }
    t->unkD78 = 0;
    D_0071A069[t->set][0] = t->unkD7B;
    t->tellOthers = 0x34;
}

#ifdef VERSION_F2
void func_00688410(Thing *t);
void func_0057CD80(Thing *t, s16 motion, s32 track, f32 start, f32 blend);
void Enemy_StartMotionLayers(Thing *t, s16 motion, f32 start, f32 blend);
#endif
/* Starts a motion, blending into it by the mode chosen; the same motion just runs on. File 1 only (File 2 has its
   own).
   Both games. */
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode) {
#ifdef VERSION_F2
    /* File 2's motions are numbered apart from File 1's; a blend that is not 0 also runs func_00688410 first */
    f32 start;
    f32 blend = 10.0f * (f32)(u32)gFrameStep;
    s16 cur = t->motion;

    start = 0.0f;
    if (cur != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        } else if (t->act[0] == 1) {
            if (motion == 1 || cur == 1) {
                blend = 20.0f * (f32)(u32)gFrameStep;
            } else if (motion == 3) {
                blend = 5.0f * (f32)(u32)gFrameStep;
            } else if (t->act[1] == 6 && cur == 3) {
                blend = 20.0f * (f32)(u32)gFrameStep;
            } else if (cur == 3 && (motion == 4 || motion == 5)) {
                blend = 15.0f * (f32)(u32)gFrameStep;
            } else if ((cur == 4 || cur == 5) && motion == 2) {
                blend = 15.0f * (f32)(u32)gFrameStep;
            }
        } else if (t->act[0] == 4) {
            if ((cur == 0x14 && motion == 0x13) || (cur == 0x15 && motion == 0x12)) {
                blend = 20.0f;
            } else {
                blend = 10.0f;
            }
        } else if (t->act[0] == 5) {
            if (t->prevAct[0] == 4 && (t->prevAct[1] == 10 || t->prevAct[1] == 11) && (cur == 0x12 || cur == 0x13)) {
                blend = 0.0f;
            } else if ((cur == 0x32 && motion == 0x33) || (cur == 0x33 && motion == 0x37)) {
                blend = 10.0f;
            }
        } else if (t->act[0] == 2) {
            if (cur == 0x3A && motion == 0x3B) {
                blend = 0.0f;
            }
            if (cur == 0x3B && motion == 0x3C) {
                blend = 0.0f;
            }
            if (cur == 0x3C && motion == 0x3D) {
                blend = 0.0f;
            }
        }
        if (motion == 3 && t->unkC37) {
            start = 56.0f;
        }
        if (blend != 0.0f) {
            func_00688410(t);
        }
        switch (mode) {
        case 1:
            func_0057CD80(t, motion, 1, start, blend);
            break;
        default:
            Enemy_StartMotionLayers(t, motion, start, blend);
            break;
        }
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
#else
    f32 start;
    f32 blend = 10.0f * (f32)(u32)gFrameStep;
    s16 cur = t->motion;

    start = 0.0f;
    if (cur != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        } else if (t->act[0] == 1) {
            if ((motion > 0 && motion <= 3) || (cur > 0 && cur < 4)) {
                blend = 20.0f * (f32)(u32)gFrameStep;
            } else if (motion == 8) {
                blend = 5.0f * (f32)(u32)gFrameStep;
            } else if (t->act[1] == 6 && (cur == 8 || cur == 12 || cur == 14)) {
                blend = 20.0f * (f32)(u32)gFrameStep;
            } else if (cur == 8 && (motion == 0x66 || motion == 0x67)) {
                blend = 15.0f * (f32)(u32)gFrameStep;
            } else if ((cur == 0x66 || cur == 0x67) && motion == 5) {
                blend = 15.0f * (f32)(u32)gFrameStep;
            }
        } else if (t->act[0] == 4) {
            if ((cur == 0x36 && motion == 0x33) || (cur == 0x37 && motion == 0x32)) {
                blend = 20.0f;
            } else {
                blend = 10.0f;
            }
        } else if (t->act[0] == 5) {
            if (t->prevAct[0] == 4 && (t->prevAct[1] == 10 || t->prevAct[1] == 11) && (cur == 0x32 || cur == 0x33)) {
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
            Enemy_StartMotionOnTrack(t, motion, 1, start, blend);
            break;
        default:
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, start, blend);
            break;
        }
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
#endif
}
#ifdef VERSION_F2
extern u8 D_0071A05A[];
#endif

/* Clears one flag of the zombie and tells the other players what it is doing. With flag 0 it sends event 0x32; with
   any other value it also reads the route node at its feet into its goal and sends event 0x1E. Both games do the same;
   they differ only in which field the clear touches (File 2 also clears the byte of its enemy set at D_0071A05A).
   Both games. */
#ifdef VERSION_F2
void Enemy_ClearAndSendEvent(Thing *t, s32 flag) {
    FIELD(t, u8, VER(0xC48, 0xC48)) = 0;
    D_0071A05A[t->set * 0x60] = 0;
    if (flag == 0) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
    } else {
        Nav_GetNodePos(t->goalPos, (u8)flGetHierarchySI(t->pos, -1));
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x1E);
    }
}
#else
void Enemy_ClearAndSendEvent(Thing *t, s32 found) {
    t->unkC2B = 0;
    if (found == 0) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
    } else {
        Nav_GetNodePos(t->goalPos, (u8)flGetHierarchySI(t->pos, -1));
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x1E);
    }
}
#endif

/* Tells whether the zombie is in its down action (action 4) and has played its motion past frame 90.
   Both games. */
s32 Zombie_HasFinishedActionFourMotion(Thing *t) {
    if (t->act[0] != 4) {
        return 0;
    }
    if (t->act[1] == 1 && t->motion == VER(0x37, 0x15) && !(t->motionTracks[0].frame < 90.0f)) {
        return 1;
    }
    if ((t->act[1] == 3 || t->act[1] == 12) && t->motion == VER(0x36, 0x14) && !(t->motionTracks[0].frame < 90.0f)) {
        return 1;
    }
    if (t->act[1] == 4 && t->motion == VER(0x52, 0x2E) && !(t->motionTracks[0].frame < 90.0f)) {
        return 1;
    }
    if (t->act[1] == 5 && t->motion == VER(0x38, 0x16) && !(t->motionTracks[0].frame < 90.0f)) {
        return 1;
    }
    if (t->act[1] == 6 && (t->motion == VER(0x3A, 0x17) || t->motion == VER(0x3B, 0x18)) &&
        !(t->motionTracks[0].frame < 90.0f)) {
        return 1;
    }
    return 0;
}

/* Tells whether the zombie is out of health and its enemy set's status is 1: used to tell a zombie that dies lying
   down from one that gets up.
   File 1 only. */
s32 Enemy_HasNoHealthAndSetFlagged(Thing *t) {
    if (FIELD(t, s16, 0x544) > 0) {
        return 0;
    }
    return D_0071A074[t->set * 0x60] == 1;
}

/* Puts the enemy's colour back to opaque white (all four colour bytes 255).
   File 1 only. */
void Enemy_ResetColour(Thing *t) {
    t->color[2] = 0xFF;
    t->color[1] = 0xFF;
    t->color[0] = 0xFF;
    t->color[3] = 0xFF;
}

/* Like the function above that ends an action, but keeps the zombie's old action first so it can come back to it.
   Both games. */
void Enemy_SaveStateAndEndAction(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (!Enemy_IsRunByThisMachine(t)) {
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
        Zombie_SetWait(t);
    } else {
        D_006E5740[t->unk4](t);
    }
}

/* The zombie starts the action that suits where its target is (higher, level or lower) when the target is in range,
   and returns 1 when it started one.
   Both games. */
s32 Zombie_ChooseActionByTargetHeight(Thing *t) {
    Thing *target = t->target;
    s32 changed = 0;
    f32 height;
    f32 distance;
    s8 step;
    s8 roll;

    if (!Enemy_IsRunByThisMachine(t)) {
        return 0;
    }
    if (target == NULL) {
        return 0;
    }
    height = target->pos[1] - t->pos[1];
    /* match: the comparisons keep their original form, as their other order changes what a not-a-number height does */
    if (t->unk_4 == 9) {
        if (test_actor_and_related_flag176_bit_zero_candidate(t) && !(t->targetDist <= 30.0f) && height <= 25.0f &&
            !(height < -25.0f) && Thing_Notices(t, target, 0x2AA8, t->unkD55, 100.0f)) {
            Enemy_EnterState(t, 2, 5);
            changed = 1;
        }
        return changed;
    }
    step = -1;
    if (t->floorKind == 1) {
        roll = random_number(1) % 100;
        if (roll >= 50) {
            distance = 150.0f;
            step = 12;
        } else {
            distance = 100.0f;
            step = 3;
        }
    } else if (height <= 150.0f) {
        if (!(height <= 25.0f)) {
            distance = 150.0f;
            step = 12;
        } else if (!(height < -25.0f)) {
            if (!test_actor_and_related_flag176_bit_zero_candidate(t)) {
                if (random_number(1) & 1) {
                    distance = 150.0f;
                    step = 12;
                } else {
                    distance = 150.0f;
                    step = 9;
                }
            } else {
                roll = random_number(1) % 100;
                if (roll < 20) {
                    distance = 150.0f;
                    step = 12;
                } else if (roll < 40) {
                    distance = 150.0f;
                    step = 9;
                } else {
                    distance = 150.0f;
                    step = 6;
                }
            }
        } else {
            step = 3;
            distance = 100.0f;
        }
    }
    if (step >= 0 && Thing_Notices(t, target, 0x10000, t->unkD55, distance)) {
        Enemy_EnterState(t, 2, (u8)step);
        changed = 1;
    }
    return changed;
}

/* Tells whether the zombie can go for its target: it has been interested for long enough, it is not idle or
   attacking, the target is not more than 100 units above it, is not in a state that rules it out and the zombie is
   not in action 5.
   File 1 only. */
s32 Zombie_CanChaseTarget(Thing *t) {
    Target *p = t->target;

    if (p == NULL) {
        return 0;
    }
    if (t->interest[(u8)t->unkC25][t->targetIndex] <= 3999) {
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

/* Turns the zombie toward a point by at most one step; returns 1 when it faces it.
   Both games. */
void Enemy_TurnTowardPoint(Thing *t, f32 *pos, s16 a) {
    Enemy_TurnYawLimited(t, func_00346C50(t->pos, pos) - t->rot[1], a);
}

/* Sets the code that tells the other players which event just happened to this zombie (0 only for ours, by kind),
   unless events are switched off.
   Both games. */
void Enemy_SetEventCode(Thing *t, s32 n) {
    u8 m;

    switch ((s8)n) {
    case 0:
        if (Enemy_IsRunByThisMachine(t) && t->scripted == 0) {
            if (t->targetChoice != 0) {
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
        if (t->scripted != 0) {
            return;
        }
        if (t->unk4 == 6) {
            m = 0x2D;
        } else {
            m = 0x2A;
        }
        break;
    case 3:
        if (t->scripted != 0) {
            return;
        }
        m = 0xA;
        break;
    case 4:
        if (t->scripted != 0) {
            return;
        }
        if (t->unk4 == 6) {
            m = 0x21;
        } else {
            m = 0x1F;
        }
        break;
    case 5:
        if (t->scripted != 0) {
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
    t->tellOthers = m;
}

#ifdef VERSION_F2
#include "actor_f2.h"
static inline s32 IdS32(s32 x) { return x; }

/* Returns 1 when the actor has a target no more than a hundred units above it, without any of the flags 0x8DC8 and with
   a score (0xC00) of at least 4000, and is in neither action 0 nor 2; otherwise 0.
   File 2 only. */
static s32 Zombie_CanAttackTarget(ActorF2 *a) {
    ActorF2 *target;

    target = a->target;
    if (target == NULL) {
        return 0;
    }
    if (*(s16 *)(a->targetIndex * 2 + (a->unkC42 * 0x14 + IdS32((s32)a)) + 0xC00) < 0xFA0) {
        return 0;
    }
    if (a->act[0] == 0) {
        return 0;
    }
    if (a->act[0] == 2) {
        return 0;
    }
    if ((s32)(100.0f + a->pos[1]) < (s32)target->pos[1]) {
        return 0;
    }
    return (s8)!((target->unkBB8 & 0x8DC8) != 0);
}

/* Returns 1 when the zombie may attack its target and has started the action that suits where the target is;
   otherwise 0.
   File 2 only. */
s32 f2_func_00687AD0(ActorF2 *a) {
    if (Zombie_CanAttackTarget(a) && Zombie_ChooseActionByTargetHeight((Thing *)a)) {
        return 1;
    }
    return 0;
}
#endif

#ifdef VERSION_F2
void func_00688410(Thing *t);
void func_0057CD80(Thing *t, s16 motion, s32 track, f32 start, f32 blend);
void Enemy_StartMotionLayers(Thing *t, s16 motion, f32 start, f32 blend);
#endif
/* Starts a motion at a chosen frame, or lets it run on if it is already playing.
   Both games. */
void Zombie_SetMotionFromFrame(Thing *t, s32 motion, s8 mode, f32 start) {
    f32 blend = 10.0f * (f32)gFrameStep;
    s16 cur = t->motion;

    if (cur != motion) {
#ifdef VERSION_F2
        if (t->act[0] == 2) {
            if (t->act[1] == 10) {
                blend = 0.0f;
            }
        } else if (t->act[0] == 5) {
            if (t->act[1] == 10) {
                blend = 0.0f;
            }
        } else if (motion == 0x1B) {
            blend = 6.0f;
        }
        if (blend != 0.0f) {
            func_00688410(t);
        }
        switch (mode) {
        case 1:
            func_0057CD80(t, motion, 1, start, blend);
            break;
        default:
            Enemy_StartMotionLayers(t, motion, start, blend);
            break;
        }
#else
        if (t->act[0] == 2) {
            if (t->act[1] == 10) {
                blend = 0.0f;
            }
        } else if (t->act[0] == 5 && cur == 0x5B && motion == 5) {
            blend = 10.0f;
        }
        switch (mode) {
        case 1:
            Enemy_StartMotionOnTrack(t, motion, 1, start, blend);
            break;
        default:
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, start, blend);
            break;
        }
#endif
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

#ifdef VERSION_F2
void func_0057CD80(Thing *t, s16 motion, s32 track, f32 start, f32 blend);
void Enemy_StartMotionLayers(Thing *t, s16 motion, f32 start, f32 blend);
#endif

/* Starts a motion without blending into it, from a set frame for some of them; ticks the one it is in.
   Both games. */
void Zombie_SetMotion(Thing *t, s32 motion, s8 mode) {
    f32 start = 0.0f;
    s16 cur = t->motion;

    if (cur != motion) {
#ifdef VERSION_F2
        /* File 2 has no start for 7 to 5, and its motion 3 is File 1's 8. */
        if (motion == 3 && t->unkC37) {
            start = 56.0f;
        }
        switch (mode) {
        case 1:
            func_0057CD80(t, motion, 1, start, 0.0f);
            break;
        default:
            Enemy_StartMotionLayers(t, motion, start, 0.0f);
            break;
        }
#else
        if (cur == 7 && motion == 5) {
            start = 62.0f;
        } else if (motion == 8 && t->unkC37) {
            start = 56.0f;
        }
        switch (mode) {
        case 1:
            Enemy_StartMotionOnTrack(t, motion, 1, start, 0.0f);
            break;
        default:
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, start, 0.0f);
            break;
        }
#endif
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* Starts the hit reaction (action 3) at the step that suits its kind: step 6 for kind 6, 8 for kind 9, otherwise by
   how hard it was hit.
   File 1 only. */
void Zombie_EnterHitReaction(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unk4 == 6) {
        t->act[1] = 6;
        t->posture = 2;
    } else if (t->unk4 == 9) {
        t->act[1] = 8;
        t->posture = 1;
    } else {
        switch (t->hitStrength) {
        case 0:
            t->act[1] = 2;
            t->posture = 1;
            break;
        case 1:
            t->act[1] = 3;
            t->posture = 1;
            break;
        case 2:
            Zombie_PickStagger(t);
            if (FIELD(t, u8, VER(0xB1F, 0xB1F)) == 0) {
                t->posture = 2;
            } else {
                t->posture = 1;
            }
            break;
        }
    }
}

/* Picks what a zombie does after getting up: ends its action when the target test says so, otherwise it idles
   (lying and waiting for kind 9).
   Both games. */
void Zombie_ChooseAfterGetUp(Thing *t) {
    if (Enemy_TakeNoticedTarget(t, t->unkD55)) {
        Enemy_EndAction(t);
    } else if (t->unk4 == 9) {
        Enemy_EnterState(t, 1, 0x19);
    } else {
        Enemy_EnterState(t, 1, 0);
    }
}

/* Brings both of the zombie's pushes back toward zero, 200 a frame, in the direction the slope sets.
   Both games. */
void Zombie_DecayPushes(Thing *t) {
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
/* Tells whether the zombie is in a hit reaction step (action 3, step 2, 3, 4, 6 or 8). File 1 only (File 2 has its
   own).
   File 1 only. */
static s32 Zombie_IsInHitStep(Thing *t) {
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
/* Tells whether the zombie is in none of the hit reaction steps (action 3, step 2, 3, 4, 6, 8) and none of the down
   steps (action 4, step 0, 2, 7 to 11). File 1 only (File 2 has its own).
   File 1 only. */
s32 Zombie_IsNotInHitOrDownStep(Thing *t) {
    if (Zombie_IsInHitStep(t)) {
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
