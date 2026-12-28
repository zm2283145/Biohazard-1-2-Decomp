/* BOTH GAMES | game > not sorted yet > not_sorted_yet_13.c */
/* Not sorted yet. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"
#include "game.h"
#include "job.h"

s32 lookup_resource_compatibility_type_and_extra_halfword_candidate(ItemSlot *it, s32 id, s16 *out);
u8 select_actor_inventory_slot_by_type_and_positive_quantity_candidate(DrawObjFull *o, u8 mode, u16 id);
extern u8 gOptionsHalfRate[];
typedef struct {
    u8 unk0[0x14];
    u8 *info;           /* 0x14: byte 0x16 is a mask of the contact kinds that do nothing */
    u8 unk18;
    u8 flags;           /* 0x19: 0x10 */
    u8 unk1A;
    u8 hit;             /* 0x1B: 0 none, 1 actor grid, 2 scene grid */
    f32 hitPos[3];      /* 0x1C */
    u8 unk28;           /* 0x28: counts the frames with a hit */
    u8 unk29[2];
    u8 hasLast;         /* 0x2B */
    u8 unk2C[4];
    f32 last[3];        /* 0x30: where the point was last time */
} ContactRec;
typedef struct {
    f32 v[3];           /* 0x00 */
    u16 radius;         /* 0x0C */
    u16 bone;           /* 0x0E: 0xFFFF the actor's own */
} SweepPoint;
typedef struct {
    u8 unk0[4];
    SweepPoint *pt;     /* 0x04 */
} SweepRef;

Vec3 D_006D54A0 = {
    0.0f, 7.5f, -7.5f,
};

#ifndef VERSION_F2
Vec3 D_006D6680 = {
    1363.0f, -1725.0f, 1667.0f,
};

u8 D_006D6690[16][4] = {
    { 0, 1, 2, 3 },
    { 1, 2, 3, 0 },
    { 2, 3, 0, 1 },
    { 3, 0, 1, 2 },
    { 3, 0, 2, 1 },
    { 2, 3, 1, 0 },
    { 1, 2, 0, 3 },
    { 0, 1, 3, 2 },
    { 1, 3, 2, 0 },
    { 2, 0, 3, 1 },
    { 3, 1, 0, 2 },
    { 0, 2, 1, 3 },
    { 2, 1, 3, 0 },
    { 0, 3, 1, 2 },
    { 1, 0, 2, 3 },
    { 3, 2, 0, 1 },
};
#endif

u16 D_006F1730[32] = {
    837, 845, 504, 0, 838, 846, 505, 0, 844, 0, 0, 0,
    841, 849, 0, 0, 839, 847, 506, 0, 840, 848, 507, 0,
    842, 0, 0, 0, 841, 849, 0, 0,
};

u16 D_006F1770[32] = {
    4141, 4142, 4143, 0, 4144, 4145, 4146, 0, 4147, 0, 0, 0,
    4157, 4158, 0, 0, 4149, 4150, 4151, 0, 4152, 4153, 4154, 0,
    4155, 0, 0, 0, 4157, 4158, 0, 0,
};

#ifndef VERSION_F2
u32 D_006D7810[12] = {
    0x00000000U, 0x00000000U, 0xC2910000U, 0x00000000U, 0x00000000U, 0xC2910000U, 0x00000000U, 0x00000000U,
    0xC2C80000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

f32 D_006D7840[8] = {
    -45.0f, 0.0f, -50.0f, -45.0f, 0.0f, -50.0f, 0.0f, 0.0f,
};
#endif

/* File 1 only. */
static inline s32 IdS32(s32 v) { return v; }
/* Both games. */
static inline f32 IdF32(f32 v) { return v; }
s32 Hit_SweepBall(f32 r, ContactRec *rec, f32 *prev, f32 *cur);
s32 query_grid_a_radius_contact_with_fixed_two_by_two_neighborhood_candidate(f32 r, f32 *prev, f32 *cur, f32 *hit, f32 *nrm, u32 mask, s32 b, u32 *flags);
s32 Grid_FirstTriangleHit(f32 *prev, f32 *cur, f32 *a, f32 *b, s32 c, s32 d, u8 *kind);
void Eff_SpawnPlayerHitByFloor(ContactRec *rec, f32 *a, f32 *b, f32 *c, s32 kind);
extern u8 D_004747C1[];

/* Each frame of the owner's motion 0x15F / 0x160 windows (the owner's byte 0xF6 is set while this task runs): copies the target's
   anchor matrix into the owner's model slot (0x820 + kind * 4), scales it over the window, and after the delay counter runs out
   copies it into the slot at 0x81C + kind * 4 with the target's yaw-turned offset added; ends (0xFF) when the window is over.
   match: IdU32 is an identity inline around the model pointers (the pointer joins the slot address after the index like the
   original); the matrix copies go through src and dst locals.
   Both games. */
static inline u32 IdU32(u32 v) { return v; }

/* Adds the actor's local velocity (0xC0), turned by its three angles (0x90 to 0x94), to its position. */
void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);
extern u16 D_006F1730[];
extern u16 D_006F1770[];
s32 lookup_actor_current_descriptor_motion_variant_entry_candidate(DrawObjFull *o, s32 id);
u16 random_number(s32 a);
void *memset(void *p, s32 c, u32 n);

#define OUR_ACTOR (&gPlayers[gGame.playerNo])

extern struct {
    u8 used;
    u8 unk1[0x197];
} D_003AEF84[];
extern DrawObjFull gPlayers[];
extern u8 gRoomCamerasCurrent[];
extern s16 D_003AEF56[];
extern u32 gEventFlags[];
void EvFlag_PutAsOurs(s32 id, s32 on);
void Job_Clear(Job *j);
void PlayerFlag_Put(s32 id, u8 on, u8 player);
s32 classify_timed_claim_slot_against_local(s32 slot);
void display_indexed_task_message_and_two_confirmation_strings_candidate(s32 msg, u16 color);
void initialize_confirmation_selection_and_register_draw_callback_candidate(Job *j, s8 side);
void Actor_QueueReaction(void *o, u8 code);
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 n, u16 v);
void TimedText_ShowMode0(u16 msg, s32 a);
void request_or_release_timed_claim_slot_using_local_session_owner(s32 slot, s32 a, s32 b);
s32 set_callback_cancel_phase(Job *j, u8 v, s32 mode);
s32 test_selected_player_BA0_mask20000(void);
s8 tick_confirmation_input_and_route_parent_task_phase_candidate(Job *j, s8 yes, s8 no);

/* Is event flag n set? (The word is read into a local first: that is the original's operand order.)
   File 1 only. */
static inline u32 FlagTest(u32 *flags, u32 n) {
    u32 w = flags[n >> 5];
    return w & (1 << (n & 0x1F));
}

/* Both games. */
void task_copy_anchor_matrices_and_delay_offset_for_f6_motion_windows_candidate(DrawObjFull *o) {
    f32 scale = 1.0f;
    Vec3 v = D_006D54A0;
    DrawObjFull *owner = FIELD(o, DrawObjFull *, 0x28);
    DrawObjFull *target = (DrawObjFull *)o->unk24;
    f32 frame;

    if (owner->unk1F2 != 0x15F && owner->unk1F2 != 0x160) {
        o->act[0] = 0xFF;
    }
    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        o->timer0 = gOptionsHalfRate[0] ? 8 : 0x10;
        owner->partShown[2] = 1;
        target = (DrawObjFull *)owner->unk24;
        o->unk24 = (s32)target;
    case 1:
        {
            Mat44 *src = *(Mat44 **)(IdU32((s32)target->model) + 0x870);
            Mat44 *dst = *(Mat44 **)(IdU32((s32)owner->model) + (o->kind << 2) + 0x820);

            *dst = *src;
        }
        frame = owner->unk1E4;
        if (owner->unk1F2 == 0x15F && frame < 16.0f) {
            if (frame < 10.0f) {
                o->act[0] = 0xFF;
                return;
            }
            if (frame <= 14.0f) {
                scale = 0.375f * (frame - 10.0f);
            } else {
                scale = 1.5f + -0.25f * (frame - 14.0f);
            }
        } else if (owner->unk1F2 == 0x160) {
            if (!(frame <= 28.0f)) {
                if (frame <= 30.0f) {
                    scale = 1.0f + 0.25f * (frame - 28.0f);
                } else if (frame <= 34.0f) {
                    scale = 1.5f + -0.375f * (frame - 30.0f);
                } else {
                    o->act[0] = 0xFF;
                    return;
                }
            }
        }
        if (scale != 1.0f) {
            flmatScale33(*(f32 **)(IdU32((s32)owner->model) + (o->kind << 2) + 0x820), scale);
        }
        if (--o->timer0 < 0) {
            {
                Mat44 *src = *(Mat44 **)(IdU32((s32)target->model) + 0x870);
                Mat44 *dst = *(Mat44 **)(IdU32((s32)owner->model) + (o->kind << 2) + 0x81C);

                *dst = *src;
            }
            flvecRotY(&v.x, kTwoPi * (f32)(s32)(u16)target->unk92 / 65536.0f);
            (*(f32 **)(IdU32((s32)owner->model) + (o->kind << 2) + 0x81C))[12] += v.x * target->scale[0];
            (*(f32 **)(IdU32((s32)owner->model) + (o->kind << 2) + 0x81C))[13] += v.y * target->scale[1];
            (*(f32 **)(IdU32((s32)owner->model) + (o->kind << 2) + 0x81C))[14] += v.z * target->scale[2];
        }
        if (FIELD(owner, s8, ENM_VER(0xD32, 0xD4A)) != 0) {
            o->act[0] = 0xFF;
        }
        break;
    default:
        FIELD(owner, u8, ENM_VER(0xD32, 0xD4A)) = 1;
        owner->partShown[2] = 0;
        Task_Free(o);
        break;
    }
}

/* match: IdF32 around the y and z velocity loads it before the position, like the original.
   Both games. */
void add_rotated_local_velocity_to_pose_work_xyz(DrawObjFull *o) {
    Mat44 m;
    f32 v[3];

    flmatInit((f32 *)&m);
    func_00340310(o->rot[0], o->rot[1], o->rot[2], &m);
    flvecApplyMat33(v, (f32 *)((u8 *)o + 0xC0), (f32 *)&m);
    o->pos[0] = o->pos[0] + v[0];
    o->pos[1] += IdF32(v[1]);
    o->pos[2] += IdF32(v[2]);
}

/* The slot in o's inventory that goes with room item slot `slot` for a use of `kind` (1 or 0xC), 0xFF for none.
   @bug: mode is not set for any other kind.
   Both games. */
u8 select_actor_inventory_slot_compatible_with_resource_candidate(DrawObjFull *o, s32 slot, s32 kind) {
    s16 extra;
    s16 type;
    s16 i;
    s32 mode;

    type = lookup_resource_compatibility_type_and_extra_halfword_candidate(&gRoomItems[(u8)slot], kind, &extra);
    if (type == 0) {
        return 0xFF;
    }
    switch ((s16)kind) {
    case 1:
        mode = 0;
        break;
    case 0xC:
        mode = 1;
        break;
    }
    i = select_actor_inventory_slot_by_type_and_positive_quantity_candidate(o, mode, type);
    if (i == 0xFF) {
        return 0xFF;
    }
    if ((s16)kind == 0xC) {
        if (gRoomItems[(u8)slot].count >= gRoomItems[o->items[i]].count) {
            return 0xFF;
        }
    }
    return i;
}

/* A room model curve task (tick_ten_channel_scene_curve_matrix_task_and_release_bound_slot_candidate runs it). */
typedef struct {
    s8 active;
    u8 pad1[3];
    s8 state;
    u8 pad5;
    u8 slot;            /* 0x06: the model slot it moves */
    u8 pad7[9];
    s16 frame;          /* 0x10 */
    u8 pad12[0x24 - 0x12];
    u8 *curve;          /* 0x24 */
    void *owner;        /* 0x28 */
    u8 pad2C[4];
    f32 pose[16];       /* 0x30 */
} ModelCurveTask;

extern s16 D_473160[];             /* two countdowns the room script runs */
extern u32 D_48AC10[];
extern u8 *D_003065F4[];
void *create_callback_task(void *arg, void *fn);
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);
void unbind_model_slot_and_clear_external_pose_pointer(s32 slot);
void tick_ten_channel_scene_curve_matrix_task_and_release_bound_slot_candidate(void *task);

/* Job: follows two countdowns (D_473160[0] and [1]), each with a flag (args[0], args[1], in player flag block 6), a
   room model (args[2], args[3]) and a curve task (args[5], args[6]). Each time a countdown goes lower the model's
   curve 2 starts again; at 0 the task is stopped and the flag is raised as an event flag. The job ends once both
   flags are set.
   File 1 only. */
void Job_PlayModelCurvesOnCountdowns(Job *j) {
    s32 *a = j->args;
    s32 done = 0;
    s16 *cnt = D_473160;
    s32 i;
    s32 *p;
    ModelCurveTask *task;
    ModelCurveTask **slot;
    s16 *last;
    u8 *w;

    if (j->step == 0) {
        j->step = 1;
        ((s16 *)&j->unkC)[0] = cnt[0];
        ((s16 *)&j->unkC)[1] = cnt[1];
        a[5] = 0;
        a[6] = 0;
    }
    for (i = 0; i < 2; i++, cnt++) {
        p = &a[i];
        if (!((D_48AC10 + 0x60)[(u32)p[0] >> 5] & (1 << (p[0] & 0x1F)))) {
        if (*cnt <= 0) {
            task = (ModelCurveTask *)p[5];
            if (task != NULL && task->active == 1 && task->owner == j) {
                unbind_model_slot_and_clear_external_pose_pointer(task->slot);
                Task_Free(task);
            }
            EvFlag_PutAsOurs(p[0], 1);
            continue;
        }
        last = (s16 *)((u8 *)j + i * 2 + 0xC);
        if (*cnt < *last) {
            slot = (ModelCurveTask **)&p[5];
            task = *slot;
            if (task != NULL && task->active == 1 && task->owner == j) {
                unbind_model_slot_and_clear_external_pose_pointer(task->slot);
                Task_Free(task);
            }
            *slot = NULL;
            if ((task = create_callback_task(j, tick_ten_channel_scene_curve_matrix_task_and_release_bound_slot_candidate)) != NULL) {
                w = D_003065F4[0] + 0x8000;
                task->slot = (*(u8 **)(w + 4))[p[2]];
                bind_model_slot_to_external_pose_and_copy_current_pose(task->slot, task->pose);
                task->state = 0;
                task->curve = (u8 *)((*(s32 **)(w + 0x10))[2] + (s32)w);
                task->frame = 0;
                *slot = task;
            }
            *last = *cnt;
        }
        } else {
            done++;
        }
    }
    if (done == 2) {
        Job_Clear(j);
    }
}

extern u32 D_48AC10[], D_48ACD0[];

/* Job: a yes/no prompt (message args[0]). Yes raises event flag args[1] when event flag 0x207 is set and it is still
   clear, sets flag args[2] in player flag block 3 and flag args[3] in block 0, and shows text args[0] + 1. A busy
   player (or gGame.unkBD) ends it at once.
   File 1 only. */
void Job_AskThenSetThreeFlags(Job *j) {
    if (test_selected_player_BA0_mask20000()) {
        j->step = 3;
    } else if (gGame.unkBD) {
        j->step = 4;
    } else {
        gGame.unkB9 = 3;
    }
    switch (j->step) {
    case 0:
        j->step++;
        Actor_QueueReaction(OUR_ACTOR, 5);
        OUR_ACTOR->reactionPending = 2;
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[0], 1);
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 3);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[0], 1);
        break;
    case 2:
        if (FlagTest(gEventFlags, 0x207) && !FlagTest(gEventFlags, j->args[1])) {
            EvFlag_PutAsOurs(j->args[1], 1);
        }
        D_48ACD0[(u32)j->args[2] >> 5] |= 1 << (j->args[2] & 0x1F);
        D_48AC10[(u32)j->args[3] >> 5] |= 1 << (j->args[3] & 0x1F);
        TimedText_ShowMode0(j->args[0] + 1, 0x3C);
    case 3:
        Actor_QueueReaction(OUR_ACTOR, 0);
    case 4:
        Job_Clear(j);
        break;
    }
}

/* Job: shows notice args[3] and a yes/no prompt (message args[1]). Yes clears notice args[3] when it belongs to the
   current camera, shows notice args[4], raises event flag args[0] and, 40 frames later, shows text args[1] + 1. At the
   end any notice of the current camera that is args[3] or args[4] is cleared. A busy player ends it at once.
   File 1 only. */
void Job_AskThenSwapNotices(Job *j) {
    u32 cur;

    if (test_selected_player_BA0_mask20000()) {
        j->step = 4;
    } else {
        gGame.unkB9 = 3;
    }
    switch (j->step) {
    case 0:
        j->step++;
        Actor_QueueReaction(OUR_ACTOR, 5);
        OUR_ACTOR->reactionPending = 2;
        publish_selected_notification_ID_duration_and_active_record_candidate((u8)j->args[3], 0xFFFF);
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[1], 1);
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 4);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[1], 1);
        break;
    case 2:
        j->step = 3;
        j->unkC = 40;
        cur = gRoomCamerasCurrent[0];
        if (cur == j->args[3]) {
            D_003AEF56[0] = 0;
            D_003AEF84[cur].used = 0;
        }
        publish_selected_notification_ID_duration_and_active_record_candidate((u8)j->args[4], 0xFFFF);
        EvFlag_PutAsOurs(j->args[0], 1);
        break;
    case 3:
        if (--j->unkC > 0) {
            break;
        }
        TimedText_ShowMode0(j->args[1] + 1, 0x3C);
    case 4:
        if (gRoomCamerasCurrent[0] == j->args[3] || gRoomCamerasCurrent[0] == j->args[4]) {
            D_003AEF56[0] = 0;
            /* match: the camera is read again after the store above */
            D_003AEF84[((volatile u8 *)gRoomCamerasCurrent)[0]].used = 0;
        }
        Actor_QueueReaction(OUR_ACTOR, 0);
        Job_Clear(j);
        break;
    }
}

extern u32 D_0023BE14;          /* how many players the game has */
extern u32 D_48ACD0[];
s32 Char_IsOutOfGame(DrawObjFull *p, s32 a);

/* Job: a yes/no prompt (message args[2]). On yes it checks that every player still in the game is in room 0x21; if
   not it asks again with message args[3]. Once they are, it raises event flag args[0], player flag args[1] and flag
   args[2] in player flag block 3. A busy player ends it at once.
   File 1 only. */
void Job_AskAllInRoomThenSetFlags(Job *j) {
    u32 i;
    s8 all;
    DrawObjFull *p;

    if (test_selected_player_BA0_mask20000()) {
        j->step = 4;
    } else {
        gGame.unkB9 = 3;
    }
    switch (j->step) {
    case 0:
        j->step++;
        Actor_QueueReaction(OUR_ACTOR, 5);
        OUR_ACTOR->reactionPending = 2;
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[2], 1);
        break;
    case 1:
        if ((s8)tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 4) == 2) {
            all = 1;
            for (i = 0; i < D_0023BE14; i++) {
                p = &gPlayers[i];
                if (!(u8)Char_IsOutOfGame(p, 0) && p->room != 0x21) {
                    all = 0;
                }
            }
            if (all) {
                j->step = 3;
            } else {
                initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
                display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[3], 1);
            }
        } else {
            display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[2], 1);
        }
        break;
    case 2:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 3, 4);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[3], 1);
        break;
    case 3:
        EvFlag_PutAsOurs(j->args[0], 1);
        PlayerFlag_Put(j->args[1], 1, j->player);
        D_48ACD0[(u32)j->args[2] >> 5] |= 1 << (j->args[2] & 0x1F);
    case 4:
        Actor_QueueReaction(OUR_ACTOR, 0);
        Job_Clear(j);
        break;
    }
}

/* Job: a yes/no prompt (message args[4], the next one for character 6); yes sets event flag args[1] and plays sound
   0x66 at our player.
   File 1 only. */
void tick_selected_player_request8_message(Job *j) {
    DrawObjFull *p = OUR_ACTOR;

    if (test_selected_player_BA0_mask20000()) {
        j->step = 4;
    } else {
        gGame.unkB9 = 3;
    }
    switch (j->step) {
    case 0:
        j->step++;
        Actor_QueueReaction(p, 8);
        p->reactionPending = 2;
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        if (p->character == 6) {
            j->args[4] += 1;
        }
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 4);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        break;
    case 2:
        EvFlag_PutAsOurs(j->args[1], 1);
        Actor_QueueReaction(p, 0);
        request_bank2_sound_remapped(p->pos, 0x66);
    case 4:
        Actor_QueueReaction(OUR_ACTOR, 0);
        Job_Clear(j);
        break;
    }
}

/* Job: a yes/no prompt (message args[4]); yes plays sound 0x75 and puts player flag args[0] on, no puts it off;
   20 frames later (at once for no) our player stops waiting and the job ends.
   File 1 only. */
extern Vec3 D_006D6680;

/* File 1 only. */
void Job_AskThenPutPlayerFlag(Job *j) {
    Vec3 at = D_006D6680;
    u8 on = 0;

    if (test_selected_player_BA0_mask20000()) {
        j->step = 3;
        FIELD(j, s16, 0x1A) = 0;
    } else {
        gGame.unkB9 = 3;
    }
    switch (j->step) {
    case 0:
        j->step++;
        Actor_QueueReaction(OUR_ACTOR, 7);
        OUR_ACTOR->reactionPending = 2;
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        FIELD(j, s16, 0x1A) = 0;
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 3);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        break;
    case 2:
        request_bank2_sound_remapped(&at.x, 0x75);
        FIELD(j, s16, 0x1A) = 20;
        on = 1;
    case 3:
        j->step = 4;
        PlayerFlag_Put(j->args[0], on, j->player);
    case 4:
        if (--FIELD(j, s16, 0x1A) < 0) {
            Actor_QueueReaction(OUR_ACTOR, 0);
            Job_Clear(j);
        }
        break;
    }
}

/* Job: a yes/no prompt (message args[4], with notification args[3] unless it is 0xFF); yes shows text args[2].
   File 1 only. */
void tick_message_with_optional_notification(Job *j) {
    s32 id;

    set_callback_cancel_phase(j, 3, 0);
    switch (j->step) {
    case 0:
        id = j->args[3];
        if (id != 0xFF) {
            publish_selected_notification_ID_duration_and_active_record_candidate(id, 0xFFFF);
        }
        Actor_QueueReaction(OUR_ACTOR, 5);
        OUR_ACTOR->reactionPending = 2;
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        j->step++;
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 3);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        break;
    case 2:
        TimedText_ShowMode0(j->args[2], 0x3C);
    case 3:
        if (gRoomCamerasCurrent[0] == j->args[3]) {
            D_003AEF56[0] = 0;
            D_003AEF84[gRoomCamerasCurrent[0]].used = 0;
        }
        Actor_QueueReaction(OUR_ACTOR, 0);
        Job_Clear(j);
        break;
    }
}

s32 test_inventory_resource_ID_low_byte(void *o, s32 id);
void destroy_first_matching_inventory_content(DrawObjFull *o, s32 content);

void clear_matching_notification_and_reset_selected_player_request_candidate(s32 id);
extern u32 D_48AC10[], D_48ACD0[]; /* player flag blocks 0 and 3 */

/* Job: claims timed slot 1 and, when the claim is ours, raises notification 7 and asks message args[4]. Yes sets
   event flag args[1] and player flag args[3], then 40 frames later event flag args[0]; the job then waits until
   event flag args[0] is clear again. On the way out it releases the claim and clears flag args[2] in player flag
   blocks 0 and 3. A cancel (set_callback_cancel_phase) during the first steps ends it at once; later it only sets
   unk5, which skips clearing notification 7 after the 40 frames.
   File 1 only. */
void Job_OfferClaimedChoice(Job *j) {
    u8 step = j->step;

    if (set_callback_cancel_phase(j, 6, 0)) {
        switch (step) {
        case 0:
            j->step = 7;
        case 1:
        case 2:
            clear_matching_notification_and_reset_selected_player_request_candidate(7);
            break;
        default:
            j->step = step;
            j->unk5 = 1;
            break;
        }
    }
    switch (j->step) {
    case 0:
        request_or_release_timed_claim_slot_using_local_session_owner(1, 1, 300);
        j->step = 1;
        break;
    case 1:
        switch (classify_timed_claim_slot_against_local(1)) {
        case 0:
            j->step = 2;
            publish_selected_notification_ID_duration_and_active_record_candidate(7, 0xFFFF);
            initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
            display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
            break;
        case 1:
            Actor_QueueReaction(OUR_ACTOR, 0);
            j->step = 6;
            break;
        case 2:
            break;
        }
        break;
    case 2:
        if (tick_confirmation_input_and_route_parent_task_phase_candidate(j, 3, 6) == 6) {
            clear_matching_notification_and_reset_selected_player_request_candidate(7);
        }
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        break;
    case 3:
        EvFlag_PutAsOurs(j->args[1], 1);
        PlayerFlag_Put(j->args[3], 1, j->player);
        j->step = 4;
        j->unkC = 40;
        break;
    case 4:
        if (--j->unkC < 0) {
            j->step = 5;
            EvFlag_PutAsOurs(j->args[0], 1);
            if ((s8)j->unk5 == 0) {
                clear_matching_notification_and_reset_selected_player_request_candidate(7);
            }
        }
        break;
    case 5:
        if (FlagTest(gEventFlags, j->args[0])) {
            break;
        }
    case 6:
        request_or_release_timed_claim_slot_using_local_session_owner(1, 0, 0);
    case 7:
        D_48AC10[(u32)j->args[2] >> 5] &= ~(1 << (j->args[2] & 0x1F));
        D_48ACD0[(u32)j->args[2] >> 5] &= ~(1 << (j->args[2] & 0x1F));
        Job_Clear(j);
        break;
    }
}

/* Job: shows text args[1] and, when our player carries item 0x135, claims timed slot 2 and counts 60 frames down
   (twice as fast while the claim is pending). Another player's claim, or event flag args[0] already set, ends it;
   otherwise it then asks message args[1] + 1, and yes shows text args[1] + 2, sets event flag args[0] and uses up
   the item. Then the claim is released and the job ends.
   File 1 only. */
void Job_OfferItem135Use(Job *j) {
    DrawObjFull *p = OUR_ACTOR;

    if (test_selected_player_BA0_mask20000()) {
        j->step = 5;
    } else {
        gGame.unkB9 = 3;
    }
    switch (j->step) {
    case 0:
        TimedText_ShowMode0(j->args[1], 0x3C);
        if (test_inventory_resource_ID_low_byte(p, 0x135) == 1) {
            j->step = 1;
            j->unkC = 60;
            j->unk3 = 6;
            Actor_QueueReaction(p, 5);
            p->reactionPending = 2;
            request_or_release_timed_claim_slot_using_local_session_owner(2, 1, 300);
        } else {
            j->step = 7;
            break;
        }
    case 1:
        switch (classify_timed_claim_slot_against_local(2)) {
        case 0:
            if (FlagTest(gEventFlags, j->args[0])) {
                j->step = 5;
            } else {
                j->step = 2;
            }
            break;
        case 1:
            j->step = 5;
            break;
        case 2:
            j->unkC--;
            break;
        }
    case 2:
        if (--j->unkC < 0) {
            initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
            display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[1] + 1, 1);
            j->step = 3;
        }
        break;
    case 3:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 4, 5);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[1] + 1, 1);
        break;
    case 4:
        TimedText_ShowMode0(j->args[1] + 2, 0x3C);
        EvFlag_PutAsOurs(j->args[0], 1);
        destroy_first_matching_inventory_content(p, 0x135);
    case 5:
        Actor_QueueReaction(p, 0);
    case 6:
        request_or_release_timed_claim_slot_using_local_session_owner(2, 0, 0);
    case 7:
        Job_Clear(j);
        break;
    }
}

#define MSG_ARG(j) VER_LABEL((j)->args[1], (j)->args[2])   /* File 2 keeps the message in args[2] */

/* Job: a yes/no prompt (message args[1]); yes sets event flag args[0] and shows text args[2].
   Both games; in File 2 the message is args[2], yes sets player flag args[1], and either way flag args[0] is
   cleared.
   Both games. */
void tick_message64_then_flag60(Job *j) {
    if (test_selected_player_BA0_mask20000()) {
        j->step = 3;
    } else {
        gGame.unkB9 = 3;
    }
    switch (j->step) {
    case 0:
#ifdef VERSION_F2
        j->step++;
#else
        j->step = 1;
#endif
        Actor_QueueReaction(OUR_ACTOR, 5);
        OUR_ACTOR->reactionPending = 2;
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        display_indexed_task_message_and_two_confirmation_strings_candidate(MSG_ARG(j), 1);
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 3);
        display_indexed_task_message_and_two_confirmation_strings_candidate(MSG_ARG(j), 1);
        break;
    case 2:
#ifdef VERSION_F2   /* File 2 sets flag args[1], shows no text, and on a stop clears flag args[0] */
        j->step++;
        PlayerFlag_Put(j->args[1], 1, j->player);
    case 3:
        PlayerFlag_Put(j->args[0], 0, j->player);
#else
        EvFlag_PutAsOurs(j->args[0], 1);
        TimedText_ShowMode0(j->args[2], 0x3C);
    case 3:
#endif
        Actor_QueueReaction(OUR_ACTOR, 0);
        Job_Clear(j);
        break;
    }
}

extern s32 gScriptCounters[];
extern u8 D_0023A868[8];
extern s8 D_0023A870[8];
extern u8 D_006D6690[16][4];
extern u32 D_0048ACD8[], D_0048AD18[], D_0048AD58[];
s32 is_session_offline(void);

/* Job: rolls this game's random choices. gScriptCounters[2] gets one of eight values (D_0023A868) and [1] and [0] are
   set to 1 and 0; player flags are set for one of eight flags after args[0], one of 0x1C to 0x1E, one of 0x3D to 0x3F
   and 0x45 plus this player's entry of a random order of four (D_006D6690); offline, event flags 0x70 to 0x72 are
   set or cleared at random. Bit 24 is set in one player flag word (D_0048ACD8), and offline in two more.
   File 1 only. */
void Job_RollRandomScenarioChoices(Job *j) {
    s32 n;
    s32 m;

    n = random_number(0) & 7;
    gScriptCounters[2] = D_0023A868[n];
    gScriptCounters[1] = 1;
    gScriptCounters[0] = 0;
    n = j->args[0] + D_0023A870[(n + (random_number(0) >> 3)) & 7];
    PlayerFlag_Put(n, 1, j->player);
    m = (n + (random_number(0) >> 6)) % 3;
    PlayerFlag_Put(m + 0x1C, 1, j->player);
    PlayerFlag_Put((m ^ random_number(0)) % 3 + 0x3D, 1, j->player);
    n = random_number(0);
    PlayerFlag_Put(D_006D6690[(n + random_number(2)) & 0xF][gGame.playerNo] + 0x45, 1, j->player);
    D_0048ACD8[0] |= 0x1000000;
    if (is_session_offline() == 1) {
        EvFlag_PutAsOurs(0x70, random_number(1) & 1);
        EvFlag_PutAsOurs(0x71, random_number(1) & 1);
        EvFlag_PutAsOurs(0x72, random_number(1) & 1);
        D_0048AD18[0] |= 0x1000000;
        D_0048AD58[0] |= 0x1000000;
    }
    Job_Clear(j);
}

/* Job: asks for timed claim args[0] and waits for the answer; when it is ours, sets player flag args[1].
   Both games. */
void tick_record_selected_transition_channel(Job *j) {
    DrawObjFull *p = OUR_ACTOR;

    if (test_selected_player_BA0_mask20000() || VER(0, p->status & 0x1B0)) {   /* File 2 also stops on these status bits */
        j->step = 2;
    } else {
        gGame.unkB9 = 3;
        p->unk31[1] = 0xFF;
    }
    switch (j->step) {
    case 0:
        j->step = 1;
        Actor_QueueReaction(p, 5);
        p->reactionPending = 2;
        request_or_release_timed_claim_slot_using_local_session_owner(j->args[0], 1, 0x12C);
        j->unk3 = 2;
        break;
    case 1:
        switch (classify_timed_claim_slot_against_local(j->args[0])) {
        case 0:
            PlayerFlag_Put(j->args[1], 1, VER_LABEL(j->player, 0));   /* File 2 sets it for player 0 */
        case 1:
            Actor_QueueReaction(p, 0);
            Job_Clear(j);
            break;
        case 2:
            break;
        }
        break;
    case 2:
        request_or_release_timed_claim_slot_using_local_session_owner(j->args[0], 0, 0);
        Actor_QueueReaction(p, 0);
        Job_Clear(j);
        break;
    }
}

/* Job: a yes/no prompt (message args[4], with notification args[2] unless it is 0xFF); yes sets event flag args[1].
   Both answers clear player flag args[0] and end the job.
   File 1 only. */
void tick_optional_notification_prompt_flag64(Job *j) {
    s32 id;

    set_callback_cancel_phase(j, 3, 1);
    switch (j->step) {
    case 0:
        id = j->args[2];
        if (id != 0xFF) {
            publish_selected_notification_ID_duration_and_active_record_candidate(id, 0xFFFF);
        }
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        j->step++;
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 3);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        break;
    case 2:
        EvFlag_PutAsOurs(j->args[1], 1);
    case 3:
        if (gRoomCamerasCurrent[0] == j->args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[gRoomCamerasCurrent[0]].used = 0;
        }
        PlayerFlag_Put(j->args[0], 0, j->player);
        Job_Clear(j);
        break;
    }
}

/* As tick_optional_notification_prompt_flag64, also marking our player as busy with the prompt (code 5).
   File 1 only. */
void tick_request_five_prompt_flag64(Job *j) {
    s32 id;

    set_callback_cancel_phase(j, 3, 1);
    switch (j->step) {
    case 0:
        id = j->args[2];
        if (id != 0xFF) {
            publish_selected_notification_ID_duration_and_active_record_candidate(id, 0xFFFF);
        }
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        Actor_QueueReaction(OUR_ACTOR, 5);
        OUR_ACTOR->reactionPending = 2;
        j->step++;
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 3);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        break;
    case 2:
        EvFlag_PutAsOurs(j->args[1], 1);
    case 3:
        if (gRoomCamerasCurrent[0] == j->args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[gRoomCamerasCurrent[0]].used = 0;
        }
        PlayerFlag_Put(j->args[0], 0, j->player);
        Job_Clear(j);
        Actor_QueueReaction(OUR_ACTOR, 0);
        break;
    }
}

/* As tick_optional_notification_prompt_flag64, but an event flag that is set already counts as yes, and no sets the
   player flag instead of clearing it.
   File 1 only. */
void tick_prompt_with_flag64_completion(Job *j) {
    s32 id;

    set_callback_cancel_phase(j, 3, 1);
    if (FlagTest(gEventFlags, j->args[1])) {
        j->step = 2;
    }
    switch (j->step) {
    case 0:
        id = j->args[2];
        if (id != 0xFF) {
            publish_selected_notification_ID_duration_and_active_record_candidate(id, 0xFFFF);
        }
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        j->step++;
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 3);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        break;
    case 2:
        EvFlag_PutAsOurs(j->args[1], 1);
        if (gRoomCamerasCurrent[0] == j->args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[gRoomCamerasCurrent[0]].used = 0;
        }
        PlayerFlag_Put(j->args[0], 0, j->player);
        Job_Clear(j);
        break;
    case 3:
        if (gRoomCamerasCurrent[0] == j->args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[gRoomCamerasCurrent[0]].used = 0;
        }
        PlayerFlag_Put(j->args[0], 1, j->player);
        Job_Clear(j);
        break;
    }
}

/* Spot record read by Job_ClaimSpotAndRunPoseAction (yaw, optional completion flag, and room part index). */
typedef struct {
    u8 pad0[0x48];
    s32 yaw;            /* 0x48 */
    u8 pad4C[0x58 - 0x4C];
    s32 flagMode;       /* 0x58 */
    s32 flagId;         /* 0x5C */
    u8 pad60[0x78 - 0x60];
    s32 part;           /* 0x78 */
} PoseSpotAction;

/* Job work block used by Job_ClaimSpotAndRunPoseAction. */
typedef struct {
    u8 pad0[3];
    u8 unk3;            /* 0x03 */
    s8 step;            /* 0x04 */
    u8 pad5[7];
    s16 timerC;         /* 0x0C */
    u8 padE[0x60 - 0xE];
    s32 args[4];        /* 0x60 */
    u8 pad70[0x100 - 0x70];
    u8 player;          /* 0x100 */
} PoseActionJob;

/* Spot record read by Job_ClaimSpotAndQueueReaction3 (yaw and room part index). */
typedef struct {
    u8 pad0[0x48];
    s32 yaw;            /* 0x48 */
    u8 pad4C[0x78 - 0x4C];
    s32 part;           /* 0x78 */
} PoseSpot;

s32 test_selected_control_lock_byte_or_player_BA0_mask80000_candidate(void);
void func_340310(s32 rx, s32 ry, s32 rz, f32 *m);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void str_play_vol(void *name, s32 frames, s32 lines);
void clear_gameplay_ui_owner_gate_and_close_candidate(void);
extern u8 D_00470090[];
extern f32 D_006D7840[];
extern f32 D_006D7828[];
extern u8 D_0070E2A0[];

#ifdef VERSION_F1
/* Job: claims timed slot args[0] for our player, walks the player to spot args[1] (offset D_006D7840 from its part
   matrix, door action 0x13, reaction 4 then 0xF after 60 frames), plays D_0070E2A0 for character 1 or queues reaction
   0x11 and sets the spot's event/player flag, and releases the claim when done or interrupted.
   File 1 only. */
void Job_ClaimSpotAndRunPoseAction(PoseActionJob *j) {
    DrawObjFull *p;
    PoseSpotAction *s;
    f32 off[4];
    f32 at[4];
    f32 m[16];

    if (test_selected_control_lock_byte_or_player_BA0_mask80000_candidate()) {
        if (j->step != 6) {
            j->step = 7;
        }
    } else if (j->step == 6) {
        gGame.unkB9 = 2;
    } else {
        gGame.unkB9 = 3;
    }
    p = OUR_ACTOR;
    s = (PoseSpotAction *)j->args[1];
    if (p->status & 0x20000) {
        if (j->step != 6 && j->step != 7) {
            j->step = 7;
            Actor_QueueReaction(p, 0);
        }
    }
    switch (j->step) {
    case 0:
        request_or_release_timed_claim_slot_using_local_session_owner(j->args[0], 1, 0x12C);
        j->step++;
        j->unk3 = 9;
        Actor_QueueReaction(p, 5);
        j->args[3] = 0;
        break;
    case 1:
        switch (classify_timed_claim_slot_against_local(j->args[0])) {
        case 0:
            j->step = 2;
            break;
        case 1:
            Actor_QueueReaction(p, 0);
            j->step = 7;
            break;
        case 2:
            break;
        }
        break;
    case 2:
        *(s16 *)&j->args[2] = 0x3C;
        func_340310(0, s->yaw, 0, m);
        flmatGetTrans(at, D_00470090 + s->part * 0x40 + 0xB20);
        p->doorAction = 0x13;
        p->standHeading = s->yaw;
        p->doorModel = s->part;
        flvecApplyMat33(off, D_006D7840, m);
        func_003404F0(p->standPos, at, off);
        Actor_QueueReaction(p, 4);
        j->step = 3;
        break;
    case 3:
        if (--(*(s16 *)&j->args[2]) == 0) {
            Actor_QueueReaction(p, 0xF);
            j->step = 4;
        }
        break;
    case 4:
        if (p->character == 1) {
            str_play_vol(D_0070E2A0, 0x3C, 1);
            j->step = 8;
            j->timerC = 0x1E;
            break;
        }
        j->step = 5;
        /* fall through */
    case 5:
        func_340310(0, s->yaw, 0, m);
        flmatGetTrans(at, D_00470090 + s->part * 0x40 + 0xB20);
        p->standHeading = s->yaw;
        p->doorModel = s->part;
        flvecApplyMat33(off, D_006D7840, m);
        func_003404F0(p->standPos, at, off);
        Actor_QueueReaction(p, 0x11);
        j->step = 6;
        if (s->flagMode == 1) {
            EvFlag_PutAsOurs(s->flagId, 1);
        } else if (s->flagMode == 2) {
            PlayerFlag_Put(s->flagId, 1, j->player);
        }
        break;
    case 6:
        if (p->motionKind == 0x2B && p->act[1] == 0x6D && j->args[3] != 0) {
            clear_gameplay_ui_owner_gate_and_close_candidate();
            Actor_QueueReaction(p, 0x1C);
            j->step = 7;
        }
        break;
    case 9:
        if ((u8)D_0048BF50[0] == 0 && (p->flags & 0x40)) {
            j->step = j->unk3;
            j->unk3 = 9;
            break;
        }
#ifdef VERSION_F1_PAL
        Actor_QueueReaction(p, 0);
#endif
        /* fall through */
    case 7:
        if (s->flagMode == 2) {
            PlayerFlag_Put(s->flagId, 0, j->player);
        }
        request_or_release_timed_claim_slot_using_local_session_owner(j->args[0], 0, 0);
        Job_Clear((Job *)j);
        break;
    case 8:
        if (j->args[3] != 0) {
            Actor_QueueReaction(p, 0x27);
            j->step = 7;
        } else if (--j->timerC < 0) {
            Actor_QueueReaction(p, 0x10);
            j->step = 7;
        }
        break;
    }
}

/* Job: asks for timed claim args[0] for our player (waiting in reaction 5); once granted, sets the player's standing
   place and heading from spot args[1] (offset D_006D7828 from its part matrix) and queues reaction 3, or plays sound
   D_0070E2A0 for character 1. Step 6 resumes the step saved in unk3 when D_0048BF50 is 0 and flag 0x40 is set;
   otherwise, and at step 5, the claim is released and the job ends.
   File 1 only. */
void Job_ClaimSpotAndQueueReaction3(Job *j) {
    DrawObjFull *p;
    PoseSpot *s;
    f32 off[4];
    f32 at[4];
    f32 m[16];

    if (j->step < 4) {
        if (test_selected_control_lock_byte_or_player_BA0_mask80000_candidate()) {
            j->step = 5;
        } else {
            gGame.unkB9 = 3;
        }
    }
    p = OUR_ACTOR;
    s = (PoseSpot *)j->args[1];
    switch (j->step) {
    case 0:
        request_or_release_timed_claim_slot_using_local_session_owner(j->args[0], 1, 0x12C);
        j->step++;
        j->unk3 = 6;
        Actor_QueueReaction(p, 5);
        break;
    case 1:
        if (p->status & 0x20000) {
            j->step = 5;
            Actor_QueueReaction(p, 0);
            break;
        }
        switch (classify_timed_claim_slot_against_local(j->args[0])) {
        case 0:
            j->step = 2;
            break;
        case 1:
            Actor_QueueReaction(p, 0);
            j->step = 5;
            break;
        case 2:
            break;
        }
        break;
    case 2:
        if (p->status & 0x20000) {
            j->step = 5;
            Actor_QueueReaction(p, 0);
            break;
        }
        j->step = 3;
        if (p->character == 1 && j->step == 3) {
            str_play_vol(D_0070E2A0, 0x3C, 1);
            j->step = 5;
        }
        if (j->step == 5) {
            Actor_QueueReaction(p, 0);
        }
        break;
    case 3:
        if (p->status & 0x20000) {
            j->step = 5;
            Actor_QueueReaction(p, 0);
            break;
        }
        func_340310(0, s->yaw, 0, m);
        flmatGetTrans(at, D_00470090 + s->part * 0x40 + 0xB20);
        p->standHeading = s->yaw;
        p->doorModel = s->part;
        flvecApplyMat33(off, D_006D7828, m);
        func_003404F0(p->standPos, at, off);
        Actor_QueueReaction(p, 3);
        j->step = 4;
        break;
    case 4:
        break;
    case 6:
        if ((u8)D_0048BF50[0] == 0 && (p->flags & 0x40)) {
            j->step = j->unk3;
            j->unk3 = 6;
            break;
        }
#ifdef VERSION_F1_PAL
        Actor_QueueReaction(p, 0);
#endif
    case 5:
        request_or_release_timed_claim_slot_using_local_session_owner(j->args[0], 0, 0);
        j->interaction.hasClaim = 0;
        Job_Clear(j);
        break;
    }
}
#endif

/* Both games. */
u16 select_admitted_response_motion_avoiding_previous_candidate_from_direction_and_impact_class(DrawObjFull *o, u8 dir) {
    u16 cand[4];
    u8 cls;
    u8 i;
    u8 n;
    u16 *ids;
    u16 *motions;
    u8 cnt;
    s32 dofs;

    if (o->act[1] == 0x40) {
        cls = 3;
    } else {
        cls = o->hitStrength;
        if (o->hitFlags & 1) {
            return 0x1049;
        }
    }
    memset(cand, 0, 8);
    dofs = dir << 5;
    ids = (u16 *)((cls << 3) + ((s32)D_006F1730 + dofs));
    i = n = 0;
    motions = (u16 *)((cls << 3) + ((s32)D_006F1770 + dofs));
    for (; (u8)i < 4; i++) {
        if (ids[i] != 0 && lookup_actor_current_descriptor_motion_variant_entry_candidate(o, ids[i]) != 0 && FIELD(o, u16, CHR_VER(0xC32, 0xC42)) != motions[i]) {
            cand[n++] = motions[i];
        }
    }
    cnt = n;
    if (cnt == 0) {
        return FIELD(o, u16, CHR_VER(0xC32, 0xC42));
    }
    return cand[random_number(1) % cnt];
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_31_f2.c. */
/* Sweeps the point `ref` (on the actor's skeleton, or its own bone) from where the record last saw it to where it is now:
   against the actor grid (kind 1, twice with different masks) and then the scene grid (kind 2); a hit sets rec->hit and *hit, an
   actor of type 9 is told the hit position, normal and the scene hit kind 0x81. Returns 1 or 2 for the grid a-contact kinds that
   the caller reacts to, 0 otherwise.
   match: IdF32 around the first addend and IdS32 around the bone offset are identity inlines (load order, address sum order);
   found is tested with `& 0xFF`; the vector copies are struct assignments through casts.
   File 1 only. */
s32 query_cached_owner_point_sweep_with_radius_against_actors_and_scene_candidate(ContactRec *rec, DrawObjFull *a, SweepRef *ref, u32 *out, s32 *hit) {
    u8 kind;
    u32 flags;
    Vec3 prev;
    Vec3 cur;
    f32 nrm[3];
    f32 pa[3];
    f32 pb[3];
    u8 found;
    SweepPoint *p;
    f32 *m;
    s32 ret = 0;

    p = ref->pt;
    if (a->type == 2 && a->act[0] == 3) {
        return 0;
    }
    if (p->bone == 0xFFFF) {
        flvecApplyMat33(&cur.x, p->v, (f32 *)((u8 *)a + 0x50));
        cur.x += IdF32(a->pos[0]);
        cur.y += a->pos[1];
        cur.z += a->pos[2];
    } else {
        m = *(f32 **)((s32)a->model + IdS32(p->bone << 2) + 0x820);
        flvecApplyMat33(&cur.x, p->v, m);
        cur.x += IdF32(m[12]);
        cur.y += m[13];
        cur.z += m[14];
    }
    if (rec->hasLast == 0) {
        prev = cur;
        rec->hasLast = 1;
    } else {
        prev = *(Vec3 *)rec->last;
    }
    *(Vec3 *)rec->last = cur;
    if (Hit_SweepBall((f32)(u32)p->radius, rec, &prev.x, &cur.x) == 0) {
        if (rec->flags & 0x10) {
            found = 0;
            if (!(rec->info[22] & 8)) {
                if (query_grid_a_radius_contact_with_fixed_two_by_two_neighborhood_candidate((f32)(u32)p->radius, &prev.x, &cur.x, rec->hitPos, nrm, 0x24002, 0, &flags) == 1) {
                    *out = ((flags & 0xFFFF0000) >> 16 & 0xF00) >> 8;
                    if (flags & 2) {
                        if (D_004747C1[*out * 0x60] == 0) {
                            ret = 1;
                        }
                    } else {
                        ret = 2;
                        *out += 0x10;
                    }
                    rec->hit = 1;
                    *hit = 1;
                    if (a != NULL) {
                        if (a->type == 9) {
                            FIELD(a, Vec3, 0x154) = *(Vec3 *)rec->hitPos;
                            FIELD(a, Vec3, 0x160) = *(Vec3 *)nrm;
                        }
                    }
                    found = 1;
                }
            }
            if (!(found & 0xFF)) {
                if (query_grid_a_radius_contact_with_fixed_two_by_two_neighborhood_candidate((f32)(u32)p->radius, &prev.x, &cur.x, rec->hitPos, nrm, 0x2FFFF, 0x4002, &flags) == 1) {
                    rec->hit = 1;
                    *hit = 1;
                    if (a != NULL) {
                        if (a->type == 9) {
                            FIELD(a, Vec3, 0x154) = *(Vec3 *)rec->hitPos;
                            FIELD(a, Vec3, 0x160) = *(Vec3 *)nrm;
                        }
                    }
                }
            }
        }
        if (rec->hit == 0) {
            if (Grid_FirstTriangleHit(&prev.x, &cur.x, pa, pb, 0, 0, &kind) == 1) {
                rec->hit = 2;
                *hit = 1;
                if (a->type == 9) {
                    if (kind == 0x81) {
                        a->inWater = 1;
                    }
                }
            }
        }
        if (rec->hit != 0) {
            if (!(rec->info[22] & (1 << rec->hit))) {
                Eff_SpawnPlayerHitByFloor(rec, pa, nrm, pb, kind);
            }
        }
    } else {
        *hit = 1;
    }
    if (*hit != 0) {
        rec->unk28++;
    }
    return ret;
}
