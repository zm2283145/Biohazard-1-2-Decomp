/* FILE 2 ONLY | include > room_jobs_f2.h */
#ifndef ROOM_JOBS_F2_H
#define ROOM_JOBS_F2_H

#include "common.h"
#include "object.h"
#include "job.h"
#include "actor_f2.h"

/* The task create_callback_task makes: what it calls back for, then the picture it uses. */
typedef struct {
    u8 unk0[6];
    s8 picture;         /* 0x06 */
} PictureTask;

/* A part of a room that turns while its timer runs. */
typedef struct {
    u8 unk0[4];
    u8 flags;           /* 0x04: 0x80 turns it the other way */
    u8 unk5;
    u8 part;            /* 0x06: which part of the room */
    u8 unk7[5];
    s16 timer;          /* 0x0C */
    u8 unkE[0x30 - 0xE];
    f32 mtx[16];        /* 0x30 */
} TurningPart;

typedef struct {
    u8 unk0[0xB20];
    f32 mtx[8][16];     /* 0xB20: each part's matrix */
} RoomParts;

/* Where a character is put for a scenario's reaction; a scenario below 0 ends the list. */
typedef struct {
    s32 scenario;
    s16 id;
    s16 heading;
    Vec3 pos;
    f32 walkOn;
} StandSpot;

typedef struct {
    Vec3 pos[3];
} ThreeSpots;

extern DrawObjFull gPlayers[];
extern u8 gFrameStep;
extern RoomParts D_00470090;
extern f32 D_0074E100[][3];             /* where the sound of a coin toss plays */
extern const ThreeSpots D_00750E60;
extern StandSpot D_00750FB0[];
extern s32 D_00751010[];                /* the order the steps are done in */
extern u32 D_00751040[];                /* the event flag of each step */
extern s32 (*D_007188F0[])(Job *job, DrawObjFull *o);

u16 random_number(s32 n);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
void request_bank2_sound_remapped(f32 *pos, s32 id);
void Job_Clear(Job *j);
s32 set_callback_cancel_phase();
void Actor_QueueReaction(DrawObjFull *o, u8 code);
void *create_callback_task(void *owner, void *fn);
u8 resolve_resource_byte_id_table32(u8 id);
void request_or_release_timed_claim_slot_using_local_session_owner(s32 i, s32 take, s16 value);
void show_obtained_file(s32 file);
void FlagBank_Set(u32 n);
void EvFlag_PutAsOurs(s32 id, s32 on);
struct Shot *Shot_CreateAt();
s32 Job_CheckGuideStep();
void func_0070AE60(void);

void Job_StartCallbackAndRelease(Job *job);
void Job_RunClaimSteps(Job *job);
void Job_ShowObtainedFile(Job *job);
void Job_RollSoundAndFlag(Job *job);
void Job_StartThreeEffects(Job *job);
void RoomPart_TurnByTimer(TurningPart *part);
void Job_SendToListedSpot(Job *job, ActorF2 *o);
void Job_RunFirstUnsetStep(Job *job);

#endif
