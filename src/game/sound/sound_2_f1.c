/* FILE 1 ONLY | game > sound > sound_2_f1.c */
/* GAME.BIN: small actor and effect routines (effect set-up, target picking, timers, state starts). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"
#include "vu0.h"
extern u32 gEventFlags[];
s32 Task_Free(void *p);
void request_bank2_sound_remapped(f32 *pos, s32 a);

Vec3 D_006DA790 = {
    8000.0f, 110.0f, 13655.0f,
};

/* Plays sound 0x73 while the flag is clear, then sound 0x74 once bit 1 of the event flags is set.
   File 1 only. */
void tick_position_sounds(DrawObjFull *o) {
    Vec3 pos = D_006DA790;

    switch (o->act[0]) {
    case 0:
        if (!(gEventFlags[0] & 2)) {
            request_bank2_sound_remapped((f32 *)&pos, 0x73);
            o->act[0]++;
        }
    case 1:
        if (gEventFlags[0] & 2) {
            request_bank2_sound_remapped((f32 *)&pos, 0x74);
            Task_Free(o);
        }
    }
}
