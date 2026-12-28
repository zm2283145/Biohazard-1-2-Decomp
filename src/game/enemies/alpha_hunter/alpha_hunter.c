/* BOTH GAMES | game > enemies > alpha hunter > alpha_hunter.c */
/* The alpha hunter, MA-124 (enemy type 22), both games: the dispatchers of its turn, hurt, down and entrance actions
   and some of their steps. t->act[0] is its action, t->act[1] the step and t->act[2] where in the step it is. Actions:
   1 move, 2 turn, 3 hurt, 4 down, 5 hidden, 7 entrance, 10 reset. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"
#include "alpha_hunter.h"
#ifdef VERSION_F1
#include "alpha_hunter_door_f1.h"
#endif

extern void (*jtbl_006DAEB0[])(Thing *t);
extern void (*jtbl_006DAEE0[])(Thing *t);
extern void (*jtbl_006DAE90[])(Thing *t);
extern void (*jtbl_006DAF30[])(Thing *t);

void AlphaHunter_ChangeMotion(Thing *t, s32 motion);
s32 Thing_PickTarget(Thing *t, s32 a);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

void activate_actor_animation_track_banks(Thing *t);
extern u8 gEnemySetTimer[];
extern u8 D_0071A04C[];
extern u8 D_0071A04E[];

u8 Thing_TurnBy(Thing *t, s16 diff, s16 step);
void AlphaHunter_ChangeMotionNoBlend(Thing *t, s32 motion);

#ifdef VERSION_F2
void AlphaHunter_ChangeMotionF2(Thing *t, s32 motion);
#endif
extern void (*jtbl_23AB48)(Thing *t);

void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(Thing *t, u8 *counter);
void AlphaHunter_TurnTowardPoint(Thing *t, f32 *to, s32 limit);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
s16 Enemy_GetRandomLongWait();

s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
extern void (*jtbl_006DAF00[])(Thing *t);

#ifndef VERSION_F2
void AlphaHunter_AppearAfterDelay();
void AlphaHunter_AppearAtStoredPlace();
void AlphaHunter_EntranceStep2();
void AlphaHunter_FadeOutAndRelocate();
void AlphaHunter_FallAfterHit(Enemy *t);
void AlphaHunter_FallAfterStrongHit(Enemy *t);
void AlphaHunter_Flinch(Enemy *t);
void AlphaHunter_GetUpPosture1();
void AlphaHunter_GetUpPosture2();
void AlphaHunter_Hide(Enemy *t);
void AlphaHunter_HopFromHit();
void AlphaHunter_HopFromHitThenKnockDown();
void AlphaHunter_KnockedDown();
void AlphaHunter_LieDownPosture1(Enemy *t);
void AlphaHunter_LieDownPosture2(Enemy *t);
void AlphaHunter_RecoilThenRecoverOrDie();
void AlphaHunter_RecoverFromHit();
void AlphaHunter_ResumeChase();
void AlphaHunter_RiseAndDropIn();
void AlphaHunter_StaggerFromHit();
void AlphaHunter_TurnAndPounce();
void AlphaHunter_TurnAroundStep0(Enemy *t);
void AlphaHunter_TurnAroundStep1();
void AlphaHunter_TurnAroundStep2();
void AlphaHunter_TurnAroundStep3();
void AlphaHunter_TurnAroundStep5();
void AlphaHunter_WaitForEventFlag();
#endif

#ifndef VERSION_F2
/* Turning. */
void (*jtbl_006DAE90[6])(Enemy *t) = {
    (void (*)(Enemy *t))AlphaHunter_TurnAroundStep0, (void (*)(Enemy *t))AlphaHunter_TurnAroundStep1,
    (void (*)(Enemy *t))AlphaHunter_TurnAroundStep2, (void (*)(Enemy *t))AlphaHunter_TurnAroundStep3,
    (void (*)(Enemy *t))AlphaHunter_TurnAndPounce, (void (*)(Enemy *t))AlphaHunter_TurnAroundStep5,
};

/* After a hit. */
void (*jtbl_006DAEB0[10])(Enemy *t) = {
    (void (*)(Enemy *t))AlphaHunter_Flinch, (void (*)(Enemy *t))AlphaHunter_StaggerFromHit,
    (void (*)(Enemy *t))AlphaHunter_RecoverFromHit, (void (*)(Enemy *t))AlphaHunter_HopFromHit,
    (void (*)(Enemy *t))AlphaHunter_FallAfterHit, (void (*)(Enemy *t))AlphaHunter_KnockedDown,
    (void (*)(Enemy *t))AlphaHunter_FallAfterStrongHit, (void (*)(Enemy *t))AlphaHunter_HopFromHitThenKnockDown,
    (void (*)(Enemy *t))AlphaHunter_RecoilThenRecoverOrDie, (void (*)(Enemy *t))AlphaHunter_ResumeChase,
};

/* Down. */
void (*jtbl_006DAEE0[5])(Enemy *t) = {
    (void (*)(Enemy *t))AlphaHunter_LieDownPosture2, (void (*)(Enemy *t))AlphaHunter_GetUpPosture2,
    (void (*)(Enemy *t))AlphaHunter_LieDownPosture1, (void (*)(Enemy *t))AlphaHunter_GetUpPosture1,
    (void (*)(Enemy *t))AlphaHunter_FadeOutAndRelocate,
};

/* Hidden. */
void (*jtbl_006DAF00[5])(Enemy *t) = {
    (void (*)(Enemy *t))AlphaHunter_Hide, (void (*)(Enemy *t))AlphaHunter_Hide,
    (void (*)(Enemy *t))AlphaHunter_AppearAfterDelay, (void (*)(Enemy *t))AlphaHunter_WaitForEventFlag,
    (void (*)(Enemy *t))AlphaHunter_RiseAndDropIn,
};

/* Entering the room. */
void (*jtbl_006DAF30[4])(Enemy *t) = {
    (void (*)(Enemy *t))AlphaHunter_StepDoor, (void (*)(Enemy *t))AlphaHunter_AppearAtStoredPlace,
    (void (*)(Enemy *t))AlphaHunter_EntranceStep2, (void (*)(Enemy *t))AlphaHunter_StepLinkedDoor,
};
#endif

#ifndef VERSION_F2
typedef struct {
    s8 bank;
    u8 pad1[7];
    s16 frame1;
    s16 frame0;
} CategoryMot12F1;
#endif

#ifndef VERSION_F2
CategoryMot12F1 D_006DB040[31] = {
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 100, 100 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 101, 101 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 105, 105 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 107, 107 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 106, 106 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 110, 110 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 200, 200 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 201, 201 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 305, 305 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 306, 306 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 300, 300 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 301, 301 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 302, 302 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 303, 303 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 304, 304 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 322, 322 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 323, 323 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 324, 324 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 310, 310 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 311, 311 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 312, 312 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 313, 313 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 314, 314 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 315, 315 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 316, 316 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 317, 317 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 318, 318 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 319, 319 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 320, 320 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 321, 321 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 330, 330 },
};

u32 D_006DB280[160] = {
    0x00000002U, 0x00000000U, 0x00640064U, 0x00000002U, 0x00000000U, 0x00650065U, 0x00000002U, 0x00000000U,
    0x00660066U, 0x00000002U, 0x00000000U, 0x00680068U, 0x00000002U, 0x00000000U, 0x00960096U, 0x00000002U,
    0x00000000U, 0x00A200A2U, 0x00000002U, 0x00000000U, 0x00970097U, 0x00000002U, 0x00000000U, 0x009B009BU,
    0x00000002U, 0x00000000U, 0x009C009CU, 0x00000002U, 0x00000000U, 0x00A500A5U, 0x00000002U, 0x00000000U,
    0x00A600A6U, 0x00000002U, 0x00000000U, 0x009D009DU, 0x00000002U, 0x00000000U, 0x009E009EU, 0x00000002U,
    0x00000000U, 0x009F009FU, 0x00000002U, 0x00000000U, 0x00A300A3U, 0x00000002U, 0x00000000U, 0x00FA00FAU,
    0x00000002U, 0x00000000U, 0x00FB00FBU, 0x00000002U, 0x00000000U, 0x015E015EU, 0x00000002U, 0x00000000U,
    0x015F015FU, 0x00000002U, 0x00000000U, 0x01610161U, 0x00000002U, 0x00000000U, 0x01620162U, 0x00000002U,
    0x00000000U, 0x01630163U, 0x00000002U, 0x00000000U, 0x012F012FU, 0x00000002U, 0x00000000U, 0x01310131U,
    0x00000002U, 0x00000000U, 0x01640164U, 0x00000002U, 0x00000000U, 0x01650165U, 0x00000002U, 0x00000000U,
    0x01660166U, 0x00000002U, 0x00000000U, 0x01360136U, 0x00000002U, 0x00000000U, 0x01380138U, 0x00000002U,
    0x00000000U, 0x012C012CU, 0x00000002U, 0x00000000U, 0x012D012DU, 0x00000002U, 0x00000000U, 0x01410141U,
    0x00000002U, 0x00000000U, 0x01420142U, 0x00000002U, 0x00000000U, 0x012F012FU, 0x00000002U, 0x00000000U,
    0x01300130U, 0x00000002U, 0x00000000U, 0x01360136U, 0x00000002U, 0x00000000U, 0x01370137U, 0x00000002U,
    0x00000000U, 0x01310131U, 0x00000002U, 0x00000000U, 0x01320132U, 0x00000002U, 0x00000000U, 0x01380138U,
    0x00000002U, 0x00000000U, 0x01390139U, 0x00000002U, 0x00000000U, 0x01350135U, 0x00000002U, 0x00000000U,
    0x01430143U, 0x00000002U, 0x00000000U, 0x015F015FU, 0x00000002U, 0x00000000U, 0x01330133U, 0x00000002U,
    0x00000000U, 0x013D013DU, 0x00000002U, 0x00000000U, 0x013E013EU, 0x00000002U, 0x00000000U, 0x01340134U,
    0x00000002U, 0x00000000U, 0x013F013FU, 0x00000002U, 0x00000000U, 0x01400140U, 0x00000002U, 0x00000000U,
    0x013A013AU, 0x00000002U, 0x00000000U, 0x013B013BU, 0x00000002U, 0x00000000U, 0x013C013CU, 0x00000000U,
};
#endif

/* Idles until its wait ends; when a target comes into range it waits a random reaction time and then goes for it if it
   is still there.
   Both games. */
void AlphaHunter_IdleWatchForTarget(Thing *t) {
    s16 n;

    switch (t->act[3]) {
    case 0:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            if (--t->timer1 < 0) {
                AlphaHunter_StartIdleOrRoam(t);
            }
        } else if (Thing_PickTarget(t, 0xFA)) {
            t->act[3]++;
#ifdef VERSION_F2
            t->timer0 = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->waitRow);
#else
            t->timer1 = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->waitRow);
#endif
        }
        break;
    case 1:
#ifdef VERSION_F2
        n = t->timer0 - 1;
        t->timer0 = n;
#else
        n = t->timer1 - 1;
        t->timer1 = n;
#endif
        if (n < 0) {
            if (Thing_PickTarget(t, 0xFA)) {
                AlphaHunter_StartChase(t);
            } else {
                t->act[3] = 0;
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Walks backward five units a frame while turning to face the target.
   Both games. */
void AlphaHunter_BackAwayStep(Thing *t) {
    Thing *tgt = t->target;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->timer1 = Enemy_GetRandomLongWait(0x16); /* match: the original passes a stray 0x16 in a0 */
        VER_LABEL(AlphaHunter_ChangeMotion, AlphaHunter_ChangeMotionF2)(t, 1);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        t->unkC82 = 1;
        t->pos[0] -= 5.0f * func_003400C0(t->rot[1]);
        t->pos[2] -= 5.0f * func_00340100(t->rot[1]);
        AlphaHunter_TurnTowardPoint(t, tgt->pos, 0x600);
        tick_actor_animation_tracks_candidate(t, 1.0f);
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, (u8 *)t + ENM_VER(0xC38, 0xC56)); /* File 2's counter is at 0xC56 */
        break;
    }
}

/* Stands for 30 frames, turns half round with motion 0x1C and starts over.
   File 1 only. */
void AlphaHunter_TurnInPlaceStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->timer1 = 0x1E;
        AlphaHunter_ChangeMotion(t, 0);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            t->act[2]++;
            AlphaHunter_ChangeMotion(t, 0x1C);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2] = 1;
            t->timer1 = 0x1E;
            t->rot[1] += -0x8000;
            AlphaHunter_ChangeMotionNoBlend(t, 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    }
}

/* Action 2 (turn): runs the current step.
   File 1 only. */
void AlphaHunter_RunTurnAction(Thing *t) {
    jtbl_006DAE90[t->act[1]](t);
}

/* Turns toward the target: a large turn plays motion 0x1C first, then the hunter turns at most 0x800 a frame, plays
   motion 0x12 and moves to action 1, step 2.
   File 1 only. */
void AlphaHunter_TurnAroundStep0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->timer2 = t->targetAngle + t->rot[1];
        if (t->targetAngle >= 0x5000 || t->targetAngle < -0x4FFF) {
            t->act[2]++;
            AlphaHunter_ChangeMotion(t, 0x1C);
        } else {
            t->act[2] += 2;
            AlphaHunter_ChangeMotion(t, 0);
        }
        t->parts[33] &= 0xFE;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            t->rot[1] += -0x8000;
            AlphaHunter_ChangeMotionNoBlend(t, 0);
        }
        break;
    case 2:
        if (Thing_TurnBy(t, t->timer2 - t->rot[1], 0x800)) {
            t->act[2]++;
            AlphaHunter_ChangeMotion(t, 0x12);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            AlphaHunter_ChangeAction(t, 1, 2);
        }
        break;
    }
}

/* Action 3 (hurt): marks its enemy set as hit and runs the current step.
   File 1 only. */
void AlphaHunter_RunHurtAction(Thing *t) {
    gEnemySetsDead[t->set * 0x60] |= 0x10;
    jtbl_006DAEB0[t->act[1]](t);
}

/* Plays motion 9, or one of motions 6 to 8 at random, then goes for a target in range or goes back to idling or
   roaming.
   File 1 only. */
void AlphaHunter_Flinch(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        AlphaHunter_ChangeMotion(
            t, FIELD(t, u8, VER(0xB1F, 0xB1F)) != 0 ? 9 : random_number(1) % 3 + 6);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (Thing_PickTarget(t, 0xFA)) {
                AlphaHunter_ChooseNextAction(t);
            } else {
                AlphaHunter_StartIdleOrRoam(t);
            }
        }
        break;
    }
}

/* Plays reaction motion 0xC or 0xD, then moves the actor to action 4 with a step picked by its health and
   posture.
   Both games. */
void AlphaHunter_FallAfterHit(Thing *t) {
    t->enemyFlags |= VER(1, 0x201);
    t->moveFlags = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
#ifdef VERSION_F2
        AlphaHunter_ChangeMotionF2(t, t->hitWhere ? 0xD : 0xC);
#else
        AlphaHunter_ChangeMotion(t, t->hitWhere ? 0xD : 0xC);
#endif
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (t->hp <= 0) {
                if (t->posture == 1) {
                    AlphaHunter_ChangeAction(t, 4, 2);
                } else {
                    AlphaHunter_ChangeAction(t, 4, 0);
                }
            } else {
                if (t->posture == 1) {
                    AlphaHunter_ChangeAction(t, 4, 3);
                } else {
                    AlphaHunter_ChangeAction(t, 4, 1);
                }
            }
        }
        break;
    }
}

/* Plays reaction motion 0x1E or 0x1D, then moves the actor to action 4 with a step picked by its set record and
   posture.
   File 1 only. */
void AlphaHunter_FallAfterStrongHit(Thing *t) {
    t->enemyFlags |= 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (FIELD(t, u8, VER(0xB1F, 0xB1F)) == 0) {
            AlphaHunter_ChangeMotion(t, 0x1E);
        } else {
            AlphaHunter_ChangeMotion(t, 0x1D);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (D_0071A074[t->set * 0x60] == 1) {
                AlphaHunter_ChangeAction(t, 4, 4);
            } else if (t->posture == 1) {
                AlphaHunter_ChangeAction(t, 4, 2);
            } else {
                AlphaHunter_ChangeAction(t, 4, 0);
            }
        }
        break;
    }
}

/* Action 4 (down): runs the current step.
   File 1 only. */
void AlphaHunter_RunDownAction(Thing *t) {
    jtbl_006DAEE0[t->act[1]](t);
}

/* Holds the first frame of motion 0xF until the actor's gEnemySetTimer entry is 0xFF, then restores its health from its
   set record and moves it to action 4, sub-action 1.
   File 1 only. */
void AlphaHunter_LieDownPosture2(Thing *t) {
    t->enemyFlags |= 1;
    t->moveFlags = 4;
    if (t->hp <= 0) {
        t->noHitTimer = 0xFF;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 2;
        AlphaHunter_ChangeMotion(t, 0xF);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (gEnemySetTimer[t->set] == 0xFF) {
            gEnemySetsDead[t->set * 0x60] = 0;
            t->hp = *(s16 *)&D_0071A04E[t->set * 0x60];
            *(s16 *)&D_0071A04C[t->set * 0x60] = *(s16 *)&D_0071A04E[t->set * 0x60];
            AlphaHunter_ChangeAction(t, 4, 1);
        }
        break;
    }
}

/* Holds the first frame of motion 0xE until the actor's gEnemySetTimer entry is 0xFF, then restores its health from its
   set record and moves it to action 4, sub-action 3.
   File 1 only. */
void AlphaHunter_LieDownPosture1(Thing *t) {
    t->enemyFlags |= 1;
    t->moveFlags = 4;
    if (t->hp <= 0) {
        t->noHitTimer = 0xFF;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 1;
        AlphaHunter_ChangeMotion(t, 0xE);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (gEnemySetTimer[t->set] == 0xFF) {
            gEnemySetsDead[t->set * 0x60] = 0;
            t->hp = *(s16 *)&D_0071A04E[t->set * 0x60];
            *(s16 *)&D_0071A04C[t->set * 0x60] = *(s16 *)&D_0071A04E[t->set * 0x60];
            AlphaHunter_ChangeAction(t, 4, 3);
        }
        break;
    }
}

/* Action 5 (hidden): runs the current step.
   File 1 only. */
void AlphaHunter_RunHiddenAction(Thing *t) {
    jtbl_006DAF00[t->act[1]](t);
}

/* Hides the alpha hunter: invisible, off the floor, and unhittable.
   File 1 only. */
void AlphaHunter_Hide(Thing *t) {
    t->visible = 0;
    t->moveFlags = 0x1F;
    t->noHitTimer = 0xFF;
    t->noFloor = 1;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
}

/* Action 7 (entrance): runs the current step.
   File 1 only. */
void AlphaHunter_RunEntranceAction(Thing *t) {
    jtbl_006DAF30[t->act[1]](t);
}

/* Action 10 (reset): runs the current step.
   File 1 only. */
void AlphaHunter_RunResetAction(Thing *t) {
    (&jtbl_23AB48)[t->act[1]](t);
}

#ifdef VERSION_F1
/* Action 7, step 0: places the alpha hunter at its room door, plays the door-opening or waiting motion for that door
   kind, and enters idle or roam once inside.
   File 1 only. */
void AlphaHunter_StepDoor(Thing *t) {
    AlphaHunterDoorView *v = (AlphaHunterDoorView *)t;
    s32 id;
    s32 status;

    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->noFloor = 0;
    switch (t->act[2]) {
    case 0:
        v->active1 = 1;
        v->doorActive = 0;
        v->doorKind = 0;
        id = D_0071A054[t->set * 0x60];
        dispatch_interaction_update_mode_zero_through_five_adapter_candidate(1, id, (DrawObjFull *)t);
        t->rot[1] = v->doorYaw;
        *(AlphaHunterVec3 *)t->pos = v->doorPos;
        if (v->doorActive != 0) {
            switch (v->doorKind) {
            default:
                return;
            case 0:
                break;
            case 7:
                t->act[2] = 1;
                t->timer1 = 30;
                AlphaHunter_ChangeMotionNoBlend(t, 1);
                activate_actor_animation_track_banks(t);
                break;
            case 0x1A:
            case 0x29:
                switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate((u8)id)) {
                case 1:
                case 6:
                    t->act[2] = 1;
                    t->timer1 = 30;
                    AlphaHunter_ChangeMotionNoBlend(t, 1);
                    activate_actor_animation_track_banks(t);
                    break;
                case 5:
                    t->act[2] = 2;
                    AlphaHunter_ChangeMotionNoBlend(t, 0);
                    activate_actor_animation_track_banks(t);
                    break;
                case 4:
                    t->act[2] = 3;
                    t->timer1 = 30;
                    Actor_StartDoorModelProgram(t, v->doorModel);
                    AlphaHunter_ChangeMotionNoBlend(t, 0);
                    activate_actor_animation_track_banks(t);
                    break;
                default:
                    t->act[2] = 4;
                    AlphaHunter_ChangeMotionNoBlend(t, 0x12);
                    activate_actor_animation_track_banks(t);
                    v->contactFlag &= ~1;
                    break;
                }
                break;
            case 1:
            case 3:
            case 2:
            case 4:
            case 5:
            case 6:
            case 0x27:
            case 0x28:
                t->act[2] = 4;
                AlphaHunter_ChangeMotionNoBlend(t, 0x12);
                activate_actor_animation_track_banks(t);
                v->contactFlag &= ~1;
                break;
            }
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            AlphaHunter_StartIdleOrRoam(t);
        }
        break;
    case 2:
        switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(D_0071A054[t->set * 0x60])) {
        case 1:
        case 6:
            t->act[2] = 1;
            t->timer1 = 30;
            AlphaHunter_ChangeMotion(t, 1);
            activate_actor_animation_track_banks(t);
            break;
        case 4:
            t->act[2] = 3;
            t->timer1 = 30;
            Actor_StartDoorModelProgram(t, v->doorModel);
            AlphaHunter_ChangeMotion(t, 0);
            activate_actor_animation_track_banks(t);
            break;
        case 5:
            break;
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            t->act[2] = 1;
            t->timer1 = 30;
            AlphaHunter_ChangeMotion(t, 1);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 4:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        v->doorActive = 0;
        v->doorKind = 0;
        id = D_0071A054[t->set * 0x60];
        dispatch_interaction_update_mode_zero_through_five_adapter_candidate(1, id, (DrawObjFull *)t);
        t->rot[1] = v->doorYaw;
        *(AlphaHunterVec3 *)t->pos = v->doorPos;
        status = classify_interaction_status_from_room_masks_and_scene_slot_state_candidate((u8)id);
        if (status == 1 || status == 6) {
            t->act[2]++;
            v->contactFlag |= 1;
        } else if (v->doorActive != 0) {
            switch (v->doorKind) {
            case 7:
                t->act[2]++;
                v->contactFlag |= 1;
                break;
            }
        }
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            t->timer1 = 30;
            AlphaHunter_ChangeMotion(t, 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 6:
        if (--t->timer1 <= 0) {
            t->act[2] = 1;
            t->timer1 = 30;
            AlphaHunter_ChangeMotion(t, 1);
            activate_actor_animation_track_banks(t);
        }
        break;
    }
}
#endif
