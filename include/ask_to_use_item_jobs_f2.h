/* FILE 2 ONLY | include > ask_to_use_item_jobs_f2.h */
#ifndef ASK_TO_USE_ITEM_JOBS_F2_H
#define ASK_TO_USE_ITEM_JOBS_F2_H

#include "timed_job_f2.h"
#include "room_model_and_choice_jobs_f2.h"
#include "world_state.h"

s32 test_inventory_resource_ID_low_byte(void *o, s32 id);
void consume_or_transform_matching_primary_inventory_content_candidate();

void Job_AskToUseItemHere(Job *j);
void Job_AskThenSetFlag(Job *j);

#endif
