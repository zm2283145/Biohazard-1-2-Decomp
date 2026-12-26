#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > message_frame_steps.h */
#ifndef MESSAGE_FRAME_STEPS_H
#define MESSAGE_FRAME_STEPS_H

/* Per-frame message playback callbacks. */

void Msg_RunSectionMoves(void);
void Msg_RunSetMoves(void);
void Msg_RunActorMoves(void);
void Msg_RunEffects(void);
void MsgPlay_StartDueCues(void);
void Msg_RunLightChanges(void);
void MsgPlay_RunDueActions(void);
void MsgPlay_StartDueVibrations(void);
void Msg_RunCameraCuts(void);
void Msg_RunRoomLights(void);
void func_005C25E0(void);
void Msg_CheckSkipRequest(void);

#endif

#else
#ifndef MESSAGE_FRAME_STEPS_H
#define MESSAGE_FRAME_STEPS_H

/* Per-frame message playback callbacks. */

void Msg_RunSectionMoves(void);
void Msg_RunSetMoves(void);
void func_005C2DA0(void);
void Msg_RunEffects(void);
void MsgPlay_StartDueCues(void);
void Msg_RunLightChanges(void);
void MsgPlay_RunDueActions(void);
void MsgPlay_StartDueVibrations(void);
void Msg_RunCameraCuts(void);
void Msg_RunRoomLights(void);
void func_005C25E0(void);
void Msg_CheckSkipRequest(void);

#endif

#endif
