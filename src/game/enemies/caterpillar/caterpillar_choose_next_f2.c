// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > caterpillar > caterpillar_choose_next_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's giant caterpillar: what it does next. */

#include "common.h"
#include "enums/act_caterpillar.h"
#include "caterpillar_choose_next_f2.h"

/* Gives it its shapes back and has it choose: going away when it lost much health, an attack to the side its target is
   on, or the next move of its pattern.
   Runs when Caterpillar_AttackDouble, Caterpillar_AttackSingle, Caterpillar_ChaseTarget and 15 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Caterpillar_ChooseNextF2(ActorF2 *o, s32 how) {
    u16 side;

    o->unkD83 = 0;
    ((CaterpillarWait *)o)->unkD6E = 0;
    o->unkC4C = 0;
    o->contactFlags |= 1;
    o->shadowDef = D_249FA0[o->def];
    o->hitShape = D_249FA8[o->def];
    *(FourFloats *)o->unkC8C = *D_007350C4[0][o->def];
    *(FourFloats *)o->sphere = *(FourFloats *)o->unkC8C;
    *(FourFloats *)o->prevSphere = *(FourFloats *)o->sphere;
    o->unkD70 = 0;
    if (Caterpillar_IsRoomOwner(o) != 0 && o->def == 0 && o->unkD85 == 0 && o->hp < o->unkD7A) {
        o->unkD7A = o->hp - 0x4B0;
        if (o->unkD7A < 0) {
            o->unkD7A = 0;
        }
        if (Caterpillar_SetGoalToNearestNode(o, o->unkD87) != 0) {
            o->act[0] = CATERPILLAR_ACT_RUN_MOVE_ACTION_F2;
            o->act[1] = 6;
            o->act[2] = 0xFF;
            o->act[3] = 0;
            return;
        }
    }
    if (Caterpillar_TryCloseAttack(o) != 0) {
        return;
    }
    side = Caterpillar_FindPlayerToCatch(o);
    if (side == 0xFFFF) {
        o->act[0] = CATERPILLAR_ACT_ATTACK;
        o->act[1] = 3;
        o->act[2] = 0xFF;
        o->act[3] = 0;
        return;
    }
    if (side & 0x8000) {
        o->act[0] = CATERPILLAR_ACT_ATTACK;
        o->act[1] = 0;
        o->act[2] = 0xFF;
        o->act[3] = 0;
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        D_0024B1F8 = random_number(1) & 0xF;
        if (D_0024B1F8 < 4) {
            D_0024B1F8 = 5;
        } else {
            D_0024B1F8 = 0;
        }
        if (side & 1) {
            o->act[1] = D_0024B1F8;
        } else {
            o->act[1] = D_0024B1F8 + 1;
        }
        return;
    }
    if ((u8)Caterpillar_IsRoomOwner(o) != 0 && o->unkD7E == 0) {
        o->rot[1] ^= -0x8000;
        if (Enemy_GetSideInView(o, D_0024B1F4, 0x8000, 0x16, 250.0f) != 0) {
            o->rot[1] ^= -0x8000;
            D_0024B1F8 = random_number(1) & 1;
            o->act[0] = CATERPILLAR_ACT_ATTACK;
            o->act[2] = 0xFF;
            o->act[3] = 0;
            if (side & 1) {
                o->act[1] = 7;
            } else {
                o->act[1] = 8;
            }
            return;
        }
        o->rot[1] ^= -0x8000;
    }
    Caterpillar_ChoosePatternMove(o, how);
}
