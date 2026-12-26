// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > pair_turn_bone_by_timer_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How two characters of different size hold each other in File 2. */

#include "common.h"
#include "pair_turn_bone_by_timer_f2.h"
#include "enums/actor_type.h"

/* Turns a bone while two of different size hold each other, less and less as the timer runs out.
   File 2 only. */
void Pair_TurnBoneByTimer(DrawObjFull *o) {
    DrawObjFull *other = Char_GetLinked(o);
    s16 turn[4];

    turn[0] = 0;
    turn[1] = 0;
    turn[2] = 0;
    if ((s16)(s32)o->timer0) {
        if ((s16)(s32)o->timer0 > (gOptions.halfRate ? 60 : 120)) {
            o->timer0 = gOptions.halfRate ? 60 : 120;
        }
        o->timer0--;
    }
    if (((PairView *)o)->bodyKind == 0 && ((PairView *)other)->bodyKind == 1) {
        turn[2] = (s16)(0.5f + 65536.0f * (360.0f - 15.0f / ((s16)(s32)o->timer0 ? (s16)(s32)o->timer0 : 1)) / 360.0f);
        Model_SetPartRotation(o, 13, turn);
    } else if (((PairView *)o)->bodyKind == 1 && ((PairView *)other)->bodyKind == 0) {
        if (other->type != ACTOR_TYPE_NPC || ((PairView *)other)->layerBusy != 0x1D) {
            turn[1] = (s16)(0.5f + 65536.0f * (31.0f / ((s16)(s32)o->timer0 ? (s16)(s32)o->timer0 : 1)) / 360.0f);
            Model_SetPartRotation(o, 13, turn);
        }
    } else if (!(o->scale[1] < 1.05f) && other->scale[1] < 1.05f) {
        turn[2] = (s16)(0.5f + 65536.0f * (360.0f - 15.0f / ((s16)(s32)o->timer0 ? (s16)(s32)o->timer0 : 1)) / 360.0f);
        Model_SetPartRotation(o, 13, turn);
    }
}
