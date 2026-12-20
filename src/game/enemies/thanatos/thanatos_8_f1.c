/* FILE 1 ONLY | game > enemies > thanatos > thanatos_8_f1.c */
/* Thanatos Tyrant (type 43). */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "gamedecl.h"

s32 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

typedef struct {
    u8 pad0[0xD50];
    s16 timer; /* 0xD50 */
} V6C0A30;

extern s8 D_0023BFFC;
extern u8 gFrameStep;
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006C4410(Thing *t);
s32 func_006C0BE0(Thing *t);
s32 func_006C4EE0(Thing *t);

extern u8 *D_0023BFF4;
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
extern void (*D_00707B10[])(Thing *t);
void PlayerFlag_Put(s32 id, s32 on, u8 player);

/* Plays the actor's current motion, waits out its timer and the end of the animation, then branches on the result of
   func_006C0BE0: starts the follow-up action 8, arms the 0xD50 timer, or hands over.
   File 1 only. */
void Thanatos_WaitStep(Thing *t) {
    V6C0A30 *v = (V6C0A30 *)t;

    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        func_006C4300(t, t->act[1], 0, 0.0f, 20.0f);
        t->tellOthers = 0x3D;
        break;
    case 0:
        t->act[2] = 1;
        func_006C4300(t, t->act[1], 0, 0.0f, 20.0f);
        break;
    case 1:
        D_0023BFFC = tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            if (D_0023BFFC != 0) {
                func_006C4410(t);
            } else {
                t->act[2]++;
            }
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) != 0) {
            switch (func_006C0BE0(t) & 0xFF) {
            case 1:
                t->act[0] = 8;
                t->act[1] = 0;
                t->act[2] = 0xFF;
                t->act[3] = 0;
                break;
            case 2:
            case 3:
                v->timer = 0x12C / gFrameStep;
                if (func_006C4EE0(t) != 0) {
                    t->act[0] = 1;
                    t->act[1] = 4;
                    t->act[2] = 0xFF;
                    t->act[3] = 0;
                }
                break;
            default:
                func_006C4410(t);
                break;
            }
        }
        break;
    }
}

/* Runs the handler for the actor's sub-action and sets player flag 0x50.
   File 1 only. */
void Thanatos_Attack(Thing *t) {
    D_00707B10[t->act[1]](t);
    PlayerFlag_Put(0x50, 1, 0);
}

/* Tells whether something blocks the line from the actor to its current target (D_0023BFF4).
   File 1 only. */
s32 Thanatos_IsPathToTargetBlocked(u8 *o) {
    s32 hit;

    return Coll_IsBlockedOnGrid0((f32 *)(o + 0x38), (f32 *)(D_0023BFF4 + 0x38), 0x20FFFF, 0, &hit) != 0;
}
