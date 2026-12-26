// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > licker > licker_take_hit_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How File 2's licker takes a hit. */

#include "common.h"
#include "licker_take_hit_f2.h"
#include "enums/act_licker.h"

/* Takes a hit: the damage, and which step it goes to by its surface and how strong the hit was. Returns 1 when it goes
   to another step, 2 when it was only pushed.
   File 2 only. */
u8 Licker_TakeHitF2(ActorF2 *o) {
    s32 result;
    s32 knocked = 0;
    u8 step;
    ActorF2 *by;
    s8 kept;

    by = Enemy_FindAttacker(o);
    o->unk11C = (s32)by;
    if (o->unkB36 == 1) {
        o->unkB36 = 0;
        by->unkB36 = 6;
    }
    gHitEffects[o->hitKind](o, 0);
    request_spatial_actor_sound_bank12(o, 6, 0);
    if (o->damage > 0) {
        Player_ClearFrameCounterD2C(by);
    }
    result = (s8)Enemy_ApplyHitDamage(o, by, 1000);
    if (result == 1) {
        gEnemySetsDead[o->set].v = 1;
    } else if (result == 2) {
        gEnemySetsDead[o->set].v = 2;
    }
    o->unkBFC = o->act[0];
    o->unkBFD = o->act[1];
    if (o->act[0] == LICKER_ACT_RUN_ATTACK_ACTION) {
        o->contactFlags |= 1;
        if (o->act[1] == 3) {
            if (o->act[2] <= 1) {
                ActorF2 *held = o->held;
                if (held != NULL) {
                    held->unkB36 = 6;
                }
                Net_ReportHit(o);
                return 0;
            }
            Knockback_StartRandomPair(&D_249C20, &o->unkCF0);
            knocked = 1;
        } else if (o->unkBBB != 0 && result != 0) {
            o->act[0] = LICKER_ACT_RUN_HURT_ACTION;
            o->act[1] = o->unkBBB + 2;
        } else {
            o->act[0] = LICKER_ACT_RUN_HURT_ACTION;
            switch (o->hitStrength) {
            case 0:
                o->act[1] = 0;
                break;
            case 1:
                o->act[1] = 1;
                break;
            case 2:
                o->act[1] = o->unkBBB + 2;
                break;
            }
        }
    } else if (o->act[0] == LICKER_ACT_RUN_HURT_ACTION) {
        if (o->unkBBB != 0 && (o->act[1] == 0 || o->act[1] == 1) && result != 0) {
            o->act[0] = LICKER_ACT_RUN_HURT_ACTION;
            o->act[1] = o->unkBBB + 2;
        } else if (o->act[1] == 4) {
            o->act[0] = LICKER_ACT_RUN_HURT_ACTION;
            o->act[1] = 5;
        } else {
            Knockback_StartRandomPair(&D_249C20, &o->unkCF0);
            knocked = 1;
        }
    } else if (o->act[0] == LICKER_ACT_RUN_DOWN_ACTION) {
        if (result == 1) {
            if (o->act[1] == 1 || o->act[1] == 5) {
                o->act[0] = LICKER_ACT_RUN_HURT_ACTION;
                o->act[1] = o->unkBBB + 2;
            } else if (o->act[1] == 3 || o->act[1] == 7) {
                o->act[0] = LICKER_ACT_RUN_DOWN_ACTION;
                o->act[1]--;
            } else {
                Knockback_StartRandomPair(&D_249C20, &o->unkCF0);
                knocked = 1;
            }
        } else {
            Knockback_StartRandomPair(&D_249C20, &o->unkCF0);
            knocked = 1;
        }
    } else {
        if (o->act[1] == 0xC) {
            Knockback_StartRandomPair(&D_249C20, &o->unkCF0);
            knocked = 1;
        } else if (o->unkBBB != 0 && result != 0) {
            o->act[0] = LICKER_ACT_RUN_HURT_ACTION;
            o->act[1] = o->unkBBB + 2;
        } else if (o->act[1] == 0xB) {
            o->act[0] = LICKER_ACT_RUN_HURT_ACTION;
            o->act[1] = 5;
        } else {
            o->act[0] = LICKER_ACT_RUN_HURT_ACTION;
            switch (o->hitStrength) {
            case 0:
                o->act[1] = 0;
                break;
            case 1:
                o->act[1] = 1;
                break;
            case 2:
                o->act[1] = o->unkBBB + 2;
                break;
            }
        }
    }
    kept = knocked;
    if (kept == 0) {
        o->act[2] = 0;
        o->act[3] = 0;
    }
    if (result == 1 || (result == 2 && gEnemySetTimer[o->set] != 0xFF)) {
        if (o->act[0] == LICKER_ACT_RUN_HURT_ACTION) {
            if (o->act[1] == 0 || o->act[1] == 1) {
                if (result == 1) {
                    step = 6;
                } else {
                    step = 7;
                }
            } else {
                if (result == 1) {
                    step = 2;
                } else {
                    step = 3;
                }
            }
        } else if (o->act[0] == LICKER_ACT_RUN_DOWN_ACTION) {
            if (o->act[1] < 4) {
                if (result == 1) {
                    step = 2;
                } else {
                    step = 3;
                }
            } else {
                if (result == 1) {
                    step = 6;
                } else {
                    step = 7;
                }
            }
        }
        Enemy_StartReactionTimerAtStep(o, step);
    }
    return kept + 1;
}
