// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > enemies > common update > enemy_hit_damage_f2.c */
/* File 2's version of the function that applies damage to an enemy, which also credits the kill and tells the other
 * players when it kills (File 1's is in enemy_damage_and_route_goal.c). */
#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

extern EnemySet gEnemySets[];
void Enemy_CountKillForPlayer();
s32 Enemy_IsRunByThisMachine(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
s32 Enemy_AddKnockDown(Thing *t);

/* match: a view with a named member per byte the function reads (one shared address register per FIELD otherwise). */
typedef struct {
    u8 pad0[0x138];
    s16 damage;
    u8 pad13A[0x148 - 0x13A];
    u8 attackerKind;
    u8 attackerSlot;
    u8 attackerKind2;
    u8 attackerSlot2;
} DamageView;

/* Takes the hit's damage off the enemy's health unless it cannot die. Returns 1 when that kills an enemy this machine
   runs (counted for the player who killed it; one another machine runs stays at 1 health), and 2 when its knock-down
   counter reaches the limit given; 0 otherwise.
   File 2 only. */
s32 Enemy_ApplyHitDamage(Thing *t, s32 player, s16 lim) {
    DamageView *info = (DamageView *)t;
    s16 hp = t->hp;
    s32 r = 0;
    u8 killer;

    if (hp != 0x7FFF && hp > 0) {
        t->hp = hp - info->damage;
        if (hp > 0 && t->hp <= 0) {
            if (Enemy_IsRunByThisMachine(t) != 0) {
                t->enemyFlags |= 0x4000;
                Enemy_CountKillForPlayer(&gEnemySets[t->set], 1, info->attackerKind, info->attackerSlot,
                        info->attackerKind2,
                        info->attackerSlot2);
                killer = info->attackerKind2;
                /* match: the one-case switch gives the original's branch layout for the 0xFF fallback. */
                switch (killer) {
                case 0xFF:
                    killer = info->attackerKind;
                }
                if (killer == 0) {
                    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 4);
                }
                Player_CountHit(player);
                r = 1;
                t->hp = -1;
            } else {
                t->hp = 1;
            }
        }
    } else if (hp <= 0) {
        r = 1;
    }
    if (Enemy_IsRunByThisMachine(t) != 0) {
        if (t->hp > 0) {
            Enemy_AddKnockDown(t);
            if (t->knockDown >= lim) {
                r = 2;
            }
        }
    }
    return r;
}
