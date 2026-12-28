/* FILE 1 ONLY | menus > in game > game_ptr_tables_f1.c */
/* GAME.BIN: initialized non-enemy dispatch, script opcode, and data pointer tables. */
#include "common.h"
#include "src/menus/in_game/game_ptr_tables_f1.h"

u32 D_006FD420[12] = {
    0x06050A05U, 0x08050705U, 0x000000FFU, 0x00000000U, 0x0023B0F8U, 0x0023B100U, (u32)D_006FD420,
    0x0023B108U, 0x0023B110U, 0x00000000U, 0x00000000U, 0x00000000U,
};

/* D_00709680 is the jump table of Zone_PlaceActorAtKind1Pose, built from C. */

/* D_007097E0 is the jump table of Effect_SampleTrackPose, built from C. */

/* the jump table of MotEvent_Effect comes from its C */

/* D_00709A90 is the jump table of select_interaction_response_code_from_actor_policy_and_contact_candidate, built from C. */

/* D_00709BA0 is the jump table of Char_HasItemMatchingSelector, built from C. */

/* D_00709BE0 is the jump table of record_local_actor_resource_recipe, built from C. */

/* D_00709E90 is the jump table of func_00590D90, built from C. */

/* D_00709ED0 is the jump table of Zone_StartDoorWalkFromKind1, built from C. */

/* D_00709F00 is the jump table of admit_collision_proxy_by_actor_class_policy_and_local_identity_candidate, built from C. */

/* D_0070A810 is the jump table of GamePhase_ScenarioEnd, built from C. */
/* D_0070A860 is the jump table of GamePhase_ScenarioEndOnline, built from C. */

/* D_0070AB70 retired: jump table built from C. */

/* The tables at 0x0070B240, 0x0070B270 and 0x0070B2A0 are func_005FBF80's jump tables, built from C. */

/* D_0070B360 is the first jump table of Char_TurnLinkedPush, built from C. */

/* D_0070B390 is the second jump table of Char_TurnLinkedPush, built from C. */

/* D_0070B3C0 retired: jump table built from C. */

/* D_0070B3E0 retired: jump table built from C. */

/* D_0070B400 retired: jump table built from C. */

/* D_0070B590 is the inner jump table of update_resource_bound_render_work_..., built from C. */
/* D_0070B5B0 is the outer jump table of update_resource_bound_render_work_..., built from C. */

/* D_0070B9B0 retired: jump table built from C. */

/* D_0070DBD0 retired: jump table built from C. */

/* D_0070E160 retired: jump table built from C. */

/* D_0070E190 is the jump table of tick_actor_category_twelve_two_stage_twelve_position_rotation_puzzle_candidate, built from C. */
