// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_41_take_hit_f2.c */
#define UPSTREAM_F2_PORT 1
/* How File 2's enemy type 41 takes a hit, in both of its copies. */

#include "common.h"
#include "enemy_type_41_take_hit_f2.h"

/* Takes a hit: who did it, from which of eight sides, its effect and the damage. Goes to its death, a stagger or a hurt
   step, or just turns to who hit it. Returns 1.
   Runs when Enemy41_Update calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Enemy41_TakeHit(ActorF2 *o) {
    s16 ang[4];
    s32 r;

    Enemy_ScaleDifficultyWait((Thing *)o, o->unkC47);
    D_0024B2C0 = Enemy_FindAttacker(o);
    o->unk11C = (s32)D_0024B2C0;
    func_00346DE0(o, D_0024B2C0, ang);
    o->unkB37 = (u16)((u32)(u16)(o->rot[1] - ang[1]) >> 13);
    o->timer2 = 8 / gFrameStep;
    r = (s8)Enemy_ApplyHitDamage(o, D_0024B2C0, 1000);
    gHitEffects[o->hitKind](o, 0x29);
    clear_class_zero_actor_d2c_word_candidate(D_0024B2C0);
    switch ((s8)r) {
    case 2:
        o->act[0] = 3;
        o->act[1] = 3;
        o->act[2] = 0xFF;
        o->act[3] = 0;
        o->unkC4C = 0;
        o->noHitTimer = 0xFF;
        Enemy_SwitchTargetToAttacker(o, o->unkC41);
        break;
    case 1:
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 0xFF;
        o->act[3] = 0;
        o->noHitTimer = 0xFF;
        if ((gEventFlags[2] & 0x200000) && !(gGlobalFlags[2] & 0x200000)) {
            o->act[1] = 1;
        } else {
            if ((u8)func_00701F00(o) == 0) {
                return 1;
            }
            EvFlag_PutAsOurs(0x72, 1);
        }
        return 1;
    default:
        switch (o->hitStrength) {
        case 0:
        case 1:
            Enemy_SwitchTargetToAttacker(o, o->unkC41);
            if (o->enemyFlags & 0x20) {
                o->unkC54 = 0x58;
            }
            break;
        case 2:
            o->act[0] = 3;
            o->act[1] = 2;
            o->act[2] = 0xFF;
            o->act[3] = 0;
            Enemy_SwitchTargetToAttacker(o, o->unkC41);
            break;
        }
        if (D_0071A128[0] == o->unk1F2 && o->motionTracks >= 60.0f) {
            o->rot[1] ^= -0x8000;
        }
        return 1;
    }
    return 1;
}

/* Enemy41_TakeHit of the other copy, which sets one of two event flags when it dies, by its kind.
   Runs when Enemy41_UpdateB calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Enemy41_TakeHitB(ActorF2 *o) {
    s16 ang[4];
    s32 r;

    Enemy_ScaleDifficultyWait((Thing *)o, o->unkC47);
    D_0024B2E8 = Enemy_FindAttacker(o);
    o->unk11C = (s32)D_0024B2E8;
    func_00346DE0(o, D_0024B2E8, ang);
    o->unkB37 = (u16)((u32)(u16)(o->rot[1] - ang[1]) >> 13);
    o->timer2 = 8 / gFrameStep;
    r = (s8)Enemy_ApplyHitDamage(o, D_0024B2E8, 1000);
    gHitEffects[o->hitKind](o, 0x29);
    clear_class_zero_actor_d2c_word_candidate(D_0024B2E8);
    switch ((s8)r) {
    case 2:
        o->act[0] = 3;
        o->act[1] = 3;
        o->act[2] = 0xFF;
        o->act[3] = 0;
        o->unkC4C = 0;
        o->noHitTimer = 0xFF;
        Enemy_SwitchTargetToAttacker(o, o->unkC41);
        break;
    case 1:
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 0xFF;
        o->act[3] = 0;
        o->noHitTimer = 0xFF;
        if ((gEventFlags[2] & 0x200000) && !(gGlobalFlags[2] & 0x200000)) {
            o->act[1] = 1;
        } else {
            if ((u8)Player_OwnsActorRoom(o) == 0) {
                return 1;
            }
            if (((u8 *)&o->unkBC0)[1] == 5 || ((u8 *)&o->unkBC0)[1] == 0xF) {
                EvFlag_PutAsOurs(0x71, 1);
            } else {
                EvFlag_PutAsOurs(0x70, 1);
            }
        }
        return 1;
    default:
        switch (o->hitStrength) {
        case 0:
        case 1:
            Enemy_SwitchTargetToAttacker(o, o->unkC41);
            if (o->enemyFlags & 0x20) {
                o->unkC54 = 0x58;
            }
            break;
        case 2:
            o->act[0] = 3;
            o->act[1] = 2;
            o->act[2] = 0xFF;
            o->act[3] = 0;
            Enemy_SwitchTargetToAttacker(o, o->unkC41);
            break;
        }
        return 1;
    }
    return 1;
}
