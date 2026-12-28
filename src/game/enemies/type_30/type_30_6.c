/* BOTH GAMES | game > enemies > type 30 > type_30_6.c */
/* GAME.BIN: two enemy motions, and how the buttons steer a character in special phases. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "vu0.h"

/* The saved action bytes of an actor's previous state (see object.h's act[]). */
typedef struct {
    u8 pad0[VER(0xBE8, 0xBFC)];
    u8 unkBE8;
    u8 unkBE9;
} SavedActionView;

extern f32 kTwoPi;

void activate_actor_animation_track_banks(DrawObjFull *o);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void select_actor_60bd20_secondary_specific_health_exit_candidate(DrawObjFull *o);
void switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(DrawObjFull *o, s32 motion);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

Vec3 D_006DADE0 = {0.0f, 0.0f, -70.0f};

Vec3 D_006DADF0 = {0.0f, 0.0f, -10.0f};

/* Plays motion 0xE, then picks the exit its health allows; coming from action 3, substate 1 or 2, it first moves by a
   fixed offset turned to its heading.
   Both games. */
void tick_offset_start(DrawObjFull *o) {
    SavedActionView *v = (SavedActionView *)o;
    Vec3 first;
    Vec3 second;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(o, 0xE);
        activate_actor_animation_track_banks(o);
        if (v->unkBE8 == 3 && v->unkBE9 == 1) {
            first = D_006DADE0;
            flvecRotY((f32 *)&first, kTwoPi * (f32)(s32)(u16)o->unk92 / 65536.0f);
            func_003404F0(o->pos, o->pos, (f32 *)&first);
            *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
        } else if (v->unkBE8 == 3 && v->unkBE9 == 2) {
            second = D_006DADF0;
            flvecRotY((f32 *)&second, kTwoPi * (f32)(s32)(u16)o->unk92 / 65536.0f);
            func_003404F0(o->pos, o->pos, (f32 *)&second);
            *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            select_actor_60bd20_secondary_specific_health_exit_candidate(o);
        }
        break;
    }
}
