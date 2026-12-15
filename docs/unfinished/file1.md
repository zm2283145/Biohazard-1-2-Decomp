# File 1: functions that are left

987 functions, shortest first in each subject. [How to take one](../DECOMPILING.md). [Both games' subjects](../UNFINISHED.md).

**Goes in** is the file that has the function before it in the game. A *draft* is C that does not give the
game's bytes yet.
*The other game's C* is finished there, but differs here.

## Game: camera

The camera: the room's fixed cameras, rails and paths, which one is in use, and the cut-scene camera.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `RoomCam_Choose` | `game` 0058E7B0 | 228 | [draft](../../src/game/camera/room_cameras.c#L621) | Once a frame: picks the camera (the one held by unk6, else the highest-priority one whose zone our player is in, keeping the current one among equals); a new camera waits up to 8 frames when it ranks ... |
| `RoomCam_IsPlayerInside` | `game` 0058F720 | 418 | [draft](../../src/game/camera/room_cameras.c#L357) | Whether our player (10 up) is inside camera c's zone (eight corners) |

## Game: combat

Hit shapes and damage.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `clamp_admitted_actor_z_behind_registered` | `game` 006BE610 | 81 | [draft](../../src/game/combat/hit_shapes/hit_shapes.c#L639) | Keeps players behind wall w: offline every player in the current room, online only ours |
| `resolve_capsule_against_sphere_center_using_segment_projection_candidate` | `game` 006BCFB0 | 142 | [draft](../../src/game/combat/hit_shapes/hit_shapes_f1.c#L24) | Tests a capsule against a sphere (radius `r`, centre `c`); when they overlap, `push` gets the vector that moves the capsule out of the sphere: sideways along the capsule's perpendicular, or away from ... |
| `func_006BE760` | `game` 006BE760 | 163 | [hit_shapes.c](../../src/game/combat/hit_shapes/hit_shapes.c) | Calls count\_frames\_in\_same\_cell, Thing\_GetPlayerDistance, decrement\_actor\_c2e\_timer |
| `func_006BE9F0` | `game` 006BE9F0 | 200 | [hit_shapes.c](../../src/game/combat/hit_shapes/hit_shapes.c) | Called by func\_006BE760, func\_006CFD10. Calls apply\_three\_signed\_angles\_to\_selected\_model\_node\_matrix40 |
| `resolve_directed_angular_volume_contact_point_candidate` | `game` 006BDEA0 | 274 | [hit_shapes_4.c](../../src/game/combat/hit_shapes/hit_shapes_4.c) | Its name says: resolve directed angular volume contact point |
| `select_deepest_admitted_actor_overlap_resolve_shape_pair_and_apply_candidate` | `game` 006BC150 | 297 | [draft](../../src/game/combat/hit_shapes/hit_shapes.c#L510) | Hit entry i (o, shape w) against the others of the kinds in mask: the one overlapping most (ahead of o, for kind 1) is pushed off; 1 when there was one |
| `func_006BD1F0` | `game` 006BD1F0 | 692 | [draft](../../src/game/combat/hit_shapes/hit_shapes.c#L191) | Capsule a against capsule b (radii summed): 1 when they overlap, with how to push a off (out of b) in push |

## Game: effects

Smoke, sparks, blood and other effects.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `offset_effect_position_from_actor_or_model_node_candidate` | `game` 005B9890 | 70 | [draft](../../src/game/effects/effects_f1.c#L170) | Places an effect at an actor's position, or at one of its model's joints, plus the offset turned by the actor's heading and raised by 3 |
| `sample_piece_type_eleven_channels_as_one_minus_value_over_sixteen` | `game` 00560430 | 71 | [effects.c](../../src/game/effects/effects.c) | Its name says: sample piece type eleven channels as one minus value over sixteen |
| `enqueue_enabled_render_work_subparts_candidate` | `game` 00620770 | 80 | [pool_2.c](../../src/game/effects/pool/pool_2.c) | Its name says: enqueue enabled render work subparts |
| `spawn_actor_surface_height_effects_by_mode_candidate` | `game` 005B93D0 | 121 | [effects_5.c](../../src/game/effects/effects_5.c) | Its name says: spawn actor surface height effects by mode |
| `func_00623A10` | `game` 00623A10 | 130 | [effects.c](../../src/game/effects/effects.c) | Calls release\_render\_work\_child\_matrix\_records\_candidate, sample\_child\_transform\_into\_matrix\_work\_candidate, func\_00620530 |
| `sample_child_transform_with_flags_and_actor_offsets_candidate` | `game` 00621060 | 194 | [pool_f1.c](../../src/game/effects/pool/pool_f1.c) | Its name says: sample child transform with flags and actor offsets |
| `sample_parent_bound_effect_then_hold_fade_and_emit_type1e_parent_particles` | `game` 00622140 | 213 | [effects_3.c](../../src/game/effects/effects_3.c) | Its name says: sample parent bound effect then hold fade and emit type1e parent particles |
| `sample_scene_track_group_into_piece_scale_translation_and_angle_channels` | `game` 00560080 | 223 | [draft](../../src/game/effects/effects_6_f1.c#L45) | Samples every channel of one part's tracks at the effect's frame into out: position and scale (the key's value over 16) and the three angles as 16-bit turns |
| `func_005B9E50` | `game` 005B9E50 | 254 | [effects_2.c](../../src/game/effects/effects_2.c) | Calls Coll\_GetFloorHeight, create\_child\_render\_work\_and\_optional\_parent\_matrix\_candidate, func\_00620530 |
| `func_005B99B0` | `game` 005B99B0 | 294 | [draft](../../src/game/effects/effects.c#L191) | The splashes a character makes: for each of its bones in D\_006D8220 (e's unk4 picks the set in D\_0023A940), one where the bone is in the water's band and one where it crosses its surface (or moves ... |
| `func_00623570` | `game` 00623570 | 296 | [effects.c](../../src/game/effects/effects.c) | Calls RoomLight\_SetCurrent, func\_00620530 |
| `update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate` | `game` 00622F00 | 390 | [effects_9_f1.c](../../src/game/effects/effects_9_f1.c) | Its name says: update resource bound render work parent identity child sampling and fade lifecycle |

## Game: enemies

One folder or file per enemy, and what they share.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `draw_signed_byte_row_value_divide_clock` | `game` 006031E0 | 29 | [draft](../../src/game/enemies/targeting/targeting_2.c#L39) | One of the eight waits in row of D\_006F7700 at random, in game frames (at least 1) |
| `decay_group_slot_score_by_divisor_selected_step_candidate` | `game` 006054B0 | 34 | [draft](../../src/game/enemies/targeting/targeting_f1.c#L96) | Lowers how well t knows a player (group 0) or NPC (group 1), by a step that shrinks as the divisor grows; it goes back to 0 when it leaves 0 to 0x1FFF. |
| `choose_unit_turn_step_inside_signed_limit_or_limit_step_outside_candidate` | `game` 00603530 | 36 | [draft](../../src/game/enemies/targeting/targeting_2.c#L52) | How far to turn from one angle towards another this time: limit, or a single unit once less than limit is left; 0 when they are equal |
| `set_start_position` | `game` 0069A6E0 | 52 | [draft](../../src/game/enemies/neptune_shark/neptune_shark_5_f1.c#L36) | Places it at x 450, with the z of the thing in D\_0023BFAC, or two times in three a random z from 5700 up to 7600 |
| `choose_home_circle_state` | `game` 00676E30 | 53 | [draft](../../src/game/enemies/zombie/zombie_10_f1.c#L34) | Its name says: choose home circle state |
| `func_005B4600` | `game` 005B4600 | 56 | [draft](../../src/game/enemies/crow/crow_3.c#L38) | Called by initialize\_variant\_e\_actor\_motion\_flags\_and\_surface\_state\_candidate, variant\_e\_idle\_motion0, variant\_e\_motion1\_boundary. Calls ... |
| `init_joint_oscillators` | `game` 0068EAF0 | 63 | [draft](../../src/game/enemies/queen_leech/queen_leech_f1.c#L99) | Sets the sixteen joints' sway to its start: the speeds by the frame rate, and one phase for each pair of joints |
| `select_actor_state_one_pattern_with_health_weighted_rejection` | `game` 00659930 | 71 | [draft](../../src/game/enemies/g_mutant/g_mutant_2.c#L55) | Starts action 1 at the next step of its pattern, with a random wait and the next route point in the direction it faces |
| `sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate` | `game` 00603260 | 77 | [draft](../../src/game/enemies/targeting/targeting_3.c#L67) | One of kind's eight waits at random, by the difficulty (D\_006F7740, in seconds), scaled by the percentage the weapon that hit t has in D\_006F79E0, in game frames (at least 1) |
| `func_006C0BE0` | `game` 006C0BE0 | 89 | [draft](../../src/game/enemies/thanatos/thanatos_6_f1.c#L138) | Compares where it stands with the door it is heading for, by func\_006C4850's number for a place in the room |
| `select_reaction_motion_from_two_bits_then_enter_matching_recovery_substate_candidate` | `game` 0059DAA0 | 90 | [leechman.c](../../src/game/enemies/leechman/leechman.c) | Its name says: select reaction motion from two bits then enter matching recovery substate |
| `func_005B1780` | `game` 005B1780 | 94 | [crow.c](../../src/game/enemies/crow/crow.c) | Calls activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate, set\_variant\_e\_action\_and\_initialize\_transition\_candidate |
| `primary_one_state0_alternate_descriptor_on_animation_cycle_candidate` | `game` 0057A0F0 | 95 | [gamma_hunter.c](../../src/game/enemies/gamma_hunter/gamma_hunter.c) | Its name says: primary one state0 alternate descriptor on animation cycle |
| `choose_related_actor_followup_from_counter_and_target_geometry_candidate` | `game` 005805D0 | 96 | [regis_licker_3_f1.c](../../src/game/enemies/regis_licker/regis_licker_3_f1.c) | Its name says: choose related actor followup from counter and target geometry |
| `maintain_roster_relative_pose_with_periodic_random_sound_and_related_target_transition` | `game` 0066C8F0 | 97 | [zombie_4.c](../../src/game/enemies/zombie/zombie_4.c) | Its name says: maintain roster relative pose with periodic random sound and related target transition |
| `variant_e_random_motion5_or1b_contact_wait_candidate` | `game` 005B0B50 | 99 | [crow_2.c](../../src/game/enemies/crow/crow_2.c) | Its name says: variant e random motion5 or1b contact wait |
| `func_005A3550` | `game` 005A3550 | 100 | [caterpillar.c](../../src/game/enemies/caterpillar/caterpillar.c) | Called by update\_category\_nine\_actor. Calls test\_actor\_room\_owner\_authority\_when\_session\_submode\_requires\_it\_candidate, Thing\_GetHeldObject, return\_cached\_target\_bearing\_relative |
| `func_005B1470` | `game` 005B1470 | 100 | [crow.c](../../src/game/enemies/crow/crow.c) | Calls SetVector, tick\_actor\_animation\_tracks\_candidate, Coll\_GetFloorHeight |
| `func_005B31D0` | `game` 005B31D0 | 100 | [crow.c](../../src/game/enemies/crow/crow.c) | Calls tick\_actor\_animation\_tracks\_candidate, activate\_actor\_animation\_track\_banks, set\_variant\_e\_action\_and\_initialize\_transition\_candidate |
| `play_pose_mode_recovery_25_or_26_then_branch_on_health_roster_and_incline` | `game` 0066DCD0 | 100 | [zombie_12_f1.c](../../src/game/enemies/zombie/zombie_12_f1.c) | Its name says: play pose mode recovery 25 or 26 then branch on health roster and incline |
| `try_related_actor_interaction_after_vertical_and_action_admission_candidate` | `game` 00580F00 | 102 | [regis_licker_4.c](../../src/game/enemies/regis_licker/regis_licker_4.c) | Its name says: try related actor interaction after vertical and action admission |
| `func_00575180` | `game` 00575180 | 103 | [action_dispatch_f1.c](../../src/game/enemies/common/action_dispatch_f1.c) | Calls bind\_model\_slot\_to\_external\_pose\_and\_copy\_current\_pose |
| `advance_actor_interaction_wait_with_incline_dependent_motion_switches_candidate` | `game` 00675B60 | 103 | [zombie_17_f1.c](../../src/game/enemies/zombie/zombie_17_f1.c) | Its name says: advance actor interaction wait with incline dependent motion switches |
| `glide_actor_with_received_transform` | `game` 005DFA70 | 104 | [alpha_hunter_3.c](../../src/game/enemies/alpha_hunter/alpha_hunter_3.c) | As in the other game: Glides the actor to a stored point over 20 steps with a motion, then restores the action bytes saved in the actor |
| `func_006251D0` | `game` 006251D0 | 104 | [scissortail.c](../../src/game/enemies/scissortail/scissortail.c) | Calls select\_category\_motion\_with\_previous\_state\_blend\_and\_special\_initial\_frame\_policy, tick\_actor\_animation\_tracks\_candidate, activate\_actor\_animation\_track\_banks |
| `adjust_variant_f_surface81_height_in_scenario1c_rooms1d21_candidate` | `game` 005B8BF0 | 105 | [tentacle_tip_3.c](../../src/game/enemies/tentacle_tip/tentacle_tip_3.c) | Its name says: adjust variant f surface81 height in scenario1c rooms1d21 |
| `tick_table_sway_actor` | `game` 00662EB0 | 105 | [draft](../../src/game/enemies/crowd/crowd_2_f1.c#L36) | Runs the enemy for a frame: the first time it takes a figure for each place in its row of D\_006E3F30 and starts them at random points of their sway; after that it only sways them |
| `func_0055ECC0` | `game` 0055ECC0 | 106 | [rusted_rods.c](../../src/game/enemies/rusted_rods/rusted_rods.c) | Calls initialize\_unmarked\_bank\_tracks\_from\_slot\_selected\_six\_byte\_motion\_record\_candidate, activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate |
| `func_005A2A60` | `game` 005A2A60 | 106 | [caterpillar.c](../../src/game/enemies/caterpillar/caterpillar.c) | Calls tick\_actor\_animation\_tracks\_candidate, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, func\_005A3160 |
| `choose_actor_home_radius_or_related_target_action_after_reset_candidate` | `game` 00677D40 | 107 | [zombie_4.c](../../src/game/enemies/zombie/zombie_4.c) | Its name says: choose actor home radius or related target action after reset |
| `func_006C4850` | `game` 006C4850 | 107 | [thanatos_7_f1.c](../../src/game/enemies/thanatos/thanatos_7_f1.c) | Called by func\_006BF7D0, func\_006C0BE0, func\_006C4DB0 |
| `func_0059C3B0` | `game` 0059C3B0 | 108 | [leechman.c](../../src/game/enemies/leechman/leechman.c) | Calls switch\_secondary\_actor\_motion\_with\_blend\_policy\_or\_tick\_existing\_motion\_candidate, ItemObj\_FindNearestPickup, S16\_ClampAbs |
| `primary_three_state2_route_finished_response_by_health_and_variants_candidate` | `game` 0057C1D0 | 110 | [gamma_hunter.c](../../src/game/enemies/gamma_hunter/gamma_hunter.c) | Its name says: primary three state2 route finished response by health and variants |
| `tick_cutscene_owned_actor_script_motion_and_action_23_callbacks_candidate` | `game` 00688480 | 110 | [placement.c](../../src/game/enemies/placement/placement.c) | As in the other game: Runs a thing that a cutscene plays with: shows it, starts action 6 step 0x23 when the cutscene asks for it, moves and turns it for as many frames as it says, and plays its motion |
| `func_0055EF70` | `game` 0055EF70 | 112 | [rusted_rods.c](../../src/game/enemies/rusted_rods/rusted_rods.c) | Calls initialize\_unmarked\_bank\_tracks\_from\_slot\_selected\_six\_byte\_motion\_record\_candidate, tick\_actor\_animation\_tracks\_candidate, crossing\_gated\_collision\_flag\_and\_descriptor\_update\_candidate |
| `func_0059D0A0` | `game` 0059D0A0 | 112 | [leechman.c](../../src/game/enemies/leechman/leechman.c) | Calls switch\_secondary\_actor\_motion\_with\_blend\_policy\_or\_tick\_existing\_motion\_candidate, attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet, S16\_ClampAbs |
| `apply_variant_f_action_scaled_rotation_root_translation_candidate` | `game` 005B81D0 | 112 | [tentacle_tip_f1.c](../../src/game/enemies/tentacle_tip/tentacle_tip_f1.c) | Its name says: apply variant f action scaled rotation root translation |
| `tick_detoured_target_approach_until_close_timeout_or_direction_change` | `game` 00667630 | 112 | [zombie_f1.c](../../src/game/enemies/zombie/zombie_f1.c) | Its name says: tick detoured target approach until close timeout or direction change |
| `refresh_scene1_room12_forward_proxy_selection_and_latched_scenario_bit_admission` | `game` 0062BE40 | 113 | [scissortail_4.c](../../src/game/enemies/scissortail/scissortail_4.c) | Its name says: refresh scene1 room12 forward proxy selection and latched scenario bit admission |
| `func_00659C50` | `game` 00659C50 | 113 | [g_mutant_2.c](../../src/game/enemies/g_mutant/g_mutant_2.c) | Called by func\_00655B10. Calls construct\_room\_local\_pose\_work\_from\_preset\_without\_initial\_descriptor\_attachment, func\_00658760 |
| `approach_selected_scene_endpoint_with_wrapped_index_turning_and_motion8` | `game` 00625BD0 | 114 | [scissortail_9_f1.c](../../src/game/enemies/scissortail/scissortail_9_f1.c) | Its name says: approach selected scene endpoint with wrapped index turning and motion8 |
| `tick_actor_family_5aa160_state_animation_and_contact_pipeline_candidate` | `game` 00579CB0 | 115 | [common.c](../../src/game/enemies/common/common.c) | Its name says: tick actor family 5aa160 state animation and contact pipeline |
| `run_heading_selected_route_motion8_with_timer_target_and_obstacle_steering` | `game` 00624780 | 115 | [scissortail_2.c](../../src/game/enemies/scissortail/scissortail_2.c) | Its name says: run heading selected route motion8 with timer target and obstacle steering |
| `allocate_actor_model_node_and_initialize_descriptor_selected_resources_candidate` | `game` 006881C0 | 115 | [placement_6.c](../../src/game/enemies/placement/placement_6.c) | Its name says: allocate actor model node and initialize descriptor selected resources |
| `func_00578FA0` | `game` 00578FA0 | 116 | [draft](../../src/game/enemies/common/common_2.c#L177) | Makes a splash or another floor effect under part of the enemy's model, by kind, when the motion passes frame |
| `approach_target_route_goal_with_distance_timeout_and_late_frame_turn_candidate` | `game` 0059BDD0 | 116 | [leechman.c](../../src/game/enemies/leechman/leechman.c) | Its name says: approach target route goal with distance timeout and late frame turn |
| `func_00605BB0` | `game` 00605BB0 | 116 | [common_update_3.c](../../src/game/enemies/common_update/common_update_3.c) | Called by route\_actor\_target\_gate\_to\_controlled\_reset\_or\_category\_idle\_candidate. Calls test\_actor\_room\_owner\_authority\_when\_session\_submode\_requires\_it\_candidate, Thing\_Notices, func\_006050D0 |
| `run_contact_source_knockback_with_nine_horizontal_steps_then_vertical_landing` | `game` 006270E0 | 117 | [scissortail_6.c](../../src/game/enemies/scissortail/scissortail_6.c) | Its name says: run contact source knockback with nine horizontal steps then vertical landing |
| `func_006897A0` | `game` 006897A0 | 117 | [draft](../../src/game/enemies/placement/placement.c#L477) | Once a frame: the enemy sets' timers (a tick every 5 seconds of play), then each thing's update |
| `func_005A2C10` | `game` 005A2C10 | 118 | [caterpillar.c](../../src/game/enemies/caterpillar/caterpillar.c) | Calls dispatch\_contact\_effect\_for\_stored\_reference\_and\_clear\_target\_class\_word\_candidate, rotate\_local\_cD8\_displacement, tick\_actor\_animation\_tracks\_candidate |
| `tick_actor_61c3e0_primary_three_source_relative_horizontal_recoil_and_fall_candidate` | `game` 005EEA50 | 118 | [licker_11.c](../../src/game/enemies/licker/licker_11.c) | Its name says: tick actor 61c3e0 primary three source relative horizontal recoil and fall |
| `func_006C1350` | `game` 006C1350 | 118 | [thanatos_7_f1.c](../../src/game/enemies/thanatos/thanatos_7_f1.c) | Calls tick\_actor\_animation\_tracks\_candidate, Thing\_IsInView, func\_006C4300 |
| `wait_for_owned_target_then_descend_to_floor_and_play_motion15` | `game` 00628060 | 121 | [scissortail.c](../../src/game/enemies/scissortail/scissortail.c) | Its name says: wait for owned target then descend to floor and play motion15 |
| `redirect_target_motion_when_surface_variant_changes_ahead_candidate` | `game` 0057EB60 | 123 | [gamma_hunter_4.c](../../src/game/enemies/gamma_hunter/gamma_hunter_4.c) | Its name says: redirect target motion when surface variant changes ahead |
| `related_actor_six_phase_motion_eight_nine_a_sequence_candidate` | `game` 0057FEC0 | 123 | [regis_licker.c](../../src/game/enemies/regis_licker/regis_licker.c) | Its name says: related actor six phase motion eight nine a sequence |
| `variant_f_motion6_exact_frame50_descent_then_idle_reentry_candidate` | `game` 005B7050 | 123 | [tentacle_tip_2.c](../../src/game/enemies/tentacle_tip/tentacle_tip_2.c) | Its name says: variant f motion6 exact frame50 descent then idle reentry |
| `func_0069B820` | `game` 0069B820 | 123 | [neptune_shark_5_f1.c](../../src/game/enemies/neptune_shark/neptune_shark_5_f1.c) | Calls dispatch\_contact\_effect\_for\_stored\_reference\_and\_clear\_target\_class\_word\_candidate, Player\_CountHit, set\_actor\_6ce\_descriptor\_after\_track\_count\_scan\_candidate |
| `func_005A22A0` | `game` 005A22A0 | 124 | [caterpillar_2_f1.c](../../src/game/enemies/caterpillar/caterpillar_2_f1.c) | Calls Nav\_NeighbourToward, tick\_actor\_animation\_tracks\_candidate, periodically\_recompute\_target\_heading\_and\_return\_limited\_turn\_step\_candidate |
| `func_00663560` | `game` 00663560 | 125 | [low_detail_zombie_f1.c](../../src/game/enemies/low_detail_zombie_f1.c) | Called by apply\_model\_style\_override\_and\_advance\_interaction\_records\_candidate |
| `apply_actor_family_root_delta_through_state_specific_scale_and_rotation_candidate` | `game` 0057DC60 | 126 | [gamma_hunter.c](../../src/game/enemies/gamma_hunter/gamma_hunter.c) | Its name says: apply actor family root delta through state specific scale and rotation |
| `query_actor_ground_and_upper_surface_then_select_collision_profile_candidate` | `game` 0057E1E0 | 126 | [gamma_hunter_4.c](../../src/game/enemies/gamma_hunter/gamma_hunter_4.c) | Its name says: query actor ground and upper surface then select collision profile |
| `variant_f_positive_x_terminal_fall_and_effect_candidate` | `game` 005B69A0 | 126 | [tentacle_tip_f1.c](../../src/game/enemies/tentacle_tip/tentacle_tip_f1.c) | Its name says: variant f positive x terminal fall and effect |
| `attach_primary5_state0_actor_to_forward_surface_and_cache_hit_pose` | `game` 0062B180 | 127 | [scissortail_5_f1.c](../../src/game/enemies/scissortail/scissortail_5_f1.c) | Its name says: attach primary5 state0 actor to forward surface and cache hit pose |
| `tick_chase_loop_and_enforce_variant_home_radius` | `game` 00668820 | 127 | [zombie_4.c](../../src/game/enemies/zombie/zombie_4.c) | Its name says: tick chase loop and enforce variant home radius |
| `func_006C4BA0` | `game` 006C4BA0 | 127 | [thanatos.c](../../src/game/enemies/thanatos/thanatos.c) | Called by func\_006BE760. Calls sample\_difficulty\_selector\_timer\_scale\_by\_actor\_parameter\_and\_global\_factor\_candidate, Thing\_GetHeldObject, ... |
| `find_nearest_route_point_index_for_neighbor_filters_candidate` | `game` 005CD380 | 128 | [zombie.c](../../src/game/enemies/zombie/zombie.c) | Its name says: find nearest route point index for neighbor filters |
| `func_005ECFA0` | `game` 005ECFA0 | 128 | [licker_9.c](../../src/game/enemies/licker/licker_9.c) | Calls probe\_four\_cardinal\_surfaces\_and\_return\_selected\_yaw\_difference\_candidate, request\_actor\_61c3e0\_motion\_with\_transition\_blend\_or\_advance\_candidate\_005F2810, activate\_actor\_animation\_track\_banks |
| `primary_one_state1_target_motion_with_countdown_and_bounded_turn_candidate` | `game` 0057A270 | 129 | [gamma_hunter.c](../../src/game/enemies/gamma_hunter/gamma_hunter.c) | Its name says: primary one state1 target motion with countdown and bounded turn |
| `func_00657AC0` | `game` 00657AC0 | 129 | [g_mutant.c](../../src/game/enemies/g_mutant/g_mutant.c) | Calls Player\_CountHit, set\_flag28\_only\_for\_scenario23, tick\_actor\_animation\_tracks\_candidate |
| `func_006C3270` | `game` 006C3270 | 129 | [thanatos_7_f1.c](../../src/game/enemies/thanatos/thanatos_7_f1.c) | Called by func\_006C0220, func\_006C2F60 |
| `func_0055F220` | `game` 0055F220 | 130 | [rusted_rods_f1.c](../../src/game/enemies/rusted_rods/rusted_rods_f1.c) | Calls Thing\_RotateVector, spawn\_surface\_effect89 |
| `func_00663350` | `game` 00663350 | 130 | [low_detail_zombie_f1.c](../../src/game/enemies/low_detail_zombie_f1.c) | Calls publish\_base\_lighting\_block |
| `initialize_actor_family_5aa160_resources_and_resume_state_candidate` | `game` 00579E80 | 131 | [common.c](../../src/game/enemies/common/common.c) | Its name says: initialize actor family 5aa160 resources and resume state |
| `func_00628560` | `game` 00628560 | 131 | [scissortail_f1.c](../../src/game/enemies/scissortail/scissortail_f1.c) | Calls select\_category\_motion\_with\_previous\_state\_blend\_and\_special\_initial\_frame\_policy, tick\_actor\_animation\_tracks\_candidate, select\_actor\_target\_response\_then\_adjust\_approach\_turn\_and\_restore\_phase |
| `func_005B7730` | `game` 005B7730 | 132 | [tentacle_tip.c](../../src/game/enemies/tentacle_tip/tentacle_tip.c) | Calls select\_variant\_f\_motion\_or\_tick\_when\_already\_selected\_candidate\_005B8390, initialize\_variant\_f\_vertical\_flight\_count\_from\_height\_candidate\_005B85F0, tick\_actor\_animation\_tracks\_candidate |
| `tick_directional_wait_and_expire_through_offset_endpoint_descriptor` | `game` 00674B20 | 132 | [zombie_11_f1.c](../../src/game/enemies/zombie/zombie_11_f1.c) | Its name says: tick directional wait and expire through offset endpoint descriptor |
| `func_00697C90` | `game` 00697C90 | 132 | [giant_bee_f1.c](../../src/game/enemies/giant_bee/giant_bee_f1.c) | Called by update\_actor\_6c\_state\_collision\_alignment\_and\_motion\_candidate. Calls Thing\_GetHeldObject, clear\_class\_zero\_actor\_d2c\_word\_candidate, ... |
| `primary_one_state4_target_approach_with_distance_and_timer_exit_candidate` | `game` 0057A6A0 | 134 | [gamma_hunter.c](../../src/game/enemies/gamma_hunter/gamma_hunter.c) | Its name says: primary one state4 target approach with distance and timer exit |
| `variant_f_seek_nearest_special_resource_then_enter_use_candidate` | `game` 005B5730 | 135 | [tentacle_tip_4.c](../../src/game/enemies/tentacle_tip/tentacle_tip_4.c) | Its name says: variant f seek nearest special resource then enter use |
| `func_006272C0` | `game` 006272C0 | 135 | [scissortail_6.c](../../src/game/enemies/scissortail/scissortail_6.c) | Calls Thing\_GetPlayerBackAngle, derive\_actor\_ballistic\_duration\_from\_global\_acceleration\_height\_and\_initial\_velocity, select\_category\_motion\_with\_previous\_state\_blend\_and\_special\_initial\_frame\_policy |
| `func_005F3350` | `game` 005F3350 | 136 | [licker_3.c](../../src/game/enemies/licker/licker_3.c) | Called by tick\_actor\_61c3e0\_two\_axis\_random\_tracking\_and\_return\_cycle\_candidate |
| `func_0059C620` | `game` 0059C620 | 138 | [leechman.c](../../src/game/enemies/leechman/leechman.c) | Calls switch\_secondary\_actor\_motion\_with\_blend\_policy\_or\_tick\_existing\_motion\_candidate, activate\_actor\_animation\_track\_banks, find\_nearest\_room\_point |
| `choose_actor_category_zero_control_from_relation_surface_probe_and_distance_candidate` | `game` 00677320 | 139 | [zombie_3.c](../../src/game/enemies/zombie/zombie_3.c) | Its name says: choose actor category zero control from relation surface probe and distance |
| `func_005B3B70` | `game` 005B3B70 | 140 | [crow.c](../../src/game/enemies/crow/crow.c) | Calls tick\_actor\_animation\_tracks\_candidate, EvFlag\_PutAsOurs, activate\_actor\_animation\_track\_banks |
| `func_00665360` | `game` 00665360 | 140 | [zombie_11_f1.c](../../src/game/enemies/zombie/zombie_11_f1.c) | Called by func\_006651B0. Calls resolve\_interaction\_pose\_through\_two\_id\_banks\_candidate, func\_006651B0 |
| `tick_actor_6f18a0_primary_three_staged_response_and_hold_candidate` | `game` 006C4000 | 141 | [thanatos_3.c](../../src/game/enemies/thanatos/thanatos_3.c) | Its name says: tick actor 6f18a0 primary three staged response and hold |
| `initialize_variant_f_motion_scale_visibility_and_state_candidate` | `game` 005B4DD0 | 143 | [tentacle_tip_f1.c](../../src/game/enemies/tentacle_tip/tentacle_tip_f1.c) | Its name says: initialize variant f motion scale visibility and state |
| `hold_motion_58_probe_status_and_step_toward_offset_goal` | `game` 00674490 | 144 | [zombie_2.c](../../src/game/enemies/zombie/zombie_2.c) | Its name says: hold motion 58 probe status and step toward offset goal |
| `tick_actor_primary_three_secondary_four_reference_relative_ballistic_recoil_candidate` | `game` 005D6770 | 145 | [dog.c](../../src/game/enemies/dog/dog.c) | Its name says: tick actor primary three secondary four reference relative ballistic recoil |
| `apply_related_actor_damage_and_choose_reaction_action_candidate` | `game` 005808B0 | 146 | [regis_licker_2.c](../../src/game/enemies/regis_licker/regis_licker_2.c) | Its name says: apply related actor damage and choose reaction action |
| `func_005B6D10` | `game` 005B6D10 | 147 | [tentacle_tip_2.c](../../src/game/enemies/tentacle_tip/tentacle_tip_2.c) | Calls select\_variant\_f\_motion\_or\_tick\_when\_already\_selected\_candidate\_005B8390, tick\_actor\_animation\_tracks\_candidate, initialize\_variant\_f\_vertical\_flight\_count\_from\_height\_candidate\_005B85F0 |
| `func_0069A3D0` | `game` 0069A3D0 | 147 | [neptune_shark_f1.c](../../src/game/enemies/neptune_shark/neptune_shark_f1.c) | Calls find\_first\_active\_player\_index\_from\_actor\_bb6\_slot\_list\_candidate, select\_actor\_6ce\_primary\_one\_variant, set\_actor\_6ce\_descriptor\_after\_track\_count\_scan\_candidate |
| `func_006C2F60` | `game` 006C2F60 | 147 | [thanatos_f1.c](../../src/game/enemies/thanatos/thanatos_f1.c) | Calls classify\_interaction\_status\_from\_room\_masks\_and\_scene\_slot\_state\_candidate, choose\_scene\_program\_from\_resource\_type\_and\_descriptor\_first\_byte\_candidate, tick\_actor\_animation\_tracks\_candidate |
| `func_0059C970` | `game` 0059C970 | 148 | [leechman_4_f1.c](../../src/game/enemies/leechman/leechman_4_f1.c) | Calls probe\_forward\_interaction\_for\_numeric\_scenario\_28\_room\_32\_and\_resource\_one, switch\_secondary\_actor\_motion\_with\_blend\_policy\_or\_tick\_existing\_motion\_candidate, ... |
| `func_0068EBF0` | `game` 0068EBF0 | 148 | [queen_leech_f1.c](../../src/game/enemies/queen_leech/queen_leech_f1.c) | Called by func\_0068C2A0 |
| `choose_related_actor_pitch_blend_from_node_direction_candidate` | `game` 00580BE0 | 153 | [regis_licker_2.c](../../src/game/enemies/regis_licker/regis_licker_2.c) | Its name says: choose related actor pitch blend from node direction |
| `adjust_actor_61c3e0_pitch_from_forward_surface_height_candidate` | `game` 005F23E0 | 153 | [licker.c](../../src/game/enemies/licker/licker.c) | Its name says: adjust actor 61c3e0 pitch from forward surface height |
| `run_normal_directed_reaction_launch_then_convert_to_vertical_landing_motion23` | `game` 00626E70 | 153 | [scissortail_6.c](../../src/game/enemies/scissortail/scissortail_6.c) | Its name says: run normal directed reaction launch then convert to vertical landing motion23 |
| `func_0059B5A0` | `game` 0059B5A0 | 154 | [leechman_f1.c](../../src/game/enemies/leechman/leechman_f1.c) | Calls refresh\_related\_target\_and\_resource\_choice\_then\_return\_either\_success\_candidate, Char\_IsOutOfGame, save\_actor\_primary\_state\_replace\_it\_and\_initialize\_new\_state\_timer |
| `primary_two_state4_five_phase_related_contact_sequence_candidate` | `game` 0057B950 | 155 | [gamma_hunter_5_f1.c](../../src/game/enemies/gamma_hunter/gamma_hunter_5_f1.c) | Its name says: primary two state4 five phase related contact sequence |
| `primary_two_state6_alternate_five_phase_contact_sequence_candidate` | `game` 0057BCE0 | 155 | [gamma_hunter_5_f1.c](../../src/game/enemies/gamma_hunter/gamma_hunter_5_f1.c) | Its name says: primary two state6 alternate five phase contact sequence |
| `func_0062AE20` | `game` 0062AE20 | 155 | [scissortail_4.c](../../src/game/enemies/scissortail/scissortail_4.c) | Called by update\_aligned\_actor. Calls Coll\_GetFloorHeight |
| `func_0057ADB0` | `game` 0057ADB0 | 156 | [gamma_hunter_4.c](../../src/game/enemies/gamma_hunter/gamma_hunter_4.c) | Calls select\_actor\_family\_motion\_descriptor\_with\_transition\_specific\_blend\_candidate, activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate |
| `choose_actor_approach_or_attack_state_from_target_distance_bearing_and_alignment_mode` | `game` 00628B50 | 156 | [scissortail_4.c](../../src/game/enemies/scissortail/scissortail_4.c) | Its name says: choose actor approach or attack state from target distance bearing and alignment mode |
| `probe_four_cardinal_surfaces_and_return_selected_yaw_difference_candidate` | `game` 005F2050 | 157 | [draft](../../src/game/enemies/licker/licker_13_f1.c#L34) | Looks for a wall in front of, behind and on both sides of the licker |
| `func_0062ABA0` | `game` 0062ABA0 | 157 | [scissortail_4.c](../../src/game/enemies/scissortail/scissortail_4.c) | Called by initialize\_actor\_655560\_variant\_resources\_bounds\_support\_and\_entry\_state\_candidate, initialize\_surface\_alignment\_from\_cardinal\_probe\_then\_run\_timed\_motion8\_and\_reselect\_target. Calls ... |
| `query_nearest_of_four_axis_surface_traces_and_heading_delta_candidate` | `game` 006A0A40 | 157 | [surface.c](../../src/game/enemies/giant_spider/surface.c) | Its name says: query nearest of four axis surface traces and heading delta |
| `func_0059E5E0` | `game` 0059E5E0 | 159 | [leechman.c](../../src/game/enemies/leechman/leechman.c) | Calls copy\_room\_position\_candidate\_when\_signed\_index\_in\_range\_candidate, conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate, ... |
| `play_actor_6c_surface_transition_then_restore_saved_secondary_and_motion_candidate` | `game` 00694350 | 159 | [giant_bee.c](../../src/game/enemies/giant_bee/giant_bee.c) | As in the other game: Action 1, step 7 |
| `func_005B3360` | `game` 005B3360 | 160 | [crow.c](../../src/game/enemies/crow/crow.c) | Calls activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate, SetVector |
| `func_006C4EE0` | `game` 006C4EE0 | 161 | [thanatos_5_f1.c](../../src/game/enemies/thanatos/thanatos_5_f1.c) | Called by func\_006BF7D0, func\_006C0A30, func\_006C15C0. Calls test\_actor\_room\_owner\_authority\_when\_session\_submode\_requires\_it\_candidate, flGetHierarchySI, Nav\_GetNodePos |
| `func_005B42A0` | `game` 005B42A0 | 162 | [crow.c](../../src/game/enemies/crow/crow.c) | Called by tick\_variant\_e\_actor\_and\_dispatch\_primary\_action\_candidate. Calls Thing\_GetHeldObject, flip\_cached\_target\_bearing\_half\_turn\_and\_return\_signed16\_candidate, ... |
| `tick_actor_primary_five_secondary_three_scaled_spawn_fall_and_resume_candidate` | `game` 005D7640 | 162 | [dog_4.c](../../src/game/enemies/dog/dog_4.c) | Its name says: tick actor primary five secondary three scaled spawn fall and resume |
| `tick_actor_60f710_primary_three_secondary_seven_ballistic_terminal_recoil_candidate` | `game` 005E10E0 | 162 | [alpha_hunter.c](../../src/game/enemies/alpha_hunter/alpha_hunter.c) | Its name says: tick actor 60f710 primary three secondary seven ballistic terminal recoil |
| `func_006967D0` | `game` 006967D0 | 163 | [giant_bee_f1.c](../../src/game/enemies/giant_bee/giant_bee_f1.c) | Calls select\_actor\_6c\_motion\_with\_state\_dependent\_blend\_or\_advance\_existing\_candidate, activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate |
| `func_005B6590` | `game` 005B6590 | 164 | [tentacle_tip_2.c](../../src/game/enemies/tentacle_tip/tentacle_tip_2.c) | Calls Thing\_GetPlayerBackAngle, select\_variant\_f\_motion\_or\_tick\_when\_already\_selected\_candidate\_005B8390, initialize\_variant\_f\_vertical\_flight\_count\_from\_height\_candidate\_005B85F0 |
| `choose_actor_6055e0_target_action_from_cached_metrics_predicates_and_rng_candidate` | `game` 005D7DD0 | 164 | [dog.c](../../src/game/enemies/dog/dog.c) | Its name says: choose actor 6055e0 target action from cached metrics predicates and rng |
| `select_variant_f_unoccupied_related_node_attachment_candidate` | `game` 005B86A0 | 166 | [tentacle_tip_3.c](../../src/game/enemies/tentacle_tip/tentacle_tip_3.c) | Its name says: select variant f unoccupied related node attachment |
| `tick_actor_60f710_primary_three_secondary_three_ballistic_recoil_candidate` | `game` 005E0B50 | 166 | [alpha_hunter_f1.c](../../src/game/enemies/alpha_hunter/alpha_hunter_f1.c) | Its name says: tick actor 60f710 primary three secondary three ballistic recoil |
| `func_005A2490` | `game` 005A2490 | 167 | [caterpillar_2_f1.c](../../src/game/enemies/caterpillar/caterpillar_2_f1.c) | Calls Nav\_NeighbourToward, tick\_actor\_animation\_tracks\_candidate, periodically\_recompute\_target\_heading\_and\_return\_limited\_turn\_step\_candidate |
| `func_0069F700` | `game` 0069F700 | 167 | [giant_spider.c](../../src/game/enemies/giant_spider/giant_spider.c) | Called by update\_actor\_6cf0c0\_alignment\_contacts\_state\_and\_root\_motion\_candidate. Calls Thing\_GetHeldObject, Thing\_GetPlayerAngle, clear\_class\_zero\_actor\_d2c\_word\_candidate |
| `func_005CC280` | `game` 005CC280 | 168 | [moth_f1.c](../../src/game/enemies/giant_moth/moth_f1.c) | Called by Moth\_Update. Calls Thing\_GetHeldObject, return\_cached\_target\_bearing\_relative\_to\_source\_yaw\_minus4000\_candidate, clear\_class\_zero\_actor\_d2c\_word\_candidate |
| `func_00656090` | `game` 00656090 | 168 | [g_mutant.c](../../src/game/enemies/g_mutant/g_mutant.c) | Calls find\_first\_active\_player\_index\_from\_actor\_bb6\_slot\_list\_candidate, select\_actor\_state\_one\_pattern\_with\_health\_weighted\_rejection |
| `initialize_related_actor_model_collision_style_and_saved_health_state_candidate` | `game` 0057F130 | 169 | [draft](../../src/game/enemies/regis_licker/regis_licker_5_f1.c#L79) | Sets the Regis Licker up: its matrix, shadow and draw flags, then its first action: lying dead, waiting as long as its set says, or standing |
| `func_005D8920` | `game` 005D8920 | 170 | [dog.c](../../src/game/enemies/dog/dog.c) | Called by tick\_enemy\_with\_animated\_move. Calls Thing\_GetHeldObject, clear\_class\_zero\_actor\_d2c\_word\_candidate, apply\_actor\_damage\_and\_classify\_authorized\_death\_or\_accumulated\_response\_candidate |
| `func_005B8940` | `game` 005B8940 | 172 | [tentacle_tip_3.c](../../src/game/enemies/tentacle_tip/tentacle_tip_3.c) | Called by variant\_f\_six\_phase\_related\_node\_attachment\_and\_release\_candidate. Calls Thing\_GetPlayerBackAngle |
| `func_00695390` | `game` 00695390 | 172 | [giant_bee.c](../../src/game/enemies/giant_bee/giant_bee.c) | Calls select\_actor\_6c\_motion\_with\_state\_dependent\_blend\_or\_advance\_existing\_candidate, activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate |
| `func_0069B420` | `game` 0069B420 | 172 | [neptune_shark_f1.c](../../src/game/enemies/neptune_shark/neptune_shark_f1.c) | Calls reset\_actor\_6ce\_route\_shape, Thing\_IsInView, set\_actor\_6ce\_descriptor\_after\_track\_count\_scan\_candidate |
| `func_006BBC80` | `game` 006BBC80 | 172 | [severed_arms_f1.c](../../src/game/enemies/severed_arms/severed_arms_f1.c) | Called by tick\_actor\_6edec0\_snapshot\_response\_primary\_dispatch\_and\_joint\_slots\_candidate. Calls Thing\_GetHeldObject, clear\_class\_zero\_actor\_d2c\_word\_candidate, ... |
| `func_006C34C0` | `game` 006C34C0 | 172 | [thanatos_f1.c](../../src/game/enemies/thanatos/thanatos_f1.c) | Calls PlayerFlag\_Put, dispatch\_interaction\_update\_mode\_zero\_through\_five\_adapter\_candidate, classify\_interaction\_status\_from\_room\_masks\_and\_scene\_slot\_state\_candidate |
| `func_005E3C10` | `game` 005E3C10 | 173 | [alpha_hunter_2.c](../../src/game/enemies/alpha_hunter/alpha_hunter_2.c) | Called by func\_005E3AF0 |
| `follow_resolved_record_destination_with_periodic_dynamic_probe_and_route_refresh` | `game` 0066A080 | 173 | [zombie_15_f1.c](../../src/game/enemies/zombie/zombie_15_f1.c) | Its name says: follow resolved record destination with periodic dynamic probe and route refresh |
| `tick_actor_61c3e0_two_axis_random_tracking_and_return_cycle_candidate` | `game` 005F3090 | 174 | [licker_3.c](../../src/game/enemies/licker/licker_3.c) | Its name says: tick actor 61c3e0 two axis random tracking and return cycle |
| `run_alignment_transition_motion_then_restore_secondary_and_toggle_alignment_mode_when_selected` | `game` 00625790 | 174 | [scissortail.c](../../src/game/enemies/scissortail/scissortail.c) | Its name says: run alignment transition motion then restore secondary and toggle alignment mode when selected |
| `initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate` | `game` 006979D0 | 174 | [draft](../../src/game/enemies/giant_bee/giant_bee_2.c#L61) | Sets the wait (unkE) and the heading to keep (unkC) that a step of action 1 starts with |
| `tick_actor_primary_two_secondary_two_linked_contact_damage_and_release_candidate` | `game` 005D61B0 | 175 | [dog.c](../../src/game/enemies/dog/dog.c) | Its name says: tick actor primary two secondary two linked contact damage and release |
| `func_00664EF0` | `game` 00664EF0 | 175 | [zombie_f1.c](../../src/game/enemies/zombie/zombie_f1.c) | Calls func\_006651B0 |
| `func_005DF5A0` | `game` 005DF5A0 | 176 | [alpha_hunter_f1.c](../../src/game/enemies/alpha_hunter/alpha_hunter_f1.c) | Calls switch\_actor\_60f710\_motion\_with\_primary\_scaled\_blend\_or\_tick\_candidate\_005E3ED0, tick\_actor\_animation\_tracks\_candidate, Coll\_GetFloorHeight |
| `steer_actor_61c3e0_away_from_surface_boundaries_or_segments_candidate` | `game` 005F1D90 | 176 | [licker_f1.c](../../src/game/enemies/licker/licker_f1.c) | Its name says: steer actor 61c3e0 away from surface boundaries or segments |
| `animate_random_start_flag_wait` | `game` 00672060 | 179 | [draft](../../src/game/enemies/zombie/zombie.c#L832) | An enemy waiting for event flag 0xBB1 (in its own time, 0xBB2 tenths of a second): it idles (motion 0x58 from a random frame) until the flag is set, then starts motion 0x25 or 0x10 (or, in step 2, ... |
| `func_005D49A0` | `game` 005D49A0 | 180 | [dog_2.c](../../src/game/enemies/dog/dog_2.c) | Calls switch\_actor\_motion\_with\_state\_dependent\_blend\_or\_tick\_existing\_candidate, activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate |
| `func_005DC750` | `game` 005DC750 | 180 | [type_30.c](../../src/game/enemies/type_30/type_30.c) | Calls Thing\_GetPlayerBackAngle, initialize\_variant\_f\_vertical\_flight\_count\_from\_height\_candidate\_005DDCD0, switch\_actor\_60bd20\_motion\_with\_zero\_offset\_and\_state\_blend\_candidate |
| `pursue_selected_type3200_resource_through_route_goal_until_close_or_timeout_candidate` | `game` 0059C0D0 | 181 | [leechman.c](../../src/game/enemies/leechman/leechman.c) | Its name says: pursue selected type3200 resource through route goal until close or timeout |
| `variant_f_motion5_6_contact_launch_and_landing_flags_candidate` | `game` 005B5CE0 | 181 | [tentacle_tip.c](../../src/game/enemies/tentacle_tip/tentacle_tip.c) | Its name says: variant f motion5 6 contact launch and landing flags |
| `select_actor_61c3e0_close_target_action_by_surface_and_vertical_gap_candidate` | `game` 005EFDD0 | 181 | [licker_3.c](../../src/game/enemies/licker/licker_3.c) | Its name says: select actor 61c3e0 close target action by surface and vertical gap |
| `func_005D9E80` | `game` 005D9E80 | 183 | [dog_3.c](../../src/game/enemies/dog/dog_3.c) | Called by select\_target\_or\_fixed\_upper\_body\_turn\_and\_interpolation\_count\_candidate |
| `func_00663760` | `game` 00663760 | 184 | [low_detail_zombie_f1.c](../../src/game/enemies/low_detail_zombie_f1.c) | Calls generate\_random\_radius\_heading\_offset\_with\_uninitialized\_local\_y, tick\_six\_node\_curve\_phases\_and\_random\_heading\_wander, func\_006632D0 |
| `related_actor_three_phase_motion_and_node_scale_sequence_candidate` | `game` 0057FBD0 | 187 | [regis_licker.c](../../src/game/enemies/regis_licker/regis_licker.c) | Its name says: related actor three phase motion and node scale sequence |
| `func_005A1D10` | `game` 005A1D10 | 187 | [caterpillar_f1.c](../../src/game/enemies/caterpillar/caterpillar_f1.c) | Calls find\_first\_active\_player\_index\_from\_actor\_bb6\_slot\_list\_candidate, Coll\_GetFloorHeight, func\_005A32B0 |
| `func_0059CBC0` | `game` 0059CBC0 | 188 | [leechman_4_f1.c](../../src/game/enemies/leechman/leechman_4_f1.c) | Calls switch\_secondary\_actor\_motion\_with\_blend\_policy\_or\_tick\_existing\_motion\_candidate, attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet, Thing\_GetPlayerBackAngle |
| `Char_FindAimTarget` | `game` 0062D3B0 | 188 | [draft](../../src/game/enemies/scissortail/scissortail_10_f1.c#L17) | per character: how far off its heading an enemy can be Aims at the nearest enemy o can see within range, ahead of it and at about its height, and returns it (0: none) |
| `func_00604220` | `game` 00604220 | 190 | [targeting.c](../../src/game/enemies/targeting/targeting.c) | Called by Thing\_PickTarget. Calls Thing\_MeasurePlayerDistance, func\_00604690 |
| `variant_f_resource_facing_motion5_6_exact_frame_reentry_candidate` | `game` 005B7370 | 191 | [tentacle_tip_f1.c](../../src/game/enemies/tentacle_tip/tentacle_tip_f1.c) | Its name says: variant f resource facing motion5 6 exact frame reentry |
| `tick_surface_leap` | `game` 005EE5B0 | 191 | [draft](../../src/game/enemies/licker/licker_f1.c#L329) | Action 3, step 3 |
| `tick_actor_incline_wait_from_record_kind_and_reenter_initial_authority_bank_candidate` | `game` 00676380 | 191 | [zombie_17_f1.c](../../src/game/enemies/zombie/zombie_17_f1.c) | Its name says: tick actor incline wait from record kind and reenter initial authority bank |
| `func_0059D3A0` | `game` 0059D3A0 | 192 | [leechman_4_f1.c](../../src/game/enemies/leechman/leechman_4_f1.c) | Calls switch\_secondary\_actor\_motion\_with\_blend\_policy\_or\_tick\_existing\_motion\_candidate, tick\_actor\_animation\_tracks\_candidate, test\_actor\_and\_related\_flag176\_bit\_zero\_candidate |
| `func_0059D6A0` | `game` 0059D6A0 | 192 | [leechman_4_f1.c](../../src/game/enemies/leechman/leechman_4_f1.c) | Calls switch\_secondary\_actor\_motion\_with\_blend\_policy\_or\_tick\_existing\_motion\_candidate, tick\_actor\_animation\_tracks\_candidate, test\_actor\_and\_related\_flag176\_bit\_zero\_candidate |
| `func_005D9380` | `game` 005D9380 | 192 | [dog_f1.c](../../src/game/enemies/dog/dog_f1.c) | Called by tick\_enemy\_with\_animated\_move. Calls Coll\_GetFloorHeight |
| `func_0062A8A0` | `game` 0062A8A0 | 192 | [scissortail_4.c](../../src/game/enemies/scissortail/scissortail_4.c) | Called by run\_heading\_selected\_route\_motion8\_with\_timer\_target\_and\_obstacle\_steering, chase\_target\_using\_motion8\_route\_goal, chase\_target\_using\_motion9\_route\_goal. Calls ... |
| `delay_hidden_interaction_restore_then_replay_directional_walk_until_duration_expiry` | `game` 00671430 | 192 | [zombie_15_f1.c](../../src/game/enemies/zombie/zombie_15_f1.c) | Its name says: delay hidden interaction restore then replay directional walk until duration expiry |
| `func_005CA8B0` | `game` 005CA8B0 | 195 | [moth_f1.c](../../src/game/enemies/giant_moth/moth_f1.c) | Calls Moth\_SetMotion, activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate |
| `Moth_StayOutsideWalls` | `game` 005CCA50 | 195 | [draft](../../src/game/enemies/giant_moth/moth_f1.c#L876) | In scenario 0x23, room 0x18, pushes the moth back out when its step crossed one of three fixed walls |
| `func_006959B0` | `game` 006959B0 | 195 | [giant_bee_4_f1.c](../../src/game/enemies/giant_bee/giant_bee_4_f1.c) | Calls select\_actor\_6c\_motion\_with\_state\_dependent\_blend\_or\_advance\_existing\_candidate, activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate |
| `func_005D6C20` | `game` 005D6C20 | 196 | [dog_2.c](../../src/game/enemies/dog/dog_2.c) | Calls switch\_actor\_motion\_with\_state\_dependent\_blend\_or\_tick\_existing\_candidate, refresh\_actor\_control\_and\_snapshot\_current\_substate\_candidate, ... |
| `retain_top_four_target_scores_and_emit_compact_rank_words_candidate` | `game` 0060EB40 | 196 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: retain top four target scores and emit compact rank words |
| `actor_variant_e_related_b0_repeated_contact_motion_candidate` | `game` 005B2BD0 | 197 | [crow_2.c](../../src/game/enemies/crow/crow_2.c) | Its name says: actor variant e related b0 repeated contact motion |
| `func_006564A0` | `game` 006564A0 | 197 | [g_mutant.c](../../src/game/enemies/g_mutant/g_mutant.c) | Called by func\_00656A00. Calls Nav\_NeighbourToward, tick\_actor\_animation\_tracks\_candidate, periodically\_recompute\_target\_heading\_and\_return\_limited\_turn\_step\_candidate |
| `func_00694850` | `game` 00694850 | 197 | [giant_bee.c](../../src/game/enemies/giant_bee/giant_bee.c) | Calls select\_actor\_6c\_motion\_with\_state\_dependent\_blend\_or\_advance\_existing\_candidate, activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate |
| `choose_actor_category_one_control_from_d60_mode_and_target_regions_candidate` | `game` 00677550 | 202 | [zombie_3.c](../../src/game/enemies/zombie/zombie_3.c) | Its name says: choose actor category one control from d60 mode and target regions |
| `func_0069A8C0` | `game` 0069A8C0 | 202 | [neptune_shark_3_f1.c](../../src/game/enemies/neptune_shark/neptune_shark_3_f1.c) | Calls tick\_actor\_animation\_tracks\_candidate, Nav\_NeighbourToward, set\_actor\_6ce\_descriptor\_after\_track\_count\_scan\_candidate |
| `func_005E02B0` | `game` 005E02B0 | 204 | [alpha_hunter_f1.c](../../src/game/enemies/alpha_hunter/alpha_hunter_f1.c) | Calls switch\_actor\_60f710\_motion\_with\_primary\_scaled\_blend\_or\_tick\_candidate\_005E3ED0, tick\_actor\_animation\_tracks\_candidate, Thing\_TurnBy |
| `func_0059F390` | `game` 0059F390 | 206 | [leechman_4_f1.c](../../src/game/enemies/leechman/leechman_4_f1.c) | Called by update\_secondary\_actor. Calls Thing\_GetHeldObject, Thing\_GetPlayerAngle, clear\_class\_zero\_actor\_d2c\_word\_candidate |
| `func_0057D920` | `game` 0057D920 | 208 | [gamma_hunter.c](../../src/game/enemies/gamma_hunter/gamma_hunter.c) | Called by tick\_actor\_family\_5aa160\_state\_animation\_and\_contact\_pipeline\_candidate. Calls Thing\_GetHeldObject, Thing\_GetPlayerAngle, clear\_class\_zero\_actor\_d2c\_word\_candidate |
| `func_00629C30` | `game` 00629C30 | 208 | [scissortail_4.c](../../src/game/enemies/scissortail/scissortail_4.c) | Called by update\_aligned\_actor. Calls shorten\_segment\_endpoint\_across\_grid\_lists\_and\_global\_list\_copy\_contact\_type\_candidate, probe\_sideways\_and\_turn, func\_00629B30 |
| `func_006A0D90` | `game` 006A0D90 | 208 | [giant_spider_f1.c](../../src/game/enemies/giant_spider/giant_spider_f1.c) | Called by update\_actor\_6cf0c0\_alignment\_contacts\_state\_and\_root\_motion\_candidate. Calls Coll\_GetFloorHeight |
| `primary_two_state2_two_trace_alignment_and_timed_recovery_candidate` | `game` 0057B4E0 | 211 | [gamma_hunter.c](../../src/game/enemies/gamma_hunter/gamma_hunter.c) | Its name says: primary two state2 two trace alignment and timed recovery |
| `func_00605140` | `game` 00605140 | 211 | [targeting.c](../../src/game/enemies/targeting/targeting.c) | Called by func\_00604D40. Calls func\_00605490 |
| `func_00657550` | `game` 00657550 | 211 | [g_mutant_5_f1.c](../../src/game/enemies/g_mutant/g_mutant_5_f1.c) | Calls sample\_difficulty\_selector\_timer\_scale\_by\_actor\_parameter\_and\_global\_factor\_candidate, Thing\_GetHeldObject, tick\_actor\_animation\_tracks\_candidate |
| `func_005E1FD0` | `game` 005E1FD0 | 212 | [alpha_hunter_f1.c](../../src/game/enemies/alpha_hunter/alpha_hunter_f1.c) | Calls conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate, request\_actor\_motion\_without\_blend\_or\_advance\_when\_already\_current\_candidate\_005E3FB0, tick\_actor\_animation\_tracks\_candidate |
| `func_006295B0` | `game` 006295B0 | 217 | [scissortail_2.c](../../src/game/enemies/scissortail/scissortail_2.c) | Called by update\_aligned\_actor. Calls Thing\_GetHeldObject, clear\_class\_zero\_actor\_d2c\_word\_candidate, apply\_actor\_damage\_and\_classify\_authorized\_death\_or\_accumulated\_response\_candidate |
| `func_006C27B0` | `game` 006C27B0 | 217 | [thanatos_6_f1.c](../../src/game/enemies/thanatos/thanatos_6_f1.c) | Calls tick\_actor\_animation\_tracks\_candidate, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, spawn\_effect\_by\_id\_palette\_with\_optional\_vector\_and\_counter\_candidate |
| `func_005A2DF0` | `game` 005A2DF0 | 218 | [caterpillar.c](../../src/game/enemies/caterpillar/caterpillar.c) | Calls dispatch\_contact\_effect\_for\_stored\_reference\_and\_clear\_target\_class\_word\_candidate, Player\_CountHit, activate\_actor\_animation\_track\_banks |
| `func_005ED270` | `game` 005ED270 | 221 | [licker.c](../../src/game/enemies/licker/licker.c) | Calls request\_actor\_61c3e0\_motion\_with\_transition\_blend\_or\_advance\_candidate\_005F2810, activate\_actor\_animation\_track\_banks, Nav\_NextPoint |
| `sample_two_actor_joint_surface_heights_and_approach_incline_angles_candidate` | `game` 00679960 | 221 | [zombie.c](../../src/game/enemies/zombie/zombie.c) | Its name says: sample two actor joint surface heights and approach incline angles |
| `func_005ECC20` | `game` 005ECC20 | 223 | [licker_9.c](../../src/game/enemies/licker/licker_9.c) | Calls request\_actor\_61c3e0\_motion\_with\_transition\_blend\_or\_advance\_candidate\_005F2810, tick\_actor\_animation\_tracks\_candidate, restore\_motion\_after\_surface\_transition |
| `func_00626050` | `game` 00626050 | 223 | [scissortail_2.c](../../src/game/enemies/scissortail/scissortail_2.c) | Calls select\_category\_motion\_with\_previous\_state\_blend\_and\_special\_initial\_frame\_policy, activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate |
| `select_actor_surface_variant_transition_from_target_geometry_candidate` | `game` 0057E3E0 | 224 | [gamma_hunter_4.c](../../src/game/enemies/gamma_hunter/gamma_hunter_4.c) | Its name says: select actor surface variant transition from target geometry |
| `tick_six_node_curve_phases_and_random_heading_wander` | `game` 00663A40 | 224 | [low_detail_zombie_f1.c](../../src/game/enemies/low_detail_zombie_f1.c) | Its name says: tick six node curve phases and random heading wander |
| `prepare_actor_61c3e0_goal_distance_scale_and_pitch_blended_action_candidate` | `game` 005F28F0 | 225 | [licker_3.c](../../src/game/enemies/licker/licker_3.c) | Its name says: prepare actor 61c3e0 goal distance scale and pitch blended action |
| `probe_oriented_lateral_segment_and_admit_turn_on_height_or_missing_contact_candidate` | `game` 0062B4F0 | 225 | [scissortail_f1.c](../../src/game/enemies/scissortail/scissortail_f1.c) | Its name says: probe oriented lateral segment and admit turn on height or missing contact |
| `func_0069B050` | `game` 0069B050 | 226 | [neptune_shark_f1.c](../../src/game/enemies/neptune_shark/neptune_shark_f1.c) | Calls set\_actor\_6ce\_descriptor\_after\_track\_count\_scan\_candidate, tick\_actor\_animation\_tracks\_candidate, rotate\_xyz\_by\_three\_packed\_signed16\_angles\_candidate |
| `func_00604D40` | `game` 00604D40 | 228 | [targeting_3.c](../../src/game/enemies/targeting/targeting_3.c) | Called by func\_00604870. Calls Thing\_MeasurePlayerDistance, read\_cached\_target\_auxiliary\_byte\_unless\_actor\_flag10\_candidate, test\_actor\_category\_two\_substate\_forty\_one\_candidate |
| `func_005F0B50` | `game` 005F0B50 | 229 | [licker.c](../../src/game/enemies/licker/licker.c) | Called by dispatch\_actor\_61c3e0\_root\_with\_surface\_modes\_and\_collision\_admission\_candidate. Calls Thing\_GetHeldObject, clear\_class\_zero\_actor\_d2c\_word\_candidate, ... |
| `func_0057AA10` | `game` 0057AA10 | 230 | [gamma_hunter_4.c](../../src/game/enemies/gamma_hunter/gamma_hunter_4.c) | Calls select\_actor\_family\_motion\_descriptor\_with\_transition\_specific\_blend\_candidate, tick\_actor\_animation\_tracks\_candidate, activate\_actor\_animation\_track\_banks |
| `func_006C2410` | `game` 006C2410 | 230 | [thanatos_6_f1.c](../../src/game/enemies/thanatos/thanatos_6_f1.c) | Calls tick\_actor\_animation\_tracks\_candidate, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, spawn\_effect\_by\_id\_palette\_with\_optional\_vector\_and\_counter\_candidate |
| `classify_actor_state_tuple_for_snapshot_policy_candidate` | `game` 0060D820 | 231 | [common_update_4.c](../../src/game/enemies/common_update/common_update_4.c) | Its name says: classify actor state tuple for snapshot policy |
| `func_0057B140` | `game` 0057B140 | 232 | [gamma_hunter.c](../../src/game/enemies/gamma_hunter/gamma_hunter.c) | Calls shorten\_segment\_endpoint\_across\_grid\_lists\_and\_global\_list\_copy\_contact\_type\_candidate, Coll\_GetFloorHeight, set\_actor\_family\_primary\_substate\_and\_reinitialize\_phase\_timer |
| `func_006BFE80` | `game` 006BFE80 | 232 | [thanatos_6_f1.c](../../src/game/enemies/thanatos/thanatos_6_f1.c) | Calls Thing\_PickTarget, Nav\_NeighbourToward, tick\_actor\_animation\_tracks\_candidate |
| `func_006571A0` | `game` 006571A0 | 233 | [g_mutant_5_f1.c](../../src/game/enemies/g_mutant/g_mutant_5_f1.c) | Calls sample\_difficulty\_selector\_timer\_scale\_by\_actor\_parameter\_and\_global\_factor\_candidate, Thing\_GetHeldObject, tick\_actor\_animation\_tracks\_candidate |
| `probe_actor_61c3e0_forward_surface_transition_and_reposition_candidate` | `game` 005F11F0 | 234 | [licker_f1.c](../../src/game/enemies/licker/licker_f1.c) | Its name says: probe actor 61c3e0 forward surface transition and reposition |
| `func_0062CF10` | `game` 0062CF10 | 236 | [scissortail_f1.c](../../src/game/enemies/scissortail/scissortail_f1.c) | Called by Char\_UpdateHeldItem. Calls request\_authority\_actor\_controller\_vibration\_pattern\_from\_selector\_or\_resource\_candidate, construct\_positioned\_dual\_pool\_transient, ... |
| `func_006C0DA0` | `game` 006C0DA0 | 236 | [thanatos_8_f1.c](../../src/game/enemies/thanatos/thanatos_8_f1.c) | Calls Thing\_IsInView, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate |
| `func_006BEE80` | `game` 006BEE80 | 238 | [thanatos_f1.c](../../src/game/enemies/thanatos/thanatos_f1.c) | Calls find\_first\_active\_player\_index\_from\_actor\_bb6\_slot\_list\_candidate, func\_006BF240, func\_006C4300 |
| `func_00659040` | `game` 00659040 | 243 | [g_mutant_2.c](../../src/game/enemies/g_mutant/g_mutant_2.c) | Called by func\_00655B10. Calls compose\_actor\_model\_node\_basis\_from\_signed16\_angle\_triple\_candidate |
| `func_005E43C0` | `game` 005E43C0 | 247 | [alpha_hunter_4.c](../../src/game/enemies/alpha_hunter/alpha_hunter_4.c) | Called by tick\_standing\_aim, tick\_approach\_by\_distance, tick\_close\_approach. Calls test\_actor\_room\_owner\_authority\_when\_session\_submode\_requires\_it\_candidate, ... |
| `variant_f_six_phase_related_node_attachment_and_release_candidate` | `game` 005B5FC0 | 250 | [tentacle_tip.c](../../src/game/enemies/tentacle_tip/tentacle_tip.c) | Its name says: variant f six phase related node attachment and release |
| `func_0057F7E0` | `game` 0057F7E0 | 251 | [regis_licker.c](../../src/game/enemies/regis_licker/regis_licker.c) | Calls select\_related\_actor\_motion\_or\_tick\_when\_already\_selected\_candidate, activate\_actor\_animation\_track\_banks, attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet |
| `func_00673DB0` | `game` 00673DB0 | 252 | [zombie_14_f1.c](../../src/game/enemies/zombie/zombie_14_f1.c) | Calls Thing\_RotateVector, Zone\_Trigger, save\_previous\_actor\_state\_enter\_requested\_state\_and\_initialize\_parameters\_candidate\_00678180 |
| `func_00694FA0` | `game` 00694FA0 | 252 | [giant_bee.c](../../src/game/enemies/giant_bee/giant_bee.c) | Calls select\_actor\_6c\_motion\_with\_state\_dependent\_blend\_or\_advance\_existing\_candidate, activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate |
| `func_006594D0` | `game` 006594D0 | 254 | [g_mutant.c](../../src/game/enemies/g_mutant/g_mutant.c) | Called by func\_00655B10. Calls Thing\_GetHeldObject, return\_cached\_target\_bearing\_relative\_to\_source\_yaw\_minus4000\_candidate, return\_geometric\_target\_bearing\_relative |
| `func_0057E760` | `game` 0057E760 | 255 | [gamma_hunter_4.c](../../src/game/enemies/gamma_hunter/gamma_hunter_4.c) | Called by primary\_three\_state2\_route\_finished\_response\_by\_health\_and\_variants\_candidate, primary\_three\_state3\_ballistic\_response\_away\_from\_bound\_entity\_candidate, ... |
| `func_005DB9E0` | `game` 005DB9E0 | 256 | [type_30.c](../../src/game/enemies/type_30/type_30.c) | Calls switch\_actor\_60bd20\_motion\_with\_zero\_offset\_and\_state\_blend\_candidate, tick\_actor\_animation\_tracks\_candidate, derive\_actor\_60bd20\_symmetric\_ballistic\_duration\_and\_vertical\_step\_candidate |
| `func_00626880` | `game` 00626880 | 256 | [scissortail_2.c](../../src/game/enemies/scissortail/scissortail_2.c) | Calls select\_category\_motion\_with\_previous\_state\_blend\_and\_special\_initial\_frame\_policy, tick\_actor\_animation\_tracks\_candidate, activate\_actor\_animation\_track\_banks |
| `evaluate_six_node_rotation_translation_curves_and_queue_each_instance` | `game` 00663DC0 | 258 | [low_detail_zombie_f1.c](../../src/game/enemies/low_detail_zombie_f1.c) | Its name says: evaluate six node rotation translation curves and queue each instance |
| `func_005D5C20` | `game` 005D5C20 | 272 | [dog_2.c](../../src/game/enemies/dog/dog_2.c) | Calls switch\_actor\_motion\_with\_state\_dependent\_blend\_or\_tick\_existing\_candidate, attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet, tick\_actor\_animation\_tracks\_candidate |
| `func_006782F0` | `game` 006782F0 | 279 | [draft](../../src/game/enemies/zombie/zombie_23_f1.c#L297) | Sets an enemy's wait before its next move from its action and step: a fixed, random or difficulty-scaled number of frames (-1 when a downed fighter should not wait at all) |
| `func_00617440` | `game` 00617440 | 285 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, classify\_actor\_state\_tuple\_for\_snapshot\_policy\_candidate |
| `update_paired_same_yaw_two_descriptor_ground3_release_candidate` | `game` 00615840 | 286 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: update paired same yaw two descriptor ground3 release |
| `initialize_actor_655560_variant_resources_bounds_support_and_entry_state_candidate` | `game` 00624070 | 287 | [scissortail_f1.c](../../src/game/enemies/scissortail/scissortail_f1.c) | Its name says: initialize actor 655560 variant resources bounds support and entry state |
| `replay_roster_interaction_class_into_motion_wait_or_three_clip_chain` | `game` 00670FB0 | 287 | [zombie_15_f1.c](../../src/game/enemies/zombie/zombie_15_f1.c) | Its name says: replay roster interaction class into motion wait or three clip chain |
| `primary_three_state3_ballistic_response_away_from_bound_entity_candidate` | `game` 0057C390 | 290 | [gamma_hunter.c](../../src/game/enemies/gamma_hunter/gamma_hunter.c) | Its name says: primary three state3 ballistic response away from bound entity |
| `tick_actor_6055e0_secondary_five_approach_obstacle_and_reversal_candidate` | `game` 005D4F00 | 290 | [dog_f1.c](../../src/game/enemies/dog/dog_f1.c) | Its name says: tick actor 6055e0 secondary five approach obstacle and reversal |
| `func_006263D0` | `game` 006263D0 | 297 | [scissortail_2.c](../../src/game/enemies/scissortail/scissortail_2.c) | Calls select\_category\_motion\_with\_previous\_state\_blend\_and\_special\_initial\_frame\_policy, activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate |
| `func_00604870` | `game` 00604870 | 305 | [targeting_3.c](../../src/game/enemies/targeting/targeting_3.c) | Called by func\_00604750. Calls Char\_IsOutOfGame, Thing\_MeasurePlayerDistance, decay\_group\_slot\_score\_by\_divisor\_selected\_step\_candidate |
| `choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate` | `game` 005D8060 | 315 | [dog.c](../../src/game/enemies/dog/dog.c) | Its name says: choose actor 6055e0 next action with policy cached target and turn interposition |
| `func_00612210` | `game` 00612210 | 317 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_006C15C0` | `game` 006C15C0 | 320 | [thanatos_5_f1.c](../../src/game/enemies/thanatos/thanatos_5_f1.c) | Calls Thing\_IsInView, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, or\_primary\_animation\_track\_flags\_82 |
| `func_006BF270` | `game` 006BF270 | 328 | [thanatos_2.c](../../src/game/enemies/thanatos/thanatos_2.c) | Calls send\_once\_actor\_event\_from\_four\_scenario\_tables\_candidate, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, EvFlag\_PutAsOurs |
| `func_005C9A80` | `game` 005C9A80 | 334 | [moth_f1.c](../../src/game/enemies/giant_moth/moth_f1.c) | Calls Moth\_SetMotion, activate\_actor\_animation\_track\_banks, Coll\_GetFloorHeight |
| `func_00657EE0` | `game` 00657EE0 | 334 | [g_mutant_6_f1.c](../../src/game/enemies/g_mutant/g_mutant_6_f1.c) | Called by func\_00658420. Calls Thing\_PickTarget, gate\_related\_actor\_admission\_by\_room\_owner\_authority\_candidate, tick\_actor\_animation\_tracks\_candidate |
| `actor_variant_e_six_phase_related_node_approach_and_rebound_candidate` | `game` 005B25E0 | 341 | [crow.c](../../src/game/enemies/crow/crow.c) | Its name says: actor variant e six phase related node approach and rebound |
| `func_005B1900` | `game` 005B1900 | 345 | [crow.c](../../src/game/enemies/crow/crow.c) | Calls activate\_actor\_animation\_track\_banks, flGetHierarchySI, Nav\_NeighbourToward |
| `func_005E2340` | `game` 005E2340 | 346 | [alpha_hunter.c](../../src/game/enemies/alpha_hunter/alpha_hunter.c) | Calls dispatch\_interaction\_update\_mode\_zero\_through\_five\_adapter\_candidate, request\_actor\_motion\_without\_blend\_or\_advance\_when\_already\_current\_candidate\_005E3FB0, activate\_actor\_animation\_track\_banks |
| `func_005B0F00` | `game` 005B0F00 | 347 | [crow.c](../../src/game/enemies/crow/crow.c) | Calls tick\_actor\_animation\_tracks\_candidate, Thing\_PickTarget, activate\_actor\_animation\_track\_banks |
| `func_00612EF0` | `game` 00612EF0 | 354 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, classify\_actor\_state\_tuple\_for\_snapshot\_policy\_candidate |
| `select_target_or_fixed_upper_body_turn_and_interpolation_count_candidate` | `game` 005D98E0 | 358 | [dog_3.c](../../src/game/enemies/dog/dog_3.c) | Its name says: select target or fixed upper body turn and interpolation count |
| `func_005B2020` | `game` 005B2020 | 366 | [crow.c](../../src/game/enemies/crow/crow.c) | Calls activate\_actor\_animation\_track\_banks, S16\_ClampAbs, tick\_actor\_animation\_tracks\_candidate |
| `construct_actor_contact_visual_effect_transform_and_select_emitter_candidate` | `game` 006039D0 | 368 | [targeting.c](../../src/game/enemies/targeting/targeting.c) | Its name says: construct actor contact visual effect transform and select emitter |
| `load_scenario_emd_records_and_expand_selected_spawn_group_candidate` | `game` 00688640 | 369 | [draft](../../src/game/enemies/placement/placement_3.c#L126) | Loads the scenario's enemy list (e%03d.emd, or sgl\_e%03d.emd offline) and copies the enemies of this difficulty and of this game's variant (0 to 3) into D\_0071A030, noting where each room's enemies ... |
| `update_paired_response_wait62_active63_and_release4_sequence_candidate` | `game` 00610AC0 | 377 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: update paired response wait62 active63 and release4 sequence |
| `func_006C0220` | `game` 006C0220 | 391 | [thanatos_6_f1.c](../../src/game/enemies/thanatos/thanatos_6_f1.c) | Calls Coll\_IsBlockedOnGrid0, Nav\_NextPoint, Thing\_IsInView |
| `func_00613480` | `game` 00613480 | 404 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_006180F0` | `game` 006180F0 | 407 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_00611B80` | `game` 00611B80 | 417 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `update_paired_opposite_yaw_one62_stage_then63_terminal_candidate` | `game` 006149F0 | 418 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: update paired opposite yaw one62 stage then63 terminal |
| `tick_actor_60f710_primary_seven_endpoint_or_point_selected_interaction_candidate` | `game` 005E29E0 | 425 | [alpha_hunter_4.c](../../src/game/enemies/alpha_hunter/alpha_hunter_4.c) | Its name says: tick actor 60f710 primary seven endpoint or point selected interaction |
| `update_paired_directional_offset_interpolation_yaw_and_health_events_candidate` | `game` 00618F60 | 433 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: update paired directional offset interpolation yaw and health events |
| `func_006C1AC0` | `game` 006C1AC0 | 456 | [thanatos_5_f1.c](../../src/game/enemies/thanatos/thanatos_5_f1.c) | Calls Thing\_IsInView, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, or\_primary\_animation\_track\_flags\_82 |
| `update_paired_same_yaw_two62_stages_then63_release_candidate` | `game` 006142B0 | 461 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: update paired same yaw two62 stages then63 release |
| `func_005C9FC0` | `game` 005C9FC0 | 466 | [moth_f1.c](../../src/game/enemies/giant_moth/moth_f1.c) | Calls Coll\_IsLineBlocked, Moth\_SetAction, Moth\_ProbeWall |
| `update_actor_paired_contact_response_phases_and_partner_signals_candidate` | `game` 0060F3F0 | 490 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: update actor paired contact response phases and partner signals |
| `update_paired_opposite_yaw_joint_alignment_then_recoil_and_directional_release_candidate` | `game` 00615080 | 495 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: update paired opposite yaw joint alignment then recoil and directional release |
| `func_00612710` | `game` 00612710 | 503 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `update_paired_timed_turn_wait62_response_with_three_release_branches_candidate` | `game` 00613AD0 | 504 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: update paired timed turn wait62 response with three release branches |
| `probe_actor_61c3e0_surface_basis_boundaries_and_three_segment_continuation_candidate` | `game` 005F15A0 | 506 | [licker_f1.c](../../src/game/enemies/licker/licker_f1.c) | Its name says: probe actor 61c3e0 surface basis boundaries and three segment continuation |
| `func_005CB470` | `game` 005CB470 | 514 | [moth_f1.c](../../src/game/enemies/giant_moth/moth_f1.c) | Calls Moth\_SetMotion, activate\_actor\_animation\_track\_banks, Moth\_ProbeWall |
| `update_paired_directional_health_escape_and_terminal_motion_variants_candidate` | `game` 00618750 | 515 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: update paired directional health escape and terminal motion variants |
| `func_00658830` | `game` 00658830 | 515 | [g_mutant_2.c](../../src/game/enemies/g_mutant/g_mutant_2.c) | Called by func\_00655B10 |
| `func_006178C0` | `game` 006178C0 | 523 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_00629F70` | `game` 00629F70 | 588 | [scissortail_4.c](../../src/game/enemies/scissortail/scissortail_4.c) | Called by update\_aligned\_actor. Calls probe\_sideways\_and\_turn, shorten\_segment\_endpoint\_across\_grid\_lists\_and\_global\_list\_copy\_contact\_type\_candidate, snap\_actor\_to\_support |
| `instantiate_current_room_and_admitted_remote_emd_actor_nodes_and_sound_set_candidate` | `game` 00688C40 | 617 | [draft](../../src/game/enemies/placement/placement.c#L127) | Places the room's enemies: the scenario's enemy sets (when their scene flag is on), then the ones placed whatever the scenario, of the groups' types; then loads the types' code |
| `func_006110B0` | `game` 006110B0 | 691 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_006168B0` | `game` 006168B0 | 738 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, classify\_actor\_state\_tuple\_for\_snapshot\_policy\_candidate |
| `func_00615CC0` | `game` 00615CC0 | 763 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `update_paired_actor_response_with_orientation_banks_terminal_loops_and_partner_offsets_candidate` | `game` 0060FBA0 | 967 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: update paired actor response with orientation banks terminal loops and partner offsets |
| `construct_actor_state_message_by_opcode_and_update_snapshot_candidate` | `game` 00606500 | 3,045 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: construct actor state message by opcode and update snapshot |

## Game: game flow

Starting a game, changing rooms, event flags, record points, the results.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_00540040` | `game` 00540040 | 2 | a new file | Nothing known yet |
| `release_actor_model_resource_slot_candidate` | `game` 005BB710 | 42 | [draft](../../src/game/game_flow/game_setup/game_setup_4.c#L186) | Releases the model and resource record held in an actor slot and marks the slot empty |
| `func_005BFE90` | `game` 005BFE90 | 42 | [draft](../../src/game/game_flow/game_setup/game_setup_f1.c#L69) | Called by func\_005BF950 |
| `tick_actor_6d6de0_approach_fixed_scenario_position_candidate` | `game` 006A4B50 | 70 | [draft](../../src/game/game_flow/game_flow_6_f1.c#L62) | Walks the character to a fixed position of the scenario; within 20 units it turns, starts motion 0xD and advances its scenario sequence |
| `consume_seven_cutscene_entity_streams_at_exact_frame_candidate` | `game` 005BDEA0 | 84 | [draft](../../src/game/game_flow/game_setup/game_setup.c#L824) | Each frame of a message: the sets' moves due now |
| `configure_scene_actor` | `game` 005C0720 | 102 | [draft](../../src/game/game_flow/game_setup/game_setup_f1.c#L96) | Its name says: configure scene actor |
| `func_005D1D50` | `game` 005D1D50 | 134 | [room_change.c](../../src/game/game_flow/room_change/room_change.c) | Called by func\_005D2050, func\_005D20E0 |
| `GameState_Playing` | `game` 005CDB90 | 171 | [draft](../../src/game/game_flow/room_change/room_change_2.c#L143) | State 2: playing (or the map, while unkC4) |
| `collect_roster_for_cutscene_and_begin_scene_transition_candidate` | `game` 005BC140 | 185 | [draft](../../src/game/game_flow/game_setup/game_setup.c#L1282) | The next queued message comes up: the players it's for (those near its item's owner, or all), the room, and its fade |
| `func_005C08C0` | `game` 005C08C0 | 205 | [game_setup.c](../../src/game/game_flow/game_setup/game_setup.c) | Called by func\_005BCD80 |
| `func_005D15C0` | `game` 005D15C0 | 222 | [room_change_3.c](../../src/game/game_flow/room_change/room_change_3.c) | Called by func\_005CFB00. Calls Player\_GetVirusPercent, func\_005D0370, func\_005D1B20 |
| `consume_seven_cutscene_model_object_command_streams_candidate` | `game` 005BE4C0 | 248 | [draft](../../src/game/game_flow/game_setup/game_setup.c#L869) | Each frame of a message: the things' moves due now |
| `func_005BC7D0` | `game` 005BC7D0 | 264 | [game_setup_2.c](../../src/game/game_flow/game_setup/game_setup_2.c) | Called by func\_005BCBF0, func\_005BDA70. Calls initialize\_temporary\_scene\_actor\_storage\_candidate, release\_npc\_models\_and\_reload\_range, ... |
| `reserve_and_allocate_scene_character_instances_candidate` | `game` 005C00E0 | 308 | [draft](../../src/game/game_flow/game_setup/game_setup_10_f1.c#L56) | When a message starts: reserves and sets up the characters its entries ask for (by id, or from the listed players) and tells the game which ids are taken |
| `tick_state12_target_alignment_and_three_descriptor_root_sequence_candidate` | `game` 0068F690 | 309 | [game_flow_f1.c](../../src/game/game_flow/game_flow_f1.c) | Its name says: tick state12 target alignment and three descriptor root sequence |
| `func_005BF950` | `game` 005BF950 | 336 | [game_setup_3.c](../../src/game/game_flow/game_setup/game_setup_3.c) | Called by func\_005BC430. Calls reserve\_and\_allocate\_scene\_character\_instances\_candidate, publish\_actor\_category\_model\_variant\_and\_pose\_dirty\_bytes, ensure\_actor\_model\_resource\_slot\_candidate |
| `func_005CECA0` | `game` 005CECA0 | 362 | [room_change.c](../../src/game/game_flow/room_change/room_change.c) | Called by dispatch\_scenario\_phase. Calls set\_scenario\_primary\_and\_clear\_three\_subphases\_and\_timer\_candidate, func\_005CF250 |
| `func_005CF250` | `game` 005CF250 | 442 | [room_change.c](../../src/game/game_flow/room_change/room_change.c) | Called by func\_005CECA0. Calls set\_scenario\_primary\_and\_clear\_three\_subphases\_and\_timer\_candidate, func\_005CEB60, func\_005CEBF0 |
| `func_005D04B0` | `game` 005D04B0 | 536 | [room_change_3.c](../../src/game/game_flow/room_change/room_change_3.c) | Called by func\_005CFB00. Calls func\_005D0370, func\_005D1B20, func\_005D20E0 |
| `func_005CFB00` | `game` 005CFB00 | 537 | [room_change_3.c](../../src/game/game_flow/room_change/room_change_3.c) | Called by func\_005D2390. Calls draw\_item\_list, func\_005D2170, func\_005D04B0 |
| `func_005D0D10` | `game` 005D0D10 | 553 | [room_change_3.c](../../src/game/game_flow/room_change/room_change_3.c) | Called by func\_005CFB00. Calls func\_005D0370, func\_005D1B20, func\_005D20E0 |
| `func_0034BBC0` | `submain` 0034BBC0 | 940 | [records.c](../../src/game/game_flow/records.c) | Calls get\_session\_mode\_byte, can\_show\_player, random\_number |

## Game: items

Items in the room and in the inventory.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `publish_actor_resource_contact_candidate_and_height_band_candidate` | `game` 00562E10 | 62 | [draft](../../src/game/items/room_items/room_items_f1.c#L94) | Its name says: publish actor resource contact candidate and height band |
| `consume_or_transform_resource_by_template_flags_candidate` | `game` 00584150 | 83 | [draft](../../src/game/items/inventory/inventory_f1.c#L129) | Its name says: consume or transform resource by template flags |
| `record_local_actor_resource_recipe` | `game` 005861E0 | 152 | [draft](../../src/game/items/inventory/inventory_3.c#L654) | After combining (kind, giving item arg), the file notes it unlocks for o's character (func\_0034B7D0): character 3's (kinds 15/16) and 4's (17-19), anyone's 0x19 |
| `append_eligible_owned_resources_and_regroup_auxiliary_list_candidate` | `game` 005859B0 | 153 | [inventory.c](../../src/game/items/inventory/inventory.c) | Its name says: append eligible owned resources and regroup auxiliary list |
| `sequence_selected_resource_disassociation_request_reply_and_action_two_five_candidate` | `game` 005C3610 | 187 | [item_actions.c](../../src/game/items/item_actions/item_actions.c) | Its name says: sequence selected resource disassociation request reply and action two five |
| `handle_selected_resource_self_or_near_actor_use_with_slot_cleanup_candidate` | `game` 005C2470 | 196 | [item_actions_4.c](../../src/game/items/item_actions/item_actions_4.c) | Its name says: handle selected resource self or near actor use with slot cleanup |
| `apply_resource_pair_quantity_operation_then_acquire_or_detach_owner_candidate` | `game` 005C4400 | 204 | [draft](../../src/game/items/item_actions/item_actions_5.c#L158) | Combines the room item `item` with the carried item `held`. `mode` 0 is our own character's request and 1 another player's |
| `swap_owned_resource_contents_with_peer_claims_and_authority_reporting_candidate` | `game` 005C4B00 | 248 | [item_actions_7.c](../../src/game/items/item_actions/item_actions_7.c) | Its name says: swap owned resource contents with peer claims and authority reporting |
| `handle_selected_resource_pair_immediate_recipe_or_deferred_action_and_cleanup_candidate` | `game` 005C3150 | 281 | [item_actions_4.c](../../src/game/items/item_actions/item_actions_4.c) | Its name says: handle selected resource pair immediate recipe or deferred action and cleanup |
| `tick_owned_weapon_instance_six_parts_six_wmd_channels_and_matrices_candidate` | `game` 00682230 | 281 | [draft](../../src/game/items/items_2.c#L30) | Its name says: tick owned weapon instance six parts six wmd channels and matrices |
| `test_actor_inventory_resource_predicate_by_selector_candidate` | `game` 00584E00 | 320 | [inventory_5.c](../../src/game/items/inventory/inventory_5.c) | Its name says: test actor inventory resource predicate by selector |
| `pickup_confirmation_ui_service` | `game` 005C3C70 | 329 | [item_actions.c](../../src/game/items/item_actions/item_actions.c) | Its name says: pickup confirmation ui service |
| `consume_actor_content_one_nine_eight_with_parameterized_instance_paths_candidate` | `game` 005C5560 | 329 | [item_actions.c](../../src/game/items/item_actions/item_actions.c) | Its name says: consume actor content one nine eight with parameterized instance paths |
| `consume_current_actor_resource_with_cross_room_and_parameterized_instance_paths_candidate` | `game` 005C4FB0 | 363 | [item_actions.c](../../src/game/items/item_actions/item_actions.c) | Its name says: consume current actor resource with cross room and parameterized instance paths |
| `classify_ordered_resource_pair_deferred_action_and_reorder_id_bytes_candidate` | `game` 005C2940 | 513 | [item_actions_4.c](../../src/game/items/item_actions/item_actions_4.c) | Its name says: classify ordered resource pair deferred action and reorder id bytes |

## Game: not sorted yet

Code whose place nobody has worked out yet.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `collision_proxy_publish_grid_object` | `game` 00595530 | 32 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_19.c#L57) | Passes a grid proxy's mode and flag on to its owner, unless the room's counter is full or the owner already has that mode |
| `copy_packed_three_span_scene_parameter` | `game` 0055FB60 | 35 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_3.c#L914) | Copies block src's tables to dst and points out at them |
| `func_00571900` | `game` 00571900 | 43 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_36_f1.c#L102) | Calls publish\_actor\_pending\_interaction\_code\_candidate |
| `collision_proxy_publish_grid_object_interaction_mode_two_and_yaw_candidate` | `game` 005955B0 | 58 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_34_f1.c#L693) | Its name says: collision proxy publish grid object interaction mode two and yaw |
| `apply_primary_and_secondary_descriptors_then_blend_both_node_channels_candidate` | `game` 005A4E70 | 61 | [not_sorted_yet_32_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_32_f1.c) | Its name says: apply primary and secondary descriptors then blend both node channels |
| `func_005AE980` | `game` 005AE980 | 66 | [not_sorted_yet_5.c](../../src/game/not_sorted_yet/not_sorted_yet_5.c) | Called by func\_005AE8E0. Calls create\_render\_work\_for\_resolved\_resource\_candidate, select\_render\_work\_resource\_variant\_candidate |
| `collision_proxy_publish_room_grid_contact_after_facing_admission_candidate` | `game` 00595410 | 69 | [not_sorted_yet_5.c](../../src/game/not_sorted_yet/not_sorted_yet_5.c) | Its name says: collision proxy publish room grid contact after facing admission |
| `emit_child_resources66_67_from_work_matrix_and_surface_height_candidate` | `game` 0054FAD0 | 72 | [not_sorted_yet_31_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_31_f1.c) | Its name says: emit child resources66 67 from work matrix and surface height |
| `tick_actor_category_eleven_paired_vertical_curve_and_scene_flag_candidate` | `game` 006CA820 | 72 | [not_sorted_yet_22.c](../../src/game/not_sorted_yet/not_sorted_yet_22.c) | Its name says: tick actor category eleven paired vertical curve and scene flag |
| `tick_work_player_flag_gated_confirmation_then_numeric_action_and_message_candidate` | `game` 00544A80 | 77 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_27_f1.c#L196) | Its name says: tick work player flag gated confirmation then numeric action and message |
| `Npc_WayStand` | `game` 0058C380 | 78 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_5.c#L1116) | Way 0 (standing about): after two frames, a character not busy with something (actions 3-5, 7) goes back to standing |
| `spawn_yaw_effect5c_and_three_pairs_at_rotated_offsets_candidate` | `game` 005AE310 | 88 | [not_sorted_yet_16.c](../../src/game/not_sorted_yet/not_sorted_yet_16.c) | Its name says: spawn yaw effect5c and three pairs at rotated offsets |
| `select_admitted_response_motion_avoiding_previous_candidate_from_direction_and_impact_class` | `game` 005A6840 | 89 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_13.c#L464) | Its name says: select admitted response motion avoiding previous candidate from direction and impact class |
| `dispatch_class_zero_owner_contact_effect_basis_by_scene_event_candidate` | `game` 005ACBE0 | 90 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Its name says: dispatch class zero owner contact effect basis by scene event |
| `collision_proxy_reduce_contact_counter_and_publish_actor_phase_candidate` | `game` 00595250 | 94 | [not_sorted_yet_4.c](../../src/game/not_sorted_yet/not_sorted_yet_4.c) | Its name says: collision proxy reduce contact counter and publish actor phase |
| `record_contact_actor_identity_pairs_and_increment_related_response_serial_candidate` | `game` 00548E40 | 95 | [not_sorted_yet_5.c](../../src/game/not_sorted_yet/not_sorted_yet_5.c) | Its name says: record contact actor identity pairs and increment related response serial |
| `construct_actor_bone_offset_resource65_with_callback57fd50_candidate` | `game` 0054F940 | 98 | [not_sorted_yet_31_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_31_f1.c) | Its name says: construct actor bone offset resource65 with callback57fd50 |
| `emit_periodic_random_resource_effect_at_owner_joint_during_motion_d0_candidate` | `game` 005A8830 | 98 | [not_sorted_yet_32_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_32_f1.c) | Its name says: emit periodic random resource effect at owner joint during motion d0 |
| `find_segment_contact_point_against_sphere_radius_candidate` | `game` 00549A20 | 100 | [not_sorted_yet_5.c](../../src/game/not_sorted_yet/not_sorted_yet_5.c) | Its name says: find segment contact point against sphere radius |
| `spawn_actor_linked_effects_at_transformed_offset_with_per_actor_timers_candidate` | `game` 005883E0 | 100 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Its name says: spawn actor linked effects at transformed offset with per actor timers |
| `func_006C7490` | `game` 006C7490 | 101 | [not_sorted_yet_40_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_40_f1.c) | Calls func\_005436F0 |
| `func_00550CF0` | `game` 00550CF0 | 103 | [not_sorted_yet_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_f1.c) | Called by dispatch\_interaction\_update\_mode\_zero\_through\_five\_adapter\_candidate |
| `send_type3a_record_state_auxiliary_position_event_candidate` | `game` 00576EC0 | 103 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Its name says: send type3a record state auxiliary position event |
| `initialize_four_id_selected_actor_target_poses_candidate` | `game` 00572090 | 104 | [not_sorted_yet_4.c](../../src/game/not_sorted_yet/not_sorted_yet_4.c) | Its name says: initialize four id selected actor target poses |
| `edit_four_digit_task_values_and_cursor_from_input_candidate` | `game` 005729D0 | 104 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_f1.c#L1238) | Its name says: edit four digit task values and cursor from input |
| `func_005A94E0` | `game` 005A94E0 | 104 | [not_sorted_yet_4.c](../../src/game/not_sorted_yet/not_sorted_yet_4.c) | Calls func\_005436F0 |
| `edit_four_task_digits_and_cursor_with_repeat_and_confirm_candidate` | `game` 006C98C0 | 104 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_f1.c#L1262) | Its name says: edit four task digits and cursor with repeat and confirm |
| `func_00550F10` | `game` 00550F10 | 105 | [not_sorted_yet_8.c](../../src/game/not_sorted_yet/not_sorted_yet_8.c) | Called by transition\_substates\_0f\_10\_34\_from\_selector\_gates\_candidate, actor\_action\_one\_state0f\_motion205d, actor\_action\_one\_state10\_motion205e. Calls func\_00550E90 |
| `tick_signed_byte_counter_and_emit_actor_node_effect69_candidate` | `game` 005AD890 | 106 | [not_sorted_yet_32_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_32_f1.c) | Its name says: tick signed byte counter and emit actor node effect69 |
| `launch_owner_state_dependent_pose_work_then_release_below_floor` | `game` 00554280 | 109 | [not_sorted_yet_12.c](../../src/game/not_sorted_yet/not_sorted_yet_12.c) | Its name says: launch owner state dependent pose work then release below floor |
| `edit_selected_halfword_digit_with_wrapping_and_four_column_cursor_candidate` | `game` 00586C80 | 109 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_3.c#L1340) | Up and down change the digit under the cursor (0 to `max`, wrapping), left and right move it, circle moves the screen on and triangle puts it back to step `back`; then draws the code under message ... |
| `choose_scene_slot_program_from_resource_type_and_room_variant_candidate` | `game` 006833D0 | 109 | [not_sorted_yet_4.c](../../src/game/not_sorted_yet/not_sorted_yet_4.c) | Its name says: choose scene slot program from resource type and room variant |
| `tick_actor_directional_pose_four_track_combinations_candidate` | `game` 005A6E30 | 110 | [not_sorted_yet_5.c](../../src/game/not_sorted_yet/not_sorted_yet_5.c) | Its name says: tick actor directional pose four track combinations |
| `follow_resource_instance_from_normalized_actor_joint_basis_and_scaled_offset_candidate` | `game` 005A83D0 | 111 | [not_sorted_yet_32_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_32_f1.c) | Its name says: follow resource instance from normalized actor joint basis and scaled offset |
| `place_actor_from_category_six_record_selected_by_id_and_side_bit_candidate` | `game` 006C5FB0 | 111 | [not_sorted_yet_29_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_29_f1.c) | Its name says: place actor from category six record selected by id and side bit |
| `func_00547F50` | `game` 00547F50 | 112 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Calls build\_render\_work\_matrix\_from\_short\_angles\_and\_position\_candidate |
| `emit_bounded_jittered_effect7b_burst_with_mode_selected_delay_candidate` | `game` 005482A0 | 113 | [not_sorted_yet_27_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_27_f1.c) | Its name says: emit bounded jittered effect7b burst with mode selected delay |
| `tick_message_audio75_and_flag60_set_clear_with_twenty_count_followup_candidate` | `game` 005873F0 | 113 | [not_sorted_yet_43_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_43_f1.c) | Its name says: tick message audio75 and flag60 set clear with twenty count followup |
| `interpolate_paired_model_node_y_offsets_when_actor_special_mode_is_enabled_candidate` | `game` 005A6460 | 114 | [not_sorted_yet_5.c](../../src/game/not_sorted_yet/not_sorted_yet_5.c) | Its name says: interpolate paired model node y offsets when actor special mode is enabled |
| `update_actor_record_position_from_resolved_interaction_descriptor_candidate` | `game` 00576820 | 115 | [not_sorted_yet_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_f1.c) | Its name says: update actor record position from resolved interaction descriptor |
| `tick_room18_visit_gate_and_channel_zero_transition_callback_candidate` | `game` 00587770 | 115 | [not_sorted_yet_13.c](../../src/game/not_sorted_yet/not_sorted_yet_13.c) | Its name says: tick room18 visit gate and channel zero transition callback |
| `func_005A7F90` | `game` 005A7F90 | 116 | [not_sorted_yet_4.c](../../src/game/not_sorted_yet/not_sorted_yet_4.c) | Calls func\_005436F0 |
| `admit_room_pair_policy_once_and_spawn_scene_matrix_text_work_candidate` | `game` 00545840 | 121 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_f1.c#L1037) | The first time a player enters one of the listed room pairs, raises its event flag and starts the scene's matrix curve task and sound; returns the kind it started (2 when the pair was already done, 0 ... |
| `initialize_work_owner_flags_from_random_masks_and_mutable_policy_table_candidate` | `game` 00544770 | 122 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Its name says: initialize work owner flags from random masks and mutable policy table |
| `tick_alternate_actor_category_twenty_one_return_route_candidate` | `game` 006CC5D0 | 122 | [not_sorted_yet_29_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_29_f1.c) | Its name says: tick alternate actor category twenty one return route |
| `func_005A7B30` | `game` 005A7B30 | 125 | [not_sorted_yet_2.c](../../src/game/not_sorted_yet/not_sorted_yet_2.c) | Calls func\_00680CA0, func\_006808F0, func\_005436F0 |
| `seed_visit_threshold_random_flag_choices_and_player_permutation_candidate` | `game` 00587FC0 | 126 | [not_sorted_yet_13.c](../../src/game/not_sorted_yet/not_sorted_yet_13.c) | Its name says: seed visit threshold random flag choices and player permutation |
| `func_006CC240` | `game` 006CC240 | 126 | [not_sorted_yet_38_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_38_f1.c) | Calls EvFlag\_PutAsOurs, Job\_Clear |
| `tick_resource_transition_wait_restore_and_callback_cleanup_candidate` | `game` 00589CF0 | 127 | [not_sorted_yet_11.c](../../src/game/not_sorted_yet/not_sorted_yet_11.c) | Its name says: tick resource transition wait restore and callback cleanup |
| `func_00542390` | `game` 00542390 | 128 | [not_sorted_yet_27_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_27_f1.c) | Called by initialize\_secondary\_actor\_5cb710\_material\_motion\_defaults\_and\_room\_restore\_candidate, reenter\_secondary\_actor\_from\_cached\_room\_point\_selector\_after\_policy\_delay\_candidate, func\_0059E5E0. ... |
| `spawn_matrix_index_effect54_52_and_ten_randomized_53_parts_candidate` | `game` 005AF390 | 129 | [not_sorted_yet_3.c](../../src/game/not_sorted_yet/not_sorted_yet_3.c) | Its name says: spawn matrix index effect54 52 and ten randomized 53 parts |
| `find_nearest_two_sided_triangle_segment_hit_in_record_list_candidate` | `game` 0054D150 | 132 | [not_sorted_yet_5.c](../../src/game/not_sorted_yet/not_sorted_yet_5.c) | Its name says: find nearest two sided triangle segment hit in record list |
| `func_005A7D80` | `game` 005A7D80 | 132 | [not_sorted_yet_4.c](../../src/game/not_sorted_yet/not_sorted_yet_4.c) | Called by func\_005A7D30, func\_005A7D70. Calls func\_00680CA0, func\_005436F0 |
| `tick_two_counter_driven_child_models_and_complete_flag_pair_candidate` | `game` 00586F00 | 133 | [not_sorted_yet_34_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_34_f1.c) | Its name says: tick two counter driven child models and complete flag pair |
| `apply_joint_effect_piece_program_rgb_transform_and_optional_camera_offset_candidate` | `game` 005427C0 | 134 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_f1.c#L944) | Fills a piece of a joint effect from the effect's scene track at `index` (counted from 1): its position (with the effect's own offset), colour, angles and scale, shifted to face the camera unless the ... |
| `randomize_eight_scenario_flags_and_one_of_four_session_flags_candidate` | `game` 00572CB0 | 134 | [not_sorted_yet_3.c](../../src/game/not_sorted_yet/not_sorted_yet_3.c) | Its name says: randomize eight scenario flags and one of four session flags |
| `tick_work_confirmation_publish_primary_bank_and_session_flags_with_distinct_cleanup_paths_candidate` | `game` 00545C80 | 139 | [not_sorted_yet_16.c](../../src/game/not_sorted_yet/not_sorted_yet_16.c) | Its name says: tick work confirmation publish primary bank and session flags with distinct cleanup paths |
| `func_006C7100` | `game` 006C7100 | 140 | [not_sorted_yet_29_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_29_f1.c) | Calls bind\_model\_slot\_to\_external\_pose\_and\_copy\_current\_pose, unbind\_model\_slot\_and\_clear\_external\_pose\_pointer, func\_005436F0 |
| `admit_collision_proxy_by_actor_class_policy_and_local_identity_candidate` | `game` 005924E0 | 141 | [not_sorted_yet_8.c](../../src/game/not_sorted_yet/not_sorted_yet_8.c) | Its name says: admit collision proxy by actor class policy and local identity |
| `func_005AF150` | `game` 005AF150 | 143 | [not_sorted_yet_3.c](../../src/game/not_sorted_yet/not_sorted_yet_3.c) | Called by tick\_alpha\_activation. Calls create\_child\_render\_work\_and\_optional\_parent\_matrix\_candidate, create\_render\_work\_for\_resolved\_resource\_candidate, select\_render\_work\_resource\_variant\_candidate |
| `tick_item135_admission_channel_two_prompt_and_delayed_consumption_candidate` | `game` 00587C10 | 144 | [not_sorted_yet_13.c](../../src/game/not_sorted_yet/not_sorted_yet_13.c) | Its name says: tick item135 admission channel two prompt and delayed consumption |
| `collision_proxy_set_policy_selected_flag` | `game` 005939C0 | 145 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_8.c#L662) | A kind-3 zone stepped in: its sound (and message), for whom it's meant |
| `tick_FB7_three_explicit_yaw_alignment_and_control_request_completion_candidate` | `game` 0058CA60 | 146 | [not_sorted_yet_2.c](../../src/game/not_sorted_yet/not_sorted_yet_2.c) | Its name says: tick FB7 three explicit yaw alignment and control request completion |
| `tick_work_confirm_swap_numeric_sequence_signal_flag_and_delayed_message_candidate` | `game` 00545A30 | 147 | [not_sorted_yet_16.c](../../src/game/not_sorted_yet/not_sorted_yet_16.c) | Its name says: tick work confirm swap numeric sequence signal flag and delayed message |
| `func_005DE430` | `game` 005DE430 | 147 | [not_sorted_yet_4.c](../../src/game/not_sorted_yet/not_sorted_yet_4.c) | Calls Thing\_UpdateTargetRelation, decrement\_actor\_c2e\_timer, clear\_actor\_60f710\_timers\_and\_seed\_primary\_one\_secondary\_countdowns\_candidate |
| `tick_actor_owned_effect_channel_parent_state_latch_and_five_tick_mirror_spawn_candidate` | `game` 00542030 | 151 | [not_sorted_yet_27_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_27_f1.c) | Its name says: tick actor owned effect channel parent state latch and five tick mirror spawn |
| `compute_flat_table_distance_scaled_contact_value_candidate` | `game` 005785B0 | 154 | [not_sorted_yet_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_f1.c) | Its name says: compute flat table distance scaled contact value |
| `tick_actor_category_three_paired_model_slot_visibility_blink_candidate` | `game` 006C82F0 | 156 | [not_sorted_yet_36_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_36_f1.c) | Its name says: tick actor category three paired model slot visibility blink |
| `choose_forward_xz_rectangle_exit_side_and_inset_target_candidate` | `game` 0054D5A0 | 159 | [not_sorted_yet_5.c](../../src/game/not_sorted_yet/not_sorted_yet_5.c) | Its name says: choose forward xz rectangle exit side and inset target |
| `func_005B3700` | `game` 005B3700 | 159 | [variant_e_motion_chain_f1.c](../../src/game/not_sorted_yet/variant_e_motion_chain_f1.c) | Calls activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate, SetVector |
| `tick_work_confirmation_wait_for_actor_readiness_then_publish_owner_and_bank_flags_candidate` | `game` 00545480 | 161 | [not_sorted_yet_27_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_27_f1.c) | Its name says: tick work confirmation wait for actor readiness then publish owner and bank flags |
| `emit_alternate_position_bursts_on_room_counter_thresholds_candidate` | `game` 005714D0 | 162 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_29_f1.c#L430) | The same counter task with the other set of effects, sounds and event flags |
| `func_005A8590` | `game` 005A8590 | 167 | [not_sorted_yet_32_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_32_f1.c) | Calls ItemObj\_New, ItemObj\_Free, func\_005436F0 |
| `spawn_table_selected_actor_effect_and_position_notification_candidate` | `game` 005AD030 | 167 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Its name says: spawn table selected actor effect and position notification |
| `advance_fifty_unit_pose_projectile_then_select_contact_replacement_and_release` | `game` 00553FD0 | 170 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_f1.c#L578) | Flies a thrown pose effect forward 50 units a frame; when its time runs out or it hits, it picks the descriptor that replaces it (a white flash for 0x6B) or is released |
| `tick_channel_one_transition_message_and_flag_cleanup_sequence_candidate` | `game` 00587940 | 177 | [not_sorted_yet_13.c](../../src/game/not_sorted_yet/not_sorted_yet_13.c) | Its name says: tick channel one transition message and flag cleanup sequence |
| `func_005ADBA0` | `game` 005ADBA0 | 178 | [not_sorted_yet_2.c](../../src/game/not_sorted_yet/not_sorted_yet_2.c) | Called by dispatch\_actor\_contact\_effect\_type\_to\_bounded\_emission\_helpers\_candidate. Calls create\_child\_render\_work\_with\_default\_callback\_tail\_adapter\_candidate, ... |
| `func_00548520` | `game` 00548520 | 179 | [not_sorted_yet_3.c](../../src/game/not_sorted_yet/not_sorted_yet_3.c) | Called by launch\_pose\_arc\_toward\_selected\_actor\_then\_emit\_four\_landing\_children, tick\_upward\_falling\_pose\_work, launch\_owner\_state\_dependent\_pose\_work\_then\_release\_below\_floor. Calls ... |
| `func_00573F40` | `game` 00573F40 | 179 | [not_sorted_yet_2.c](../../src/game/not_sorted_yet/not_sorted_yet_2.c) | Calls create\_callback\_task, resolve\_resource\_byte\_id\_table32, create\_child\_render\_work\_and\_optional\_parent\_matrix\_candidate |
| `func_005DE680` | `game` 005DE680 | 180 | [not_sorted_yet_4.c](../../src/game/not_sorted_yet/not_sorted_yet_4.c) | Calls switch\_actor\_60f710\_motion\_with\_primary\_scaled\_blend\_or\_tick\_candidate\_005E3ED0, clear\_actor\_60f710\_timers\_and\_seed\_primary\_one\_secondary\_countdowns\_candidate, func\_005E3A90 |
| `emit_position_bursts_when_room_counter_crosses_eighty_and_zero_candidate` | `game` 005711F0 | 181 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_29_f1.c#L360) | Its name says: emit position bursts when room counter crosses eighty and zero |
| `spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate` | `game` 005ACD50 | 181 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Its name says: spawn contact style effect group with special resources and mutable position |
| `spawn_actor_effect_c6_with_random_mode_count_candidate` | `game` 005AD5B0 | 181 | [not_sorted_yet_32_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_32_f1.c) | Its name says: spawn actor effect c6 with random mode count |
| `find_segment_sphere_boundary_point_with_additional_admission_margin_candidate` | `game` 00549BB0 | 186 | [not_sorted_yet_5.c](../../src/game/not_sorted_yet/not_sorted_yet_5.c) | Its name says: find segment sphere boundary point with additional admission margin |
| `tick_channel_gated_actor_pose_request_three_with_saved_cleanup_phase_candidate` | `game` 00589770 | 186 | [not_sorted_yet_13.c](../../src/game/not_sorted_yet/not_sorted_yet_13.c) | Its name says: tick channel gated actor pose request three with saved cleanup phase |
| `find_nearest_radius_triangle_contact_in_filtered_record_list_candidate` | `game` 0054D820 | 193 | [not_sorted_yet_5.c](../../src/game/not_sorted_yet/not_sorted_yet_5.c) | Its name says: find nearest radius triangle contact in filtered record list |
| `dispatch_actor_contact_effect_type_to_bounded_emission_helpers_candidate` | `game` 005AC3D0 | 193 | [not_sorted_yet_3.c](../../src/game/not_sorted_yet/not_sorted_yet_3.c) | Its name says: dispatch actor contact effect type to bounded emission helpers |
| `tick_actor_category_five_scene_and_actor_vertical_offset_candidate` | `game` 006C90C0 | 193 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_29_f1.c#L846) | Runs the lift of a puzzle room while a player is in room 0x3E: it raises or lowers the room's models, and when its time is up sets its event flag and ends |
| `func_005549B0` | `game` 005549B0 | 194 | [not_sorted_yet_12.c](../../src/game/not_sorted_yet/not_sorted_yet_12.c) | Calls create\_render\_work\_for\_resolved\_resource\_candidate, sample\_joint\_effect\_children\_and\_advance\_two\_step\_render\_counters, release\_room\_gated\_effect\_resources |
| `dispatch_nine_contact_effect_styles_and_construct_resource_children_candidate` | `game` 005AC8D0 | 194 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Its name says: dispatch nine contact effect styles and construct resource children |
| `func_00570960` | `game` 00570960 | 196 | [not_sorted_yet_2.c](../../src/game/not_sorted_yet/not_sorted_yet_2.c) | Calls create\_callback\_task, resolve\_resource\_byte\_id\_table32, PlayerFlag\_Put |
| `select_resource_use_action_from_quantity_class_template_and_character_flags` | `game` 005562F0 | 197 | [not_sorted_yet_17.c](../../src/game/not_sorted_yet/not_sorted_yet_17.c) | Its name says: select resource use action from quantity class template and character flags |
| `collision_proxy_publish_kind_one_interaction_and_optional_room_transition_candidate` | `game` 005921B0 | 202 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_f1.c#L698) | Hands the one standing in a door's trigger zone its door: the door's id, motion, direction and where to start, and (when it is our own character) raises the zone's session flag once |
| `tick_actor_category_eight_four_digit_code_entry_candidate` | `game` 006C9530 | 203 | [not_sorted_yet_29_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_29_f1.c) | Its name says: tick actor category eight four digit code entry |
| `Char_GetStrideFrame` | `game` 005A6FF0 | 204 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_5.c#L1358) | The frame a switch to motion (0x2003, 0x2005, 0x2010, 0x2013) starts on, keeping the stride's phase from the current one; else Char\_MapFrameToMotion's |
| `collision_proxy_request_conditional` | `game` 00593FE0 | 205 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_8.c#L731) | A kind-5 zone stepped in: its message (by flag, item or event; per character; following ones), a sound, and its value |
| `func_00547680` | `game` 00547680 | 207 | [not_sorted_yet_3.c](../../src/game/not_sorted_yet/not_sorted_yet_3.c) | Calls interpolate\_one\_eighteen\_work\_parameters |
| `func_00547AA0` | `game` 00547AA0 | 208 | [not_sorted_yet_3.c](../../src/game/not_sorted_yet/not_sorted_yet_3.c) | Called by func\_00547A70. Calls sample\_scene\_track\_group\_into\_piece\_scale\_translation\_and\_angle\_channels, sample\_piece\_type\_eleven\_channels\_as\_one\_minus\_value\_over\_sixteen, func\_00547E10 |
| `func_006CBF00` | `game` 006CBF00 | 208 | [not_sorted_yet_38_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_38_f1.c) | Calls count\_matching\_resource\_contents\_across\_actor\_four\_and\_thirty\_two\_slot\_banks\_candidate, test\_mode\_selected\_active\_actor\_ba4\_flag\_one\_thousand\_candidate, PlayerFlag\_Put |
| `Char_FindThingInView` | `game` 0062D700 | 209 | [draft](../../src/game/not_sorted_yet/character_common_work.c#L84) | The nth enemy in o's view, nearest first, or NULL. It has to be up and about (0xC94 bit 0 clear), within range, at most 300 above and 100 below, in sight, and within half of fov of o's heading: by ... |
| `func_00577870` | `game` 00577870 | 212 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_9.c#L192) | Runs t's two knockbacks (k, with their strengths in defs) |
| `func_006C77D0` | `game` 006C77D0 | 215 | [not_sorted_yet_32_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_32_f1.c) | Calls create\_callback\_task, resolve\_resource\_byte\_id\_table32, PlayerFlag\_Put |
| `func_00590D90` | `game` 00590D90 | 216 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_8.c#L283) | Sets up the room's areas from f; their states come from the room script's first table |
| `actor_align_target_then_motion02ff_and_return_base_candidate` | `game` 0054ECE0 | 221 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Its name says: actor align target then motion02ff and return base |
| `func_00542D20` | `game` 00542D20 | 223 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Calls integrate\_local\_effect\_motion |
| `collision_proxy_consume_query_or_destroy_inventory_content_and_publish_flag_candidate` | `game` 00593C10 | 226 | [not_sorted_yet_8.c](../../src/game/not_sorted_yet/not_sorted_yet_8.c) | Its name says: collision proxy consume query or destroy inventory content and publish flag |
| `func_005510C0` | `game` 005510C0 | 228 | [not_sorted_yet_8.c](../../src/game/not_sorted_yet/not_sorted_yet_8.c) | Called by resolve\_interaction\_pose\_through\_two\_id\_banks\_candidate |
| `tick_camera_override_modes_effect_tasks` | `game` 0058E420 | 228 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_4.c#L616) | Once a frame |
| `func_005489B0` | `game` 005489B0 | 229 | [not_sorted_yet_4.c](../../src/game/not_sorted_yet/not_sorted_yet_4.c) | Called by func\_00548970. Calls Coll\_GetFloorHeight, request\_actor\_bank\_twelve\_sound\_at\_explicit\_position\_when\_actor\_tags\_present, create\_child\_render\_work\_and\_optional\_parent\_matrix\_candidate |
| `push_shape_contacts_outside_sliding_model_xz_rectangle_candidate` | `game` 00575980 | 229 | [not_sorted_yet_3.c](../../src/game/not_sorted_yet/not_sorted_yet_3.c) | Its name says: push shape contacts outside sliding model xz rectangle |
| `func_005E31F0` | `game` 005E31F0 | 231 | [func_005E30B0_f1.c](../../src/game/not_sorted_yet/func_005E30B0_f1.c) | Called by func\_005DE430. Calls Thing\_GetHeldObject, clear\_class\_zero\_actor\_d2c\_word\_candidate, apply\_actor\_damage\_and\_classify\_authorized\_death\_or\_accumulated\_response\_candidate |
| `render_registered_timer_digits_or_pulsing_status_glyph_candidate` | `game` 00589FB0 | 232 | [not_sorted_yet_11.c](../../src/game/not_sorted_yet/not_sorted_yet_11.c) | Its name says: render registered timer digits or pulsing status glyph |
| `solve_two_link_model_constraint` | `game` 005A5380 | 239 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_2.c#L1463) | The chain's first bone: aims the two bones at the target (0xAC), bending at the middle by the cosine rule, or straight when it is out of reach; the up vector by mode (0 none, 1 in the parent's frame, ... |
| `spawn_table_counted_directional_type19_effect_burst_candidate` | `game` 005ADE70 | 241 | [not_sorted_yet_2.c](../../src/game/not_sorted_yet/not_sorted_yet_2.c) | Its name says: spawn table counted directional type19 effect burst |
| `create_type84_proxy` | `game` 00595710 | 243 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_8.c#L382) | For a door-like area a (type 0, on model p.w[3]): a new type 0x84 area, the same box in the model's frame with its two corners nearest the model's plane pushed half its depth out and the other two ... |
| `func_006CBB10` | `game` 006CBB10 | 251 | [not_sorted_yet_38_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_38_f1.c) | Calls publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, publish\_actor\_pending\_interaction\_code\_candidate, create\_callback\_task |
| `apply_ordered_action_two_control_resource_target_and_repeat_timing_policy` | `game` 00555210 | 256 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_f1.c#L318) | The standing ready-weapon action of a player: takes the weapon out, starts the aim, the fire or the reload from the buttons, and counts down the repeat delay |
| `spawn_category_selected_effect8f_and_seeded90_cloud_candidate` | `game` 005AF890 | 256 | [not_sorted_yet_6.c](../../src/game/not_sorted_yet/not_sorted_yet_6.c) | Its name says: spawn category selected effect8f and seeded90 cloud |
| `tick_work_three_choice_flag_dependent_confirmation_and_spatial_sound_candidate` | `game` 00545050 | 266 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_27_f1.c#L353) | Its name says: tick work three choice flag dependent confirmation and spatial sound |
| `Zone_Trigger` | `game` 005ABBE0 | 268 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_5.c#L1530) | Sets off the trigger zone (the lowest unk32 of those it is in, within 200 below to its bottom) that who of the given kind (0 player, 2 ...) at pos sets off; r is the reach for the round ones (0x80, ... |
| `query_grid_a_radius_contact_with_fixed_two_by_two_neighborhood_candidate` | `game` 0054DB30 | 271 | [not_sorted_yet_5.c](../../src/game/not_sorted_yet/not_sorted_yet_5.c) | Its name says: query grid a radius contact with fixed two by two neighborhood |
| `tick_channel_gated_actor_pose_action_with_retained_cleanup_phase_candidate` | `game` 00589320 | 275 | [not_sorted_yet_13.c](../../src/game/not_sorted_yet/not_sorted_yet_13.c) | Its name says: tick channel gated actor pose action with retained cleanup phase |
| `func_005508A0` | `game` 005508A0 | 276 | [not_sorted_yet_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_f1.c) | Called by dispatch\_interaction\_update\_mode\_zero\_through\_five\_adapter\_candidate, route\_encoded\_interaction\_id\_to\_kind0\_or\_kind1\_actor\_placement. Calls publish\_actor\_pending\_interaction\_code\_candidate |
| `construct_two_link_constraint_frames` | `game` 005A5740 | 279 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_2.c#L1570) | (angle goes in f12 wherever it is listed; listed third, callers load it first, as the original does) |
| `actor_action_three_secondary_dispatch` | `game` 005961F0 | 281 | [not_sorted_yet_8.c](../../src/game/not_sorted_yet/not_sorted_yet_8.c) | Its name says: actor action three secondary dispatch |
| `select_actor_resource_pose_motion_and_secondary_channel_pair_candidate` | `game` 005A69B0 | 286 | [not_sorted_yet_5.c](../../src/game/not_sorted_yet/not_sorted_yet_5.c) | Its name says: select actor resource pose motion and secondary channel pair |
| `query_owner_bound_angular_contact_volume_with_scene_length_clipping_candidate` | `game` 005AB3C0 | 286 | [not_sorted_yet_13.c](../../src/game/not_sorted_yet/not_sorted_yet_13.c) | Its name says: query owner bound angular contact volume with scene length clipping |
| `Char_ApplyMotionRef` | `game` 005A4890 | 289 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_6.c#L1371) | Starts motion m on o: its move per frame, its layers' motions |
| `func_005539F0` | `game` 005539F0 | 290 | [not_sorted_yet_17.c](../../src/game/not_sorted_yet/not_sorted_yet_17.c) | Called by Shot\_Update. Calls Coll\_GetFloorHeight, create\_shot, construct\_actor\_surface\_tagged\_orange |
| `tick_work_four_digit_flag_selected_code_confirmation_candidate` | `game` 00544BC0 | 291 | [not_sorted_yet_27_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_27_f1.c) | Its name says: tick work four digit flag selected code confirmation |
| `collision_proxy_classify_scene_anchor_actor_phase_with_facing_gate_candidate` | `game` 00594320 | 294 | [not_sorted_yet_8.c](../../src/game/not_sorted_yet/not_sorted_yet_8.c) | Its name says: collision proxy classify scene anchor actor phase with facing gate |
| `func_005534E0` | `game` 005534E0 | 299 | [not_sorted_yet_12.c](../../src/game/not_sorted_yet/not_sorted_yet_12.c) | Called by Shot\_Update. Calls attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet, add\_rotated\_local\_velocity\_to\_pose\_work\_xyz, Coll\_GetFloorHeight |
| `integrate_type7_local_displacement_apply_two_contact_queries_and_throttle_sound` | `game` 0055E580 | 309 | [not_sorted_yet_27_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_27_f1.c) | Its name says: integrate type7 local displacement apply two contact queries and throttle sound |
| `update_child_resource65_delay_follow_and_detach_work_candidate` | `game` 0054FBF0 | 312 | [not_sorted_yet_31_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_31_f1.c) | Its name says: update child resource65 delay follow and detach work |
| `func_0054F340` | `game` 0054F340 | 316 | [not_sorted_yet_4.c](../../src/game/not_sorted_yet/not_sorted_yet_4.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `query_owner_bound_segment_with_actor_region_margin_and_scene_effects_candidate` | `game` 005AAE60 | 343 | [not_sorted_yet_13.c](../../src/game/not_sorted_yet/not_sorted_yet_13.c) | Its name says: query owner bound segment with actor region margin and scene effects |
| `tick_actor_category_thirteen_binary_model_selection_sequence_candidate` | `game` 006CB420 | 381 | [not_sorted_yet_22.c](../../src/game/not_sorted_yet/not_sorted_yet_22.c) | Its name says: tick actor category thirteen binary model selection sequence |
| `test_point_plus_y10_against_six_authored` | `game` 00543F60 | 412 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_7.c#L437) | Whether p (10 up) is inside area z's box (eight corners, s32 x y z) |
| `select_interaction_response_code_from_actor_policy_and_contact_candidate` | `game` 00575E40 | 475 | [not_sorted_yet_14.c](../../src/game/not_sorted_yet/not_sorted_yet_14.c) | Its name says: select interaction response code from actor policy and contact |
| `func_00546210` | `game` 00546210 | 476 | [not_sorted_yet_27_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_27_f1.c) | Calls find\_linked\_interaction\_proxy\_kind\_one\_by\_id\_candidate, set\_actor\_xyz\_and\_clear\_delta, publish\_actor\_pending\_interaction\_code\_candidate |
| `func_006C7B30` | `game` 006C7B30 | 492 | [not_sorted_yet_32_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_32_f1.c) | Calls Job\_Clear, find\_linked\_interaction\_proxy\_kind\_one\_by\_id\_candidate, set\_actor\_xyz\_and\_clear\_delta |
| `collision_proxy_dispatch_class_zero_pending_interaction_or_task_mode_candidate` | `game` 005947C0 | 574 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_29_f1.c#L545) | Runs a class-zero collision proxy on its actor: kinds 3 and 4 start a timed task; 2 14 13 26 27 31 33 and 34 aim the actor at the proxy and (for some) set flags; all but 3 and 4 then publish the kind ... |
| `func_0054B5C0` | `game` 0054B5C0 | 619 | [not_sorted_yet_5.c](../../src/game/not_sorted_yet/not_sorted_yet_5.c) | Called by query\_owner\_bound\_angular\_contact\_volume\_with\_scene\_length\_clipping\_candidate. Calls Coll\_IsBlockedOnGrid0, resolve\_directed\_angular\_volume\_contact\_point\_candidate, Coll\_GetPairKind |
| `func_0054AB30` | `game` 0054AB30 | 633 | [not_sorted_yet_12.c](../../src/game/not_sorted_yet/not_sorted_yet_12.c) | Called by query\_cached\_owner\_point\_sweep\_with\_radius\_against\_actors\_and\_scene\_candidate. Calls step\_toward\_point, find\_segment\_sphere\_boundary\_point\_with\_additional\_admission\_margin\_candidate, ... |
| `tick_actor_category_twelve_two_stage_twelve_position_rotation_puzzle_candidate` | `game` 006CA940 | 695 | [not_sorted_yet_22.c](../../src/game/not_sorted_yet/not_sorted_yet_22.c) | Its name says: tick actor category twelve two stage twelve position rotation puzzle |
| `func_005E8620` | `game` 005E8620 | 736 | [not_sorted_yet_4.c](../../src/game/not_sorted_yet/not_sorted_yet_4.c) | Called by dispatch\_twenty\_three\_active\_entity\_category\_callbacks\_candidate. Calls request\_actor\_sound\_on\_primary\_animation\_frame\_crossing\_candidate |
| `func_00549EA0` | `game` 00549EA0 | 744 | [not_sorted_yet_5.c](../../src/game/not_sorted_yet/not_sorted_yet_5.c) | Called by query\_owner\_bound\_segment\_against\_scene\_and\_actor\_regions\_with\_contact\_effects\_candidate, query\_owner\_bound\_segment\_with\_actor\_region\_margin\_and\_scene\_effects\_candidate. Calls ... |
| `tick_actor_category_ten_three_condition_model_reveal_sequence_candidate` | `game` 006C9C80 | 744 | [not_sorted_yet_22.c](../../src/game/not_sorted_yet/not_sorted_yet_22.c) | Its name says: tick actor category ten three condition model reveal sequence |
| `collision_proxy_classify_kind_two_room_mask_contact_and_publish_target_candidate` | `game` 005929E0 | 974 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_34_f1.c#L390) | Works out what a touched contact proxy makes its actor say and where it stands to answer, by group, door state and mode |
| `constrain_xz_movement_by_room_grid_footprint_and_bounded_slide_candidate` | `game` 0054BF70 | 994 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_5.c#L544) | A move from from to to against the room objects' grid (doors, boxes): out gets where it ends, stopped at the objects' sides (radius 49.5) or, on a grid with floors above 50, slid along them cell by ... |
| `collision_proxy_classify_kind_zero_room_mask_contact_and_publish_target_candidate` | `game` 00591160 | 1,041 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_8.c#L817) | Someone at a door (zone z): what it says (o->unkAB9, the message), whether it opens (o->unkAB8), where to stand to go through (o->unkABC, heading unkAC8), and the room flags |

## Game: other characters

Characters the computer plays.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_00692820` | `game` 00692820 | 125 | [command_steps_f1.c](../../src/game/other_characters/command_steps/command_steps_f1.c) | Called by dispatch\_room8\_four\_demo\_phases. Calls clear\_current\_notification\_and\_refresh\_camera\_view\_dispatch\_candidate, EvFlag\_Set |
| `tick_six_substate_room_two_two_waypoint_and_motion_d_sequence_candidate` | `game` 00690380 | 165 | [draft](../../src/game/other_characters/commands/commands_2_f1.c#L147) | Runs a six-stage route: it appears at the start, walks to each of two waypoints (the next stage begins within 50 units of the point), then turns, ends the walk motion and finally stands |
| `func_00692560` | `game` 00692560 | 175 | [command_steps_f1.c](../../src/game/other_characters/command_steps/command_steps_f1.c) | Called by dispatch\_room8\_four\_demo\_phases. Calls pack\_actor\_transition\_selector\_message\_and\_update\_local\_record\_mirror\_candidate, advance\_demo\_room\_script\_phase, ... |
| `update_actor_6c_state_collision_alignment_and_motion_candidate` | `game` 00693170 | 188 | [start_command.c](../../src/game/other_characters/command_steps/start_command.c) | Its name says: update actor 6c state collision alignment and motion |
| `admit_script_target_portal_or_stage_transition_points_candidate` | `game` 0068B1B0 | 201 | [scripted_jobs.c](../../src/game/other_characters/scripted_jobs/scripted_jobs.c) | Its name says: admit script target portal or stage transition points |
| `func_00692A20` | `game` 00692A20 | 216 | [command_steps_f1.c](../../src/game/other_characters/command_steps/command_steps_f1.c) | Called by dispatch\_room8\_four\_demo\_phases. Calls Npc\_WalkTo, Char\_GetDistance |
| `initialize_actor_6c_shape_motion_alignment_and_record_restoration_candidate` | `game` 00693460 | 285 | [start_command.c](../../src/game/other_characters/command_steps/start_command.c) | Its name says: initialize actor 6c shape motion alignment and record restoration |

## Game: partner ai

The partners the computer plays offline: choosing a goal, walking, fighting, using items, talking.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `select_position_node_query_mode` | `single` 00825B80 | 70 | [draft](../../src/game/partner_ai/places_and_zones.c#L597) | Its name says: select position node query mode |
| `classify_single_node_reverse_edge_action` | `single` 00829690 | 101 | [draft](../../src/game/partner_ai/going_to_other_rooms.c#L306) | What the way into place of room is: 4, 5, 8, 9 or 11 from the ways of the places it leads to, else by its switch; -1 when nothing |
| `classify_item_capacity_or_combine` | `single` 00833530 | 130 | [draft](../../src/game/partner_ai/picking_up_items.c#L39) | Its name says: classify item capacity or combine |
| `collect_matching_region_objects` | `single` 00829D50 | 147 | [draft](../../src/game/partner_ai/places_and_zones.c#L513) | The zones (on, and not unk3D) at pos (kind 0x85: at the partner; 0x80/0x81 within r) whose top is near pos's height, into out by priority (unk32); how many |
| `estimate_actor_travel_units` | `single` 0082A420 | 155 | [draft](../../src/game/partner_ai/places_and_zones.c#L380) | How many frames motion takes the partner from `from` to `to`, by its speed for the motion's row (rows 0-6 also by unkB9B); half as many while D\_0030659C. |
| `send_partner_near_enemy` | `single` 008327C0 | 156 | [draft](../../src/game/partner_ai/aiming_and_keeping_distance.c#L64) | The partner heads for a place by the watched enemy: kinds 0-2 and 4-6 by its danger distance 0-2, toward it or (4-6) away; kind 3 by the player's position, in the player's room |
| `choose_weighted_admitted_room_node` | `single` 008264F0 | 181 | [draft](../../src/game/partner_ai/places_and_zones.c#L145) | A place of room `room` to go to (not `not`; with check 1 only ones find\_single\_cross\_room\_link\_by\_triplet allows) that the partner can reach, picked at random by the places' weights; -1 none |
| `combine_char_specific_items` | `single` 00834A20 | 269 | [draft](../../src/game/partner_ai/using_items.c#L202) | The partner combines items its character knows how to: character 3's 0x195 (with D\_0083A248's, some only hurt or ...), character 4's 0x19A and pairs Item\_GetCombineKind rates, character 7's 0x12C ... |

## Game: player

The players' characters: moving, getting hurt, struggling free, pushing things.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `parse_type_zero_single` | `game` 0064FCB0 | 38 | [draft](../../src/game/player/player_4.c#L1014) | A mark-state message: kind 0 carries one mark, otherwise pairs of (id, byte) fill the rest |
| `admit_resource_disassociation_action_and_clear_matching_current_equipment_candidate` | `game` 00637740 | 52 | [draft](../../src/game/player/player_11.c#L131) | Its name says: admit resource disassociation action and clear matching current equipment |
| `advance_actor_motion_with_temporary_node_track_ids_candidate` | `game` 005A1AD0 | 59 | [draft](../../src/game/player/player_25_f1.c#L259) | Its name says: advance actor motion with temporary node track ids |
| `is_motion_resource_node_layout_compatible_candidate` | `game` 005A1550 | 74 | [draft](../../src/game/player/player_25_f1.c#L228) | Its name says: is motion resource node layout compatible |
| `claim_and_bind_face_motion_instance_candidate` | `game` 0064A980 | 77 | [player_f1.c](../../src/game/player/player_f1.c) | Its name says: claim and bind face motion instance |
| `start_motion_eight_when_114c_enabled_then_idle_after_fcc_completion_candidate` | `game` 0068C160 | 79 | [player_f1.c](../../src/game/player/player_f1.c) | Its name says: start motion eight when 114c enabled then idle after fcc completion |
| `consume_sequenced_action_latch_or_expire_to_primary_idle_candidate` | `game` 0061B1D0 | 82 | [draft](../../src/game/player/movement/movement_f1.c#L22) | Its name says: consume sequenced action latch or expire to primary idle |
| `lookup_first_nonzero_actor_motion_variant_descriptor_entry_candidate` | `game` 0055CEF0 | 87 | [draft](../../src/game/player/player_29_f1.c#L32) | Returns the first nonzero entry of an actor's motion variant list, or the entry read last |
| `interpolate_position_smooth` | `game` 00634420 | 87 | [draft](../../src/game/player/player_25_f1.c#L367) | Moves a point from one position toward another along a smooth curve: elapsed over total time picks the fraction along the line between them |
| `choose_phase_three_or_four_from_scripted_probability_or_frame120_to130_input_window` | `game` 00558A60 | 94 | [draft](../../src/game/player/player_2.c#L464) | Its name says: choose phase three or four from scripted probability or frame120 to130 input window |
| `initialize_custom_actor` | `game` 00637D30 | 104 | [draft](../../src/game/player/player_25_f1.c#L416) | Gives an NPC with a custom id its health, modifiers, size and speeds from the record of its id: the health is drawn at random from the record's band |
| `cache_parent_xyz_then_animate_two_by_four_uv_grid_after_twenty_two_count_delay` | `game` 0055D880 | 106 | [player_10.c](../../src/game/player/player_10.c) | Its name says: cache parent xyz then animate two by four uv grid after twenty two count delay |
| `func_00652910` | `game` 00652910 | 107 | [player_27_f1.c](../../src/game/player/player_27_f1.c) | Called by func\_00651340. Calls tick\_actor\_related\_record\_retry\_sequence\_candidate, Npc\_GetLifeState, route\_actor\_command\_transition\_result\_or\_retry\_related\_record\_candidate |
| `func_00636F90` | `game` 00636F90 | 109 | [player.c](../../src/game/player/player.c) | Called by Char\_TakePendingHit. Calls Char\_Get |
| `recompute_near_fixed_position_motion_e_state_and_stage_second_point_candidate` | `game` 0068BFA0 | 109 | [player_f1.c](../../src/game/player/player_f1.c) | Its name says: recompute near fixed position motion e state and stage second point |
| `apply_route_edge_auxiliary_value_and_serialize_type30_candidate` | `game` 0064F1D0 | 110 | [player_4.c](../../src/game/player/player_4.c) | Its name says: apply route edge auxiliary value and serialize type30 |
| `apply_actor_cdd_countdown_policy_and_select_edge_secondary82_or83_candidate` | `game` 005F5D70 | 114 | [commands.c](../../src/game/player/commands/commands.c) | Its name says: apply actor cdd countdown policy and select edge secondary82 or83 |
| `initialize_and_tick_action_four_terminal_motion_1043_or_1044_candidate` | `game` 0059A300 | 116 | [hurt.c](../../src/game/player/hurt/hurt.c) | Its name says: initialize and tick action four terminal motion 1043 or 1044 |
| `consume_scripted_motion_request_sequence_node_offsets_and_apply_counted_local_displacement` | `game` 0064A0C0 | 116 | [player_2.c](../../src/game/player/player_2.c) | Its name says: consume scripted motion request sequence node offsets and apply counted local displacement |
| `run_release_control_policy_after_secondary_clip101c_threshold_candidate` | `game` 0061C090 | 117 | [movement_2.c](../../src/game/player/movement/movement_2.c) | Its name says: run release control policy after secondary clip101c threshold |
| `classify_rotated_side_offset_forward_probe_surface_bits_candidate` | `game` 00558260 | 118 | [player_4.c](../../src/game/player/player_4.c) | Its name says: classify rotated side offset forward probe surface bits |
| `func_00558440` | `game` 00558440 | 118 | [player_4.c](../../src/game/player/player_4.c) | Called by initialize\_numeric\_action27\_contact. Calls shorten\_segment\_endpoint\_across\_grid\_lists\_and\_global\_list\_copy\_contact\_type\_candidate |
| `Char_GetStepTo` | `game` 00631F60 | 118 | [draft](../../src/game/player/player.c#L1557) | Its name says: Char GetStepTo |
| `send_local_player_actor_full_or_auxiliary_state_event_candidate` | `game` 0064CF50 | 124 | [player_3.c](../../src/game/player/player_3.c) | Its name says: send local player actor full or auxiliary state event |
| `Char_DoZoneAction` | `game` 0061D7A0 | 126 | [draft](../../src/game/player/movement/movement.c#L511) | A zone's action for the player (0xAB8 asked, 0xAB9 which): the step D\_006DD9B0 gives (while busy only some), or with b 0 and not walking, ... |
| `advance_actor_alignment_then_resource_flag_motion_action_candidate` | `game` 006D4AE0 | 126 | [player_f1.c](../../src/game/player/player_f1.c) | Its name says: advance actor alignment then resource flag motion action |
| `actor_recovery_or_action_four_transition_candidate` | `game` 0062E2F0 | 127 | [player_2.c](../../src/game/player/player_2.c) | Its name says: actor recovery or action four transition |
| `derive_attachment_pose_from_normalized_parent_node_basis_scaled_offset_and_local_rotation` | `game` 005417C0 | 129 | [player_29_f1.c](../../src/game/player/player_29_f1.c) | Its name says: derive attachment pose from normalized parent node basis scaled offset and local rotation |
| `service_room_entity_owner_changes_and_flush_queued_payloads` | `game` 0064F8C0 | 129 | [draft](../../src/game/player/player_4.c#L895) | Once a frame: sends the marks' changes (and the queued 5-byte messages) to the others |
| `align_states8e_8f` | `game` 005FAD10 | 130 | [draft](../../src/game/player/push_and_scripted/push_and_scripted_3.c#L259) | Walks to the door spot, then plays the motion for the alignment and starts the next state |
| `tick_camera_oriented_effect_basis_and_child_lifetime` | `game` 00650E30 | 132 | [player_7.c](../../src/game/player/player_7.c) | Its name says: tick camera oriented effect basis and child lifetime |
| `prioritize_actor_controls_with_local_exclusion_and_dual_edge_requests_candidate` | `game` 0061B360 | 134 | [movement_2.c](../../src/game/player/movement/movement_2.c) | Its name says: prioritize actor controls with local exclusion and dual edge requests |
| `animate_follow_variant_seven_scalar_y_scale_and_shorter_first_curve_loop` | `game` 0055E0B0 | 149 | [player_3.c](../../src/game/player/player_3.c) | Its name says: animate follow variant seven scalar y scale and shorter first curve loop |
| `compose_related_actor_pair_node0d_pose_correction_from_timer_candidate` | `game` 006012C0 | 153 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Its name says: compose related actor pair node0d pose correction from timer |
| `Char_UpdateFace` | `game` 005E9390 | 155 | [draft](../../src/game/player/player.c#L1410) | Its name says: Char UpdateFace |
| `animate_follow_variant_six_scalar_y_scale_and_two_looped_parameter_curves` | `game` 0055DE30 | 157 | [player_3.c](../../src/game/player/player_3.c) | Its name says: animate follow variant six scalar y scale and two looped parameter curves |
| `animate_z_translation_child_through_three_parent_acknowledgements_candidate` | `game` 005D31A0 | 158 | [action_step_starts.c](../../src/game/player/commands/action_step_starts.c) | Its name says: animate z translation child through three parent acknowledgements |
| `initialize_actor_animation_channel_in_selected_node_bank_candidate` | `game` 0055CB90 | 160 | [player_2.c](../../src/game/player/player_2.c) | Its name says: initialize actor animation channel in selected node bank |
| `func_0064A6F0` | `game` 0064A6F0 | 161 | [player_f1.c](../../src/game/player/player_f1.c) | Called by func\_005BC430 |
| `emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate` | `game` 006319F0 | 172 | [player.c](../../src/game/player/player.c) | Its name says: emit actor contact effect from random model node and related actor |
| `restore_pair_partner_class_then_play_descriptorbc_and_return_candidate` | `game` 005FCD50 | 173 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Its name says: restore pair partner class then play descriptorbc and return |
| `advance_face_motion_weights_and_apply_node_matrices_candidate` | `game` 0064AAC0 | 173 | [player_f1.c](../../src/game/player/player_f1.c) | Its name says: advance face motion weights and apply node matrices |
| `tick_secondary_three_fall_with_vertical_gravity_and_ground_snap_candidate` | `game` 005976D0 | 174 | [hurt.c](../../src/game/player/hurt/hurt.c) | Its name says: tick secondary three fall with vertical gravity and ground snap |
| `animate_x_rotation_child_with_terminal_ack_flag_candidate` | `game` 005D3420 | 178 | [action_step_starts.c](../../src/game/player/commands/action_step_starts.c) | Its name says: animate x rotation child with terminal ack flag |
| `actor_action_one_state24_request_wait_and_motion_candidate` | `game` 0063E8D0 | 179 | [player_5.c](../../src/game/player/player_5.c) | Its name says: actor action one state24 request wait and motion |
| `func_005F78F0` | `game` 005F78F0 | 180 | [push_and_scripted_f1.c](../../src/game/player/push_and_scripted/push_and_scripted_f1.c) | Calls Char\_SaveStart, Char\_StartMotion, activate\_actor\_animation\_track\_banks |
| `func_006C5950` | `game` 006C5950 | 180 | [player_3.c](../../src/game/player/player_3.c) | Called by initialize\_actor\_room\_and\_dispatch\_matching\_scene\_placement\_candidate |
| `admit_related_actor_and_update_shared_distance_bound_candidate` | `game` 00634C30 | 182 | [player_2.c](../../src/game/player/player_2.c) | Its name says: admit related actor and update shared distance bound |
| `MotEvent_Effect` | `game` 00565DA0 | 186 | [draft](../../src/game/player/motion_events/motion_events_2.c#L165) | A hit or effect at a frame of the players' motion events |
| `initialize_actor_6cf0c0_alignment_material_and_status_candidate` | `game` 0069CE00 | 186 | [player_25_f1.c](../../src/game/player/player_25_f1.c) | Its name says: initialize actor 6cf0c0 alignment material and status |
| `play_action30_then_accelerate_model_track_offset_and_force_zero_health_terminal_state` | `game` 0055B160 | 189 | [player_6.c](../../src/game/player/player_6.c) | Its name says: play action30 then accelerate model track offset and force zero health terminal state |
| `evaluate_render_effect_child_transform_scalar_tracks_and_camera_adjustment` | `game` 00650AE0 | 191 | [player_f1.c](../../src/game/player/player_f1.c) | Its name says: evaluate render effect child transform scalar tracks and camera adjustment |
| `bind_primary_whole_model_motion_with_frame_blend_flags_and_initial_root_delta` | `game` 0055C6A0 | 194 | [player_2.c](../../src/game/player/player_2.c) | Its name says: bind primary whole model motion with frame blend flags and initial root delta |
| `actor_action_one_state2e_motion_gate_and_bd0_handshake_candidate` | `game` 00640E80 | 195 | [player_5.c](../../src/game/player/player_5.c) | Its name says: actor action one state2e motion gate and bd0 handshake |
| `tick_actor_saved_transform_restore_sequence_candidate` | `game` 005F4380 | 197 | [commands_3.c](../../src/game/player/commands/commands_3.c) | As in the other game: Restore sequence of an actor that goes back to its saved pose: puts it at the saved position and yaw, waits five frames, then waits until the floor under it is within 20 units ... |
| `configure_actor_motion_with_node_layout_admission_candidate` | `game` 005A17B0 | 200 | [player_13.c](../../src/game/player/player_13.c) | Its name says: configure actor motion with node layout admission |
| `align_action30_pose_to_saved_goal_plus_motion_delta_then_complete_event` | `game` 0055A100 | 205 | [player_6.c](../../src/game/player/player_6.c) | As in the other game: Action 0x30 of an actor: walks it to a saved goal position and yaw (the goal moved on by the first motion's travel) over 10 or 20 frames, then plays out the motion and returns ... |
| `align_and_interpolate_ab9_pair_entry_motion_then_enter_state89_candidate` | `game` 005FA230 | 214 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Its name says: align and interpolate ab9 pair entry motion then enter state89 |
| `blend_six_face_matrix_banks_and_rebuild_basis_candidate` | `game` 0064AD80 | 217 | [player_f1.c](../../src/game/player/player_f1.c) | Its name says: blend six face matrix banks and rebuild basis |
| `initialize_actor_61c3e0_channels_surface_basis_and_saved_activation_candidate` | `game` 005EB300 | 221 | [player_3.c](../../src/game/player/player_3.c) | Its name says: initialize actor 61c3e0 channels surface basis and saved activation |
| `service_action_five_secondary_one_two_metric_and_extended_recovery_states` | `game` 00563AE0 | 225 | [struggle.c](../../src/game/player/struggle/struggle.c) | Its name says: service action five secondary one two metric and extended recovery states |
| `Char_PlaceHandItem` | `game` 006313A0 | 231 | [draft](../../src/game/player/player.c#L2922) | Puts the item in o's hand on bone bone (15: the left hand, mirrored): its matrix from the bone's, turned and moved as the weapon table says for the character |
| `func_005EA8B0` | `game` 005EA8B0 | 233 | [player.c](../../src/game/player/player.c) | Called by dispatch\_twenty\_three\_active\_entity\_category\_callbacks\_candidate. Calls request\_actor\_sound\_on\_primary\_animation\_frame\_crossing\_candidate |
| `transition_substates_0f_10_34_from_selector_gates_candidate` | `game` 0061E460 | 233 | [movement_2.c](../../src/game/player/movement/movement_2.c) | Its name says: transition substates 0f 10 34 from selector gates |
| `update_actor_6cf0c0_alignment_contacts_state_and_root_motion_candidate` | `game` 0069CA50 | 235 | [player_25_f1.c](../../src/game/player/player_25_f1.c) | Its name says: update actor 6cf0c0 alignment contacts state and root motion |
| `dispatch_actor_61c3e0_root_with_surface_modes_and_collision_admission_candidate` | `game` 005EAF10 | 252 | [player_3.c](../../src/game/player/player_3.c) | Its name says: dispatch actor 61c3e0 root with surface modes and collision admission |
| `func_005FED60` | `game` 005FED60 | 252 | [push_and_scripted_2.c](../../src/game/player/push_and_scripted/push_and_scripted_2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_animation\_track\_flags\_82 |
| `actor_action_one_states43_66_offset_motion2021_recovery_candidate` | `game` 006407B0 | 253 | [player_5.c](../../src/game/player/player_5.c) | Its name says: actor action one states43 66 offset motion2021 recovery |
| `actor_action_three_primary_dispatch` | `game` 00563270 | 254 | [struggle_3.c](../../src/game/player/struggle/struggle_3.c) | Its name says: actor action three primary dispatch |
| `create_traced_surface_mark_with_forward_and_downward_fallback_candidate` | `game` 005419D0 | 255 | [player_29_f1.c](../../src/game/player/player_29_f1.c) | Its name says: create traced surface mark with forward and downward fallback |
| `service_partner_statesa3_throughac_with_link_phase_and_recovery_candidate` | `game` 005FC940 | 258 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Its name says: service partner statesa3 throughac with link phase and recovery |
| `Net_RecvFlagMsg` | `game` 0064C130 | 258 | [draft](../../src/game/player/player_5.c#L1347) | A flag message from another player (online): 0 an event flag, 1 a flag word, 2 / 3 a mark taken or given back (the server's word on it when we're it, is\_session\_up), 4 several flag words' values, 5 ... |
| `actor_action_one_state3a_contact_bounded_root_compensation_candidate` | `game` 00646150 | 261 | [player_5.c](../../src/game/player/player_5.c) | Its name says: actor action one state3a contact bounded root compensation |
| `func_0063F820` | `game` 0063F820 | 264 | [player_3.c](../../src/game/player/player_3.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `Char_UpdateHangingBones` | `game` 005EA470 | 269 | [draft](../../src/game/player/player.c#L1311) | Cindy's hanging bones (kind 7 in her first costume): two pairs, each hung from two points on bones 0 and 2 toward the matching points on the other one, and kept out of the capsules between bones 0-1 ... |
| `func_00601530` | `game` 00601530 | 275 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Called by func\_005FBF80. Calls Char\_GetLinked |
| `align_states13_47_and_interpolate_motion_offset_endpoint_candidate` | `game` 005FE8F0 | 283 | [push_and_scripted_2.c](../../src/game/player/push_and_scripted/push_and_scripted_2.c) | Its name says: align states13 47 and interpolate motion offset endpoint |
| `actor_action_one_states35_5e_63_height_cycles_and_exit_candidate` | `game` 00641A90 | 285 | [player_5.c](../../src/game/player/player_5.c) | Its name says: actor action one states35 5e 63 height cycles and exit |
| `actor_action_one_state5f_anchor_motion_and_model_root_compensation_candidate` | `game` 0063D300 | 290 | [player_5.c](../../src/game/player/player_5.c) | Its name says: actor action one state5f anchor motion and model root compensation |
| `tick_actor_route_endpoint_and_room_transfer_sequence_candidate` | `game` 005F46A0 | 292 | [draft](../../src/game/player/commands/commands_f1.c#L37) | Its name says: tick actor route endpoint and room transfer sequence |
| `actor_action_one_state1a_align_motion204a_and_external_gate_candidate` | `game` 0063D7A0 | 299 | [player_2.c](../../src/game/player/player_2.c) | Its name says: actor action one state1a align motion204a and external gate |
| `func_00655B10` | `game` 00655B10 | 304 | [player_4.c](../../src/game/player/player_4.c) | Calls Thing\_GetPlayerDistance, decrement\_actor\_c2e\_timer, enqueue\_work\_pointer\_with\_tags2\_7 |
| `align_action30_offset_goal_wait_with_timeout_then_play_two_stage_exit_motion` | `game` 0055A440 | 307 | [player_6.c](../../src/game/player/player_6.c) | Its name says: align action30 offset goal wait with timeout then play two stage exit motion |
| `Char_TiltToGround` | `game` 00633D80 | 309 | [draft](../../src/game/player/player.c#L2243) | Tilts o to the ground under it (when 0x548 bit 0 is on; players and NPCs start it when 0xBA0 bit 3 is set): three floor heights around it give the slope, and the matrix is blended toward it by unkB90 ... |
| `evaluate_timeline_pose_as_single_key_or_quadratic_position_and_degree_angles` | `game` 005412D0 | 316 | [player_29_f1.c](../../src/game/player/player_29_f1.c) | Its name says: evaluate timeline pose as single key or quadratic position and degree angles |
| `Char_SlideToDoorSpot` | `game` 0063BCB0 | 319 | [draft](../../src/game/player/player.c#L4949) | (Char\_StepToDoorSpot's how 1, or when 0xBA0 & 0x80) Getting to a door's spot by sliding there: near enough (40) in 8 / 16 frames with the door's motion (0xF0), else walking the start motion's frames ... |
| `func_0069C4C0` | `game` 0069C4C0 | 319 | [player_3.c](../../src/game/player/player_3.c) | Called by dispatch\_record\_relocation\_queries\_when\_auxiliary\_gate\_zero\_candidate. Calls remove\_first\_room\_unowned\_resource\_3200\_if\_nonzero\_slot\_candidate, reject\_room\_1b\_or\_nonvariant\_two\_room20, ... |
| `Char_StepNetPush` | `game` 00632DC0 | 321 | [draft](../../src/game/player/player.c#L2781) | (Online) another player's push (0xD80 a frame for 0xD90 frames, ending at 0xD74 facing 0xD8C), while standing or walking: 2 while it lasts, 1 on its last frame, 0 when there's none (out of those ... |
| `Char_GetTurnSpeed` | `game` 0062DBC0 | 330 | [draft](../../src/game/player/player.c#L3748) | How fast the character turns this frame (0x10000 a turn): by its action, condition and weapon, doubled at 30 fps; while aiming (0xBA0 & 0x2000) scaled by how far it has to turn |
| `actor_action_one_state67_align_wait_and_consume_root_distance_candidate` | `game` 00645C10 | 333 | [player_5.c](../../src/game/player/player_5.c) | Its name says: actor action one state67 align wait and consume root distance |
| `actor_action_two_secondary_resource_animation_candidate` | `game` 00646570 | 345 | [player_5.c](../../src/game/player/player_5.c) | Its name says: actor action two secondary resource animation |
| `func_0063F060` | `game` 0063F060 | 347 | [player_2.c](../../src/game/player/player_2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, set\_actor\_flag\_10000\_and\_local\_status\_byte\_on\_authority\_candidate |
| `tick_action_four_zero_health_motion_then_gauge_dependent_recovery_or_terminal_state_candidate` | `game` 00599D80 | 350 | [hurt.c](../../src/game/player/hurt/hurt.c) | Its name says: tick action four zero health motion then gauge dependent recovery or terminal state |
| `Coll_SphereCapsule` | `game` 005E9EE0 | 353 | [draft](../../src/game/player/player.c#L1201) | Whether a sphere at p of radius r touches capsule c; if so out is where p is pushed out to (c's radius from its axis, or from the end it is past) |
| `run_state60_flagged_motion_recovery_timer_and_directional_finish_candidate` | `game` 005FF150 | 376 | [push_and_scripted_2.c](../../src/game/player/push_and_scripted/push_and_scripted_2.c) | Its name says: run state60 flagged motion recovery timer and directional finish |
| `Char_StepDoor` | `game` 0063CAD0 | 376 | [draft](../../src/game/player/player.c#L4669) | Going through a door (collision\_proxy\_classify\_kind\_zero\_room\_mask\_contact\_and\_publish\_target\_candidate set it up): (0) stands where it should, (1-3) Char\_StepToDoorSpot until (4) the door motion ... |
| `instantiate_table_driven_render_effect_or_delayed_effect_spawner` | `game` 00650200 | 382 | [player_31_f1.c](../../src/game/player/player_31_f1.c) | Its name says: instantiate table driven render effect or delayed effect spawner |
| `func_005595F0` | `game` 005595F0 | 383 | [player_7.c](../../src/game/player/player_7.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_005FBF80` | `game` 005FBF80 | 395 | [draft](../../src/game/player/push_and_scripted/push_and_scripted_7_f1.c#L35) | Keeps two characters in a paired action together: ends it when the partner leaves, otherwise plays both motions |
| `func_0063FED0` | `game` 0063FED0 | 428 | [player_3.c](../../src/game/player/player_3.c) | Calls Char\_TakeMotionChange, refresh\_actor\_b9b\_class\_from\_flags\_and\_percentage\_candidate, Char\_SaveStart |
| `Face_UpdateEyes` | `game` 005E9600 | 444 | [draft](../../src/game/player/player.c#L1029) | Turns face n's eyes: each bone of each eye toward a point ahead of the head, pulled by its motion and drifting (0xE58), within its limits |
| `tick_secondary_three_surface_selected_fall_land_or_model_sink_sequence_candidate` | `game` 00597DD0 | 455 | [draft](../../src/game/player/hurt/hurt_f1.c#L42) | Runs a character's drop onto a surface: it looks at the floor under it to choose a fall, a landing or a sinking motion, plays it, and ends with the character knocked down |
| `func_005FD920` | `game` 005FD920 | 499 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `tick_secondary_three_ballistic_response_using_parameter_rows_two_and_three_candidate` | `game` 005990B0 | 517 | [hurt.c](../../src/game/player/hurt/hurt.c) | Its name says: tick secondary three ballistic response using parameter rows two and three |
| `Char_StepPickUp` | `game` 0063B470 | 526 | [draft](../../src/game/player/player.c#L4408) | Action 1/0x16: picking up item unkC7A (Char\_StartPickUp): (0-2) the motion for its height (or a carried one's), (3) until the frame it's taken, then asks for it (online: the server answers in unkB34, ... |
| `enter_reciprocal_actor_pair_control_with_alignment_and_dual_motion_candidate` | `game` 005FB660 | 581 | [push_and_scripted_5_f1.c](../../src/game/player/push_and_scripted/push_and_scripted_5_f1.c) | Its name says: enter reciprocal actor pair control with alignment and dual motion |
| `Char_StepToDoorSpot` | `game` 0063C1B0 | 583 | [draft](../../src/game/player/player.c#L4772) | Getting o to the spot (unkC34) and heading (unkC4C) before a door's motion (how: 0 walking, 1 ..., 2 / 3 other motions): turning on the spot if it's near (0xF2: in unk12 frames), else turning towards ... |
| `serialize_actor_state_message_candidate` | `game` 0064C620 | 585 | [draft](../../src/game/player/player_6.c#L572) | Its name says: serialize actor state message |
| `func_00596850` | `game` 00596850 | 687 | [hurt_5.c](../../src/game/player/hurt/hurt_5.c) | Called by actor\_action\_three\_secondary\_dispatch, secondary\_three\_response\_alias\_to\_directional\_ballistic\_handler\_candidate, ... |
| `rebuild_target_distance_bearing_admission_caches_and_sorted_lists_candidate` | `game` 006A3B60 | 711 | [draft](../../src/game/player/player_11.c#L484) | Its name says: rebuild target distance bearing admission caches and sorted lists |
| `select_actor_numeric_locomotion_substate_from_target_delta_candidate` | `game` 006321D0 | 746 | [player.c](../../src/game/player/player.c) | Its name says: select actor numeric locomotion substate from target delta |
| `route_reciprocal_related_actor_control_states98_througha1_b5_dd_candidate` | `game` 005F61C0 | 762 | [commands.c](../../src/game/player/commands/commands.c) | Its name says: route reciprocal related actor control states98 througha1 b5 dd |
| `Char_UpdateHeadLook` | `game` 0062F9B0 | 905 | [draft](../../src/game/player/player.c#L507) | Where the head looks (mode, from the caller; forced to 0 while hurt (0xBA0 0x8038), and on motions with 0x211 bits 0x18 it is taken as already done): 0 back to the motion's own turn, 1 at the nearest ... |
| `actor_action_one_state40_explicit_resource_pair_transition_candidate` | `game` 00643B50 | 991 | [player_27_f1.c](../../src/game/player/player_27_f1.c) | Its name says: actor action one state40 explicit resource pair transition |
| `func_0064D140` | `game` 0064D140 | 1,159 | [player_3.c](../../src/game/player/player_3.c) | Calls construct\_up\_to\_three\_parent\_bound\_resource21\_effect\_variants\_in\_scenario18, get\_actor\_d90\_unsigned\_halfword, set\_actor\_d90\_target\_xyz |
| `actor_action_one_states38_3e_3f_resource_quantity_transition_candidate` | `game` 00642780 | 1,268 | [player_27_f1.c](../../src/game/player/player_27_f1.c) | Its name says: actor action one states38 3e 3f resource quantity transition |
| `request_auxiliary_actor_animation_sound_schedule_by_primary_motion` | `game` 00653870 | 2,213 | [draft](../../src/game/player/player_13.c#L37) | Kind 1's sounds (steps and the like) on frames of its motions; 0xD7D picks the other set |

## Game: rooms

Collision, room objects and lighting.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `filter_collision_record_by_type_masks` | `game` 005E6050 | 97 | [draft](../../src/game/rooms/collision/collision.c#L181) | Whether triangle t counts: its kind (low byte) is one of the bits of want's low half, its flags (high half) meet want's, it isn't one of skip's kinds or flags nor switched off (D\_003938A8.unk40[0]), ... |
| `select_actor_weapon_wmd_channel_set_and_reset_curve_completion_candidate` | `game` 00682090 | 103 | [lights.c](../../src/game/rooms/lights/lights.c) | Its name says: select actor weapon wmd channel set and reset curve completion |
| `tick_variant_e_actor_and_dispatch_primary_action_candidate` | `game` 005AFE80 | 120 | [rooms_2.c](../../src/game/rooms/rooms_2.c) | Its name says: tick variant e actor and dispatch primary action |
| `commit_admitted_scene_program_terminal_first_segment_matrix_candidate` | `game` 00683A80 | 131 | [draft](../../src/game/rooms/rooms_3.c#L511) | Starts switch n (when the room has it) as its zone says |
| `classify_segment_plane_crossing` | `game` 005E55D0 | 133 | [draft](../../src/game/rooms/collision/collision.c#L532) | Where sweep s crosses the plane through p with normal n (out): 1 when it starts behind it and ends in front, 2 the other way round; 0 when it doesn't cross (or stays on it) |
| `sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate` | `game` 005CD130 | 143 | [rooms_5.c](../../src/game/rooms/rooms_5.c) | Its name says: sample route point with random xz jitter and endpoint result |
| `func_005E8180` | `game` 005E8180 | 163 | [draft](../../src/game/rooms/collision/collision.c#L735) | The push off wall touch i for sweep s, into out (1; 0 when there is none): a face's out along its normal from the touch, an edge's away from the edge point; either as far as the sphere's centre then ... |
| `evaluate_scene_slot_first_curve_segment_into_matrix_without_advancement_candidate` | `game` 00682CC0 | 192 | [draft](../../src/game/rooms/rooms_10_f1.c#L371) | Sets a scene slot's pose from the first segment of its curve at the job's time, without stepping the job: the slot's saved matrix is turned, slid or lifted by the curve's value according to the mode |
| `tick_actor_variant_local_z_curve_matrix_task_and_cleanup_candidate_006841A0` | `game` 006841A0 | 211 | [draft](../../src/game/rooms/rooms_10_f1.c#L201) | Moves the second matrix of an actor's model slot sideways (along its own z) by the actor variant's keyframed curve, requesting the sounds of the curve's schedule as the frames pass; at the end the ... |
| `initialize_variant_e_actor_motion_flags_and_surface_state_candidate` | `game` 005B0060 | 233 | [rooms_2.c](../../src/game/rooms/rooms_2.c) | Its name says: initialize variant e actor motion flags and surface state |
| `test_room_grid_object_direction_against_padded_static_mask_and_cell_owners_candidate` | `game` 0067D190 | 256 | [draft](../../src/game/rooms/objects/objects_10_f1.c#L111) | Its name says: test room grid object direction against padded static mask and cell owners |
| `service_record_route_substates_waits_point_progress_and_pose_transitions` | `game` 005A07C0 | 257 | [rooms_2.c](../../src/game/rooms/rooms_2.c) | Its name says: service record route substates waits point progress and pose transitions |
| `admit_actor_scene_slot_and_choose_interaction_matrix_program_candidate` | `game` 00682FC0 | 257 | [draft](../../src/game/rooms/rooms_f1.c#L138) | Its name says: admit actor scene slot and choose interaction matrix program |
| `select_top_two_eligible_lights` | `game` 00680EF0 | 274 | [draft](../../src/game/rooms/lights/lights.c#L586) | The two strongest lights of the second set at p (of the group, or any with 0) become the characters' other two lights (Scene b[1], b[2]); kind 0 lights over D\_00239CE0 count 0.5, kind 4 1, kind 2 ... |
| `advance_record_route_work_phase_and_select_next_segment_candidate` | `game` 006A23D0 | 289 | [rooms_4.c](../../src/game/rooms/rooms_4.c) | Its name says: advance record route work phase and select next segment |
| `tick_scene_slot_matrix_curve_and_scheduled_position_sound_candidate` | `game` 00682810 | 297 | [draft](../../src/game/rooms/rooms_3.c#L365) | Runs switch i's animation: its matrix is its model's, turned or moved by the keyframed value as its kind (unkA) says, once or twice a frame (D\_00306590.unkC) |
| `func_0067ED70` | `game` 0067ED70 | 325 | [draft](../../src/game/rooms/lights/lights.c#L78) | Called by func\_005BA390 |
| `query_swept_sphere_grid_and_collect_contacts_candidate` | `game` 005E63E0 | 427 | [draft](../../src/game/rooms/collision/collision.c#L396) | A sphere of radius r moving from from to to against the walls (the triangles of the four cells round to, then the objects' own) that filter\_collision\_record\_by\_type\_masks says count for want, skip ... |
| `interpolate_cutscene_light_position_colors_radius_and_mirror_kind_two_candidate` | `game` 00681820 | 473 | [draft](../../src/game/rooms/lights/lights_5_f1.c#L103) | Moves a cutscene light's work on by one frame: between its key and the next one (position by a curve, colours, radius and the last value in even steps), or fixed to the key when it is the last |
| `func_005E6A90` | `game` 005E6A90 | 507 | [draft](../../src/game/rooms/collision/collision.c#L614) | Whether sweep s touches triangle t (from its front): noted in D\_0070EE50 on (the plane at the sphere, or where the move crosses it; then the nearest point of an edge when that isn't in the triangle) |
| `func_005E7280` | `game` 005E7280 | 959 | [draft](../../src/game/rooms/collision/collision.c#L859) | Turns this frame's wall touches (D\_0070EE50 on) into one push for sweep s, added to push (no longer than D\_00239E70 of the move): faces each push; edges only when no face already covers them (the ... |

## Game: scripts

The scripts that run a room's events.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `script_op_flag_from_type12_region_entity_scan_candidate` | `game` 00662490 | 93 | [scripts.c](../../src/game/scripts/scripts.c) | Its name says: script op flag from type12 region entity scan |
| `func_006616D0` | `game` 006616D0 | 95 | [scripts_12_f1.c](../../src/game/scripts/scripts_12_f1.c) | Calls Char\_IsOutOfGame, Script\_SkipFalseIf |
| `func_006D3DD0` | `game` 006D3DD0 | 106 | [scripts_f1.c](../../src/game/scripts/scripts_f1.c) | Called by func\_006D2160. Calls func\_006D4380 |
| `script_op_arm_type33_records_in_two_pools` | `game` 00661F20 | 109 | [scripts_f1.c](../../src/game/scripts/scripts_f1.c) | Its name says: script op arm type33 records in two pools |
| `script_op_remap_absent_actor_and_object_ids_candidate` | `game` 0065DC70 | 110 | [scripts.c](../../src/game/scripts/scripts.c) | Its name says: script op remap absent actor and object ids |
| `func_006D4480` | `game` 006D4480 | 112 | [scripts_2.c](../../src/game/scripts/scripts_2.c) | Called by func\_006CFD10. Calls apply\_three\_signed\_angles\_to\_selected\_model\_node\_matrix40 |
| `script_op_room_event_flag_trigger_candidate` | `game` 0065E1B0 | 125 | [scripts_2.c](../../src/game/scripts/scripts_2.c) | Its name says: script op room event flag trigger |
| `func_006D0150` | `game` 006D0150 | 132 | [scripts_11_f1.c](../../src/game/scripts/scripts_11_f1.c) | Calls find\_first\_active\_player\_index\_from\_actor\_bb6\_slot\_list\_candidate, func\_006D36F0, func\_006D3980 |
| `func_006D0840` | `game` 006D0840 | 141 | [scripts_2.c](../../src/game/scripts/scripts_2.c) | Called by func\_006D03B0, func\_006D11C0, func\_006D2160. Calls test\_actor\_room\_owner\_authority\_when\_session\_submode\_requires\_it\_candidate, func\_00604690 |
| `script_op_draw_eight_digit_tick_timer_candidate` | `game` 00660C40 | 146 | [scripts_2.c](../../src/game/scripts/scripts_2.c) | Its name says: script op draw eight digit tick timer |
| `func_006D3B60` | `game` 006D3B60 | 155 | [scripts_f1.c](../../src/game/scripts/scripts_f1.c) | Called by func\_006D03B0, func\_006D1150. Calls or\_primary\_animation\_track\_flags\_82, func\_006D4380, func\_006D2B30 |
| `func_006D4070` | `game` 006D4070 | 174 | [scripts_7.c](../../src/game/scripts/scripts_7.c) | Called by func\_006CFD10. Calls test\_actor\_room\_owner\_authority\_when\_session\_submode\_requires\_it\_candidate, sample\_difficulty\_selector\_timer\_scale\_by\_actor\_parameter\_and\_global\_factor\_candidate, ... |
| `func_006CCEE0` | `game` 006CCEE0 | 179 | [draft](../../src/game/scripts/scripts_3.c#L145) | Called by Script\_RunThread. Calls interpret\_context\_filtered\_room\_script |
| `script_op_scenario1c_reassign_type1b_room_candidate` | `game` 006626A0 | 185 | [draft](../../src/game/scripts/scripts_13_f1.c#L69) | In scenario 0x1C, moves the type 0x1B enemy set named by the script op to the room a living player is in, unless two such sets already stand there, and marks the players that are out of game for that ... |
| `func_006CFD10` | `game` 006CFD10 | 197 | [scripts_17_f1.c](../../src/game/scripts/scripts_17_f1.c) | Called by func\_006BE760. Calls Thing\_GetPlayerDistance, decrement\_actor\_c2e\_timer, periodically\_spawn\_effect80\_near\_random\_actor\_node\_candidate |
| `func_006D1530` | `game` 006D1530 | 210 | [scripts_12_f1.c](../../src/game/scripts/scripts_12_f1.c) | Calls tick\_actor\_animation\_tracks\_candidate, spawn\_effect\_by\_id\_palette\_with\_optional\_vector\_and\_counter\_candidate, func\_006D36F0 |
| `func_006D0D40` | `game` 006D0D40 | 260 | [scripts_11_f1.c](../../src/game/scripts/scripts_11_f1.c) | Calls Thing\_PickTarget, Nav\_NeighbourToward, tick\_actor\_animation\_tracks\_candidate |
| `func_006D2160` | `game` 006D2160 | 269 | [scripts_f1.c](../../src/game/scripts/scripts_f1.c) | Calls Thing\_IsInView, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, or\_primary\_animation\_track\_flags\_82 |
| `func_006D03B0` | `game` 006D03B0 | 289 | [scripts_2.c](../../src/game/scripts/scripts_2.c) | Calls Thing\_PickTarget, or\_primary\_animation\_track\_flags\_82, tick\_actor\_animation\_tracks\_candidate |
| `func_006D25A0` | `game` 006D25A0 | 354 | [scripts_f1.c](../../src/game/scripts/scripts_f1.c) | Calls Thing\_IsInView, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, or\_primary\_animation\_track\_flags\_82 |
| `func_006D2C90` | `game` 006D2C90 | 417 | [scripts_2.c](../../src/game/scripts/scripts_2.c) | Calls tick\_actor\_animation\_tracks\_candidate, crossing\_gated\_actor\_audio\_variant\_with\_global\_parity\_or\_rng\_candidate, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks |
| `func_006D1880` | `game` 006D1880 | 464 | [scripts_12_f1.c](../../src/game/scripts/scripts_12_f1.c) | Calls tick\_actor\_animation\_tracks\_candidate, crossing\_gated\_actor\_audio\_variant\_with\_global\_parity\_or\_rng\_candidate, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks |

## Game: sound

Sound effects.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `emit_random_sound_below_height` | `game` 005D3810 | 93 | [draft](../../src/game/sound/sound_f1.c#L100) | Follows an actor of the effect's kind and, every 30 frames while the actor is below height -199, plays one of two sounds at its position; ends when no such actor exists |
| `initialize_static_model_work_quad_and_enqueue_tagged_followup_candidate` | `game` 00601D10 | 109 | [sound.c](../../src/game/sound/sound.c) | Its name says: initialize static model work quad and enqueue tagged followup |
| `func_005D3990` | `game` 005D3990 | 160 | [sound_f1.c](../../src/game/sound/sound_f1.c) | Calls bind\_model\_slot\_to\_external\_pose\_and\_copy\_current\_pose, unbind\_model\_slot\_and\_clear\_external\_pose\_pointer, func\_005436F0 |
| `animate_x_rotation_child_and_clear_two_parent_signal_halfwords_candidate` | `game` 005D3C10 | 161 | [sound_f1.c](../../src/game/sound/sound_f1.c) | Its name says: animate x rotation child and clear two parent signal halfwords |

## Game: talk

Spoken lines and when they are said.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `tick_four_mode_axis_rotation_curve_task_with_packed_sound_and_commit_candidate` | `game` 00684600 | 201 | [draft](../../src/game/talk/speech/speech_5_f1.c#L201) | Its name says: tick four mode axis rotation curve task with packed sound and commit |
| `Speech_Update` | `game` 00687420 | 405 | [draft](../../src/game/talk/speech/speech.c#L1027) | Plays speech s on channel ch (0 ours, 1 the other's): fades in each line of its text, shows it letter by letter (some letters garbled when the speaker's unkDB8 is set), holds it, fades it out, and ... |

## Game: weapons

Weapons and ammunition: a character aiming, firing, firing again and putting the weapon away.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Char_StepBurstFire` | `game` 006493D0 | 214 | [the other game's C](../../src/game/weapons/aiming_and_firing.c#L1140) | Fires a weapon that keeps going while loaded: up to three volleys, then back to aiming |

## Engine: controllers and keyboard

Controllers, vibration and USB keyboards.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `advance_vibration_pattern` | `main` 001B8F90 | 49 | [draft](../../src/engine/controllers_and_keyboard/vibe.c#L80) | Counts the current step down and sends the next step's motor bytes when it ends; stops the pattern after its last step |
| `func_001AF820` | `main` 001AF820 | 156 | [draft](../../src/engine/controllers_and_keyboard/ctrl.c#L143) | Updates every player's controller from the pad input, clearing the ones that are not connected |
| `decode_controller_packet` | `main` 001A5600 | 205 | [draft](../../src/engine/controllers_and_keyboard/padread.c#L290) | This frame's buttons and sticks for a port |
| `service_input_device_init` | `main` 001A5C20 | 521 | [draft](../../src/engine/controllers_and_keyboard/padread.c#L173) | Read a socket: connect, read the button profile once, then the buttons and sticks every frame |

## Engine: drawing

Setting up the screen and sending things to be drawn, the in-game scene among them.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `build_orthonormal_basis_from_xy_inputs_candidate` | `main` 00190F50 | 54 | [draft](../../src/engine/drawing/projection.c#L288) | Row 0 is a normalised, row 2 the normalised cross product of a and b, row 1 completes the basis |
| `build_orthonormal_basis_from_xz_inputs_candidate` | `main` 00191030 | 54 | [projection.c](../../src/engine/drawing/projection.c) | Its name says: build orthonormal basis from xz inputs |
| `build_orthonormal_basis_from_yz_inputs_candidate` | `main` 00191110 | 54 | [draft](../../src/engine/drawing/projection.c#L384) | Row 1 is a normalised, row 0 the normalised cross product of a and b, row 2 completes the basis |
| `build_orthonormal_basis_from_zy_inputs_candidate` | `main` 001911F0 | 54 | [draft](../../src/engine/drawing/projection.c#L335) | Row 2 is b normalised, row 0 the normalised cross product of a and b, row 1 completes the basis |
| `func_00345480` | `submain` 00345480 | 103 | [draft](../../src/engine/drawing/ingame.c#L140) | The camera's defaults |
| `func_003424B0` | `submain` 003424B0 | 140 | [draft](../../src/engine/drawing/ingame.c#L384) | Draws an item thing: its bones (into world matrices from the room's object model's poses), then its model part |
| `func_00343340` | `submain` 00343340 | 169 | [draft](../../src/engine/drawing/ingame.c#L1482) | Calls flmatInit, flmatScaleFactor33, reset\_world\_matrix |
| `flPS2DmaInterrupt` | `main` 0018CC10 | 191 | [draft](../../src/engine/drawing/dmaq.c#L205) | Handles the DMA channel's interrupt and starts the next queued list |
| `func_00341EB0` | `submain` 00341EB0 | 200 | [draft](../../src/engine/drawing/ingame.c#L646) | Draws one object by its kind: players and NPCs and enemies through their model parts (with their lights), the room and items through their own routines |
| `func_00341B80` | `submain` 00341B80 | 204 | [draft](../../src/engine/drawing/ingame.c#L238) | Calls initialize\_render\_state\_if\_flag\_clear, memset, flSetRenderState |
| `func_001BA180` | `main` 001BA180 | 240 | [draft](../../src/engine/drawing/fade.c#L450) | The backdrop's colour: blended toward the next kind-2 action's by the time between them |
| `func_00348880` | `submain` 00348880 | 326 | [ingame.c](../../src/engine/drawing/ingame.c) | Called by func\_003479E0 |
| `func_003435F0` | `submain` 003435F0 | 520 | [draft](../../src/engine/drawing/ingame.c#L468) | Draws a model: each shown part with its materials and render state, or queued for sorted drawing (anim's alpha and glow parts), the env-mapped ones with their matrix; extra(obj, part) after each |
| `func_00342740` | `submain` 00342740 | 570 | [draft](../../src/engine/drawing/ingame.c#L1590) | Called by func\_00343330. Calls reset\_world\_matrix, flmatInit, flSetRenderState |
| `func_00347D60` | `submain` 00347D60 | 581 | [ingame.c](../../src/engine/drawing/ingame.c) | Called by draw\_drop\_shadow. Calls sceVu0MulMatrix, sceVu0ApplyMatrix, sceVu0InnerProduct |
| `func_00345E50` | `submain` 00345E50 | 621 | [ingame.c](../../src/engine/drawing/ingame.c) | Calls truncate\_float, memcpy, flmatInit |

## Engine: files and disc

Reading files from the disc and the hard drive.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `load_nbd_bundle_by_name` | `main` 001A9DA0 | 145 | [draft](../../src/engine/files_and_disc/nbd_loading.c#L275) | Loads the NBD bundle NAME.NBD (from the room archive with flag 0x10000, else from COMMON\ in ROMDATA.AFS), or with no name the bundle of entry id, then takes in its textures and model |

## Engine: maths

Angles, vectors and matrices.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_00346CD0` | `submain` 00346CD0 | 65 | [draft](../../src/engine/maths/geom.c#L50) | Called by func\_00346DE0, func\_00346E40. Calls flArcTan2, flConvertRtoS, func\_00341860 |

## Engine: memory cards

Saving to and loading from memory cards.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `draw_card_message` | `main` 001C3150 | 168 | [draft](../../src/engine/memory_cards/save_screens.c#L1953) | Draws the current message |

## Engine: models and animation

3D models and how they move.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `flPS2ClayRetouchMaterialTag_sub` | `main` 0018BB50 | 62 | [draft](../../src/engine/models_and_animation/mesh_packets.c#L950) | Moves a group's chains after its memory moved: each NEXT tag's address follows the new base |
| `load_paired_data_files` | `main` 001D15D0 | 95 | [draft](../../src/engine/models_and_animation/charload.c#L549) | Its name says: load paired data files |
| `construct_sparse_motion_rows` | `main` 001D4880 | 157 | [draft](../../src/engine/models_and_animation/motionload.c#L114) | Reads a roster file's motion groups and builds the table of motion rows in a motion set |
| `flPS2GetClaySize` | `main` 00189A40 | 197 | [draft](../../src/engine/models_and_animation/mesh_packets.c#L259) | The mesh's primitives batched for the group's VU1 program: the counts, the materials used and the packet memory (its size and layout) for them |
| `flExecuteClay` | `main` 0018BC50 | 198 | [draft](../../src/engine/models_and_animation/mesh_packets.c#L997) | Draws packet group n (1-based): its matrices (rebuilt when the drawing flags changed, copied or rebuilt when the group keeps none), its textures, then its VU1 program's packets, queued for DMA (the ... |
| `precompute_rooted_skeleton_matrices` | `main` 001D5DE0 | 203 | [draft](../../src/engine/models_and_animation/motionload.c#L480) | The room's door models (textures 0x1800-0x1FFF): for each skeleton root (door), its first bone, a number from the first unnumbered bone's scale, its position, and the world and pose matrices of its ... |
| `load_room_script_and_event_data` | `main` 001D3E40 | 233 | [draft](../../src/engine/models_and_animation/charload.c#L435) | Its name says: load room script and event data |
| `reconcile_mode1_asset_caches` | `main` 001D2DC0 | 268 | [draft](../../src/engine/models_and_animation/enemyload.c#L854) | Loads what the room's enemy groups need for the scenario and lets go of what they no longer do |
| `flPS2SetMaterialData` | `main` 0018AF90 | 381 | [draft](../../src/engine/models_and_animation/mesh_packets.c#L689) | A material's part of the group's packet: a DMA call of its chain (chain) after the material's registers and colours for the VU program (by matKind), ending in an MSCNT. |
| `ConvertModelMeshAMO_NormalModel` | `main` 001A34C0 | 389 | [draft](../../src/engine/models_and_animation/chunk.c#L1421) | Convert a mesh without vertex weights: primitives as ConvertModelMeshAMO\_WeightModel's (no type), vertices of position, normal, colour and (when the mesh has UVs) UV: 0x24 bytes, or 0x1C without UVs ... |
| `ConvertModelMeshAMO_WeightModel` | `main` 001A3AE0 | 430 | [draft](../../src/engine/models_and_animation/chunk.c#L1276) | Convert a mesh with vertex weights: its primitives to a u16 list, its vertices to MeshVertex (colours to bytes, weights to 0-255 over at most 4 bones, the strongest last one taking what the rounding ... |
| `Vu1_SelectProgram` | `main` 001983E0 | 448 | [draft](../../src/engine/models_and_animation/vu1_headers.c#L177) | The VU1 program for the group: by its drawing flags (the low 24 bits; none above) and its mesh (flags \| format: 0x21035/0x121035 plain, 0x221135/0x321135 with bone weights) |
| `flPS2ConvClayData` | `main` 00189D60 | 1,043 | [draft](../../src/engine/models_and_animation/mesh_packets.c#L377) | Build the group's packets: per material, a DMA chain of batches (UNPACK of a header and up to vp->bufSize bytes of vertices, then MSCNT), each vertex as the VU program wants it (position with the ADC ... |

## Engine: movies

Playing the movies (CRI Sofdec).

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `build_movie_sprite_packet` | `submain` 003490F0 | 174 | [draft](../../src/engine/movies/movie.c#L283) | The sprite packet: the picture at (x, y), w x h on screen |

## Engine: not sorted yet

Code whose place nobody has worked out yet.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_00340040` | `submain` 00340040 | 2 | a new file | Nothing known yet |

## Engine: pictures and textures

Pictures, textures and video memory.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `locate_tim2_first_mip_payload` | `main` 001A4E60 | 53 | [draft](../../src/engine/pictures_and_textures/tim2.c#L221) | The image of a mipmap level |
| `func_001CF620` | `main` 001CF620 | 98 | [draft](../../src/engine/pictures_and_textures/ipu.c#L99) | Loads picture id's file (D\_00234E60) into the work area and lays out the movie's buffers after it |

## Engine: sound

Sound effects and music.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `SdrSeReq` | `main` 001A67B0 | 72 | [draft](../../src/engine/sound/sdr.c#L305) | Its name says: SdrSeReq |
| `sdr_dmaadr_set` | `main` 001A6C70 | 73 | [draft](../../src/engine/sound/sdr.c#L746) | Its name says: sdr dmaadr set |
| `SdrSeChg` | `main` 001A69F0 | 78 | [draft](../../src/engine/sound/sdr.c#L361) | Its name says: SdrSeChg |
| `queue_sound_bank_transfers` | `main` 001AC250 | 103 | [draft](../../src/engine/sound/sebank.c#L367) | Its name says: queue sound bank transfers |
| `sending_req` | `main` 001A7A20 | 243 | [sdr.c](../../src/engine/sound/sdr.c) | Its name says: sending req |
| `merge_sound_bank_metadata` | `main` 001BCA40 | 938 | [draft](../../src/engine/sound/sebank.c#L1271) | Combines the headers of several sound banks into the single header of the merged bank |

## Engine: starting up

Starting the game, the options and running each frame.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `record_pool_reserve` | `main` 001B1AD0 | 69 | [draft](../../src/engine/starting_up/gamework.c#L92) | A part buffer of count entries for owner |
| `func_001AE160` | `main` 001AE160 | 76 | [draft](../../src/engine/starting_up/gameinit.c#L290) | Clears the game state and sets the starting flags of a new game |
| `flPS2DrawPreparation` | `main` 0019FEE0 | 103 | [draft](../../src/engine/starting_up/frame.c#L310) | Start the next frame: clear it (a full-screen sprite in the clear colour) and set the GS state |
| `decode_npc_set_file_to_spawns` | `main` 001D7720 | 159 | [draft](../../src/engine/starting_up/scenario.c#L324) | The room's NPC placements (r%03d.npc) |
| `refresh_spk_spm_resource_tables` | `main` 001D7320 | 222 | [draft](../../src/engine/starting_up/scenario.c#L582) | The room's speech data for the scene variant lookup\_scene\_auxiliary\_resource\_index picks: per character (and a shared one, slot 4) sp%02d%02d%02d.bin and spm...bin |
| `func_001B1E70` | `main` 001B1E70 | 308 | [draft](../../src/engine/starting_up/gamework.c#L173) | The enemy kinds (and their models) the room's enemy sets have now, for the two enemy groups: the lists before are kept in prev\*, and D\_0023BD84/5 say the group's table changed |

## Engine: text

Fonts and writing text on the screen.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `append_gs_image_upload_dma_packet` | `main` 001B56E0 | 94 | [draft](../../src/engine/text/font.c#L141) | GS packet: an image upload of w x h pixels from src to (dx, dy) in the buffer at dbp |
| `func_001B3DB0` | `main` 001B3DB0 | 159 | [draft](../../src/engine/text/font.c#L364) | Sets a second text list up for font `mode`, with its packet buffers in the space after the glyphs instead of the fixed ones |
| `append_preexpanded_text_bitmap_glyphs_with_horizontal_or_vertical_layout_candidate` | `main` 001B5C40 | 162 | [draft](../../src/engine/text/font.c#L1529) | Its name says: append preexpanded text bitmap glyphs with horizontal or vertical layout |

## Menus: character select

Character select: the lookups behind the select screen and the record pages.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_0034D9C0` | `submain` 0034D9C0 | 385 | [charsel.c](../../src/menus/character_select/charsel.c) | Called by func\_0034BBC0. Calls memset, are\_all\_items\_found, func\_0034DFD0 |
| `capture_game_state` | `submain` 0034E1C0 | 518 | [draft](../../src/menus/character_select/charsel.c#L1153) | Puts the whole game state into gSuspendedGame: the flags, the rooms' entry states and timers, the records, the first three players, the room's things, the enemies, the items, the doors and ... |

## Menus: collection

The Collection menu, its list screens and unlock flags.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `build_purchased_movie_groups` | `demo` 00555390 | 193 | [draft](../../src/menus/collection/collection_f1.c#L4254) | Its name says: build purchased movie groups |
| `step_brightness_screen` | `demo` 0054A100 | 322 | [draft](../../src/menus/collection/collection_f1.c#L1362) | The brightness screen: left and right (4, 8) set the brightness (two a step below 0x80 and from it, one above), shown as it goes; Circle (0x10) keeps it, 0x4000 resets it to 0x80 |
| `draw_collection_sixteen_entry_grid_with_lock_and_price_state` | `demo` 00555B30 | 473 | [draft](../../src/menus/collection/collection_f1.c#L4364) | The pictures list's page: sixteen cells (two rows of eight) from entry unk10, each with its picture (a lock until it is open), its number and its price, under the list's tabs, scroll bar and blinking ... |

## Menus: inventory map and files

The inventory screen, the item box, the map, the file reader and item messages.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `append_consecutive_item_icon_uploads` | `game` 006A71D0 | 64 | [draft](../../src/menus/inventory_map_and_files/files_and_map_17_f1.c#L65) | Adds the packets for a run of item icons to the item message, one after the other |
| `find_map_view_containing_room_with_height_layer_admission_candidate` | `game` 006A8860 | 66 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L646) | The floor of room at height y: the first whose parts include the room, among those of its group y is below the next one of; -1 if none |
| `func_006AA100` | `game` 006AA100 | 66 | [draft](../../src/menus/inventory_map_and_files/files_and_map_9_f1.c#L168) | Draws the item message window's three column backgrounds, then the chosen column's highlight, and updates the background's scrolling picture |
| `insert_or_replace_bounded_position_record_by_byte_id_candidate` | `game` 006B9A20 | 76 | [draft](../../src/menus/inventory_map_and_files/files_and_map_13_f1.c#L356) | Its name says: insert or replace bounded position record by byte id |
| `admit_map_room_and_mark_its_door_record_groups_candidate` | `game` 006AB300 | 89 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L735) | Marks room (and the map parts it shows) seen |
| `registered_ui_render_callback_acquire` | `game` 006B9450 | 89 | [draft](../../src/menus/inventory_map_and_files/files_and_map_21_f1.c#L80) | As in the other game: Draws the current item-window page once its four resources are loaded |
| `func_006A5A30` | `game` 006A5A30 | 92 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L254) | Loads the files screen's background (once, into VRAM) and the room's file texts after it, past the map in the map buffer: where they are, or 0 |
| `func_006AAE20` | `game` 006AAE20 | 103 | [files_and_map_f1.c](../../src/menus/inventory_map_and_files/files_and_map_f1.c) | Called by tick\_item\_message\_background\_and\_enqueue\_selected\_packet\_candidate. Calls func\_006AAB60, func\_006A9E20 |
| `tick_item_message_background_and_enqueue_selected_packet_candidate` | `game` 006A8A90 | 127 | [files_and_map_2.c](../../src/menus/inventory_map_and_files/files_and_map_2.c) | Its name says: tick item message background and enqueue selected packet |
| `func_006AE0F0` | `game` 006AE0F0 | 159 | [files_and_map_23_f1.c](../../src/menus/inventory_map_and_files/files_and_map_23_f1.c) | Called by func\_006B1D00. Calls func\_006ADE30 |
| `func_006ABD70` | `game` 006ABD70 | 165 | [files_and_map_f1.c](../../src/menus/inventory_map_and_files/files_and_map_f1.c) | Called by Msg\_ShowNext, run\_room\_transition\_step. Calls load\_loading\_message, set\_window\_text\_en, set\_window\_text\_jp |
| `func_006AAB60` | `game` 006AAB60 | 175 | [files_and_map_f1.c](../../src/menus/inventory_map_and_files/files_and_map_f1.c) | Called by func\_006AAE20. Calls func\_006AAA50 |
| `gameplay_ui_update_dispatch` | `game` 006AC510 | 175 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L1061) | Once a frame: the in-game menu (opened with its buttons when it is closed) |
| `func_006A9E20` | `game` 006A9E20 | 176 | [draft](../../src/menus/inventory_map_and_files/files_and_map_15_f1.c#L284) | Called by tick\_item\_message\_background\_and\_enqueue\_selected\_packet\_candidate, func\_006AA100, func\_006AA210. Calls append\_item\_message\_alpha\_mode\_state, append\_item\_message\_texture, ... |
| `func_006BA610` | `game` 006BA610 | 176 | [files_and_map_3.c](../../src/menus/inventory_map_and_files/files_and_map_3.c) | Called by gameplay\_ui\_update\_dispatch. Calls reset\_ui\_aux\_flags\_and\_callback, enable\_shared\_ui\_render\_callback\_once, func\_006AE930 |
| `append_item_icon_texture_upload_and_textured_sprite_packet_candidate` | `game` 006A8FA0 | 192 | [draft](../../src/menus/inventory_map_and_files/files_and_map_5.c#L142) | Its name says: append item icon texture upload and textured sprite packet |
| `initialize_map_texture_three_palettes` | `game` 006A69F0 | 219 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L493) | Sets the map module up from the opened map: its tables, its palettes (the second colour lit in the two other copies) and its two draw packets after them in p |
| `append_map_tile_sprite_packet_from_cached_uv_and_draw_state_candidate` | `game` 006A9620 | 220 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Its name says: append map tile sprite packet from cached uv and draw state |
| `func_006AEA40` | `game` 006AEA40 | 268 | [draft](../../src/menus/inventory_map_and_files/files_and_map_9_f1.c#L42) | Works out where the item menu's cursor sits on screen for list entry `entry` of player `player` and stores it, with the entry's double-width flag, in one of the menu's two cursor records (`second` ... |
| `func_006B4470` | `game` 006B4470 | 306 | [files_and_map_12_f1.c](../../src/menus/inventory_map_and_files/files_and_map_12_f1.c) | Called by func\_006B5B60. Calls draw\_local\_extra\_storage\_icon, func\_006B4400 |
| `func_006AD960` | `game` 006AD960 | 307 | [files_and_map_5.c](../../src/menus/inventory_map_and_files/files_and_map_5.c) | Called by func\_006AE420, func\_006AF010. Calls ItemSlot\_GetInfo, snapshot\_local\_actor\_thirty\_two\_storage, func\_006AAFC0 |
| `func_006A6140` | `game` 006A6140 | 311 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L291) | Sets the files screen's background up from its image file: 16 palettes after the image, two upload packets after them, and 32 sparks at random |
| `func_006AE420` | `game` 006AE420 | 314 | [files_and_map_13_f1.c](../../src/menus/inventory_map_and_files/files_and_map_13_f1.c) | Called by pickup\_confirmation\_ui\_service, GameState\_Playing, gameplay\_ui\_update\_dispatch. Calls reset\_ui\_aux\_flags\_and\_callback, start\_or\_extend\_actor\_stat\_notification\_candidate, ... |
| `func_006B5B60` | `game` 006B5B60 | 349 | [files_and_map_3.c](../../src/menus/inventory_map_and_files/files_and_map_3.c) | Called by func\_006B60E0. Calls draw\_counted\_ui\_atlas\_sprites\_or\_solid\_rectangles\_candidate, func\_006B4470 |
| `func_006AA210` | `game` 006AA210 | 417 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Called by tick\_item\_message\_background\_and\_enqueue\_selected\_packet\_candidate. Calls write\_item\_message\_background\_uv\_scroll, func\_006A9E20 |
| `func_006B4C70` | `game` 006B4C70 | 431 | [files_and_map_3.c](../../src/menus/inventory_map_and_files/files_and_map_3.c) | Called by func\_006B60E0. Calls test\_inventory\_primary\_modal\_action, test\_item\_detail\_shown, test\_numeric\_inventory\_content\_subset |
| `func_006A7360` | `game` 006A7360 | 542 | [files_and_map_7.c](../../src/menus/inventory_map_and_files/files_and_map_7.c) | Called by func\_006B72D0. Calls Map\_IsLevelShown, set\_item\_message\_packet\_rgba\_word\_candidate, test\_map\_room\_admission\_byte |
| `func_006B38E0` | `game` 006B38E0 | 640 | [files_and_map_8.c](../../src/menus/inventory_map_and_files/files_and_map_8.c) | Called by gameplay\_ui\_update\_dispatch. Calls initialize\_map\_view\_scale\_origin\_and\_player\_center\_candidate, enable\_shared\_ui\_render\_callback\_once, ... |
| `func_006A7D60` | `game` 006A7D60 | 668 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Called by func\_006B72D0. Calls test\_map\_room\_admission\_byte, select\_marker\_group |
| `func_006AFBE0` | `game` 006AFBE0 | 873 | [files_and_map_15_f1.c](../../src/menus/inventory_map_and_files/files_and_map_15_f1.c) | Called by func\_006B1D00. Calls handle\_inventory\_item\_confirm\_or\_cancel, handle\_inventory\_alternate\_confirm, ... |
| `func_006B0A40` | `game` 006B0A40 | 1,157 | [files_and_map_8.c](../../src/menus/inventory_map_and_files/files_and_map_8.c) | Called by func\_006B1D00. Calls dispatch\_actor\_context\_callback, clear\_scene\_text\_counter\_and\_first\_byte\_candidate, move\_bounded\_byte\_cursor |
| `func_006B1D00` | `game` 006B1D00 | 1,213 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Called by func\_006AF010. Calls ItemSlot\_GetInfo, clear\_inventory\_ui\_selection\_flag\_candidate, enable\_shared\_ui\_render\_callback\_once |
| `func_006B72D0` | `game` 006B72D0 | 1,255 | [files_and_map_19_f1.c](../../src/menus/inventory_map_and_files/files_and_map_19_f1.c) | Called by registered\_ui\_render\_callback\_acquire. Calls enqueue\_item\_icon\_map\_packets, project\_integer\_world\_xz, project\_actor\_xz\_to\_selected\_map\_coordinates\_candidate |

## Menus: title screen

The title screen, the menus before a game, the demos.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_00540040` | `demo` 00540040 | 2 | a new file | Nothing known yet |
| `func_00545350` | `demo` 00545350 | 119 | [draft](../../src/menus/title_screen/title.c#L3749) | Starts a turn of the character wheel (sub 0: to the right) |
| `func_00552840` | `demo` 00552840 | 205 | [title.c](../../src/menus/title_screen/title.c) | Called by func\_00551F80. Calls set\_active\_font\_draw\_order\_word78, set\_font\_line\_and\_advance\_size, set\_active\_font\_palette\_index\_word |
| `func_00546D40` | `demo` 00546D40 | 340 | [draft](../../src/menus/title_screen/title.c#L4543) | Called by func\_00547340. Calls set\_active\_font\_draw\_order\_word78, set\_active\_font\_palette\_index\_word, set\_font\_line\_and\_advance\_size |
| `func_00547CF0` | `demo` 00547CF0 | 382 | [draft](../../src/menus/title_screen/title.c#L4628) | Draws the scenario screen |
| `func_00546500` | `demo` 00546500 | 528 | [draft](../../src/menus/title_screen/title.c#L3816) | Draws the character screen (or the item list, sel 6) |
| `func_00547340` | `demo` 00547340 | 619 | [draft](../../src/menus/title_screen/title.c#L4014) | Called by func\_00543050. Calls disabled\_feature\_query\_zero, set\_active\_font\_draw\_order\_word78, set\_active\_font\_palette\_index\_word |
| `func_00543050` | `demo` 00543050 | 636 | [draft](../../src/menus/title_screen/title.c#L1903) | The select screen: first the save data question, then the screens of the select itself |

## Online: connection

Talking to the online servers: the network connection itself.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `CngSessionStart_online` | `main` 001CBC30 | 50 | [draft](../../src/online/connection/device_and_session_start.c#L99) | Its name says: CngSessionStart online |
| `DeviceUpdateStatus` | `main` 001CB8D0 | 88 | [draft](../../src/online/connection/session_exit_f1.c#L39) | draft: 12 words differ; count is kept in s0 and the product id pointer in s4, the original has them the other way round |
| `CngRecvMsg` | `main` 001CBF40 | 100 | [draft](../../src/online/connection/session_traffic.c#L41) | The next message from the session into out, with its sender in \*id: a member leaving is taken out of the member list (4), game data is appended (1); 32 after a session error |
| `InetDisconnectAll` | `main` 001CEE40 | 381 | [connect_disconnect_step.c](../../src/online/connection/connect_disconnect_step.c) | Its name says: InetDisconnectAll |
| `mcsls_recv` | `main` 001C9D60 | 468 | [mcs_session_start.c](../../src/online/connection/mcs_session_start.c) | Its name says: mcsls recv |
| `prot_00` | `main` 001CD6B0 | 659 | [net_connection.c](../../src/online/connection/net_connection.c) | Its name says: prot 00 |
| `prot_01` | `main` 001CE100 | 782 | [net_connection.c](../../src/online/connection/net_connection.c) | Its name says: prot 01 |

## Online: game session

An online game while it runs: joining it, passing messages, who owns which item.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_00820040` | `netaq` 00820040 | 2 | a new file | Nothing known yet |
| `func_00820080` | `netaq` 00820080 | 311 | a new file | Called by drain\_nine\_channel\_receive\_descriptors. Calls disabled\_feature\_query\_zero, draw\_debug\_text\_at\_cursor, apply\_aligned\_bundled\_gameplay\_updates |
| `func_00823050` | `netaq` 00823050 | 929 | [aq_leaf.c](../../src/online/game_session/aq_leaf.c) | As in the other game: Passes its four arguments on to func\_007D5210 |

## Online: game session, keeping players in step

Telling the other players of an online game what happens here, and acting on what they tell.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `select_nearby_eligible_related_actor_and_record_request_candidate` | `game` 0061F060 | 105 | [online.c](../../src/online/game_session/keeping_players_in_step/online.c) | Its name says: select nearby eligible related actor and record request |
| `decode_inbound_actor_snapshot_events_and_apply_resolved_entity_updates_candidate` | `game` 00609590 | 4,152 | [enemy_message_send_f1.c](../../src/online/game_session/keeping_players_in_step/enemy_message_send_f1.c) | Its name says: decode inbound actor snapshot events and apply resolved entity updates |

## Online: lobby

The online lobby: logging in, rooms, chat, mail.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_00540040` | `netwk` 00540040 | 2 | a new file | Nothing known yet |

## Online: lobby, accounts and records

Accounts, players' records and results.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `mask_dictionary_terms` | `netwk` 005A8BF0 | 117 | [draft](../../src/online/lobby/accounts_and_records/online_results_and_rankings_small.c#L8687) | Its name says: mask dictionary terms |
| `func_005BD010` | `netwk` 005BD010 | 182 | [online_results_and_rankings_small.c](../../src/online/lobby/accounts_and_records/online_results_and_rankings_small.c) | Called by roomlist\_screen\_tick. Calls ui\_sound\_play\_b, ui\_sound\_is\_idle, release\_audio\_channel\_zero\_adapter |
| `func_005B2D90` | `netwk` 005B2D90 | 195 | [online_results_and_rankings_small.c](../../src/online/lobby/accounts_and_records/online_results_and_rankings_small.c) | Called by dispatch\_handoff\_frontend. Calls strcmp, timeout\_counter\_reset, memcpy |
| `animate_pulsing_arrows_beside_active_room_configuration_value` | `netwk` 005B0B50 | 199 | [online_results_and_rankings_small.c](../../src/online/lobby/accounts_and_records/online_results_and_rankings_small.c) | Its name says: animate pulsing arrows beside active room configuration value |
| `func_005AC750` | `netwk` 005AC750 | 200 | [online_results_and_rankings_short.c](../../src/online/lobby/accounts_and_records/online_results_and_rankings_short.c) | Called by join\_room\_router. Calls cnLbc\_CheckInFloorOrder, create\_predefined\_modal\_text\_callback, timeout\_counter\_reset |
| `func_005AB6A0` | `netwk` 005AB6A0 | 202 | [online_results_and_rankings_small.c](../../src/online/lobby/accounts_and_records/online_results_and_rankings_small.c) | Called by func\_005AB620. Calls ui\_sound\_play\_a, clear\_overlay\_callback\_pool, cursor\_nav\_byte |
| `func_005B5000` | `netwk` 005B5000 | 203 | [online_results_and_rankings_small.c](../../src/online/lobby/accounts_and_records/online_results_and_rankings_small.c) | Calls ui\_draw\_set\_size, ui\_draw\_set\_color, sprintf |
| `func_005ADDF0` | `netwk` 005ADDF0 | 207 | [online_results_and_rankings_small.c](../../src/online/lobby/accounts_and_records/online_results_and_rankings_small.c) | Called by dispatch\_room\_join\_frontend\_seven\_phases. Calls guard\_selected\_room\_status, cnLbc\_CheckInFloorOrder, create\_overlay\_layout\_lists |
| `func_005A8650` | `netwk` 005A8650 | 274 | [online_results_and_rankings_small.c](../../src/online/lobby/accounts_and_records/online_results_and_rankings_small.c) | Called by service\_room\_ready\_menu, func\_005ABAB0, func\_005B4890. Calls ui\_draw\_set\_size, ui\_draw\_set\_color, strlen |
| `func_005B4890` | `netwk` 005B4890 | 306 | [online_results_and_rankings_small.c](../../src/online/lobby/accounts_and_records/online_results_and_rankings_small.c) | Calls ui\_draw\_set\_size, ui\_draw\_set\_color, cnLbc\_CheckInFloorOrder |
| `draw_room_browser_rows_status_details_and_selection_highlight` | `netwk` 005AF010 | 323 | [online_results_and_rankings_small.c](../../src/online/lobby/accounts_and_records/online_results_and_rankings_small.c) | Its name says: draw room browser rows status details and selection highlight |
| `func_005AACC0` | `netwk` 005AACC0 | 340 | [online_results_and_rankings_small.c](../../src/online/lobby/accounts_and_records/online_results_and_rankings_small.c) | Calls ui\_draw\_set\_size, ui\_draw\_set\_color, sprintf |
| `func_005B0EF0` | `netwk` 005B0EF0 | 459 | [online_results_and_rankings_small.c](../../src/online/lobby/accounts_and_records/online_results_and_rankings_small.c) | Calls release\_overlay\_callback\_record, resolve\_profile\_record\_name, ui\_draw\_set\_size |
| `func_005B31B0` | `netwk` 005B31B0 | 467 | [online_results_and_rankings_short.c](../../src/online/lobby/accounts_and_records/online_results_and_rankings_short.c) | Called by dispatch\_handoff\_phases. Calls memcpy, strcmp, cursor\_nav\_byte |
| `func_005C04F0` | `netwk` 005C04F0 | 605 | [online_results_and_rankings_small.c](../../src/online/lobby/accounts_and_records/online_results_and_rankings_small.c) | Calls ui\_draw\_set\_color, ui\_draw\_set\_size, resolve\_profile\_record\_name |
| `func_005B5420` | `netwk` 005B5420 | 1,030 | [online_results_and_rankings_small.c](../../src/online/lobby/accounts_and_records/online_results_and_rankings_small.c) | Called by func\_005B2040, func\_005B31B0. Calls sprintf, emit\_display\_list\_line, memset |

## Online: lobby, friends and mail

Friend lists and messages.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `MailScreen_NextAccount` | `netwk` 005BCC70 | 103 | [draft](../../src/online/lobby/friends_and_mail/mail_next.c#L23) | Moves the mail screen on to the next stored account, by why the screen opened: tries the next account, opens the account menu when there is a choice, or ends the screen when none is left |
| `func_005B9B20` | `netwk` 005B9B20 | 399 | [member_list.c](../../src/online/lobby/friends_and_mail/member_list.c) | Called by service\_chat\_member\_selection. Calls cursor\_nav\_byte, request\_bank12\_sound\_by\_event, input\_pressed |

## Online: lobby, keyboard

The on-screen and USB keyboards.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `palette_ng_sub` | `netwk` 00555860 | 116 | [draft](../../src/online/lobby/keyboard/f_sk_2.c#L56) | about 80 words off: the original keeps the switch value (andi v1) apart from the default value (andi t2) |
| `sk_cursor_mv` | `netwk` 00553BB0 | 186 | [draft](../../src/online/lobby/keyboard/f_sk.c#L482) | 22 words off: the original loads the keyboard pointer into v1 first; a2, a3 and the loop's temporaries shift |
| `roma_ck_sub` | `netwk` 005A6EB0 | 191 | [draft](../../src/online/lobby/keyboard/f_hk_2.c#L522) | Takes the romaji typed just before the cursor and, when it spells a syllable in roma\_tbl, replaces it in the letters typed with that syllable's kana in the form asked for (KBD\_KANA\_\*) |
| `func_005A5610` | `netwk` 005A5610 | 314 | [f_hk_2.c](../../src/online/lobby/keyboard/f_hk_2.c) | Called by sk\_cmd\_input. Calls cmd\_kakutei\_all, hk\_shift\_key\_ck, sk\_zenkaku\_ck |
| `func_005A7660` | `netwk` 005A7660 | 389 | [f_hk_2.c](../../src/online/lobby/keyboard/f_hk_2.c) | Called by func\_00554E60. Calls set\_font\_glyph\_sizes, strlen, sk\_letlenU |
| `func_00554E60` | `netwk` 00554E60 | 448 | [f_sk_d.c](../../src/online/lobby/keyboard/f_sk_d.c) | Called by draw\_overlay\_pool\_and\_avatars, Browser\_RunKeyboard, run\_settings\_screens. Calls emit\_scaled\_browser\_solid\_rectangle\_packet\_with\_caller\_depth, SetFilterMode, hk\_cursor\_check |

## Online: lobby, menus

The lobby's menus and options.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `lookup_grouped_obfuscated_item_label_or_scenario_item_literal` | `netwk` 00599D00 | 77 | [draft](../../src/online/lobby/menus/item_label.c#L29) | The label of item id: a fixed text from 10000 up, else the name found in the label file; 0 when the file is not loaded or has no such item |
| `func_005BCE30` | `netwk` 005BCE30 | 82 | [draft](../../src/online/lobby/menus/scroll_bar_f1.c#L70) | Called by roomlist\_screen\_tick. Calls CpInetGetStatus, set\_substate5\_with\_val, txn\_substate\_dispatch |
| `choose_session_variant_avoiding_previous_choices_candidate` | `netwk` 00552C80 | 104 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Its name says: choose session variant avoiding previous choices |
| `prepare_avatar_bone_matrices_and_submit_visible_submeshes` | `netwk` 005487D0 | 114 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Its name says: prepare avatar bone matrices and submit visible submeshes |
| `emit_scaled_browser_solid_rectangle_packet_with_caller_depth` | `netwk` 00599040 | 126 | [countdown_and_sprites.c](../../src/online/lobby/menus/countdown_and_sprites.c) | Its name says: emit scaled browser solid rectangle packet with caller depth |
| `func_0054E540` | `netwk` 0054E540 | 131 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Calls cnLBS\_Get\_LoginWarningMessage, cnetGet\_Login\_DecideUserID, cnetGet\_Login\_DecideUserHandle |
| `run_auxiliary_resource_transition_and_restore_render_callback` | `netwk` 0054B250 | 138 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Its name says: run auxiliary resource transition and restore render callback |
| `initialize_eight_character_selection_ui_and_sixty_sprite_records` | `netwk` 005D34D0 | 138 | [end_of_netwk_short.c](../../src/online/lobby/menus/end_of_netwk_short.c) | Its name says: initialize eight character selection ui and sixty sprite records |
| `blend_actor_animation_track_and_root_motion_candidate_00545810` | `netwk` 00545810 | 141 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Its name says: blend actor animation track and root motion candidate 00545810 |
| `func_00549CE0` | `netwk` 00549CE0 | 155 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Called by submit\_visible\_lobby\_avatars. Calls memset, flSetRenderState, func\_00549C10 |
| `func_0054AFE0` | `netwk` 0054AFE0 | 155 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Called by lobby\_menu\_state\_dispatch. Calls test\_notice\_priority, timeout\_counter\_reset, cnLBS\_Answer\_LoginWarningMessage |
| `func_0054ED50` | `netwk` 0054ED50 | 160 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Called by bootstrap\_callback\_registry\_and\_local\_identity\_request. Calls memset, memcpy, mcsls\_get\_error\_code |
| `func_005D22C0` | `netwk` 005D22C0 | 171 | [draft](../../src/online/lobby/menus/end_of_netwk_short.c#L204) | Called by func\_005D2210. Calls ui\_sound\_play\_b, configure\_stream\_channel\_level\_ramp, timeout\_counter\_reset |
| `func_005969D0` | `netwk` 005969D0 | 177 | [draft](../../src/online/lobby/menus/menu_page_lines.c#L29) | Draws a page's lines |
| `func_0054DF50` | `netwk` 0054DF50 | 180 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Calls cnLBS\_Get\_RoomLeaveUser, memcpy, lookup\_id\_to\_byte |
| `parse_rich_text_chunk_into_bounded_twelve_byte_segments` | `netwk` 0054F690 | 186 | [draft](../../src/online/lobby/menus/online_front_end_small.c#L6137) | Splits the text at the cursor into at most 30 segments of start pointer and byte length; returns the next free segment |
| `dispatch_avatar_animation_frame_events_and_thresholds` | `netwk` 005452C0 | 192 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Its name says: dispatch avatar animation frame events and thresholds |
| `Prim_Tri` | `netwk` 00599240 | 194 | [countdown_and_sprites.c](../../src/online/lobby/menus/countdown_and_sprites.c) | Its name says: Prim Tri |
| `func_005D46E0` | `netwk` 005D46E0 | 203 | [end_of_netwk_short.c](../../src/online/lobby/menus/end_of_netwk_short.c) | Called by func\_005D40A0. Calls set\_active\_font\_draw\_order\_word78, set\_active\_font\_palette\_index\_word, set\_font\_line\_and\_advance\_size |
| `enumerate_select_and_submit_configuration_identity_records_candidate` | `netwk` 0054B480 | 222 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Its name says: enumerate select and submit configuration identity records |
| `animate_choice_arrow_visibility_and_alpha_phase` | `netwk` 00550500 | 222 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Its name says: animate choice arrow visibility and alpha phase |
| `func_00566820` | `netwk` 00566820 | 230 | [draft](../../src/online/lobby/menus/quit_input.c#L34) | Takes the confirm, cancel and direction input of the quit menu; a held direction repeats every 8th frame |
| `func_00541750` | `netwk` 00541750 | 245 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Called by func\_00541270. Calls ui\_sound\_play\_b, clear\_overlay\_callback\_pool, memset |
| `bootstrap_callback_registry_and_local_identity_request` | `netwk` 0054A9F0 | 245 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Its name says: bootstrap callback registry and local identity request |
| `func_005D4C70` | `netwk` 005D4C70 | 253 | [end_of_netwk_short.c](../../src/online/lobby/menus/end_of_netwk_short.c) | Called by func\_005D4A70. Calls func\_005D4BD0 |
| `func_005D1CC0` | `netwk` 005D1CC0 | 256 | [end_of_netwk_short.c](../../src/online/lobby/menus/end_of_netwk_short.c) | Called by dispatch\_auto\_room\_search. Calls timeout\_counter\_reset, cnLbc\_CheckInFloorOrder, cnLBS\_RoomCreate |
| `bind_avatar_animation_track_and_prepare_root_blend` | `netwk` 00545BC0 | 293 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Its name says: bind avatar animation track and prepare root blend |
| `func_005D5070` | `netwk` 005D5070 | 297 | [end_of_netwk_short.c](../../src/online/lobby/menus/end_of_netwk_short.c) | Called by func\_005D46E0. Calls initialize\_render\_state\_if\_flag\_clear, flSetRenderState, publish\_combined\_render\_mode |
| `func_005D40A0` | `netwk` 005D40A0 | 400 | [end_of_netwk_short.c](../../src/online/lobby/menus/end_of_netwk_short.c) | Called by CharSelect\_Step. Calls init\_sprite\_layout, CharSelect\_SetPortraits, restore\_char\_carousel |
| `func_00595B30` | `netwk` 00595B30 | 403 | [countdown_and_sprites.c](../../src/online/lobby/menus/countdown_and_sprites.c) | Called by func\_005D5960. Calls Net\_McWorkInit, dialog\_open\_set, init\_card\_work |
| `func_00595450` | `netwk` 00595450 | 438 | [countdown_and_sprites.c](../../src/online/lobby/menus/countdown_and_sprites.c) | Called by SavedMembers\_StepDelete, presence\_list\_net\_tick, func\_005A9A20. Calls Net\_McWorkInit, memset, memcpy |
| `func_00549F50` | `netwk` 00549F50 | 461 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Called by update\_lobby\_avatars. Calls flvecCalcLength, AvatarGrid\_CheckPosition, flvecNormalize |
| `func_005A9A20` | `netwk` 005A9A20 | 1,020 | [front_subscreen_f1.c](../../src/online/lobby/menus/front_subscreen_f1.c) | Called by func\_005A9930. Calls alloc\_message\_browser\_text\_cb, cursor\_nav\_byte, input\_pressed |
| `func_005511B0` | `netwk` 005511B0 | 1,079 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Calls widget\_channel\_matches, ui\_draw\_set\_color, ui\_draw\_set\_size |

## Online: lobby, network settings

Setting up the network connection.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `offer_stored_settings` | `netwk` 005C92D0 | 134 | [draft](../../src/online/lobby/network_settings/settings_list.c#L99) | Looks on the memory card for the settings used last time and, when found, applies them without asking and waits for confirm; returns 1 then |
| `draw_sprites` | `netwk` 005CD550 | 156 | [draft](../../src/online/lobby/network_settings/settings_drawing.c#L1207) | Draws count sprites moved by x and y in one colour, mirroring each one's picture as its flip asks |
| `func_0058D780` | `netwk` 0058D780 | 209 | [network_screens.c](../../src/online/lobby/network_settings/network_screens.c) | Called by draw\_net\_screens. Calls memset, sprintf, copy\_multibyte\_font\_pairs |
| `func_0058A860` | `netwk` 0058A860 | 214 | [network_screens.c](../../src/online/lobby/network_settings/network_screens.c) | Calls close\_net\_screens\_when\_ready, Net\_fade\_kill, Net\_setBGcolor |
| `func_00596360` | `netwk` 00596360 | 226 | [network_text.c](../../src/online/lobby/network_settings/network_text.c) | Called by draw\_help\_page, draw\_short\_help\_page. Calls strchr, memset, ncm\_char\_length |
| `func_0058ABC0` | `netwk` 0058ABC0 | 288 | [network_screens.c](../../src/online/lobby/network_settings/network_screens.c) | Calls Ncm\_spr\_TITLE\_set, Ncm\_mssage\_disp\_req, close\_net\_screens\_when\_ready |
| `draw_net_screens` | `netwk` 0058E290 | 327 | [network_screens.c](../../src/online/lobby/network_settings/network_screens.c) | Its name says: draw net screens |
| `func_00591C30` | `netwk` 00591C30 | 408 | [network_save_dialog.c](../../src/online/lobby/network_settings/network_save_dialog.c) | Called by func\_00597740. Calls Net\_McWorkInit, init\_card\_work, start\_card\_save |
| `func_00596D90` | `netwk` 00596D90 | 415 | [network_front_end.c](../../src/online/lobby/network_settings/network_front_end.c) | Called by run\_net\_screens. Calls configure\_stream\_channel\_level\_ramp, stop\_frontend\_movie, set\_active\_font\_control\_word\_a0 |
| `dnas_connect_state_machine` | `netwk` 00593740 | 441 | [network_save_dialog.c](../../src/online/lobby/network_settings/network_save_dialog.c) | Its name says: dnas connect state machine |
| `func_00589920` | `netwk` 00589920 | 975 | [network_screens.c](../../src/online/lobby/network_settings/network_screens.c) | Calls close\_net\_screens\_when\_ready, Net\_setBGcolor, Net\_fade\_kill |
| `func_00593E30` | `netwk` 00593E30 | 1,273 | [network_save_dialog.c](../../src/online/lobby/network_settings/network_save_dialog.c) | Called by func\_00589920. Calls Net\_McWorkInit, McActInit, memset |
| `yn_netcnf_menu_move` | `netwk` 005C94F0 | 1,274 | [draft](../../src/online/lobby/network_settings/settings_menu_steps.c#L305) | One frame of the settings list screen |
| `func_00592290` | `netwk` 00592290 | 1,320 | [network_save_dialog.c](../../src/online/lobby/network_settings/network_save_dialog.c) | Called by func\_00597740. Calls Net\_McWorkInit, clear\_settings\_load\_buffer, load\_network\_card\_icon\_asset |
| `func_0058BB60` | `netwk` 0058BB60 | 1,584 | [network_screens.c](../../src/online/lobby/network_settings/network_screens.c) | Called by run\_auxiliary\_resource\_transition\_and\_restore\_render\_callback. Calls reset\_net\_screens, Net\_work\_init\_all, Net\_setBGcolor |
| `func_0058E810` | `netwk` 0058E810 | 3,250 | [network_screens.c](../../src/online/lobby/network_settings/network_screens.c) | Called by draw\_net\_screens. Calls use\_net\_picture, memset, memcpy |

## Online: lobby, rooms and floors

Choosing an area and a room, and waiting in it.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `AvatarScene_LoadFog` | `netwk` 00549A30 | 64 | [draft](../../src/online/lobby/rooms_and_floors/avatar_scene_f1.c#L74) | Its name says: AvatarScene LoadFog |
| `RoomSearch_UpdateRanges` | `netwk` 005AD260 | 68 | [draft](../../src/online/lobby/rooms_and_floors/arealist.c#L15) | Sets each list's range from its length, then lets the chosen place of each list narrow the range and place of the lists it links to |
| `RoomSearch_StepChoice` | `netwk` 005AD370 | 68 | [draft](../../src/online/lobby/rooms_and_floors/arealist.c#L65) | Moves the cursor of list n one place left or right, keeping it between its range's ends |
| `AvatarScene_LoadLights` | `netwk` 005498B0 | 95 | [draft](../../src/online/lobby/rooms_and_floors/avatar_scene_f1.c#L193) | Its name says: AvatarScene LoadLights |
| `QuickEntry_PickRoom` | `netwk` 005D1920 | 112 | [draft](../../src/online/lobby/rooms_and_floors/room_steps_f1.c#L113) | As in the other game: Picks the room to enter by itself: a waiting room (state 3) the player's kind may join, else an open one (state 1); after a set number of frames without either, gives up |
| `periph_async_poll_sm` | `netwk` 005D0900 | 139 | [game_start.c](../../src/online/lobby/rooms_and_floors/game_start.c) | Its name says: periph async poll sm |
| `place_or_walk_avatar_to_entry_position_and_face_camera` | `netwk` 00544BE0 | 151 | [avatar_scene_f1.c](../../src/online/lobby/rooms_and_floors/avatar_scene_f1.c) | Its name says: place or walk avatar to entry position and face camera |
| `func_005D0330` | `netwk` 005D0330 | 226 | [draft](../../src/online/lobby/rooms_and_floors/game_start.c#L643) | Draws the selected player's name, id, ranks and counts at the slot's positions |
| `func_005471F0` | `netwk` 005471F0 | 266 | [hit_geometry_f1.c](../../src/online/lobby/rooms_and_floors/hit_geometry_f1.c) | Called by update\_lobby\_avatars. Calls flvecApplyMat33, flvecCopy, hit\_cap\_pk |
| `AvatarScene_MoveDebugCamera` | `netwk` 005493C0 | 270 | [draft](../../src/online/lobby/rooms_and_floors/avatar_scene_f1.c#L402) | A developer camera: with the camera pad's buttons it moves and turns the lobby camera, faster with one button held and slower with another; one button combination puts it back where it started |
| `SavedMembers_StepDelete` | `netwk` 005B6FD0 | 324 | [draft](../../src/online/lobby/rooms_and_floors/room_steps_f1.c#L207) | The delete question of the friend list: asks, removes the friend, saves, and moves the cursor back |

## Online: lobby, talking to the server

The messages to and from the lobby server.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_0056B5B0` | `netwk` 0056B5B0 | 79 | [draft](../../src/online/lobby/talking_to_the_server/net_level1_list_f1.c#L102) | Called by func\_00569700 |
| `service_six_phase_legacy_blob_chunk_controller` | `netwk` 005D1380 | 138 | [net_downloads.c](../../src/online/lobby/talking_to_the_server/net_downloads.c) | Its name says: service six phase legacy blob chunk controller |
| `func_0056C450` | `netwk` 0056C450 | 154 | [draft](../../src/online/lobby/talking_to_the_server/net_level1_list_f1.c#L512) | Called by func\_00562880, func\_0056D090. Calls strncmp, strcmp, SetNextURL |
| `coordinate_profile_dictionary_and_avatar_scene_entry` | `netwk` 0054BBF0 | 230 | [net_login_f1.c](../../src/online/lobby/talking_to_the_server/net_login_f1.c) | Its name says: coordinate profile dictionary and avatar scene entry |
| `draw_id_and_handle_windows` | `netwk` 0054D3A0 | 331 | [draft](../../src/online/lobby/talking_to_the_server/lobby_events_f1.c#L94) | Its name says: draw id and handle windows |
| `func_0058B3D0` | `netwk` 0058B3D0 | 354 | [net_setup_patch_f1.c](../../src/online/lobby/talking_to_the_server/net_setup_patch_f1.c) | Calls Net\_LoadOverlay, Net\_setBGcolor, Net\_fade\_kill |
| `func_00597740` | `netwk` 00597740 | 736 | [cnf_work_f1.c](../../src/online/lobby/talking_to_the_server/cnf_work_f1.c) | Calls Ncm\_mssage\_disp\_req, init\_card\_work, start\_card\_save |
| `func_0056B6F0` | `netwk` 0056B6F0 | 854 | [draft](../../src/online/lobby/talking_to_the_server/net_level1_list_f1.c#L239) | Called by func\_00569700. Calls SetNextURL, memset, strlen |

## Online: lobby, web pages

The small web browser that shows the lobby's pages.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Browser_ColorSlot` | `netwk` 005634A0 | 80 | [draft](../../src/online/lobby/web_pages/drawing/text_colours.c#L26) | The browser's text colour as a palette slot: finds the one already made for color (0 means 1) and flag, else makes one in a free slot (2 to 15); 1 if none is free |
| `Page_DrawTextLine` | `netwk` 005743A0 | 108 | [draft](../../src/online/lobby/web_pages/drawing/one_line_of_text.c#L21) | Draws one line of text at (x, y) in half the brightness of the 0xRRGGBB color, turning every '%' into a space so that it cannot act as a print format |
| `tagAct_340` | `netwk` 00581930 | 109 | [table_tags.c](../../src/online/lobby/web_pages/html_tags/table_tags.c) | Its name says: tagAct 340 |
| `DlgMenu_Draw` | `netwk` 005728B0 | 116 | [draft](../../src/online/lobby/web_pages/drawing/page_objects_and_small_menu.c#L67) | The menu window's draw task: its frame, its three lines and a box around the chosen one |
| `upload_png_palette_with_clut_swizzle_and_binary_transparency` | `netwk` 005C5CE0 | 127 | [png_and_bmp.c](../../src/online/lobby/web_pages/pictures/png_and_bmp.c) | Its name says: upload png palette with clut swizzle and binary transparency |
| `MoveAndTransSet` | `netwk` 005631F0 | 128 | [draft](../../src/online/lobby/web_pages/drawing/queueing_the_passes.c#L15) | Its name says: MoveAndTransSet |
| `load_png_texture` | `netwk` 005C5AD0 | 132 | [png_and_bmp.c](../../src/online/lobby/web_pages/pictures/png_and_bmp.c) | Its name says: load png texture |
| `func_00562340` | `netwk` 00562340 | 142 | [draft](../../src/online/lobby/web_pages/browser_steps/waiting_for_the_page.c#L28) | A frame of waiting for the page: acts on what CheckHTMLSource says about what has arrived |
| `Browser_ReadPad` | `netwk` 00574EA0 | 149 | [resizing_a_memory_block.c](../../src/online/lobby/web_pages/loading_and_cache/resizing_a_memory_block.c) | Its name says: Browser ReadPad |
| `func_0057BEC0` | `netwk` 0057BEC0 | 155 | [shapes.c](../../src/online/lobby/web_pages/drawing/shapes.c) | Called by DlgBox\_Draw. Calls drawDialogMenu, PageTex\_Get, Prim\_DrawSprite |
| `Page_PointAt` | `netwk` 00569360 | 160 | [draft](../../src/online/lobby/web_pages/input_and_focus/item_under_the_pointer.c#L34) | Puts the focus on the page item under the pointer; over a scroll bar or over no item the focus stays as it was |
| `Page_DrawFocus` | `netwk` 0057ABD0 | 169 | [draft](../../src/online/lobby/web_pages/input_and_focus/drawing_the_focus.c#L55) | Marks the focused item: a button gets its skin piece, anything else a blinking frame cut off at the foot |
| `decode_png_rows_to_padded_rgb_alpha_or_eight_bit_indices` | `netwk` 005C5810 | 175 | [png_and_bmp.c](../../src/online/lobby/web_pages/pictures/png_and_bmp.c) | Its name says: decode png rows to padded rgb alpha or eight bit indices |
| `func_00574550` | `netwk` 00574550 | 179 | [rectangles_and_sprites.c](../../src/online/lobby/web_pages/drawing/rectangles_and_sprites.c) | Called by Prim\_DrawSprite. Calls flPS2\_Mem\_move16\_16A, convert\_color\_to\_half\_intensity, flPS2psAddQueue |
| `func_0057B760` | `netwk` 0057B760 | 191 | [shapes.c](../../src/online/lobby/web_pages/drawing/shapes.c) | Called by DlgBox\_Draw. Calls drawDialogMenu, PageTex\_Get, Prim\_DrawSprite |
| `png_decode_idat` | `netwk` 005C4D20 | 192 | [png_and_bmp.c](../../src/online/lobby/web_pages/pictures/png_and_bmp.c) | Its name says: png decode idat |
| `CheckAllImages` | `netwk` 00565760 | 220 | [asking_for_page_images.c](../../src/online/lobby/web_pages/pictures/asking_for_page_images.c) | Its name says: CheckAllImages |
| `CheckHTMLSource` | `netwk` 005652B0 | 221 | [text_colours.c](../../src/online/lobby/web_pages/drawing/text_colours.c) | Its name says: CheckHTMLSource |
| `DlgVScroll_Draw` | `netwk` 00571C20 | 231 | [draft](../../src/online/lobby/web_pages/drawing/windows_and_scroll_bars.c#L168) | The vertical scroll bar: its two arrows, its track and, when the page can scroll, its thumb |
| `Layout_SpreadColumns` | `netwk` 00587250 | 242 | [draft](../../src/online/lobby/web_pages/page_layout/cell_widths.c#L326) | MH2's Layout\_SpreadColumns: gives a table's spare width to its columns by their widest and narrowest content |
| `Page_ScrollToItem` | `netwk` 00567210 | 244 | [draft](../../src/online/lobby/web_pages/input_and_focus/moving_the_focus.c#L28) | Moves the focus to a page item, scrolling the page until the item shows, and returns 1 |
| `func_00562880` | `netwk` 00562880 | 245 | [draft](../../src/online/lobby/web_pages/browser_steps/page_has_arrived.c#L39) | Takes the fetch result, then lays the new page out and scrolls to the anchor its address named |
| `func_00568600` | `netwk` 00568600 | 254 | [back_forward_and_reload.c](../../src/online/lobby/web_pages/input_and_focus/back_forward_and_reload.c) | Called by func\_00566050. Calls ScrollXY |
| `func_0057B340` | `netwk` 0057B340 | 264 | [shapes.c](../../src/online/lobby/web_pages/drawing/shapes.c) | Called by DlgBox\_Draw. Calls drawDialogMenu, PageTex\_Get, Prim\_DrawSprite |
| `func_0057BA60` | `netwk` 0057BA60 | 279 | [shapes.c](../../src/online/lobby/web_pages/drawing/shapes.c) | Called by DlgBox\_Draw. Calls drawDialogMenu, PageTex\_Get, Prim\_DrawSprite |
| `func_0057AE80` | `netwk` 0057AE80 | 303 | [shapes.c](../../src/online/lobby/web_pages/drawing/shapes.c) | Called by DlgBox\_Draw. Calls drawDialogMenu, Draw\_RectClipped, BsStrtblGet |
| `Html_Csv` | `netwk` 0057CF70 | 331 | [list_cursor_and_entries_f1.c](../../src/online/lobby/web_pages/input_and_focus/list_cursor_and_entries_f1.c) | Its name says: Html Csv |
| `Page_TileImage` | `netwk` 0057C130 | 337 | [shapes.c](../../src/online/lobby/web_pages/drawing/shapes.c) | Its name says: Page TileImage |
| `DlgInput_Draw` | `netwk` 00572D30 | 352 | [bars_menu_and_pointer.c](../../src/online/lobby/web_pages/drawing/bars_menu_and_pointer.c) | Its name says: DlgInput Draw |
| `func_0056ED60` | `netwk` 0056ED60 | 379 | [request_queue.c](../../src/online/lobby/web_pages/loading_and_cache/request_queue.c) | Called by Page\_WaitPostThenLeave, CheckHTMLSource, CheckAllImages. Calls strncmp, bs\_route\_commit, ImgCache\_MakeTexture |
| `func_00566C00` | `netwk` 00566C00 | 382 | [dialog_steps.c](../../src/online/lobby/web_pages/dialogs/dialog_steps.c) | Calls play\_confirm\_sound, Dialog\_ResetBoxState, To\_ReqCancelWait |
| `func_00568A00` | `netwk` 00568A00 | 406 | [back_forward_and_reload.c](../../src/online/lobby/web_pages/input_and_focus/back_forward_and_reload.c) | Called by func\_00566050 |
| `parse_png_chunks_and_construct_padded_image_descriptor` | `netwk` 005C5180 | 419 | [png_and_bmp.c](../../src/online/lobby/web_pages/pictures/png_and_bmp.c) | Its name says: parse png chunks and construct padded image descriptor |
| `func_00566050` | `netwk` 00566050 | 480 | [dialog_steps.c](../../src/online/lobby/web_pages/dialogs/dialog_steps.c) | Calls Page\_Clamp, play\_confirm\_sound, BsRouteReloadCheck |
| `DlgPointer_Draw` | `netwk` 005733E0 | 500 | [bars_menu_and_pointer.c](../../src/online/lobby/web_pages/drawing/bars_menu_and_pointer.c) | Its name says: DlgPointer Draw |
| `func_005C6600` | `netwk` 005C6600 | 527 | [png_and_bmp.c](../../src/online/lobby/web_pages/pictures/png_and_bmp.c) | Called by func\_0058BB60. Calls McActInit, Ncm\_mssage\_disp\_req, McActSave0Set |
| `func_00567B70` | `netwk` 00567B70 | 581 | [dialog_steps.c](../../src/online/lobby/web_pages/dialogs/dialog_steps.c) | Called by func\_00566050. Calls sinf, cosf, PageObj\_Activate |
| `func_0056A160` | `netwk` 0056A160 | 630 | [scrolling_and_pointer.c](../../src/online/lobby/web_pages/input_and_focus/scrolling_and_pointer.c) | Called by func\_00569700. Calls play\_confirm\_sound, func\_0056CA50 |
| `func_00569700` | `netwk` 00569700 | 662 | [scrolling_and_pointer.c](../../src/online/lobby/web_pages/input_and_focus/scrolling_and_pointer.c) | Called by func\_00566050. Calls play\_confirm\_sound, Browser\_OpenKeyboard, SetNextURL |
| `func_0056AB40` | `netwk` 0056AB40 | 667 | [scrolling_and_pointer.c](../../src/online/lobby/web_pages/input_and_focus/scrolling_and_pointer.c) | Called by func\_00569700. Calls strlen, memcmp, strstr |
| `Page_DrawObj` | `netwk` 005793F0 | 689 | [shapes.c](../../src/online/lobby/web_pages/drawing/shapes.c) | Its name says: Page DrawObj |
| `Page_DrawDropList` | `netwk` 00579EC0 | 834 | [shapes.c](../../src/online/lobby/web_pages/drawing/shapes.c) | Its name says: Page DrawDropList |
| `draw_browser_atlas_skin_piece_or_composite_by_selector` | `netwk` 00576B50 | 899 | [shapes.c](../../src/online/lobby/web_pages/drawing/shapes.c) | Its name says: draw browser atlas skin piece or composite by selector |
| `AppendWork` | `netwk` 005635E0 | 1,842 | [text_colours.c](../../src/online/lobby/web_pages/drawing/text_colours.c) | Its name says: AppendWork |

## Offline mode

Playing offline: the game's messages without a network. The partners' AI is in game/partner_ai.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_00820040` | `single` 00820040 | 2 | a new file | Nothing known yet |
| `func_00821950` | `single` 00821950 | 111 | [draft](../../src/offline_mode/single.c#L1052) | Called by dispatch\_single\_gameplay\_message. Calls wrap\_and\_append\_single\_outgoing\_message |

## Libraries: disc check library

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_006C0040` | `netdnas` 006C0040 | 2 | a new file | Nothing known yet |

## Libraries: engine

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_00100000` | `main` 00100000 | 2 | a new file | Nothing known yet |
| `func_00116DBC` | `main` 00116DBC | 2 | [_sceSifCmdIntrHdlr.c](../../libraries/sony/libkernl/_sceSifCmdIntrHdlr.c) | Nothing known yet |
| `mwsffrm_SaveFrmDetail` | `main` 0015DBA0 | 17 | [mwsffrm_scan2.c](../../libraries/cri/sofdec/mwsffrm_scan2.c) | Its name says: mwsffrm SaveFrmDetail |
| `mwsffrm_CalcFrmCnt` | `main` 0015DA00 | 19 | [mwsffrm_scan.c](../../libraries/cri/sofdec/mwsffrm_scan.c) | Its name says: mwsffrm CalcFrmCnt |
| `sfxzmv_GetZfrmInf` | `main` 0017D7B0 | 32 | [sfxz_scan2.c](../../libraries/cri/sofdec/sfxz_scan2.c) | Its name says: sfxzmv GetZfrmInf |
| `memcmp` | `main` 00107AB8 | 37 | [libc_125660.c](../../libraries/open_source/newlib/libc_125660.c) | Its name says: memcmp |
| `sfxcnv_CnvAlpFul2Ycc420plnToArgb8888` | `main` 0017ABA0 | 38 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L63) | Converts the two alpha planes of a mode 241 frame with CFT's ARGB420 converter |
| `sceSifWriteBackDCache` | `main` 00116D10 | 43 | [_sceSifCmdIntrHdlr.c](../../libraries/sony/libkernl/_sceSifCmdIntrHdlr.c) | Its name says: sceSifWriteBackDCache |
| `memcpy` | `main` 00107B50 | 44 | [libc_125660.c](../../libraries/open_source/newlib/libc_125660.c) | Its name says: memcpy |
| `memset` | `main` 00107D08 | 48 | [newlib_2.c](../../libraries/open_source/newlib/newlib_2.c) | Its name says: memset |
| `sfxcnv_CnvAlphFulYcc420mbToArgb8888mb` | `main` 0017B6A0 | 48 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L197) | The macroblock frame with alpha in its lower half, to macroblock ARGB8888 |
| `sfxcnv_CnvOpeqYcc420plnToY84C44` | `main` 0017BD70 | 51 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L271) | Converts planar YCC to Y84C44: a luma buffer and a chroma buffer |
| `sfxcnv_CnvYcc420mbToArgb8888` | `main` 0017AFC8 | 54 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L119) | Converts a macroblock YCC frame to linear ARGB8888 |
| `sfxcnv_CnvYcc420mbToArgb8888mb` | `main` 0017B5C8 | 54 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L171) | The same conversion with a macroblock output |
| `sfxcnv_CnvYcc420plnToYuv422` | `main` 0017BAD8 | 59 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L237) | Converts a planar YCC frame to YUV422 |
| `sfxcnv_CnvYcc420plnToArgb8888` | `main` 0017A9A8 | 60 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L30) | Converts a planar YCC frame to ARGB8888 |
| `CFT_Ycc420mbToArgb8888mbUserTable` | `main` 0014F410 | 61 | [cft.c](../../libraries/cri/sofdec/cft.c) | Its name says: CFT Ycc420mbToArgb8888mbUserTable |
| `sfxcnv_CnvYcc420plnToRgb888` | `main` 0017CA58 | 61 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L302) | Converts a planar YCC frame to RGB888 |
| `sfxcnv_CnvAlphFulYcc420mbToArgb8888` | `main` 0017B0A0 | 63 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L145) | The macroblock frame with alpha in its lower half, to linear ARGB8888 |
| `Sofdec_latch_first_published_picture_baseline_with_B_reference_policy_candidate` | `main` 0016EF70 | 66 | [draft](../../libraries/cri/sofdec/sfmpv_scan5.c#L291) | Records the start offset of the video: the time code of the current picture less the stream's start time |
| `sfmpv_SetFrmInf` | `main` 0016FD00 | 68 | [draft](../../libraries/cri/sofdec/sfmpv_scan.c#L351) | Fills the frame information handed to the application from the decoded frame and marks it as handed out |
| `strcpy` | `main` 0010AD00 | 69 | [newlib_3.c](../../libraries/open_source/newlib/newlib_3.c) | Its name says: strcpy |
| `sfxcnv_CnvAlphFulYcc420plnToArgb8888` | `main` 0017AC38 | 70 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L86) | Converts a frame whose lower half holds alpha: the colour from the upper half, then the alpha over it |
| `CFT_Ycc420mbToArgb8888UserTable` | `main` 0014F528 | 71 | [cft.c](../../libraries/cri/sofdec/cft.c) | Its name says: CFT Ycc420mbToArgb8888UserTable |
| `strcat` | `main` 0010A8F8 | 75 | [strcasecmp.c](../../libraries/open_source/newlib/strcasecmp.c) | As in the other game: Puts src behind the text in dst |
| `strlen` | `main` 0010AE98 | 78 | [strcspn.c](../../libraries/open_source/newlib/strcspn.c) | Its name says: strlen |
| `MPS_DecodeChunk` | `main` 00156140 | 82 | [draft](../../libraries/cri/mpeg_video/mps_scan.c#L293) | Decodes a chunk of a system stream: its headers in turn, remembering the last system header of its kind |
| `MPV_publish_M2V_metadata_bitrate_VBV_and_GOP_fields_candidate` | `main` 0015B650 | 85 | [mpvhdr_scan.c](../../libraries/cri/mpeg_video/mpvhdr_scan.c) | Its name says: MPV publish M2V metadata bitrate VBV and GOP fields |
| `close_file_all` | `main` 0013C2D0 | 89 | [draft](../../libraries/cri/files/htci.c#L839) | Closes the cached files and empties the list; 0 when there is no list |
| `htCiLoadFcache` | `main` 0013C578 | 98 | [draft](../../libraries/cri/files/htci.c#L884) | Reads the file list flist and fills the file cache in fcbuf (dvCiLoadFcache's shape); the bytes used |
| `func_00100338` | `main` 00100338 | 103 | [cdvd000.c](../../libraries/sony/libcdvd/cdvd000.c) | Calls WaitSema, ExitDeleteThread, scePrintf |
| `derive_M2V_two_software_double_aspect_values_from_code_and_dimensions_candidate` | `main` 00150C10 | 104 | [m2vhdec_scan.c](../../libraries/cri/mpeg_video/m2vhdec_scan.c) | Its name says: derive M2V two software double aspect values from code and dimensions |
| `strncat` | `main` 0010AFD0 | 107 | [strcspn.c](../../libraries/open_source/newlib/strcspn.c) | Its name says: strncat |
| `strncmp` | `main` 0010B180 | 110 | [strcspn.c](../../libraries/open_source/newlib/strcspn.c) | Its name says: strncmp |
| `sfxzmv_MakeZ16TblFromOrgZ32` | `main` 0017DC40 | 116 | [sfxz.c](../../libraries/cri/sofdec/sfxz.c) | Its name says: sfxzmv MakeZ16TblFromOrgZ32 |
| `func_0017D988` | `main` 0017D988 | 134 | [sfxz.c](../../libraries/cri/sofdec/sfxz.c) | Nothing known yet |
| `sftst_DebWrite` | `main` 001782E0 | 146 | [sfdtst.c](../../libraries/cri/sofdec/sfdtst.c) | Its name says: sftst DebWrite |
| `CFT_MakeArgb8888Alp3Tbl` | `main` 0014F918 | 171 | [cft.c](../../libraries/cri/sofdec/cft.c) | Its name says: CFT MakeArgb8888Alp3Tbl |
| `serialize_PS2RNA_group_control_deltas_into_DTX_command_block_candidate` | `main` 0013DD40 | 174 | [ps2_rna.c](../../libraries/cri/adx/ps2_rna.c) | Its name says: serialize PS2RNA group control deltas into DTX command block |
| `mpvhdec_DecGscSj` | `main` 00159CF0 | 176 | [mpvhdr_scan.c](../../libraries/cri/mpeg_video/mpvhdr_scan.c) | Its name says: mpvhdec DecGscSj |
| `cft_MakeYccTbl` | `main` 0014F648 | 179 | [cft.c](../../libraries/cri/sofdec/cft.c) | Its name says: cft MakeYccTbl |
| `Sofdec_reserve_or_reuse_picture_record_and_prepare_reference_request_candidate` | `main` 0016EC58 | 198 | [sfmpv_scan9.c](../../libraries/cri/sofdec/sfmpv_scan9.c) | Its name says: Sofdec reserve or reuse picture record and prepare reference request |
| `service_CRI_file_stream_read_completion_and_reserve_next_sector_chunk_candidate` | `main` 00130540 | 222 | [adxstm.c](../../libraries/cri/adx/adxstm.c) | Its name says: service CRI file stream read completion and reserve next sector chunk |
| `mpvhdec_DecPscSj` | `main` 00159FB0 | 379 | [mpvhdr_scan.c](../../libraries/cri/mpeg_video/mpvhdr_scan.c) | Its name says: mpvhdec DecPscSj |
| `mpvhdec_DecShcSj` | `main` 00159608 | 441 | [mpvhdr_scan.c](../../libraries/cri/mpeg_video/mpvhdr_scan.c) | Its name says: mpvhdec DecShcSj |
| `cftraw_CnvMbRAW8toPlaneARGB` | `main` 0014CCF8 | 2,494 | [cft.c](../../libraries/cri/sofdec/cft.c) | Its name says: cftraw CnvMbRAW8toPlaneARGB |
| `cftraw_CnvMbRAW8toARGB` | `main` 0014A590 | 2,521 | [cft.c](../../libraries/cri/sofdec/cft.c) | Its name says: cftraw CnvMbRAW8toARGB |

## Libraries: online lobby

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `sceNetcnfifDataInit` | `netwk` 005CF028 | 29 | [draft](../../libraries/sony/netgui/func_002DAC60_f1.c#L10) | Its name says: sceNetcnfifDataInit |
| `shift_temp` | `netwk` 0059F360 | 68 | [draft](../../libraries/access/ask_kana_kanji/ime_nm.c#L1156) | Moves a record out of the temporary page that is being replaced into the new page's free space |
| `set_synref` | `netwk` 0059C160 | 71 | [draft](../../libraries/access/ask_kana_kanji/synref.c#L21) | Collects the dictionary record's entries into the reference list, without repeats and at most 32, keeping the longest reading length in \*longest |
| `srch_pword` | `netwk` 005A0960 | 74 | [draft](../../libraries/access/ask_kana_kanji/ime_nm.c#L643) | Finds the word of the prefix table that the typed kana start with, searching the entries for the first kana from the last; \*hit gets the longest part that matched |
| `func_005A4990` | `netwk` 005A4990 | 109 | [draft](../../libraries/access/ask_kana_kanji/ime_word.c#L32) | Call 0x1E adds and 0x1F deletes the word in a: a[0] the mode, a[1] the reading in Shift-JIS, a[2] the word, a[3] the part of speech, a[-1] the call number |
| `func_0059BD30` | `netwk` 0059BD30 | 124 | [draft](../../libraries/access/ask_kana_kanji/synonym.c#L54) | Fills result with the synonyms of the first len bytes of key: 1 when there are some, 0 when there are none, 2 on a read error and -3 with no dictionary |
| `setu_end` | `netwk` 0059B9C0 | 131 | [draft](../../libraries/access/ask_kana_kanji/imef.c#L489) | MH1's setu\_end: a character code (a0) is tested against lists of codes, with the kind byte flag deciding the answer |
| `inflate_trees_dynamic` | `netwk` 005C4090 | 133 | [draft](../../libraries/open_source/zlib/inflate.c#L736) | inflate\_trees\_dynamic: the literal/length and distance trees of a dynamic block |
| `func_0059A980` | `netwk` 0059A980 | 182 | [draft](../../libraries/access/ask_kana_kanji/kana_reset.c#L90) | Clears the engine's state, work buffers and dictionary tables before it is set up |
| `huft_build` | `netwk` 005C3A50 | 329 | [inflate.c](../../libraries/open_source/zlib/inflate.c) | Its name says: huft build |
| `func_0059FDA0` | `netwk` 0059FDA0 | 332 | [ime_nm.c](../../libraries/access/ask_kana_kanji/ime_nm.c) | Called by henkan. Calls is\_num, is\_alpha, is\_alphanum |

## Libraries: secure web library

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_006C0040` | `nethttp` 006C0040 | 2 | a new file | Nothing known yet |
| `MD5_Transform` | `nethttp` 006E83B8 | 64 | [draft](../../libraries/rsa/sslc/crypto/md5/run6_so_md5_digest.c#L112) | Hashes one 64 byte block given as bytes |
| `sceHTTPParseAuthInfo` | `nethttp` 006C8E88 | 70 | [draft](../../libraries/sony/libhttp/scehttpauth_parse.c#L123) | The first Authentication-Info or Proxy-Authenticate-Info header of resp as a structure, or 0 |
| `hashed_recv` | `nethttp` 006C1BF0 | 102 | [scehttp.c](../../libraries/sony/libhttp/scehttp.c) | Its name says: hashed recv |
| `bn_div_words` | `nethttp` 006D9E90 | 119 | [func_00BA8FA8.c](../../libraries/rsa/sslc/func_00BA8FA8.c) | Its name says: bn div words |
| `open_connection` | `nethttp` 006C5158 | 172 | [http_connect.c](../../libraries/sony/libhttp/http_connect.c) | Its name says: open connection |
| `scefd_ctrl` | `nethttp` 006DA740 | 178 | [func_00BA9810.c](../../libraries/rsa/sslc/func_00BA9810.c) | Its name says: scefd ctrl |
| `BN_bnme_set` | `nethttp` 006D7D60 | 184 | [bn_bnme.c](../../libraries/rsa/rcom/bn_bnme.c) | Its name says: BN bnme set |
| `read_headers` | `nethttp` 006C1620 | 196 | [scehttp_headers.c](../../libraries/sony/libhttp/scehttp_headers.c) | Its name says: read headers |
| `md5_block_small` | `nethttp` 006E7E88 | 221 | [draft](../../libraries/rsa/sslc/crypto/md5/run6_so_md5_digest.c#L137) | The 64 steps of MD5 over one block, with the constants and message order from tables |
| `lfree` | `nethttp` 006CAF00 | 262 | [scehttp_mem.c](../../libraries/sony/libhttp/scehttp_mem.c) | Its name says: lfree |
| `parsei` | `nethttp` 006C83F0 | 310 | [http_vectors.c](../../libraries/sony/libhttp/http_vectors.c) | Its name says: parsei |
| `sha1_block` | `nethttp` 007055F0 | 328 | [func_00BD5818.c](../../libraries/rsa/sslc/func_00BD5818.c) | Its name says: sha1 block |
| `verify_cert_expiration` | `nethttp` 006CCE10 | 350 | [scehttps_https_ssl_setup.c](../../libraries/sony/libhttp/scehttps_https_ssl_setup.c) | Its name says: verify cert expiration |
| `SHA1_Update` | `nethttp` 00704F18 | 369 | [func_00BD5818.c](../../libraries/rsa/sslc/func_00BD5818.c) | Its name says: SHA1 Update |
| `BN_div` | `nethttp` 006D4630 | 418 | [func_00BA3648.c](../../libraries/rsa/sslc/func_00BA3648.c) | Its name says: BN div |
| `parse` | `nethttp` 006C7D10 | 440 | [http_vectors.c](../../libraries/sony/libhttp/http_vectors.c) | Its name says: parse |
| `read_response` | `nethttp` 006C1D88 | 974 | [scehttp.c](../../libraries/sony/libhttp/scehttp.c) | Its name says: read response |

Made by `tools/todo.py`.
