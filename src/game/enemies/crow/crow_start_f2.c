// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > crow > crow_start_f2.c */
#define UPSTREAM_F2_PORT 1
/* How File 2's crows start, and how they fall. */

#include "common.h"
#include "enums/floor_kind.h"
#include "crow_start_f2.h"

char D_0071A070[16] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 72, 66,
};

u32 D_0071A080[4] = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x428C0000U,
};

u32 D_0071A090[4] = {
    (u32)D_0071A070, (u32)D_0071A080, (u32)D_0071A070, (u32)D_0071A070,
};

/* Sets up a crow: its shapes and its first step: sitting, in the air, or dead when its set was.
   Runs as entry 0 of the table that Crow_UpdateF2 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Crow_StartF2(ActorF2 *o) {
    CrowStart *c = (CrowStart *)o;
    u8 kind;

    func_00340310(o->rot[0], o->rot[1], o->rot[2], (Mat44 *)o->mtx);
    o->visible = 1;
    o->moveScale = 1.0f;
    o->unkC9C = 0;
    o->motion = -1;
    o->noFloor = 1;
    o->enemyFlags |= 0x201;
    o->shadowDef = 0;
    o->hitShape = D_00249C6C[0];
    *(FourFloats *)o->unkC8C = **D_00735054[0];
    *(FourFloats *)o->sphere = *(FourFloats *)o->unkC8C;
    *(FourFloats *)o->prevSphere = *(FourFloats *)o->sphere;
    o->enemyFlags |= 4;
    o->collMask = 0x20FFFF;
    o->collMask2 = 0;
    o->unkD00 = 0;
    o->unkD14 = 0;
    memset(&o->unkBFC, 0, 4);
    memset(&o->timer0, 0, 8);
    c->waits = 0;
    o->lookBone = 10;
    o->unk54D = 2;
    o->timer3 = 0;
    Char_FindFloor(o, o->pos, 0xFF);
    if (o->floorKind == 1) {
        o->floorY = Coll_GetFloorHeight(o->pos, &kind, 1);
    }
    c->floorAt = o->floorY;
    if (gEnemySetsDead[o->set].v & 3) {
        Crow_SetMotion((Thing *)o, 0x15, 0.0f);
        o->act[0] = 4;
        o->act[1] = o->deathStep;
        o->act[2] = 5;
        o->act[3] = 0;
        o->hp = 0;
        if (o->floorKind != FLOOR_KIND_NONE) {
            o->pos[1] = o->floorY;
        } else {
            o->pos[1] = -4000.0f;
        }
    } else {
        c->home = *(Vec3 *)o->pos;
        if (o->unkC48 == 0) {
            if (o->floorKind != FLOOR_KIND_NONE) {
                if (!(o->pos[1] < 1.0f + o->floorY)) {
                    o->noFloor = 1;
                } else {
                    o->noFloor = 0;
                }
            } else {
                o->noFloor = 1;
            }
            if (o->noFloor != 0) {
                Crow_SetMotion((Thing *)o, 7, 20.0f);
                activate_actor_animation_track_banks(o);
                o->act[0] = 1;
                o->act[1] = 8;
                o->act[2] = 0;
                o->act[3] = 0;
            } else {
                Crow_SetMotion((Thing *)o, 0, 0.0f);
                activate_actor_animation_track_banks(o);
                o->act[0] = 1;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
            }
        } else {
            o->act[0] = 5;
            o->act[1] = o->unkC48;
            o->act[2] = 0;
            o->act[3] = 0;
            Crow_SetMotion((Thing *)o, 0, 0.0f);
            c->waits = 0;
            return;
        }
    }
    Crow_StartStepTimersF2(o);
    o->unkC54 = 1;
}

/* As Crow_StartF2, for the second kind of crow.
   Runs as entry 0 of the table that Enemy49_Update reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Crow_StartCopyF2(ActorF2 *o) {
    CrowStart *c = (CrowStart *)o;
    u8 kind;

    func_00340310(o->rot[0], o->rot[1], o->rot[2], (Mat44 *)o->mtx);
    o->visible = 1;
    o->moveScale = 1.0f;
    o->unkC9C = 0;
    o->motion = -1;
    o->noFloor = 1;
    o->enemyFlags |= 0x201;
    o->shadowDef = 0;
    o->hitShape = D_0024A3F8[0];
    *(FourFloats *)o->unkC8C = **D_00735104[0];
    *(FourFloats *)o->sphere = *(FourFloats *)o->unkC8C;
    *(FourFloats *)o->prevSphere = *(FourFloats *)o->sphere;
    o->enemyFlags |= 4;
    o->collMask = 0x20FFFF;
    o->collMask2 = 0;
    o->unkD00 = 0;
    o->unkD14 = 0;
    memset(&o->unkBFC, 0, 4);
    memset(&o->timer0, 0, 8);
    c->waits = 1;
    o->lookBone = 10;
    o->unk54D = 2;
    o->timer3 = 0;
    Char_FindFloor(o, o->pos, 0xFF);
    if (o->floorKind == 1) {
        o->floorY = Coll_GetFloorHeight(o->pos, &kind, 1);
    }
    c->floorAt = o->floorY;
    if (gEnemySetsDead[o->set].v & 3) {
        Enemy_SetMotion((Thing *)o, 0x15, 0.0f);
        o->act[0] = 4;
        o->act[1] = o->deathStep;
        o->act[2] = 5;
        o->act[3] = 0;
        o->hp = 0;
        if (o->floorKind != FLOOR_KIND_NONE) {
            o->pos[1] = o->floorY;
        } else {
            o->pos[1] = -4000.0f;
        }
    } else {
        c->home = *(Vec3 *)o->pos;
        if (o->unkC48 == 0) {
            if (o->floorKind != FLOOR_KIND_NONE) {
                if (!(o->pos[1] < 1.0f + o->floorY)) {
                    o->noFloor = 1;
                } else {
                    o->noFloor = 0;
                }
            } else {
                o->noFloor = 1;
            }
            if (o->noFloor != 0) {
                Enemy_SetMotion((Thing *)o, 7, 20.0f);
                activate_actor_animation_track_banks(o);
                o->act[0] = 1;
                o->act[1] = 8;
                o->act[2] = 0;
                o->act[3] = 0;
            } else {
                Enemy_SetMotion((Thing *)o, 0, 0.0f);
                activate_actor_animation_track_banks(o);
                o->act[0] = 1;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
            }
        } else {
            o->act[0] = 5;
            o->act[1] = o->unkC48;
            o->act[2] = 0;
            o->act[3] = 0;
            Enemy_SetMotion((Thing *)o, 0, 0.0f);
            c->waits = 0;
            return;
        }
    }
    Enemy_InitStepTimer(o);
    o->unkC54 = 1;
}
