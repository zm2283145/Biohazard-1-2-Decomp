// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > giant spider > giant_spider_update_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* File 2's giant spider, every frame. */

#include "common.h"
#include "giant_spider_update_f2.h"
#include "enums/act_giant_spider.h"

extern unsigned char func_006ACEC0[];
void GiantSpider_Attack();
void GiantSpider_Down();
void GiantSpider_Hurt();
void GiantSpider_Move();

/* Actions. */
void (*D_0073E030[5])(ActorF2 *o) = {
    (void (*)(ActorF2 *o))func_006ACEC0, (void (*)(ActorF2 *o))GiantSpider_Move,
    (void (*)(ActorF2 *o))GiantSpider_Attack, (void (*)(ActorF2 *o))GiantSpider_Hurt,
    (void (*)(ActorF2 *o))GiantSpider_Down,
};

u8 D_0073E0B8[12] __attribute__((aligned(8))) = {
    0xD0, 7, 0xE8, 3, 6, 0, 0x30, 0xF8, 0x18, 0xFC, 6, 0,
};

/* Runs it for a frame: its target, a hit, its action, how it moves and changes to another surface, and what it tells

extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0x4]; Row4 *v[1]; } f_D_0073E254;
} D_0073E250;
#undef D_0073E254
#define D_0073E254 (D_0073E250.f_D_0073E254.v)
   the others.
   File 2 only. */
void GiantSpider_UpdateF2(ActorF2 *o) {
    SpiderSurface *l = (SpiderSurface *)o;
    ActorF2 *who;
    u8 result;

    l->floor = o->floorY;
    if (o->unkBFC == 0 && o->act[0] != 0) {
        l->ceiling = D_0047092C[0];
        if (l->surface == 2) {
            o->pos[1] = l->ceiling;
        }
    }
    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    *(ShortVec4 *)o->prevRot = *(ShortVec4 *)o->rot;
    o->moveFlags = 0x10;
    o->noFloor = 0;
    o->skipRootMotion = 0;
    o->noHitTimer = 0;
    o->tellOthers = 0;
    who = o->target;
    if (who != NULL) {
        o->targetDist = Enemy_MeasureTargetDistance(o, who);
        o->targetAngle = GiantSpider_GetYawToPoint(o, who->pos) - o->rot[1];
    }
    Enemy_DecayKnockDown(o);
    if (o->timer3 > 0) {
        o->timer3--;
    }
    if ((u8)o->hitPending != 0) {
        result = GiantSpider_TakeHit(o);
        if (result != 0) {
            if (result == 1) {
                GiantSpider_SetStepTimers(o);
            }
            Enemy_SendChangedMessage(o, 2);
        }
    }
    if (o->hp <= 0) {
        o->enemyFlags |= 0x201;
    } else {
        o->enemyFlags &= ~0x201;
    }
    o->unkC46 = l->surface;
    D_0073E030[o->act[0]](o);
    if (o->skipRootMotion == 0) {
        GiantSpider_ApplyMotionMovement(o);
    } else {
        memset(o->velocity, 0, 12);
    }
    if (l->surface == 1) {
        o->moveFlags |= 4;
    }
    if (o->unk4 == 0) {
        if (l->surface == 0) {
            *(Row4 *)o->sphere = *D_0073E250[0];
        } else {
            *(Row4 *)o->sphere = *D_0073E254[0];
        }
    }
    Spider_TiltToFloor(o);
    Enemy_AddToHittableList(o);
    Enemy_RunKnockbacks(o, D_0073E0B8, &o->unkCF0);
    if (l->surface != 0) {
        o->noFloor = 1;
    }
    if (o->act[0] == GIANT_SPIDER_ACT_MOVE && (o->act[1] == 1 || o->act[1] == 4) && o->act[2] != 0) {
        switch (l->surface) {
        case 0:
            GiantSpider_TurnOntoWall(o);
            break;
        case 1:
            GiantSpider_FollowSurfaceEdge(o);
            break;
        case 2:
            GiantSpider_TurnOntoWall(o);
            break;
        }
    }
    if (l->surface == 2 && o->pos[1] > l->ceiling) {
        o->pos[1] = l->ceiling;
    }
    if (o->act[1] != 7) {
        if (l->surface == 1) {
            if (o->pos[1] < 100.0f + l->floor) {
                o->pos[1] = 100.0f + l->floor;
            } else if (o->pos[1] > l->ceiling - 100.0f) {
                o->pos[1] = l->ceiling - 100.0f;
            }
        }
        GiantSpider_ApplyMovement(o);
    }
    Enemy_SendChangedMessage(o, (s8)o->tellOthers);
}
