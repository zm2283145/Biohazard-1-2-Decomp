/* BOTH GAMES | include > push_and_scripted_decls.h */
#ifndef PUSH_AND_SCRIPTED_DECLS_H
#define PUSH_AND_SCRIPTED_DECLS_H

#include "common.h"

void Char_RunAction(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, u8 kind);
s32 Char_TakeMotionChange(DrawObjFull *o);
s16 Char_GetTurnSpeed(DrawObjFull *o);
void Char_ClearStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 start, f32 blend);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
DrawObjFull *Char_GetLinked(DrawObjFull *o);
#ifdef VERSION_F2
void Job_SendOwnKind3ToStep7(void *o); /* File 2's copy of the routine above */
#endif
typedef struct {
    s8 active;
    u8 unk1[7];
    f32 pos[3];
    u8 unk14[VER(0x24, 0x20) - 0x14];
    u32 flags;
#ifdef VERSION_F2
    u8 unk24[0x2C - 0x24];
#endif
    u32 unk28;
    u8 unk2C[VER(0x3C - 0x2C, 0x40 - 0x30)];
} RoomGridObject;
extern RoomGridObject gRoomObjects[];

#endif
