// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > enemies > common update > common_update_9_f2.c */
#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

extern EnemySet D_0071A030[];
void func_00615CB0(void *rec, s32 a, u8 b, u8 c, u8 d, u8 e);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
s32 accumulate_actor_contact_response_score_from_damage_word_and_difficulty_candidate(Thing *t);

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

/* File 2's version: subtracts the stored damage from a character's health; on death it records the attacker and kills
   it when this machine owns the room, otherwise leaves it at 1. Returns 1 for death, 2 when the response score reaches
   the limit. match: the one-case switch gives the original's branch layout for the 0xFF fallback. */
s32 apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(Thing *t, s32 player, s16 lim) {
    DamageView *info = (DamageView *)t;
    s16 hp = t->hp;
    s32 r = 0;
    u8 killer;

    if (hp != 0x7FFF && hp > 0) {
        t->hp = hp - info->damage;
        if (hp > 0 && t->hp <= 0) {
            if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) != 0) {
                t->unkC94 |= 0x4000;
                func_00615CB0(&D_0071A030[t->set], 1, info->attackerKind, info->attackerSlot, info->attackerKind2, info->attackerSlot2);
                killer = info->attackerKind2;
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
    if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) != 0) {
        if (t->hp > 0) {
            accumulate_actor_contact_response_score_from_damage_word_and_difficulty_candidate(t);
            if (t->unkC2E >= lim) {
                r = 2;
            }
        }
    }
    return r;
}
