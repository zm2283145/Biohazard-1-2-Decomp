// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 1 ONLY | game > enemies > tentacle tip > actions_f1.c */
/* Item-seeking crawl and pool surface height checks for the File 1 severed tentacle tip (type 55). */

#include "tentacle_tip.h"

/* Crawls in motion 2 toward the nearest room item, updating its target item if a closer one appears, and enters step 8
   once within 20 units (or falls back to target selection if no item remains). */
void TentacleTip_SeekItem(Thing *t) {
    u8 pick;
    f32 dx;
    f32 dz;
    f32 dist;
    s16 ang;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(t, 2, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        t->pickup = t->act[3];
        t->goalPosVec = *(Vec3 *)D_003967D8[t->pickup];
        break;
    case 1:
        pick = ItemObj_FindNearestPickup(t->pos, t->goalPos);
        if (pick == 0) {
            t->act[2]++;
            break;
        }
        if (t->pickup != pick) {
            t->pickup = pick;
            t->goalPosVec = *(Vec3 *)D_003967D8[pick];
        }
        dx = t->goalPos[0] - t->pos[0];
        dz = t->goalPos[2] - t->pos[2];
        dist = func_00341860(dx * dx + dz * dz);
        ang = func_00346C50(t->pos, t->goalPos) - t->rot[1];
        if (dist < 20.0f) {
            set_variant_f_action_state_and_initialize_counters_candidate(t, 1, 8);
            t->act[3] = t->pickup;
        } else {
            t->rot[1] += S16_ClampAbs(ang, t->turnSpeed);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, D_006F4DC0[t->speedRow][1]);
        break;
    case 2:
        if (--t->timer1 < 0) {
            choose_variant_f_target_action_or_turn_from_relationship_candidate(t);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, D_006F4DC0[t->speedRow][1]);
        break;
    }
}

/* In scenario 0x1C, rooms 0x1D and 0x21, keeps the tentacle tip riding 3 units below a kind 0x81 water surface without
   a shadow, or restores its floor height and shadow when over dry ground. */
void TentacleTip_CheckPoolFloor(Thing *t) {
    Vec3 probe;
    u8 kind;

    if (D_003065AA[0] != 0x1C) {
        return;
    }
    if (D_003065AA[1] != 0x1D && D_003065AA[1] != 0x21) {
        return;
    }
    probe = *(Vec3 *)t->pos;
    probe.y += 200.0f;
    probe.y = Coll_GetFloorHeight(&probe.x, &kind, 0x81) - 3.0f;
    if (kind == 0x81 && probe.y > t->floorY) {
        t->inWater = 1;
        t->noFloor = 1;
        t->floorY = probe.y;
        t->castsShadow = 0;
        if (t->pos[1] < probe.y) {
            t->pos[1] = probe.y;
        }
        if (t->act[0] == 2 || t->act[0] == 5 || (t->act[0] == 4 && t->act[1] == 2)) {
            return;
        }
        t->pos[1] = probe.y;
    } else {
        t->inWater = 0;
        probe.y = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        if (kind != 0xFF && probe.y - t->pos[1] < 100.0f) {
            t->floorY = probe.y;
        }
        t->castsShadow = 1;
    }
}
