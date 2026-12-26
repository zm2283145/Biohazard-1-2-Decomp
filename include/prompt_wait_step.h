#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > prompt_wait_step.h */
#ifndef PROMPT_WAIT_STEP_H
#define PROMPT_WAIT_STEP_H

/* Message and confirmation jobs. */

#include "common.h"
#include "job.h"

typedef struct {
    u8 pad0[0xB];
    s8 timer;
} PromptWaitTimer;

typedef struct {
    u8 used;
    u8 unk1[0x197];
} PromptNotifSlot;

typedef struct SideJob SideJob;

extern s32 gCtrl[];
extern s32 D_0048C020[];
extern u8 gRoomCamerasCurrent[];
extern s16 gForcedCameraTime[];
extern PromptNotifSlot gRoomCameraUse[];

void Camera_ForceRoomCamera(u8 n, u16 v);
void Prompt_StartChoice(SideJob *j, s8 side);
void Prompt_ShowMessageAndConfirm(s32 msg, u16 color);
void Prompt_ShowMessage();
s8 Prompt_StepChoice(SideJob *j, s8 yes, s8 no);
s32 Job_WaitIfPlayerBusy(u8 *j, u8 v, s32 mode);
void TimedText_ShowMode0(s32 msg, s32 duration);
void Job_Clear(Job *j);
void Job_StepPromptWait(Job *j);

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > prompt_wait_step.h */
#ifndef PROMPT_WAIT_STEP_H
#define PROMPT_WAIT_STEP_H

/* Message and confirmation jobs. */

#include "common.h"
#include "job.h"

typedef struct {
    u8 pad0[0xB];
    s8 timer;
} PromptWaitTimer;

typedef struct {
    u8 used;
    u8 unk1[0x197];
} PromptNotifSlot;

typedef struct SideJob SideJob;

extern s32 gCtrl[];
extern s32 D_0048C020[];
extern u8 gRoomCamerasCurrent[];
extern s16 D_003AEF56[];
extern PromptNotifSlot D_003AEF84[];

void publish_selected_notification_ID_duration_and_active_record_candidate(u8 n, u16 v);
void initialize_confirmation_selection_and_register_draw_callback_candidate(SideJob *j, s8 side);
void display_indexed_task_message_and_two_confirmation_strings_candidate(s32 msg, u16 color);
void display_indexed_task_message_without_extra_parameter_candidate();
s8 tick_confirmation_input_and_route_parent_task_phase_candidate(SideJob *j, s8 yes, s8 no);
s32 set_callback_cancel_phase(u8 *j, u8 v, s32 mode);
void TimedText_ShowMode0(s32 msg, s32 duration);
void Job_Clear(Job *j);
void Job_StepPromptWait(Job *j);

#endif

#else
#ifndef PROMPT_WAIT_STEP_H
#define PROMPT_WAIT_STEP_H

/* Message and confirmation jobs. */

#include "common.h"
#include "job.h"

typedef struct {
    u8 pad0[0xB];
    s8 timer;
} PromptWaitTimer;

typedef struct {
    u8 used;
    u8 unk1[0x197];
} PromptNotifSlot;

typedef struct SideJob SideJob;

extern s32 gCtrl[];
extern s32 D_0048C020[];
extern u8 gRoomCamerasCurrent[];
extern s16 D_003AEF56[];
extern PromptNotifSlot D_003AEF84[];

void publish_selected_notification_ID_duration_and_active_record_candidate(u8 n, u16 v);
void initialize_confirmation_selection_and_register_draw_callback_candidate(SideJob *j, s8 side);
void display_indexed_task_message_and_two_confirmation_strings_candidate(s32 msg, u16 color);
void display_indexed_task_message_without_extra_parameter_candidate();
s8 tick_confirmation_input_and_route_parent_task_phase_candidate(SideJob *j, s8 yes, s8 no);
s32 set_callback_cancel_phase(u8 *j, u8 v, s32 mode);
void TimedText_ShowMode0(s32 msg, s32 duration);
void Job_Clear(Job *j);
void Job_StepPromptWait(Job *j);

#endif

#endif
