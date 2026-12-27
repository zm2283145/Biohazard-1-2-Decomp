/* BOTH GAMES | game > talk > conditions > pack_actor_health_status.c */
/* GAME.BIN (File 1): actor update, setup and wall probe routines. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"

/* The member of an actor that object.h does not name yet: the counter at 0xD14. */
typedef struct {
    u8 pad0[CHR_VER(0xD14, 0xD18)];   /* the counter is at 0xD18 in File 2 */
    u16 counter;
} CounterView;

/* Adds the health band to a status class: nothing under 2 percent, then 3, 6 or 9 from 2, 20 and 50 percent. */
static inline s32 AddHealthBand(s32 result, s32 percent) {
    if (percent < 2) {
        return result;
    } else if (percent < 20) {
        return result + 3;
    } else if (percent < 50) {
        return result + 6;
    }
    return result + 9;
}

/* Packs the actor's counter class (thresholds 300 and 700), health class (thresholds 2, 20 and
   50) and status bits into one value.
   Both games. */
s32 pack_actor_health_d14_and_ba0_status_with_thresholds_three_hundred_seven_hundred_candidate(DrawObjFull *o);
s32 pack_actor_health_d14_and_ba0_status_with_thresholds_three_hundred_seven_hundred_candidate(DrawObjFull *o) {
    CounterView *v = (CounterView *)o;
    s32 result;
    s32 percent = 100.0f * ((f32)o->hp / (f32)o->maxHp);

    if (v->counter < 300) {
        result = 0;
    } else if (v->counter < 700) {
        result = 1;
    } else {
        result = 2;
    }
    result = AddHealthBand(result, percent);
    if (o->status & 1) {
        return result | 0x10;
    }
    if (o->status & 2) {
        result |= 0x20;
    }
    return result;
}
