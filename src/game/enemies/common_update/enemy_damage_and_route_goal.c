/* BOTH GAMES | game > enemies > common update > enemy_damage_and_route_goal.c */
/* What every enemy shares: taking damage, setting its target by id, and finding its way along a route or straight
 * to its target. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "enemy_update.h"

extern u8 gEnemySetTimer[0x100];   /* per enemy set: a timer (0xFF: off) */
extern DrawObjFull gPlayers[];    /* the players */
extern Npc gNpcPool[];            /* the NPCs */
extern u8 D_006F75E0[4][8][8];  /* per difficulty and kind: timers to pick from */
s32 Enemy_IsRunByThisMachine(Thing *t);
s32 flGetHierarchySI(const f32 *pos, s8 group);
void Player_CountHit(void *p);
s32 Enemy_AddKnockDown(Thing *t);
u8 Nav_NeighbourToward(u8 *route, f32 *pos, s8 from, s32 a, s8 group, s16 ang);
s32 Nav_NextPoint(f32 *out, f32 *a, f32 *b);
void Zone_Trigger(f32 r, f32 *pos, Thing *t, s32 kind);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s32 get_collision_header_dynamic_two_bit_state_candidate(s32 hit);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 se);

/* NOT USED BY FILE 2: its own is in game/enemies/common_update/enemy_hit_damage_f2.c. */
/* Takes the hit's damage off the enemy's health unless it cannot die. Returns 1 when that kills an enemy this machine
   runs (counted for the player who killed it; one another machine runs stays at 1 health), and 2 when its knock-down
   counter reaches the limit given; 0 otherwise.
   File 1 only. */
s32 Enemy_ApplyHitDamage(Thing *t, void *p, s16 lim) {
    s32 r = 0;
    s32 dead = 0;
    s16 hp = t->hp;

    if (hp != 0x7FFF && hp > 0) {
        t->hp = hp - FIELD(t, s16, 0x138);
        if (hp > 0 && t->hp <= 0) {
            dead = 1;
        }
    } else if (hp < 0) {
        dead = 1;
    }
    if (dead) {
        if (Enemy_IsRunByThisMachine(t)) {
            Player_CountHit(p);
            r = 1;
        } else {
            t->hp = 1;
        }
    }
    if (Enemy_IsRunByThisMachine(t) && t->hp > 0) {
        Enemy_AddKnockDown(t);
        if (t->knockDown >= lim) {
            r = 2;
        }
    }
    return r;
}

/* Makes a player or NPC the enemy's target from one id: bit 7 set means an NPC, otherwise a player.
   File 1 only. */
void Enemy_SetTargetById(Thing *t, u8 who) {
    t->targetIndex = who & ~0x80;
    if (who & 0x80) {
        t->unkC25 = 1;
        t->target = &gNpcPool[t->targetIndex % 10];
    } else {
        t->unkC25 = 0;
        t->target = &gPlayers[t->targetIndex & 3];
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/common_update/enemy_route_goal_f2.c. */
/* Moves the enemy along a route of the given group (any group when it is set to follow any): from the node at its feet
   when restarting, else on to the next node once it is within 50 units of the one it walks to, and tells the other
   players.
   File 1 only. */
void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group) {
    s32 g;
    f32 dx;
    f32 dz;

    if (t->always != 0) {
        g = -1;
    } else {
        g = group;
    }
    if (restart == 0) {
        t->nextNode = flGetHierarchySI(t->pos, g);
        t->node = t->nextNode;
        t->nextNode = Nav_NeighbourToward(t->unkC44, t->pos, t->node, 0, g, t->rot[1]);
        if (t->nextNode != 0xFF) {
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
        }
    } else {
        dx = ((f32 *)t->unkC44)[0] - t->pos[0];
        dz = ((f32 *)t->unkC44)[2] - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) <= 50.0f) {
            t->node = t->nextNode;
            t->nextNode = Nav_NeighbourToward(t->unkC44, t->pos, t->node, 0, g, t->rot[1]);
            if (t->nextNode != 0xFF && t->scripted != 1) {
                conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
            }
        }
    }
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Keeps the enemy on its way to its target. Restarting plans a route at once. After that, every fourth frame it checks
   the line to the target: in sight, it walks straight at the target; blocked, it plans a route, and plans on each time
   it is within 50 units of the point it walks to. Tells the other players of a new route.
   File 1 only. */
void Enemy_UpdateChaseGoal(Thing *t, s32 restart) {
    s32 hit;
    f32 from[3];
    f32 to[3];
    f32 v[3];
    f32 off[3];
    Thing *p = t->target;
    u8 blocked;
    s32 ray;
    f32 dx;
    f32 dz;

    if (restart == 0) {
        t->lookTimer = 4;
        t->hasGoal = 0;
        t->nextNode = Nav_NextPoint((f32 *)t->unkC44, p->pos, t->pos);
        if (t->nextNode == 0xFF) {
            return;
        }
        if (t->scripted == 1) {
            return;
        }
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
        return;
    }
    if (--t->lookTimer <= 0) {
        t->lookTimer = 4;
        *(Vec3 *)from = *(Vec3 *)t->pos;
        *(Vec3 *)to = *(Vec3 *)p->pos;
        from[1] += 20.0f;
        to[1] += 20.0f;
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 55.0f;
        Thing_RotateVector(t, v, off);
        v[0] = t->pos[0] + off[0];
        v[1] = t->pos[1] + off[1];
        v[2] = t->pos[2] + off[2];
        t->unkC9C = 0;
        Zone_Trigger(50.0f, v, t, 1);
        blocked = 0;
        ray = Coll_IsBlockedOnGrid0(from, to, 0x20FFFF, 0, &hit);
        if (ray == 1) {
            if (get_collision_header_dynamic_two_bit_state_candidate(hit) != 2) {
                blocked = 1;
            }
        }
        if (blocked || t->unkC9C) {
            if (t->hasGoal) {
                t->hasGoal = 0;
                t->nextNode = Nav_NextPoint((f32 *)t->unkC44, p->pos, t->pos);
                if (t->nextNode == 0xFF) {
                    return;
                }
                conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
            }
        } else if (t->hasGoal == 0) {
            t->hasGoal = 1;
            *(Vec3 *)t->unkC44 = *(Vec3 *)p->pos;
        } else {
            *(Vec3 *)t->unkC44 = *(Vec3 *)p->pos;
        }
    }
    if (t->hasGoal == 0) {
        dx = ((f32 *)t->unkC44)[0] - t->pos[0];
        dz = ((f32 *)t->unkC44)[2] - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) <= 50.0f) {
            t->nextNode = Nav_NextPoint((f32 *)t->unkC44, p->pos, t->pos);
            if (t->nextNode != 0xFF && t->scripted != 1) {
                conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
            }
        }
    }
}

/* Sets the timer of the enemy's set to one of eight values from the table of difficulty and enemy type, picked at
   random.
   Both games. */
void Enemy_StartSetTimerByDifficulty(Thing *t, u8 kind) {
    u8 r = random_number(1) & 7;

    gEnemySetTimer[t->set] = D_006F75E0[gGameDifficulty[0] & 3][kind][r];
}
