/* BOTH GAMES | game > player > player_18.c */
/* Player. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"
#include "enemy_ai.h"



typedef struct {
    f32 v[4];
} Quad;
extern Quad *D_0023B028;
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s32 motion, f32 start, f32 blend);

#ifdef VERSION_F2
void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(Thing *t, s32 motion, f32 start, f32 blend);
#endif

void blend_motion_when_requested_differs_but_write_current_id_to520_candidate(Thing *t, s32 motion);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

/* Shows the actor, sets its start values and starts idle motion 0x64.
   Both games. */
void initialize_actor_parity_idle_motion64(Thing *t) {
    Quad *p;

    t->act[0]++;
    t->visible = 1;
    t->castsShadow = 0;
    t->moveScale = 1.0f;
    FIELD(t, s8, VER(0xC80, 0xC9C)) = 0;
    p = D_0023B028;
    FIELD(t, Quad, VER(0xC70, 0xC8C)) = *p;
    FIELD(t, Quad, 0x1AC) = FIELD(t, Quad, VER(0xC70, 0xC8C));
    FIELD(t, Quad, 0x1BC) = FIELD(t, Quad, 0x1AC);
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
#ifdef VERSION_F2
    select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(t, 0x64, 0.0f, 0.0f);
#else
    configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0x64, 0.0f, 0.0f);
#endif
    activate_actor_animation_track_banks((DrawObjFull *)t);
}

/* Plays a random idle motion with a random wait and puts the actor in substate 1 when the longer timer ends.
   Both games. */
void func_00691C40(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->timer0 = (random_number(1) % 180 + 0x78) / gFrameStep;
    case 1:
        t->act[2] = 2;
        t->timer1 = (random_number(1) % 60 + 0x3C) / gFrameStep;
        blend_motion_when_requested_differs_but_write_current_id_to520_candidate(t, (random_number(1) & 1) + 0x64);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 2:
        if (--t->timer0 < 0) {
            t->act[1] = 1;
            t->act[2] = 0;
        }
        if (--t->timer1 < 0) {
            t->act[2] = 1;
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* The actor wanders for a random time, changing its turning speed now and then and turning sharply while it touches
   a wall.
   Both games. */
void Actor_WanderRandomly(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->timer0 = (random_number(1) % 180 + 120) / gFrameStep;
        t->timer1 = (random_number(1) % 30 + 30) / gFrameStep;
        t->timer2 = 0;
        blend_motion_when_requested_differs_but_write_current_id_to520_candidate(t, 0x66);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        t->spin[1] = 0;
        if (t->wallFlags) {
            t->timer1 = 0;
        }
        break;
    case 1:
        if (--t->timer0 < 0) {
            t->act[1] = 0;
            t->act[2] = 0;
        }
        if (!t->timer2 && t->wallFlags) {
            t->timer1 = 0;
        }
        if (--t->timer1 < 0) {
            if (t->wallFlags) {
                t->spin[1] = random_number(1) ? 0x800 : -0x800;
                t->timer1 = 30 / gFrameStep;
                t->timer2 = 1;
            } else {
                t->spin[1] = ((random_number(1) & 0x1FF) - 0xFF) * 4;
                t->timer1 = (random_number(1) % 60 + 60) / gFrameStep;
                t->timer2 = 0;
            }
        }
        t->rot[1] += t->spin[1];
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow][0]);
        break;
    }
}
