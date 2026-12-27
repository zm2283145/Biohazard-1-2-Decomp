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
#ifdef VERSION_F2
s32 func_005F3370(s32 hit);
#define get_collision_header_dynamic_two_bit_state_candidate func_005F3370
#else
s32 get_collision_header_dynamic_two_bit_state_candidate(s32 hit);
#endif
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 se);

#ifdef VERSION_F2
/* Enemy_StartSetTimerByDifficulty picks a timer for the enemy set by difficulty and kind.
   D_006F7617 is the last choice for kind 6 on the first difficulty. */
u8 D_006F75E0[4][8][8] = {
#ifdef VERSION_F2
    {
        {1, 1, 2, 2, 3, 3, 4, 4},
        {8, 9, 10, 11, 20, 22, 24, 30},
        {12, 13, 14, 15, 26, 28, 30, 40},
        {24, 26, 28, 32, 46, 50, 54, 70},
        {48, 52, 54, 56, 80, 83, 86, 100},
        {58, 60, 62, 64, 92, 95, 98, 120},
        {100, 108, 116, 120, 124, 128, 132, 140},
        {250, 250, 250, 250, 250, 250, 250, 250},
    },
    {
        {1, 1, 2, 2, 2, 3, 3, 3},
        {1, 2, 3, 4, 12, 14, 16, 20},
        {7, 8, 9, 10, 18, 20, 22, 30},
        {14, 17, 20, 23, 36, 40, 44, 60},
        {34, 36, 38, 40, 47, 50, 53, 80},
        {50, 53, 57, 60, 70, 73, 76, 100},
        {74, 76, 78, 80, 100, 108, 116, 120},
        {250, 250, 250, 250, 250, 250, 250, 250},
    },
    {
        {1, 1, 1, 2, 2, 2, 3, 3},
        {2, 2, 2, 3, 3, 4, 4, 10},
        {4, 4, 5, 5, 5, 5, 6, 20},
        {7, 7, 8, 8, 9, 9, 10, 30},
        {10, 11, 12, 13, 14, 16, 18, 40},
        {24, 26, 28, 32, 36, 40, 44, 50},
        {48, 51, 54, 57, 60, 63, 66, 80},
        {250, 250, 250, 250, 250, 250, 250, 250},
    },
    {
        {1, 1, 1, 2, 2, 2, 3, 3},
        {2, 2, 2, 3, 3, 4, 4, 5},
        {4, 4, 5, 5, 5, 5, 6, 6},
        {7, 7, 8, 8, 9, 9, 10, 10},
        {10, 11, 12, 13, 14, 16, 18, 22},
        {24, 26, 28, 32, 36, 40, 44, 48},
        {48, 51, 54, 57, 60, 63, 66, 72},
        {250, 250, 250, 250, 250, 250, 250, 250},
    },
#else
    {
        {5, 5, 5, 6, 6, 6, 7, 7},
        {8, 8, 9, 9, 9, 10, 10, 10},
        {12, 13, 14, 15, 16, 18, 20, 24},
        {24, 26, 28, 32, 36, 40, 44, 48},
        {48, 51, 54, 57, 60, 63, 66, 72},
        {200, 208, 216, 220, 224, 228, 232, 240},
        {240, 240, 240, 240, 240, 240, 240, 240},
        {240, 240, 240, 240, 240, 240, 240, 240},
    },
    {
        {1, 1, 2, 2, 2, 3, 3, 3},
        {2, 3, 3, 3, 4, 4, 4, 5},
        {4, 5, 5, 5, 6, 6, 6, 7},
        {7, 8, 8, 9, 9, 9, 10, 10},
        {10, 11, 12, 13, 14, 16, 18, 22},
        {24, 26, 28, 32, 36, 40, 44, 48},
        {48, 51, 54, 57, 60, 63, 66, 72},
        {200, 208, 216, 220, 224, 228, 232, 240},
    },
    {
        {1, 1, 1, 2, 2, 2, 3, 3},
        {2, 2, 2, 3, 3, 4, 4, 5},
        {4, 4, 5, 5, 5, 5, 6, 6},
        {7, 7, 8, 8, 9, 9, 10, 10},
        {10, 11, 12, 13, 14, 16, 18, 22},
        {24, 26, 28, 32, 36, 40, 44, 48},
        {48, 51, 54, 57, 60, 63, 66, 72},
        {200, 208, 216, 220, 224, 228, 232, 240},
    },
    {
        {1, 1, 1, 2, 2, 2, 3, 3},
        {2, 2, 2, 3, 3, 4, 4, 5},
        {4, 4, 5, 5, 5, 5, 6, 6},
        {7, 7, 8, 8, 9, 9, 10, 10},
        {10, 11, 12, 13, 14, 16, 18, 22},
        {24, 26, 28, 32, 36, 40, 44, 48},
        {48, 51, 54, 57, 60, 63, 66, 72},
        {200, 208, 216, 220, 224, 228, 232, 240},
    },
#endif
};
#endif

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

#ifdef VERSION_F1
/* Returns 1 when an enemy's current attack action and step should be written back to its enemy set.
   File 1 only. */
s32 Enemy_SavesActionInSet(EnemyActionSaveView *t) {
    if (t->e.act[0] != 2) {
        return 0;
    }
    switch (t->e.kind) {
    case 0:
        if (t->e.act[1] == 3 && t->e.act[2] < 3) {
            return 1;
        }
        break;
    case 1:
        if (t->e.act[1] == 0) {
            return 1;
        }
        if (t->e.act[1] == 1) {
            return 1;
        }
        if (t->e.act[1] == 2) {
            return 1;
        }
        if (t->e.act[1] == 8) {
            return 1;
        }
        break;
    case 2:
        if (t->e.act[1] == 2 && t->e.act[2] < 4) {
            return 1;
        }
        break;
    case 0xC:
    case 0x1E:
    case 0x23:
        if (t->e.act[1] == 1 && t->e.act[2] < 3) {
            return 1;
        }
        break;
    case 0x10:
        if (t->e.act[1] == 3 && t->e.act[2] < 4) {
            return 1;
        }
        if (t->e.act[1] == 5 && t->e.act[2] < 4) {
            return 1;
        }
        if (t->e.act[1] == 7 && t->e.act[2] < 4) {
            return 1;
        }
        break;
    case 0x12:
        if (t->e.act[1] == 3 && t->e.act[2] < 4) {
            return 1;
        }
        if (t->e.act[1] == 5 && t->e.act[2] < 6) {
            return 1;
        }
        if (t->e.act[1] == 7 && t->e.act[2] < 5) {
            return 1;
        }
        break;
    case 0x14:
        if (t->e.act[1] == 2 && t->e.act[2] < 3) {
            return 1;
        }
        break;
    case 0x17:
        if (t->e.act[1] == 2 && t->e.act[2] < 4) {
            return 1;
        }
        if (t->e.act[1] == 4 && t->e.act[2] < 5) {
            return 1;
        }
        if (t->e.act[1] == 6 && t->e.act[2] < 5) {
            return 1;
        }
        break;
    case 0x1B:
        if (t->e.act[1] == 2 && t->e.act[2] < 6) {
            return 1;
        }
        if (t->e.act[1] == 3 && t->e.act[2] < 6) {
            return 1;
        }
        break;
    case 0x24:
        if (t->e.act[1] == 3 && t->e.act[2] < 10) {
            return 1;
        }
        break;
    case 5:
        if (t->e.act[1] == 2 && t->e.act[2] < 5) {
            return 1;
        }
        break;
    case 0x3B:
        if (t->e.act[1] == 1) {
            return 1;
        }
        break;
    case 0x1A:
        return t->sharkSaveFlag;
    }
    return 0;
}
#endif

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
#ifdef VERSION_F2
        if (t->nextNode != 0xFF) {
            return;
        }
#else
        if (t->nextNode == 0xFF) {
            return;
        }
        if (t->scripted == 1) {
            return;
        }
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
#endif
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
#ifdef VERSION_F2
                if (t->kind != 0x2D || !(((u32)(hit & 0xFFFF0000) >> 16) & 0x800)) {
                    blocked = 1;
                }
#else
                blocked = 1;
#endif
            }
        }
        if (blocked || t->unkC9C) {
            if (t->hasGoal) {
                t->hasGoal = 0;
                t->nextNode = Nav_NextPoint((f32 *)t->unkC44, p->pos, t->pos);
                if (t->nextNode == 0xFF) {
                    return;
                }
#ifndef VERSION_F2
                conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
#endif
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
#ifdef VERSION_F2
            if (t->nextNode == 0xFF) {
                return;
            }
#else
            if (t->nextNode != 0xFF && t->scripted != 1) {
                conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
            }
#endif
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

typedef struct {
    u8 pad0[0x40];
    s8 routeIndex;
} RouteView;

typedef struct {
    s8 prev;
    s8 cur;
    s8 next;
} RouteTriple;

extern EnemySet gEnemySets[];
s8 *lookup_record_route_sequence_for_type_bank_and_selector_candidate(EnemySet *rec);
void build_previous_current_next_route_node(EnemySet *rec, s8 *ring, s8 idx, s8 *out);
s8 lookup_direct_or_recursive_route_neighbor_and_edge_candidate(s8 a, s8 b, s8 *out);
s32 resolve_interaction_pose_through_two_id_banks_candidate(u8 edge, DrawObjFull *o, Vec3 *pos, s32 *frame, s32 mode);

#pragma push
#pragma optimization_level 4
#pragma optimize_for_size on

/* When the enemy's route of rooms leads out of the room it is in, gives the door it takes, and the frame and place to
   go through it from, and returns 1; 0 otherwise.
   Both games. */
s32 Enemy_FindNextRouteDoorPose(DrawObjFull *o, s8 *edge, s16 *frame, Vec3 *pos) {
    EnemySet *rec = &gEnemySets[o->character];
    s8 *ring;
    s8 next;
    RouteTriple nodes;
    s32 poseFrame;
    Vec3 poseAt;

    ring = lookup_record_route_sequence_for_type_bank_and_selector_candidate(rec);
    if (ring == 0) {
        return 0;
    }
    if (((RouteView *)rec)->routeIndex == 0xFF) {
        return 0;
    }
    build_previous_current_next_route_node(rec, ring, ((RouteView *)rec)->routeIndex, (s8 *)&nodes);
    if (nodes.cur != o->room) {
        return 0;
    }
    if (nodes.cur == nodes.next) {
        return 0;
    }
    if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate(nodes.next, nodes.cur, &next) < 0) {
        return 0;
    }
    if (resolve_interaction_pose_through_two_id_banks_candidate(next, o, &poseAt, &poseFrame, 0) == 0) {
        return 0;
    }
    *edge = next;
    *frame = poseFrame;
    *pos = poseAt;
    return 1;
}
#pragma pop
