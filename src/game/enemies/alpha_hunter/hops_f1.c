/* FILE 1 ONLY | game > enemies > alpha hunter > hops_f1.c */
/* Alpha Hunter (type 22): backward hop, turn-and-pounce leap, and ceiling drop-in arrival. */

#include "alpha_hunter.h"

/* Hops backward (action 1, step 7) at frame 18 with speed 20 opposite its facing direction and 32 upward, falls to the
   floor, plays landing motion 5, and chooses its next target action. */
void AlphaHunter_BackHop(Thing *t) {
    f32 floorY;
    u8 kind;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 4);
        t->unk32 = 0xFF;
        break;
    case 1:
        t->unk32 = 0xFF;
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (!(t->layers[0].unk0 < 18.0f)) {
            t->act[2]++;
            t->unkCC = -(func_003400C0(t->rot[1]) * 20.0f);
            t->unkD0 = 32.0f;
            t->unkD4 = -(func_00340100(t->rot[1]) * 20.0f);
            t->unkBA5 = 1;
        }
        break;
    case 2:
        t->unkC70 = *D_006F4CD8[0]->pose;
        t->unk1AC = t->unkC70;
        t->unk1BC = t->unk1AC;
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        func_003404F0(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        if (t->unkD0 <= 0.0f) {
            t->act[2]++;
        }
        break;
    case 3:
        t->unkC70 = *D_006F4CD8[0]->pose;
        t->unk1AC = t->unkC70;
        t->unk1BC = t->unk1AC;
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        func_003404F0(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        if (!(floorY < t->pos[1])) {
            t->act[2]++;
            t->pos[1] = floorY;
            t->unkBA5 = 0;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 5);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            choose_actor_60f710_next_target_action_or_secondary_three_candidate(t);
        }
        break;
    }
}

/* Turns toward its target during motion 0x16, leaps forward at frame 18, lands once the jump arc and
   motion finish, plays recovery motion 0x17, and picks its next action. */
void AlphaHunter_TurnAndPounce(Thing *t) {
    f32 floorY;
    u8 kind;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        *(s16 *)t->unk10 = t->unkBD8 + t->rot[1];
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x16);
        t->unk32 = 0xFF;
        break;
    case 1:
        t->unk32 = 0xFF;
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        Thing_TurnBy(t, *(s16 *)t->unk10 - t->rot[1], 0x800);
        if (!(t->layers[0].unk0 < 18.0f)) {
            t->act[2]++;
            t->unkCC = func_003400C0(t->rot[1]) * 16.0f;
            t->unkD0 = 32.0f;
            t->unkD4 = func_00340100(t->rot[1]) * 16.0f;
            t->contactFlags &= ~1;
            t->unkBA5 = 1;
        }
        break;
    case 2:
        t->unkC70 = *D_006F4CD8[0]->pose;
        t->unk1AC = t->unkC70;
        t->unk1BC = t->unk1AC;
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        func_003404F0(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        if (t->unkD0 <= 0.0f) {
            t->act[2]++;
            *(s16 *)t->unk10 = 0;
        }
        break;
    case 3:
        t->unkC70 = *D_006F4CD8[0]->pose;
        t->unk1AC = t->unkC70;
        t->unk1BC = t->unk1AC;
        if (*(s16 *)t->unk10 == 0) {
            func_003404F0(t->pos, t->pos, &t->unkCC);
            t->unkD0 += D_00239E3C;
            floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
            if (!(floorY < t->pos[1])) {
                t->pos[1] = floorY;
                *(s16 *)t->unk10 = 1;
            }
        }
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0 && *(s16 *)t->unk10 != 0) {
            t->act[2]++;
            t->unkBA5 = 0;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x17);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            choose_actor_60f710_next_target_action_or_secondary_three_candidate(t);
        }
        break;
    }
}

/* Waits for its enemy set to trigger and its start delay to expire, rises upward while playing
   motion 4, leaps forward along its facing direction, and lands with motion 5. */
void AlphaHunter_RiseAndDropIn(Thing *t) {
    Vec3 step = D_006DAF18;
    f32 probe[3];
    f32 floorY;
    u8 kind;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
            t->unkC2B = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        break;
    case 1:
        if (--t->unkE <= 0) {
            t->act[2]++;
            t->visible = 1;
            t->unkE = t->unkBAC[5] * 10;
            request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(t, 4);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        t->pos[1] += 16.0f;
        if (--t->unkE <= 0) {
            t->act[2]++;
            flvecRotY(&step, D_00239E18 * (s32)(u16)t->rot[1] / 65536.0f);
            *(Vec3 *)&t->unkCC = step;
            t->unkD0 = 16.0f;
            D_0023BEC0->startY = t->pos[1];
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        func_003404F0(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        probe[0] = 0.0f;
        probe[1] = -2000.0f;
        probe[2] = 0.0f;
        func_003404F0(probe, probe, t->pos);
        if (Coll_IsLineBlocked(t->pos, probe, 0xFF, 0x81) == 1) {
            floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
            if (!(floorY < t->pos[1])) {
                t->act[2]++;
                t->unkBA5 = 0;
                t->pos[1] = floorY;
                switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 5);
            }
        } else if (!(D_0023BEC0->startY < t->pos[1])) {
            t->act[2]++;
            t->unkBA5 = 0;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 5);
        }
        break;
    case 4:
        t->unkBA5 = 0;
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(t);
        }
        break;
    }
}
