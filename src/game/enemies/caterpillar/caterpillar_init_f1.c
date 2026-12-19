/* FILE 1 ONLY | game > enemies > caterpillar > caterpillar_init_f1.c */
/* The giant caterpillar (enemy type 10): its update each frame, and gliding to the pose another machine sent. */

#include "common.h"
#include "thing.h"
#include "item.h"
#include "caterpillar_init_f1.h"

extern Thing *D_0023BE64;               /* its target */

void Caterpillar_SetMotion(Thing *t, f32 start, f32 blend, s32 motion, s32 unused);
void *memset(void *p, int c, int n);

/* Action 0. Initializes the caterpillar's target, world matrix, waiting or active posture, collision spheres, and
   animation track state, or hides it in action 4 when spawned dead.
   File 1 only. */
void Caterpillar_Init(Thing *t) {
    u8 kind;

    if (t->hp <= 0) {
        t->act[0] = 4;
        t->act[1] = 0;
        t->act[2] = 0x63;
        t->act[3] = 0;
        t->visible = 0;
        t->noHitTimer = 0xFF;
        t->hitShape = D_0023A840[1];
        return;
    }
    if (t->act[1] != 0) {
        if (gEnemySets[t->set].released != 0) {
            Caterpillar_ChooseMoveStep(t);
        }
        return;
    }
    memset(t->prevAct, 0, 4);
    memset(&t->timer0, 0, 8);
    t->target = D_0023BE64 = (Thing *)&gPlayers[Enemy_FindFirstPlayerInPlay(t)];
    func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    switch (gEnemySets[t->set].hiddenStep) {
    case 0:
        t->act[1] = 1;
        Caterpillar_SetMotion(t, 0.0f, 0.0f, 0, 0);
        break;
    default:
        t->act[0] = 6;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->noFloor = 1;
        t->timer0 = (60 / gFrameStep) * gEnemySets[t->set].startDelay;
        t->floorY = Coll_GetFloorHeight(t->pos, &kind, 1);
        Caterpillar_SetMotion(t, 0.0f, 0.0f, 0xE, 0);
        break;
    }
    t->visible = 1;
    t->castsShadow = 1;
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->unkC82 = 0;
    t->unkCE6 = 0;
    t->enemyFlags = 0;
    t->enemyFlags |= 0x201;
    t->nextNode = 0;
    t->node = 0;
    t->targetIndex = 0;
    t->maxHp = t->hp;
    for (D_0023BE70 = 0; D_0023BE70 < ((u8 *)t->anims)[1]; D_0023BE70++) {
        t->motionTracks[D_0023BE70].unk1B = 0;
    }
    t->shadowDef = NULL;
    t->hitShape = D_0023A840[0];
    *(Vec4f *)&t->unkC70 = **D_006F4CA8[0];
    *(Vec4f *)t->sphere = *(Vec4f *)&t->unkC70;
    *(Vec4f *)t->prevSphere = *(Vec4f *)t->sphere;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->unk551 = 0;
    t->lookBone = 0;
}
