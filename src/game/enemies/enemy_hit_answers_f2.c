// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_hit_answers_f2.c */
#define UPSTREAM_F2_PORT 1
/* What File 2's enemies of types 13, 18 and 35 do when they are hit. */

#include "common.h"
#include "enemy_hit_answers_f2.h"

/* Takes the hit of an enemy of type 13. Returns 1 when it starts another action, 2 when it only jerks.
   Runs when Enemy_Step calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Enemy13_TakeHit(ActorF2 *o) {
    ActorF2 *by = Enemy_FindAttacker(o);
    s8 r;

    o->unk11C = (s32)by;
    gHitEffects[o->hitKind](o, 0xD);
    request_spatial_actor_sound_bank12(o, 2, 0);
    if (o->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate(by);
    }
    r = Enemy_ApplyHitDamage(o, by, 1000);
    if (r == 1) {
        gEnemySetsDead[o->set].v = 1;
    } else if (r == 2) {
        gEnemySetsDead[o->set].v = 2;
    }
    o->unkBFC = o->act[0];
    o->unkBFD = o->act[1];
    if (o->act[0] == 2) {
        o->contactFlags |= 1;
    } else if (o->act[0] == 3) {
        if (r == 0) {
            Knockback_StartRandomPair(D_249728, &o->unkCF0);
            return 2;
        }
    } else if (o->act[0] == 4) {
        if (r != 1) {
            Knockback_StartRandomPair(D_249728, &o->unkCF0);
            return 2;
        }
    }
    if (r == 1) {
        o->act[0] = 4;
        o->act[1] = 2;
    } else if (r == 2) {
        o->act[0] = 4;
        o->act[1] = 0;
    } else {
        o->act[0] = 3;
        o->act[1] = o->hitStrength;
    }
    o->act[2] = 0;
    o->act[3] = 0;
    return 1;
}

/* Takes the hit of an enemy of type 35, which lets go of who it holds. Returns 1 when it dies of it, 2 when it only
   jerks.
   Runs when Enemy35_Update calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Enemy35_TakeHit(ActorF2 *o) {
    ActorF2 *by = Enemy_FindAttacker(o);
    s8 r;

    o->unk11C = (s32)by;
    if (o->unkB36 == 1) {
        o->unkB36 = 0;
        by->unkB36 = 6;
    }
    gHitEffects[o->hitKind](o, 0x23);
    request_spatial_actor_sound_bank12(o, 6, 0);
    if (o->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate(by);
    }
    r = Enemy_ApplyHitDamage(o, by, 1000);
    if (r == 1) {
        gEnemySetsDead[o->set].v = 1;
    } else if (r == 2) {
        gEnemySetsDead[o->set].v = 2;
    }
    o->unkBFC = o->act[0];
    o->unkBFD = o->act[1];
    if (o->act[0] == 2) {
        if (o->act[1] == 1) {
            if (o->held != NULL) {
                ((ActorF2 *)o->held)->unkB36 = 6;
            }
            Net_ReportHit(o);
            return 2;
        }
        o->contactFlags |= 1;
    }
    if (r == 1) {
        o->act[0] = 4;
        o->act[1] = 2;
    } else if (r == 2) {
        o->act[0] = 4;
        o->act[1] = 0;
    } else {
        Knockback_StartRandomPair(D_249760, &o->unkCF0);
        return 2;
    }
    o->act[2] = 0;
    o->act[3] = 0;
    return 1;
}

/* Takes the hit of an enemy of type 18, doubled. Returns 1 when it starts action 3, 2 when it only jerks.
   Runs as entry 0 of the table that Enemy_OnHit reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Enemy18_TakeHit(ActorF2 *o, ActorF2 *by) {
    s8 r;

    request_spatial_actor_sound_bank12(o, 6, 0);
    o->damage *= 2;
    r = Enemy_ApplyHitDamage(o, by, 1000);
    if (r == 1) {
        gEnemySetsDead[o->set].v = 1;
    }
    if (r == 1) {
        refresh_actor_control_and_store_explicit_substate_candidate(o, 0);
    }
    o->unkBFC = o->act[0];
    o->unkBFD = o->act[1];
    if (o->act[0] == 2) {
        o->contactFlags |= 1;
        if (o->motion == 6 || o->motion == 7) {
            o->act[0] = 3;
            o->act[1] = 1;
        } else if (o->act[1] == 1) {
            if (r == 1) {
                o->act[0] = 3;
                o->act[1] = 1;
            } else {
                Knockback_StartRandomPair(D_249CF0, &o->unkCF0);
                return 2;
            }
        } else if (r == 1) {
            o->act[0] = 3;
            o->act[1] = 0;
        } else {
            Knockback_StartRandomPair(D_249CF0, &o->unkCF0);
            return 2;
        }
    } else if (o->act[0] == 3) {
        Knockback_StartRandomPair(D_249CF0, &o->unkCF0);
        return 2;
    } else if (o->act[0] == 4) {
        if (r == 1 && o->act[1] == 1) {
            o->act[0] = 3;
            o->act[1] = 0;
        } else {
            Knockback_StartRandomPair(D_249CF0, &o->unkCF0);
            return 2;
        }
    } else if (o->motion == 6 || o->motion == 7) {
        o->act[0] = 3;
        o->act[1] = 1;
    } else {
        o->act[0] = 3;
        o->act[1] = 0;
    }
    o->act[2] = 0;
    o->act[3] = 0;
    return 1;
}

/* Enemy18_TakeHit for its second variant, which is thrown further by a deadly hit.
   Runs as entry 1 of the table that Enemy_OnHit reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Enemy18_TakeHitVariantB(ActorF2 *o, ActorF2 *by) {
    s8 r;

    request_spatial_actor_sound_bank12(o, 0x16, 0);
    r = Enemy_ApplyHitDamage(o, by, 1000);
    if (r == 1) {
        gEnemySetsDead[o->set].v = 1;
    }
    if (r != 0) {
        o->hitStrength = 2;
    }
    if (r == 1) {
        o->hitStrength = 2;
    }
    if (r == 1) {
        refresh_actor_control_and_store_explicit_substate_candidate(o, 0);
    }
    o->unkBFC = o->act[0];
    o->unkBFD = o->act[1];
    if (o->act[0] == 2) {
        o->contactFlags |= 1;
        o->act[0] = 3;
        o->act[1] = o->hitStrength % 3 + 2;
    } else if (o->act[0] == 3) {
        if (r == 1 && o->act[1] != 4) {
            o->act[0] = 3;
            o->act[1] = 4;
        } else {
            Knockback_StartRandomPair(D_249CF0, &o->unkCF0);
            return 2;
        }
    } else if (o->act[0] == 4) {
        if (r == 1 && o->act[1] == 1) {
            o->act[0] = 3;
            o->act[1] = 4;
        } else {
            Knockback_StartRandomPair(D_249CF0, &o->unkCF0);
            return 2;
        }
    } else if (o->motion == 6 || o->motion == 7) {
        o->act[0] = 3;
        o->act[1] = 5;
    } else {
        o->act[0] = 3;
        o->act[1] = o->hitStrength % 3 + 2;
    }
    o->act[2] = 0;
    o->act[3] = 0;
    return 1;
}

/* Takes a hit: who did it, from which side, its effect, sound and damage. Goes to its death or a hurt step (returns 1),
   or is only pushed (returns 2).
   Runs when func_006ACB10 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
u8 GiantSpider_TakeHit(ActorF2 *o) {
    s32 death;
    s32 r = 0;
    u8 step;
    ActorF2 *by;
    s8 jerks;

    by = Enemy_FindAttacker(o);
    o->unk11C = (s32)by;
    if (o->unkB36 == 1) {
        o->unkB36 = 0;
        by->unkB36 = 6;
    }
    o->unkB37 = (u32)(u16)(Thing_GetPlayerAngleFromFacing(o, (s8)by->kind) + 0x4000) >> 15;
    gHitEffects[o->hitKind](o, 7);
    request_spatial_actor_sound_bank12(o, 6, 0);
    if (o->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate(by);
    }
    death = (s8)Enemy_ApplyHitDamage(o, by, 1000);
    if (death == 1) {
        gEnemySetsDead[o->set].v = 1;
    } else if (death == 2) {
        gEnemySetsDead[o->set].v = 2;
    }
    o->unkBFC = o->act[0];
    o->unkBFD = o->act[1];
    if (o->act[0] == 2) {
        o->contactFlags |= 1;
        if (o->act[1] == 1) {
            o->act[0] = 4;
            o->act[1] = 0;
        } else if (death != 0) {
            GiantSpider_StartDownAfterHit(o);
        } else {
            GiantSpider_StartHitReaction(o);
        }
    } else if (o->act[0] == 3) {
        if (death != 0 && o->act[1] == 0) {
            GiantSpider_StartDownAfterHit(o);
        } else {
            Knockback_StartRandomPair(D_24A080, &o->unkCF0);
            r = 1;
        }
    } else if (o->act[0] == 4) {
        if (death == 1 && (o->act[1] == 0 || o->act[1] == 3)) {
            o->act[0] = 4;
            o->act[1] += 2;
        } else {
            Knockback_StartRandomPair(D_24A080, &o->unkCF0);
            r = 1;
        }
    } else if (o->act[1] == 7) {
        Knockback_StartRandomPair(D_24A080, &o->unkCF0);
        r = 1;
    } else if (o->act[1] == 6) {
        Knockback_StartRandomPair(D_24A080, &o->unkCF0);
        r = 1;
    } else if (death != 0) {
        GiantSpider_StartDownAfterHit(o);
    } else {
        GiantSpider_StartHitReaction(o);
    }
    jerks = r;
    if (jerks == 0) {
        o->act[2] = 0;
        o->act[3] = 0;
    }
    if (death == 1 || (death == 2 && gEnemySetTimer[o->set] != 0xFF)) {
        if (o->act[0] == 3) {
            if (o->act[1] == 0) {
                step = 5;
            } else {
                step = 2;
            }
        } else if (o->act[0] == 4) {
            if (o->act[1] < 3) {
                step = 2;
            } else {
                step = 5;
            }
        }
        refresh_actor_control_and_store_explicit_substate_candidate(o, step);
    }
    return jerks + 1;
}
