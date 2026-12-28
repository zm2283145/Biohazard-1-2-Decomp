// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > giant spider > giant_spider_start_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's giant spider: how it starts. */

#include "common.h"
#include "enums/act_giant_spider.h"
#include "giant_spider_start_f2.h"

u32 D_0073E220[4] = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x42F00000U,
};

u32 D_0073E230[4] = {
    0x00000000U, 0x42F00000U, 0x00000000U, 0x42F00000U,
};

u32 D_0073E240[4] = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x428C0000U,
};

FourFloats *D_0073E250[4] = {
    (FourFloats *)D_0073E220, (FourFloats *)D_0073E230, (FourFloats *)D_0073E240, NULL,
};

/* Sets up a giant spider: its shapes, the wall it is on, and its first step, or its death when its set was dead.
   Runs as entry 0 of the table that func_006ACB10 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void GiantSpider_StartF2(ActorF2 *o) {
    WallSpider *s = (WallSpider *)o;
    u8 kind;

    func_00340310(o->rot[0], o->rot[1], o->rot[2], (Mat44 *)o->mtx);
    o->visible = 1;
    o->castsShadow = 1;
    o->moveScale = 1.0f;
    o->unkC9C = 0;
    o->motion = -1;
    if (o->unk4 != 0) {
        *(FourFloats *)o->unkC8C = *D_0073E258[0];
        o->unkBBB = 0;
        if (gOptionsScenario[0] == 30 && gOptionsRoom[0] == 14) {
            o->unkC8C[3] = D_002492F0;
        } else if (gOptionsScenario[0] == 6 && gOptionsRoom[0] == 0x30) {
            o->unkC8C[3] = D_002492F4;
        }
    } else {
        *(FourFloats *)o->unkC8C = *D_0073E250[0];
        o->enemyFlags |= 0xC4;
    }
    o->shadowDef = D_0024A088[0];
    o->hitShape = D_0024A08C[0];
    *(FourFloats *)o->sphere = *(FourFloats *)o->unkC8C;
    *(FourFloats *)o->prevSphere = *(FourFloats *)o->sphere;
    o->enemyFlags |= 0x201;
    o->collMask = 0x20FFFF;
    o->collMask2 = 0;
    o->unk54D = 3;
    o->lookBone = 3;
    o->unkD00 = 0;
    o->unkD14 = 0;
    if (o->unkBBB != 0) {
        if (Spider_TraceNearestWall(o, &o->unkD18, s->v)) {
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(s->q, &o->unkD18, o->unkBBB);
            if (o->unkBBB == 1) {
                func_003404F0(o->pos, s->v, &o->unkD18);
            }
        } else {
            o->unkBBB = 0;
        }
    } else {
        o->unkD18 = 0.0f;
        o->unkD1C = 1.0f;
        o->unkD20[0] = 0.0f;
    }
    memset(&o->unkBFC, 0, 4);
    memset(&o->timer0, 0, 8);
    s->floorAt = Coll_GetFloorHeight(o->pos, &kind, 0xFF);
    if (o->hp <= 0 || gEnemySetTimer[o->set] != 0xFF || gEnemySetsDead[o->set].v == 1) {
        D_00760650[o->set].v = 0;
        o->unkBBB = 0;
        o->act[0] = GIANT_SPIDER_ACT_DOWN;
        o->act[1] = o->deathStep;
        o->act[2] = 5;
        o->act[3] = 0;
        o->hp = 0;
        if (o->act[1] != 2 && o->act[1] != 5) {
            o->act[1] = 5;
        }
    } else {
        o->act[0] = GIANT_SPIDER_ACT_MOVE;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        GiantSpider_SetStepTimers(o);
    }
    o->unkC54 = 7;
    GiantSpider_SetRestingMotion(o);
}
