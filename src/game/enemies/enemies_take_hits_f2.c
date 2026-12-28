// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemies_take_hits_f2.c */
#define UPSTREAM_F2_PORT 1
/* How several of File 2's enemies take a hit. */

#include "common.h"
#include "enums/actor_type.h"
#include "enemies_take_hits_f2.h"

void Enemy_NoHitEffect();
void Enemy_ShowHitEffect();

void (*gHitEffects[22])() = {
    Enemy_NoHitEffect, Enemy_ShowHitEffect, Enemy_ShowHitEffect, Enemy_ShowHitEffect, Enemy_ShowHitEffect,
    Enemy_ShowHitEffect, Enemy_ShowHitEffect, Enemy_ShowHitEffect, Enemy_ShowHitEffect, Enemy_ShowHitEffect,
    Enemy_ShowHitEffect, Enemy_ShowHitEffect, Enemy_ShowHitEffect, Enemy_ShowHitEffect, Enemy_ShowHitEffect,
    Enemy_ShowHitEffect, Enemy_ShowHitEffect, Enemy_ShowHitEffect, Enemy_ShowHitEffect, Enemy_ShowHitEffect,
    Enemy_ShowHitEffect, Enemy_ShowHitEffect,
};

/* Applies incoming hit damage, sound, and enemy-set death state to a dog; goes to its death or a hurt step, or is only
   pushed.
   Runs when Dog_Update calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Dog_TakeHit(ActorF2 *o) {
    ActorF2 *by = Enemy_FindAttacker(o);
    s8 result;

    o->unk11C = (s32)by;
    if (o->unkB36 == 1) {
        o->unkB36 = 0;
        by->unkB36 = 6;
    }
    gHitEffects[o->hitKind](o, 2);
    request_spatial_actor_sound_bank12(o, 6, 0);
    if (o->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate(by);
    }
    result = Enemy_ApplyHitDamage(o, by, 1000);
    if (result == 1) {
        gEnemySetsDead[o->set].v = 1;
    }
    if (result != 0) {
        o->hitStrength = 2;
    }
    if (result == 1) {
        refresh_actor_control_and_store_explicit_substate_candidate(o, 1);
    }
    o->unkBFC = o->act[0];
    o->unkBFD = o->act[1];
    if (o->act[0] == 2) {
        o->contactFlags |= 1;
        if (o->act[1] == 2) {
            if (o->act[2] <= 1) {
                ActorF2 *held = o->held;
                if (held != NULL) {
                    held->unkB36 = 6;
                }
                Net_ReportHit(o);
                return 0;
            }
            Knockback_StartRandomPair(&D_249AF0, &o->unkCF0);
            return 2;
        } else if (o->act[1] == 0 || (o->act[1] == 3 && o->motion == 0x26)) {
            o->act[0] = 3;
            o->act[1] = 4;
        } else {
            o->act[0] = 3;
            o->act[1] = 1;
        }
    } else if (o->act[0] == 3) {
        if (result != 0) {
            o->act[0] = 3;
            o->act[1] = 1;
        } else {
            Knockback_StartRandomPair(&D_249AF0, &o->unkCF0);
            return 2;
        }
    } else if (o->act[0] == 4) {
        o->act[0] = 4;
        if (o->act[1] == 3) {
            return 2;
        }
        if (result == 1) {
            o->act[1] = 0;
        } else {
            o->act[1] = 4;
        }
    } else if (o->act[0] == 1 && o->act[1] == 4) {
        o->act[0] = 3;
        if (result == 0 && o->hitStrength == 0) {
            o->act[1] = 2;
        } else {
            o->act[1] = 3;
        }
    } else {
        o->act[0] = 3;
        if (o->hitStrength == 0) {
            o->act[1] = 0;
        } else {
            o->act[1] = 1;
        }
    }
    o->act[2] = 0;
    o->act[3] = 0;
    return 1;
}

/* Takes a hit: who did it, from which side, its effect and the damage; is hurt, only pushed, or dies.
   Runs when Enemy45_Update calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Enemy45_TakeHit(ActorF2 *o) {
    ActorF2 *by = Enemy_FindAttacker(o);
    u8 result;

    o->unk11C = (s32)by;
    if (o->unkB36 == 1) {
        o->unkB36 = 0;
        if (by != NULL && (by->type == ACTOR_TYPE_PLAYER || by->type == ACTOR_TYPE_NPC)) {
            by->unkB36 = 6;
        }
    }
    if (by != NULL) {
        o->unkB37 = (u16)((u16)((s16)func_00346C50(o->pos, by->pos) - o->rot[1]) + 0x4000) / 0x8000u;
    } else {
        o->unkB37 = 0;
    }
    gHitEffects[o->hitKind](o, 0x2D);
    if (o->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate(by);
    }
    result = Enemy_ApplyHitDamage(o, by, 1000);
    if (result == 2) {
        result = 0;
    }
    o->unkBFC = o->act[0];
    o->unkBFD = o->act[1];
    if (o->act[0] == 2) {
        if (o->hitStrength == 0) {
            if (result == 1) {
                o->act[0] = 3;
                o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                o->contactFlags |= 1;
            } else {
                Knockback_StartRandomPair(&D_249B28, &o->unkCF0);
            }
        } else {
            o->contactFlags |= 1;
            Enemy45_StartHurt(o);
        }
    } else if (o->act[0] == 3) {
        if (Enemy45_IsStrongerHit(o) != 0) {
            Enemy45_StartHurt(o);
        } else {
            Knockback_StartRandomPair(&D_249B28, &o->unkCF0);
        }
    } else if (o->act[0] == 4) {
        Knockback_StartRandomPair(&D_249B28, &o->unkCF0);
    } else if (o->hitStrength == 0) {
        if (result == 1) {
            o->act[0] = 3;
            o->act[1] = 1;
            o->act[2] = 0;
            o->act[3] = 0;
        } else {
            Knockback_StartRandomPair(&D_249B28, &o->unkCF0);
        }
    } else {
        Enemy45_StartHurt(o);
    }
    if (result == 1) {
        u8 step = Zombie_IsDeadToRespawnF2(o) != 0 ? 4 : 5;

        refresh_actor_control_and_store_explicit_substate_candidate(o, step);
        if (o->unk4 == 1 && o->unkBC4 != 0) {
            EvFlag_PutAsOurs(o->unkBC4, 1);
        }
        gEnemySetsDead[o->set].v = 1;
    }
    return 1;
}

/* Takes a hit unless it is busy with a player in another's room; goes to its death or a hurt step, at once or, in two
   of its motions, once those are over.
   Runs when Caterpillar_UpdateF2 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Caterpillar_TakeHitF2(ActorF2 *o) {
    s16 angle[4];
    s8 result;

    if ((u8)Caterpillar_IsRoomOwner(o) == 0) {
        if (o->act[0] == 1 && o->act[1] == 6) {
            return 0;
        }
        if (o->act[0] == 1 && o->act[1] == 4) {
            return 0;
        }
    }
    gCaterpillarAttacker = Enemy_FindAttacker(o);
    o->unk11C = (s32)gCaterpillarAttacker;
    func_00346DE0(o, gCaterpillarAttacker, angle);
    o->unkB37 = (u16)((u16)(o->rot[1] - angle[1]) / 0x2000u);
    result = Enemy_ApplyHitDamage(o, gCaterpillarAttacker, 1000);
    gHitEffects[o->hitKind](o, 0x21);
    o->unkD82 = 0;
    clear_class_zero_actor_d2c_word_candidate(gCaterpillarAttacker);
    switch (result) {
    case 1:
        if (D_0073C57E[0] == o->unk1F2 || D_0073C58A[0] == o->unk1F2) {
            o->unkD82 = 1;
            return 0;
        }
        o->noHitTimer = 0xFF;
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 0xFF;
        o->act[3] = 0;
        o->unkC4C = 0;
        Player_CountHit(gCaterpillarAttacker);
        return 1;
    case 2:
        if (D_0073C57E[0] == o->unk1F2 || D_0073C58A[0] == o->unk1F2) {
            o->unkD82 = 2;
            return 0;
        }
        o->act[0] = 3;
        o->act[1] = 4;
        o->act[2] = 0xFF;
        o->act[3] = 0;
        o->noHitTimer = 0xFF;
        Enemy_SwitchTargetToAttacker(o, o->unkC41);
        return 1;
    }
    switch (o->hitStrength) {
    case 0:
        if (D_0073C58A[0] != o->unk1F2) {
            Caterpillar_PickWaitValue(&D_249FC0, &o->unkCF0);
        }
        break;
    case 1:
    case 2:
        if (o->unk1F2 != D_0073C59C[0] && o->unk1F2 != D_0073C5A2[0]) {
            if (D_0073C57E[0] == o->unk1F2 || D_0073C58A[0] == o->unk1F2) {
                o->unkD82 = 3;
            } else {
                o->act[0] = 3;
                o->act[1] = 2;
                o->act[2] = 0xFF;
                o->act[3] = 0;
                Enemy_SwitchTargetToAttacker(o, o->unkC41);
                o->unkD7C = 120 / gFrameStep;
            }
        }
        break;
    }
    return 1;
}
