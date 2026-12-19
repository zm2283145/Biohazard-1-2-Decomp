/* BOTH GAMES | game > enemies > rusted rods > rusted_rods_fall_and_strike.c */
/* Cluster of rusted steel rods (type 56). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "job.h"
#include "shot.h"
#include "gamedecl.h"
#include "zone.h"
#include "effect.h"
#include "options.h"
#include "camera.h"
#include "talkcond.h"
#include "rusted_rods.h"

/* match: s32 avoids sign shifts on RustedRods_FallAndStrike */
s32 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

/* Enters action 4 when Queen Leech does, or switches to and advances the rod motion matching Queen Leech's frame.
   Both games. */
void RustedRods_SyncMotion(DrawObjFull *o) {
    Thing *t = (Thing *)o;

    if (D_0023BE58->act[0] == 4) {
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
    }
    switch ((u8)func_0055F500(o)) {
    case 0:
        if (o->motionTracks[0].motion != 0x64) {
            initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(o, 0, 10, 0.0f);
            activate_actor_animation_track_banks(o);
            return;
        }
        break;
    case 2:
        if (o->motionTracks[0].motion != 0x71) {
            initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(o, 2, 10, 0.0f);
            activate_actor_animation_track_banks(o);
            return;
        }
        break;
    case 3:
        if (o->motionTracks[0].motion != 0x6F) {
            initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(o, 3, 10, 0.0f);
            activate_actor_animation_track_banks(o);
            return;
        }
        break;
    case 4:
        if (o->motionTracks[0].motion != 0x70) {
            initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(o, 4, 0, 0.0f);
            activate_actor_animation_track_banks(o);
            return;
        }
        break;
    case 5:
        if (o->motionTracks[0].motion != 0x72) {
            initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(o, 5, 0, 0.0f);
            activate_actor_animation_track_banks(o);
            return;
        }
        break;
    }
    tick_actor_animation_tracks_candidate(o, gEnemySpeeds[t->speedRow].speed);
}

/* Counts down, drops a visible rod cluster with hit collision 0x48 and landing sound while Queen Leech stays in phase
   1, then hides it again in action 3.
   Both games. */
void RustedRods_FallAndStrike(DrawObjFull *o) {
    RodsCluster *v = (RodsCluster *)o;
    RodsCluster *owner = (RodsCluster *)D_0023BE58;

    if (owner->step3Phase != 1 || D_0023BE58->act[0] == 4) {
        o->act[0] = 3;
        o->visible = 0;
        o->contactFlags |= 1;
        return;
    }
    switch (o->act[2]) {
    case 0xFF:
        o->act[2] = 0;
        /* fall through */
    case 0:
        o->act[2] = 1;
        o->timer0 = 60 / gFrameStep;
        v->step = 0;
        break;
    case 1:
        if (--o->timer0 <= 0) {
            o->act[2]++;
            o->visible = 1;
            initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(o, 1, 0, 0.0f);
            v->step = 1;
            v->timer = 10 / gFrameStep;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (crossing_gated_collision_flag_and_descriptor_update_candidate(2, o, 0, 0x48, 1.0f) != 0) {
            o->act[2]++;
        }
        break;
    case 3:
        Enemy_PlayVariedSoundAtFrame(4, o, 0, 1, 1.0f);
        if (tick_actor_animation_tracks_candidate(o, 1.0f) != 0) {
            o->act[0] = 3;
            o->visible = 0;
            o->contactFlags |= 1;
        }
        break;
    }
    RustedRods_SpawnLandingEffect((LandingFx *)o);
}
