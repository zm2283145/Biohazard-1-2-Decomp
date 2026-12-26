/* FILE 2 ONLY | include > turn_two_and_move_job_f2.h */
#ifndef TURN_TWO_AND_MOVE_JOB_F2_H
#define TURN_TWO_AND_MOVE_JOB_F2_H

#include "timed_job_f2.h"
#include "room_model_and_choice_jobs_f2.h"
#include "room_model_push_and_sway_f2.h"

void ModelTask_TurnByKeys(SwayTask *t);

void Job_ShowModelsTurnAndMove(Job *j);

#endif
