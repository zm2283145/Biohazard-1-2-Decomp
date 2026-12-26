/* FILE 2 ONLY | include > room_camera_and_door_jobs_f2.h */
#ifndef ROOM_CAMERA_AND_DOOR_JOBS_F2_H
#define ROOM_CAMERA_AND_DOOR_JOBS_F2_H

#include "common.h"
#include "row_views_f2.h"
#include "options.h"
#include "game.h"
#include "job.h"
#include "motion_ref.h"
#include "enemy_step_messages_f2.h"
#include "effect.h"

typedef struct {
    u32 flags;
    u8 unk4[0x10FC];
} PlayerFlagsRow;

/* A byte of a room camera's row (0x198 bytes). */
typedef struct {
    u8 v;
    u8 unk1[0x197];
} CameraRowByte;

/* By room: which doors are open. */
typedef struct {
    u16 bits;
    u8 unk2[10];
} RoomDoorBits;

typedef struct {
    s16 v;
    u8 unk2[0x5E];
} DoorHalf;

/* What a flare burns at, as far as its kind. */
typedef struct {
    u8 unk0[0x36];
    u16 kind;
} FlarePlace;

/* An effect that stays with its owner, as this file fills it in. */
typedef struct {
    u8 on;              /* 0x00 */
    u8 unk1;
    u8 type;            /* 0x02 */
    u8 kind;            /* 0x03 */
    u8 number;          /* 0x04 */
    u8 unk5[9];
    s16 timer1;         /* 0x0E */
    s16 timer2;         /* 0x10 */
    u8 unk12[2];
    void *update;       /* 0x14 */
    void *draw;         /* 0x18 */
    u8 unk1C[8];
    void *target;       /* 0x24 */
    void *owner;        /* 0x28 */
    u8 unk2C[0x24];
    f32 mtx[16];        /* 0x50 */
    u8 unk90[0x160];
    void *follow;       /* 0x1F0 */
    void *model;        /* 0x1F4 */
    u8 unk1F8[8];
    s32 flags;          /* 0x200 */
    u16 id;             /* 0x204 */
} FlareEffect;

extern DrawObjFull gPlayers[];
extern MotRef D_00719060[];    /* by motion group and player: the motion */
extern PlayerFlagsRow D_47C8E8[];
extern u8 gRoomCamerasCurrent[];
extern s16 D_003AEF56[];
extern CameraRowByte D_003AEF84[];
extern u8 D_0048C007[];
extern u8 D_3B31F4[];    /* the player the light follows */
extern u8 D_3B31F5[];    /* 0 off, 1 from behind, 2 from the front */
extern u8 D_3B31D3[];
extern s8 D_3134CD[];
extern CameraRowByte D_3B3203[];
extern LightColour D_00719920[];
extern LightColour D_00719930[];
extern LightColour D_003060DC[];
extern LightColour D_003060FC[];
extern s32 D_313460[];
extern s32 D_313304[];
extern s32 D_313300[];
extern s32 D_3132FC[];
extern s32 D_31345C[];
extern u16 D_0024B0C4;
extern RoomDoorBits D_00490218[];
extern DoorByte D_0047972B[];
extern DoorHalf D_00479736[];
extern u8 D_00363950[];

void RoomLight_SetCurrent(u8 n);
s32 Task_Free();
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void activate_actor_animation_track_banks();
s32 Char_TakeMotionChange();
void Char_SaveStart();
void announce_own_player_left_room();
s32 is_locally_controlled_actor();
void or_primary_animation_track_flags_82();
void Char_StartMotionRef(DrawObjFull *o, f32 a, f32 b, MotRef *m);
void set_head_node_height_by_mode();
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 n, u16 v);
void display_indexed_task_message_without_extra_parameter_candidate();
void Job_Clear();
void start_switch_anim_1d(u8 n);
void start_switch_anim_c(u8 n);
Obj250L *Effect_AllocForId();
void func_00341EB0();
void Effect_UpdateFallingFlare();

void Job_HoldCameraFlag26(Job *job);
void Job_HoldCameraFlag27(Job *job);
void Job_HoldCameraFlag29(Job *job);
void Task_LightFollowPlayer(ActorF2 *task);
void Door_MendAndMoveSwitch(u8 room, u8 n);
void Effect_StartFiveFlares(void *owner, FlarePlace *at);
void Char_StepLeaveGame(ActorF2 *o);

#endif
