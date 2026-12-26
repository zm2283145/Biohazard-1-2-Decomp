#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > char_start_item_step_f2.h */
#ifndef CHAR_START_ITEM_STEP_F2_H
#define CHAR_START_ITEM_STEP_F2_H

#include "common.h"
#include "object.h"

/* What Char_StartItemStep (items_f2.c) uses. */
extern u8 D_0038AE15[];     /* set when a bomb is put down */
extern s32 D_0038ADE4[];    /* how many bombs were put down */

void Actor_EnterStepB6(DrawObjFull *o, u8 item);
void Actor_EnterStepB8(DrawObjFull *o, u8 item);
s32 is_locally_controlled_actor(DrawObjFull *o);

#endif
#endif
