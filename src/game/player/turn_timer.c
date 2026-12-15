/* BOTH GAMES | game > player > turn_timer.c */
/* Time the turns of a walking actor. */

#include "common.h"
#include "enemy.h"
#include "ver.h"

typedef struct {
    u8 pad0[0xC];
    s16 duration;
    s16 turnTimer;
    s16 sharpTurn;
} TurnView;

extern u8 D_0023BF7C;
extern f32 D_006F4DC0[][3];

u16 random_number(s32 n);
void blend_motion_when_requested_differs_but_write_current_id_to520_candidate(Enemy *t, s32 motion);
void activate_actor_animation_track_banks(Enemy *t);
s8 tick_actor_animation_tracks_candidate(Enemy *t, f32 speed);

/* While parts2[0x2C] is set, start a sharp turn as soon as the last one ends. */
void func_00691D90(Enemy *t) {
    TurnView *v = (TurnView *)t;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        v->duration = (random_number(1) % 180 + 120) / D_0023BF7C;
        v->turnTimer = (random_number(1) % 30 + 30) / D_0023BF7C;
        v->sharpTurn = 0;
        blend_motion_when_requested_differs_but_write_current_id_to520_candidate(t, 0x66);
        activate_actor_animation_track_banks(t);
        t->unk9A = 0;
        if (t->parts2[0x2C]) {
            v->turnTimer = 0;
        }
        break;
    case 1:
        if (--v->duration < 0) {
            t->act[1] = 0;
            t->act[2] = 0;
        }
        if (!v->sharpTurn && t->parts2[0x2C]) {
            v->turnTimer = 0;
        }
        if (--v->turnTimer < 0) {
            if (t->parts2[0x2C]) {
                t->unk9A = random_number(1) ? 0x800 : -0x800;
                v->turnTimer = 30 / D_0023BF7C;
                v->sharpTurn = 1;
            } else {
                t->unk9A = ((random_number(1) & 0x1FF) - 0xFF) * 4;
                v->turnTimer = (random_number(1) % 60 + 60) / D_0023BF7C;
                v->sharpTurn = 0;
            }
        }
        t->rot[1] += t->unk9A;
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1][0]);
        break;
    }
}
