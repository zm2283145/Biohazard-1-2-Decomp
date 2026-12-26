#ifdef UPSTREAM_F2_PORT
/* FILE 2 ONLY | include > room_puzzle_jobs_f2.h */
#ifndef ROOM_PUZZLE_JOBS_F2_H
#define ROOM_PUZZLE_JOBS_F2_H

#include "common.h"
#include "object.h"

/* The room's models as the puzzle uses them. */
typedef struct {
    u8 unk0[0x8A0];
    u8 flags[0x80];     /* 0x8A0: per model slot: 0x80 hides it */
} CountModels;

/* The work area of the countdown's puzzle. */
typedef struct {
    u8 unk0[8];
    s32 camera;         /* 0x08: the room camera that watches, 0xFF: none */
    u8 unkC[0x18 - 0xC];
    s16 wanted;         /* 0x18: how many are wanted, by difficulty */
    s32 slot;           /* 0x1C: the model slot it changes */
    u16 wait;           /* 0x20: frames until the next step */
    u16 firstHeld;      /* 0x22 */
    u16 secondHeld;     /* 0x24 */
} CountWork;

typedef struct {
    u8 unk0[3];
    s8 stepBefore;      /* 0x03 */
    s8 step;            /* 0x04 */
    u8 unk5[0x60 - 5];
    CountWork w;        /* 0x60 */
    u8 unk88[0x100 - 0x88];
    u8 player;          /* 0x100 */
} CountJob;

/* What the camera code keeps for each room camera. */
typedef struct {
    u8 used;            /* 0x00 */
    u8 unk1[0x198 - 1];
} CameraUse;

/* Flag words, read again each time. */
typedef struct {
    u32 w[0x60];
} FlagWords;

extern CountModels D_00470090;
extern DrawObjFull gPlayers[];
extern u8 gGamePlayerNo[];
extern u8 gGameDifficulty[];
extern u8 gRoomCamerasCurrent[];
extern s16 D_003AEF56[];
extern CameraUse D_003AEF84[];
extern FlagWords gEventFlags;

u8 resolve_resource_byte_id_table32(u8 model);
u16 func_0058B600(void);
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 n, u16 v);
void EvFlag_PutAsOurs(s32 id, s32 on);
void request_bank2_sound_remapped(f32 *pos, s32 id);
void Actor_QueueReaction(DrawObjFull *o, u8 code);
void display_indexed_task_message_without_extra_parameter_candidate(s32 msg, u16 color);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
void Job_Clear();

#endif

#else
/* FILE 2 ONLY | include > room_puzzle_jobs_f2.h */
#ifndef ROOM_PUZZLE_JOBS_F2_H
#define ROOM_PUZZLE_JOBS_F2_H
/* FILE 2 ONLY | include > room_puzzle_jobs_f2.h */

#include "common.h"
#include "object.h"

/* The room's models as the puzzle uses them. */
typedef struct {
    u8 unk0[0x8A0];
    u8 flags[0x80];     /* 0x8A0: per model slot: 0x80 hides it */
} CountModels;

/* The work area of the countdown's puzzle. */
typedef struct {
    u8 unk0[8];
    s32 camera;         /* 0x08: the room camera that watches, 0xFF: none */
    u8 unkC[0x18 - 0xC];
    s16 wanted;         /* 0x18: how many are wanted, by difficulty */
    s32 slot;           /* 0x1C: the model slot it changes */
    u16 wait;           /* 0x20: frames until the next step */
    u16 firstHeld;      /* 0x22 */
    u16 secondHeld;     /* 0x24 */
} CountWork;

typedef struct {
    u8 unk0[3];
    s8 stepBefore;      /* 0x03 */
    s8 step;            /* 0x04 */
    u8 unk5[0x60 - 5];
    CountWork w;        /* 0x60 */
    u8 unk88[0x100 - 0x88];
    u8 player;          /* 0x100 */
} CountJob;

/* What the camera code keeps for each room camera. */
typedef struct {
    u8 used;            /* 0x00 */
    u8 unk1[0x198 - 1];
} CameraUse;

/* Flag words, read again each time. */
typedef struct {
    u32 w[0x60];
} FlagWords;

extern CountModels D_00470090;
extern DrawObjFull gPlayers[];
extern u8 gGamePlayerNo[];
extern u8 gGameDifficulty[];
extern u8 gRoomCamerasCurrent[];
extern s16 D_003AEF56[];
extern CameraUse D_003AEF84[];
extern FlagWords gEventFlags;

u8 resolve_resource_byte_id_table32(u8 model);
u16 func_0058B600(void);
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 n, u16 v);
void EvFlag_PutAsOurs(s32 id, s32 on);
void request_bank2_sound_remapped(f32 *pos, s32 id);
void Actor_QueueReaction(DrawObjFull *o, u8 code);
void display_indexed_task_message_without_extra_parameter_candidate(s32 msg, u16 color);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
void Job_Clear();


#endif

#endif
