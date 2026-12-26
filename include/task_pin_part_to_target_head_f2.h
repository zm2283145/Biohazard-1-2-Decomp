#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > task_pin_part_to_target_head_f2.h */
#ifndef TASK_PIN_PART_TO_TARGET_HEAD_F2_H
#define TASK_PIN_PART_TO_TARGET_HEAD_F2_H

#include "common.h"
#include "options.h"
#include "game.h"
#include "world_state.h"
#include "vu0.h"
#include "job.h"
#include "enemy_f2_steps.h"
#include "object.h"
#include "item.h"
#include "motion_ref.h"
#include "row_views_f2.h"

typedef struct {
    u8 unk0[0x820];
    BonePlace *parts[21];/* 0x820 */
    BonePlace *head;    /* 0x874 */
} TargetHeadModel;

extern Vec3 D_00715CB0;

s32 Task_Free();

void Task_PinPartToTargetHead(ActorF2 *o);

#endif
#endif
