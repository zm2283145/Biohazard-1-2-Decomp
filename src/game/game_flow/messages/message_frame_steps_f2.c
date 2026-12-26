/* FILE 2 ONLY | game > game flow > messages > message_frame_steps_f2.c */
#include "common.h"
/* Each frame runs all 16 slots, including the five empty ones before the skip check. */
#include "message_frame_steps.h"

void (*D_0071AC20[16])(void) = {
    Msg_RunSectionMoves,
    Msg_RunSetMoves,
    func_005C2DA0,
    Msg_RunEffects,
    MsgPlay_StartDueCues,
    Msg_RunLightChanges,
    MsgPlay_RunDueActions,
    MsgPlay_StartDueVibrations,
    Msg_RunCameraCuts,
    Msg_RunRoomLights,
    func_005C25E0,
    func_005C25E0,
    func_005C25E0,
    func_005C25E0,
    func_005C25E0,
    Msg_CheckSkipRequest,
};
