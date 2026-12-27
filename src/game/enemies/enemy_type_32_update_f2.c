// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_32_update_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy type 32: one frame of it. */

#include "common.h"
#include "enemy_type_32_update_f2.h"

void dispatch_step_5D7DE0();
void func_005D4860();
void func_005D4E30();
void func_005D6D30();
void func_005D79A0();
void func_005D7BF0();

void (*D_0071C3E0[8])(ActorF2 *) = {
    (void (*)(ActorF2 *))func_005D4860,
    (void (*)(ActorF2 *))func_005D4E30,
    (void (*)(ActorF2 *))func_005D6D30,
    (void (*)(ActorF2 *))func_005D79A0,
    (void (*)(ActorF2 *))func_005D7BF0,
    (void (*)(ActorF2 *))dispatch_step_5D7DE0,
    NULL,
    NULL,
};

/* Runs one frame: a hit it takes, the action, its movement, the event flags that go with the room, and what the others
   are told.
   Runs as entry 21 of the table that Placement_CreateRoomEnemies reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy32_Update(ActorF2 *o) {
    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    *(ShortVec4 *)o->prevRot = *(ShortVec4 *)o->rot;
    o->moveFlags = 0x10;
    o->noFloor = 0;
    o->unkC9E = 0;
    o->noHitTimer = 0;
    o->unkC54 = 0;
    o->enemyFlags &= ~0x2100;
    if (o->unkBB2 != 0) {
        if (o->hp <= 0) {
            o->unkBC4 = 0;
        } else if (o->visible != 0) {
            o->unkBC4 = 1;
        } else {
            o->unkBC4 = 0;
        }
    }
    if (gOptionsRoom[0] == 27 && o->act[2] == 0) {
        PlayerFlag_Put(61, 0, 0);
    }
    Thing_UpdateTargetRelation(o, o->target);
    Enemy_DecayKnockDown(o);
    if ((u8)o->hitPending != 0) {
        u8 hit = Enemy32_TakeHit(o);

        if (hit != 0) {
            if (hit == 1) {
                Enemy_RollStepTimer(o);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 2);
        }
    }
    if (o->hp <= 0) {
        o->enemyFlags |= 0x201;
    } else {
        o->enemyFlags &= ~0x201;
    }
    D_0071C3E0[o->act[0]](o);
    if (o->unkC9E == 0) {
        Char_RotatedDisplacement(o);
    }
    if (gOptionsRoom[0] == 7) {
        o->noFloor = 1;
    } else if (o->unkBB2 != 0 && o->hp <= 0) {
        PlayerFlag_Put(43, 1, 0);
    } else if (gOptionsRoom[0] == 12) {
        if (o->pos[2] < (f32)0x1194) {
            PlayerFlag_Put(43, 1, 0);
        } else {
            PlayerFlag_Put(43, 0, 0);
        }
    }
    if (o->unkBB2 != 0 && (o->unk4 == 0 || o->unk4 == 2)) {
        if (o->unkBC6 > 0) {
            o->unkBC6--;
        }
        if (o->unkBC6 <= 0) {
            if (o->unkBC4 != 0) {
                PlayerFlag_Put(95, 1, 0);
            } else {
                PlayerFlag_Put(96, 1, 0);
            }
        }
    }
    if (!(o->moveFlags & 4)) {
        if (!(o->rootMove[2] <= 1.0f)) {
            o->sphere[2] = 100.0f;
        } else if (o->rootMove[2] < -1.0f) {
            o->sphere[2] = -100.0f;
        } else {
            o->sphere[2] = 0.0f;
        }
    }
    enqueue_work_pointer_with_tags2_7(o);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(o, (s8)o->unkC54);
    send_once_actor_event_from_four_scenario_tables_candidate(o, 3);
}
