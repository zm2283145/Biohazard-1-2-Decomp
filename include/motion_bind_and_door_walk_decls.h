#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > motion_bind_and_door_walk_decls.h */
#ifndef MOTION_BIND_AND_DOOR_WALK_DECLS_H
#define MOTION_BIND_AND_DOOR_WALK_DECLS_H

#include "common.h"
#include "thing.h"
#include "game_player_types.h"
#include "game_enemies_shared_types.h"
#include "player_3_decls.h"
#include "struck_f2.h"




typedef struct {
    u8 unk0[0x70];
    Vec3f delta;        /* 0x70 */
} AnimRoot;

typedef struct {
    f32 start;          /* 0x00: the frame it started on */
    f32 unk4;           /* 0x04: the motion's length */
    f32 unk8;           /* 0x08 */
    s8 unkC;            /* 0x0C */
    s8 flags;           /* 0x0D: 0x8 blending in, 0x10 (the blend time was negative) */
    s16 motion;         /* 0x0E */
    f32 blendStep;      /* 0x10 */
    f32 blendPos;       /* 0x14: 0 to 1 */
    u16 blendFrames;    /* 0x18 */
    u8 unk1A[6];
} ObjLayer;

typedef struct {
    void *anim;
    AnimRoot *root;     /* 0x4 */
} ObjAnim;

extern f32 D_006E78FC[];
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
void Actor_SetTrackRestartMarks(DrawObjFull *o);
void Char_SetStopStatus(DrawObjFull *o);
void Char_StartColorFade(DrawObjFull *o, s32 a, s32 b);
void Npc_TakePartnerThroughDoor(DrawObjFull *o);
int is_session_submode_1_or_2(void);
u8 Player_GetVirusBandLocal();
void Session_SendMessage(s32 to, void *msg, s32 kind, s32 a3);
extern u8 D_006D57D0[];
void or_primary_motion_track_flags_82(DrawObjFull *o);
#endif
#endif
