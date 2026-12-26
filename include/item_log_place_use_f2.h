/* FILE 2 ONLY | include > item_log_place_use_f2.h */
#ifndef ITEM_LOG_PLACE_USE_F2_H
#define ITEM_LOG_PLACE_USE_F2_H

#include "common.h"
#include "effect.h"

s32 is_locally_controlled_actor();
void Log_EventRecordWithValues(u16 id, u16 a, u16 b);

void Item_LogPlaceUse(s32 where, s16 item, s16 count, DrawObjFull *who);

#endif
