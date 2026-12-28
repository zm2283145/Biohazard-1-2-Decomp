// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_41_update_and_start_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy type 41: how both kinds start, and the update of the second. */

#include "common.h"
#include "enums/scenario.h"
#include "enemy_type_41_update_and_start_f2.h"

f32 D_007501C0[4] = {
    1.0f,
    1.25f,
    1.5f,
    2.0f,
};

void func_00703ED0();
void func_007043D0();
void func_007046A0();
void func_007046C0();
void func_00704EA0();
void func_00705060();
void func_00705610();
void func_00705F50();
void func_00707A70();
void func_00707EC0();
void func_00708010();
void func_00708DA0();

void (*D_00750110[12])(ActorF2 *) = {
    (void (*)(ActorF2 *))func_00703ED0, (void (*)(ActorF2 *))func_007046C0, (void (*)(ActorF2 *))func_00705060,
    (void (*)(ActorF2 *))func_00707EC0, (void (*)(ActorF2 *))func_00708010, (void (*)(ActorF2 *))func_00704EA0,
    (void (*)(ActorF2 *))func_00705610, (void (*)(ActorF2 *))func_00705F50, (void (*)(ActorF2 *))func_00707A70,
    (void (*)(ActorF2 *))func_007046A0, (void (*)(ActorF2 *))func_00708DA0, (void (*)(ActorF2 *))func_007043D0,
};

/* Whether this is one of the last three scenarios.
   File 2 only. */
static inline s32 last_scenarios(void) {
    return gOptions.scenario >= SCENARIO_SHOWDOWN_1 && gOptions.scenario <= SCENARIO_SHOWDOWN_3;
}

/* Updates the second kind once a frame: its target and how far it is, a hit, its action, then how it moves and turns
   its head. It dies when a flag of the scenario says so.
   Runs as entry 26 of the table that Placement_CreateRoomEnemies reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy41_UpdateB(ActorF2 *o) {
    Enemy41Counters *w = (Enemy41Counters *)o;

    if (o->def == 1 || o->def == 3) {
        Enemy41_Update(o);
        return;
    }
    if (o->room != D_0071A052[o->set].v) {
        o->act[0] = 9;
    }
    if (o->pos[0] == o->prevPos[0] && o->pos[2] == o->prevPos[2]) {
        D_0024B2D4 = 0;
    } else {
        D_0024B2D4 = 1;
    }
    o->visible = 1;
    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    *(ShortVec4 *)o->prevRot = *(ShortVec4 *)o->rot;
    o->moveFlags = 0x10;
    o->unkC54 = 0;
    o->unkC55 = 1;
    o->unkC56++;
    o->enemyFlags &= ~0x201;
    o->noHitTimer = 0;
    o->noFloor = 0;
    D_0024B2D8 = 0;
    o->unkC9E = 0;
    o->unkC4A = 1;
    o->rootMove[0] = o->rootMove[1] = o->rootMove[2] = 0.0f;
    if (o->act[0] != 4 && !last_scenarios() && (gEventFlags[2] & 0x200000) && !(gEventFlags[18] & 0x200000)) {
        o->hitPending = 1;
        o->damage = o->hp + 1;
    }
    if ((D_0024B2EC = o->target) != NULL) {
        if (D_0024B2EC != NULL && D_0024B2EC->active != 0 && D_0024B2EC->visible == 1) {
            switch (D_0024B2EC->type) {
            case 0:
                o->targetDist = Thing_GetPlayerDistance(o, (s8)D_0024B2EC->kind);
                break;
            case 2:
                D_0024B2E4 = o->pos[0] - D_0024B2EC->pos[0];
                D_0024B2E0 = o->pos[2] - D_0024B2EC->pos[2];
                o->targetDist = Math_SafeSqrt(D_0024B2E4 * D_0024B2E4 + D_0024B2E0 * D_0024B2E0);
                break;
            }
        } else {
            o->target = NULL;
        }
    }
    if (o->act[0] != 3 && o->act[0] != 4) {
        Enemy_UpdatePlayerInterest((Thing *)o, o->unkBE4, o->unkCA8, o->unkBE8, 0);
    }
    if (o->act[0] != 4 && (u8)o->hitPending != 0) {
        Enemy41_TakeHitB(o);
    }
    if (o->act[0] != 3) {
        Enemy_DecayKnockDown(o);
    }
    if (o->act[0] != 0) {
        send_once_actor_event_from_four_scenario_tables_candidate(o, 0);
    }
    D_00750110[o->act[0]](o);
    if (o->unkC9E == 0) {
        if (D_0024B2D8 != 0) {
            Actor_MoveByMotionStep(o);
        } else {
            Char_RotatedDisplacement(o);
        }
    } else {
        memset(o->velocity, 0, 12);
    }
    Enemy41_TurnHeadToTargetB(o, 0);
    if (w->unkD60 != 0) {
        w->unkD60--;
    }
    enqueue_work_pointer_with_tags2_7(o);
    Npc_ApplyBoneAngles2(o);
    switch (o->unkC55) {
    case 1:
        D_0048AC10.flagBanks[0][3] |= 0x40;
        D_0048AC10.flagBanks[0][3] &= ~0x80;
        break;
    case 0xFF:
        D_0048AC10.flagBanks[0][3] &= ~0x40;
        D_0048AC10.flagBanks[0][3] |= 0x80;
        break;
    }
    if (w->unkBBC == 5 || w->unkBBC == 3) {
        o->enemyFlags |= 0x201;
    }
    o->unkBCC = o->unkC54;
    conditionally_encode_actor_action_and_flush_changed_record_candidate(o, (s8)o->unkC54);
}

/* Starts the first kind as its set says: standing, hidden, waiting to come in, or dead where it died.
   Runs through a table of functions; no code calls it by name.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy41_Start(ActorF2 *o) {
    Enemy41AtStart *b = (Enemy41AtStart *)o;

    o->target = D_0024B2C4 = (ActorF2 *)&gPlayers[Enemy_FindFirstPlayerInPlay((Thing *)o)];
    o->unkD3D = 0;
    o->enemyFlags = 0;
    o->unkC55 = 0;
    func_00340310(o->rot[0], o->rot[1], o->rot[2], (Mat44 *)o->mtx);
    memset(&o->unkBFC, 0, 4);
    memset(&o->timer0, 0, 8);
    if (o->hp <= 0 && gOptions.room == D_0071A052[o->set].v) {
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 2;
        o->act[3] = 0;
        o->moveFlags |= 4;
        o->noHitTimer = 0xFF;
        o->contactFlags |= 1;
        o->enemyFlags |= 0x201;
        func_00701F10((Thing *)o, 10, 0, 328.0f, 10.0f);
        clear_active_byte_zero_for_both_actor_animation_track_banks(o);
        return;
    }
    switch (o->unkC48) {
    case 1:
        o->act[0] = 8;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        o->visible = 1;
        o->castsShadow = 1;
        func_00701F10((Thing *)o, 0, 0, 0.0f, 0.0f);
        break;
    case 2:
        o->act[0] = 9;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        o->visible = 0;
        o->castsShadow = 0;
        break;
    case 3:
        o->act[0] = 11;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        o->visible = 0;
        o->castsShadow = 0;
        break;
    case 4:
        o->act[0] = 11;
        o->act[1] = 1;
        o->act[2] = 0;
        o->act[3] = 0;
        o->visible = 1;
        o->castsShadow = 1;
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        o->timer1 = (s16)gEnemySetsStartDelay[o->set].v * 60 / gFrameStep;
        func_00701F10((Thing *)o, 0, 0, 0.0f, 0.0f);
        break;
    case 0:
    default:
        o->act[0] = 5;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        o->unkC55 = 1;
        func_00701F10((Thing *)o, 0, 0, 0.0f, 0.0f);
        break;
    }
    o->moveScale = 1.0f;
    o->unkC9C = 0;
    o->motion = -1;
    o->unkC4C = 0;
    b->unkD6D = 0;
    o->unkCB7 = 0;
    o->unkCB6 = 0;
    o->targetIndex = 0;
    o->maxHp = o->hp;
    for (D_0024B2D0 = 0; D_0024B2D0 < ((u8 *)o->anims)[1]; D_0024B2D0++) {
        b->tracks[D_0024B2D0].restart = 0;
    }
    o->unkD3D = 8;
    o->unkD4F = 12;
    o->shadowDef = D_00719FB0[o->def];
    o->hitShape = f2_D_0071A060[o->def];
    *(BodySphere *)o->unkC8C = *D_007350E4[0][o->def];
    *(BodySphere *)o->sphere = *(BodySphere *)o->unkC8C;
    *(BodySphere *)o->prevSphere = *(BodySphere *)o->sphere;
    o->collMask = 0x20FFFF;
    o->collMask2 = 0;
    o->unk54D = 14;
    o->lookBone = 14;
    o->unkBF6 = o->unkBF8 = 0x960;
}

/* Enemy41_Start for the second kind; two of its variants begin without a target.
   Runs through a table of functions; no code calls it by name.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy41_StartB(ActorF2 *o) {
    Enemy41AtStart *b = (Enemy41AtStart *)o;
    u8 n;

    o->unkBCD = 5;
    n = Enemy_FindFirstPlayerInPlay((Thing *)o);
    if (b->variant != 3 && b->variant != 5) {
        o->target = D_0024B2EC = (ActorF2 *)&gPlayers[n];
    } else {
        o->target = D_0024B2EC = NULL;
    }
    o->unkD3D = 0;
    o->enemyFlags = 0;
    o->unkC55 = 0;
    o->unkBF6 = 0x5B0;
    o->unkBF8 = 0xB60;
    func_00340310(o->rot[0], o->rot[1], o->rot[2], (Mat44 *)o->mtx);
    memset(&o->unkBFC, 0, 4);
    memset(&o->timer0, 0, 8);
    o->visible = 1;
    o->castsShadow = 1;
    if (o->hp <= 0 && gOptions.room == D_0071A052[o->set].v) {
        o->visible = 1;
        o->castsShadow = 1;
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 2;
        o->act[3] = 0;
        o->moveFlags |= 4;
        o->noHitTimer = 0xFF;
        o->contactFlags |= 1;
        o->enemyFlags |= 0x201;
        func_00708360((Thing *)o, 10, 0, 328.0f, 10.0f);
        clear_active_byte_zero_for_both_actor_animation_track_banks(o);
        return;
    }
    b->unkD60 = 0;
    b->pace = D_007501C0[o->unk5];
    switch (o->unkC48) {
    case 1:
        o->act[0] = 8;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        o->visible = 0;
        o->castsShadow = 0;
        break;
    case 2:
        o->act[0] = 9;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        o->visible = 0;
        o->castsShadow = 0;
        break;
    case 3:
        o->act[0] = 11;
        o->act[1] = 0;
        o->act[2] = 0xFF;
        o->act[3] = 0;
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        o->visible = 0;
        o->castsShadow = 0;
        break;
    case 4:
        o->act[0] = 11;
        o->act[1] = 0;
        o->act[2] = 0xFF;
        o->act[3] = 0;
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        o->timer1 = (s16)gEnemySetsStartDelay[o->set].v * 60 / gFrameStep;
        break;
    case 5:
        o->act[0] = 11;
        o->act[1] = 1;
        o->act[2] = 0xFF;
        o->act[3] = 0;
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        o->timer1 = (s16)gEnemySetsStartDelay[o->set].v * 60 / gFrameStep;
        break;
    default:
        o->act[0] = 5;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        break;
    }
    func_00708360((Thing *)o, 0, 0, 0.0f, 0.0f);
    o->moveScale = 1.0f;
    o->unkC9C = 0;
    o->motion = -1;
    o->unkC4C = 0;
    b->unkD6D = 0;
    o->unkCB7 = 0;
    o->unkCB6 = 0;
    o->targetIndex = 0;
    o->maxHp = o->hp;
    for (D_0024B2F8 = 0; D_0024B2F8 < ((u8 *)o->anims)[1]; D_0024B2F8++) {
        b->tracks[D_0024B2F8].restart = 0;
    }
    o->unkD3D = 8;
    o->unkD4F = 12;
    o->shadowDef = D_00719FB0[o->def];
    o->hitShape = f2_D_0071A060[o->def];
    *(BodySphere *)o->unkC8C = *D_007350E4[0][o->def];
    *(BodySphere *)o->sphere = *(BodySphere *)o->unkC8C;
    *(BodySphere *)o->prevSphere = *(BodySphere *)o->sphere;
    o->collMask = 0x20FFFF;
    o->collMask2 = 0;
    o->unk54D = 14;
    o->lookBone = 14;
}
