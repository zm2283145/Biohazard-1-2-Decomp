// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > gamma hunter > gamma_hunter_update_f2.c */
#define UPSTREAM_F2_PORT 1
/* The update of File 2's gamma hunter. */

#include "common.h"
#include "gamma_hunter_update_f2.h"

u8 D_007184D8[12] __attribute__((aligned(8))) = {
    0xA0, 0x0F, 0xD0, 7, 6, 0, 0x60, 0xF0, 0x30, 0xF8, 6, 0,
};

void GammaHunter_Attack();
void GammaHunter_Down();
void GammaHunter_Hurt();
void GammaHunter_Move();
void func_0057E910();

void (*D_00718440[5])() = {
    func_0057E910, GammaHunter_Move, GammaHunter_Attack, GammaHunter_Hurt, GammaHunter_Down,
};

/* Updates a gamma hunter for one frame: its target's distance and angle, hits, the water it is in, the step of its
   action, movement, knockbacks and the message of the frame.
   Runs as entry 18 of the table that Placement_CreateRoomEnemies reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void GammaHunter_UpdateF2(ActorF2 *o) {
    ActorF2 *who;
    u8 r;

    o->unkD18 = o->prevPos[1];
    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    *(ShortVec4 *)o->prevRot = *(ShortVec4 *)o->rot;
    o->moveFlags = 0x10;
    o->noFloor = 0;
    o->unkC9E = 0;
    o->noHitTimer = 0;
    o->unkC54 = 0;
    o->enemyFlags &= ~0x2100;
    who = o->target;
    if (who != NULL) {
        o->targetDist = Enemy_MeasureTargetDistance(o, who);
        o->targetAngle = Thing_GetTargetAngle(o, who);
    }
    Enemy_DecayKnockDown(o);
    if (o->timer0 > 0) {
        o->timer0--;
    }
    if ((u8)o->hitPending != 0) {
        r = GammaHunter_TakeHitF2(o);
        if (r != 0) {
            if (r == 1) {
                GammaHunter_SetStepTimers(o);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 2);
        }
    }
    if (o->hp <= 0) {
        o->enemyFlags |= 0x201;
    } else {
        o->enemyFlags &= ~0x201;
    }
    GammaHunter_UpdateWaterFloor(o);
    D_00718440[o->act[0]](o);
    if (o->unkC9E == 0) {
        GammaHunter_ApplyRootMotion(o);
    } else {
        memset(o->velocity, 0, 0xC);
    }
    enqueue_work_pointer_with_tags2_7(o);
    Enemy_RunKnockbacks(o, D_007184D8, &o->unkCF0);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(o, (s8)o->unkC54);
}
