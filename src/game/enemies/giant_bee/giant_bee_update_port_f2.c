/* FILE 2 ONLY | game > enemies > giant bee > giant_bee_update_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* Runs one frame of the giant bee: updates target tracking, answers pending hits, dispatches the current action,
   clamps wall and ceiling height limits, commits its matrix, and sends any changed action online. */

#include "giant_bee_update_decls.h"

void Enemy_PlayLoopingMotion();
void GiantBee_Attack();
void GiantBee_Down();
void GiantBee_Hidden();
void GiantBee_Hurt();
void GiantBee_Move();
void GiantBee_Respawned();

KnockDef D_006FC1D8[2] __attribute__((aligned(8))) = {
    { 6000, 3750, 6 },
    { -6000, -3750, 6 },
};

Vec3 D_006FC1F8 __attribute__((aligned(8))) = { 0.0f, 0.0f, 20.0f };

/* Actions. */
void (*gGiantBeeActionsF2[11])(Enemy *t) = {
    (void (*)(Enemy *t))GiantBee_Init, (void (*)(Enemy *t))GiantBee_Move, (void (*)(Enemy *t))GiantBee_Attack,
    (void (*)(Enemy *t))GiantBee_Hurt, (void (*)(Enemy *t))GiantBee_Down, (void (*)(Enemy *t))GiantBee_Hidden,
    (void (*)(Enemy *t))Enemy_PlayLoopingMotion, (void (*)(Enemy *t))Enemy_PlayLoopingMotion,
    (void (*)(Enemy *t))Enemy_PlayLoopingMotion, (void (*)(Enemy *t))Enemy_PlayLoopingMotion,
    (void (*)(Enemy *t))GiantBee_Respawned,
};

/* Runs one frame of the giant bee. In order: it saves where it was, clears last frame's settings, keeps up with its
   target, answers a hit, runs its action (the table gGiantBeeActions), moves by its animation, runs its knockbacks,
   follows walls while it walks about, keeps its height between floor and ceiling, settles its move and tells the
   other players what changed.

   When the game runs it: every frame, for each giant bee in the room. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese.
   File 2 only. */
void GiantBee_Update(Thing *t) {
    BeeTail *bee = (BeeTail *)t;
    f32 y;

    /* Start of the frame: where it was, and the settings each step sets again. Move flag 0x10 is not known yet. */
    bee->lowerHeight = t->floorY;
#ifdef VERSION_F2
    if (gOptionsScenario[0] == 0) {
        bee->upperHeight = 400.0f;
    } else if (gOptionsScenario[0] == 0x29 && gOptionsRoom[0] == 0x46) {
        bee->upperHeight = 400.0f;
    } else if (gOptionsScenario[0] == 0x29 && gOptionsRoom[0] == 0x3F) {
        bee->upperHeight = 600.0f;
    } else {
        bee->upperHeight = D_0047092C[0];
    }
#endif
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(BeeRot4 *)t->prevRot = *(BeeRot4 *)t->rot;
    t->moveFlags = 0x10;
    t->noFloor = 0;
    t->skipRootMotion = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
#ifdef VERSION_F2
    t->visible = 1;
#endif
    /* Its target's direction and distance, and a hit waiting for it (then online message 2: it was hit). */
    Thing_UpdateTargetRelation(t, t->target);
    Enemy_DecayKnockDown(t);
    if (t->hitPending != 0 && GiantBee_TakeHit(t) != 0) {
        GiantBee_SetStepTimers(t);
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
    }
    /* Remember where it holds on; reset its turn; dead bees are skipped by everyone's aim. */
    t->unkC29 = t->posture; /* last frame's posture (unkC29) */
    t->postureQuat = *D_006F4C98[0]->src;
    t->quat = t->postureQuat;
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    } else {
        t->enemyFlags &= ~0x201;
    }
    t->enemyFlags &= ~0x108; /* clear flags 0x100 and 8 (not known yet); the hidden steps set them again */
    VER_LABEL(gGiantBeeActions, gGiantBeeActionsF2)[t->act[0]](t); /* run its action */
    /* Move by its animation, unless the step said not to this frame. */
    if (t->skipRootMotion == 0) {
        GiantBee_MoveByMotion(t);
    } else {
        memset(t->vel, 0, 0xC);
    }
    /* Can be hit; run its knockbacks; off the floor it is never put on the floor. */
    enqueue_work_pointer_with_tags2_7(t);
    Enemy_RunKnockbacks(t, D_006FC1D8, bee->knocks); /* D_006FC1D8: its knockback shapes */
    if (t->posture != 0) {
        t->noFloor = 1; /* it is not put on the floor */
    }
    /* Walking about (action 1, step 1): turn onto a wall it meets, or follow the wall it is on round corners. */
    if (t->act[0] == GIANT_BEE_ACT_MOVE && t->act[1] == 1 && t->act[2] != 0) {
        switch (t->posture) {
        case 0:
            GiantBee_TurnOntoWall(t);
            break;
        case 1:
            GiantBee_FollowSurfaceEdge(t);
            break;
        case 2:
            GiantBee_TurnOntoWall(t);
            break;
        }
    }
    /* Not above the ceiling; on a wall, 50 units clear of floor and ceiling (not while it lands on or moves onto a
       wall, action 1, steps 6 and 7). */
    if (t->posture == 2 && t->pos[1] > bee->upperHeight) {
        t->pos[1] = bee->upperHeight;
    }
    if (!(t->act[0] == GIANT_BEE_ACT_MOVE && (t->act[1] == 7 || t->act[1] == 6))) {
        if (t->posture == 1) {
            y = bee->lowerHeight + 50.0f;
            if (t->pos[1] < y) {
                t->pos[1] = y;
            } else if (t->pos[1] > (y = bee->upperHeight - 50.0f)) {
                t->pos[1] = y;
            }
        }
        GiantBee_CommitMovement(t);
    }
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers); /* online: the message its steps asked for, if any */
}
