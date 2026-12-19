/* BOTH GAMES | game > enemies > thanatos > thanatos_stagger_and_hold.c */
/* Thanatos Tyrant (type 43). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"
#include "object.h"
#include "script.h"
#include "vu0.h"
#include "thanatos.h"

extern s16 D_00707EBE[];
s32 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void Enemy_RunHitReaction(Thing *t, u8 kind);
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006C4410(Thing *t);

typedef struct {
    u8 pad0[0x10];
    s16 holdTimer;                      /* 0x10: hold countdown in motion 0x19 */
    u8 pad12[VER(0xC2A, 0xC47) - 0x12];
    u8 diffParam;                       /* 0xC2A: difficulty timer scale selector */
    u8 padC2B[VER(0xC36, 0xC54) - VER(0xC2B, 0xC48)];
    s8 netEvent;                        /* 0xC36: network event code */
} ThanatosStaggerView;

typedef struct {
    u8 pad0[0x824];
    u8 *bone1;                          /* 0x824: skeleton bone 1 */
} ThanatosBone1Model;

/* Plays stagger motions 0xC and 0x13, holds motion 0x19 for a difficulty-scaled duration, and recovers in 0x18. */
// src: BEHAVIOUR (action 3 staged stagger and hold)

/* Both games. */
void Thanatos_StaggerAndHold(Thing *t) {
    ThanatosStaggerView *v = (ThanatosStaggerView *)t;

    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        Enemy_RunHitReaction(t, t->kind);
    case 0xFF:
        if (D_00707EBE[0] == (u16)t->layers[0].motion) {
            if (!(t->layers[0].frame < 40.0f)) {
                t->rot[1] = t->rot[1] - 0x8000;
                flmatInit33((f32 *)(((ThanatosBone1Model *)t->model)->bone1 + 0x40));
            }
        }
        func_006C4300(t, 0xC, 0, 0.0f, 10.0f);
        clear_active_byte_zero_for_both_actor_animation_track_banks((DrawObjFull *)t);
        if (t->act[2] == 0xFF) {
            v->netEvent = 0x3E;
        }
        t->act[2] = 1;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) != 0) {
            t->act[2]++;
            func_006C4300(t, 0x13, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) != 0) {
            t->act[2]++;
            v->holdTimer = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(
                t, v->diffParam);
            func_006C4300(t, 0x19, 0, 0.0f, 10.0f);
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--v->holdTimer <= 0) {
            t->act[2]++;
            func_006C4300(t, 0x18, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 4:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            func_006C4410(t);
        }
        break;
    }
}
