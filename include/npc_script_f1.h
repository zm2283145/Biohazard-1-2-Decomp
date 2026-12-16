#ifndef NPC_SCRIPT_F1_H
#define NPC_SCRIPT_F1_H

/* File 1 NPC room scripts and demo steps. */

#include "object.h"
#include "vu0.h"

typedef struct {
    u8 pad0;
    s8 room;
    u8 pad2[6];
    Vec3 pos;
    s16 yaw;
    u8 pad16[0x28 - 0x16];
    s32 phase;
    u8 pad2C[0x78 - 0x2C];
} SavedRec;

extern SavedRec D_003614F0[];
extern Character D_00476DD0[];
extern s16 gRoom8DemoLineFrames[];
extern s8 gRoom8DemoSpkIds[6];
extern u8 gRoom8DemoNoticeIds[6];
extern Vec3 gRoom8DemoExitPos;
extern f32 gRoom11PatrolPoints[][3];
extern u16 gRoom11PatrolHeadings[3];
extern u8 gRoom11PatrolStops[3];

s32 request_sound_default_params(s32 bank, s32 id, s32 unused);
void request_mode0_spk_text_with_explicit_lifetime_priority_one(s32 a, s32 d);
void clear_current_notification_and_refresh_camera_view_dispatch_candidate(void);
void EvFlag_Set(u32 n);
void Npc_WalkTo(Npc *n, f32 *to);
f32 Char_GetDistance(DrawObjFull *a, f32 *b);

void Npc_StepRoom8DemoTalk(Npc *n);
void Npc_StepRoom8DemoExit(Npc *n);
void Npc_StepRoom11Patrol(Npc *n);

#endif
