/* FILE 2 ONLY | game > enemies > giant spider > giant_spider_6_f2.c */
#include "common.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "gamedecl.h"

void activate_actor_animation_track_banks(Thing *t);
void func_0057CC60(Thing *t, s32 motion, f32 start, f32 blend);

/* Starts motion 0x14, 0x15 or 0 by the actor's action. */
void func_006B1420(Thing *t) {
    f32 z = 0.0f;

    if (t->act[0] == 4) {
        if (t->act[1] == 2) {
            func_0057CC60(t, 0x15, z, z);
        } else {
            func_0057CC60(t, 0x14, z, z);
        }
    } else {
        func_0057CC60(t, 0, z, z);
    }
    activate_actor_animation_track_banks(t);
}
