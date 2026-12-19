/* FILE 1 ONLY | game > enemies > thanatos > thanatos_get_room_floor_band_f1.c */
/* Thanatos Tyrant (type 43). Its actions are listed at the top of thanatos_f1.c. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "savedtarget.h"
#include "vu0.h"
#include "thanatos.h"

extern u8 gFrameStep;
extern Thing *D_0023BFF4;

s32 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006C4410(Thing *t);
void PlayerFlag_Put(s32 id, s32 on, u8 player);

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

/* Maps a world y coordinate in room 0x50 or 0x56 to floor band 0..2, or -1 outside those bands. */
// src: BEHAVIOUR (multi-level room floor band)

/* Applies incoming hit damage, runs the hit reaction callback, and sets defeat or flinch actions. */
// src: BEHAVIOUR (damage intake and defeat check)

typedef struct {
    u8 pad0[0xC];
    s16 crossTimer;     /* 0xC: door crossing countdown */
} ThanatosCrossTimerView;

/* Opens or enters the target door in motions 0x17, 0x12, and 3 while sliding toward saved. */
// src: BEHAVIOUR (action 8 door open and cross)

/* File 1 only. */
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
                Thanatos_SetTurnToPoint(t, (Vec3 *)D_0023BFF4->pos, D_0023B2B8[t->act[1]]);
            } else {
                t->act[3] = 99;
            }
        }
        break;
    case 1:
        if (Thing_IsInView(t, D_0023BFF4->pos, D_0023B2B0[t->act[1]]) != 0) {
            t->act[3]++;
        } else if (Thanatos_IsInStrikeFrames(t) != 0) {
            t->rot[1] += t->unk9A;
        }
        break;
    }
}

/* File 1 only. */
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

/* File 1 only. */
s32 Thanatos_TakeHit(Thing *t) {
    ThanatosHitView *v = (ThanatosHitView *)t;
    s16 angles[3];
    u16 diff;
    s8 resp;

    sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(t, v->diffParam);
    D_0023BFF0 = Enemy_FindAttacker(t);
    v->hitBy = D_0023BFF0;
    func_00346DE0((DrawObjFull *)t, (DrawObjFull *)D_0023BFF0, angles);
    diff = t->rot[1] - angles[1];
    diff >>= 13;
    v->hitSector = diff;
    v->hitStop = 8 / gFrameStep;
    resp = Enemy_ApplyHitDamage(t, D_0023BFF0, 1000);
    gHitEffects[v->hitRow](t, 43);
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
        Enemy_SwitchTargetToAttacker(t, v->targetSlot);
        return 1;
    }
    switch (v->hitStage) {
    case 0:
        Enemy_SwitchTargetToAttacker(t, v->targetSlot);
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
        Enemy_SwitchTargetToAttacker(t, v->targetSlot);
        break;
    }
    return 1;
}

/* File 1 only. */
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
            ct->crossTimer = 240 / gFrameStep;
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
