/* FILE 2 ONLY | game > enemies > zombie > zombie_20_f2.c */
/* Zombie (type 1). */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "actor_f2.h"
#include "ver.h"

void Zombie_SetWait();
void Enemy_SetEventCode(Thing *t, s32 a);
void func_005E94F0(Thing *t, s32 a, s32 b);
void activate_actor_animation_track_banks(void *t);
void choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(Thing *t, u8 a);

s8 tick_actor_animation_tracks_candidate(ActorF2 *t, f32 speed);
s32 unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(u8 id, u8 *bank, u8 *out, u8 *unused);
void Enemy_EnterState(ActorF2 *t, s32 act,
    s32 step);
void Enemy_EndAction(ActorF2 *t);
void Enemy45_SetStep();
void Enemy45_GoIdle();
void Enemy45_MoveThroughDoor(ActorF2 *t, u8 a, u8 b);
void Zombie_MoveThroughDoor(ActorF2 *t, u8 a, u8 b);
void move_actor_by_rotated_offset(Thing *t, f32 range, f32 *target, f32 *offset);
extern f32 D_0071CD50[];
s32 f2_func_00687AD0(ActorF2 *a);
s32 Enemy_IsPointWithinRange(f32 *a, f32 *b, f32 dist);
void Enemy_TurnTowardPoint(ActorF2 *a, f32 *pos, s16 step);

/* A list of three ids. */
typedef struct {
    u16 v[3];
} IdList3;
extern IdList3 D_249DF0;
s32 choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(Thing *t, u16 *list);

/* Sets the actor's flags and a 90-frame wait, starts its motion and picks its scene program.
   File 2 only. */
void Enemy45_OpenDoorStart(Thing *t) {
    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->act[2]++;
    t->timer1 = 0x5A;
    func_005E94F0(t, 1, 0);
    activate_actor_animation_track_banks(t);
    choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(t, (u8)t->doorId);
}

/* Waits unkE frames at a door (0xAD0), then sends the enemy on by what is behind it: another action when the door leads
   nowhere, its usual choice for bank 0, otherwise through the door.
   File 2 only. */
void Enemy45_LeaveByDoor(ActorF2 *t) {
    s16 n;
    u8 bank;
    u8 id;
    u8 unused;

    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    n = t->timer1 - 1;
    t->timer1 = n;
    if (n <= 0) {
        if (unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(t->doorId, &bank, &id, &unused) == 0) {
            Enemy45_SetStep(t, 5, 1);
            return;
        }
        if (bank == 0) {
            Enemy45_GoIdle(t);
            return;
        }
        Enemy45_MoveThroughDoor(t, id, t->doorId);
    }
}

/* Sets the actor's flags and a 30-frame wait, starts its scene program and motion.
   File 2 only. */
void func_005E7D40(Thing *t) {
    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->act[2]++;
    t->timer1 = 0x1E;
    Actor_StartDoorModelProgram(t, (u8)t->doorModel);
    func_005E94F0(t, 0, 0);
    activate_actor_animation_track_banks(t);
}

/* Starts motion 5 and moves the enemy toward the point at 0xABC by the offset D_0071CD50, unless it is within 5 units
   of it.
   File 2 only. */
void Enemy45_WalkToDoorStart(Thing *t) {
    t->moveFlags = 5;
    t->unkC82 = 1;
    t->enemyFlags |= 0x201;
    t->act[2]++;
    t->parts[33] &= 0xFE;
    func_005E94F0(t, 5, 0);
    move_actor_by_rotated_offset(t, 5.0f, &t->standPos[0], D_0071CD50);
}

/* Ticks the actor's animation and, unless f2_func_00687AD0 takes over, turns it toward the point at 0xC60 and routes it
   to its handler once it is within 50 units of that point.
   File 2 only. */
void Zombie_GoToPointWalk(ActorF2 *a) {
    tick_actor_animation_tracks_candidate(a, 1.0f);
    if (f2_func_00687AD0(a) == 0) {
        Enemy_TurnTowardPoint(a, a->unkC60, a->unkBF6);
        if (Enemy_IsPointWithinRange(a->unkC60, a->pos, 50.0f) != 0) {
            Enemy_EndAction(a);
        }
    }
}

/* Waits unkE frames at a door (0xAD0), then sends the enemy on by what is behind it: another action when the door leads
   nowhere, its usual choice for bank 0, otherwise through the door.
   File 2 only. */
void Zombie_LeaveByDoor(ActorF2 *t) {
    s16 n;
    u8 bank;
    u8 id;
    u8 unused;

    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    n = t->timer1 - 1;
    t->timer1 = n;
    if (n <= 0) {
        if (unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(t->doorId, &bank, &id, &unused) == 0) {
            Enemy_EnterState(t, 7, 2);
            return;
        }
        if (bank == 0) {
            Enemy_EndAction(t);
            return;
        }
        Zombie_MoveThroughDoor(t, id, t->doorId);
    }
}

/* Picks a random variant, puts the actor in action 1 with its saved substate and publishes the change.
   File 2 only. */
void Zombie_ChooseIdleOrWalk(Thing *t) {
    if (random_number(1) & 1) {
        t->nextStep = 0;
    } else {
        t->nextStep = 1;
    }
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    Zombie_SetWait(t);
    Enemy_SetEventCode(t, 0);
}

/* Picks a random id from a fixed list for the actor; a pick is returned 100 lower, 0 means none.
   File 2 only. */
s32 Enemy_PickIdleMotion(Thing *t) {
    IdList3 list = D_249DF0;
    s32 r = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(t, list.v);

    if (r != 0) {
        r -= 100;
    }
    return r;
}
