/* FILE 1 ONLY | game > not sorted yet > not_sorted_yet_38_f1.c */
/* Not sorted yet. */

#include "common.h"
#include "room_model_keys.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "item.h"
#include "game.h"
#include "vu0.h"

typedef struct {
    f32 m[16];
} Mat4;

/* A task that moves a bound model slot along keyframes, and the task that spawned it. */
typedef struct SlotTask SlotTask;
/* The job block of the task that spawned a slot task, at 0x60 of it. */
typedef struct {
    u8 pad0[0x14];
    SlotTask *children[2]; /* 0x74 */
    u8 pad1C;
    u8 done;               /* 0x7D: how many of its children have finished */
} SlotJob;

typedef struct {
    u8 pad0[0x60];
    SlotJob job; /* 0x60 */
} SlotOwner;

struct SlotTask {
    u8 pad0[4];
    u8 moveIndex;           /* 0x04: its entry in D_0023B320 */
    u8 pad5;
    u8 slot;                /* 0x06: the model slot it moves */
    u8 pad7;
    u8 step;                /* 0x08: 0 start, 1 and 3 move, 2 wait, 4 and up clean up */
    u8 pad9[3];
    s16 time;               /* 0x0C: frames into the current key pair */
    s16 key;                /* 0x0E: the current key */
    u8 pad10[2];
    s16 delay;              /* 0x12: frames to wait in step 2 */
    u8 pad14[0x28 - 0x14];
    SlotOwner *owner;       /* 0x28 */
    u8 pad2C[4];
    Mat4 pose;              /* 0x30: the slot's matrix when it started; moved along x */
};

extern u8 D_00470090[];
extern u8 gOptionsHalfRate[];
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);
void unbind_model_slot_and_clear_external_pose_pointer(s32 slot);
void request_bank2_sound_remapped(f32 *pos, s32 a);
s32 Task_Free(void *p);

#define SLOT_MATRIX(slot) ((f32 *)(mats + ((slot) << 6) + 0xB20))
typedef struct {
    u8 unk0[5];
    u8 cur;
    s16 unk6;
    u8 unk8[0x34 - 8];
    u8 unk34;
    u8 unk35[0x198 - 0x35];
} Unk3AEF50;
extern Unk3AEF50 gRoomCameras[];
extern DrawObjFull gPlayers[];
extern u8 gGamePlayerNo[];
void Actor_QueueReaction(DrawObjFull *o, u8 code);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void Job_Clear(void *j);
typedef struct {
    Vec3 v[2];
} PosPair;
typedef struct {
    u8 pad[0x60];
    s32 idx;
} IdxView;
void create_pose_shot(s32 a, f32 *m, Vec3 *pos, s32 b);
void *Effect_SpawnStandard(void *m, Vec3 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
void construct_dual_pool_blue_tinted_transient_light_from_surface_query_candidate(Vec3 *pos);

PosPair D_007083E0 = {
    { { 6365.0f, 170.0f, 7902.0f }, { 8545.0f, 175.0f, 7835.0f } },
};

PosPair D_00708400 = {
    { { 6365.0f, 170.0f, 7902.0f }, { 8545.0f, 175.0f, 7835.0f } },
};

/* Slides a model slot along a keyframed horizontal path in two moves with a delay between them, tells the job that
   started it when each move is done, and releases the slot at the end.
   File 1 only. */
void Task_SlideModelSlotKeyframes(SlotTask *t) {
    MoveKey *key;
    f32 x;
    Vec3 local;
    Vec3 step;
    s8 i;
    u8 *mats;
    f32 *localZ;
    f32 *localY;
    f32 *stepZ;

    mats = D_00470090;
    switch (t->step) {
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        t->pose = ((Mat4 *)(mats + 0xB20))[t->slot];
        bind_model_slot_to_external_pose_and_copy_current_pose(t->slot, &t->pose);
        request_bank2_sound_remapped(&SLOT_MATRIX(t->slot)[12], 0x19);
        break;
    case 1:
    case 3:
        i = 0;
        /* match: the original keeps these three addresses in saved registers, so they are pointers of their own. */
        localZ = &local.z;
        localY = &local.y;
        stepZ = &step.z;
        for (; i < gOptionsHalfRate[0] + 1; i++) {
            key = &D_0023B320[t->moveIndex][t->key];
            x = (key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            x += key[0].offset;
            t->time++;
            if (key[1].frame <= t->time) {
                key++;
                t->key++;
            }
            if (key[1].frame < 0) {
                t->step++;
                if (t->owner != NULL) {
                    t->owner->job.done++;
                }
            }
            local.x = x;
            *localY = *localZ = 0.0f;
            flvecApplyMat33(&step.x, &local.x, t->pose.m);
            {
                f32 *m = SLOT_MATRIX(t->slot);

                t->pose.m[12] = m[12] + step.x;
            }
            {
                f32 *m = SLOT_MATRIX(t->slot);

                t->pose.m[14] = m[14] + *stepZ;
            }
        }
        break;
    case 2:
        if (--t->delay <= 0) {
            if (t->owner != NULL) {
                t->owner->job.done++;
            }
            request_bank2_sound_remapped(&SLOT_MATRIX(t->slot)[12], 0x1A);
            t->step++;
            t->time = 0;
            t->key = 0;
            t->moveIndex++;
        }
        break;
    default: {
        SlotJob *job = &t->owner->job;

        for (i = 0; i < 2; i++) {
            if (job->children[i] == t) {
                job->children[i] = NULL;
            }
        }
    }
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        Task_Free(t);
        break;
    }
}

/* Lets go of the room camera this job held (if it is still the current one), puts the local player's character back
   to reaction 0, drops the job's player flag and ends the job.
   File 1 only. */
void Job_ReleaseCameraAndPlayerFlag(u8 *j) {
    s32 slot = FIELD(j, s32, 0x6C);

    if (slot != 0xFF) {
        u8 cur = gRoomCameras[0].cur;

        if (cur == slot) {
            gRoomCameras[0].unk6 = 0;
            gRoomCameras[cur].unk34 = 0;
        }
    }
    Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 0);
    PlayerFlag_Put(FIELD(j, s32, 0x60), 0, FIELD(j, u8, 0x100));
    Job_Clear(j);
}

/* The job of the two-model choice: which model (2 or 3 of the room) is picked, and the one that blinks. */
typedef struct {
    s32 flag;           /* 0x60 */
    s32 unk64;          /* 0x64 */
    u8 unk68[4];
    s32 choice;         /* 0x6C: the model id picked, 2 or 3 */
    u8 unk70[0xAA - 0x70];
    u16 blink;          /* 0xAA: the blink (and wait) counter */
    s32 model;          /* 0xAC: the room model slot in use */
} PickWork;

typedef struct {
    u8 pad0[4];
    s8 step;            /* 0x04 */
    u8 pad5[0x60 - 5];
    PickWork w;         /* 0x60 */
    u8 padB0[0x100 - 0xB0];
    u8 player;          /* 0x100 */
} PickModelJob;

extern u32 gMenuPad[];
extern u32 D_0048C020[];
extern u32 D_0048AD9C[];
extern u32 D_0048AC14[];
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 n, u16 v);
void *create_callback_task(void *owner, void *fn);
u8 resolve_resource_byte_id_table32(u8 id);
void RoomCamera_ReleaseForced(void);
s32 test_selected_control_lock_byte_or_player_BA0_mask80000_candidate(void);
void display_indexed_task_message_without_extra_parameter_candidate(s32 msg, u16 color);
void play_bank_sound_default(s32 id, s32 a);
void Task_SlideRoomModelAlongY(void *task);
void EvFlag_PutAsOurs(s32 id, s32 on);

/* The two-model choice of the room: our player is held (reaction 5) while left and right pick model 2 or 3, the
   picked one blinking; confirming slides it along y (Task_SlideRoomModelAlongY) and then, unless event flag 0x7B is
   set (message 0xA2), sets event flag 0x7A, and 0x96 too when the pick fits player flags 0x26 to 0x29. Cancelling ends it
   (turning player flag 0x39 off and 0x3D on when 0x39 is set).
   File 1 only. */
void Job_PickOneOfTwoModels(PickModelJob *j) {
    PickWork *w = &j->w;
    u8 *shown = D_00470090;
    u8 *t;
    u32 pad;

    if ((gPlayers[gGamePlayerNo[0]].status & 0x20000) ||
        test_selected_control_lock_byte_or_player_BA0_mask80000_candidate()) {
        j->step = 6;
    }
    switch (j->step) {
    case 0:
        j->step = 1;
        Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 5);
        FIELD(&gPlayers[gGamePlayerNo[0]], u8, 0xAD4) = 2;
        publish_selected_notification_ID_duration_and_active_record_candidate(2, 0xFFFF);
        return;
    case 1:
        j->step = 3;
        w->choice = 2;
        break;
    case 3:
        j->step = 5;
        w->unk64 = 0x4650;
        display_indexed_task_message_without_extra_parameter_candidate(0xA1, 0x28);
        w->blink = 20;
        break;
    case 5:
        pad = gMenuPad[0];
        if (pad & 4) {
            w->model = resolve_resource_byte_id_table32(3);
            shown[w->model + 0x8A0] &= 0x7F;
            w->choice = 2;
            request_bank2_sound_remapped(NULL, 0xA9);
        } else if (pad & 8) {
            w->model = resolve_resource_byte_id_table32(2);
            shown[w->model + 0x8A0] &= 0x7F;
            w->choice = 3;
            request_bank2_sound_remapped(NULL, 0xA9);
        }
        pad = D_0048C020[0];
        if (pad & 0x20) {
            j->step = 8;
            play_bank_sound_default(0xC, 0);
            w->model = resolve_resource_byte_id_table32(2);
            shown[w->model + 0x8A0] &= 0x7F;
            w->model = resolve_resource_byte_id_table32(3);
            shown[w->model + 0x8A0] &= 0x7F;
        } else if (pad & 0x10) {
            j->step = 6;
            w->model = resolve_resource_byte_id_table32(2);
            shown[w->model + 0x8A0] &= 0x7F;
            w->model = resolve_resource_byte_id_table32(3);
            shown[w->model + 0x8A0] &= 0x7F;
        } else {
            w->model = resolve_resource_byte_id_table32(w->choice);
            if (--w->blink == 0) {
                w->blink = 20;
            }
            if (w->blink < 11) {
                shown[w->model + 0x8A0] |= 0x80;
            } else if (--w->blink < 21) {
                shown[w->model + 0x8A0] &= 0x7F;
            }
        }
        break;
    case 6:
        j->step = 7;
        w->model = resolve_resource_byte_id_table32(2);
        shown[w->model + 0x8A0] &= 0x7F;
        w->model = resolve_resource_byte_id_table32(3);
        shown[w->model + 0x8A0] &= 0x7F;
        break;
    case 7:
        j->step = 10;
        if (D_0048AC14[0] & 0x2000000) {
            PlayerFlag_Put(0x39, 0, j->player);
            PlayerFlag_Put(0x3D, 1, j->player);
        }
        break;
    case 8:
        if (--w->blink > 0) {
            break;
        }
        j->step = 9;
        w->blink = 60;
        if ((t = create_callback_task(j, Task_SlideRoomModelAlongY)) != NULL) {
            t[6] = resolve_resource_byte_id_table32(w->choice);
        }
        break;
    case 9:
        if (--w->blink > 0) {
            break;
        }
        j->step = 10;
        if (D_0048AD9C[0] & 0x8000000) {
            display_indexed_task_message_without_extra_parameter_candidate(0xA2, 0x28);
            break;
        }
        if (D_0048AC14[0] & 0x40) {
            if (w->choice == 2) {
                EvFlag_PutAsOurs(0x7A, 1);
            } else {
                EvFlag_PutAsOurs(0x7A, 1);
                EvFlag_PutAsOurs(0x96, 1);
            }
        }
        if (D_0048AC14[0] & 0x80) {
            if (w->choice == 2) {
                EvFlag_PutAsOurs(0x7A, 1);
            } else {
                EvFlag_PutAsOurs(0x7A, 1);
                EvFlag_PutAsOurs(0x96, 1);
            }
        }
        if (D_0048AC14[0] & 0x100) {
            if (w->choice == 2) {
                EvFlag_PutAsOurs(0x7A, 1);
                EvFlag_PutAsOurs(0x96, 1);
            } else {
                EvFlag_PutAsOurs(0x7A, 1);
            }
        }
        if (D_0048AC14[0] & 0x200) {
            if (w->choice == 2) {
                EvFlag_PutAsOurs(0x7A, 1);
                EvFlag_PutAsOurs(0x96, 1);
            } else {
                EvFlag_PutAsOurs(0x7A, 1);
            }
        }
        break;
    case 10:
        RoomCamera_ReleaseForced();
        Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 0);
        Job_Clear(j);
        break;
    }
}

/* Spawns a pose shot, effect 142 and a blue light at one of two preset positions (picked by the job), plays sound
   198 and ends the job.
   File 1 only. */
void Job_SpawnShotEffectAndLight(IdxView *j) {
    f32 m[16];
    PosPair b;
    PosPair a;

    b = D_007083E0;
    a = D_00708400;
    flmatInit(m);
    create_pose_shot(0, m, &b.v[j->idx], 2);
    Effect_SpawnStandard(0, &a.v[j->idx], 0, 0x8E, -1, 0x1A193);
    request_bank2_sound_remapped(0, 0xC6);
    construct_dual_pool_blue_tinted_transient_light_from_surface_query_candidate(&a.v[j->idx]);
    Job_Clear(j);
}

/* The job that turns the room's models: Task_TurnRoomModelWithOwner reads its turn (0xE: 1 one way, 2 the other,
   255 let go) and its height (0x54). */
typedef struct {
    u8 pad0[4];
    s8 step;          /* 0x04 */
    u8 pad5[7];
    s16 wait;         /* 0x0C */
    s16 turn;         /* 0x0E */
    u8 pad10[0x54 - 0x10];
    f32 height;       /* 0x54 */
    u8 pad58[0x60 - 0x58];
    s32 first;        /* 0x60: the first model slot to turn */
    u8 pad64[0x100 - 0x64];
    u8 player;        /* 0x100 */
} TurnModelsJob;

extern f32 D_00239DA8;
extern s32 gScriptGlobalMask[];
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 n, u16 v);
void *create_callback_task(void *owner, void *fn);
u8 resolve_resource_byte_id_table32(u8 id);
void Task_TurnRoomModelWithOwner(void *task);
void RoomCamera_ReleaseForced(void);
void TimedText_ShowMode0(s32 msg, s32 duration);
s32 test_selected_control_lock_byte_or_player_BA0_mask80000_candidate(void);

/* Turns the room's models and back: it holds the local player (reaction 5), starts a Task_TurnRoomModelWithOwner
   for each model slot from first to 3, turns them one way for 45 frames while they sink (sound 200), sets bit
   0x100000 of gScriptGlobalMask, swaps bit 0x40000 for 0x80000 after 90 frames, turns them back for 45 frames while
   they rise (sound 0xCD), then lets them go, puts the bits back, frees the player and the camera and shows message
   0xF1 (setting player flag 0x58) when it started from slot 0, or 0xF0. It skips to the end when the player is
   held (status 0x20000) or lost control.
   File 1 only. */
void Job_TurnRoomModelsAndBack(TurnModelsJob *j) {
    u8 *task;
    s32 i;

    switch (j->step) {
    case 0:
        publish_selected_notification_ID_duration_and_active_record_candidate(4, 0xFFFF);
        Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 5);
        FIELD(&gPlayers[gGamePlayerNo[0]], u8, 0xAD4) = 2;
        j->step = 1;
        for (i = j->first; i < 4; i++) {
            if ((task = create_callback_task(j, Task_TurnRoomModelWithOwner)) != NULL) {
                task[6] = resolve_resource_byte_id_table32(i);
                task[4] = i;
            }
        }
        j->wait = 30;
        j->height = 0.0f;
        j->turn = 0;
        break;
    case 1:
        j->wait = 45;
        j->step = 2;
        j->turn = 1;
        request_bank2_sound_remapped(0, 200);
        break;
    case 2:
        j->height -= D_00239DA8;
        if (--j->wait <= 0) {
            gScriptGlobalMask[0] |= 0x100000;
            j->wait = 90;
            j->turn = 0;
            j->step = 3;
        }
        break;
    case 3:
        if (--j->wait <= 0) {
            gScriptGlobalMask[0] &= ~0x40000;
            gScriptGlobalMask[0] &= ~0x100000;
            gScriptGlobalMask[0] |= 0x80000;
            j->step = 4;
            j->wait = 20;
        }
        break;
    case 4:
        if (--j->wait <= 0) {
            j->wait = 45;
            j->turn = 2;
            j->step = 5;
            request_bank2_sound_remapped(0, 0xCD);
        }
        break;
    case 5:
        j->height += D_00239DA8;
        if (--j->wait <= 0) {
            j->wait = 20;
            j->step = 6;
            j->turn = 0;
        }
        break;
    case 6:
        if (--j->wait <= 0) {
            j->step = 7;
            j->turn = 0xFF;
        }
        break;
    case 7:
        gScriptGlobalMask[0] &= ~0x80000;
        gScriptGlobalMask[0] |= 0x40000;
        Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 0);
        RoomCamera_ReleaseForced();
        if (j->first == 0) {
            PlayerFlag_Put(0x58, 1, j->player);
            TimedText_ShowMode0(0xF1, 0x3C);
        } else {
            TimedText_ShowMode0(0xF0, 0x3C);
        }
        Job_Clear(j);
        break;
    }
    if ((gPlayers[gGamePlayerNo[0]].status & 0x20000) || test_selected_control_lock_byte_or_player_BA0_mask80000_candidate()) {
        j->step = 7;
        j->turn = 0xFF;
    }
}
