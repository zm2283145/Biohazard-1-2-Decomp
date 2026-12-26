#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > item_bank_step.h */
#ifndef ITEM_BANK_STEP_H
#define ITEM_BANK_STEP_H

/* Prototype for Item_AppendOwnedToBank without pulling scene.h into
   inventory translation units. */

#include "common.h"

s32 Item_AppendOwnedToBank(s8 bank, u8 *extra, s32 extraCount);

#endif

#else
#ifndef ITEM_BANK_STEP_H
#define ITEM_BANK_STEP_H

/* Prototype for Item_AppendOwnedToBank without pulling scene.h into inventory translation units. */

#include "common.h"

s32 Item_AppendOwnedToBank(s8 bank, u8 *extra, s32 extraCount);

#endif

#endif
