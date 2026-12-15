/* GAME.BIN (File 1 only): the held-object actor's death step. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"

extern s16 D_0023BF30;
extern DrawObjFull *D_0023BF24;
void func_00659BF0(Thing *t);
void func_00658760(Thing *t, s32 motion, s8 mode, f32 a, f32 b);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
typedef struct {
    s16 v;
    u8 pad[0x5E];
} Row60S;
extern Row60S D_0071A04C[];
void Player_CountHit(DrawObjFull *o);
void set_flag28_only_for_scenario23(s32 on);

/* Death step (act[2] 0xFF/0, then others): on entry it counts the hit, sets hp to -1, clears the per-bone flags and
   plays motion 0x13; afterwards it only runs the animation. */
void func_00657CD0(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x46;
    case 0:
        func_00659BF0(t);
        Player_CountHit(D_0023BF24);
        set_flag28_only_for_scenario23(1);
        t->act[2] = 1;
        t->unkC39 = 0;
        t->hp = -1;
        D_0071A04C[t->set].v = -1;
        for (D_0023BF30 = 0; D_0023BF30 < t->anims->per; D_0023BF30++) {
            FIELD((u8 *)t + (D_0023BF30 << 5), u8, 0x1FF) = 0;
        }
        func_00658760(t, 0x13, 0, 0.0f, 7.0f);
        break;
    default:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}
