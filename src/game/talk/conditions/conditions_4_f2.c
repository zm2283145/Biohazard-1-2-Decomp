/* FILE 2 ONLY | game > talk > conditions > conditions_4_f2.c */
/* Conditions that decide which line or event is allowed. */

#include "common.h"
#include "object.h"
#include "talkcond.h"
#include "game.h"
#include "item.h"
#include "effect.h"
#include "actor_f2.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"
#include "gamecond.h"
#include "rwork.h"

extern DrawObjFull gPlayers[];

/* Talk condition: compares the number of other characters in the game with val, as `not` says.
   File 2 only. */
s32 func_005CB7D0(TalkCond *c) {
    u8 mine = gGamePlayerNo[0];
    u8 n = 0;
    u8 i;

    for (i = 0; i < 8; i++) {
        if (gPlayers[i].active != 0 && gPlayers[i].kind != mine) {
            n++;
        }
    }
    switch (c->not) {
    case 0:
        return n == c->val;
    case 1:
        return n != c->val;
    case 2:
        return n < c->val;
    case 3:
        return n > c->val;
    case 4:
        return n <= c->val;
    case 5:
        return n >= c->val;
    default:
        return 0;
    }
}

/* Talk condition: whether the distance to another character in the speaker's room compares with 800 units as `not`
   says; the other way round when val is 0.
   File 2 only. */
s32 func_005CCA80(TalkCond *c, DrawObjFull *me) {
    DrawObjFull *p;
    s32 i;
    s32 found;
    f32 dx;
    f32 dz;
    f32 d;

    p = gPlayers;
    found = 0;
    for (i = 0; i < 8; i++, p++) {
        if ((p->active & p->visible) && p != me && me->room == p->room) {
            dx = p->pos[0] - me->pos[0];
            dz = p->pos[2] - me->pos[2];
            d = Math_SafeSqrt(dx * dx + dz * dz);
            switch (c->not) {
            case 0:
                if (d <= 800.0f) {
                    found = 1;
                }
                break;
            case 1:
                if (!(d <= 800.0f)) {
                    found = 1;
                }
                break;
            case 2:
                if (d < 800.0f) {
                    found = 1;
                }
                break;
            case 3:
                if (!(d <= 800.0f)) {
                    found = 1;
                }
                break;
            case 4:
                if (d <= 800.0f) {
                    found = 1;
                }
                break;
            case 5:
                if (!(d < 800.0f)) {
                    found = 1;
                }
                break;
            }
        }
    }
    if (c->val == 0) {
        return !found;
    }
    return found != 0;
}

/* Talk condition: whether the distance to another character in the speaker's room compares with 200 units as `not`
   says; the other way round when val is 0.
   File 2 only. */
s32 func_005CCC30(TalkCond *c, DrawObjFull *me) {
    DrawObjFull *p;
    s32 i;
    s32 found;
    f32 dx;
    f32 dz;
    f32 d;

    p = gPlayers;
    found = 0;
    for (i = 0; i < 8; i++, p++) {
        if ((p->active & p->visible) && p != me && me->room == p->room) {
            dx = p->pos[0] - me->pos[0];
            dz = p->pos[2] - me->pos[2];
            d = Math_SafeSqrt(dx * dx + dz * dz);
            switch (c->not) {
            case 0:
                if (d <= 200.0f) {
                    found = 1;
                }
                break;
            case 1:
                if (!(d <= 200.0f)) {
                    found = 1;
                }
                break;
            case 2:
                if (d < 200.0f) {
                    found = 1;
                }
                break;
            case 3:
                if (!(d <= 200.0f)) {
                    found = 1;
                }
                break;
            case 4:
                if (d <= 200.0f) {
                    found = 1;
                }
                break;
            case 5:
                if (!(d < 200.0f)) {
                    found = 1;
                }
                break;
            }
        }
    }
    if (c->val == 0) {
        return !found;
    }
    return found != 0;
}
#ifdef NON_MATCHING /* branch layout: the original's empty first arm becomes a jump to the flag test with its load in the delay slot; 27 words off */

/* Packs the actor's health class (the 0xD18 counter in thresholds of 300 and 700, then its health percentage in thresholds of 2, 20 and 50) and its two status bits into one value.
   File 2 only. */
s32 pack_actor_health_d14_and_ba0_status_with_thresholds_three_hundred_seven_hundred_candidate(ActorD *a) {
    s32 result;
    s32 percent = 100.0f * ((f32)a->hp / (f32)a->maxHp);

    if (*(u16 *)a->unkD18 < 300) {
        result = 0;
    } else if (*(u16 *)a->unkD18 < 700) {
        result = 1;
    } else {
        result = 2;
    }
    if (percent < 2) {
    } else if (percent < 20) {
        result += 3;
    } else if (percent < 50) {
        result += 6;
    } else {
        result += 9;
    }
    if (a->unkBB8.word & 1) {
        result |= 0x10;
    } else if (a->unkBB8.word & 2) {
        result |= 0x20;
    }
    return result;
}
#endif
