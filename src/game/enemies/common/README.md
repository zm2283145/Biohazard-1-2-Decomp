# Common

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **common**

**This folder:** What enemies share: distances, picking a target, getting up again.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [action_dispatch_f1.c](action_dispatch_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `dispatch_sliding_model_controller_and_two_stage_initialization_candidate` | Keeps the sliding model's last position and runs the handler for its action |

### [common.c](common.c)

| Function | What it does |
|---|---|
| `Thing_GetPlayerDistance` | How far player p is from t |
| `Thing_MeasurePlayerDistance` | How far player p is from t: measured afresh when t's flag 0x40 is set and the player is not at t's height, else from the relation table |
| `Thing_GetPlayerBackAngle` | Which way player p is from t, from t's facing away |
| `Thing_GetPlayerAngle` | Which way player p is from t, relative to its heading |
| `Thing_GetPlayerDirection` | Player p's direction from t, as the relation table has it |
| `Thing_IsPlayerHidden` | Whether player p is hidden from t |
| `Thing_GetNpcDistance` | How far NPC n is from t |
| `Thing_MeasureNpcDistance` | The same for NPC n |
| `Thing_GetNpcAngle` | Which way NPC n is from t, relative to its heading |
| `read_secondary_relative_bearing_or_actor_override_candidate` | Returns the direction of player k from the thing, relative to its heading and turned half a circle, from the table of directions; its own target direction ... |
| `Thing_UpdateTargetRelation` | Updates t's distance (keeping last frame's) and direction to target |
| `Thing_UpdateTargetDistance` | t's distance to target, measured (Thing_MeasurePlayerDistance / Thing_MeasureNpcDistance); keeps last frame's |
| `Thing_GetTargetAngle` | target's direction relative to t's heading |
| `Thing_TakeCandidateTarget` | Takes t's candidate target (unkB24) when it is a player or an NPC (its number in unkB1D); otherwise clears unkB1E. Returns whether it did |
| `test_actor_and_related_flag176_bit_zero_candidate` | Whether t and its target both stand on floors whose id has bit 0 clear; File 2 also wants the target's status bit 0x2000 clear |
| `GammaHunter_Update` | Runs a gamma hunter (type 23) for one frame: refreshes target distance and angle, reacts to hits, steps its action, applies root movement, queues it for ... |
| `GammaHunter_Init` | Sets up a gamma hunter's collision spheres, shadow, turn speeds and initial or dead pose |

### [common_f2.c](common_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `dispatch_twenty_three_active_entity_category_callbacks_candidate` | Runs the callback for a visible object's kind, if the kind has one |
| `initialize_descriptor64_then_tick_animation_in_two_phases_candidate` | Starts motion 0x64 on all tracks in its first phase and steps the animation in its second |

### [common_2.c](common_2.c)

| Function | What it does |
|---|---|
| `dispatch_twenty_three_active_entity_category_callbacks_candidate` | Does what the enemy's type has for the frames its motion passes in this step of speed; nothing while it is hidden |
| `request_actor_sound_on_primary_animation_frame_crossing_candidate` | Plays sound, or one of the range sounds from it on at random, when the motion passes frame |
| `crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate` | Plays sound or a variation of it when the motion passes frame: vary 1 takes turns between two by the frame count, more picks one of vary at random |
| `Actor_SpawnFloorSplashOnFrame` | Makes a splash or another floor effect under part of the enemy's model, by kind, when the motion passes frame |
| `crossing_gated_actor_audio_by_predicate_and_global_bit_candidate` | Plays one of two sounds when the motion passes frame: sound2 when test_actor_sound_selector_not_one says so, else sound |
| `crossing_gated_spawn_from_actor_pose_and_fixed_local_offset_candidate` | Makes effect 0 (func_005524F0) at the point D_006F4D80 of the enemy's own space when the motion passes frame |
| `crossing_gated_collision_flag_and_descriptor_update_candidate` | When the motion passes frame: mode 2 sets bit 0 of the byte at 0x115; mode 0 clears that byte, attaches contact descriptor `sound` to the enemy and returns 1 |
| `crossing_gated_actor_action_from_saved_abb_byte_candidate` | Passes the byte at 0xABB to select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate when the motion passes frame |
| `crossing_gated_descriptor_update_excluding_actions3_and4_candidate` | Attaches contact descriptor `sound` to the enemy when the motion passes frame, unless it is hurt or down (action 3 or 4) |
| `crossing_gated_position_audio_with_optional_random_range_candidate` | Plays sound at pos, or one of the range sounds from it on at random, when the motion passes frame |

### [common_3.c](common_3.c)

| Function | What it does |
|---|---|
| `read_relative_target_bearing_or_actor_override_candidate` | The direction from thing o to player k relative to its heading, or to its own target (0xBD8) when flag 0x80 is set |
| `read_cached_target_auxiliary_byte_unless_actor_flag10_candidate` | Whether thing o is hidden from player k; 0 for no thing or one with flag 0x10 |
| `initialize_descriptor64_then_tick_animation_in_two_phases_candidate` | Starts motion 0x64 and keeps it running |

### [set_route_start.c](set_route_start.c)

| Function | What it does |
|---|---|
| `tick_actor_parity_primary_dispatch` | Saves the actor's previous position and facing, runs the handler for its action (by parity), and builds its displacement |

Made by `tools/signs.py`.
