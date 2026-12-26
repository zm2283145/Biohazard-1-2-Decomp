/* FILE 2 ONLY | include > char_falls_and_wall_steps_f2.h */
#ifndef CHAR_FALLS_AND_WALL_STEPS_F2_H
#define CHAR_FALLS_AND_WALL_STEPS_F2_H

#include "common.h"
#include "enemy_f2_steps.h"
#include "item.h"
#include "motion_ref.h"
#include "row_views_f2.h"
#include "effect.h"

typedef struct {
    u8 unk0[0x204];
    f32 y;              /* 0x204 */
    u8 unk208[0x18];
    s16 unk220;
} ItemPlace;

/* The model of an item slot's row (0x3C bytes). */
typedef struct {
    ItemPlace *v;
    u8 unk4[0x38];
} ItemRowModel;

typedef struct {
    s32 a;              /* 0x00 */
    s32 b;              /* 0x04 */
    u8 unk8[0x20];
} ItemBox;

extern MotRef D_0071DD10[];
extern ItemRowShort D_003967F8[];
extern ItemRowModel D_003967EC[];
extern ItemBox D_006EF0A0[];    /* by item kind */
extern f32 D_00728E70[];    /* by height */
extern u8 gOptionsHalfRate[];
extern MotRef D_006DC270[];

s32 Char_TakeMotionChange();
void Char_SaveStart();
void serialize_actor_state_message_candidate();
void or_primary_animation_track_flags_82();
void Char_StartMotionRef(DrawObjFull *o, f32 a, f32 b, MotRef *m);
u8 Char_FindSideOfRoomModel(DrawObjFull *o, s16 turn);
s32 lookup_actor_current_descriptor_motion_variant_entry_candidate();
s16 func_00346C50();
s32 test_actor_substate_blocks_resource_action_with_auxiliary_mode_exception_candidate(DrawObjFull *o, u8 what);
s32 is_session_offline();
void restore_actor_by_mode();
s32 is_locally_controlled_actor();
void clear_gameplay_ui_owner_gate_and_close_candidate();
s32 refresh_actor_b9b_class_from_flags_and_percentage_candidate();
void set_actor_flag400_and_reset_motion_candidate();
s32 Char_DropHeldItems();
void Char_StartMotion(DrawObjFull *, s16, f32, f32);
void Char_PickEndAction();
s32 Char_StepToDoorSpot();

void Char_KnockDownF2(DrawObjFull *o, s32 now);
void Char_EnterDownOrDead(DrawObjFull *o, s32 how);
void play_side_motion_and_classify_collision(DrawObjFull *o);
void actor_action_one_state56_align_mode0(DrawObjFull *c);
s32 Char_StartPickUpItem(DrawObjFull *o, s32 item);

#endif
