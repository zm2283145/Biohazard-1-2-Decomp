/* File 2 game overlay: functions rebuilt byte-exact from the original code (the room item file loader, sphere overlap, the actor 6C5480 motion events and small helpers). */
#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "actorm.h"
#include "item.h"
#include "effect.h"
#include "game.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "options.h"
#include "motionm.h"

extern char D_00751510[];
extern char D_00751520[];
extern f32 D_249320;
extern char D_007514D0[];

/* Loads the room's item data file (by the image decoder in mode 0, from the scenario archive otherwise) and hands its three
   tables (item types, item spots, property rows) to their loaders when present. */
void Item_LoadRoomFile(u16 room) {
    char name[0x40];
    void *buffer = (void *)D_00306590.unk4C;
    s32 *header;

    if (D_00306590.unk17 == 0) {
        sprintf(name, D_00751510, D_007514D0, room);
        if (gfx_decode_image_dispatch(name, buffer, 1, 0) == 0) {
            return;
        }
    } else {
        sprintf(name, D_00751520, room);
        if (load_current_scenario_member_by_name(name, buffer) == 0) {
            return;
        }
    }
    header = (s32 *)D_00306590.unk60;
    if (header[0] != 0 && header[1] != 0) {
        Item_LoadTypes((s32 *)((u8 *)header + header[0]));
    }
    if (header[2] != 0 && header[3] != 0) {
        Item_LoadSpots((s32 *)(D_00306590.unk60 + header[2]));
    }
    if (header[4] != 0 && header[5] != 0) {
        copy_counted_resource_property_rows((s32 *)(D_00306590.unk60 + header[4]));
    }
}

/* Tests two spheres: when they overlap, writes the vector that pushes sphere A out of sphere B (zero when the centres coincide) and returns 1. */
s32 resolve_sphere_overlap(const f32 *centerA, const f32 *centerB, f32 radiusA, f32 radiusB, f32 *out) {
    f32 away[3];
    f32 distance = flvecCalcDistance(centerA, centerB);
    f32 reach = radiusA + radiusB;
    s32 result = 0;

    if (distance <= reach) {
        if (distance > D_249320) {
            func_00340560(away, centerA, centerB);
            func_003405D0(out, away, (reach - distance) / distance);
        } else {
            out[2] = 0.0f;
            out[1] = 0.0f;
            out[0] = 0.0f;
        }
        result = 1;
    }
    return result;
}

/* Plays the sounds and collision events of the 6F18A0 actor's motions as their listed frames pass; actors with the second behaviour flag use the 703300 actor's schedule. */
void MotionEvents_006C5480(MotionActor *t, f32 speed) {
    if (t->unkBD2 != 0) {
        dispatch_actor_703300_motion_frame_audio_and_event_crossings_candidate(t, speed);
        return;
    }
    switch ((u16)t->layers[0].frame) {
    case 0x65:
        switch (t->unk8) {
        case 9:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0x87, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x16, t, 2, 0, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x16, t, 7, 0, speed);
            break;
        }
        break;
    case 0x66:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0, t, 0x35, 0, speed);
        break;
    case 0xC8:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x2A, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x58, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x80, t, 0, 1, speed);
        break;
    case 0xC9:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x18, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x2A, t, 0, 1, speed);
        break;
    case 0xCB:
        switch (t->unk8) {
        case 9:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0x87, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x16, t, 7, 0, speed);
            break;
        case 8:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0x87, speed);
            /* falls through: the default arm runs as well */
        default:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0x6E, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x16, t, 7, 0, speed);
            break;
        }
        break;
    case 0xCD:
        break;
    case 0x12C:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x33, 1, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x20, t, 0, 0x6C, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x22, t, 7, 0, speed);
        break;
    case 0x12D:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x33, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x9A, t, 8, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0xA0, t, 0, 0x79, speed);
        break;
    case 0x136:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x24, t, 3, 0, speed);
        break;
    case 0x137:
        crossing_gated_collision_flag_and_descriptor_update_candidate(0, t, 2, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0, t, 0, 1, speed);
        break;
    case 0x138:
        crossing_gated_collision_flag_and_descriptor_update_candidate(0, t, 0, 0x89, speed);
        break;
    case 0x139:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x33, 1, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x18, t, 0, 0x82, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x1E, t, 7, 0, speed);
        break;
    case 0x190:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA, t, 0x30, 1, speed);
        break;
    case 0x191:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(6, t, 0x30, 1, speed);
        break;
    case 0x192:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(6, t, 0x30, 1, speed);
        break;
    case 0x193:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA, t, 0x30, 1, speed);
        break;
    case 0x194:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(8, t, 0x30, 1, speed);
        break;
    case 0x195:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x30, 1, speed);
        break;
    case 0x196:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0, t, 0x32, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x4A, t, 5, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xC2, t, 4, 0, speed);
        break;
    }
}

extern DrawObjFull D_00476DD0[];

/* Whether the online start byte allows the local player: any value in the byte, or the player's flag 0x8000000. */
s32 func_0058EBD0(void) {
    if (D_0048BF60.unk1E[0] != 0 || (D_00476DD0[D_0048BF60.unk1D].unkBA0 & 0x08000000)) {
        return 1;
    }
    return 0;
}

/* Whether the local player is flagged 0x4000000 or the helper above says so. */
s32 func_0058EB60(void) {
    DrawObjFull *player = &D_00476DD0[D_0048BF60.unk1D];

    if ((player->unkBA0 & 0x04000000) || func_0058EBD0() != 0) {
        return 1;
    }
    return 0;
}

void route_matching_actor_event_record(void *a);
void func_00590760(void *a);

/* Runs the room-specific setup step: room 0xF routes the actor event record, and rooms 0x1B, 0x1D and 0x1E run the second helper. */
void Room_RunSpecialStep(void *a) {
    switch (D_00306590.unk1A) {
    case 0xF:
        route_matching_actor_event_record(a);
        break;
    case 0x1B:
    case 0x1D:
    case 0x1E:
        func_00590760(a);
        break;
    }
}
