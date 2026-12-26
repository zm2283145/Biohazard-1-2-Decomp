/* FILE 2 ONLY | include > ask_and_answer_jobs_f2.h */
#ifndef ASK_AND_ANSWER_JOBS_F2_H
#define ASK_AND_ANSWER_JOBS_F2_H

#include "room_model_and_choice_jobs_f2.h"
#include "timed_job_f2.h"
#include "room_lock_and_prompt_jobs_f2.h"
#include "item.h"

/* The arguments of a job that asks. */
typedef struct {
    s32 busy;           /* 0x00 */
    s32 done;           /* 0x04 */
    s32 camera;         /* 0x08 */
    s32 unkC;
    s32 msg;            /* 0x10 */
} AskArgs;

/* Four items. */
typedef struct {
    s32 v[4];
} FourItems;

/* The work of a job that asks for one of four items. */
typedef struct {
    u8 unk0[0xC];
    s16 left;           /* 0x0C */
    s16 which;          /* 0x0E */
} ItemOfferWork;

/* A job, as far as its wait. */
typedef struct {
    u8 unk0[0x1A];
    s16 wait;
} WaitingJob;

extern FourItems D_0074EF00;

void display_indexed_task_message_without_extra_parameter_candidate();
s32 test_inventory_resource_ID_low_byte();
void destroy_first_matching_inventory_content(DrawObjFull *o, u16 id);

void Job_AskWhenTwoFlagsAreUp(Job *j);
void Job_AskWhenFlag35IsUp(Job *j);
void Job_AskWhenFlag35IsUpB(Job *j);
void Job_AskWhenFlag35IsUpC(Job *j);
void Job_AskThenTryToOpen(Job *j);
void Job_AskThenSetFlagWithSound(Job *j);
void Job_OfferOneOfFourItems(Job *j);
void Job_OfferItemLeftAtSpot(Job *j);

#endif
