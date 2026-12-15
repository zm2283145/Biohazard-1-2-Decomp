/* BOTH GAMES | game > enemies > common > common_3.c */
/* What enemies share: distances, picking a target, getting up again. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"
#include "thing.h"
#include "options.h"
#include "room.h"
#include "talkcond.h"

void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055BC70(DrawObjFull *o, s32 motion, f32 start,
                                                                           f32 blend);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

/* The direction from thing o to player k relative to its heading, or to its own target (0xBD8) when flag 0x80 is
   set. */
u16 read_relative_target_bearing_or_actor_override_candidate(DrawObjFull *o, s8 k) {
    if (o == NULL) {
        return 0;
    }
    if (FIELD(o, u32, VER(0xC94, 0xCB0)) & 0x80) {
        return FIELD(o, u16, VER(0xBD8, 0xBF4));
    }
    return (u16)D_00385490[k & 3][o->unk6].angle + 0x7FFF + 1 - o->unk92;
}

/* Whether thing o is hidden from player k; 0 for no thing or one with flag 0x10. */
u8 read_cached_target_auxiliary_byte_unless_actor_flag10_candidate(DrawObjFull *o, s8 k) {
    if (o == NULL) {
        return 0;
    }
    if (FIELD(o, u32, VER(0xC94, 0xCB0)) & 0x10) {
        return 0;
    }
    return D_00385490[k & 3][o->unk6].hidden;
}

/* NOT USED BY FILE 2: its own is in game/enemies/common/common_f2.c. */
/* Starts motion 0x64 and keeps it running. */
void initialize_descriptor64_then_tick_animation_in_two_phases_candidate(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055BC70(o, 0x64, 0.0f, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}
