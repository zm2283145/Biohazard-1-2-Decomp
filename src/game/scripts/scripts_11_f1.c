/* FILE 1 ONLY | game > scripts > scripts_11_f1.c */
/* Scripts. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "item.h"
#include "ver.h"

extern s32 gScriptIfDepth[];
extern u8 D_0048BF51[];
extern u32 gScriptCounters[];
void Script_SkipFalseIf();

/* match: passing both values through parameters keeps the compiler's operand order of the equality tests.
   File 1 only. */
static inline s32 Equal(u32 a, u32 b) {
    return a == b;
}

extern DrawObjFull gPlayers[];
extern ItemSlot gRoomItems[];
extern s8 D_0023BE14;
void select_actor_attached_resource_candidate(DrawObjFull *o, u8 v);
typedef struct {
    s32 v;
    u8 pad[0x1C];
} Row20W;
typedef struct {
    s16 v;
    u8 pad[0x1E];
} Row20H;
extern u8 gGamePlayerNo[];
extern u8 D_0048BF50[];
extern u8 D_0048AE90[];
extern u8 D_0048AE91[];
extern u8 D_0048AE92[];
extern Row20W D_00489C10[];
extern Row20W D_00489C14[];
extern Row20H D_00489C18[];
extern Row20W D_00489C24[];
void restore_actor_saved_transform(Thing *t);

void *create_callback_task(void *owner, void *fn);
u8 resolve_resource_byte_id_table32(u8 model);
void bind_model_slot_to_external_pose_and_copy_current_pose(u8 k, void *m);
void tick_four_mode_axis_rotation_curve_task_with_packed_sound_and_commit_candidate(void);

extern u8 D_00470930[];
extern u32 D_0048BFA0[];
u8 resolve_resource_byte_id_table16_00551650(u8 id);

typedef struct {
    f32 rot[3];
    f32 off[3];
} MatrixAdjust;

extern MatrixAdjust D_006E3530[];
extern u8 D_00470090[];
/* match: the original caller leaves the table and the index in a1 and a2 for flmatInit, so they are passed on. */
void flmatInit();
void flvecApplyMat33(void *vertex_out, const void *vertex_in, const void *lpmat);
void flmatRotXYZ33(void *lpmat, f32 x, f32 y, f32 z);
void flmatMul33_2(void *lpsrc1andres, const void *lpsrc2);
void flmatCopy33(void *lpdst, const void *lpsrc);

typedef struct {
    s8 used;
    u8 pad1;
    u8 id;
    u8 slot;
    u8 pad4[0x18 - 4];
    u8 x;
    u8 y;
    u8 pad1A[0x3C - 0x1A];
} GridObjectSlot;

extern GridObjectSlot gRoomObjects[];
extern s16 D_00395EAC[];
extern s16 D_00395EAE[];

void publish_room_grid_object_center(u8 slot);

typedef struct {
    u8 pad0[2];
    u8 type;
    u8 pad3[0x1C - 3];
    s16 unk1C;
    u8 pad1E[0x2A - 0x1E];
    u8 owner;
    u8 pad2B[4];
    u8 armed;
    s8 unk30;
    s8 unk31;
    u8 pad32[0x60 - 0x32];
} Slot60;
extern Slot60 gEnemySets[0x100];
extern Thing gEnemyPool[50];

int is_session_submode_1_or_2(void);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 code);
extern u8 gFrameStep;
extern u8 D_0023B3B0[8];
extern u8 D_0023B3B1[8];
void queue_camera_mode_five_task_parameters_and_clear_phase_candidate(f32 a, s32 b, s32 c, s8 d);
typedef struct {
    u8 pad0[0xD6D];
    u8 mode;
    s8 timer;
} CamView;

s32 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_006D36F0(Thing *t, s32 motion, u8 set, f32 start, f32 blend);

typedef struct {
    u8 pad0[0xC];
    s16 wait; /* 0x0C */
    u8 padE[0x11C - 0xE];
    DrawObjFull *held; /* 0x11C */
} HitView;

extern DrawObjFull *D_0023C024;
extern s16 D_00709540[16];
void Enemy_RunHitReaction(Thing *t, s32 a);
void Player_CountHit(DrawObjFull *o);
void flmatInit33(void *lpmat);
void EvFlag_PutAsOurs(s32 id, s32 on);

extern s8 D_0023C030;

void func_006D3980(Thing *t);
s32 func_006D0840(Thing *t);
extern s16 D_0070950A[];

/* script_op_select_actor_resource_by_id_candidate: room script command, select actor resource by ID.
   Script op: selects the attached resource of player args[0] when the item id args[1] is in one of that player's item
   slots; ids 400 to 420 are looked up in the extra item list at 0xC88, the others in the four-slot list.
   File 1 only. */
s32 script_op_select_actor_resource_by_id_candidate(s8 *args) {
    s8 who = args[0];
    s16 id = *(s16 *)(args + 4);
    DrawObjFull *obj;
    u8 slot;
    s32 i;

    if (who < 0 || id < 0) {
        return 0;
    }
    if (who < D_0023BE14) {
        obj = &gPlayers[who];
        if (obj->active == 0) {
            return 0;
        }
        if (id >= 400 && id < 421) {
        for (i = 0; i < 32; i++) {
            slot = obj->extraItems[i];
            if (slot != 0 && id == gRoomItems[slot].itemId) {
                select_actor_attached_resource_candidate(obj, slot);
                break;
            }
        }
        } else {
        for (i = 0; i < 4; i++) {
            slot = obj->items[i];
            if (slot != 0 && id == gRoomItems[slot].itemId) {
                select_actor_attached_resource_candidate(obj, slot);
                break;
            }
        }
        }
    }
    return 0;
}

/* script_op_queue_actor_control: room script command, queue actor control.
   Script command: for actor args[0] (4: our player), command 0xF0 restores its saved transform with the position from
   entry args[8] of D_00489C10, 0xF1 restores it as saved, and any other command is queued with its parameter; marks
   D_0048BF50 when the actor is our player.
   File 1 only. */
s32 script_op_queue_actor_control(u8 *args) {
    u8 who;
    u8 a;
    u8 b;
    Thing *t;

    who = args[0];
    a = args[4];
    b = args[8];

    if (who == 4) {
        who = gGamePlayerNo[0];
    }
    t = (Thing *)&gPlayers[who];
    switch (a) {
    case 0xF0:
        t->standPos[0] = D_00489C10[b].v;
        t->standPos[1] = D_00489C24[b].v;
        t->standPos[2] = D_00489C14[b].v;
        t->standHeading = D_00489C18[b].v;
    case 0xF1:
        restore_actor_saved_transform(t);
        break;
    default:
        D_0048AE90[who * 3] = 0;
        D_0048AE91[who * 3] = a;
        D_0048AE92[who * 3] = b;
        break;
    }
    if (t->kind == gGamePlayerNo[0]) {
        D_0048BF50[0] = 1;
    }
    return 0;
}

/* script_op_queue_actor_control_with_mode: room script command, queue actor control with mode.
   Script command: the same as script_op_queue_actor_control, but first stores the mode args[0xC] in the actor (0xAD5)
   and marks it as set (0xAD4).
   File 1 only. */
s32 script_op_queue_actor_control_with_mode(u8 *args) {
    s32 who;
    u8 a;
    u8 b;
    u8 mode;
    Thing *t;

    who = args[0];
    a = args[4];
    b = args[8];
    mode = args[0xC];
    if (who == 4) {
        who = gGamePlayerNo[0];
    }
    t = (Thing *)&gPlayers[who];
    t->reactionPending = 1;
    t->reaction = mode;
    switch (a) {
    case 0xF0:
        t->standPos[0] = D_00489C10[b].v;
        t->standPos[1] = D_00489C24[b].v;
        t->standPos[2] = D_00489C14[b].v;
        t->standHeading = D_00489C18[b].v;
    case 0xF1:
        restore_actor_saved_transform(t);
        break;
    default:
        D_0048AE90[who * 3] = 0;
        D_0048AE91[who * 3] = a;
        D_0048AE92[who * 3] = b;
        break;
    }
    if (t->kind == gGamePlayerNo[0]) {
        D_0048BF50[0] = 1;
    }
    return 0;
}

/* script_op_create_actor_callback_task: room script command, create actor callback task.
   Script command: creates a callback task for an actor resource and binds a model slot to it.
   File 1 only. */
s32 script_op_create_actor_callback_task(s32 *args) {
    u8 *e;

    if ((e = create_callback_task(
             0, tick_four_mode_axis_rotation_curve_task_with_packed_sound_and_commit_candidate)) != NULL) {
        e[6] = resolve_resource_byte_id_table32(*(u8 *)args);
        bind_model_slot_to_external_pose_and_copy_current_pose(e[6], e + 0x30);
        e[4] = args[1];
    }
    return 0;
}

/* script_op_set_extended_flag_bit: room script command, set extended flag bit.
   Script command: sets one bit of the extended flag array.
   File 1 only. */
s32 script_op_set_extended_flag_bit(u32 *args) {
    u32 n = args[0];

    D_0048BFA0[n >> 5] |= 1 << (n & 0x1F);
    return 0;
}

/* script_op_clear_actor_mapping_flag80: room script command, clear actor mapping flag 80.
   Script command: clears flag 0x80 of an actor's mapping entry.
   File 1 only. */
s32 script_op_clear_actor_mapping_flag80(u32 *args) {
    u8 k = resolve_resource_byte_id_table32(args[0]);

    D_00470930[k] &= 0x7F;
    return 0;
}

/* script_op_clear_alternate_actor_mapping: room script command, clear alternate actor mapping.
   Script command: clears flag 0x80 of an actor's alternate mapping entry.
   File 1 only. */
s32 script_op_clear_alternate_actor_mapping(u32 *args) {
    u8 k = resolve_resource_byte_id_table16_00551650(args[0]);

    D_00470930[k] &= 0x7F;
    return 0;
}

/* script_op_set_alternate_actor_mapping: room script command, set alternate actor mapping.
   Script command: sets flag 0x80 of an actor's alternate mapping entry.
   File 1 only. */
s32 script_op_set_alternate_actor_mapping(u32 *args) {
    u8 k = resolve_resource_byte_id_table16_00551650(args[0]);

    D_00470930[k] |= 0x80;
    return 0;
}

/* script_op_adjust_actor_matrix: room script command, adjust actor matrix.
   Script op: turns the mapped actor's matrix by a table entry and shifts it by the entry's offset.
   File 1 only. */
s32 script_op_adjust_actor_matrix(u8 *args) {
    f32 shift[3] = {0.0f, 0.0f, 0.0f};
    f32 rot[16];
    MatrixAdjust *adjust;
    f32 *actorMat;
    s32 index;

    actorMat = (f32 *)(D_00470090 + (resolve_resource_byte_id_table32(args[0]) << 6) + 0xB20);
    index = *(s32 *)(args + 4);
    adjust = &D_006E3530[index];
    flmatInit(rot, D_006E3530, index);
    flvecApplyMat33(shift, adjust->off, actorMat);
    flmatRotXYZ33(rot, adjust->rot[0], adjust->rot[1], adjust->rot[2]);
    flmatMul33_2(rot, actorMat);
    flmatCopy33((Mat44 *)actorMat, (Mat44 *)rot);
    actorMat[12] += shift[0];
    actorMat[13] += shift[1];
    actorMat[14] += shift[2];
    return 0;
}

/* Script op: moves the grid object with the given id to a cell inside the room and republishes its center.
   File 1 only. */
s32 script_op_set_grid_object_pos(u32 *args) {
    s16 i;
    u8 x;
    GridObjectSlot *obj;
    u8 id;
    u8 y;

    x = args[1];
    y = args[2];
    id = args[0];
    if (id < 0 || id >= 0x20) {
        return 0;
    }
    if (x < 0 || x >= D_00395EAC[0]) {
        return 0;
    }
    if (y < 0 || y >= D_00395EAE[0]) {
        return 0;
    }
    obj = gRoomObjects;
    for (i = 0; i < 32; i++, obj++) {
        if (obj->used != 0 && obj->id == id) {
            obj->x = x;
            obj->y = y;
            publish_room_grid_object_center(obj->slot);
            break;
        }
    }
    return 0;
}

/* script_op_condition_counter_four_unsigned_compare: room script command, condition counter four unsigned compare.
   Script condition: compares one of four counters with a value (by the mode word: equal, different, below, above, at
   most or at least) and skips the false branch when the test holds.
   File 1 only. */
s32 script_op_condition_counter_four_unsigned_compare(u32 *args) {
    u32 value = args[1];
    u32 mode = args[2];
    u32 counter = args[0];

    if (counter > 3) {
        return 0;
    }
    gScriptIfDepth[D_0048BF51[0]]++;
    switch (mode) {
    case 0:
        if (!Equal(gScriptCounters[counter], value)) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 1:
        if (Equal(gScriptCounters[counter], value)) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 2:
        if (gScriptCounters[counter] < value) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 3:
        if (value < gScriptCounters[counter]) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 4:
        if (gScriptCounters[counter] <= value) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    case 5:
        if (gScriptCounters[counter] >= value) {
            Script_SkipFalseIf();
            return 2;
        }
        break;
    }
    return 0;
}

/* script_op_disarm_type33_records: room script command, disarm type 33 records.
   Script command: disarms every type 0x33 slot and kills every type 0x33 actor that belongs to the given owner id;
   returns 0.
   File 1 only. */
s32 script_op_disarm_type33_records(u8 *args) {
    u8 id;
    s32 i;
    Slot60 *s;
    Thing *t;

    id = args[0];
    if (id <= 0) {
        return 0;
    }
    for (i = 0, s = gEnemySets; i < 256; i++, s++) {
        if (s->owner == id && s->type == 0x33 && s->armed != 0) {
            s->unk1C = 0;
            s->armed = 0;
        }
    }
    for (i = 0, t = gEnemyPool; i < 50; i++, t++) {
        if (t->active != 0 && t->unkC2B == id && t->kind == 0x33 && t->params[0] != 0) {
            t->hp = 0;
            t->params[0] = 0;
            t->act[0] = 0;
        }
    }
    return 0;
}

/* script_op_arm_type35_records: room script command, arm type 35 records.
   Script command: arms every type 0x35 slot and actor that belongs to the given owner id with a health and two
   values; returns 0.
   File 1 only. */
s32 script_op_arm_type35_records(s32 *args) {
    u8 id;
    s16 hp;
    s32 b;
    s32 a;
    s32 i;
    Slot60 *s;
    Thing *t;

    id = args[0];
    b = args[1];
    hp = args[2];
    a = args[3];
    if (id <= 0 || hp <= 0) {
        return 0;
    } else {
        for (i = 0, s = gEnemySets; i < 256; i++, s++) {
            if (s->owner == id && s->type == 0x35 && s->armed == 0) {
                s->unk1C = hp;
                s->armed = 1;
                s->unk30 = a;
                s->unk31 = b;
            }
        }
        for (i = 0, t = gEnemyPool; i < 50; i++, t++) {
            if (t->active != 0 && t->unkC2B == id && t->kind == 0x35 && t->params[0] == 0) {
                t->hp = hp;
                t->params[0] = 1;
                t->params[1] = a;
                t->params[2] = b;
            }
        }
    }
    return 0;
}

/* script_op_1ad_mark_active_first_three: room script command, 1 ad mark active first three.
   Script command: sets a flag on one of the first three player actors when it is active.
   File 1 only. */
s32 script_op_1ad_mark_active_first_three(u32 *args) {
    u32 n = args[0];
    DrawObjFull *o;

    if (n >= 3) {
        return 0;
    }
    o = &gPlayers[n];
    if (o->active == 0) {
        return 0;
    }
    o->unk31[1] = 1;
    o->status |= 0x400000;
    return 0;
}

/* Camera step sequence (mode 1 to 3 at +0xD6D, countdown at +0xD6E): when the countdown ends it queues the next
   camera task from the D_0023B3B0 table and advances the mode; mode 4 resets it.
   File 1 only. */
void func_006D0030(Thing *t) {
    CamView *v = (CamView *)t;

    switch (v->mode) {
    case 0:
        v->timer = 0;
        break;
    case 1:
    case 2:
    case 3:
        if (--v->timer <= 0) {
            v->timer = D_0023B3B1[v->mode * 2];
            v->timer = v->timer / gFrameStep;
            queue_camera_mode_five_task_parameters_and_clear_phase_candidate((f32)D_0023B3B0[v->mode * 2], 0, 0,
                                                                             v->timer);
            v->mode++;
        }
        break;
    case 4:
        v->mode = 0;
        break;
    }
}

/* Plays motion 0xA, waits two frames (scaled by the frame rate) after it ends, then turns the actor half a turn and
   puts it in action 5.
   File 1 only. */
void func_006D0C00(Thing *t) {

    t->parts[33] |= 1;
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        func_006D36F0(t, 0xA, 0, 0.0f, 10.0f);
        t->tellOthers = 0x3C;
        break;
    case 0:
        t->act[2] = 1;
        func_006D36F0(t, 0xA, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) != 0) {
            t->act[2]++;
            t->timer0 = 2 / gFrameStep;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer0 <= 0) {
            t->act[0] = 5;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            t->rot[1] ^= -0x8000;
        }
        break;
    }
}

/* Plays the actor's current motion, then waits out its timer and the end of the animation before handing over.
   File 1 only. */
void func_006D11C0(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        func_006D36F0(t, t->act[1], 0, 0.0f, 20.0f);
        t->tellOthers = 0x3D;
        break;
    case 0:
        t->act[2] = 1;
        func_006D36F0(t, t->act[1], 0, 0.0f, 20.0f);
        break;
    case 1:
        D_0023C030 = tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            if (D_0023C030 != 0) {
                func_006D3980(t);
            } else {
                t->act[2]++;
            }
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) != 0 && func_006D0840(t) == 0) {
            func_006D3980(t);
        }
        break;
    }
}

/* The same as func_006C21E0, but with the whole low byte of the frame.
   File 1 only. */
s32 func_006D2B30(Thing *t) {
    if (t->targetDist <= 300.0f) {
        return 0;
    }
    if ((u16)t->layers[0].motion == 0xC8) {
        switch ((u8)(u32)t->layers[0].frame) {
        case 0x1A:
            return 0x2A;
        case 0x30:
            return 0x18;
        case 0x3E:
            return 0x1A;
        case 0x6C:
            return 0x28;
        case 0x8C:
            return 0x18;
        default:
            return 0;
        }
    }
    return 1;
}

/* In an online session, sends the actor's current action record.
   File 1 only. */
void func_006D34D0(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers);
    }
}

/* Plays the strike motion of a hit actor (turning it around when the blow lands past frame 40), then the follow-up
   motion, counts down 90 frames and sets event flag 0x99 for the first kind of actor.
   File 1 only. */
void func_006D3510(Thing *t) {
    HitView *v = (HitView *)t;

    t->noHitTimer = 0xFF;
    t->parts[33] |= 1;
    t->enemyFlags |= 0x201;
    D_0023C024 = v->held;
    switch (t->act[2]) {
    case 0:
        Enemy_RunHitReaction(t, t->kind);
        Player_CountHit(D_0023C024);
    case 0xFF:
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x46;
        }
        t->act[2] = 1;
        if (D_00709540[0] == (u16)t->layers[0].motion) {
            if (!(t->layers[0].frame < 40.0f)) {
                t->rot[1] += -0x8000;
                flmatInit33((f32 *)(FIELD(t->model, u8 *, 0x824) + 0x40));
            }
        }
        func_006D36F0(t, 0x16, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) != 0) {
            t->act[2]++;
            v->wait = 0x5A / gFrameStep;
            func_006D36F0(t, 0x1C, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--v->wait <= 0) {
            t->act[2]++;
            if (t->unk4 == 0) {
                EvFlag_PutAsOurs(0x99, 1);
                return;
            }
        }
        break;
    default:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* The same body as adjust_actor_6f18a0_yaw_during_motion_65_frame_window_candidate, for another actor kind.
   File 1 only. */
void func_006D3800(Thing *t) {
    if (D_0070950A[0] == (u16)t->layers[0].motion) {
        if (!(t->layers[0].frame < 240.0f) && t->layers[0].frame <= 770.0f) {
            t->rot[1] += 0x4000;
            flmatInit33((f32 *)(FIELD(t->model, u8 *, 0x824) + 0x40));
            return;
        }
    }
}
