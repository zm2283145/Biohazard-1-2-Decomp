/* FILE 1 ONLY | game > enemies > thanatos > thanatos_6_f1.c */
/* Thanatos Tyrant (type 43). Its actions are listed at the top of thanatos_f1.c. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "savedtarget.h"
#include "vu0.h"
#include "thanatos.h"

extern u8 D_0023BF7C;
extern Thing *D_0023BFF4;
extern void (*D_0023B290[2])(Thing *);
extern void (*D_00707AF8[])(Thing *);
extern s8 D_0023B2EE[8];
extern s8 D_0023B310[8];
extern s16 D_0023C000;
extern DrawObjFull D_00476DD0[];       /* the players */

s32 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
s8 gate_related_actor_admission_by_room_owner_authority_candidate(Thing *t, void *p, s32 a, s32 b, f32 c);
void func_006C4410(Thing *t);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
s32 Thing_PickTarget(Thing *t, s32 range);
void func_006C4640(Thing *t);
void func_00340560(Vec3 *out, Vec3 *a, Vec3 *b);
s32 test_actor_6f18a0_target_class_is_one(Thing *t);

/* Action 1, step 1: turns round with motion 7, then waits for a target (action 5). */
void func_006BFD40(Thing *t) {
    t->parts[33] |= 1;
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        func_006C4300(t, 7, 0, 0.0f, 10.0f);
        t->unkC36 = 0x3C;
        break;
    case 0:
        t->act[2] = 1;
        func_006C4300(t, 7, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) != 0) {
            t->act[2]++;
            FIELD(t, s16, 0xC) = 2 / D_0023BF7C;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--FIELD(t, s16, 0xC) <= 0) {
            t->act[0] = 5;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            t->rot[1] ^= -0x8000;
        }
        break;
    }
}

/* Starts action 7 (sub-step 0xFF) at the place and heading it has saved (0xD14, 0xD4C). In rooms 0x50 and 0x56 a table
   picks step 0 or 1; elsewhere it is step 0. */
void func_006C0840(Thing *t) {
    t->act[0] = 7;
    t->act[1] = 0;
    t->act[2] = 0xFF;
    t->act[3] = 0;
    switch (t->scenario) {
    case 0x50:
        if (D_0023B2EE[FIELD(t, u8, 0xD6C)] == 1) {
            t->act[1] = 0;
        } else {
            t->act[1] = 1;
        }
        break;
    case 0x56:
        if (D_0023B310[FIELD(t, u8, 0xD6C)] == 1) {
            t->act[1] = 0;
        } else {
            t->act[1] = 1;
        }
        break;
    }
    *(Vec3 *)t->pos = FIELD(t, Vec3, 0xD14);
    t->rot[1] = FIELD(t, s16, 0xD4C);
}

/* Whether its route point (unkC44) is the place saved at 0xD14. */
u8 func_006C08F0(Thing *t) {
    if (FIELD(t, f32, 0xD14) != ((f32 *)t->unkC44)[0]) {
        return 0;
    }
    if (FIELD(t, f32, 0xD18) != ((f32 *)t->unkC44)[1]) {
        return 0;
    }
    return FIELD(t, f32, 0xD1C) == ((f32 *)t->unkC44)[2];
}

/* Whether its route point (unkC44) is where to stand for the door it is heading for (0xABC). */
u8 func_006C0950(Thing *t) {
    if (FIELD(t, f32, 0xABC) != ((f32 *)t->unkC44)[0]) {
        return 0;
    }
    if (FIELD(t, f32, 0xAC0) != ((f32 *)t->unkC44)[1]) {
        return 0;
    }
    return FIELD(t, f32, 0xAC4) == ((f32 *)t->unkC44)[2];
}

/* Action 5, waiting: goes for a target as soon as it has one, else runs the function of its current step. */
void func_006C09B0(Thing *t) {
    if (Thing_PickTarget(t, 0xFA) != 0) {
        func_006C4640(t);
        return;
    }
    t->parts[33] |= 1;
    D_00707AF8[t->act[1]](t);
    PlayerFlag_Put(0x50, 1, 0);
}

#ifdef NON_MATCHING   /* 5 of 89 instructions differ: the original leaves the delay slot of the second room test empty
                         and fills that of the "behind" test */
/* Where to stand for a door, and the rest of the block. */
typedef struct {
    u8 pad0[0xABC];
    f32 unkABC[3]; /* 0xABC */
    f32 unkAC8[2]; /* 0xAC8 */
    f32 unkAD0[2]; /* 0xAD0 */
} V6C0BE0;

s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
s8 resolve_next_route_edge_pose(Thing *t, f32 *a, f32 *b, f32 *c);

/* Compares where it stands with the door it is heading for, by Thanatos_GetRoomFloorBand's band in the room. 0 when
   it is not ours to run, is in room 0x56, knows a player (over 250) or has no door to go to; 1 for the same number (and
   in any room but 0x50), 2 when the door's is higher, 3 when it is lower. */
s32 func_006C0BE0(Thing *t) {
    V6C0BE0 *v = (V6C0BE0 *)t;
    s16 i;
    s8 mine;
    s8 theirs;
    s32 result;

    if (!(test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) & 0xFF)) {
        return 0;
    }
    if (t->scenario == 0x56) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (t->unkBF8[0][i] > 0xFA) {
            return 0;
        }
    }
    if (resolve_next_route_edge_pose(t, v->unkAD0, v->unkAC8, v->unkABC) == 0) {
        return 0;
    }
    if (t->scenario == 0x56 || t->scenario == 0x50) {
    } else {
        return 1;
    }
    mine = Thanatos_GetRoomFloorBand(t->scenario, t->pos);
    theirs = Thanatos_GetRoomFloorBand(t->scenario, v->unkABC);
    if (mine == -1 || theirs == -1) {
        return 0;
    }
    if (mine == theirs) {
        return 1;
    }
    if (mine < theirs) {
        return 2;
    }
    result = 0;
    if (theirs < mine) {
        result = 3;
    }
    return result;
}
#endif

/* Action 7: runs the function of its current step, or picks another action when it has no target. */
void func_006C23B0(Thing *t) {
    Thing *target = t->target;

    D_0023BFF4 = target;
    if (target == NULL) {
        func_006C4410(t);
        return;
    }
    D_0023B290[t->act[1]](t);
    PlayerFlag_Put(0x50, 1, 0);
}

/* Which of the four players it would notice within 500 behind it (turned half round for the test), or -1. */
s8 func_006C4A00(Thing *t) {
    DrawObjFull *p = D_00476DD0;

    t->rot[1] ^= 0x8000;
    for (D_0023C000 = 0; D_0023C000 < 4; D_0023C000++) {
        if (gate_related_actor_admission_by_room_owner_authority_candidate(t, p, 0x5550, 0x14, 500.0f)) {
            t->rot[1] ^= 0x8000;
            return D_0023C000;
        }
        p++;
    }
    t->rot[1] ^= 0x8000;
    return -1;
}

/* When the saved action is 1, 5 or 6, works out the way and the turn to the saved place, and whether it is more than
   200 away. Returns 1 when it is less than 500 away. */
s32 test_actor_6f18a0_cached_target_range(Thing *t) {
    SavedTargetThing *v = (SavedTargetThing *)t;
    f32 d;

    if (test_actor_6f18a0_target_class_is_one(t) != 0) {
        func_00340560((Vec3 *)v->toTarget, (Vec3 *)v->savedPos, (Vec3 *)t->pos);
        d = flvecCalcLength((Vec3 *)v->toTarget);
        v->turnError = v->savedYaw - v->yaw;
        if (d >= 500.0f) {
            return 0;
        }
        if (d <= 200.0f) {
            v->farBand = 0;
        } else {
            v->farBand = 1;
        }
        return 1;
    }
    return 0;
}

typedef struct {
    u8 pad0[0x10];
    s16 hitStop;        /* 0x10: hit-stop frame countdown */
    u8 pad12[0x11C - 0x12];
    void *hitBy;        /* 0x11C: object that struck Thanatos */
    u8 pad120[0x140 - 0x120];
    u8 hitStage;        /* 0x140: accumulated hit response class */
    u8 hitRow;          /* 0x141: hit callback table index */
    u8 pad142[0x1E2 - 0x142];
    u16 roomId;         /* 0x1E2: current room identifier */
    f32 targetDist;     /* 0x1E4: distance to D_0023BFF4 */
    u8 pad1E8[0xB1F - 0x1E8];
    u8 hitSector;       /* 0xB1F: 45-degree hit sector around Thanatos */
    u8 padB20[0xC24 - 0xB20];
    u8 targetSlot;      /* 0xC24: cached target slot index */
    u8 padC25[0xC2A - 0xC25];
    u8 diffParam;       /* 0xC2A: difficulty timer scale selector */
    u8 padC2B[0xC36 - 0xC2B];
    u8 waitTimer;       /* 0xC36: recovery delay countdown */
    u8 padC37[0xC94 - 0xC37];
    u32 flagsC94;       /* 0xC94: Thanatos behavior flags */
} ThanatosHitView;

/* Plays motion 0x14 and turns toward D_0023BFF4 until the target enters the view cone. */
// src: BEHAVIOUR (action 6 turn and watch target)
void Thanatos_TurnAndWatchTarget(Thing *t) {
    ThanatosHitView *v = (ThanatosHitView *)t;

    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        func_006C4300(t, 0x14, 0, 0.0f, 10.0f);
        v->waitTimer = 0x3C;
        break;
    case 0:
        t->act[2] = 1;
        func_006C4300(t, 0x14, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) != 0) {
            func_006C4410(t);
            return;
        }
        break;
    }
    switch (t->act[3]) {
    case 0:
        if (!(v->targetDist < (f32)D_0023B2A8[t->act[1]])) {
            if (Thing_IsInView(t, D_0023BFF4->pos, 0x1554) == 0) {
                t->act[3] = 1;
                func_006C1270(t, (Vec3 *)D_0023BFF4->pos, D_0023B2B8[t->act[1]]);
            } else {
                t->act[3] = 99;
            }
        }
        break;
    case 1:
        if (Thing_IsInView(t, D_0023BFF4->pos, D_0023B2B0[t->act[1]]) != 0) {
            t->act[3]++;
        } else if (func_006C1150(t) != 0) {
            t->rot[1] += t->unk9A;
        }
        break;
    }
}

/* Maps a world y coordinate in room 0x50 or 0x56 to floor band 0..2, or -1 outside those bands. */
// src: BEHAVIOUR (multi-level room floor band)
s8 Thanatos_GetRoomFloorBand(u16 scenario, f32 *pos) {
    switch (scenario) {
    case 0x50:
        if (pos[1] > -10.0f && pos[1] < 10.0f) {
            return 0;
        }
        if (pos[1] > 230.0f && pos[1] < 250.0f) {
            return 1;
        }
        if (pos[1] > 390.0f && pos[1] < 410.0f) {
            return 2;
        }
        if (pos[1] > 0.0f && pos[1] < 240.0f) {
            return 1;
        }
        if (pos[1] > 240.0f && pos[1] < 400.0f) {
            return 2;
        }
        break;
    case 0x56:
        if (pos[1] > -10.0f && pos[1] < 10.0f) {
            return 0;
        }
        if (pos[1] > 390.0f && pos[1] < 410.0f) {
            return 1;
        }
        break;
    }
    return -1;
}

/* Applies incoming hit damage, runs the hit reaction callback, and sets defeat or flinch actions. */
// src: BEHAVIOUR (damage intake and defeat check)
s32 Thanatos_TakeHit(Thing *t) {
    ThanatosHitView *v = (ThanatosHitView *)t;
    s16 angles[3];
    u16 diff;
    s8 resp;

    sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(t, v->diffParam);
    D_0023BFF0 = Thing_GetHeldObject(t);
    v->hitBy = D_0023BFF0;
    func_00346DE0((DrawObjFull *)t, (DrawObjFull *)D_0023BFF0, angles);
    diff = t->rot[1] - angles[1];
    diff >>= 13;
    v->hitSector = diff;
    v->hitStop = 8 / D_0023BF7C;
    resp = apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(t, D_0023BFF0, 1000);
    D_006F74F0[v->hitRow](t, 43);
    clear_class_zero_actor_d2c_word_candidate((DrawObjFull *)D_0023BFF0);
    if (func_006C4DA0(t) != 0) {
        t->act[0] = 3;
        t->act[1] = 4;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        switch (v->roomId) {
        case 0x55:
            EvFlag_PutAsOurs(0x77, 1);
            break;
        case 0x56:
            EvFlag_PutAsOurs(0x78, 1);
            break;
        }
        return 1;
    }
    if (resp == 2) {
        t->act[0] = 3;
        t->act[1] = 3;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        t->unk32 = 0xFF;
        bind_cached_target(t, v->targetSlot);
        return 1;
    }
    switch (v->hitStage) {
    case 0:
        bind_cached_target(t, v->targetSlot);
        if (v->flagsC94 & 0x20) {
            v->waitTimer = 0x58;
        }
        break;
    case 1:
    case 2:
        t->act[0] = 3;
        t->act[1] = 1;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        bind_cached_target(t, v->targetSlot);
        break;
    }
    return 1;
}

typedef struct {
    u8 pad0[0xC];
    s16 crossTimer;     /* 0xC: door crossing countdown */
} ThanatosCrossTimerView;

/* Opens or enters the target door in motions 0x17, 0x12, and 3 while sliding toward saved. */
// src: BEHAVIOUR (action 8 door open and cross)
void Thanatos_OpenAndCrossDoor(Thing *t) {
    ThanatosDoorLinkView *v = (ThanatosDoorLinkView *)t;
    ThanatosCrossTimerView *ct = (ThanatosCrossTimerView *)t;
    u8 active;
    u8 node = 0;
    u8 unused;

    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x3C;
    case 0:
        switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(v->link)) {
        case 2:
        case 3:
        case 4:
            t->act[2] = 1;
            func_006C4300(t, 0x17, 0, 0.0f, 10.0f);
            break;
        case 5:
        case 6:
            choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(t, v->link);
        case 1:
            t->act[2] = 2;
            func_006C4300(t, 0x12, 0, 0.0f, 10.0f);
            break;
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) != 0) {
            t->act[2]++;
            func_006C4300(t, 0x12, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) != 0) {
            t->act[2]++;
            PlayerFlag_Put(0x51, 1, 0);
            if (unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(v->link, &active, &node, &unused) != 0 &&
                active == 0) {
                func_006C4410(t);
            }
            ct->crossTimer = 240 / D_0023BF7C;
            func_006C4300(t, 3, 0, 0.0f, 10.0f);
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--ct->crossTimer <= 0) {
            func_006C31B0(t, node, (void *)(u32)v->link);
            t->unkC36 = 0x48;
        }
        break;
    }
    func_006C3270(t, &v->saved, v->savedYaw, 0x28);
}
