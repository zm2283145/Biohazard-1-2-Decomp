/* BOTH GAMES | game > enemies > alpha hunter > hops.c */
/* Alpha Hunter (type 22): backward hop, turn-and-pounce leap, and ceiling drop-in arrival. */

#include "alpha_hunter_actions.h"

#ifdef VERSION_F2
/* File 2's own names for these. */
#define AlphaHunter_ChangeMotion AlphaHunter_ChangeMotionF2
#define AlphaHunter_ChangeMotionNoBlend AlphaHunter_ChangeMotionNoBlendF2
#define D_006DAF18 D_0071CF90
extern Vec3 D_0071CF90;
#endif

extern void (*D_006DAE20[])(Thing *t);  /* its actions */
extern u8 D_006DAE10[];
s32 AlphaHunter_TakeHit(Thing *t);
void AlphaHunter_SetStepTimers(Thing *t);
void AlphaHunter_CountDownCooldowns(Thing *t); /* match: the original passes the hunter, which it does not read */
void Enemy_DecayKnockDown(Thing *t);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void Enemy_RunKnockbacks();
void Thing_UpdateTargetRelation(Thing *t, void *target);
void Zone_Trigger(f32 r, f32 *pos, Thing *o, s32 mask);
void Char_RotatedDisplacement(Thing *o);
void send_once_actor_event_from_four_scenario_tables_candidate(Thing *t, s32 n);

typedef struct {
    s16 v[4];
} HunterRot4;

#ifndef VERSION_F2
u8 D_006DAE10[16] = {
    0x70, 0x17, 0xA6, 0x0E, 6, 0, 0x90, 0xE8, 0x5A, 0xF1, 6, 0, 0, 0, 0, 0,
};
#endif

#ifndef VERSION_F2
void AlphaHunter_Init(Enemy *t);
void AlphaHunter_RunDownAction();
void AlphaHunter_RunEntranceAction();
void AlphaHunter_RunHiddenAction();
void AlphaHunter_RunHurtAction();
void AlphaHunter_RunMoveAction();
void AlphaHunter_RunResetAction();
void AlphaHunter_RunTurnAction();
void AlphaHunter_UnusedAction();
#endif

#ifndef VERSION_F2
/* Actions. */
void (*D_006DAE20[11])(Enemy *t) = {
    (void (*)(Enemy *t))AlphaHunter_Init, (void (*)(Enemy *t))AlphaHunter_RunMoveAction,
    (void (*)(Enemy *t))AlphaHunter_RunTurnAction, (void (*)(Enemy *t))AlphaHunter_RunHurtAction,
    (void (*)(Enemy *t))AlphaHunter_RunDownAction, (void (*)(Enemy *t))AlphaHunter_RunHiddenAction,
    (void (*)(Enemy *t))AlphaHunter_UnusedAction, (void (*)(Enemy *t))AlphaHunter_RunEntranceAction,
    (void (*)(Enemy *t))AlphaHunter_UnusedAction, (void (*)(Enemy *t))AlphaHunter_UnusedAction,
    (void (*)(Enemy *t))AlphaHunter_RunResetAction,
};
#endif

#ifdef VERSION_F2
/* The hidden and appearance steps copy just XYZ before rotating these. */
Vec3 D_006DAF18 = { 0.0f, 0.0f, 10.0f };
#else
Vec3 D_006DAF18 = { 0.0f, 0.0f, 10.0f };
#endif

#ifdef VERSION_F2
extern unsigned char AlphaHunter_RunEntryAction[];
void AlphaHunter_InitF2();
void AlphaHunter_RunDownActionF2();
void AlphaHunter_RunHiddenActionF2();
void AlphaHunter_RunHurtActionF2();
void AlphaHunter_RunMoveActionF2();
void AlphaHunter_RunResetActionF2();
void AlphaHunter_RunTurnActionF2();
void AlphaHunter_UnusedActionF2();
#endif

#ifdef VERSION_F2
u8 D_006DAE10[12] __attribute__((aligned(8))) = {
    0x70, 0x17, 0xA6, 0x0E, 6, 0, 0x90, 0xE8, 0x5A, 0xF1, 6, 0,
};

/* Actions. */
void (*D_006DAE20[11])(Enemy *t) = {
    (void (*)(Enemy *t))AlphaHunter_InitF2, (void (*)(Enemy *t))AlphaHunter_RunMoveActionF2,
    (void (*)(Enemy *t))AlphaHunter_RunTurnActionF2, (void (*)(Enemy *t))AlphaHunter_RunHurtActionF2,
    (void (*)(Enemy *t))AlphaHunter_RunDownActionF2, (void (*)(Enemy *t))AlphaHunter_RunHiddenActionF2,
    (void (*)(Enemy *t))AlphaHunter_UnusedActionF2, (void (*)(Enemy *t))AlphaHunter_RunEntryAction,
    (void (*)(Enemy *t))AlphaHunter_UnusedActionF2, (void (*)(Enemy *t))AlphaHunter_UnusedActionF2,
    (void (*)(Enemy *t))AlphaHunter_RunResetActionF2,
};
#endif

#ifndef VERSION_F2
f32 D_006DCFB0[4] = {
    0.0f, 0.0f, 0.0f, 200.0f,
};
#endif

#ifdef VERSION_F1
/* match: a u8 second argument, so the 4 and 2 passed to it load as 64-bit constants as in the original. */
void refresh_actor_control_and_store_explicit_substate_candidate(Thing *t, u8 sub);
typedef struct Knock Knock;
extern void (*gHitEffects[])(Thing *, s32);
void *Enemy_FindAttacker(Thing *t);
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o);
void Knockback_StartRandomPair(u8 *pairs, Knock *slots);
extern u8 D_0023AB40[8];
s16 func_00346C50(const f32 *from, const f32 *to);
void AlphaHunter_StartStrongHurt(Thing *t);
void AlphaHunter_StartHurt(Thing *t);
void AlphaHunter_StartDown(Thing *t);
s32 AlphaHunter_IsInStrongHurt(Thing *t);
s32 AlphaHunter_IsDead(Thing *t);
s32 AlphaHunter_IsGettingUpLate(Thing *t);

/* Answers a hit on the alpha hunter: notes the attacker and the side the hit came from (turning round first when it
   was in motion 0x1C and high enough), plays the hit effect, applies the damage and starts a hurt, strong hurt, down or
   knockback by its action. On a kill it marks its enemy set dead. Returns 1.
   File 1 only. */
s32 AlphaHunter_TakeHit(Thing *t) {
    Thing *src;
    s32 resp;
    s16 ang;
    u8 sub;

    src = Enemy_FindAttacker(t);
    t->partner = src;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        if (src != NULL && (src->type == 0 || src->type == 1)) {
            src->grabAnswer = 6;
        }
    }
    if (src != NULL) {
        ang = func_00346C50(t->pos, src->pos);
        t->hitWhere = (u32)(ang - t->rot[1] + 0x4000) >> 15;
        if (FIELD(t, s16, 0x520) == 0x1C && !(FIELD(t, f32, 0x1E4) < 18.0f)) {
            t->rot[1] += (s16)0x8000;
            t->hitWhere ^= 1;
            flmatInit33(FIELD(FIELD(t, u8 *, 0x34), u8 *, 0x824) + 0x40);
        }
    } else {
        t->hitWhere = 0;
    }
    gHitEffects[t->hitKind](t, 0x16);
    if (t->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate((DrawObjFull *)src);
    }
    resp = (u8)Enemy_ApplyHitDamage(t, src, 1000);
    if (resp == 2) {
        resp = 0;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->act[0] == 2) {
        if (resp != 0) {
            AlphaHunter_StartStrongHurt(t);
        } else {
            AlphaHunter_StartHurt(t);
        }
    } else if (t->act[0] == 3) {
        if (AlphaHunter_IsInStrongHurt(t)) {
            Knockback_StartRandomPair(D_0023AB40, (Knock *)D_0023BEC0);
        } else if (resp != 0) {
            AlphaHunter_StartStrongHurt(t);
        } else {
            Knockback_StartRandomPair(D_0023AB40, (Knock *)D_0023BEC0);
        }
    } else if (t->act[0] == 4) {
        if (AlphaHunter_IsDead(t)) {
            if ((u8)resp == 1) {
                AlphaHunter_StartDown(t);
            } else {
                Knockback_StartRandomPair(D_0023AB40, (Knock *)D_0023BEC0);
            }
        } else if (AlphaHunter_IsGettingUpLate(t)) {
            if (resp != 0) {
                AlphaHunter_StartStrongHurt(t);
            } else if (t->hitStrength == 1 || t->hitStrength == 2) {
                AlphaHunter_StartHurt(t);
            } else {
                Knockback_StartRandomPair(D_0023AB40, (Knock *)D_0023BEC0);
            }
        } else if (resp != 0) {
            AlphaHunter_StartDown(t);
        } else if (t->hitStrength == 2) {
            AlphaHunter_StartDown(t);
        } else {
            Knockback_StartRandomPair(D_0023AB40, (Knock *)D_0023BEC0);
        }
    } else if (resp != 0) {
        AlphaHunter_StartStrongHurt(t);
    } else {
        AlphaHunter_StartHurt(t);
    }
    if ((u8)resp == 1) {
        if (D_0071A074[t->set * 0x60] == 1) {
            sub = 4;
        } else if (t->unkBA3 == 1) {
            sub = 2;
        } else {
            sub = 0;
        }
        refresh_actor_control_and_store_explicit_substate_candidate(t, sub);
        gEnemySetsDead[t->set * 0x60] = 1;
    }
    return 1;
}
#endif

#ifdef VERSION_F2
s32 func_005EFDC0(Thing *t);
void AlphaHunter_ApplyAimTurns(void *t);
#define AlphaHunter_TakeHitCheck func_005EFDC0
#else
#define AlphaHunter_TakeHitCheck AlphaHunter_TakeHit
#endif

/* Runs the alpha hunter for one frame: points D_0023BEC0 at its work block, remembers where it was, answers a hit,
   sets its collision sphere, runs its action (D_006DAE20), lets zones see it, moves it by its motion and tells the
   other players what changed. An active hunter whose enemy set is not in our room hides (action 5, step 1).
   Both games. */
void AlphaHunter_Update(Thing *t) {
    D_0023BEC0 = (HunterWork *)((u8 *)t + ENM_VER(0xCD8, 0xCF0));
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(HunterRot4 *)t->prevRot = *(HunterRot4 *)t->rot;
    t->moveFlags = 0;
    t->unkC82 = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
#ifdef VERSION_F2
    t->visible = 1;
#endif
    Thing_UpdateTargetRelation(t, t->target);
    Enemy_DecayKnockDown(t);
    if (t->hitPending != 0 && AlphaHunter_TakeHitCheck(t) != 0) {
        AlphaHunter_SetStepTimers(t);
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
    }
    t->unkC29 = t->posture;
    t->unkC70 = *D_006F4CD8[0]->pose0;
    *(ThingVec4 *)t->sphere = t->unkC70;
    *(ThingVec4 *)t->prevSphere = *(ThingVec4 *)t->sphere;
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201;
    } else {
        t->enemyFlags &= ~0x201;
    }
    AlphaHunter_CountDownCooldowns(t);
    D_006DAE20[t->act[0]](t);
    if (t->visible == 1) {
        Zone_Trigger(50.0f, t->pos, t, VER(1, 4));
    }
    if (t->unkC82 == 0) {
        Char_RotatedDisplacement(t);
    }
    enqueue_work_pointer_with_tags2_7(t);
    Enemy_RunKnockbacks(t, D_006DAE10, D_0023BEC0);
#ifdef VERSION_F2
    AlphaHunter_ApplyAimTurns(t);
#endif
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers);
    send_once_actor_event_from_four_scenario_tables_candidate(t, 0);
    if (t->act[0] != 0 && (t->act[0] != 5 || t->act[1] != 1) && gOptions.room != gEnemySets[t->set].room) {
        t->act[0] = 5;
        t->act[1] = 1;
        t->act[2] = 0;
        t->act[3] = 0;
    }
}

extern void *D_0023AB1C[];               /* its shadow */
extern void *D_0023AB20[];               /* where it can be hit */
extern u8 D_23BEB0[8];                  /* the down motion by side */
extern u8 D_23BEB8[8];                  /* the hidden motion by entrance */
extern u8 gEnemySetsDead[];
extern u8 D_0071A052[];               /* the room byte of gEnemySets[0] (rows of 0x60) */
void *memset(void *p, s32 c, u32 n);

/* Action 0 of the alpha hunter: sets it up when it appears (shadow, hit shape, collision sphere, aim cleared). Then
   it hides when its enemy set's room is not ours, lies down when the set says it is dead or down, hides behind its
   entrance (unkC2B) when it has one, and otherwise starts moving with fresh step timers and tells the others.
   File 1 only. */
#ifdef VERSION_F1
/* match: the room test reads the enemy set rows as bytes, as gEnemySetsDead does. */
void AlphaHunter_Init(Thing *t) {
    func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 1;
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    t->knockDown = 0;
    t->noFloor = 0;
    t->enemyFlags |= 0x201;
    t->node = 0xFF;
    t->nextNode = 0xFF;
    t->shadowDef = D_0023AB1C[0];
    t->hitShape = D_0023AB20[0];
    t->unkC70 = *D_006F4CD8[0]->pose0;
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->lookBone = 0x18;
    t->unk551 = 0xD;
    AlphaHunter_ClearAim(t);
    D_0023BEC0->pad0[0x10] = 0;
    D_0023BEC0->pad0[0x24] = 0;
    memset(t->prevAct, 0, 4);
    memset(t->unkC, 0, 8);
    if (gOptions.room != D_0071A052[t->set * 0x60]) {
        t->act[0] = 5;
        t->act[1] = 1;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0;
        t->partShown[1] = 0;
        t->unk_CA0 = -1;
        t->unk_CA1 = 0xFF;
        return;
    }
    if (gEnemySetsDead[t->set * 0x60] & 3) {
        AlphaHunter_ChangeMotion(t, D_23BEB0[t->unkB9E]);
        t->act[0] = 4;
        t->act[1] = t->unkB9E;
        t->act[2] = 3;
        t->act[3] = 0;
        t->hp = 0;
        t->partShown[1] = 0;
        t->unk_CA0 = -1;
        t->unk_CA1 = 0xFF;
        return;
    }
    if (t->unkC2B != 0) {
        AlphaHunter_ChangeMotion(t, D_23BEB8[t->unkC2B & 0xFF]);
        t->act[0] = 5;
        t->act[1] = t->unkC2B;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0;
        if (t->unkC2B != 2) {
            t->partShown[1] = 0;
            t->unk_CA0 = -1;
            t->unk_CA1 = 0xFF;
        }
        return;
    }
    AlphaHunter_ChangeMotion(t, 0);
    t->posture = 0;
    t->act[0] = 1;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    t->partShown[1] = 0;
    t->unk_CA0 = -1;
    t->unk_CA1 = 0xFF;
    AlphaHunter_SetStepTimers(t);
    t->tellOthers = 1;
}

/* Hops backward (action 1, step 7) at frame 18 with speed 20 opposite its facing direction and 32 upward, falls to the
   floor, plays landing motion 5, and chooses its next target action.
   File 1 only. */
void AlphaHunter_BackHop(Thing *t) {
    f32 floorY;
    u8 kind;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        AlphaHunter_ChangeMotion(t, 4);
        t->unk32 = 0xFF;
        break;
    case 1:
        t->unk32 = 0xFF;
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (!(t->layers[0].frame < 18.0f)) {
            t->act[2]++;
            t->unkCC = -(func_003400C0(t->rot[1]) * 20.0f);
            t->unkD0 = 32.0f;
            t->unkD4 = -(func_00340100(t->rot[1]) * 20.0f);
            t->unkBA5 = 1;
        }
        break;
    case 2:
        t->unkC70 = *D_006F4CD8[0]->pose;
        t->unk1AC = t->unkC70;
        t->unk1BC = t->unk1AC;
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        func_003404F0(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        if (t->unkD0 <= 0.0f) {
            t->act[2]++;
        }
        break;
    case 3:
        t->unkC70 = *D_006F4CD8[0]->pose;
        t->unk1AC = t->unkC70;
        t->unk1BC = t->unk1AC;
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        func_003404F0(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        if (!(floorY < t->pos[1])) {
            t->act[2]++;
            t->pos[1] = floorY;
            t->unkBA5 = 0;
            AlphaHunter_ChangeMotion(t, 5);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            AlphaHunter_ChooseNextAction(t);
        }
        break;
    }
}

/* Turns toward its target during motion 0x16, leaps forward at frame 18, lands once the jump arc and
   motion finish, plays recovery motion 0x17, and picks its next action.
   File 1 only. */
void AlphaHunter_TurnAndPounce(Thing *t) {
    f32 floorY;
    u8 kind;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        *(s16 *)t->unk10 = t->unkBD8 + t->rot[1];
        AlphaHunter_ChangeMotion(t, 0x16);
        t->unk32 = 0xFF;
        break;
    case 1:
        t->unk32 = 0xFF;
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        Thing_TurnBy(t, *(s16 *)t->unk10 - t->rot[1], 0x800);
        if (!(t->layers[0].frame < 18.0f)) {
            t->act[2]++;
            t->unkCC = func_003400C0(t->rot[1]) * 16.0f;
            t->unkD0 = 32.0f;
            t->unkD4 = func_00340100(t->rot[1]) * 16.0f;
            t->contactFlags &= ~1;
            t->unkBA5 = 1;
        }
        break;
    case 2:
        t->unkC70 = *D_006F4CD8[0]->pose;
        t->unk1AC = t->unkC70;
        t->unk1BC = t->unk1AC;
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        func_003404F0(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        if (t->unkD0 <= 0.0f) {
            t->act[2]++;
            *(s16 *)t->unk10 = 0;
        }
        break;
    case 3:
        t->unkC70 = *D_006F4CD8[0]->pose;
        t->unk1AC = t->unkC70;
        t->unk1BC = t->unk1AC;
        if (*(s16 *)t->unk10 == 0) {
            func_003404F0(t->pos, t->pos, &t->unkCC);
            t->unkD0 += D_00239E3C;
            floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
            if (!(floorY < t->pos[1])) {
                t->pos[1] = floorY;
                *(s16 *)t->unk10 = 1;
            }
        }
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0 && *(s16 *)t->unk10 != 0) {
            t->act[2]++;
            t->unkBA5 = 0;
            AlphaHunter_ChangeMotion(t, 0x17);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            AlphaHunter_ChooseNextAction(t);
        }
        break;
    }
}
#endif

/* How it starts its landing motion: File 2 does it with no blend. */
#define LAND_MOTION VER_LABEL(AlphaHunter_ChangeMotion, AlphaHunter_ChangeMotionNoBlend)

/* Waits for its enemy set to trigger and its start delay to expire, rises upward while playing
   motion 4, leaps forward along its facing direction, and lands with motion 5.
   File 2 also hides it while it waits out the delay, and lands with no blend.
   Both games. */
void AlphaHunter_RiseAndDropIn(Thing *t) {
    Vec3 step = D_006DAF18;
    f32 probe[3];
    f32 floorY;
    u8 kind;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (gEnemySets[t->set].unk2E != 0) {
            t->act[2]++;
            t->unkE = (s16)gEnemySets[t->set].unk41 * 60 / gFrameStep;
            t->unkC2B = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        break;
    case 1:
#ifdef VERSION_F2
        t->visible = 0;
#endif
        if (--t->unkE <= 0) {
            t->act[2]++;
            t->visible = 1;
            t->unkE = t->unkBAC[5] * 10;
            AlphaHunter_ChangeMotionNoBlend(t, 4);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        t->pos[1] += 16.0f;
        if (--t->unkE <= 0) {
            t->act[2]++;
            flvecRotY(&step, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
            *(Vec3 *)&t->unkCC = step;
            t->unkD0 = 16.0f;
            D_0023BEC0->startY = t->pos[1];
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        func_003404F0(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        probe[0] = 0.0f;
        probe[1] = -2000.0f;
        probe[2] = 0.0f;
        func_003404F0(probe, probe, t->pos);
        if (Coll_IsLineBlocked(t->pos, probe, 0xFF, 0x81) == 1) {
            floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
            if (!(floorY < t->pos[1])) {
                t->act[2]++;
                t->unkBA5 = 0;
                t->pos[1] = floorY;
                LAND_MOTION(t, 5);
            }
        } else if (!(D_0023BEC0->startY < t->pos[1])) {
            t->act[2]++;
            t->unkBA5 = 0;
            LAND_MOTION(t, 5);
        }
        break;
    case 4:
        t->unkBA5 = 0;
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            AlphaHunter_StartIdleOrRoam(t);
        }
        break;
    }
}
