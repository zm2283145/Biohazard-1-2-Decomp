/* BOTH GAMES | game > scripts > scripts_7.c */
/* GAME.BIN: changing an enemy's motion, with the blend time that suits the change. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"

extern u8 gFrameStep;           /* frames per game frame (1, or 2 at 30 fps) */
extern Vec4f **D_006F4D2C[];
extern void *D_00707D74[];
extern void *D_0023B31C[];
extern s16 D_0023B3D0[4];       /* waits to pick from, in 60ths */
s32 Enemy_IsRunByThisMachine(Thing *t);
void func_006D3A80(Thing *t);
u8 Thing_IsPlayerHidden(Thing *t, s8 p);
/* Starts motion from frame start: blend -5 (action 1 step 11) or 5 (action 1) per game frame,
   none otherwise. */
#ifdef NON_MATCHING   /* 7 words: the original also loads 5 for a last act[0] test that does nothing */
#pragma opt_propagation off
#pragma opt_propagation reset
#endif

/* Starts motion, blending 10 per game frame except from the idle action; the same motion just
   runs on. */

/* NOT USED BY FILE 2: its own is not finished yet. */
/* func_006C4410 for another kind (start point D_006F4D2C's second); a kind that has lost 1000 hp
   since unkD4E staggers (action 2-4) instead of func_006D3A80.
   File 1 only. */
void func_006D3980(Thing *t) {
    t->unkD65 = 0;
    t->unkD48 = 0;
    t->knockDown = 0;
    t->shadowDef = D_00707D74[0];
    t->hitShape = D_0023B31C[0];
    t->unkC70 = *D_006F4D2C[0][1];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    if (t->unk4 != 0 && t->staggerHp >= t->hp) {
        t->staggerHp = t->hp - 1000;
        t->act[0] = 2;
        t->act[1] = 4;
        t->act[2] = 0xFF;
        t->act[3] = 0;
    } else {
        func_006D3A80(t);
    }
}

/* NOT USED BY FILE 2: its own is in game/scripts/scripts_12_f2.c. */
/* Unless Enemy_IsRunByThisMachine says so, starts action 5 with a random one of D_0023B3D0's waits.
   File 1 only. */
s32 func_006D4380(Thing *t) {
    if ((u8)Enemy_IsRunByThisMachine(t) == 0) {
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->timer1 = D_0023B3D0[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
        return 1;
    }
    return 0;
}

/* Whether player p is hidden from t (Thing_IsPlayerHidden).
   Both games. */
s8 func_006D4040(Thing *t, s32 p) {
    return Thing_IsPlayerHidden(t, (s8)p);
}

#ifdef VERSION_F1
extern DrawObjFull *D_0023C024;   /* who hit it last */
extern u8 D_0023B3A8;
extern void (*gHitEffects[])(Thing *, s32);
void *Enemy_FindAttacker(Thing *t);
s16 sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(Thing *t, u8 kind);
void func_00346DE0(DrawObjFull *a, DrawObjFull *b, s16 *out);
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o);
s32 Enemy_ApplyHitDamage(Thing *t, void *src, s16 cap);
s32 Enemy_SwitchTargetToAttacker(Thing *t, u8 slot);
void Player_CountHit(DrawObjFull *o);
void EvFlag_PutAsOurs(s32 id, s32 on);
void Knockback_StartRandomPair(u8 *args, u8 *slots);
s32 func_006D4410(Thing *t);
void func_006D4330(Thing *t);

/* Takes a hit on Thanatos in its second update (Thanatos_UpdateScripted; Thanatos_TakeHit is the first one's): notes the attacker and from which eighth around it the hit came, shows the
   hit effect and takes up to 500 damage (a fifth of it, and it turns on the attacker, unless it is in its reaction
   4). In reaction 4 it ignores the hit through most of the first motion and staggers late in the second. A kill
   starts action 4 and sets event flags 0x9C and 0x9B (variant 0xB) or 0x9A; damage result 2 starts action 2/3,
   any other action 3/1. Returns 1 when it started an action.
   File 1 only. */
s32 Thanatos_TakeHitB(Thing *t) {
    s16 ang[4];
    s8 result;
    u8 phase;

    if (Enemy_IsRunByThisMachine(t) && t->unk13D == 0xB) {
        t->hp = 1;
    }
    sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(t, t->unkC2A);
    D_0023C024 = Enemy_FindAttacker(t);
    t->partner = D_0023C024;
    func_00346DE0((DrawObjFull *)t, D_0023C024, ang);
    t->hitWhere = (u16)((u32)(u16)(t->rot[1] - ang[1]) >> 13);
    t->hitWhere &= 7;
    t->hitShape = D_0023B31C[0];
    t->timer2 = 8 / gFrameStep;
    clear_class_zero_actor_d2c_word_candidate(D_0023C024);
    gHitEffects[t->hitKind](t, 0x2B);
    if (t->hitMotion != 4) {
        t->damage /= 5;
        Enemy_SwitchTargetToAttacker(t, t->unkC24);
        if (t->enemyFlags & 0x20) {
            t->tellOthers = 0x58;
        }
    }
    result = Enemy_ApplyHitDamage(t, D_0023C024, 500);
    if (t->hitMotion != 4) {
        if (result != 1) {
            return 0;
        }
    } else {
        phase = func_006D4410(t);
        if (phase == 1) {
            return 0;
        }
        if (phase == 2) {
            FIELD(t, u8, VER(0xCE8, 0xCE8)) = 0;
            FIELD(t, u8, VER(0xCFC, 0xCFC)) = 0;
            Knockback_StartRandomPair(&D_0023B3A8, (u8 *)t + ENM(0xCD8));
            return 1;
        }
    }
    if (result == 1) {
        t->noHitTimer = 0xFF;
        t->act[0] = 4;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        Player_CountHit(D_0023C024);
        if (t->unk4 != 0) {
            if (t->unk13D == 0xB) {
                EvFlag_PutAsOurs(0x9C, 1);
                EvFlag_PutAsOurs(0x9B, 1);
            } else {
                EvFlag_PutAsOurs(0x9C, 1);
                EvFlag_PutAsOurs(0x9A, 1);
            }
            return 1;
        }
        return 0;
    }
    if (result == 2) {
        func_006D4330(t);
        if (t->act[0] == 2) {
            t->enemyFlags &= ~0x20;
        }
        return 1;
    }
    t->act[0] = 3;
    t->act[1] = 1;
    t->act[2] = 0xFF;
    t->act[3] = 0;
    return 1;
}
#endif
