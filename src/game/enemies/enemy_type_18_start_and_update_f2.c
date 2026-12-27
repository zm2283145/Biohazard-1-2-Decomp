// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_18_start_and_update_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy type 18: how it starts, and what it does every frame. */

#include "common.h"
#include "enums/scenario.h"
#include "enemy_type_18_start_and_update_f2.h"

void Enemy_RunAction();
void func_006544C0();
void func_00654900();
void func_00656420();
void func_00656FE0();
void func_00657680();

void (*D_00720110[8])() = {
    func_006544C0, func_00654900, func_00656420, func_00656FE0, func_00657680, Enemy_RunAction, NULL, NULL,
};

/* Whether event flag n is set.
   File 2 only. */
static inline s32 EvFlag_IsSet(s32 n) {
    u32 word = D_0048AC10.flagBanks[6][n >> 5];

    return word & (1 << (n & 0x1F));
}

/* Sets it up: its motions, health and first action, by its set and the scenario.
   Runs as entry 0 of the table that Enemy18_Update reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy18_Init(ActorF2 *o) {
    func_00340310(o->rot[0], o->rot[1], o->rot[2], (Mat44 *)o->mtx);
    o->visible = 1;
    o->castsShadow = 1;
    o->moveScale = 1.0f;
    o->unkC9C = 0;
    o->motion = -1;
    if ((gOptions.scenario == SCENARIO_UNDERBELLY && gOptions.room == 0x20) ||
        (gOptions.scenario >= SCENARIO_SHOWDOWN_1 && gOptions.scenario < 0x18)) {
        o->unkC55 = 1;
    } else {
        o->unkC55 = 0;
    }
    if (o->kind == 0x40) {
        o->unk5 = 2;
    } else {
        o->unk5 = o->def;
    }
    if (o->unk5 != 2 && o->unk4 == 0) {
        if (o->unkBBB >= o->unkBC4 + 1) {
            Enemy_ChangeShape(o, 1);
        } else {
            Enemy_ChangeShape(o, 0);
        }
    }
    switch (o->unk5) {
    case 2:
        o->unkD26 = 0;
        o->unkD28 = 180 / gFrameStep;
        o->unkBBB = Boss_NearestMarkerLine(o, o->unkD54);
        o->weight = 100;
        o->unkCE4 = o->unkCE5 = o->unkCE6 = 0xFF;
        break;
    case 1:
        o->unkCE4 = 0xFF;
        o->unkCE5 = o->unkCE6 = 0xC0;
        break;
    case 0:
        o->unkCE4 = o->unkCE5 = o->unkCE6 = 0xFF;
        break;
    default:
        return;
    }
    o->shadowDef = D_00720940[o->unk5];
    o->hitShape = D_007209F0[o->unk5];
    *(BodySphere *)o->unkC8C = *D_00720A40[o->unk5];
    *(BodySphere *)o->sphere = *(BodySphere *)o->unkC8C;
    *(BodySphere *)o->prevSphere = *(BodySphere *)o->sphere;
    o->chaseRange = D_00720210[o->unk5].crit;
    o->unkBD8 = D_00720210[o->unk5].walk;
    o->enemyFlags |= 0x201;
    o->collMask = 0x20FFFF;
    o->collMask2 = 0;
    o->unk54D = 16;
    o->lookBone = 16;
    o->unkD00 = 0;
    o->unkD14 = 0;
    memset(&o->unkBFC, 0, 4);
    memset(&o->timer0, 0, 8);
    o->unkBC5 = 0;
    o->unkBF6 = o->unkBF8 = 0x16C;
    ((f32 *)&o->unkD2C)[0] = 0;
    ((f32 *)&o->unkD2C)[1] = 1.0f;
    ((f32 *)&o->unkD2C)[2] = 0;
    if (o->unkC48 != 0) {
        o->act[0] = 5;
        o->act[1] = o->unkC48 - 1;
        o->act[2] = 0;
        o->act[3] = 0;
        if (o->act[1] > 4) {
            o->act[1] = 0;
        }
        o->visible = 0;
        Enemy18_SetStepTimer(o);
    } else if (gEnemySetsDead[o->set].v & 1) {
        if (o->unk5 == 2) {
            o->act[0] = 4;
            o->act[1] = 4;
            o->act[2] = 5;
            o->act[3] = 0;
            if (!EvFlag_IsSet(0x2F)) {
                EvFlag_PutAsOurs(0x2F, 1);
            }
        } else {
            o->act[0] = 5;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            o->visible = 0;
            Enemy_ChangeShape(o, 0);
            o->unkBBB = 0;
            Enemy18_SetStepTimer(o);
        }
    } else {
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        if (o->hp <= 0) {
            o->hp = o->maxHp;
        }
        Enemy18_SetStepTimer(o);
    }
    o->unkC54 = 1;
    Actor_RestartMotion(o);
}

/* Runs it for a frame: its target, a hit, its action, how it moves and lies on the floor, and what it tells the others.
   Runs as entries 14 and 45 of the table that Placement_CreateRoomEnemies reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy18_Update(ActorF2 *o) {
    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    *(ShortVec4 *)o->prevRot = *(ShortVec4 *)o->rot;
    o->moveFlags = 0x10;
    o->noFloor = 0;
    o->unkC9E = 0;
    o->noHitTimer = 0;
    o->unkC54 = 0;
    o->enemyFlags &= ~0x104;
    Thing_UpdateTargetRelation(o, o->target);
    if ((u8)o->hitPending != 0) {
        u8 hit = Enemy_OnHit(o);

        if (hit != 0) {
            if (hit == 1) {
                Enemy18_SetStepTimer(o);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 2);
        }
    }
    if (o->hp <= 0) {
        o->enemyFlags |= 0x201;
    } else {
        o->enemyFlags &= ~0x201;
    }
    o->unkC46 = o->unkBBB;
    if (o->act[0] != 0 && gGame.playerNo == get_first_room_owner(o->room) && o->unk5 == 2) {
        if (o->unkD26 > 0) {
            o->unkD26--;
        }
        if (o->unkD28 > 0) {
            o->unkD28--;
        }
    }
    if (o->unk5 == 0 && o->unk4 == 1) {
        o->unkBBB = 0;
        o->unkCE4 = o->unkCE5 = o->unkCE6 = 0xFF;
    }
    D_00720110[o->act[0]](o);
    if (o->unkC9E == 0) {
        Enemy18_MoveByMotion(o);
    } else {
        memset(o->velocity, 0, 12);
    }
    if (o->unk5 == 1) {
        if (gOptions.scenario == SCENARIO_UNDERBELLY) {
            if (o->noFloor) {
                *(BodySphere *)o->unkC8C = *D_00720A4C[0];
            } else {
                *(BodySphere *)o->unkC8C = *D_00720A44[0];
            }
            if (gOptions.room == 0x1D && o->noFloor) {
                o->unkC8C[3] = 50.0f;
            }
        }
        *(BodySphere *)o->sphere = *(BodySphere *)o->unkC8C;
        *(BodySphere *)o->prevSphere = *(BodySphere *)o->sphere;
    }
    Enemy18_TiltToFloor(o);
    f2_func_0065B4E0(o);
    enqueue_work_pointer_with_tags2_7(o);
    Enemy_RunKnockbacks(o, D_007201E8, &o->unkCF0);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(o, (s8)o->unkC54);
}
