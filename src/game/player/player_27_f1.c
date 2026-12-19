/* FILE 1 ONLY | game > player > player_27_f1.c */
/* Player. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "item.h"
#include "game.h"
#include "enemy.h"
#include "zone.h"
#include "vu0.h"

extern u8 gGamePlayerNo[];
typedef struct {
    u8 padD8[0xD8];
    f32 local[3];
    f32 world[3];
} DeltaView;
void func_00340310(s32 x, s32 y, s32 z, f32 *m);
extern f32 kTwoPi;
typedef struct {
    u8 pad[0xB3C];
    s32 flags;
} FlagView;
s32 is_session_submode_1_or_2(void);
s32 Msg_TestLocalAck(u8 slot);
void func_001AF000(s32 kind, u8 *buf, s32 a, s32 size);
void Msg_MarkPlayerAcknowledged(u8 slot, u16 *ack);
typedef struct {
    u8 pad[0xCA4];
    f32 from[3];
    f32 delta[3];
    s16 padBC;
    s16 headingTo;
    s16 turn;
} TargetView;
void Vec3_Sub(f32 *out, f32 *a, f32 *b);

/* The motion fields of an actor using an item: the event frame and the track flags. */
typedef struct {
    u8 pad0[0x20C];
    f32 eventFrame; /* 0x20C */
    u8 pad210;
    s8 trackFlags; /* 0x211: 0x40 once the motion has played out */
} UseMotionView;

s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
s8 Char_UseItem(DrawObjFull *o, u8 mode, u8 item, u8 other, s32 holder);
ItemInfo *ItemSlot_GetInfo(u8 i);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

/* Advances an item use: uses the item when the motion's event frame is crossed and moves on to the next action once
   the motion has played out and the stack is used up or the local player lets go. */
void advance_actor_frame_request_and_select_completion_phase_b_candidate(DrawObjFull *o, ItemSlot *it, s8 nextAct);

/* Advances an item use: uses the item when the motion's event frame is crossed and moves on to the next action once
   the motion has played out and the stack is used up or the local player lets go. */
void advance_actor_frame_request_and_select_completion_phase_c_candidate(DrawObjFull *o, ItemSlot *it, s8 nextAct);

typedef struct {
    u8 kind;
    u8 size;
    u8 unk2;
    u8 unk3;
    u16 id;
    u8 a;
    u8 b;
    u8 pad8[4];
    f32 pos[3];
    u8 tail[0x10];
} AuxMsg;

typedef struct {
    u8 pad0[1];
    u8 unk1;
    u8 pad2[2];
    u16 id;
    u8 pad6[2];
    f32 pos[3];
    u8 pad14[0x21 - 0x14];
    u8 unk21;
} AuxDesc;

typedef struct {
    u8 pad0[4];
    u16 id;
    u8 pad6[0x78 - 6];
} Actor78;

extern Thing *gNpcList;
extern Thing *gEnemyList;
extern u16 gOptionsRoom[];
extern Actor78 D_003614F0[];
void Enemy_CopyPoseAndAdvanceStep();
s32 func_006511E0(Thing *t);
void Char_SaveStart(Thing *t);
void publish_zero_actor_transition_payload_candidate(s32 slot);

void select_motion_nine(Thing *t);
void steer_motion_seven(Thing *t, s32 index);
void start_random_motion_c_variant(Thing *t, s32 index);
void repeat_motion_c_variant_one_after_nearby_target_fcc_completion_candidate(Thing *t);
void steer_motion_two(Thing *t);
void recompute_near_fixed_position_motion_e_state_and_stage_second_point_candidate(Thing *t);
void Npc_StepMotionEightIdle(Thing *t);
void serialize_actor_state_message_candidate(Thing *t, s32 kind);

/* File 1 only. */
void advance_actor_frame_request_and_select_completion_phase_b_candidate(DrawObjFull *o, ItemSlot *it, s8 nextAct) {
    UseMotionView *v = (UseMotionView *)o;

    if (animation_event_crosses_frame_candidate_00543460(o, 1, v->eventFrame, 1.0f) != 0) {
        switch (Char_UseItem(o, 0, it->index, o->items[o->unkC83], 1)) {
        case 3:
            o->act[3] = 0xFF;
            break;
        }
    }
    tick_actor_animation_tracks_candidate(o, o->motionSpeed);
    if (v->trackFlags & 0x40) {
        if (it->count == ItemSlot_GetInfo(it->index)->max || o->act[3] == 0xFF) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
        } else if (o->kind == gGamePlayerNo[0] && !(o->ctrl.cur & 0x800)) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
            return; /* match: keeps the branch into this arm with an empty delay slot */
        }
    }
}

/* File 1 only. */
void advance_actor_frame_request_and_select_completion_phase_c_candidate(DrawObjFull *o, ItemSlot *it, s8 nextAct) {
    UseMotionView *v = (UseMotionView *)o;

    if (animation_event_crosses_frame_candidate_00543460(o, 1, v->eventFrame, 1.0f) != 0) {
        switch (Char_UseItem(o, 0, it->index, o->items[o->unkC83], 1)) {
        case 3:
            o->act[3] = 0xFF;
            break;
        }
    }
    tick_actor_animation_tracks_candidate(o, o->motionSpeed);
    if (v->trackFlags & 0x40) {
        if (it->count == ItemSlot_GetInfo(it->index)->max || o->act[3] == 0xFF) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
        } else if (o->kind == gGamePlayerNo[0] && !(o->ctrl.cur & 0x800)) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
            return; /* match: keeps the branch into this arm with an empty delay slot */
        }
    }
}

/* Finishes a head-look request: when the flag at 0xB3C bit 2 is set it clears it and re-runs Char_UpdateHeadLook
   (mode 0 while 0xB48 is 2, else mode 4 and the frame counter reset to -1); with no frames left it stores the head
   angles from the 0x34 target's two floats.
   File 1 only. */
void func_0064A530(DrawObjFull *o) {
    FlagView *v = (FlagView *)o;
    s32 flags = v->flags;
    u8 *m;

    if (flags & 4) {
        v->flags = flags & ~4;
        if (o->lookAtKind == 2) {
            Char_UpdateHeadLook(o, 0);
            return;
        }
        if (o->lookFrames == 0) {
            o->lookMode = 0;
            o->lookTime = 0;
            o->lookFrames = -1;
            Char_UpdateHeadLook(o, 4);
            return;
        }
    }
    if (o->lookFrames != 0) {
        if (o->lookFrames == -1) {
            Char_UpdateHeadLook(o, 4);
            return;
        }
        o->lookMode = 0;
        o->lookTime = 0;
        Char_UpdateHeadLook(o, 4);
        o->lookFrames = -1;
        return;
    }
    m = (u8 *)o->model;
    o->headAngle[0] = 0.5f + 65536.0f * FIELD(FIELD(m, u8 *, 0x874), f32, 0x110) / kTwoPi;
    o->headAngle[1] = 0.5f + 65536.0f * FIELD(FIELD(m, u8 *, 0x874), f32, 0x114) / kTwoPi;
}

/* Rebuilds the actor matrix from its rotation (times the quaternion at 0xD18 when 0xBA3 is set), moves the position
   by the local delta (rotated) plus the world delta, clears both deltas and writes the position into the matrix.
   File 1 only. */
void consume_actor_6d_alignment_local_and_world_deltas_and_commit_matrix_candidate_0064B0F0(Thing *t) {
    f32 w[3];
    f32 q[16];
    f32 *m = t->mtx;
    DeltaView *d = (DeltaView *)t;

    flmatInit(m);
    func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
    if (FIELD(t, u8, 0xBA3) != 0) {
        flQuatCnv((f32 *)((u8 *)t + 0xD18), q);
        flmatMul33_2(m, q);
    }
    flvecApplyMat33(w, d->local, m);
    t->pos[0] = t->pos[0] + (w[0] + d->world[0]);
    t->pos[1] = t->pos[1] + (w[1] + d->world[1]);
    t->pos[2] = t->pos[2] + (w[2] + d->world[2]);
    d->local[2] = 0.0f;
    d->local[1] = 0.0f;
    d->local[0] = 0.0f;
    d->world[2] = 0.0f;
    d->world[1] = 0.0f;
    d->world[0] = 0.0f;
    m[12] = t->pos[0];
    m[13] = t->pos[1];
    m[14] = t->pos[2];
}

/* Sends the scene acknowledgement tuple (kind 0x10 and five halfwords) when the session sub-mode is 1 or 2 and the
   local slot has not acknowledged, then applies the acknowledgement locally.
   File 1 only. */
void optionally_send_scene_ack_tuple_then_apply_local_ack_candidate(u16 *ack) {
    u8 m[0x10];

    if (is_session_submode_1_or_2() == 1 && Msg_TestLocalAck(gGamePlayerNo[0]) == 0) {
        m[0] = 0;
        m[1] = 0x10;
        *(u16 *)(m + 4) = ack[0];
        *(u16 *)(m + 6) = ack[1];
        *(u16 *)(m + 8) = ack[2];
        *(u16 *)(m + 10) = ack[3];
        *(u16 *)(m + 12) = ack[4];
        func_001AF000(6, m, 0, 4);
    }
    Msg_MarkPlayerAcknowledged(gGamePlayerNo[0], ack);
}

/* Finds the active entry of the first list (gNpcList) whose character byte is who. If its id (0x1E2) is the current
   one in gOptionsRoom, finds the active entry of the second list with that id, copies the pose across, hides the first
   one and restarts it in action 7. Returns 0 when it did that, 1 otherwise.
   File 1 only. */
s32 func_00652820(s32 who) {
    Thing *a;
    Thing *b;
    u16 id;

    for (a = gNpcList; a != NULL; a = a->next) {
        if ((a->active & a->visible) && a->set == who) {
            break;
        }
    }
    if (a == NULL) {
        return 1;
    }
    id = a->scenario;
    if (id != gOptionsRoom[0]) {
        return 1;
    }
    for (b = gEnemyList; b != NULL; b = b->next) {
        if ((b->active & b->visible) && b->scenario == id) {
            break;
        }
    }
    if (b == NULL) {
        return 1;
    }
    Enemy_CopyPoseAndAdvanceStep(a, b);
    func_006511E0(a);
    a->visible = 0;
    a->act[0] = 7;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a);
    return 0;
}

/* Sends the descriptor's position and id with two parameter bytes as message 9 (type 8), then publishes the actor
   transition for the record carrying the same id.
   File 1 only. */
void route_auxiliary_descriptor_room_and_parameter_type_eight_message(AuxDesc *d, s8 a, s8 b) {
    AuxMsg m;
    s32 i;

    m.unk3 = 0;
    m.unk2 = 0;
    m.kind = 8;
    m.size = 0x1C;
    m.pos[0] = d->pos[0];
    m.pos[1] = d->pos[1];
    m.pos[2] = d->pos[2];
    m.id = d->id;
    d->unk21 = b;
    m.b = b;
    d->unk1 = a;
    m.a = a;
    func_001AF000(9, (u8 *)&m, 0, 4);
    for (i = 0; i < 64; i++) {
        if (d->id == D_003614F0[i].id) {
            publish_zero_actor_transition_payload_candidate(i);
            return;
        }
    }
}

/* In room 0x64, runs the handler for the NPC's script phase (0x1150): phases 0 to 13 repeat a wait, a walk and a
   random motion for points 0 to 4, and 14, 20 and 21 have their own. Elsewhere it only runs the motion 8 wait.
   File 1 only. */
void dispatch_class64_script_phases(Thing *t) {
    u32 phase;

    if (FIELD(t, u16, 0xBB4) == 0x64) {
        phase = FIELD(t, u32, 0x1150);
        switch (phase) {
        case 0:
        case 3:
        case 6:
        case 9:
        case 12:
            select_motion_nine(t);
            return;
        case 1:
        case 4:
        case 7:
        case 10:
        case 13:
            steer_motion_seven(t, (s32)(phase - 1) / 3);
            return;
        case 2:
        case 5:
        case 8:
        case 11:
            start_random_motion_c_variant(t, (s32)(phase - 2) / 3);
            return;
        case 14:
            repeat_motion_c_variant_one_after_nearby_target_fcc_completion_candidate(t);
            return;
        case 20:
            FIELD(t, s32, 0xBA0) |= 0x400000;
            steer_motion_two(t);
            return;
        case 21:
            FIELD(t, s32, 0xBA0) |= 0x400000;
            recompute_near_fixed_position_motion_e_state_and_stage_second_point_candidate(t);
            return;
        }
    } else {
        FIELD(t, s32, 0xBA0) |= 0x400000;
        t->noHitTimer = 0xFF;
        Npc_StepMotionEightIdle(t);
    }
}

/* Refreshes the cached offset to the target (0xCB0) and its turn (0xCC0) and returns 1 when the target is within
   500 units; only for a target of class 1 and kind 0 to 5 when the actor has no pending flag.
   File 1 only. */
s32 test_actor_6d_cached_target_class_one_within_500_candidate(Thing *t) {
    TargetView *v = (TargetView *)t;
    s32 r = 0;
    f32 len;

    if (FIELD(t, u8, 0xBA3) == 0 && FIELD(t, u8, 0xCCB) == 0 && FIELD(t, u8, 0xCC2) == 1) {
        switch (FIELD(t, u8, 0xCC3)) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            Vec3_Sub(v->delta, v->from, t->pos);
            len = flvecCalcLength(v->delta);
            v->turn = v->headingTo - t->rot[1];
            if (!(len < 500.0f)) {
                return 0;
            }
            r = 1;
            break;
        }
    }
    return r;
}

/* Puts the actor in action 1, substate 0xE1, saves its start state and publishes the change.
   File 1 only. */
void enter_actor_action_one_substate_e1(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0xE1;
    t->act[2] = 0;
    t->act[3] = 0;
    Char_SaveStart(t);
    serialize_actor_state_message_candidate(t, 3);
}
