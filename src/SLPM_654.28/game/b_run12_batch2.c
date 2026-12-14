/* GAME.BIN: interaction poses and the roster actors' wait timers. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"

typedef struct {
    u8 pad0[0x10];
    s16 publishTimer;
    u8 pad12[0x115 - 0x12];
    u8 unk115;
    u8 pad116[0xAB8 - 0x116];
    u8 unkAB8;
    u8 unkAB9;
    u8 padABA[0xAC8 - 0xABA];
    s32 heading;
    u8 padACC[0xB98 - 0xACC];
    u8 slot;
    u8 padB99[0xC82 - 0xB99];
    s8 unkC82;
    u8 padC83[0xD48 - 0xC83];
    f32 anchor[3];
} PoseActor;

typedef struct {
    u8 pad[0x60];
} PlayerRow;

extern PlayerRow D_0071A054[];

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void dispatch_interaction_update_mode_zero_through_five_adapter_candidate(u8 a, s32 b, Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(s32 id);
void func_00678E60(Thing *t, s32 motion, s8 mode);

/* Holds the interaction pose, republishes the record every 60 frames and moves on when the interaction ends. */
void tick_interaction_pose_hold(Thing *t) {
    PoseActor *actor = (PoseActor *)t;
    s32 status;
    s16 left;

    actor->unkC82 = 1;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    actor->unkAB8 = 0;
    actor->unkAB9 = 0;
    dispatch_interaction_update_mode_zero_through_five_adapter_candidate(1, *(u8 *)&D_0071A054[actor->slot], t);
    t->rot[1] = actor->heading;
    *(Vec3 *)t->pos = *(Vec3 *)actor->anchor;
    if (actor->publishTimer >= 0x3D) {
        actor->publishTimer = 0x3C;
    }
    left = actor->publishTimer - 1;
    actor->publishTimer = left;
    if (left <= 0) {
        actor->publishTimer = 0x3C;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x22);
    }
    status = classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(
        *(u8 *)&D_0071A054[actor->slot]);
    if (status == 1 || status == 6 || status == 5) {
        t->act[2]++;
        actor->unk115 |= 1;
        func_00678E60(t, 0x59, 0);
        return;
    }
    if (actor->unkAB8 != 0) {
        switch (actor->unkAB9) {
        case 7:
            t->act[2]++;
            actor->unk115 |= 1;
            func_00678E60(t, 0x59, 0);
            break;
        }
    }
}

typedef struct {
    u8 pad0[0xBAC];
    u8 unkBAC;
} DelayActor;

extern u8 D_0023BF7C;

s16 func_00603480(void);

/* match: the read of act[2] has no effect in the original and only survives as a volatile read. Both stubs touch only
   v1 and are static above their callers, which keeps the callers' temporaries out of v0. */
static void func_006BBBB0(Thing *t) {
    if (t->target != NULL) {
        (void)*(volatile u8 *)&t->act[2];
    }
}

/* Reads the actor's phase byte when it has a target (no effect on the game). */
static void func_006CCC60(Thing *t) {
    if (t->target != NULL) {
        (void)*(volatile u8 *)&t->act[2];
    }
}

/* Sets the wait time of the state being entered, then polls the target. */
void func_006BBBD0(Thing *t) {
    u8 action;

    t->unkE = 0;
    *(s16 *)t->unkC = 0;
    action = t->act[0];
    switch (action) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = func_00603480();
            break;
        case 1:
            t->unkE = 0x5A;
            break;
        }
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
    func_006BBBB0(t);
}

/* Sets the wait time of the state being entered from the actor's delay, then polls the target. */
void func_006CCC80(Thing *t) {
    s32 delay;
    u8 action;

    t->unkE = 0;
    *(s16 *)t->unkC = 0;
    action = t->act[0];
    switch (action) {
    case 1:
        switch (t->act[1]) {
        case 0:
            delay = ((DelayActor *)t)->unkBAC;
            if (delay != 0) {
                t->unkE = (u8)delay * 10;
            } else {
                t->unkE = 240 / D_0023BF7C;
            }
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
    func_006CCC60(t);
}

typedef struct {
    u8 pad0[0xBD4];
    f32 distance;
    u8 padBD8[0xC26 - 0xBD8];
    u8 unkC26;
} RangeActor;

/* Returns the requested kind while the peer is within that kind's range, and 0 once it is out of range. */
s32 filter_kind_by_distance(Thing *t, s32 kind) {
    RangeActor *actor = (RangeActor *)t;

    if (*(s16 *)((actor->unkC26 << 1) + (s32)t + 0xBF8) < 0xFA) {
        return kind;
    }
    switch ((u8)kind) {
    case 1:
        if (actor->distance <= 300.0f) {
            return 1;
        }
        break;
    case 2:
        if (actor->distance <= 150.0f) {
            return 2;
        }
        break;
    case 3:
        if (actor->distance <= 200.0f) {
            return 3;
        }
        break;
    }
    return 0;
}

/* Reads the state of an actor that has a target and is in state 1; the read has no effect. */
void variant_e_transition_field_reads(Thing *t) {
    if (t->target != NULL && t->act[0] == 1) {
        (void)*(volatile u8 *)&t->act[2];
    }
}

typedef struct {
    s16 key;
    s16 count;
} HistoryPair;

extern s32 D_007195A4[];

HistoryPair *find_or_claim_first_free_spk_history(s32 id);

/* Makes the new speech the current history key when it was used less, or as often with a lower key. */
void choose_speech_history_key(s32 id) {
    HistoryPair *cur;
    HistoryPair *next;
    s16 nextCount;
    s16 curCount;

    if (D_007195A4[0] < 0) {
        find_or_claim_first_free_spk_history(id);
        D_007195A4[0] = id;
        return;
    }
    cur = find_or_claim_first_free_spk_history(D_007195A4[0]);
    next = find_or_claim_first_free_spk_history(id);
    if (cur != NULL && next != NULL) {
        nextCount = next->count;
        curCount = cur->count;
        if (nextCount < curCount) {
            D_007195A4[0] = id;
        } else if (curCount == nextCount) {
            if (cur->key > next->key) {
                D_007195A4[0] = id;
            }
        }
    }
}

s32 Thing_PickTarget(Thing *t, s32 range);
u16 func_001ADEF0(s32 n);
void save_actor_6c_state_and_initialize_requested_action_candidate(Thing *t, s32 a, s32 b);
void initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate(Thing *t);
s32 select_interaction_response_code_from_actor_policy_and_contact_candidate(Thing *t, s32 range, s32 a, f32 far);

/* Picks the actor's next action from its contact response code once a target is found; without a target it takes the idle action. */
void select_actor_6c_variant_contact_action_after_peer_policy_gate_candidate(Thing *t) {
    DrawObjFull *target;
    s32 code;

    if (Thing_PickTarget(t, 0xFA) == 0) {
        save_actor_6c_state_and_initialize_requested_action_candidate(t, 1, 0xE);
        return;
    }
    target = (DrawObjFull *)t->target;
    code = (s8)select_interaction_response_code_from_actor_policy_and_contact_candidate(t, 0x10000, 0x18, 400.0f);
    switch (code) {
    case 4:
        if ((target->unkBA0 & 0x02000178) || target->act[0] == 5) {
            t->act[0] = 1;
            t->act[1] = 0xE;
        } else {
            t->act[0] = 2;
            if (func_001ADEF0(1) & 1) {
                t->act[1] = 0;
            } else {
                t->act[1] = 1;
            }
        }
        break;
    case 1:
    case 2:
    case 3:
    default:
        if (func_001ADEF0(1) & 3) {
            t->act[0] = 1;
            t->act[1] = 0xE;
        } else {
            t->act[0] = 1;
            t->act[1] = 0xF;
        }
        break;
    }
    initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate(t);
    t->unkC36 = 1;
}
/* The front of every actor record (players, NPCs, things): in use, visible, and where it stands. */
typedef struct {
    s8 active;          /* 0x00 */
    s8 visible;         /* 0x01 */
    u8 pad2[0x38 - 2];
    f32 pos[3];         /* 0x38 */
} Occupant;

typedef struct {
    f32 v[8][2];
} FootprintOffsets;

extern FootprintOffsets D_006E5880;     /* the eight points around an actor that count as its footprint (x, z) */
extern u32 D_00710C00[][3];             /* the room grid's cells in use this frame: a bit per row cell */
extern u32 D_00711080[96][3];           /* the room grid's cells the room itself takes */
extern f32 D_00395EA4[];                /* the room's floor height */
extern u8 D_00476DD0[8][0x10E0];
extern u8 D_003E8230[10][0x1170];
extern u8 D_003FFCA0[50][0xD90];
s32 RoomObj_GetCell(s32 *xy, f32 *pos);
void *memcpy(void *dst, const void *src, u32 n);

/* Each frame, starts the combined room grid from the room's own cells and adds the cells every player, NPC and thing
   stands on. */
#ifdef NON_MATCHING /* draft, same behaviour: 252 against 258 instructions; the original keeps the address of each actor's x and z and of the probe and cell slots in saved registers for the whole function, with a 0xD0 byte frame */
#define MARK_OCCUPIED_CELLS(o)                                                                  \
    if ((o)->active != 0 && (o)->visible != 0 &&                                                \
        (s32)(1.0f + ((o)->pos[1] - D_00395EA4[0])) / 50 == 0) {                                \
        px = &(o)->pos[0];                                                                      \
        pz = &(o)->pos[2];                                                                      \
        for (k = 0; k < 8; k++) {                                                               \
            probe[0] = *px + offsets.v[k][0];                                                   \
            probe[2] = *pz + offsets.v[k][1];                                                   \
            if (RoomObj_GetCell(cell, probe) != 0) {                                            \
                D_00710C00[cell[0]][cell[1] >> 5] |= 1 << (cell[1] & 0x1F);                     \
            }                                                                                   \
        }                                                                                       \
    }

void rebuild_room_grid_combined_object_and_actor_occupancy_candidate(void) {
    FootprintOffsets offsets = D_006E5880;
    s32 cell[2];
    f32 probe[3];
    f32 *px;
    f32 *pz;
    s32 i;
    s32 k;

    memcpy(D_00710C00, D_00711080, 0x480);
    for (i = 0; i < 8; i++) {
        Occupant *o = (Occupant *)D_00476DD0[i];
        MARK_OCCUPIED_CELLS(o)
    }
    for (i = 0; i < 10; i++) {
        Occupant *o = (Occupant *)D_003E8230[i];
        MARK_OCCUPIED_CELLS(o)
    }
    for (i = 0; i < 50; i++) {
        Occupant *o = (Occupant *)D_003FFCA0[i];
        MARK_OCCUPIED_CELLS(o)
    }
}
#endif
