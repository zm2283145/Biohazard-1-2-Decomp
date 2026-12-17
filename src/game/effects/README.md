# Effects

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **effects**

**This folder:** Smoke, sparks, blood and other effects.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [pool/](pool) | Creating, linking and updating effects | 33 |

## Files here

### [effects.c](effects.c)

| Function | What it does |
|---|---|
| `build_render_work_matrix_from_short_angles_and_position_candidate` | t's matrix from its angles and position |
| `set_render_work_and_children_three_float_parameter_override_candidate` | Gives effect p and its parts the colour (r, g, b) at full strength (flag 0x40) |
| `func_005BA250` | Gives effect e the colour in the first three floats of D_0048BE14 and the size in the fourth (flag 0x100) |
| `select_render_work_resource_variant_candidate` | Sets an effect's kind and its variant (-1: a random one of the kind's) |
| `resolve_global_scene_track_header_and_relative_group_pointer` | The definition (and its parts) of effect n |
| `construct_up_to_three_parent_bound_resource21_effect_variants_in_scenario18` | In scenario 0x18, makes three of effect 0x21 that follow a player, each a different joint |
| `set_work_visibility_from_selected_bit_of_global_effect_mask_candidate` | Shows effect p while its bit (unk30) in D_003AEF6C is set, and hides it otherwise |
| `request_actor_bank_twelve_sound_at_explicit_position_when_actor_tags_present` | Plays sound a of bank 0xC at position b, for an owner whose unk554 or variant is set |
| `rotate_vector_by_low16_turn_angle_about_y_candidate` | Turns the vector v round the y axis by ang (0x10000 a turn) |
| `advance_room_gated_effect_channels_and_countdown_by_two_candidate` | An effect's update: samples every part's transform (unkF4 keeps the results), moves unk10 up and unkE down by 2, and goes to step 2 once unkE is below 0 |
| `Eff_SamplePieceChannels` | Samples every type-11 channel of a piece's track list at the effect's frame as 1 - value / 16 into scale |
| `Eff_StepFacingParts` | Frees a facing effect when its lifetime ends, otherwise samples its parts and offsets their yaw by camera angle |

Drafts that do not match the game yet: `func_005B99B0`.

### [effects_f1.c](effects_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_0055F580` | Sets up a spinning particle: random spin speeds, a delay of 5, and a random drift direction and push |
| `func_0055F840` | Releases an effect's matrix records and returns its slot to the pool |
| `release_room_gated_effect_resources_and_pool_slot_candidate_0055FAF0` | Releases an effect's matrix records and returns its slot to the pool |
| `release_room_gated_effect_resources_and_pool_slot_candidate_005B92F0` | Releases an effect's matrix records and returns its slot to the pool |
| `sample_and_scale_piece_type_eleven_channels_by_supplied_float` | Samples each type-11 channel of a piece and stores one minus its value over 16, times scale |
| `allocate_room_gated_owner_effect_type10_variant_candidate` | Starts effect 0x23 on an owner, unless flag 0x40000 is set or the current room has no height for it |

### [effects_f2.c](effects_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `sample_joint_effect_children_and_advance_two_step_render_counters` | Runs an effect on a joint of its character for a frame: takes the joint's matrix (kind 3 only its place), samples every part's transform (unkF4 keeps the ... |
| `func_0055FCE0` | Counts down an effect's timer; below zero, shows the effect and runs its last step (2) |
| `func_00563710` | Returns an effect to the pool |
| `integrate_saved_origin_effect_and_delayed_fade_without_matrix_rebuild_candidate` | Moves a drifting spark or fragment one frame (turning, moving and speeding up); after its life it fades out, and it ends when it has faded or hits the scene |
| `func_00627AC0` | Sets a new effect's model (0x23A) and resets to 1 its three values at 0xB4, its colour, the floats at 0x220 and 0x224 and the diagonal of its matrix |
| `add_delta_clamped_to_channels` | Adds delta to every channel of an effect's parts and keeps each channel between 0 and 1 |

### [effects_2.c](effects_2.c)

| Function | What it does |
|---|---|
| `key_value` | A key's value |
| `create_room24_effect22` | In scenario 0x18, inside a sound area whose id's high byte is 0x43 or 0x44, creates effect 0x22 at a point and starts its parts |
| `func_0055F870` | Runs the step of a drifting spark: start, fly or end (jtbl_006D5BE8) |
| `interpolate_one_eighteen_work_parameters` | Steps channel ch of light effect p along its n keys from k (Key_Interpolate reads the value at the channel's frame): scale, alpha, colour, turn, place and the ... |
| `Key_Interpolate` | The value at frame of n keys (each a value and the frame it is reached at), in a straight line between them |
| `dispatch_room_gated_effect_and_initialize_owner_node_matrix_candidate` | Runs the step of an effect that shows only in some rooms: start, run or end (jtbl_006D81B8) |
| `set_room_gated_effect_visibility` | Shows the effect in scenario 0x23 while global flag 0x40000 is clear and the room has a height in D_006D8190, hides it otherwise; returns that height |
| `allocate_actor_owned_surface_effect_from_mode_table_candidate` | Makes the effect D_006D81E0 gives for kind at ofs, on the owner's matrix when there is one; it belongs to the owner |
| `initialize_render_work_resource_and_unit_parameters` | Sets a new effect's model (0x23A) and resets to 1 its three values at 0xB4, its colour and the floats at 0x220 and 0x224 |
| `tick_child_rotation_effect` | An effect that stays hidden for its delay, then each frame samples its parts' transforms and moves the changed ones unkF0 toward the camera, until its lifetime ... |
| `follow_parent_anchor` | Follows the point at 0x1F0 of the effect's parent actor; on its first run sets bytes 0x4 and 0x23C by the target's type, or releases the effect when it has no ... |
| `count_down_effect_callback_delay` | Counts down an effect's delay and, when it ends, starts its random-yaw update |

### [effects_3.c](effects_3.c)

| Function | What it does |
|---|---|
| `sample_texture_offsets` | The texture offsets of a scene effect: the u and v channels of a track group, each key value over 4096 reduced to its fractional part |
| `spawn_node_surface_effect` | Puts surface effect `kind` (dust, a splash) where a model node, moved by the offset rot when given, stands over the floor: in mode 0 only on a kind 0x81 floor, ... |
| `update_spinning_fall_effect` | Update of a falling, spinning effect: it waits a random 0 to 4 frames, then turns by a fixed random step while moving along its velocity and gravity; when its ... |
| `follow_parent_and_emit_effect10` | Update of an effect that copies the matrix and position of the effect it follows while that one is alive and of kind 0xF, adding effect 0x10 at the followed ... |
| `update_effect_with_random_yaw` | Update of an effect that samples its parts until its time (unkE, down by 2 a frame) is below 0 and then frees it; the first call places it at its offset and, ... |
| `tick_flag_fade_effect` | Waits for an event flag, plays a sound, then fades the effect out at an accelerating rate and releases it |

### [effects_4.c](effects_4.c)

| Function | What it does |
|---|---|
| `tick_scattered_pose_work` | One step of a scattering pose work: turns it by its spin, moves it by its speed (which accelerates), shrinks its scale once its time is up and ends it when the ... |
| `init_room_gated_effect_matrix` | Builds a room-gated effect that sits on a joint of the actor it follows: the offset from the table (z -10 and the effect turned half a circle for kind 1) is ... |

### [effects_5.c](effects_5.c)

| Function | What it does |
|---|---|
| `spawn_surface81_effect_at_query_height_with_optional_scale_candidate` | Makes effect kind on the floor under pos when that floor is of kind 0x81; scale (when given) becomes its velocity, with flag 4 |
| `save_actor_height_in_four_slot_bookmark_candidate` | Keeps the height of a thing of kind 0 to 3 in D_0070E4C0 |
| `Eff_SpawnWaterSplash` | Spawns scaled water-entry or wading surface effects at an actor's water height; match: built at -O3 |
| `Eff_OffsetFromActorOrJoint` | Places an effect at a character's position, or at one of its model's joints, plus the offset turned by the character's heading and raised by 3 |

### [effects_6_f1.c](effects_6_f1.c)

**File 1 only.**

Drafts that do not match the game yet: `sample_scene_track_group_into_piece_scale_translation_and_angle_channels`.

### [effects_6_f2.c](effects_6_f2.c)

**File 2 only.**

Drafts that do not match the game yet: `sample_scene_track_group_into_piece_scale_translation_and_angle_channels`.

### [effects_7_f2.c](effects_7_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `update_sampled_effect` | A delayed effect that samples the transform of each of its parts every frame: waits out its delay, then runs until its timer ends, when it restarts, holds or ... |

### [effects_8_f2.c](effects_8_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EffectChild_Update` | Child effect update: counts its delay down (hidden until it ends), then after the sound delay plays the variant's sound once, ends when its life counter drops ... |

### [effects_9_f1.c](effects_9_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `update_sampled_effect` | A delayed effect that samples the transform of each of its child parts every frame: waits out its delay, then runs until its timer ends, when it restarts, ... |
| `update_sampled_effect_random_heading` | A delayed effect that gives its second part a random roll (its third angle, in sixteenths of a turn) while it samples the parts every frame; at the end of its ... |
| `update_sampled_effect_random_scale` | A delayed effect that scales all its parts by one random value and moves them 45 toward the camera while it samples them every frame; releases itself when its ... |
| `update_sampled_effect_fade_out` | A delayed effect that samples its child parts while it holds, then waits and fades the child scalars down before it releases itself |
| `update_spinning_effect` | A delayed effect that starts spinning in a random direction once its delay is over and moves under its acceleration, until it has faded out or run for too long |
| `tick_owner_floor_effect` | While its owner is in danger (status bit 2), drops a short-lived effect on the floor under the owner every 30 to 37 frames and plays a sound, if the owner is ... |

### [effects_10_f2.c](effects_10_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00563A30` | Releases an effect's matrix records and returns its slot to the pool |
| `func_006E7130` | Starts an effect for each of the job's four values from the second that is not 0xFF, then ends the job |
| `func_006E7250` | Starts effect 5 at each position of the list chosen by the job's first value, then ends the job |
| `func_006E7510` | Starts effect 7 at two positions, with the job's second value as their delay, then ends the job |

### [effects_11_f1.c](effects_11_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `integrate_saved_origin_effect_and_delayed_fade_without_matrix_rebuild_candidate` | Moves a drifting spark or fragment one frame (turning, moving and speeding up); after its life it fades out, and it ends when it has faded or hits the scene |
| `add_delta_clamped_to_channels` | Adds delta to every channel of an effect's parts and keeps each channel between 0 and 1 |
| `EffectChild_Update` | An effect that plays a sound: hidden until its delay ends, it plays its variant's sound once after the sound delay, samples each part's transform every frame, ... |

### [effects_12_f2.c](effects_12_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0055FD20` | Moves a falling effect by its velocity and keeps its follow-up point; ends it (and its children) when its owner is hidden or the effect reaches the owner's ... |
| `func_0068FCB0` | Starts the callback task of a living player's effect unless one is running: their byte at 0x3134E4 becomes 15 and the low two bits of `flags` go to 0x3134E8 |
| `func_006E6310` | Starts effect 4 at each position of the list chosen by the job's first value, giving each the job's second value, then ends the job |

### [effects_13_f1.c](effects_13_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `update_region_admitted_effect_from_character_joint_with_table_height_offset` | Runs effect e while the flag of the current room in D_0048BFA0 is set and its character stands in a sound area whose id's high byte is 0x43 or 0x44: puts it on ... |

### [effects_14_f2.c](effects_14_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `update_random_angle_effect` | Render work that picks one of sixteen random angles on its first tick, counts down, samples each child's transform and sets the angle on the marked child |
| `tick_child_rotation_effect` | Render work that stays hidden for its start delay, then counts down and samples each child's transform, shifting the child positions that were sampled by the ... |
| `follow_parent_anchor` | Render work that on its first update picks its start mode and sound from the owner's class, then keeps its offset at the owner's point 0x1F0 and runs the ... |

### [effects_15_f1.c](effects_15_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_0055F890` | Starts a drifting spark: shows it at its start position with two random spins, an upward speed and a random sideways drift, for 5 frames before it fades |

### [effects_16_f2.c](effects_16_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `update_effect_with_random_yaw` | Starts an effect on its first frame (copies its offset to its position and picks a random yaw when its flag 0x80 is set), then samples all its children each ... |
| `update_spinning_fall_effect` | A particle that waits a random delay, then spins and falls under gravity; an optional sideways flight runs for flightTime frames and re-rolls the fall speed ... |

### [landing_effects_f2.c](landing_effects_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0055F130` | In step 1 counts its timer down; when it runs out, spawns the surface 0x81 effect 120 units ahead of the thing and moves on to step 2 |

Made by `tools/signs.py`.
