#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > reload_steps.h */
#ifndef RELOAD_STEPS_H
#define RELOAD_STEPS_H

#include "common.h"
#include "object.h"
#include "item.h"

extern u16 gRoomItemId[][30];
extern s16 gRoomItemCount[][0x1E];
extern u32 gWeapons[][0x11];
extern u8 D_00389744[];
extern u8 D_006E5945[];
extern s16 D_006F17B8[][16];

#ifdef VERSION_F2
#define advance_item_use_phase_a func_00648FB0
#define advance_item_use_motion_b func_006490D0
#define advance_item_use_motion_c func_006491F0
#endif

s32 Char_TakeMotionChange(DrawObjFull *o);
s8 Char_UseItem(DrawObjFull *o, u8 mode, u8 item, u8 other, s16 holder);
ItemInfo *ItemSlot_GetInfo(u8 i);
ItemObj *ItemSlot_ShowInHand(u8 i);
s16 Char_GetHeldWeaponKind(DrawObjFull *o);
u8 select_actor_inventory_slot_compatible_with_resource_candidate(DrawObjFull *o, s32 slot, s32 kind);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
void advance_item_use_phase_a(DrawObjFull *o, ItemSlot *it, u8 nextAct);
void advance_item_use_motion_b(DrawObjFull *o, ItemSlot *it, u8 nextAct);
void advance_item_use_motion_c(DrawObjFull *o, ItemSlot *it, u8 nextAct);

#endif

#else
/* BOTH GAMES | include > reload_steps.h */
#ifndef RELOAD_STEPS_H
#define RELOAD_STEPS_H

#include "common.h"
#include "object.h"
#include "item.h"

extern u16 gRoomItemId[][30];
extern s16 gRoomItemCount[][0x1E];
extern u32 gWeapons[][0x11];
extern u8 D_00389744[];
extern u8 D_006E5945[];
extern s16 D_006F17B8[][16];

#ifdef VERSION_F2
#define advance_item_use_phase_a func_00648FB0
#define advance_actor_frame_request_and_select_completion_phase_b_candidate func_006490D0
#define advance_actor_frame_request_and_select_completion_phase_c_candidate func_006491F0
#endif

s32 Char_TakeMotionChange(DrawObjFull *o);
s8 Char_UseItem(DrawObjFull *o, u8 mode, u8 item, u8 other, s16 holder);
ItemInfo *ItemSlot_GetInfo(u8 i);
ItemObj *ItemSlot_ShowInHand(u8 i);
s16 Char_GetHeldWeaponKind(DrawObjFull *o);
u8 select_actor_inventory_slot_compatible_with_resource_candidate(DrawObjFull *o, s32 slot, s32 kind);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
void advance_item_use_phase_a(DrawObjFull *o, ItemSlot *it, u8 nextAct);
void advance_actor_frame_request_and_select_completion_phase_b_candidate(DrawObjFull *o, ItemSlot *it, u8 nextAct);
void advance_actor_frame_request_and_select_completion_phase_c_candidate(DrawObjFull *o, ItemSlot *it, u8 nextAct);

#endif

#endif
