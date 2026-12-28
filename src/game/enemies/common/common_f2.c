/* FILE 2 ONLY | game > enemies > common > common_f2.c */
/* What enemies share, File 2's own copies: the dispatcher of the enemy types' motion events and the looping motion. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"

extern void (*D_00718320[])(Thing *, f32);
void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

extern unsigned char func_005DFD50[];
void Enemy32_PlayMotionEvents();
void Enemy41_PlayMotionEvents();
void Enemy_PlayWaitMotionSounds();
void GammaHunter_PlayMotionEvents();
void MotionEvents_00697BA0();
void MotionEvents_006C5480();
void MotionEvents_007102B0();
void Zombie_PlayMotionEvents();
void dispatch_actor_61c3e0_motion_primary_track_sound_crossings_candidate();
void dispatch_actor_61c3e0_secondary_motion_sound_crossings_candidate();
void dispatch_actor_6d_motion_primary_track_sound_crossings_candidate();
void dispatch_actor_6edec0_motion_timed_sounds_and_collision_events_candidate();
void dispatch_motion66_68_6e_6f_c8_c9_ca_d2_d3_d4_crossing_events_candidate();
void dispatch_motion66_audio_with_520_duplicate_marker_candidate();
void func_00557F30();
void func_0057A850();
void func_005DAAA0();
void func_005E05A0();
void func_005EA8B0();
void func_00601050();
void func_00625620();
void func_00625FE0();
void func_00631000();
void func_0065B730();
void func_0065BE00();
void func_0065C450();
void func_006AC260();
void func_006F08A0();
void func_006F2810();
void request_sound_crossings_for_fourteen_primary_clip_ids_candidate();

void (*D_00718320[72])(Enemy *, f32) = {
    (void (*)(Enemy *, f32))func_00625FE0, (void (*)(Enemy *, f32))Zombie_PlayMotionEvents,
    (void (*)(Enemy *, f32))func_00625620, NULL,
    (void (*)(Enemy *, f32))dispatch_motion66_audio_with_520_duplicate_marker_candidate,
    (void (*)(Enemy *, f32))request_sound_crossings_for_fourteen_primary_clip_ids_candidate,
    (void (*)(Enemy *, f32))func_006AC260,
    (void (*)(Enemy *, f32))dispatch_actor_6d_motion_primary_track_sound_crossings_candidate, NULL, NULL, NULL, NULL,
    (void (*)(Enemy *, f32))func_00557F30, (void (*)(Enemy *, f32))func_005DAAA0, NULL, NULL,
    (void (*)(Enemy *, f32))func_00601050, NULL, (void (*)(Enemy *, f32))func_0065BE00,
    (void (*)(Enemy *, f32))dispatch_motion66_68_6e_6f_c8_c9_ca_d2_d3_d4_crossing_events_candidate,
    (void (*)(Enemy *, f32))dispatch_actor_61c3e0_motion_primary_track_sound_crossings_candidate, NULL,
    (void (*)(Enemy *, f32))func_005E05A0, (void (*)(Enemy *, f32))GammaHunter_PlayMotionEvents, NULL, NULL, NULL,
    NULL, NULL, (void (*)(Enemy *, f32))func_0065B730,
    (void (*)(Enemy *, f32))dispatch_actor_61c3e0_secondary_motion_sound_crossings_candidate, NULL,
    (void (*)(Enemy *, f32))Enemy32_PlayMotionEvents, (void (*)(Enemy *, f32))MotionEvents_00697BA0,
    (void (*)(Enemy *, f32))Enemy_PlayWaitMotionSounds, (void (*)(Enemy *, f32))func_0057A850,
    (void (*)(Enemy *, f32))func_00631000, NULL, NULL, NULL, NULL, (void (*)(Enemy *, f32))Enemy41_PlayMotionEvents,
    NULL, (void (*)(Enemy *, f32))MotionEvents_006C5480, (void (*)(Enemy *, f32))MotionEvents_007102B0,
    (void (*)(Enemy *, f32))func_005DFD50, NULL, NULL, (void (*)(Enemy *, f32))func_006F08A0,
    (void (*)(Enemy *, f32))func_006F2810, NULL, NULL, NULL, NULL, NULL, (void (*)(Enemy *, f32))func_005EA8B0, NULL,
    NULL, NULL, (void (*)(Enemy *, f32))dispatch_actor_6edec0_motion_timed_sounds_and_collision_events_candidate,
    NULL, NULL, NULL, NULL, (void (*)(Enemy *, f32))func_0065C450, (void (*)(Enemy *, f32))func_00625620, NULL, NULL,
    NULL, NULL, NULL, NULL,
};

/* Runs the callback for a visible object's kind, if the kind has one.
   File 2 only. */
void Enemy_RunMotionEvents(Thing *t, f32 speed) {
    void (*f)(Thing *, f32);

    if (t->visible != 0) {
        f = D_00718320[t->kind];
        if (f != NULL) {
            f(t, speed);
        }
    }
}

/* Starts motion 0x64 on all tracks in its first phase and steps the animation in its second.
   File 2 only. */
void Enemy_PlayLoopingMotion(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(o, 0x64, 0.0f, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}
