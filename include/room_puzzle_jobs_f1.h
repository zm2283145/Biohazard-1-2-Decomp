#ifdef UPSTREAM_F2_PORT
/* FILE 1 ONLY | include > room_puzzle_jobs_f1.h */
#ifndef ROOM_PUZZLE_JOBS_F1_H
#define ROOM_PUZZLE_JOBS_F1_H
#include "ver.h"

#include "common.h"
#include "ctrl.h"
#include "object.h"

/* The room's models as the puzzles use them. */
typedef struct {
    u8 unk0[0x8A0];
    u8 flags[0x80];     /* 0x8A0: per model slot: 0x80 hides it */
    u8 unk920[0xB20 - 0x920];
    Mat44 pose[0x80];   /* 0xB20: per model slot */
} PuzzleModels;

/* A part of the room that moves by a task of its own. */
typedef struct {
    u8 unk0[4];
    u8 curve;           /* 0x04 */
    u8 unk5;
    u8 model;           /* 0x06: its model slot */
} PartMoveTask;

/* The work area of the three pieces' puzzle. */
typedef struct {
    u8 unk0[0x4A];
    u16 wait;           /* 0x4A: frames until the next step */
    s32 slot;           /* 0x4C: the model slot it changes */
} PiecesWork;

typedef struct {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5[0x60 - 5];
    PiecesWork w;       /* 0x60 */
} PiecesJob;

/* The work area of the dial's puzzle. */
typedef struct {
    s32 solved;         /* 0x00: 1: the dial may open (event flag 0x84) */
    s32 timeLeft;       /* 0x04: frames */
    s32 opening;        /* 0x08: 1 once both numbers were right */
    s32 dial;           /* 0x0C: which of the room's models the dial is */
    s16 codes[8][3];    /* 0x10: the pairs of numbers, two by difficulty */
    s16 code[3];        /* 0x40: the pair wanted */
    u16 tries;          /* 0x46: numbers given so far */
    u8 at;              /* 0x48: where the dial stands, 0 to 11 */
    u8 right;           /* 0x49: how many of the numbers were right */
    u16 wait;           /* 0x4A: frames until the next step */
    s32 slot;           /* 0x4C: the dial's model slot */
} DialWork;

typedef struct {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5[0x20 - 5];
    Mat44 pose;         /* 0x20: the dial's */
    DialWork w;         /* 0x60 */
    u8 unkB0[0x100 - 0xB0];
    u8 player;          /* 0x100 */
} DialJob;

typedef struct {
    u32 status;         /* 0x00 (a player's 0xBA0) */
    u8 unk4[CHARACTER_SIZE - 4];
} PuzzlePlayerStatus;

extern PuzzleModels D_00470090;
extern PuzzlePlayerStatus D_00477970[];
extern DrawObjFull gPlayers[];
extern u8 gGamePlayerNo[];
extern u8 gGameDifficulty[];
extern u8 gRoomCamerasCurrent[];
extern u32 D_0048C020[];
extern u32 D_0048AC14[];
extern u32 gEventFlags[];        /* the event flags */
extern u32 D_0048AC18[];

u8 resolve_resource_byte_id_table32(u8 model);
void *create_callback_task(void *owner, void *fn);
void Task_TurnRoomModelAboutY();
void Task_LiftRoomModelByCurve();
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 n, u16 v);
void RoomCamera_ReleaseForced(void);
void EvFlag_PutAsOurs(s32 id, s32 on);
void request_bank2_sound_remapped(f32 *pos, s32 id);
void Task_TurnRoomModelByCurve();
void Task_SlideRoomModelAlongX();
s32 Player_IsBusy(void);
void Actor_QueueReaction(DrawObjFull *o, u8 code);
u16 random_number(s32 n);
void flmatInit(void *m);
void flmatMul33(void *lpdst, const void *lpsrc1, const void *lpsrc2);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void bind_model_slot_to_external_pose_and_copy_current_pose(u8 k, Mat44 *m);
void unbind_model_slot_and_clear_external_pose_pointer(u8 k);
void display_indexed_task_message_without_extra_parameter_candidate(s32 msg, u16 color);
void display_indexed_task_message_and_two_confirmation_strings_candidate(s32 msg, u16 color);
s8 tick_confirmation_input_and_route_parent_task_phase_candidate();
void PlayerFlag_Put(u32 n, s32 on, u8 player);
void play_bank_sound_default(s32 id, s32 bank);
void Job_Clear();

#endif

#else
/* FILE 1 ONLY | include > room_puzzle_jobs_f1.h */
#ifndef ROOM_PUZZLE_JOBS_F1_H
#define ROOM_PUZZLE_JOBS_F1_H
/* FILE 1 ONLY | include > room_puzzle_jobs_f1.h */

#include "common.h"
#include "ctrl.h"
#include "object.h"

/* The room's models as the puzzles use them. */
typedef struct {
    u8 unk0[0x8A0];
    u8 flags[0x80];     /* 0x8A0: per model slot: 0x80 hides it */
    u8 unk920[0xB20 - 0x920];
    Mat44 pose[0x80];   /* 0xB20: per model slot */
} PuzzleModels;

/* A part of the room that moves by a task of its own. */
typedef struct {
    u8 unk0[4];
    u8 curve;           /* 0x04 */
    u8 unk5;
    u8 model;           /* 0x06: its model slot */
} PartMoveTask;

/* The work area of the three pieces' puzzle. */
typedef struct {
    u8 unk0[0x4A];
    u16 wait;           /* 0x4A: frames until the next step */
    s32 slot;           /* 0x4C: the model slot it changes */
} PiecesWork;

typedef struct {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5[0x60 - 5];
    PiecesWork w;       /* 0x60 */
} PiecesJob;

/* The work area of the dial's puzzle. */
typedef struct {
    s32 solved;         /* 0x00: 1: the dial may open (event flag 0x84) */
    s32 timeLeft;       /* 0x04: frames */
    s32 opening;        /* 0x08: 1 once both numbers were right */
    s32 dial;           /* 0x0C: which of the room's models the dial is */
    s16 codes[8][3];    /* 0x10: the pairs of numbers, two by difficulty */
    s16 code[3];        /* 0x40: the pair wanted */
    u16 tries;          /* 0x46: numbers given so far */
    u8 at;              /* 0x48: where the dial stands, 0 to 11 */
    u8 right;           /* 0x49: how many of the numbers were right */
    u16 wait;           /* 0x4A: frames until the next step */
    s32 slot;           /* 0x4C: the dial's model slot */
} DialWork;

typedef struct {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5[0x20 - 5];
    Mat44 pose;         /* 0x20: the dial's */
    DialWork w;         /* 0x60 */
    u8 unkB0[0x100 - 0xB0];
    u8 player;          /* 0x100 */
} DialJob;

typedef struct {
    u32 status;         /* 0x00 (a player's 0xBA0) */
    u8 unk4[CHARACTER_SIZE - 4];
} PuzzlePlayerStatus;

extern PuzzleModels D_00470090;
extern PuzzlePlayerStatus D_00477970[];
extern DrawObjFull gPlayers[];
extern u8 gGamePlayerNo[];
extern u8 gGameDifficulty[];
extern u8 gRoomCamerasCurrent[];
extern u32 D_0048C020[];
extern u32 D_0048AC14[];
extern u32 gEventFlags[];        /* the event flags */
extern u32 D_0048AC18[];

u8 resolve_resource_byte_id_table32(u8 model);
void *create_callback_task(void *owner, void *fn);
void Task_TurnRoomModelAboutY();
void Task_LiftRoomModelByCurve();
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 n, u16 v);
void RoomCamera_ReleaseForced(void);
void EvFlag_PutAsOurs(s32 id, s32 on);
void request_bank2_sound_remapped(f32 *pos, s32 id);
void Task_TurnRoomModelByCurve();
void Task_SlideRoomModelAlongX();
s32 test_selected_control_lock_byte_or_player_BA0_mask80000_candidate(void);
void Actor_QueueReaction(DrawObjFull *o, u8 code);
u16 random_number(s32 n);
void flmatInit(void *m);
void flmatMul33(void *lpdst, const void *lpsrc1, const void *lpsrc2);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void bind_model_slot_to_external_pose_and_copy_current_pose(u8 k, Mat44 *m);
void unbind_model_slot_and_clear_external_pose_pointer(u8 k);
void display_indexed_task_message_without_extra_parameter_candidate(s32 msg, u16 color);
void display_indexed_task_message_and_two_confirmation_strings_candidate(s32 msg, u16 color);
s8 tick_confirmation_input_and_route_parent_task_phase_candidate();
void PlayerFlag_Put(u32 n, s32 on, u8 player);
void play_bank_sound_default(s32 id, s32 bank);
void Job_Clear();


#endif

#endif
