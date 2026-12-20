/* BOTH GAMES | game > camera > room_camera_data.c */
/* RoomCamera_RunItemOrDoorView places the eye relative to the target.
   The second offset is for players in danger. */
#include "cam_height_step.h"
#include "ver.h"

f32 D_006D7ACC[3] __attribute__((aligned(4))) = { 0.0f, VER(60.0f, 20.0f), VER(-90.0f, -105.0f) };
f32 D_006D7AD8[3] = { 0.0f, VER(60.0f, 20.0f), VER(-78.0f, -90.0f) };

/* Task_StepCamHeightCurve moves both the eye and target by this amount
   times the task's scale. The negative frame restarts the cycle. */
CamHeightKey D_006D7AF0[] = {
    { 0.0f, 0 }, { 1.043633f, 2 }, { -1.043633f, 4 }, { 0.0f, 6 }, { 0.0f, -1 },
};
