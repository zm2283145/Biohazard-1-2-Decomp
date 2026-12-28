// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > partner ai > choosing_a_goal.c */
/* SINGLE.BIN, the computer-controlled partner: its frame. It looks at the room and at the other characters, gives each
   wish a strength, picks a goal from the strongest, and runs the goal's step and the moving step that goes with it. */
#include "partner_ai.h"

#ifdef VERSION_F2   /* File 2 names the partner's per-frame look func_007E9AD0 */
#define func_00822520 func_007E9AD0
#endif

typedef struct {
    u8 unk0[8];         /* 0x00: copied to the partner's unk10B0 */
    u8 unk8[0x38 - 8];
} PartnerMode;          /* 0x38 */

#ifdef VERSION_F2
extern PartnerMode D_00838860[20];
#else
PartnerMode D_00838860[20] = {
    { { 0x14, 0x19, 0x1E, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x0B, 0x02, 0x00, 0x00, 0x00, 0x00, 0x0B, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x00,
        0x15, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x14, 0x19, 0x1E, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x0B, 0x02, 0x00, 0x00, 0x00, 0x00, 0x0B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x15, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x14, 0x19, 0x1E, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x0B, 0x02, 0x00, 0x00, 0x00, 0x00, 0x15, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00,
        0x15, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x0C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0A, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x14, 0x19, 0x1E, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x0A, 0x10, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0B, 0x0B, 0x0B, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x14, 0x19, 0x1E, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x0B, 0x0B, 0x0B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0B, 0x0B, 0x0B, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x22, 0x27, 0x1D, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x0C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x00,
        0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x07, 0x07, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x24, 0x29, 0x1F, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0x00,
        0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x24, 0x29, 0x1F, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x00,
        0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x19, 0x1E, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x24, 0x29, 0x1F, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x14, 0x1E, 0x19, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x06, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x29, 0x24, 0x1F, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x0B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x1E, 0x19, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x29, 0x24, 0x1F, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x1E, 0x19, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x15, 0x15, 0x15, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x29, 0x24, 0x1F, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x0B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00,
        0x0A, 0x0A, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x14, 0x19, 0x1E, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x17, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x27, 0x22, 0x1D, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x07, 0x07, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x14, 0x19, 0x1E, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x0B, 0x02, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00,
        0x1C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00,
        0x0B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
};
#endif
extern u8 D_008534C0[];
void register_unique_room_entity_kind_and_id_in_first_free_slot(u8 type, s16 id);
void enqueue_four_byte_entity_payload_for_matching_registry_owner(s32 type, s32 id, u8 *b, s32 player);
void publish_single_actor_control_byte(DrawObjFull *obj, s8 v);
void select_single_actor_weight_profile_candidate(DrawObjFull *obj, s32 mode);

void func_00822520(DrawObjFull *obj);
extern s32 (*D_00839240[])(DrawObjFull *obj);  /* the thinking steps (by unkFF4): 1 to go on */
extern void (*D_008394D0[])(DrawObjFull *obj); /* the moving steps while unk105B (by unkFF8) */
extern void (*D_00839460[])(DrawObjFull *obj); /* the moving steps (by unkFF8) */
extern u8 D_0048C01D[];
s32 single_actor_dynamic_state_busy(DrawObjFull *obj);
u16 D_00838CC0[8] = { 5400, 2700, 600, 3600, 1800, 1200, 9000, 3600 };        /* per character: frames a reaction's unk10B8 holds */
extern u8 D_0023B900[4];        /* by unk106C */
f32 flConvertStoR(u32 a);

#ifndef VERSION_F2
s32 run_owned_item_reference_goal();

s32 run_reference_state_goal();
void single_actor_idle_action_noop();
#endif
s32 func_00823FF0();
s32 run_char_reference_item_goal();
s32 run_flag8_reference_nav_goal();
s32 run_reference_item_goal();
s32 run_reference_offset_follow_goal();
s32 run_room_wander_follow_goal();
s32 run_single_actor_goal_eight_action_five();
s32 run_single_actor_goal_nine_action_six();
s32 run_single_actor_goal_seven_action_four();
s32 run_single_actor_timed_local_wander_goal();
s32 run_state3b_reaction_goal();
s32 single_actor_goal_six_reset_adapter(Character *obj);
s32 single_actor_goal_zero_returns_zero(void);
void advance_off_room_waypoint_timer();
void dispatch_single_waypoint_action();
void goal5_target_policy_adapter();
void maintain_reference_interaction();
void request_reference_facing_669270();
void request_reference_facing_669340();
void reset_single_actor_action_to_zero();
void run_action3_behavior_dispatch();
void run_single_actor_request_669040();
void run_single_actor_request_6690e0();
void run_single_actor_request_669340();
void run_single_off_room_request_824120();
void run_single_off_room_request_825940();
void run_single_off_room_request_825c40();
void run_single_reference_request_6694c0();
void run_single_waypoint_action_ten();
void run_single_waypoint_action_thirteen();
void run_single_waypoint_actions_six_seven();
void run_waypoint_actions_11_12();
void run_waypoint_actions_1_2_8_9();
void run_waypoint_condition_action_5();
void run_waypoint_region_actions_3_4();
void steer_single_waypoint_default_action();
void turn_actor_toward_reference_actor();
#ifdef VERSION_F2
s32 run_partner_beside_lead_step();

s32 run_partner_bring_item_step();

s32 run_partner_step_0b();
void func_007DA6E0();
void func_007DB970();
#endif

#ifdef VERSION_F2
s32 (*D_00839240[40])(Character *obj) = {
    (s32 (*)(Character *obj))single_actor_goal_zero_returns_zero,
    (s32 (*)(Character *obj))run_single_actor_timed_local_wander_goal, (s32 (*)(Character *obj))func_00823FF0,
    (s32 (*)(Character *obj))run_reference_offset_follow_goal, (s32 (*)(Character *obj))run_room_wander_follow_goal,
    (s32 (*)(Character *obj))goal5_target_policy_adapter,
    (s32 (*)(Character *obj))single_actor_goal_six_reset_adapter,
    (s32 (*)(Character *obj))run_single_actor_goal_seven_action_four,
    (s32 (*)(Character *obj))run_single_actor_goal_eight_action_five,
    (s32 (*)(Character *obj))run_single_actor_goal_nine_action_six,
    (s32 (*)(Character *obj))run_partner_beside_lead_step, (s32 (*)(Character *obj))run_reference_item_goal,
    (s32 (*)(Character *obj))run_partner_bring_item_step, (s32 (*)(Character *obj))run_flag8_reference_nav_goal,
    (s32 (*)(Character *obj))run_state3b_reaction_goal, (s32 (*)(Character *obj))run_char_reference_item_goal,
    (s32 (*)(Character *obj))run_partner_step_0b, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
};

void (*D_00839460[12])(Character *obj) = {
    (void (*)(Character *obj))func_007DA6E0, (void (*)(Character *obj))turn_actor_toward_reference_actor,
    (void (*)(Character *obj))dispatch_single_waypoint_action,
    (void (*)(Character *obj))run_action3_behavior_dispatch,
    (void (*)(Character *obj))run_single_actor_request_669340,
    (void (*)(Character *obj))run_single_actor_request_669040,
    (void (*)(Character *obj))run_single_actor_request_6690e0,
    (void (*)(Character *obj))maintain_reference_interaction,
    (void (*)(Character *obj))request_reference_facing_669340,
    (void (*)(Character *obj))request_reference_facing_669270,
    (void (*)(Character *obj))run_single_reference_request_6694c0, (void (*)(Character *obj))func_007DB970,
};

void (*D_008394D0[12])(Character *obj) = {
    (void (*)(Character *obj))reset_single_actor_action_to_zero,
    (void (*)(Character *obj))reset_single_actor_action_to_zero,
    (void (*)(Character *obj))advance_off_room_waypoint_timer,
    (void (*)(Character *obj))reset_single_actor_action_to_zero,
    (void (*)(Character *obj))run_single_off_room_request_824120,
    (void (*)(Character *obj))run_single_off_room_request_825940,
    (void (*)(Character *obj))run_single_off_room_request_825c40,
    (void (*)(Character *obj))reset_single_actor_action_to_zero,
    (void (*)(Character *obj))reset_single_actor_action_to_zero,
    (void (*)(Character *obj))reset_single_actor_action_to_zero,
    (void (*)(Character *obj))reset_single_actor_action_to_zero,
    (void (*)(Character *obj))reset_single_actor_action_to_zero,
};
#else
s32 (*D_00839240[16])(Character *obj) = {
    (s32 (*)(Character *obj))single_actor_goal_zero_returns_zero,
    (s32 (*)(Character *obj))run_single_actor_timed_local_wander_goal, (s32 (*)(Character *obj))func_00823FF0,
    (s32 (*)(Character *obj))run_reference_offset_follow_goal, (s32 (*)(Character *obj))run_room_wander_follow_goal,
    (s32 (*)(Character *obj))goal5_target_policy_adapter,
    (s32 (*)(Character *obj))single_actor_goal_six_reset_adapter,
    (s32 (*)(Character *obj))run_single_actor_goal_seven_action_four,
    (s32 (*)(Character *obj))run_single_actor_goal_eight_action_five,
    (s32 (*)(Character *obj))run_single_actor_goal_nine_action_six, (s32 (*)(Character *obj))run_reference_state_goal,
    (s32 (*)(Character *obj))run_reference_item_goal, (s32 (*)(Character *obj))run_owned_item_reference_goal,
    (s32 (*)(Character *obj))run_flag8_reference_nav_goal, (s32 (*)(Character *obj))run_state3b_reaction_goal,
    (s32 (*)(Character *obj))run_char_reference_item_goal,
};

void (*D_00839460[12])(Character *obj) = {
    (void (*)(Character *obj))single_actor_idle_action_noop,
    (void (*)(Character *obj))turn_actor_toward_reference_actor,
    (void (*)(Character *obj))dispatch_single_waypoint_action,
    (void (*)(Character *obj))run_action3_behavior_dispatch,
    (void (*)(Character *obj))run_single_actor_request_669340,
    (void (*)(Character *obj))run_single_actor_request_669040,
    (void (*)(Character *obj))run_single_actor_request_6690e0,
    (void (*)(Character *obj))maintain_reference_interaction,
    (void (*)(Character *obj))request_reference_facing_669340,
    (void (*)(Character *obj))request_reference_facing_669270,
    (void (*)(Character *obj))run_single_reference_request_6694c0, NULL,
};
#endif

u32 jtbl_00839490[16] = {
    (u32)steer_single_waypoint_default_action, (u32)run_waypoint_actions_1_2_8_9,
    (u32)run_waypoint_actions_1_2_8_9, (u32)run_waypoint_region_actions_3_4,
    (u32)run_waypoint_region_actions_3_4, (u32)run_waypoint_condition_action_5,
    (u32)run_single_waypoint_actions_six_seven, (u32)run_single_waypoint_actions_six_seven,
    (u32)run_waypoint_actions_1_2_8_9, (u32)run_waypoint_actions_1_2_8_9,
    (u32)run_single_waypoint_action_ten, (u32)run_waypoint_actions_11_12, (u32)run_waypoint_actions_11_12,
    (u32)run_single_waypoint_action_thirteen, 0x00000000U, 0x00000000U,
};

#ifdef VERSION_F2
s8 D_007F1EB0[5][3] = {
    { 0, 30, 70 },
    { 10, 80, 100 },
    { 0, 30, 70 },
    { 0, 0, 60 },
    { 0, 0, 0 },
};
#else
void (*D_008394D0[12])(Character *obj) = {
    (void (*)(Character *obj))reset_single_actor_action_to_zero,
    (void (*)(Character *obj))reset_single_actor_action_to_zero,
    (void (*)(Character *obj))advance_off_room_waypoint_timer,
    (void (*)(Character *obj))reset_single_actor_action_to_zero,
    (void (*)(Character *obj))run_single_off_room_request_824120,
    (void (*)(Character *obj))run_single_off_room_request_825940,
    (void (*)(Character *obj))run_single_off_room_request_825c40,
    (void (*)(Character *obj))reset_single_actor_action_to_zero,
    (void (*)(Character *obj))reset_single_actor_action_to_zero,
    (void (*)(Character *obj))reset_single_actor_action_to_zero,
    (void (*)(Character *obj))reset_single_actor_action_to_zero, NULL,
};
#endif

s8 D_00838D60[8][4] = {
    { 1, 2, 3, 1 },
    { 1, 2, 4, 2 },
    { 2, 3, 6, 3 },
    { 2, 4, 6, 5 },
    { 4, 7, 10, 4 },
    { 4, 7, 10, 5 },
    { 4, 6, 15, 5 },
    { 0, 0, 0, 0 },
};

#ifdef VERSION_F2
extern s8 D_007F1EB0[][3];

u8 choose_partner_item_to_load(DrawObjFull *o);

s32 func_007EE0E0(DrawObjFull *o, u8 *p);

void func_006370E0(DrawObjFull *o, s32 a, s32 b);

typedef enum {
    HELP_ROW_OTHER,
    HELP_ROW_DYING
} HelpRow;

/* The row of the chance table D_007F1EB0 for how the player needs help: the dying row for 1, else the other.
   File 2 only. */
static inline u8 HelpChanceRow(u8 how) {
    /* match: enum arms compile to a branch; 1 and 0 would become a compare */
    return how == 1 ? HELP_ROW_DYING : HELP_ROW_OTHER;
}

/* The partner picks what to think about (set_single_actor_goal_and_clear_nested_state_candidate's step) when it may:
   the urgent cases first, then its strongest wish (weights). File 2 adds character 5's kind-0xD zone item check,
   dying/danger help chances (D_007F1EB0), item-request servicing, and weapon-reload goal 12.
   File 2 only. */
void reevaluate_goal_from_weights(DrawObjFull *obj) {
    DrawObjFull *me;
    u8 how;
    DrawObjFull *other;
    s32 i;
    Zone *z;
    u8 item;
    u8 row;
    u8 best;
    u8 sel;

    how = 0;
    me = &gPlayers[0];
    if (obj->kind == 1) {
        other = &gPlayers[2];
    } else {
        other = &gPlayers[1];
    }
    if (obj->unk1074 == 0) {
        return;
    }
    switch (obj->motionKind) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 5:
    case 0x1A:
    case 0x27:
    case 0x31:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x2D:
    case 0x2E:
    case 0x2F:
    case 0x3B:
        break;
    default:
        return;
    }
    if (obj->flags & 0x4010000) {
        return;
    }
    if (get_single_room_node_count(obj->room) == 0) {
        return;
    }
    if (obj->character == 5 && obj->motionKind != 0x33) {
        for (i = 0; i < D_0023C264; i++) {
            z = D_0084E0A0[i];
            if (z != NULL && z->kind == 0xD) {
                item = func_007EE0E0(obj, (u8 *)z);
                if (item == 0) {
                    break;
                }
                obj->usedSlot = item;
                obj->useItem = item;
                func_006370E0(obj, 1, 2);
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return;
            }
        }
    }
    obj->unk1083 = 0;
    if (!(obj->f2_unk10BA & 0x200) && (obj->status & 8)) {
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 13);
        return;
    }
    if (obj->motionKind == 0x3B) {
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 14);
        return;
    }
    if (me->room == obj->room && obj->unk1081 == 0 && other->goal != 10) {
        if (me->status & 8) {
            how = 1;
        }
        if (me->condition == 2) {
            how = 4;
        }
        if (me->status & 0x1F0) {
            how = 0;
        }
        if (how) {
            if (me->unk1075 == 5 && obj->unk1084 != 0) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 10);
                obj->thinkStep[3] = how - 1;
                return;
            }
            if (obj->f2_unk10D4 == 0) {
                row = HelpChanceRow(how);
                if ((f32)(random_number(1) % 100) < (f32)*(D_007F1EB0[0] + obj->inDanger + row * 3)) {
                    set_single_actor_goal_and_clear_nested_state_candidate(obj, 10);
                    obj->thinkStep[3] = how - 1;
                    return;
                }
            }
        }
        if (me->motionKind == 0x30 && (me->flags & 0x1000000)) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 10);
            obj->thinkStep[3] = 1;
            return;
        }
        if (me->motionKind == 0x25) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 10);
            obj->thinkStep[3] = 2;
            return;
        }
    }
    if (obj->unk1080 == 1) {
        obj->wantItem = me->useItem;
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 11);
        return;
    }
    if (obj->unk108A != 0 && obj->room == me->room) {
        obj->unk108A = 0;
        if (!(obj->f2_unk10BA & 0x40)) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 12);
            return;
        }
    }
    if (obj->unk10B4 != 0 && obj->room == me->room) {
        obj->unk10B4 = 0;
        obj->inventoryEvents = 0x20;
        if (service_inventory_event_mask(obj) != 0) {
            return;
        }
    }
    if (obj->f2_unk_10B2 == 0 && obj->room == me->room &&
        (f32)(random_number(1) % 100) < (f32)D_007F1EB0[2][obj->inDanger]) {
        obj->unk108A = 0;
        obj->f2_unk10AC[0] = choose_partner_item_to_load(obj);
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 12);
        return;
    }
    if (obj->character == 7 && me->room == obj->room &&
        select_single_character_seven_item_for_other_actor_candidate(obj, me, &obj->wantItem) != 0) {
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 15);
        return;
    }
    sel = 0xFF;
    best = 0;
    for (i = 0; i < 8; i++) {
        if (best < obj->weights[i]) {
            best = obj->weights[i];
            sel = i;
        }
    }
    switch (sel) {
    case 0:
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 3);
        break;
    case 1:
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 4);
        break;
    case 2:
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 2);
        break;
    case 3:
        if (single_actor_dynamic_state_busy(obj) == 0) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 5);
        } else {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 2);
        }
        break;
    case 4:
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 1);
        break;
    }
}
#else
/* The partner picks what to think about (set_single_actor_goal_and_clear_nested_state_candidate's step) when it may: the urgent cases
   first, then its strongest wish (unk10C8).
   File 1 only. */
void reevaluate_goal_from_weights(DrawObjFull *obj) {
    DrawObjFull *me = &gPlayers[0];
    DrawObjFull *other;
    s32 i;
    u8 best;
    u8 sel;

    if (obj->kind == 1) {
        other = &gPlayers[2];
    } else {
        other = &gPlayers[1];
    }
    if (obj->unk1074 == 0) {
        return;
    }
    switch (obj->motionKind) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 0x1A:
    case 0x27:
    case 0x31:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x2D:
    case 0x2E:
    case 0x2F:
    case 0x3B:
        break;
    default:
        return;
    }
    if (obj->flags & 0x4010000) {
        return;
    }
    if (get_single_room_node_count(obj->room) == 0) {
        return;
    }
    obj->unk1083 = 0;
    if (obj->status & 8) {
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 13);
        return;
    }
    if (obj->motionKind == 0x3B) {
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 14);
        return;
    }
    if (me->room == obj->room && obj->unk1081 == 0 && other->goal != 10) {
        if (me->status & 8) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 10);
            obj->thinkStep[3] = 0;
            return;
        }
        if (me->motionKind == 0x30 && (me->flags & 0x1000000)) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 10);
            obj->thinkStep[3] = 1;
            return;
        }
        if (me->motionKind == 0x25) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 10);
            obj->thinkStep[3] = 2;
            return;
        }
    }
    if (obj->unk1080 == 1) {
        obj->wantItem = me->useItem;
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 11);
        return;
    }
    if (obj->unk108A != 0 && obj->room == me->room) {
        obj->unk108A = 0;
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 12);
        return;
    }
    if (obj->character == 7 && me->room == obj->room &&
        select_single_character_seven_item_for_other_actor_candidate(obj, me, (u8 *)&obj->wantItem) != 0) {
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 15);
        return;
    }
    sel = 0xFF;
    best = 0;
    for (i = 0; i < 8; i++) {
        if (best < obj->weights[i]) {
            best = obj->weights[i];
            sel = i;
        }
    }
    switch (sel) {
    case 0:
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 3);
        break;
    case 1:
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 4);
        break;
    case 2:
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 2);
        break;
    case 3:
        if (single_actor_dynamic_state_busy(obj) == 0) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 5);
        } else {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 2);
        }
        break;
    case 4:
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 1);
        break;
    }
}
#endif

/* Whether something in `mask` happened that should stop the partner's thinking step (0: it
   is busy and can't be stopped).
   Both games. */
s32 test_single_actor_goal_interruption_mask(DrawObjFull *obj, s32 mask) {
    DrawObjFull *me = &gPlayers[0];

#ifdef VERSION_F2   /* File 2 tests status 0x400 (its 0x200) first: test_single_actor_busy_state counts it as busy */
    if ((mask & 0x800) && (obj->status & 0x400)) {
        return 1;
    }
#endif
    if (test_single_actor_busy_state(obj) != 0) {
        return 0;
    }
    if ((mask & 0x80) && (obj->status & 8)) {
        return 1;
    }
    if ((mask & 0x100) && obj->motionKind == 0x3B) {
        return 1;
    }
    if ((mask & 0x200) && obj->unk1080 == 1) {
        return 1;
    }
#ifdef VERSION_F2
    if (mask & 0x400) {
        if (obj->unk108A != 0) {
            return 1;
        }
        if (obj->f2_unk10B4 != 0) {
            return 1;
        }
    }
#else
    if ((mask & 0x400) && obj->unk108A != 0) {
        return 1;
    }
    if ((mask & 0x800) && (obj->status & 0x200)) {
        return 1;
    }
#endif
    if (obj->holdTimer != 0) {
        return 0;
    }
    if (mask == 0) {
        return 1;
    }
    if ((mask & 1) && obj->unk1083 != 0) {
        return 1;
    }
    if (mask & 2) {
        if (me->healthLevel != me->prevHealthLevel) {
            return 1;
        }
        if (me->virusLevel != me->prevVirusLevel) {
            return 1;
        }
    }
    if (mask & 4) {
        if (obj->healthLevel != obj->prevHealthLevel) {
            return 1;
        }
        if (obj->virusLevel != obj->prevVirusLevel) {
            return 1;
        }
    }
    if ((mask & 8) && obj->prevEnemiesSeen == 0 && obj->enemiesSeen != 0) {
        return 1;
    }
    if ((mask & 0x10) && obj->dangerNear != obj->prevDangerNear) {
        return 1;
    }
    return 0;
}

/* A partner's thinking: its steps until one says stop.
   Both games. */
void dispatch_goal_with_reentry(DrawObjFull *obj) {
    do {
        reevaluate_goal_from_weights(obj);
    } while (D_00839240[obj->goal](obj));
}

/* The partner's moves for this frame (unk105B set).
   Both games. */
void dispatch_single_actor_off_room_action(DrawObjFull *obj) {
    synthesize_off_room_state_code(obj);
    D_008394D0[obj->aiStep](obj);
}

/* The partner's moves for this frame.
   Both games. */
void dispatch_actor_action_unless_paused(DrawObjFull *obj) {
    if (gOptions.unk10[2] == 0) {
        D_00839460[obj->aiStep](obj);
    }
}

/* The right stick's offset in a player's object. */
#ifdef VERSION_F1_PAL
#define RIGHT_STICK 0xFA8
#else
#define RIGHT_STICK 0xF98
#endif

/* A partner's frame: its controls cleared, then (unless paused or held) its AI drives them.
   File 1 only. */
void update_single_actor_observations_goal_and_action_candidate(DrawObjFull *obj) {
    s32 i;

    obj->ctrl.cur = 0;
    obj->ctrl.pressed = 0;
    obj->ctrl.prev[0] = 0;
    for (i = 0; i < 2; i++) {
        /* match: the stick is reached from the object's start (i * 8 + the right stick's offset); from &ctrl.rmag the
           register differs in one instruction. */
        ((CtrlStick *)((u8 *)obj + i * 8 + RIGHT_STICK))->mag = 0;
        ((CtrlStick *)((u8 *)obj + i * 8 + RIGHT_STICK))->angle = 0;
        ((CtrlStick *)((u8 *)obj + i * 8 + RIGHT_STICK))->x = 0;
        ((CtrlStick *)((u8 *)obj + i * 8 + RIGHT_STICK))->y = 0;
    }
    obj->unkFF2[0] = 1;
    obj->unkFF2[1] = 0;
    obj->unk1098 = 0;
    if (gOptions.unk10[2] == 0 && !obj->unkFF1 && !obj->unkBD0 && !D_0048C01D[0] &&
        !(obj->status & 0x20)) {
        func_00822520(obj);
        dispatch_goal_with_reentry(obj);
        if (obj->unk105B) {
            dispatch_single_actor_off_room_action(obj);
        } else {
            dispatch_actor_action_unless_paused(obj);
        }
    }
}

#ifdef VERSION_F2
/* File 2's DrawObjFull from 0x106E on, as this function reads it (include/object.h has several of these a few bytes
   low, and File 2 has fields File 1 lacks: a third queued reminder, more timers). */
typedef struct {
    u8 unk0[0x106E];
    u16 w106E;          /* 0x106E */
    u8 unk1070[0x1094 - 0x1070];
    u8 flag94;          /* 0x1094 */
    u8 flag95;          /* 0x1095 */
    u8 unk1096;
    u8 f97;             /* 0x1097 */
    u8 unk1098[0x10B2 - 0x1098];
    u16 w10B2;
    u16 w10B4;
    u8 unk10B6[2];
    u16 w10B8;
    u16 w10BA;
    u8 q0;              /* 0x10BC */
    u8 q1;              /* 0x10BD */
    u8 q2;              /* 0x10BE */
    u8 unk10BF;
    u16 t0;             /* 0x10C0 */
    u16 t1;             /* 0x10C2 */
    s32 item;           /* 0x10C4 */
    u16 itemId;         /* 0x10C8 */
    u8 unk10CA[0x10D4 - 0x10CA];
    u16 w10D4;
    u16 w10D6;
    u8 *mode;           /* 0x10D8 */
    u8 b0[8];           /* 0x10DC */
    u8 b8[8];           /* 0x10E4 */
    u8 c0[8];           /* 0x10EC */
    u8 c8[8];           /* 0x10F4 */
} PartnerF2;
#define P2(o) ((PartnerF2 *)(o))

/* A partner's look at the scene each frame (File 2's version of func_00822520: it adds reaction 18 and 19, a third
   queued reminder and more timers, and passes Partner_RollObeyAdLib which wish it asks about).
   File 2 only. */
void func_00822520(DrawObjFull *obj) {
    s32 say = -1;
    DrawObjFull *me = &gPlayers[0];
    f32 v[3];
    s32 prio;
    s32 hit;
    u8 w[2][8];
    s32 i;
    s32 k;
    s32 n;
    s32 best;
    s32 near;
    DrawObjFull *other;
    s32 dist;
    Thing *t;
    Relation *r;
    s8 *d;
    s32 id;
    s32 cls;
    s32 j;
    PartnerF2 *p = P2(obj);

    if (obj->kind == 1) {
        other = &gPlayers[2];
    } else {
        other = &gPlayers[1];
    }
    obj->waitPlace = select_position_node_query_mode(obj, obj->pos, 0);
    if (obj->room == gOptions.room) {
        D_0023C264 = collect_actor_current_or_forward_regions(obj, D_0084E0A0);
        if (test_single_actor_busy_state(obj) == 0) {
            v[0] = 0.0f;
            v[1] = 0.0f;
            v[2] = 100.0f;
            flvecRotY(v, flConvertStoR((u16)obj->unk92));
            v[0] += obj->pos[0];
            v[1] += 10.0f + obj->pos[1];
            v[2] += obj->pos[2];
            if (Coll_IsBlockedOnGrid0(obj->pos, v, 0x1FFFF, 0, &hit) != 0) {
                obj->stuckTime++;
                if (obj->stuckTime >= 150) {
                    obj->stuckTime = 0;
                    set_single_actor_action_and_clear_substates(obj, 0);
                    set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                }
            } else {
                obj->stuckTime = 0;
            }
        } else {
            obj->stuckTime = 0;
        }
        if (obj->motionKind == 8) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        }
    } else {
        D_0023C264 = 0;
        obj->stuckTime = 0;
    }
    obj->unk1081 = 0;
    if (obj->room == other->room && obj->unk1088 == 0) {
        if (other->unk1088 != 0) {
            obj->unk1081 = 2;
        } else if (!(D_00386110[obj->kind][me->kind].dist <= D_00386110[other->kind][me->kind].dist)) {
            obj->unk1081 = 1;
        }
    }
    if (p->flag94 == 0) {
        memset(w[0], 0, 8);
    } else {
        memcpy(w[0], p->mode + 0x28, 8);
    }
    if (p->flag95 == 0) {
        memset(w[1], 0, 8);
    } else {
        memcpy(w[1], p->mode + 0x30, 8);
    }
    for (i = 0; i < 8; i++) {
        if (w[0][i] >= w[1][i]) {
            p->c0[i] = w[0][i];
        } else {
            p->c0[i] = w[1][i];
        }
    }
    if (me->status & 8) {
        p->c0[0] = 0x32;
    }
    if (D_00386110[obj->kind][me->kind].dist < 1500 && obj->unk1086 == 0 && me->unk1082 != 0) {
        switch (me->unk1075) {
        case 1:
            if (!(obj->status & 8)) {
                say = 10;
            }
            break;
        case 3:
            if (obj->unk1081 != 2) {
                if (!(obj->status & 8)) {
                    say = 18;
                }
            }
            break;
        case 9:
        case 10:
            if (obj->kind == me->unk1075 - 8) {
                obj->unk1088 = 300;
                other->unk1088 = 0;
            }
            break;
        case 2:
            if (obj->unk1081 == 2) {
                break;
            }
            if (obj->unk1081 == 0) {
                if (!(obj->status & 8)) {
                    say = 5;
                }
                if (Partner_RollObeyAdLib(obj, me, 0) != 0) {
                    obj->unk1084 = D_00838CC0[obj->character];
                    obj->unk1083 = 1;
                    memcpy(p->b8, p->mode + 0x8, 8);
                }
            }
            obj->unk1086 = 90;
            break;
        case 4:
            if (obj->unk1081 == 2) {
                break;
            }
            if (obj->unk1081 == 0) {
                say = 6;
                if (Partner_RollObeyAdLib(obj, me, 2) != 0) {
                    obj->unk1084 = D_00838CC0[obj->character];
                    obj->unk1083 = 1;
                    memcpy(p->b8, p->mode + 0x18, 8);
                }
            }
            obj->unk1086 = 90;
            break;
        case 5:
            if (obj->unk1081 == 2) {
                break;
            }
            if (!(obj->status & 8)) {
                say = 7;
            }
            if (Partner_RollObeyAdLib(obj, me, 1) != 0) {
                obj->unk1084 = D_00838CC0[obj->character];
                obj->unk1083 = 1;
                memcpy(p->b8, p->mode + 0x10, 8);
            }
            obj->unk1086 = 90;
            break;
        case 8:
            if (obj->unk1081 == 2) {
                break;
            }
            if (obj->unk1081 == 0) {
                if (!(obj->status & 8)) {
                    say = 8;
                }
                if (Partner_RollObeyAdLib(obj, me, 3) != 0) {
                    obj->unk1084 = D_00838CC0[obj->character];
                    obj->unk1083 = 1;
                    memcpy(p->b8, p->mode + 0x20, 8);
                }
            }
            obj->unk1086 = 90;
            break;
        case 0:
            break;
        case 6:
            break;
        case 7:
            break;
        case 11:
            break;
        }
    }
    if (obj->unk1084 == 0) {
        memset(p->b8, 0, 8);
    }
    n = 0;
    i = 0;
    near = 0xFF;
    while (D_003840E0[obj->kind][i] != 0xFF) {
        n++;
        i++;
    }
    best = 3;
    obj->prevEnemiesSeen = obj->enemiesSeen;
    obj->enemiesSeen = n;
    for (j = 0; j < n; j++) {
        id = D_003840E0[obj->kind][j];
        t = (Thing *)((u8 *)gEnemyPool + id * 0xDB0);   /* File 2's things are 0xDB0 bytes each */
        r = &gPlayerRelations[obj->kind][t->index];
        cls = D_00839AB0[t->kind];
        dist = r->dist;
        if (*(u8 *)&r->hidden == 0 && *(u8 *)&r->unk7 == 0 && !(t->enemyFlags & 0x200)) {
            d = D_00838D60[cls];
            for (k = 0; k < 3; k++) {
                if (dist < d[k] * 100) {
                    if (k < best) {
                        prio = d[3];
                        best = k;
                        near = (u8)id;
                    } else if (best == k && prio < d[3]) {
                        best = k;
                        near = (u8)id;
                        prio = d[3];
                    }
                    break;
                }
            }
        }
    }
    obj->prevDangerNear = obj->dangerNear;
    obj->dangerEnemy = near;
    obj->dangerNear = best;
    memset(p->c8, 0, 8);
    for (i = 0; i < 8; i++) {
        p->c8[i] += p->b0[i];
        p->c8[i] += p->b8[i];
        p->c8[i] += p->c0[i];
    }
    p->c8[3] += D_0023B900[obj->dangerNear];
    if (p->item != -1) {
        if ((u8)Char_FindItemSlot(obj, p->itemId) == 0) {
            p->item = -1;
        } else {
            /* match: index first, then the array's offset (a real array member adds the offset to the index) */
            FIELD((u8 *)(p->item + (s32)obj), u8, 0x10F4) = 0xFF;
        }
    }
    if (p->w10BA & 0x10) {
        obj->unk1080 = 0;
    } else if (me->motionKind == 0x15 && me->act[2] == 10 && me->room == obj->room) {
        if (obj->unk1081 == 0 && other->goal != 11 && obj->unk1080 == 0) {
            obj->unk1080 = 1;
        }
    } else {
        obj->unk1080 = 0;
    }
    if (obj->remarkWait != 0) {
        obj->remarkWait--;
    } else {
        obj->remarkWait = 60;
        if (say == -1) {
            say = 9;
        }
    }
    if (obj->flags & 0x200000) {
        say = 0;
    }
    if (obj->flags & 0x400000) {
        say = 1;
    }
    if (obj->motionKind == 0xB0 && obj->f2_unkB36 == 6 && p->f97 == 1) {
        say = 19;
    }
    if (say != -1) {
        Partner_QueueAdLib(obj, say);
    }
    if (p->t0 != 0) {
        (p->t0)--;
        if (p->t0 == 0) {
            p->q0 = p->q1;
            p->q1 = p->q2;
            p->t0 = p->t1;
            p->q2 = 0;
            p->t1 = 0;
        }
    }
    if (obj->unk1084 != 0) {
        obj->unk1084--;
    } else {
        obj->unk1083 = 0;
    }
    if (obj->unk1086 != 0) {
        obj->unk1086--;
    }
    if (obj->unk1088 != 0) {
        obj->unk1088--;
    }
    if (obj->unk108A != 0) {
        obj->unk108A--;
    }
    if (p->w10B4 != 0) {
        p->w10B4--;
    }
    if (p->w10B2 != 0) {
        p->w10B2--;
    }
    if (p->w10B8 != 0) {
        p->w10B8--;
    }
    if (p->w10D4 != 0) {
        p->w10D4--;
    }
    if (p->w10D6 != 0) {
        p->w10D6--;
    }
    if (p->w106E != 0) {
        p->w106E--;
    }
    if (obj->holdTimer != 0) {
        obj->holdTimer--;
    }
    if (obj->unk107C != obj->room) {
        obj->unk107C = 0xFFFF;
    }
    if (obj->unk1060 != 0) {
        obj->unk1060--;
    }
}
#else
/* A partner's look at the scene each frame: where it waits, whether it is stuck, how it
   stands to us and the other partner, its wishes (unk10C8: mode's + reaction's + danger's),
   the nearest dangerous enemy, and what to say (Partner_QueueAdLib).
   File 1 only. */
void func_00822520(DrawObjFull *obj) {
    s32 say = -1;
    DrawObjFull *me = &gPlayers[0];
    f32 v[3];
    s32 prio;
    s32 hit;
    u8 w[2][8];
    s32 i;
    s32 k;
    s32 n;
    s32 best;
    s32 near;
    DrawObjFull *other;
    s32 dist;
    Thing *t;
    Relation *r;
    s8 *d;
    s32 id;
    s32 cls;
    s32 j;

    if (obj->kind == 1) {
        other = &gPlayers[2];
    } else {
        other = &gPlayers[1];
    }
    obj->waitPlace = select_position_node_query_mode(obj, obj->pos, 0);
    if (obj->room == gOptions.room) {
        D_0023C264 = collect_actor_current_or_forward_regions(obj, D_0084E0A0);
        if (test_single_actor_busy_state(obj) == 0) {
            v[0] = 0.0f;
            v[1] = 0.0f;
            v[2] = 100.0f;
            flvecRotY(v, flConvertStoR((u16)obj->unk92));
            v[0] += obj->pos[0];
            v[1] += 10.0f + obj->pos[1];
            v[2] += obj->pos[2];
            if (Coll_IsBlockedOnGrid0(obj->pos, v, 0x1FFFF, 0, &hit) != 0) {
                obj->stuckTime++;
                if (obj->stuckTime >= 150) {
                    obj->stuckTime = 0;
                    set_single_actor_action_and_clear_substates(obj, 0);
                    set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                }
            } else {
                obj->stuckTime = 0;
            }
        } else {
            obj->stuckTime = 0;
        }
        if (obj->motionKind == 8) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        }
    } else {
        D_0023C264 = 0;
        obj->stuckTime = 0;
    }
    obj->unk1081 = 0;
    if (obj->room == other->room && obj->unk1088 == 0) {
        if (other->unk1088 != 0) {
            obj->unk1081 = 2;
        } else if (!(D_00386110[obj->kind][me->kind].dist <= D_00386110[other->kind][me->kind].dist)) {
            obj->unk1081 = 1;
        }
    }
    if (me->inDanger == 0) {
        memset(w[0], 0, 8);
    } else {
        memcpy(w[0], (u8 *)obj->modeInfo + 0x28, 8);
    }
    if (obj->inDanger == 0) {
        memset(w[1], 0, 8);
    } else {
        memcpy(w[1], (u8 *)obj->modeInfo + 0x30, 8);
    }
    for (i = 0; i < 8; i++) {
        if (w[0][i] >= w[1][i]) {
            obj->weightsItem[i] = w[0][i];
        } else {
            obj->weightsItem[i] = w[1][i];
        }
    }
    if (me->status & 8) {
        obj->weightsItem[0] = 0x32;
    }
    if (D_00386110[obj->kind][me->kind].dist < 1000.0f && obj->unk1086 == 0 && me->unk1082 != 0) {
        switch (me->unk1075) {
        case 1:
            if (!(obj->status & 8)) {
                say = 10;
            }
            break;
        case 9:
        case 10:
            if (obj->kind == me->unk1075 - 8) {
                obj->unk1088 = 300;
                other->unk1088 = 0;
            }
            break;
        case 2:
            if (obj->unk1081 == 2) {
                break;
            }
            if (obj->unk1081 == 0) {
                if (!(obj->status & 8)) {
                    say = 5;
                }
                if (Partner_RollObeyAdLib(obj, me, 0) != 0) {
                    obj->unk1084 = D_00838CC0[obj->character];
                    obj->unk1083 = 1;
                    memcpy(obj->weightsNow, (u8 *)obj->modeInfo + 0x8, 8);
                }
            }
            obj->unk1086 = 90;
            break;
        case 4:
            if (obj->unk1081 == 2) {
                break;
            }
            if (obj->unk1081 == 0) {
                say = 6;
                if (Partner_RollObeyAdLib(obj, me, 0) != 0) {
                    obj->unk1084 = D_00838CC0[obj->character];
                    obj->unk1083 = 1;
                    memcpy(obj->weightsNow, (u8 *)obj->modeInfo + 0x18, 8);
                }
            }
            obj->unk1086 = 90;
            break;
        case 5:
            if (obj->unk1081 == 2) {
                break;
            }
            if (!(obj->status & 8)) {
                say = 7;
            }
            obj->unk1084 = D_00838CC0[obj->character];
            obj->unk1083 = 1;
            memcpy(obj->weightsNow, (u8 *)obj->modeInfo + 0x10, 8);
            obj->unk1086 = 90;
            break;
        case 8:
            if (obj->unk1081 == 2) {
                break;
            }
            if (obj->unk1081 == 0) {
                if (!(obj->status & 8)) {
                    say = 8;
                }
                if (Partner_RollObeyAdLib(obj, me, 1) != 0) {
                    obj->unk1084 = D_00838CC0[obj->character];
                    obj->unk1083 = 1;
                    memcpy(obj->weightsNow, (u8 *)obj->modeInfo + 0x20, 8);
                }
            }
            obj->unk1086 = 90;
            break;
        case 0:
            break;
        case 3:
            break;
        case 6:
            break;
        case 7:
            break;
        case 11:
            break;
        }
    }
    if (obj->unk1084 == 0) {
        memset(obj->weightsNow, 0, 8);
    }
    n = 0;
    i = 0;
    near = 0xFF;
    while (D_003840E0[obj->kind][i] != 0xFF) {
        n++;
        i++;
    }
    best = 3;
    obj->prevEnemiesSeen = obj->enemiesSeen;
    obj->enemiesSeen = n;
    for (j = 0; j < n; j++) {
        id = D_003840E0[obj->kind][j];
        t = &gEnemyPool[id];
        r = &gPlayerRelations[obj->kind][t->index];
        cls = D_00839AB0[t->kind];
        dist = r->dist;
        if (*(u8 *)&r->hidden == 0 && *(u8 *)&r->unk7 == 0 && !(t->enemyFlags & 0x200)) {
            d = D_00838D60[cls];
            for (k = 0; k < 3; k++) {
                if (dist < d[k] * 100) {
                    if (k < best) {
                        prio = d[3];
                        best = k;
                        near = (u8)id;
                    } else if (best == k && prio < d[3]) {
                        best = k;
                        near = (u8)id;
                        prio = d[3];
                    }
                    break;
                }
            }
        }
    }
    obj->prevDangerNear = obj->dangerNear;
    obj->dangerEnemy = near;
    obj->dangerNear = best;
    memset(obj->weights, 0, 8);
    for (i = 0; i < 8; i++) {
        obj->weights[i] += obj->weightsMode[i];
        obj->weights[i] += obj->weightsNow[i];
        obj->weights[i] += obj->weightsItem[i];
    }
    obj->weights[3] += D_0023B900[obj->dangerNear];
    if (obj->unk109C != -1) {
        if ((u8)Char_FindItemSlot(obj, *(u16 *)&obj->unk10A0) == 0) {
            obj->unk109C = -1;
        } else {
            obj->weights[obj->unk109C] = 0xFF;
        }
    }
    if (me->motionKind == 0x15 && me->act[2] == 10 && me->room == obj->room) {
        if (obj->unk1081 == 0 && other->goal != 11 && obj->unk1080 == 0) {
            obj->unk1080 = 1;
        }
    } else {
        obj->unk1080 = 0;
    }
    if (obj->remarkWait != 0) {
        obj->remarkWait--;
    } else {
        obj->remarkWait = 60;
        say = 9;
    }
    if (obj->flags & 0x200000) {
        say = 0;
    }
    if (obj->flags & 0x400000) {
        say = 1;
    }
    if (say != -1) {
        Partner_QueueAdLib(obj, say);
    }
    if (obj->unk109A != 0) {
        obj->unk109A--;
        if (obj->unk109A == 0) {
            obj->unk1098 = obj->unk1099;
            obj->unk1099 = 0;
        }
    }
    if (obj->unk1084 != 0) {
        obj->unk1084--;
    } else {
        obj->unk1083 = 0;
    }
    if (obj->unk1086 != 0) {
        obj->unk1086--;
    }
    if (obj->unk1088 != 0) {
        obj->unk1088--;
    }
    if (obj->unk108A != 0) {
        obj->unk108A--;
    }
    if (obj->holdTimer != 0) {
        obj->holdTimer--;
    }
    if (obj->unk107C != obj->room) {
        obj->unk107C = 0xFFFF;
    }
    if (obj->unk1060 != 0) {
        obj->unk1060--;
    }
}
#endif

/* A partner's AI from the start (players that are partners only).
   File 1 only. */
void reset_single_actor_ai_session_state_candidate(DrawObjFull *obj) {
    D_008534C0[0] = 0;
    if (obj->isNpc != 0) {
        register_unique_room_entity_kind_and_id_in_first_free_slot(0, obj->kind);
        publish_single_actor_control_byte(obj, 0);
        obj->unk105B = 0xFF;
        obj->unk1064 = 0;
        obj->unkFF1 = 0;
        obj->unk1098 = 0;
        obj->unk1099 = 0;
        obj->unk109A = 0;
        obj->unk107C = 0xFFFF;
        obj->unk1083 = 0;
        obj->remarkWait = 0x3C;
        obj->unk1034 = 0;
        obj->unk109C = -1;
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        set_single_actor_action_and_clear_substates(obj, 0);
        select_single_actor_weight_profile_candidate(obj, 0);
    }
}

/* Its mode (one of 0x14).
   File 1 only. */
void select_single_actor_weight_profile_candidate(DrawObjFull *obj, s32 mode) {
    PartnerMode *m;

    if (mode < 0x14) {
        obj->mode = mode;
        obj->modeInfo = m = &D_00838860[mode];
        memcpy(obj->weightsMode, m, 8);
        memset(obj->weightsNow, 0, 8);
        memset(obj->weightsItem, 0, 8);
    }
}

/* Sets the partner's goal to v and clears its thinking-step state and timers; the old goal is kept in unkFF6 when v is 0.
   Both games. */
void set_single_actor_goal_and_clear_nested_state_candidate(DrawObjFull *obj, u16 v) {
    s32 i;

    for (i = 0; i < 4; i++) {
        obj->thinkStep[i] = 0;
        obj->thinkTimer[i] = 0;
    }
    if (v != 0) {
        obj->unk1074 = 0;
    } else {
        obj->unk1074 = 1;
        obj->prevGoal = obj->goal;
    }
    obj->goal = v;
}

/* Both games. */
void set_single_actor_action_and_clear_substates(DrawObjFull *obj, u16 v) {
    obj->prevAiStep = obj->aiStep;
    obj->aiStep = v;
    clear_single_actor_action_substates(obj, v);
}

/* Both games. */
void clear_single_actor_action_substates(DrawObjFull *obj, u16 v) {
    s32 i;

    for (i = 0; i < 4; i++) {
        obj->moveSubStep[i] = 0;
    }
    obj->unk103A = 0;
}

/* Whether the partner is busy (in an action outside the free ones, held, or 0xBA0 & 0x200).
   Both games. */
s32 test_single_actor_busy_state(DrawObjFull *obj) {
    switch (obj->motionKind) {
    case 0:
    case 1:
    case 2:
    case 3:
#ifndef VERSION_F2  /* File 2: action 4 is busy, and the status bit is 0x400 */
    case 4:
#endif
    case 5:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x2D:
    case 0x2E:
    case 0x2F:
    case 0x3B:
        break;
    default:
        return 1;
    }
    if (obj->flags & 0x4030000) {
        return 1;
    }
#ifdef VERSION_F2
    return (obj->status & 0x400) != 0;
#else
    return (obj->status & 0x200) != 0;
#endif
}

/* Both games. */
void publish_single_actor_control_byte(DrawObjFull *obj, s8 v) {
    u8 b[4];

    b[0] = v;
    b[1] = 0;
    b[2] = 0;
    b[3] = 0;
    enqueue_four_byte_entity_payload_for_matching_registry_owner(0, obj->kind, b, -1);
}

/* Empty.
   File 1 only. */
void single_actor_goal_support_no_op(void) {
}

/* 1 while the other character is in one of the listed actions or states (unk54F, status bits).
   Both games. */
s32 test_other_single_actor_busy_state(s32 unused, DrawObjFull *other) {
    switch (other->motionKind) {
    case 0x6:
    case 0x7:
    case 0xA:
    case 0xB:
#ifndef VERSION_F2
    case 0xC:
#endif
    case 0xD:
    case 0x10:
    case 0x1A:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
#ifndef VERSION_F2
    case 0x2A:
#endif
    case 0x2B:
    case 0x2C:
    case 0x2D:
    case 0x2E:
    case 0x2F:
    case 0x30:
    case 0x31:
    case 0x32:
#ifdef VERSION_F2
    case 0x33:
#endif
    case 0x39:
    case 0x3A:
#ifdef VERSION_F2
    case 0x40:
    case 0x44:
    case 0x45:
    case 0x46:
#endif
        return 1;
    }
    if (other->flags & 0x4030000) {
        return 1;
    }
#ifdef VERSION_F2
    return (other->status & 0x400) != 0;
#else
    return (other->status & 0x200) != 0;
#endif
}

/* Thinking step: back to step 0.
   Both games. */
s32 single_actor_goal_six_reset_adapter(DrawObjFull *obj) {
    set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
    return 0;
}

/* Not done.
   Both games. */
s32 single_actor_goal_zero_returns_zero(void) {
    return 0;
}

/* 1 in actions above 5, with flags 0x30000 or status 0x200.
   Both games. */
s32 single_actor_dynamic_state_busy(DrawObjFull *obj) {
    switch (obj->motionKind) {
    case 0:
    case 1:
    case 2:
    case 3:
#ifndef VERSION_F2
    case 4:
#endif
    case 5:
        break;
    default:
        return 1;
    }
    if (obj->flags & 0x30000) {
        return 1;
    }
#ifdef VERSION_F2
    return (obj->status & 0x400) != 0;
#else
    return (obj->status & 0x200) != 0;
#endif
}
