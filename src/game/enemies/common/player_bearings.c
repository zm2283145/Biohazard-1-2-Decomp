/* BOTH GAMES | game > enemies > common > player_bearings.c */
/* What enemies share: which way a player is from an object, and whether the object is hidden from that player. */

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

/* The direction from thing o to player k relative to its heading, or to its own target angle when its override flag is
   set.
   Both games. */
u16 Enemy_GetPlayerAngleOrOverride(DrawObjFull *o, s8 k) {
    if (o == NULL) {
        return 0;
    }
    if (FIELD(o, u32, CHR_VER(0xC94, 0xCB0)) & 0x80) {
        return FIELD(o, u16, CHR_VER(0xBD8, 0xBF4));
    }
    return (u16)gPlayerRelations[k & 3][o->index].angle + 0x7FFF + 1 - o->unk92;
}

/* Whether thing o is hidden from player k; 0 for no thing or one with flag 0x10.
   Both games. */
u8 Enemy_IsHiddenFromPlayer(DrawObjFull *o, s8 k) {
    if (o == NULL) {
        return 0;
    }
    if (FIELD(o, u32, CHR_VER(0xC94, 0xCB0)) & 0x10) {
        return 0;
    }
    return gPlayerRelations[k & 3][o->index].hidden;
}

/* NOT USED BY FILE 2: its own is in game/enemies/common/common_f2.c. */
/* Starts motion 0x64 and keeps it running.
   File 1 only. */
void Enemy_PlayLoopingMotion(DrawObjFull *o) {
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
