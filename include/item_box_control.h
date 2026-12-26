#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > item_box_control.h */
#ifndef ITEM_BOX_CONTROL_H
#define ITEM_BOX_CONTROL_H

#include "common.h"
#include "object.h"
#include "inventory_ui_screen.h"

/* The lists of actions, each ended by 0xFF; the one that is open, and whether one is. */
extern u8 *D_006FE520[];
extern u8 D_00720BA1[];
extern u8 D_00720BA0[];

/* The cell of the item that is moved or combined. */
extern InvCell *D_00720B84[];

/* The row the cursor of a request was on; the box's second cursor; the row shown before a swap or a move. */
extern u8 D_00720B8C[];
extern u8 D_00720B92[];
extern u8 D_00723F9C[];
/* 1 when the choice in the box has ended. */
extern u8 D_00720BA2[];
/* Set once two items were combined. */
extern u8 D_0048C000[];
/* Whether an item is being chosen. */
extern u8 D_00720B81[];

void start_item_selection(void);
void combine_selected_items(DrawObjFull *o, u8 *slot);
void request_bank_zero_sound_event_four(void);

#endif

#else
/* BOTH GAMES | include > item_box_control.h */
#ifndef ITEM_BOX_CONTROL_H
#define ITEM_BOX_CONTROL_H

#include "common.h"
#include "object.h"
#include "inventory_ui_screen.h"

/* The lists of actions, each ended by 0xFF; the one that is open, and whether one is. */
extern u8 *D_006FE520[];
extern u8 D_00720BA1[];
extern u8 D_00720BA0[];

/* The cell of the item that is moved or combined. */
extern InvCell *D_00720B84[];

/* The row the cursor of a request was on; the box's second cursor; the row shown before a swap or a move. */
extern u8 D_00720B8C[];
extern u8 D_00720B92[];
extern u8 D_00723F9C[];
/* 1 when the choice in the box has ended. */
extern u8 D_00720BA2[];
/* Set once two items were combined. */
extern u8 D_0048C000[];
/* Whether an item is being chosen. */
extern u8 D_00720B81[];

void start_item_selection(void);
void combine_selected_items(DrawObjFull *o, u8 *slot);
void request_bank_zero_sound_event_four(void);

#endif

#endif
