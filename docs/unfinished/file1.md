# File 1: functions that are left

751 functions, shortest first in each subject. [How to take one](../DECOMPILING.md). [Both games' subjects](../UNFINISHED.md).

**Goes in** is the file that has the function before it in the game. A *draft* is C that does not give the
game's bytes yet.
*The other game's C* is finished there, but differs here.

## Game: camera

The camera: the room's fixed cameras, rails and paths, which one is in use, and the cut-scene camera.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `RoomCam_Choose` | `game` 0058E7B0 | 228 | [draft](../../src/game/camera/room_cameras.c#L634) | Once a frame: picks the camera (the one held by unk6, else the highest-priority one whose zone our player is in, keeping the current one among equals); a new camera waits up to 8 frames when it ranks ... |
| `RoomCam_IsPlayerInside` | `game` 0058F720 | 418 | [draft](../../src/game/camera/room_cameras.c#L362) | Whether our player (10 up) is inside camera c's zone (eight corners) |

## Game: combat

Hit shapes and damage.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `push_players_behind_wall` | `game` 006BE610 | 81 | [draft](../../src/game/combat/hit_shapes/push_walls.c#L80) | Holds the players back from the wall at actor wall->obj: a player with y below -870 is moved to 200 units before the actor's z when it has got past that point |
| `test_capsule_sphere_overlap` | `game` 006BCFB0 | 142 | [draft](../../src/game/combat/hit_shapes/overlap_tests.c#L136) | Tests a capsule against a sphere (given by its radius and centre); when they overlap, writes in `push` the move that takes the capsule out of the sphere: sideways along the capsule's perpendicular, ... |
| `func_006BE760` | `game` 006BE760 | 163 | [push_walls.c](../../src/game/combat/hit_shapes/push_walls.c) | Calls count\_frames\_in\_same\_cell, Thing\_GetPlayerDistance, Enemy\_UpdatePlayerInterest |
| `find_segment_sphere_boundary_point_with_additional_admission_margin_candidate` | `game` 00549BB0 | 186 | [hit_shapes_2.c](../../src/game/combat/hit_shapes/hit_shapes_2.c) | Its name says: find segment sphere boundary point with additional admission margin |
| `func_006BE9F0` | `game` 006BE9F0 | 200 | [push_walls.c](../../src/game/combat/hit_shapes/push_walls.c) | Called by func\_006BE760, func\_006CFD10. Calls apply\_three\_signed\_angles\_to\_selected\_model\_node\_matrix40 |
| `resolve_directed_angular_volume_contact_point_candidate` | `game` 006BDEA0 | 274 | [overlap_tests.c](../../src/game/combat/hit_shapes/overlap_tests.c) | Its name says: resolve directed angular volume contact point |
| `resolve_body_overlap` | `game` 006BC150 | 297 | [draft](../../src/game/combat/hit_shapes/actor_pushing.c#L87) | Finds the registered actor of the kinds in `mask` that actor o (registered as entry i, with hit shape `shape`) overlaps most, and pushes the pair apart (push\_actor\_pair\_apart) when o is a character, ... |
| `test_capsule_capsule_overlap` | `game` 006BD1F0 | 692 | [draft](../../src/game/combat/hit_shapes/overlap_tests.c#L201) | Tests capsule A against capsule B (their radii added): returns 1 when they overlap, and writes in `push` the move that takes B out of A, as the draft below computes it |
| `func_00549EA0` | `game` 00549EA0 | 744 | [hit_shapes_2.c](../../src/game/combat/hit_shapes/hit_shapes_2.c) | Called by query\_owner\_bound\_segment\_against\_scene\_and\_actor\_regions\_with\_contact\_effects\_candidate, query\_owner\_bound\_segment\_with\_actor\_region\_margin\_and\_scene\_effects\_candidate. Calls ... |

## Game: effects

Smoke, sparks, blood and other effects.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `sample_parent_bound_effect_then_hold_fade_and_emit_type1e_parent_particles` | `game` 00622140 | 213 | [effect_texture_offsets_and_spinners.c](../../src/game/effects/effect_texture_offsets_and_spinners.c) | Its name says: sample parent bound effect then hold fade and emit type1e parent particles |
| `Effect_SampleTrackPose` | `game` 00560080 | 223 | [draft](../../src/game/effects/effect_part_track_readers_f1.c#L46) | Samples every channel of one part's tracks at the effect's frame into out: position and scale (the key's value over 16) and the three angles as 16-bit turns |
| `func_005B9E50` | `game` 005B9E50 | 254 | [effects_5.c](../../src/game/effects/effects_5.c) | Calls Effect\_Free, Coll\_GetFloorHeight, Effect\_Spawn |
| `func_005B99B0` | `game` 005B99B0 | 294 | [draft](../../src/game/effects/effects.c#L196) | The splashes a character makes: for each of its bones in the table of splash bones (the effect's kind picks the set), one splash where the bone is in the water's band and one where it crosses the ... |
| `func_00623570` | `game` 00623570 | 296 | [effects.c](../../src/game/effects/effects.c) | Calls RoomLight\_SetCurrent, Effect\_Free |
| `update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate` | `game` 00622F00 | 390 | [effect_sampled_updates_f1.c](../../src/game/effects/effect_sampled_updates_f1.c) | Its name says: update resource bound render work parent identity child sampling and fade lifecycle |

## Game: enemies

One folder or file per enemy, and what they share.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `draw_signed_byte_row_value_divide_clock` | `game` 006031E0 | 29 | [draft](../../src/game/enemies/targeting/targeting_2.c#L41) | One of the eight waits in row of D\_006F7700 at random, in game frames (at least 1) |
| `Enemy_DecayInterest` | `game` 006054B0 | 34 | [draft](../../src/game/enemies/targeting/targeting_f1.c#L100) | Lowers how well t knows a player (group 0) or NPC (group 1), by a step that shrinks as the divisor grows; it goes back to 0 when it leaves 0 to 0x1FFF. |
| `choose_unit_turn_step_inside_signed_limit_or_limit_step_outside_candidate` | `game` 00603530 | 36 | [draft](../../src/game/enemies/targeting/targeting_2.c#L55) | How far to turn from one angle towards another this time: limit, or a single unit once less than limit is left; 0 when they are equal |
| `Neptune_PickStartPosition` | `game` 0069A6E0 | 52 | [draft](../../src/game/enemies/neptune_shark/neptune_shark_hit_f1.c#L40) | Puts the shark at its start: level with the player in z, or at a random point along the pool two times in three, facing across the pool |
| `Zombie_ChooseStateByHomeDistance` | `game` 00676E30 | 53 | [draft](../../src/game/enemies/zombie/zombie_choose_by_home_f1.c#L38) | Picks its next step by how far it is from home: idling when it is within its circle, going back home when it is outside it |
| `Crow_SetMotion` | `game` 005B4600 | 56 | [draft](../../src/game/enemies/crow/crow_motion_and_next_step.c#L40) | Starts a motion from the given frame, unless it is playing already, with the blend that the crow's action gives |
| `GMutant_StartNextPatternStep` | `game` 00659930 | 71 | [draft](../../src/game/enemies/g_mutant/g_mutant_pattern_choice.c#L57) | Starts action 1 at the next step of its pattern, with a random wait and the next route point in the direction it faces |
| `sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate` | `game` 00603260 | 77 | [draft](../../src/game/enemies/targeting/targeting_3.c#L69) | One of kind's eight waits at random, by the difficulty (D\_006F7740, in seconds), scaled by the percentage the weapon that hit t has in D\_006F79E0, in game frames (at least 1) |
| `func_006C0BE0` | `game` 006C0BE0 | 89 | [draft](../../src/game/enemies/thanatos/thanatos_6_f1.c#L144) | Compares where it stands with the door it is heading for, by Thanatos\_GetRoomFloorBand's number for a place in the room |
| `func_00575180` | `game` 00575180 | 103 | [action_dispatch_f1.c](../../src/game/enemies/common/action_dispatch_f1.c) | Calls bind\_model\_slot\_to\_external\_pose\_and\_copy\_current\_pose |
| `Crowd_Update` | `game` 00662EB0 | 105 | [draft](../../src/game/enemies/crowd/crowd_update_f1.c#L31) | Runs the crowd enemy for a frame: the first time it takes a figure for each place in its row of the table and starts each at a random point of its sway; after that it only sways them |
| `func_006897A0` | `game` 006897A0 | 117 | [draft](../../src/game/enemies/placement/placement.c#L493) | Runs every enemy of the room for one frame: its step function, its move and its hit, in list order |
| `func_00663560` | `game` 00663560 | 125 | [low_detail_zombie.c](../../src/game/enemies/low_detail_zombie.c) | Called by apply\_model\_style\_override\_and\_advance\_interaction\_records\_candidate |
| `find_nearest_route_point_index_for_neighbor_filters_candidate` | `game` 005CD380 | 128 | [zombie.c](../../src/game/enemies/zombie/zombie.c) | Its name says: find nearest route point index for neighbor filters |
| `func_006C3270` | `game` 006C3270 | 129 | [thanatos_7_f1.c](../../src/game/enemies/thanatos/thanatos_7_f1.c) | Called by Thanatos\_OpenAndCrossDoor, func\_006C0220 |
| `Licker_ProbeSurfaces` | `game` 005F2050 | 157 | [draft](../../src/game/enemies/licker/licker_probe_surfaces_f1.c#L36) | Looks for a surface to hold on to: casts four short lines out from the licker (up, down and to both sides, by the table), keeps the nearest wall, floor or ceiling hit, and returns how far it must ... |
| `func_006C4EE0` | `game` 006C4EE0 | 161 | [thanatos_5_f1.c](../../src/game/enemies/thanatos/thanatos_5_f1.c) | Called by Thanatos\_WanderStep, Thanatos\_WaitStep, func\_006C15C0. Calls Enemy\_IsRunByThisMachine, Thanatos\_GetRoomFloorBand, flGetHierarchySI |
| `tick_actor_primary_five_secondary_three_scaled_spawn_fall_and_resume_candidate` | `game` 005D7640 | 162 | [dog_wait_and_glide.c](../../src/game/enemies/dog/dog_wait_and_glide.c) | Its name says: tick actor primary five secondary three scaled spawn fall and resume |
| `tick_actor_60f710_primary_three_secondary_seven_ballistic_terminal_recoil_candidate` | `game` 005E10E0 | 162 | [alpha_hunter.c](../../src/game/enemies/alpha_hunter/alpha_hunter.c) | Its name says: tick actor 60f710 primary three secondary seven ballistic terminal recoil |
| `tick_actor_60f710_primary_three_secondary_three_ballistic_recoil_candidate` | `game` 005E0B50 | 166 | [alpha_hunter_f1.c](../../src/game/enemies/alpha_hunter/alpha_hunter_f1.c) | Its name says: tick actor 60f710 primary three secondary three ballistic recoil |
| `follow_resolved_record_destination_with_periodic_dynamic_probe_and_route_refresh` | `game` 0066A080 | 173 | [zombie_hidden_waits_f1.c](../../src/game/enemies/zombie/zombie_hidden_waits_f1.c) | Its name says: follow resolved record destination with periodic dynamic probe and route refresh |
| `GiantBee_SetStepTimers` | `game` 006979D0 | 174 | [draft](../../src/game/enemies/giant_bee/giant_bee_actions.c#L65) | Sets the wait (timer1) and the heading to keep that each step of action 1 starts with |
| `steer_actor_61c3e0_away_from_surface_boundaries_or_segments_candidate` | `game` 005F1D90 | 176 | [licker_steps_f1.c](../../src/game/enemies/licker/licker_steps_f1.c) | Its name says: steer actor 61c3e0 away from surface boundaries or segments |
| `Zombie_WaitForEventThenLeave` | `game` 00672060 | 179 | [draft](../../src/game/enemies/zombie/zombie.c#L884) | An enemy waiting for event flag 0xBB1 (in its own time, 0xBB2 tenths of a second): it idles (motion 0x58 from a random frame) until the flag is set, then starts motion 0x25 or 0x10 (or, in step 2, ... |
| `func_005D49A0` | `game` 005D49A0 | 180 | [dog_action_dispatchers.c](../../src/game/enemies/dog/dog_action_dispatchers.c) | Calls Dog\_ChangeMotion, activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate |
| `func_005D9E80` | `game` 005D9E80 | 183 | [dog_motion_and_actions.c](../../src/game/enemies/dog/dog_motion_and_actions.c) | Called by select\_target\_or\_fixed\_upper\_body\_turn\_and\_interpolation\_count\_candidate |
| `Char_FindAimTarget` | `game` 0062D3B0 | 188 | [draft](../../src/game/enemies/scissortail/scissortail_10_f1.c#L18) | per character: how far off its heading an enemy can be Aims at the nearest enemy o can see within range, ahead of it and at about its height, and returns it (0: none) |
| `Licker_KnockedOffSurfaceStep` | `game` 005EE5B0 | 191 | [draft](../../src/game/enemies/licker/licker_steps_f1.c#L335) | Action 3, step 3 |
| `func_005D9380` | `game` 005D9380 | 192 | [dog_f1.c](../../src/game/enemies/dog/dog_f1.c) | Called by Dog\_Update. Calls Coll\_GetFloorHeight |
| `func_0062A8A0` | `game` 0062A8A0 | 192 | [scissortail_4.c](../../src/game/enemies/scissortail/scissortail_4.c) | Called by Scissortail\_WalkRoute, chase\_target\_using\_motion8\_route\_goal, chase\_target\_using\_motion9\_route\_goal. Calls ... |
| `delay_hidden_interaction_restore_then_replay_directional_walk_until_duration_expiry` | `game` 00671430 | 192 | [zombie_hidden_waits_f1.c](../../src/game/enemies/zombie/zombie_hidden_waits_f1.c) | Its name says: delay hidden interaction restore then replay directional walk until duration expiry |
| `Moth_StayOutsideWalls` | `game` 005CCA50 | 195 | [draft](../../src/game/enemies/giant_moth/moth_f1.c#L909) | In scenario 0x23, room 0x18, pushes the moth back out when its step crossed one of three fixed walls |
| `retain_top_four_target_scores_and_emit_compact_rank_words_candidate` | `game` 0060EB40 | 196 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: retain top four target scores and emit compact rank words |
| `choose_actor_category_one_control_from_d60_mode_and_target_regions_candidate` | `game` 00677550 | 202 | [actions_f1.c](../../src/game/enemies/zombie/actions_f1.c) | Its name says: choose actor category one control from d60 mode and target regions |
| `func_0069A8C0` | `game` 0069A8C0 | 202 | [neptune_shark_trigger_box_f1.c](../../src/game/enemies/neptune_shark/neptune_shark_trigger_box_f1.c) | Calls Neptune\_TargetPlayerInAction21, tick\_actor\_animation\_tracks\_candidate, Nav\_NeighbourToward |
| `func_00629C30` | `game` 00629C30 | 208 | [scissortail_4.c](../../src/game/enemies/scissortail/scissortail_4.c) | Called by update\_aligned\_actor. Calls shorten\_segment\_endpoint\_across\_grid\_lists\_and\_global\_list\_copy\_contact\_type\_candidate, probe\_sideways\_and\_turn, Scissortail\_BuildMatrixAndMove |
| `func_00605140` | `game` 00605140 | 211 | [targeting.c](../../src/game/enemies/targeting/targeting.c) | Called by Enemy\_ScoreTargetInView. Calls func\_00605490 |
| `func_006295B0` | `game` 006295B0 | 217 | [scissortail_2.c](../../src/game/enemies/scissortail/scissortail_2.c) | Called by update\_aligned\_actor. Calls Enemy\_FindAttacker, clear\_class\_zero\_actor\_d2c\_word\_candidate, Enemy\_ApplyHitDamage |
| `func_006C27B0` | `game` 006C27B0 | 217 | [thanatos_6_f1.c](../../src/game/enemies/thanatos/thanatos_6_f1.c) | Calls tick\_actor\_animation\_tracks\_candidate, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, Effect\_SpawnWithCounter |
| `func_005A2DF0` | `game` 005A2DF0 | 218 | [caterpillar_flinch_back.c](../../src/game/enemies/caterpillar/caterpillar_flinch_back.c) | Calls Enemy\_RunHitReaction, Player\_CountHit, Caterpillar\_SetMotion |
| `func_005ED270` | `game` 005ED270 | 221 | [licker.c](../../src/game/enemies/licker/licker.c) | Calls request\_actor\_61c3e0\_motion\_with\_transition\_blend\_or\_advance\_candidate\_005F2810, activate\_actor\_animation\_track\_banks, Nav\_NextPoint |
| `sample_two_actor_joint_surface_heights_and_approach_incline_angles_candidate` | `game` 00679960 | 221 | [zombie.c](../../src/game/enemies/zombie/zombie.c) | Its name says: sample two actor joint surface heights and approach incline angles |
| `func_005ECC20` | `game` 005ECC20 | 223 | [licker_jump_down.c](../../src/game/enemies/licker/licker_jump_down.c) | Calls request\_actor\_61c3e0\_motion\_with\_transition\_blend\_or\_advance\_candidate\_005F2810, tick\_actor\_animation\_tracks\_candidate, Licker\_RestoreStepMotion |
| `func_00626050` | `game` 00626050 | 223 | [scissortail_2.c](../../src/game/enemies/scissortail/scissortail_2.c) | Calls select\_category\_motion\_with\_previous\_state\_blend\_and\_special\_initial\_frame\_policy, activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate |
| `select_actor_surface_variant_transition_from_target_geometry_candidate` | `game` 0057E3E0 | 224 | [actions_f1.c](../../src/game/enemies/gamma_hunter/actions_f1.c) | Its name says: select actor surface variant transition from target geometry |
| `tick_six_node_curve_phases_and_random_heading_wander` | `game` 00663A40 | 224 | [low_zombie_update_crowd_f1.c](../../src/game/enemies/low_zombie_update_crowd_f1.c) | Its name says: tick six node curve phases and random heading wander |
| `prepare_actor_61c3e0_goal_distance_scale_and_pitch_blended_action_candidate` | `game` 005F28F0 | 225 | [licker_choose_and_start.c](../../src/game/enemies/licker/licker_choose_and_start.c) | Its name says: prepare actor 61c3e0 goal distance scale and pitch blended action |
| `probe_oriented_lateral_segment_and_admit_turn_on_height_or_missing_contact_candidate` | `game` 0062B4F0 | 225 | [scissortail_f1.c](../../src/game/enemies/scissortail/scissortail_f1.c) | Its name says: probe oriented lateral segment and admit turn on height or missing contact |
| `func_005F0B50` | `game` 005F0B50 | 229 | [licker.c](../../src/game/enemies/licker/licker.c) | Called by dispatch\_actor\_61c3e0\_root\_with\_surface\_modes\_and\_collision\_admission\_candidate. Calls Enemy\_FindAttacker, clear\_class\_zero\_actor\_d2c\_word\_candidate, Enemy\_ApplyHitDamage |
| `func_0057AA10` | `game` 0057AA10 | 230 | [gamma_hunter_resume_and_turn.c](../../src/game/enemies/gamma_hunter/gamma_hunter_resume_and_turn.c) | Calls GammaHunter\_PlayMotion, tick\_actor\_animation\_tracks\_candidate, activate\_actor\_animation\_track\_banks |
| `func_006C2410` | `game` 006C2410 | 230 | [thanatos_6_f1.c](../../src/game/enemies/thanatos/thanatos_6_f1.c) | Calls tick\_actor\_animation\_tracks\_candidate, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, Effect\_SpawnWithCounter |
| `classify_actor_state_tuple_for_snapshot_policy_candidate` | `game` 0060D820 | 231 | [enemy_damage_and_route_goal.c](../../src/game/enemies/common_update/enemy_damage_and_route_goal.c) | Its name says: classify actor state tuple for snapshot policy |
| `func_0057B140` | `game` 0057B140 | 232 | [gamma_hunter.c](../../src/game/enemies/gamma_hunter/gamma_hunter.c) | Calls shorten\_segment\_endpoint\_across\_grid\_lists\_and\_global\_list\_copy\_contact\_type\_candidate, Coll\_GetFloorHeight, GammaHunter\_StartAction |
| `func_006BFE80` | `game` 006BFE80 | 232 | [thanatos_6_f1.c](../../src/game/enemies/thanatos/thanatos_6_f1.c) | Calls Thing\_PickTarget, Nav\_NeighbourToward, tick\_actor\_animation\_tracks\_candidate |
| `probe_actor_61c3e0_forward_surface_transition_and_reposition_candidate` | `game` 005F11F0 | 234 | [licker_steps_f1.c](../../src/game/enemies/licker/licker_steps_f1.c) | Its name says: probe actor 61c3e0 forward surface transition and reposition |
| `func_0062CF10` | `game` 0062CF10 | 236 | [scissortail_f1.c](../../src/game/enemies/scissortail/scissortail_f1.c) | Called by Char\_UpdateHeldItem. Calls request\_authority\_actor\_controller\_vibration\_pattern\_from\_selector\_or\_resource\_candidate, construct\_positioned\_dual\_pool\_transient, ... |
| `func_006C0DA0` | `game` 006C0DA0 | 236 | [thanatos_8_f1.c](../../src/game/enemies/thanatos/thanatos_8_f1.c) | Calls Thing\_IsInView, Thanatos\_SetTurnToPoint, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks |
| `func_006BEE80` | `game` 006BEE80 | 238 | [thanatos_f1.c](../../src/game/enemies/thanatos/thanatos_f1.c) | Calls Enemy\_FindFirstPlayerInPlay, Thanatos\_Hide, func\_006C4300 |
| `func_00659040` | `game` 00659040 | 243 | [g_mutant_pattern_choice.c](../../src/game/enemies/g_mutant/g_mutant_pattern_choice.c) | Called by func\_00655B10. Calls compose\_actor\_model\_node\_basis\_from\_signed16\_angle\_triple\_candidate |
| `func_00673DB0` | `game` 00673DB0 | 252 | [zombie_chase_and_grab_hold_f1.c](../../src/game/enemies/zombie/zombie_chase_and_grab_hold_f1.c) | Calls Thing\_RotateVector, Zone\_Trigger, Enemy\_EnterState |
| `func_0057E760` | `game` 0057E760 | 255 | [actions_f1.c](../../src/game/enemies/gamma_hunter/actions_f1.c) | Called by GammaHunter\_FinishFall, primary\_three\_state3\_ballistic\_response\_away\_from\_bound\_entity\_candidate, GammaHunter\_LieDownStep. Calls Coll\_GetFloorHeight |
| `func_00626880` | `game` 00626880 | 256 | [scissortail_2.c](../../src/game/enemies/scissortail/scissortail_2.c) | Calls select\_category\_motion\_with\_previous\_state\_blend\_and\_special\_initial\_frame\_policy, tick\_actor\_animation\_tracks\_candidate, activate\_actor\_animation\_track\_banks |
| `func_005D5C20` | `game` 005D5C20 | 272 | [dog_action_dispatchers.c](../../src/game/enemies/dog/dog_action_dispatchers.c) | Calls Dog\_ChangeMotion, attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet, tick\_actor\_animation\_tracks\_candidate |
| `Zombie_SetWait` | `game` 006782F0 | 279 | [draft](../../src/game/enemies/zombie/zombie_hit_and_wait_f1.c#L300) | Sets an enemy's wait before its next move from its action and step: a fixed, random or difficulty-scaled number of frames (-1 when a downed fighter should not wait at all) |
| `func_00617440` | `game` 00617440 | 285 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, classify\_actor\_state\_tuple\_for\_snapshot\_policy\_candidate |
| `update_paired_same_yaw_two_descriptor_ground3_release_candidate` | `game` 00615840 | 286 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: update paired same yaw two descriptor ground3 release |
| `initialize_actor_655560_variant_resources_bounds_support_and_entry_state_candidate` | `game` 00624070 | 287 | [scissortail_f1.c](../../src/game/enemies/scissortail/scissortail_f1.c) | Its name says: initialize actor 655560 variant resources bounds support and entry state |
| `replay_roster_interaction_class_into_motion_wait_or_three_clip_chain` | `game` 00670FB0 | 287 | [zombie_hidden_waits_f1.c](../../src/game/enemies/zombie/zombie_hidden_waits_f1.c) | Its name says: replay roster interaction class into motion wait or three clip chain |
| `primary_three_state3_ballistic_response_away_from_bound_entity_candidate` | `game` 0057C390 | 290 | [shared_actions.c](../../src/game/enemies/gamma_hunter/shared_actions.c) | Its name says: primary three state3 ballistic response away from bound entity |
| `tick_actor_6055e0_secondary_five_approach_obstacle_and_reversal_candidate` | `game` 005D4F00 | 290 | [dog_f1.c](../../src/game/enemies/dog/dog_f1.c) | Its name says: tick actor 6055e0 secondary five approach obstacle and reversal |
| `func_006263D0` | `game` 006263D0 | 297 | [scissortail_2.c](../../src/game/enemies/scissortail/scissortail_2.c) | Calls select\_category\_motion\_with\_previous\_state\_blend\_and\_special\_initial\_frame\_policy, activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate |
| `func_00604870` | `game` 00604870 | 305 | [targeting_3.c](../../src/game/enemies/targeting/targeting_3.c) | Called by Enemy\_UpdatePlayerInterest. Calls Char\_IsOutOfGame, Thing\_MeasurePlayerDistance, Enemy\_DecayInterest |
| `choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate` | `game` 005D8060 | 315 | [actions_f1.c](../../src/game/enemies/dog/actions_f1.c) | Its name says: choose actor 6055e0 next action with policy cached target and turn interposition |
| `func_00612210` | `game` 00612210 | 317 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_006C15C0` | `game` 006C15C0 | 320 | [thanatos_5_f1.c](../../src/game/enemies/thanatos/thanatos_5_f1.c) | Calls Thing\_IsInView, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, or\_primary\_animation\_track\_flags\_82 |
| `func_006BF270` | `game` 006BF270 | 328 | [thanatos_2.c](../../src/game/enemies/thanatos/thanatos_2.c) | Calls send\_once\_actor\_event\_from\_four\_scenario\_tables\_candidate, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, EvFlag\_PutAsOurs |
| `actor_variant_e_six_phase_related_node_approach_and_rebound_candidate` | `game` 005B25E0 | 341 | [crow.c](../../src/game/enemies/crow/crow.c) | Its name says: actor variant e six phase related node approach and rebound |
| `func_005B1900` | `game` 005B1900 | 345 | [actions_f1.c](../../src/game/enemies/crow/actions_f1.c) | Calls Crow\_SetMotion, activate\_actor\_animation\_track\_banks, flGetHierarchySI |
| `func_005E2340` | `game` 005E2340 | 346 | [alpha_hunter.c](../../src/game/enemies/alpha_hunter/alpha_hunter.c) | Calls dispatch\_interaction\_update\_mode\_zero\_through\_five\_adapter\_candidate, AlphaHunter\_ChangeMotionNoBlend, activate\_actor\_animation\_track\_banks |
| `func_005B0F00` | `game` 005B0F00 | 347 | [crow.c](../../src/game/enemies/crow/crow.c) | Calls tick\_actor\_animation\_tracks\_candidate, Thing\_PickTarget, Crow\_SetMotion |
| `func_00612EF0` | `game` 00612EF0 | 354 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, classify\_actor\_state\_tuple\_for\_snapshot\_policy\_candidate |
| `select_target_or_fixed_upper_body_turn_and_interpolation_count_candidate` | `game` 005D98E0 | 358 | [dog_motion_and_actions.c](../../src/game/enemies/dog/dog_motion_and_actions.c) | Its name says: select target or fixed upper body turn and interpolation count |
| `func_005B2020` | `game` 005B2020 | 366 | [crow.c](../../src/game/enemies/crow/crow.c) | Calls Crow\_SetMotion, activate\_actor\_animation\_track\_banks, S16\_ClampAbs |
| `construct_actor_contact_visual_effect_transform_and_select_emitter_candidate` | `game` 006039D0 | 368 | [targeting.c](../../src/game/enemies/targeting/targeting.c) | Its name says: construct actor contact visual effect transform and select emitter |
| `load_scenario_emd_records_and_expand_selected_spawn_group_candidate` | `game` 00688640 | 369 | [draft](../../src/game/enemies/placement/placement_enemy_list.c#L128) | Loads the scenario's list of enemies from the disc (e%03d.emd, or sgl\_e%03d.emd offline) and copies the enemies of this difficulty and game variant into the table of enemy sets, noting where each ... |
| `update_paired_response_wait62_active63_and_release4_sequence_candidate` | `game` 00610AC0 | 377 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: update paired response wait62 active63 and release4 sequence |
| `func_006C0220` | `game` 006C0220 | 391 | [thanatos_6_f1.c](../../src/game/enemies/thanatos/thanatos_6_f1.c) | Calls Coll\_IsBlockedOnGrid0, Nav\_NextPoint, Thing\_IsInView |
| `func_00613480` | `game` 00613480 | 404 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_006180F0` | `game` 006180F0 | 407 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_00611B80` | `game` 00611B80 | 417 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `update_paired_opposite_yaw_one62_stage_then63_terminal_candidate` | `game` 006149F0 | 418 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: update paired opposite yaw one62 stage then63 terminal |
| `tick_actor_60f710_primary_seven_endpoint_or_point_selected_interaction_candidate` | `game` 005E29E0 | 425 | [alpha_hunter_move_action.c](../../src/game/enemies/alpha_hunter/alpha_hunter_move_action.c) | Its name says: tick actor 60f710 primary seven endpoint or point selected interaction |
| `update_paired_directional_offset_interpolation_yaw_and_health_events_candidate` | `game` 00618F60 | 433 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: update paired directional offset interpolation yaw and health events |
| `func_006C1AC0` | `game` 006C1AC0 | 456 | [thanatos_5_f1.c](../../src/game/enemies/thanatos/thanatos_5_f1.c) | Calls Thing\_IsInView, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, or\_primary\_animation\_track\_flags\_82 |
| `update_paired_same_yaw_two62_stages_then63_release_candidate` | `game` 006142B0 | 461 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: update paired same yaw two62 stages then63 release |
| `update_actor_paired_contact_response_phases_and_partner_signals_candidate` | `game` 0060F3F0 | 490 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: update actor paired contact response phases and partner signals |
| `update_paired_opposite_yaw_joint_alignment_then_recoil_and_directional_release_candidate` | `game` 00615080 | 495 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: update paired opposite yaw joint alignment then recoil and directional release |
| `func_00612710` | `game` 00612710 | 503 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `update_paired_timed_turn_wait62_response_with_three_release_branches_candidate` | `game` 00613AD0 | 504 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: update paired timed turn wait62 response with three release branches |
| `probe_actor_61c3e0_surface_basis_boundaries_and_three_segment_continuation_candidate` | `game` 005F15A0 | 506 | [licker_steps_f1.c](../../src/game/enemies/licker/licker_steps_f1.c) | Its name says: probe actor 61c3e0 surface basis boundaries and three segment continuation |
| `update_paired_directional_health_escape_and_terminal_motion_variants_candidate` | `game` 00618750 | 515 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: update paired directional health escape and terminal motion variants |
| `func_00658830` | `game` 00658830 | 515 | [g_mutant_pattern_choice.c](../../src/game/enemies/g_mutant/g_mutant_pattern_choice.c) | Called by func\_00655B10 |
| `func_006178C0` | `game` 006178C0 | 523 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_00629F70` | `game` 00629F70 | 588 | [scissortail_4.c](../../src/game/enemies/scissortail/scissortail_4.c) | Called by update\_aligned\_actor. Calls Scissortail\_BuildMatrixAndMove, probe\_sideways\_and\_turn, shorten\_segment\_endpoint\_across\_grid\_lists\_and\_global\_list\_copy\_contact\_type\_candidate |
| `instantiate_current_room_and_admitted_remote_emd_actor_nodes_and_sound_set_candidate` | `game` 00688C40 | 617 | [draft](../../src/game/enemies/placement/placement.c#L141) | Creates the enemies of the room the players have entered from its enemy sets, loading their assets and sounds, and the enemies other players' consoles have admitted |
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
| `CharModel_ClearSlot` | `game` 005BB710 | 42 | [draft](../../src/game/game_flow/game_setup/model_loading.c#L207) | Releases the model and the motion set held in a character slot and marks the slot empty |
| `MsgSet_LoadMoves` | `game` 005BFE90 | 42 | [draft](../../src/game/game_flow/game_setup/event_message_scene_f1.c#L120) | Copies up to 15 (value, extra) entries of a character's list into the message set of the same slot and counts them |
| `Msg_RunSetMoves` | `game` 005BDEA0 | 84 | [draft](../../src/game/game_flow/messages/message_frame.c#L97) | Each frame of a message: runs the moves of the sets that are due now |
| `configure_scene_actor` | `game` 005C0720 | 102 | [draft](../../src/game/game_flow/game_setup/event_message_scene_f1.c#L151) | Its name says: configure scene actor |
| `GamePhase_Playing` | `game` 005CDB90 | 171 | [draft](../../src/game/game_flow/room_change/game_phase_playing_f1.c#L31) | Phase 2: plays the game, or the map while it is open: runs the frame, counts the play time, and leaves for the message (4), the room change (3), the end of the scenario (12) or the exit (15) when ... |
| `Msg_BeginNext` | `game` 005BC140 | 185 | [draft](../../src/game/game_flow/messages/message_play.c#L255) | Takes the next queued message: collects the players it is for (those in the room of its item's owner, or all), loads it and starts the fade |
| `func_005C08C0` | `game` 005C08C0 | 205 | [message_load.c](../../src/game/game_flow/messages/message_load.c) | Called by Msg\_LoadEventFile |
| `func_005D15C0` | `game` 005D15C0 | 222 | [results_f1.c](../../src/game/game_flow/room_change/results_f1.c) | Called by func\_005CFB00. Calls ResultScreen\_DrawFrame, ScreenSprites\_Draw, ResultScreen\_DrawCursor |
| `Msg_RunThingMoves` | `game` 005BE4C0 | 248 | [draft](../../src/game/game_flow/messages/message_frame.c#L144) | Each frame of a message: runs the moves of the things that are due now |
| `func_005BC7D0` | `game` 005BC7D0 | 264 | [message_data.c](../../src/game/game_flow/messages/message_data.c) | Called by MsgPlay\_End, Msg\_PlayQueued. Calls Effect\_FreeAllInList, Msg\_ClearActors, Npcs\_ReleaseModels |
| `Msg_ReserveCharacters` | `game` 005C00E0 | 308 | [draft](../../src/game/game_flow/messages/message_actors_f1.c#L48) | When a message starts: reserves and sets up the characters its entries ask for (by id, or from the listed players) and tells the game which ids are taken |
| `func_005BF950` | `game` 005BF950 | 336 | [event_messages.c](../../src/game/game_flow/game_setup/event_messages.c) | Called by Msg\_LoadResources. Calls Msg\_ReserveCharacters, Msg\_ReleasePlayerModels, publish\_actor\_category\_model\_variant\_and\_pose\_dirty\_bytes |
| `func_005CECA0` | `game` 005CECA0 | 362 | [screen_pictures.c](../../src/game/game_flow/room_change/screen_pictures.c) | Called by GameTask\_RunPhase. Calls GamePhase\_Enter, func\_005CF250 |
| `func_005CF250` | `game` 005CF250 | 442 | [screen_pictures.c](../../src/game/game_flow/room_change/screen_pictures.c) | Called by func\_005CECA0. Calls GamePhase\_Enter, ErrorPicture\_Load, ErrorPicture\_Draw |
| `func_005D04B0` | `game` 005D04B0 | 536 | [results_f1.c](../../src/game/game_flow/room_change/results_f1.c) | Called by func\_005CFB00. Calls ResultScreen\_DrawFrame, ScreenSprites\_Draw, ResultScreen\_DrawPictureCursor |
| `func_005CFB00` | `game` 005CFB00 | 537 | [results_f1.c](../../src/game/game_flow/room_change/results_f1.c) | Called by GamePhase\_ShowResultsOnline. Calls ResultScreen\_CountEntries, ResultScreen\_DrawEventList, func\_005D04B0 |
| `func_005D0D10` | `game` 005D0D10 | 553 | [results_f1.c](../../src/game/game_flow/room_change/results_f1.c) | Called by func\_005CFB00. Calls ResultScreen\_DrawFrame, ScreenSprites\_Draw, ResultScreen\_DrawPictureCursor |
| `func_0034BBC0` | `submain` 0034BBC0 | 940 | [records.c](../../src/game/game_flow/records.c) | Calls get\_session\_mode\_byte, can\_show\_player, random\_number |

## Game: items

Items in the room and in the inventory.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `publish_actor_resource_contact_candidate_and_height_band_candidate` | `game` 00562E10 | 62 | [draft](../../src/game/items/room_items/room_items_f1.c#L96) | Its name says: publish actor resource contact candidate and height band |
| `consume_or_transform_resource_by_template_flags_candidate` | `game` 00584150 | 83 | [draft](../../src/game/items/inventory/inventory_f1.c#L133) | Its name says: consume or transform resource by template flags |
| `record_local_actor_resource_recipe` | `game` 005861E0 | 152 | [draft](../../src/game/items/inventory/inventory_3.c#L673) | After combining (kind, giving item arg), the file notes it unlocks for o's character (Log\_EventRecordWithValues): character 3's (kinds 15/16) and 4's (17-19), anyone's 0x19 |
| `sequence_selected_resource_disassociation_request_reply_and_action_two_five_candidate` | `game` 005C3610 | 187 | [item_actions.c](../../src/game/items/item_actions/item_actions.c) | Its name says: sequence selected resource disassociation request reply and action two five |
| `handle_selected_resource_self_or_near_actor_use_with_slot_cleanup_candidate` | `game` 005C2470 | 196 | [item_actions_4.c](../../src/game/items/item_actions/item_actions_4.c) | Its name says: handle selected resource self or near actor use with slot cleanup |
| `apply_resource_pair_quantity_operation_then_acquire_or_detach_owner_candidate` | `game` 005C4400 | 204 | [draft](../../src/game/items/item_actions/item_actions_5.c#L161) | Combines the room item `item` with the carried item `held`. `mode` 0 is our own character's request and 1 another player's |
| `swap_owned_resource_contents_with_peer_claims_and_authority_reporting_candidate` | `game` 005C4B00 | 248 | [item_actions_7.c](../../src/game/items/item_actions/item_actions_7.c) | Its name says: swap owned resource contents with peer claims and authority reporting |
| `handle_selected_resource_pair_immediate_recipe_or_deferred_action_and_cleanup_candidate` | `game` 005C3150 | 281 | [item_actions_4.c](../../src/game/items/item_actions/item_actions_4.c) | Its name says: handle selected resource pair immediate recipe or deferred action and cleanup |
| `tick_owned_weapon_instance_six_parts_six_wmd_channels_and_matrices_candidate` | `game` 00682230 | 281 | [draft](../../src/game/items/items_2.c#L31) | Its name says: tick owned weapon instance six parts six wmd channels and matrices |
| `test_actor_inventory_resource_predicate_by_selector_candidate` | `game` 00584E00 | 320 | [inventory_5.c](../../src/game/items/inventory/inventory_5.c) | Its name says: test actor inventory resource predicate by selector |
| `pickup_confirmation_ui_service` | `game` 005C3C70 | 329 | [item_actions.c](../../src/game/items/item_actions/item_actions.c) | Its name says: pickup confirmation ui service |
| `consume_actor_content_one_nine_eight_with_parameterized_instance_paths_candidate` | `game` 005C5560 | 329 | [item_actions.c](../../src/game/items/item_actions/item_actions.c) | Its name says: consume actor content one nine eight with parameterized instance paths |
| `consume_current_actor_resource_with_cross_room_and_parameterized_instance_paths_candidate` | `game` 005C4FB0 | 363 | [item_actions.c](../../src/game/items/item_actions/item_actions.c) | Its name says: consume current actor resource with cross room and parameterized instance paths |
| `classify_ordered_resource_pair_deferred_action_and_reorder_id_bytes_candidate` | `game` 005C2940 | 513 | [item_actions_4.c](../../src/game/items/item_actions/item_actions_4.c) | Its name says: classify ordered resource pair deferred action and reorder id bytes |

## Game: not sorted yet

Code whose place nobody has worked out yet.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `collision_proxy_publish_grid_object` | `game` 00595530 | 32 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_19.c#L59) | Passes a grid proxy's mode and flag on to its owner, unless the room's counter is full or the owner already has that mode |
| `RoomData_CopyThreeTables` | `game` 0055FB60 | 35 | [draft](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c#L959) | Copies a block's three tables to a new place and points the result at the copies |
| `func_00571900` | `game` 00571900 | 43 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Calls Actor\_QueueReaction |
| `Char_TurnToGridExitSide` | `game` 005955B0 | 58 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_34_f1.c#L710) | Turns a character that touches a grid object toward the side it leaves by: picks the exit side of the object's rectangle, and when that side is free sets the character's step and saved facing (0, ... |
| `Count_PushContact` | `game` 00595410 | 69 | [collision_and_npc_movement.c](../../src/game/not_sorted_yet/collision_and_npc_movement.c) | Its name says: Count PushContact |
| `Job_AskThenRecoverPlayer` | `game` 00544A80 | 77 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_27_f1.c#L220) | A job that asks the player to confirm: when the character's status lacks bit 2 it shows its first message and ends; otherwise it asks, and on the answer that continues it restores the character ... |
| `Npc_WayStand` | `game` 0058C380 | 78 | [draft](../../src/game/not_sorted_yet/collision_and_npc_movement.c#L1162) | Way 0 (standing about): after two frames, a character not busy with something (actions 3-5, 7) goes back to standing |
| `select_admitted_response_motion_avoiding_previous_candidate_from_direction_and_impact_class` | `game` 005A6840 | 89 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_13.c#L479) | Its name says: select admitted response motion avoiding previous candidate from direction and impact class |
| `spawn_actor_linked_effects_at_transformed_offset_with_per_actor_timers_candidate` | `game` 005883E0 | 100 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Its name says: spawn actor linked effects at transformed offset with per actor timers |
| `CodeEntry_EditDigitsAndRedrawLine` | `game` 005729D0 | 104 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_f1.c#L1269) | The same as CodeEntry\_EditDigitsWithRedraw, redrawing with CodeEntry\_RedrawLine |
| `CodeEntry_EditDigitsAndWriteGlyphs` | `game` 006C98C0 | 104 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_f1.c#L1295) | The same as CodeEntry\_EditDigitsWithRedraw, redrawing with CodeEntry\_WriteGlyphs |
| `CodeInput_EditDigits` | `game` 00586C80 | 109 | [draft](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c#L1414) | Lets the player edit a four-digit code: up and down change the digit under the cursor (0 up to a limit, wrapping), left and right move the cursor, confirm moves on and cancel goes back to a step; ... |
| `tick_message_audio75_and_flag60_set_clear_with_twenty_count_followup_candidate` | `game` 005873F0 | 113 | [not_sorted_yet_43_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_43_f1.c) | Its name says: tick message audio75 and flag60 set clear with twenty count followup |
| `update_actor_record_position_from_resolved_interaction_descriptor_candidate` | `game` 00576820 | 115 | [not_sorted_yet_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_f1.c) | Its name says: update actor record position from resolved interaction descriptor |
| `Room_StartPairCurveOnce` | `game` 00545840 | 121 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_f1.c#L1059) | The first time a player enters one of the listed room pairs, raises the pair's event flag and starts a task that moves a room model along a curve, with a sound; returns the kind it started (2 when ... |
| `initialize_work_owner_flags_from_random_masks_and_mutable_policy_table_candidate` | `game` 00544770 | 122 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Its name says: initialize work owner flags from random masks and mutable policy table |
| `tick_alternate_actor_category_twenty_one_return_route_candidate` | `game` 006CC5D0 | 122 | [not_sorted_yet_29_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_29_f1.c) | Its name says: tick alternate actor category twenty one return route |
| `func_005A7B30` | `game` 005A7B30 | 125 | [not_sorted_yet_2.c](../../src/game/not_sorted_yet/not_sorted_yet_2.c) | Calls Task\_Free, func\_00680CA0, func\_006808F0 |
| `seed_visit_threshold_random_flag_choices_and_player_permutation_candidate` | `game` 00587FC0 | 126 | [not_sorted_yet_13.c](../../src/game/not_sorted_yet/not_sorted_yet_13.c) | Its name says: seed visit threshold random flag choices and player permutation |
| `func_006CC240` | `game` 006CC240 | 126 | [not_sorted_yet_38_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_38_f1.c) | Calls EvFlag\_PutAsOurs, Job\_Clear |
| `func_00542390` | `game` 00542390 | 128 | [not_sorted_yet_27_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_27_f1.c) | Called by Leechman\_Init, Leechman\_EnterAtPlace, Leechman\_EmergeAtSpawnPoint. Calls Effect\_AllocForId, Effect\_SelectVariant, Effect\_FindDefinition |
| `spawn_matrix_index_effect54_52_and_ten_randomized_53_parts_candidate` | `game` 005AF390 | 129 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Its name says: spawn matrix index effect54 52 and ten randomized 53 parts |
| `func_005A7D80` | `game` 005A7D80 | 132 | [effects_pools_and_room_camera.c](../../src/game/not_sorted_yet/effects_pools_and_room_camera.c) | Called by func\_005A7D30, func\_005A7D70. Calls Task\_Free, func\_00680CA0 |
| `tick_two_counter_driven_child_models_and_complete_flag_pair_candidate` | `game` 00586F00 | 133 | [not_sorted_yet_34_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_34_f1.c) | Its name says: tick two counter driven child models and complete flag pair |
| `apply_joint_effect_piece_program_rgb_transform_and_optional_camera_offset_candidate` | `game` 005427C0 | 134 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_f1.c#L962) | Fills a part of a joint effect from the effect's track at `index` (counted from 1): its position (with the effect's own offset), colour, angles and scale, pushed toward the camera unless the part ... |
| `tick_work_confirmation_publish_primary_bank_and_session_flags_with_distinct_cleanup_paths_candidate` | `game` 00545C80 | 139 | [not_sorted_yet_16.c](../../src/game/not_sorted_yet/not_sorted_yet_16.c) | Its name says: tick work confirmation publish primary bank and session flags with distinct cleanup paths |
| `func_006C7100` | `game` 006C7100 | 140 | [not_sorted_yet_29_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_29_f1.c) | Calls bind\_model\_slot\_to\_external\_pose\_and\_copy\_current\_pose, unbind\_model\_slot\_and\_clear\_external\_pose\_pointer, Task\_Free |
| `admit_collision_proxy_by_actor_class_policy_and_local_identity_candidate` | `game` 005924E0 | 141 | [trigger_zones.c](../../src/game/not_sorted_yet/trigger_zones.c) | Its name says: admit collision proxy by actor class policy and local identity |
| `func_005AF150` | `game` 005AF150 | 143 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Called by AlphaHunter\_AppearAfterDelay. Calls Effect\_Spawn, Effect\_AllocForId, Effect\_SelectVariant |
| `tick_item135_admission_channel_two_prompt_and_delayed_consumption_candidate` | `game` 00587C10 | 144 | [job_step_room18visit_gate.c](../../src/game/not_sorted_yet/job_step_room18visit_gate.c) | Its name says: tick item135 admission channel two prompt and delayed consumption |
| `Zone_SetFlagOnEntry` | `game` 005939C0 | 145 | [draft](../../src/game/not_sorted_yet/trigger_zones.c#L692) | A zone of kind 3 that a character steps into: sets an event flag or a player flag that the zone names, and optionally shows a message, for the characters it is meant for |
| `tick_FB7_three_explicit_yaw_alignment_and_control_request_completion_candidate` | `game` 0058CA60 | 146 | [not_sorted_yet_2.c](../../src/game/not_sorted_yet/not_sorted_yet_2.c) | Its name says: tick FB7 three explicit yaw alignment and control request completion |
| `tick_work_confirm_swap_numeric_sequence_signal_flag_and_delayed_message_candidate` | `game` 00545A30 | 147 | [not_sorted_yet_16.c](../../src/game/not_sorted_yet/not_sorted_yet_16.c) | Its name says: tick work confirm swap numeric sequence signal flag and delayed message |
| `func_005DE430` | `game` 005DE430 | 147 | [effects_pools_and_room_camera.c](../../src/game/not_sorted_yet/effects_pools_and_room_camera.c) | Calls Thing\_UpdateTargetRelation, Enemy\_DecayKnockDown, AlphaHunter\_SetStepTimers |
| `tick_actor_owned_effect_channel_parent_state_latch_and_five_tick_mirror_spawn_candidate` | `game` 00542030 | 151 | [not_sorted_yet_27_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_27_f1.c) | Its name says: tick actor owned effect channel parent state latch and five tick mirror spawn |
| `compute_flat_table_distance_scaled_contact_value_candidate` | `game` 005785B0 | 154 | [not_sorted_yet_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_f1.c) | Its name says: compute flat table distance scaled contact value |
| `tick_actor_category_three_paired_model_slot_visibility_blink_candidate` | `game` 006C82F0 | 156 | [not_sorted_yet_36_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_36_f1.c) | Its name says: tick actor category three paired model slot visibility blink |
| `choose_forward_xz_rectangle_exit_side_and_inset_target_candidate` | `game` 0054D5A0 | 159 | [collision_and_npc_movement.c](../../src/game/not_sorted_yet/collision_and_npc_movement.c) | Its name says: choose forward xz rectangle exit side and inset target |
| `func_005B3700` | `game` 005B3700 | 159 | [variant_e_motion_chain_f1.c](../../src/game/not_sorted_yet/variant_e_motion_chain_f1.c) | Calls Crow\_SetMotion, activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate |
| `tick_work_confirmation_wait_for_actor_readiness_then_publish_owner_and_bank_flags_candidate` | `game` 00545480 | 161 | [not_sorted_yet_27_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_27_f1.c) | Its name says: tick work confirmation wait for actor readiness then publish owner and bank flags |
| `Job_WatchRoomCounterWithBurstsB` | `game` 005714D0 | 162 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_29_f1.c#L436) | The same job as Job\_WatchRoomCounterWithBurstsA with another set of effects, sounds and event flags (0x105 at 80, 0x104 at 0) |
| `func_005A8590` | `game` 005A8590 | 167 | [char_blend_two_motions_f1.c](../../src/game/not_sorted_yet/char_blend_two_motions_f1.c) | Calls ItemObj\_New, ItemObj\_Free, Task\_Free |
| `spawn_table_selected_actor_effect_and_position_notification_candidate` | `game` 005AD030 | 167 | [char_lerp_breath_nodes.c](../../src/game/not_sorted_yet/char_lerp_breath_nodes.c) | Its name says: spawn table selected actor effect and position notification |
| `Shot_FlyStraightThenReplace` | `game` 00553FD0 | 170 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_f1.c#L590) | Flies a thrown pose effect forward 50 units a frame; when its time runs out or it hits, it is replaced by the effect a table names (a white flash for 0x6B) or is released |
| `tick_channel_one_transition_message_and_flag_cleanup_sequence_candidate` | `game` 00587940 | 177 | [job_step_room18visit_gate.c](../../src/game/not_sorted_yet/job_step_room18visit_gate.c) | Its name says: tick channel one transition message and flag cleanup sequence |
| `func_005ADBA0` | `game` 005ADBA0 | 178 | [not_sorted_yet_2.c](../../src/game/not_sorted_yet/not_sorted_yet_2.c) | Called by dispatch\_actor\_contact\_effect\_type\_to\_bounded\_emission\_helpers\_candidate. Calls Effect\_SpawnStandard, Effect\_SetTint, Effect\_Spawn |
| `func_00548520` | `game` 00548520 | 179 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Called by launch\_pose\_arc\_toward\_selected\_actor\_then\_emit\_four\_landing\_children, tick\_upward\_falling\_pose\_work, Shot\_StepDropBelowFloor. Calls Coll\_GetFloorHeight, Effect\_SpawnStandard, ... |
| `func_00573F40` | `game` 00573F40 | 179 | [not_sorted_yet_2.c](../../src/game/not_sorted_yet/not_sorted_yet_2.c) | Calls create\_callback\_task, resolve\_resource\_byte\_id\_table32, Effect\_Spawn |
| `func_005DE680` | `game` 005DE680 | 180 | [effects_pools_and_room_camera.c](../../src/game/not_sorted_yet/effects_pools_and_room_camera.c) | Calls AlphaHunter\_ClearAim, AlphaHunter\_ChangeMotion, AlphaHunter\_SetStepTimers |
| `Job_WatchRoomCounterWithBurstsA` | `game` 005711F0 | 181 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_29_f1.c#L364) | A job that watches one of the room's counters |
| `spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate` | `game` 005ACD50 | 181 | [char_lerp_breath_nodes.c](../../src/game/not_sorted_yet/char_lerp_breath_nodes.c) | Its name says: spawn contact style effect group with special resources and mutable position |
| `spawn_actor_effect_c6_with_random_mode_count_candidate` | `game` 005AD5B0 | 181 | [not_sorted_yet_32_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_32_f1.c) | Its name says: spawn actor effect c6 with random mode count |
| `tick_channel_gated_actor_pose_request_three_with_saved_cleanup_phase_candidate` | `game` 00589770 | 186 | [not_sorted_yet_13.c](../../src/game/not_sorted_yet/not_sorted_yet_13.c) | Its name says: tick channel gated actor pose request three with saved cleanup phase |
| `find_nearest_radius_triangle_contact_in_filtered_record_list_candidate` | `game` 0054D820 | 193 | [collision_and_npc_movement.c](../../src/game/not_sorted_yet/collision_and_npc_movement.c) | Its name says: find nearest radius triangle contact in filtered record list |
| `dispatch_actor_contact_effect_type_to_bounded_emission_helpers_candidate` | `game` 005AC3D0 | 193 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Its name says: dispatch actor contact effect type to bounded emission helpers |
| `Job_MoveRoomLift` | `game` 006C90C0 | 193 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_29_f1.c#L861) | Runs the lift of a puzzle room while a player is in room 62: it raises or lowers the room's models, and when its time is up sets its event flag and ends |
| `func_005549B0` | `game` 005549B0 | 194 | [not_sorted_yet_12.c](../../src/game/not_sorted_yet/not_sorted_yet_12.c) | Calls Effect\_AllocForId, Effect\_UpdateOnJoint, release\_room\_gated\_effect\_resources |
| `dispatch_nine_contact_effect_styles_and_construct_resource_children_candidate` | `game` 005AC8D0 | 194 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Its name says: dispatch nine contact effect styles and construct resource children |
| `func_00570960` | `game` 00570960 | 196 | [not_sorted_yet_2.c](../../src/game/not_sorted_yet/not_sorted_yet_2.c) | Calls create\_callback\_task, resolve\_resource\_byte\_id\_table32, PlayerFlag\_Put |
| `select_resource_use_action_from_quantity_class_template_and_character_flags` | `game` 005562F0 | 197 | [not_sorted_yet_17.c](../../src/game/not_sorted_yet/not_sorted_yet_17.c) | Its name says: select resource use action from quantity class template and character flags |
| `Zone_StartDoorWalkFromKind1` | `game` 005921B0 | 202 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_f1.c#L712) | Hands the character standing in a door's zone its door: the door's id, motion, facing and where to start; for this machine's own character it also notes the room it goes to, and raises the zone's ... |
| `tick_actor_category_eight_four_digit_code_entry_candidate` | `game` 006C9530 | 203 | [not_sorted_yet_29_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_29_f1.c) | Its name says: tick actor category eight four digit code entry |
| `Char_GetStrideFrame` | `game` 005A6FF0 | 204 | [draft](../../src/game/not_sorted_yet/collision_and_npc_movement.c#L1415) | The frame a switch to motion (0x2003, 0x2005, 0x2010, 0x2013) starts on, keeping the stride's phase from the current one; else Char\_MapFrameToMotion's |
| `Zone_ShowMessageOnEntry` | `game` 00593FE0 | 205 | [draft](../../src/game/not_sorted_yet/trigger_zones.c#L763) | A zone of kind 5 that a character steps into: shows its message (picked by a flag, an item or an event, per character, or one of a run counted by visits), forces a room camera when the zone names ... |
| `func_00547680` | `game` 00547680 | 207 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Calls Effect\_StepKeyedChannel |
| `func_00547AA0` | `game` 00547AA0 | 208 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Called by Effect\_StartWithNoMotion. Calls Effect\_SampleTrackPose, Eff\_SamplePieceChannels, func\_00547E10 |
| `func_006CBF00` | `game` 006CBF00 | 208 | [not_sorted_yet_38_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_38_f1.c) | Calls count\_matching\_resource\_contents\_across\_actor\_four\_and\_thirty\_two\_slot\_banks\_candidate, test\_mode\_selected\_active\_actor\_ba4\_flag\_one\_thousand\_candidate, PlayerFlag\_Put |
| `Char_FindThingInView` | `game` 0062D700 | 209 | [draft](../../src/game/not_sorted_yet/character_common_work.c#L87) | The nth enemy in o's view, nearest first, or NULL. It has to be up and about (0xC94 bit 0 clear), within range, at most 300 above and 100 below, in sight, and within half of fov of o's heading: by ... |
| `Enemy_RunKnockbacks` | `game` 00577870 | 212 | [draft](../../src/game/not_sorted_yet/enemy_messages_knockback_and_motions.c#L195) | Runs an enemy's two knockbacks (a push that fades out), with their strengths in defs |
| `func_006C77D0` | `game` 006C77D0 | 215 | [not_sorted_yet_32_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_32_f1.c) | Calls create\_callback\_task, resolve\_resource\_byte\_id\_table32, PlayerFlag\_Put |
| `func_00590D90` | `game` 00590D90 | 216 | [trigger_zones.c](../../src/game/not_sorted_yet/trigger_zones.c) | Calls Zone\_Alloc, create\_type84\_proxy, create\_inactive\_type85\_proxy |
| `actor_align_target_then_motion02ff_and_return_base_candidate` | `game` 0054ECE0 | 221 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Its name says: actor align target then motion02ff and return base |
| `func_00542D20` | `game` 00542D20 | 223 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Calls integrate\_local\_effect\_motion |
| `collision_proxy_consume_query_or_destroy_inventory_content_and_publish_flag_candidate` | `game` 00593C10 | 226 | [trigger_zones.c](../../src/game/not_sorted_yet/trigger_zones.c) | Its name says: collision proxy consume query or destroy inventory content and publish flag |
| `func_005510C0` | `game` 005510C0 | 228 | [not_sorted_yet_8.c](../../src/game/not_sorted_yet/not_sorted_yet_8.c) | Called by resolve\_interaction\_pose\_through\_two\_id\_banks\_candidate |
| `RoomCamera_UpdateOverride` | `game` 0058E420 | 228 | [draft](../../src/game/not_sorted_yet/effects_pools_and_room_camera.c#L660) | Once a frame, runs the room camera's special views: following a character who uses an item (kind 1) or goes through a door (kind 2), a timed forced camera (kinds 3 and 4) and a camera task with four ... |
| `func_005489B0` | `game` 005489B0 | 229 | [effects_pools_and_room_camera.c](../../src/game/not_sorted_yet/effects_pools_and_room_camera.c) | Called by func\_00548970. Calls Coll\_GetFloorHeight, request\_actor\_bank\_twelve\_sound\_at\_explicit\_position\_when\_actor\_tags\_present, Effect\_Spawn |
| `push_shape_contacts_outside_sliding_model_xz_rectangle_candidate` | `game` 00575980 | 229 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Its name says: push shape contacts outside sliding model xz rectangle |
| `func_005E31F0` | `game` 005E31F0 | 231 | [func_005E30B0_f1.c](../../src/game/not_sorted_yet/func_005E30B0_f1.c) | Called by func\_005DE430. Calls Enemy\_FindAttacker, clear\_class\_zero\_actor\_d2c\_word\_candidate, Enemy\_ApplyHitDamage |
| `render_registered_timer_digits_or_pulsing_status_glyph_candidate` | `game` 00589FB0 | 232 | [not_sorted_yet_11.c](../../src/game/not_sorted_yet/not_sorted_yet_11.c) | Its name says: render registered timer digits or pulsing status glyph |
| `solve_two_link_model_constraint` | `game` 005A5380 | 239 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_2.c#L1509) | The chain's first bone: aims the two bones at the target (0xAC), bending at the middle by the cosine rule, or straight when it is out of reach; the up vector by mode (0 none, 1 in the parent's frame, ... |
| `spawn_table_counted_directional_type19_effect_burst_candidate` | `game` 005ADE70 | 241 | [not_sorted_yet_2.c](../../src/game/not_sorted_yet/not_sorted_yet_2.c) | Its name says: spawn table counted directional type19 effect burst |
| `create_type84_proxy` | `game` 00595710 | 243 | [draft](../../src/game/not_sorted_yet/trigger_zones.c#L400) | For a door zone (kind 0), makes a zone of kind 0x84: the same box in the door model's frame, with its two corners nearest the model's plane pushed half its depth out and the other two four depths in |
| `func_006CBB10` | `game` 006CBB10 | 251 | [not_sorted_yet_38_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_38_f1.c) | Calls publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, Actor\_QueueReaction, create\_callback\_task |
| `apply_ordered_action_two_control_resource_target_and_repeat_timing_policy` | `game` 00555210 | 256 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_f1.c#L325) | The standing ready-weapon action of a player: takes the weapon out, starts the aim, the fire or the reload from the buttons, and counts down the repeat delay |
| `spawn_category_selected_effect8f_and_seeded90_cloud_candidate` | `game` 005AF890 | 256 | [motions_shots_and_room_part_tasks.c](../../src/game/not_sorted_yet/motions_shots_and_room_part_tasks.c) | Its name says: spawn category selected effect8f and seeded90 cloud |
| `Job_AskThreeChoicesThenReply` | `game` 00545050 | 266 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_27_f1.c#L388) | A job that asks a three-answer question |
| `Zone_Trigger` | `game` 005ABBE0 | 268 | [draft](../../src/game/not_sorted_yet/collision_and_npc_movement.c#L1590) | Sets off the trigger zone that a character or enemy of the given kind steps into at a position (the first by its order number, within 200 units below to its bottom); r is the reach for the round zones |
| `query_grid_a_radius_contact_with_fixed_two_by_two_neighborhood_candidate` | `game` 0054DB30 | 271 | [collision_and_npc_movement.c](../../src/game/not_sorted_yet/collision_and_npc_movement.c) | Its name says: query grid a radius contact with fixed two by two neighborhood |
| `tick_channel_gated_actor_pose_action_with_retained_cleanup_phase_candidate` | `game` 00589320 | 275 | [not_sorted_yet_13.c](../../src/game/not_sorted_yet/not_sorted_yet_13.c) | Its name says: tick channel gated actor pose action with retained cleanup phase |
| `func_005508A0` | `game` 005508A0 | 276 | [not_sorted_yet_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_f1.c) | Called by dispatch\_interaction\_update\_mode\_zero\_through\_five\_adapter\_candidate, route\_encoded\_interaction\_id\_to\_kind0\_or\_kind1\_actor\_placement. Calls Actor\_QueueReaction |
| `construct_two_link_constraint_frames` | `game` 005A5740 | 279 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_2.c#L1617) | (angle goes in f12 wherever it is listed; listed third, callers load it first, as the original does) |
| `actor_action_three_secondary_dispatch` | `game` 005961F0 | 281 | [trigger_zones.c](../../src/game/not_sorted_yet/trigger_zones.c) | Its name says: actor action three secondary dispatch |
| `select_actor_resource_pose_motion_and_secondary_channel_pair_candidate` | `game` 005A69B0 | 286 | [collision_and_npc_movement.c](../../src/game/not_sorted_yet/collision_and_npc_movement.c) | Its name says: select actor resource pose motion and secondary channel pair |
| `query_owner_bound_angular_contact_volume_with_scene_length_clipping_candidate` | `game` 005AB3C0 | 286 | [not_sorted_yet_13.c](../../src/game/not_sorted_yet/not_sorted_yet_13.c) | Its name says: query owner bound angular contact volume with scene length clipping |
| `Char_ApplyMotionRef` | `game` 005A4890 | 289 | [draft](../../src/game/not_sorted_yet/motions_shots_and_room_part_tasks.c#L1412) | Starts motion reference m on a character: sets its move per frame and the motions of its tracks |
| `func_005539F0` | `game` 005539F0 | 290 | [not_sorted_yet_17.c](../../src/game/not_sorted_yet/not_sorted_yet_17.c) | Called by Shot\_Update. Calls Coll\_GetFloorHeight, create\_shot, construct\_actor\_surface\_tagged\_orange |
| `tick_work_four_digit_flag_selected_code_confirmation_candidate` | `game` 00544BC0 | 291 | [not_sorted_yet_27_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_27_f1.c) | Its name says: tick work four digit flag selected code confirmation |
| `Zone_StartReactionOnTouch` | `game` 00594320 | 294 | [trigger_zones.c](../../src/game/not_sorted_yet/trigger_zones.c) | Its name says: Zone StartReactionOnTouch |
| `func_005534E0` | `game` 005534E0 | 299 | [not_sorted_yet_12.c](../../src/game/not_sorted_yet/not_sorted_yet_12.c) | Called by Shot\_Update. Calls attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet, add\_rotated\_local\_velocity\_to\_pose\_work\_xyz, Coll\_GetFloorHeight |
| `integrate_type7_local_displacement_apply_two_contact_queries_and_throttle_sound` | `game` 0055E580 | 309 | [not_sorted_yet_27_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_27_f1.c) | Its name says: integrate type7 local displacement apply two contact queries and throttle sound |
| `update_child_resource65_delay_follow_and_detach_work_candidate` | `game` 0054FBF0 | 312 | [eff_spawn_bone_follow65_f1.c](../../src/game/not_sorted_yet/eff_spawn_bone_follow65_f1.c) | Its name says: update child resource65 delay follow and detach work |
| `func_0054F340` | `game` 0054F340 | 316 | [effects_pools_and_room_camera.c](../../src/game/not_sorted_yet/effects_pools_and_room_camera.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `query_owner_bound_segment_with_actor_region_margin_and_scene_effects_candidate` | `game` 005AAE60 | 343 | [not_sorted_yet_13.c](../../src/game/not_sorted_yet/not_sorted_yet_13.c) | Its name says: query owner bound segment with actor region margin and scene effects |
| `tick_actor_category_thirteen_binary_model_selection_sequence_candidate` | `game` 006CB420 | 381 | [job_step_pair_vertical_curve.c](../../src/game/not_sorted_yet/job_step_pair_vertical_curve.c) | Its name says: tick actor category thirteen binary model selection sequence |
| `SoundSource_BoxContainsPoint` | `game` 00543F60 | 412 | [draft](../../src/game/not_sorted_yet/task_pool_room_sound_and_camera_control.c#L457) | Tells whether a point (10 units up) is inside a sound source's box (eight corners, tested face by face) |
| `select_interaction_response_code_from_actor_policy_and_contact_candidate` | `game` 00575E40 | 475 | [not_sorted_yet_14.c](../../src/game/not_sorted_yet/not_sorted_yet_14.c) | Its name says: select interaction response code from actor policy and contact |
| `func_00546210` | `game` 00546210 | 476 | [not_sorted_yet_27_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_27_f1.c) | Calls close\_status\_menu, find\_linked\_interaction\_proxy\_kind\_one\_by\_id\_candidate, set\_actor\_xyz\_and\_clear\_delta |
| `func_006C7B30` | `game` 006C7B30 | 492 | [not_sorted_yet_32_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_32_f1.c) | Calls Job\_Clear, close\_status\_menu, find\_linked\_interaction\_proxy\_kind\_one\_by\_id\_candidate |
| `Zone_StartInteractionForCharacter` | `game` 005947C0 | 574 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_29_f1.c#L553) | Starts what a zone of a given kind asks of the character that steps into it: kinds 3 and 4 start a timed job; kinds 2, 13, 14, 26, 27, 31, 33 and 34 aim the character at the zone (some also set ... |
| `func_0054B5C0` | `game` 0054B5C0 | 619 | [collision_and_npc_movement.c](../../src/game/not_sorted_yet/collision_and_npc_movement.c) | Called by query\_owner\_bound\_angular\_contact\_volume\_with\_scene\_length\_clipping\_candidate. Calls Coll\_IsBlockedOnGrid0, resolve\_directed\_angular\_volume\_contact\_point\_candidate, Coll\_GetPairKind |
| `func_0054AB30` | `game` 0054AB30 | 633 | [not_sorted_yet_12.c](../../src/game/not_sorted_yet/not_sorted_yet_12.c) | Called by query\_cached\_owner\_point\_sweep\_with\_radius\_against\_actors\_and\_scene\_candidate. Calls step\_toward\_point, find\_segment\_sphere\_boundary\_point\_with\_additional\_admission\_margin\_candidate, ... |
| `tick_actor_category_twelve_two_stage_twelve_position_rotation_puzzle_candidate` | `game` 006CA940 | 695 | [job_step_pair_vertical_curve.c](../../src/game/not_sorted_yet/job_step_pair_vertical_curve.c) | Its name says: tick actor category twelve two stage twelve position rotation puzzle |
| `func_005E8620` | `game` 005E8620 | 736 | [effects_pools_and_room_camera.c](../../src/game/not_sorted_yet/effects_pools_and_room_camera.c) | Called by Enemy\_RunMotionEvents. Calls Enemy\_PlaySoundAtFrame |
| `tick_actor_category_ten_three_condition_model_reveal_sequence_candidate` | `game` 006C9C80 | 744 | [not_sorted_yet_22.c](../../src/game/not_sorted_yet/not_sorted_yet_22.c) | Its name says: tick actor category ten three condition model reveal sequence |
| `Zone_OnDoorTouched` | `game` 005929E0 | 974 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_34_f1.c#L403) | Works out what a door zone does when a character touches it: the character's door action (open, locked, needs a key, lock-picking, breakable and so on), whether it answers, and where it stands to go ... |
| `constrain_xz_movement_by_room_grid_footprint_and_bounded_slide_candidate` | `game` 0054BF70 | 994 | [draft](../../src/game/not_sorted_yet/collision_and_npc_movement.c#L574) | Moves a point from one place toward another against the room's boxes (doors, crates): the result stops at the boxes' sides (radius 49.5) or, where floors lie above 50, slides along them cell by cell ... |
| `collision_proxy_classify_kind_zero_room_mask_contact_and_publish_target_candidate` | `game` 00591160 | 1,041 | [draft](../../src/game/not_sorted_yet/trigger_zones.c#L851) | A door zone that someone steps into: works out the character's door action (open, locked, needs a key, lock- picking and so on), whether it is waiting at the door, where to stand to go through, and ... |

## Game: other characters

Characters the computer plays.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Npc67_WalkToSpot` | `game` 006A4B50 | 70 | [draft](../../src/game/other_characters/commands/npc_model_0x67_walk_f1.c#L63) | Walks the character to a fixed position of the scenario; within 20 units it turns, starts motion 0xD and advances its scenario sequence |

## Game: partner ai

The partners the computer plays offline: choosing a goal, walking, fighting, using items, talking.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `select_position_node_query_mode` | `single` 00825B80 | 70 | [draft](../../src/game/partner_ai/places_and_zones.c#L616) | Its name says: select position node query mode |
| `classify_single_node_reverse_edge_action` | `single` 00829690 | 101 | [draft](../../src/game/partner_ai/going_to_other_rooms.c#L315) | What the way into place of room is: 4, 5, 8, 9 or 11 from the ways of the places it leads to, else by its switch; -1 when nothing |
| `classify_item_capacity_or_combine` | `single` 00833530 | 130 | [draft](../../src/game/partner_ai/picking_up_items.c#L41) | Its name says: classify item capacity or combine |
| `collect_matching_region_objects` | `single` 00829D50 | 147 | [draft](../../src/game/partner_ai/places_and_zones.c#L531) | The zones (on, and not unk3D) at pos (kind 0x85: at the partner; 0x80/0x81 within r) whose top is near pos's height, into out by priority (unk32); how many |
| `estimate_actor_travel_units` | `single` 0082A420 | 155 | [draft](../../src/game/partner_ai/places_and_zones.c#L396) | How many frames motion takes the partner from `from` to `to`, by its speed for the motion's row (rows 0-6 also by unkB9B); half as many while gOptionsHalfRate |
| `send_partner_near_enemy` | `single` 008327C0 | 156 | [draft](../../src/game/partner_ai/aiming_and_keeping_distance.c#L68) | The partner heads for a place by the watched enemy: kinds 0-2 and 4-6 by its danger distance 0-2, toward it or (4-6) away; kind 3 by the player's position, in the player's room |
| `choose_weighted_admitted_room_node` | `single` 008264F0 | 181 | [draft](../../src/game/partner_ai/places_and_zones.c#L152) | A place of room `room` to go to (not `not`; with check 1 only ones find\_single\_cross\_room\_link\_by\_triplet allows) that the partner can reach, picked at random by the places' weights; -1 none |
| `combine_char_specific_items` | `single` 00834A20 | 269 | [draft](../../src/game/partner_ai/using_items.c#L207) | The partner combines items its character knows how to: character 3's 0x195 (with D\_0083A248's, some only hurt or ...), character 4's 0x19A and pairs Item\_GetCombineKind rates, character 7's 0x12C ... |

## Game: player

The players' characters: moving, getting hurt, struggling free, pushing things.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `parse_type_zero_single` | `game` 0064FCB0 | 38 | [draft](../../src/game/player/player_4.c#L1043) | A mark-state message: kind 0 carries one mark, otherwise pairs of (id, byte) fill the rest |
| `admit_resource_disassociation_action_and_clear_matching_current_equipment_candidate` | `game` 00637740 | 52 | [draft](../../src/game/player/player_11.c#L135) | Its name says: admit resource disassociation action and clear matching current equipment |
| `advance_actor_motion_with_temporary_node_track_ids_candidate` | `game` 005A1AD0 | 59 | [draft](../../src/game/player/player_25_f1.c#L263) | Its name says: advance actor motion with temporary node track ids |
| `is_motion_resource_node_layout_compatible_candidate` | `game` 005A1550 | 74 | [draft](../../src/game/player/player_25_f1.c#L229) | Its name says: is motion resource node layout compatible |
| `Char_WaitForServerAnswer` | `game` 0061B1D0 | 82 | [draft](../../src/game/player/movement/step_check_chains_f1.c#L25) | Step table entry 0x36: takes the server's answer (serverAnswer, for request requestId) |
| `lookup_first_nonzero_actor_motion_variant_descriptor_entry_candidate` | `game` 0055CEF0 | 87 | [draft](../../src/game/player/player_29_f1.c#L33) | Returns the first nonzero entry of an actor's motion variant list, or the entry read last |
| `interpolate_position_smooth` | `game` 00634420 | 87 | [draft](../../src/game/player/player_25_f1.c#L374) | Moves a point from one position toward another along a smooth curve: elapsed over total time picks the fraction along the line between them |
| `choose_phase_three_or_four_from_scripted_probability_or_frame120_to130_input_window` | `game` 00558A60 | 94 | [draft](../../src/game/player/player_2.c#L481) | Its name says: choose phase three or four from scripted probability or frame120 to130 input window |
| `initialize_custom_actor` | `game` 00637D30 | 104 | [draft](../../src/game/player/player_25_f1.c#L425) | Gives an NPC with a custom id its health, modifiers, size and speeds from the record of its id: the health is drawn at random from the record's band |
| `func_00636F90` | `game` 00636F90 | 109 | [player.c](../../src/game/player/player.c) | Called by Char\_TakePendingHit. Calls Char\_Get |
| `recompute_near_fixed_position_motion_e_state_and_stage_second_point_candidate` | `game` 0068BFA0 | 109 | [player_f1.c](../../src/game/player/player_f1.c) | Its name says: recompute near fixed position motion e state and stage second point |
| `apply_route_edge_auxiliary_value_and_serialize_type30_candidate` | `game` 0064F1D0 | 110 | [player_4.c](../../src/game/player/player_4.c) | Its name says: apply route edge auxiliary value and serialize type30 |
| `classify_rotated_side_offset_forward_probe_surface_bits_candidate` | `game` 00558260 | 118 | [player_4.c](../../src/game/player/player_4.c) | Its name says: classify rotated side offset forward probe surface bits |
| `func_00558440` | `game` 00558440 | 118 | [player_4.c](../../src/game/player/player_4.c) | Called by initialize\_numeric\_action27\_contact. Calls shorten\_segment\_endpoint\_across\_grid\_lists\_and\_global\_list\_copy\_contact\_type\_candidate |
| `Char_GetStepTo` | `game` 00631F60 | 118 | [draft](../../src/game/player/player.c#L1578) | Its name says: Char GetStepTo |
| `send_local_player_actor_full_or_auxiliary_state_event_candidate` | `game` 0064CF50 | 124 | [player_3.c](../../src/game/player/player_3.c) | Its name says: send local player actor full or auxiliary state event |
| `Char_DoZoneAction` | `game` 0061D7A0 | 126 | [draft](../../src/game/player/movement/action_checks.c#L416) | Does the action of a door or zone the character asked for (doorPending, doorAction): starts the step that D\_006DD9B0 gives for it (while a status flag is set only some actions are allowed) |
| `advance_actor_alignment_then_resource_flag_motion_action_candidate` | `game` 006D4AE0 | 126 | [player_f1.c](../../src/game/player/player_f1.c) | Its name says: advance actor alignment then resource flag motion action |
| `Msg_AttachThing` | `game` 005417C0 | 129 | [player_29_f1.c](../../src/game/player/player_29_f1.c) | Its name says: Msg AttachThing |
| `service_room_entity_owner_changes_and_flush_queued_payloads` | `game` 0064F8C0 | 129 | [draft](../../src/game/player/player_4.c#L920) | Once a frame: sends the marks' changes (and the queued 5-byte messages) to the others |
| `align_states8e_8f` | `game` 005FAD10 | 130 | [draft](../../src/game/player/push_and_scripted/push_and_scripted_3.c#L263) | Walks to the door spot, then plays the motion for the alignment and starts the next state |
| `tick_camera_oriented_effect_basis_and_child_lifetime` | `game` 00650E30 | 132 | [player_7.c](../../src/game/player/player_7.c) | Its name says: tick camera oriented effect basis and child lifetime |
| `compose_related_actor_pair_node0d_pose_correction_from_timer_candidate` | `game` 006012C0 | 153 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Its name says: compose related actor pair node0d pose correction from timer |
| `Char_UpdateFace` | `game` 005E9390 | 155 | [draft](../../src/game/player/player.c#L1429) | Its name says: Char UpdateFace |
| `animate_z_translation_child_through_three_parent_acknowledgements_candidate` | `game` 005D31A0 | 158 | [action_step_starts.c](../../src/game/player/commands/action_step_starts.c) | Its name says: animate z translation child through three parent acknowledgements |
| `initialize_actor_animation_channel_in_selected_node_bank_candidate` | `game` 0055CB90 | 160 | [player_2.c](../../src/game/player/player_2.c) | Its name says: initialize actor animation channel in selected node bank |
| `func_0064A6F0` | `game` 0064A6F0 | 161 | [player_f1.c](../../src/game/player/player_f1.c) | Called by Msg\_LoadResources |
| `emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate` | `game` 006319F0 | 172 | [player.c](../../src/game/player/player.c) | Its name says: emit actor contact effect from random model node and related actor |
| `restore_pair_partner_class_then_play_descriptorbc_and_return_candidate` | `game` 005FCD50 | 173 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Its name says: restore pair partner class then play descriptorbc and return |
| `advance_face_motion_weights_and_apply_node_matrices_candidate` | `game` 0064AAC0 | 173 | [char_bind_face_motion_slot.c](../../src/game/player/char_bind_face_motion_slot.c) | Its name says: advance face motion weights and apply node matrices |
| `tick_secondary_three_fall_with_vertical_gravity_and_ground_snap_candidate` | `game` 005976D0 | 174 | [hurt.c](../../src/game/player/hurt/hurt.c) | Its name says: tick secondary three fall with vertical gravity and ground snap |
| `animate_x_rotation_child_with_terminal_ack_flag_candidate` | `game` 005D3420 | 178 | [action_step_starts.c](../../src/game/player/commands/action_step_starts.c) | Its name says: animate x rotation child with terminal ack flag |
| `actor_action_one_state24_request_wait_and_motion_candidate` | `game` 0063E8D0 | 179 | [player_5.c](../../src/game/player/player_5.c) | Its name says: actor action one state24 request wait and motion |
| `func_005F78F0` | `game` 005F78F0 | 180 | [push_and_scripted_f1.c](../../src/game/player/push_and_scripted/push_and_scripted_f1.c) | Calls Char\_SaveStart, Char\_StartMotion, activate\_actor\_animation\_track\_banks |
| `func_006C5950` | `game` 006C5950 | 180 | [player_3.c](../../src/game/player/player_3.c) | Called by Actor\_PlaceFromRoomData |
| `admit_related_actor_and_update_shared_distance_bound_candidate` | `game` 00634C30 | 182 | [player_2.c](../../src/game/player/player_2.c) | Its name says: admit related actor and update shared distance bound |
| `MotEvent_Effect` | `game` 00565DA0 | 186 | [draft](../../src/game/player/motion_events/motion_events_2.c#L182) | A hit or effect at a frame of the players' motion events |
| `initialize_actor_6cf0c0_alignment_material_and_status_candidate` | `game` 0069CE00 | 186 | [player_25_f1.c](../../src/game/player/player_25_f1.c) | Its name says: initialize actor 6cf0c0 alignment material and status |
| `play_action30_then_accelerate_model_track_offset_and_force_zero_health_terminal_state` | `game` 0055B160 | 189 | [player_6.c](../../src/game/player/player_6.c) | Its name says: play action30 then accelerate model track offset and force zero health terminal state |
| `evaluate_render_effect_child_transform_scalar_tracks_and_camera_adjustment` | `game` 00650AE0 | 191 | [player_f1.c](../../src/game/player/player_f1.c) | Its name says: evaluate render effect child transform scalar tracks and camera adjustment |
| `bind_primary_whole_model_motion_with_frame_blend_flags_and_initial_root_delta` | `game` 0055C6A0 | 194 | [player_2.c](../../src/game/player/player_2.c) | Its name says: bind primary whole model motion with frame blend flags and initial root delta |
| `actor_action_one_state2e_motion_gate_and_bd0_handshake_candidate` | `game` 00640E80 | 195 | [player_5.c](../../src/game/player/player_5.c) | Its name says: actor action one state2e motion gate and bd0 handshake |
| `configure_actor_motion_with_node_layout_admission_candidate` | `game` 005A17B0 | 200 | [player_13.c](../../src/game/player/player_13.c) | Its name says: configure actor motion with node layout admission |
| `align_and_interpolate_ab9_pair_entry_motion_then_enter_state89_candidate` | `game` 005FA230 | 214 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Its name says: align and interpolate ab9 pair entry motion then enter state89 |
| `blend_six_face_matrix_banks_and_rebuild_basis_candidate` | `game` 0064AD80 | 217 | [char_bind_face_motion_slot.c](../../src/game/player/char_bind_face_motion_slot.c) | Its name says: blend six face matrix banks and rebuild basis |
| `initialize_actor_61c3e0_channels_surface_basis_and_saved_activation_candidate` | `game` 005EB300 | 221 | [player_3.c](../../src/game/player/player_3.c) | Its name says: initialize actor 61c3e0 channels surface basis and saved activation |
| `service_action_five_secondary_one_two_metric_and_extended_recovery_states` | `game` 00563AE0 | 225 | [struggle.c](../../src/game/player/struggle/struggle.c) | Its name says: service action five secondary one two metric and extended recovery states |
| `Char_PlaceHandItem` | `game` 006313A0 | 231 | [draft](../../src/game/player/player.c#L2978) | Puts the item in o's hand on bone bone (15: the left hand, mirrored): its matrix from the bone's, turned and moved as the weapon table says for the character |
| `func_005EA8B0` | `game` 005EA8B0 | 233 | [player.c](../../src/game/player/player.c) | Called by Enemy\_RunMotionEvents. Calls Enemy\_PlaySoundAtFrame |
| `transition_substates_0f_10_34_from_selector_gates_candidate` | `game` 0061E460 | 233 | [step_check_chains.c](../../src/game/player/movement/step_check_chains.c) | Its name says: transition substates 0f 10 34 from selector gates |
| `update_actor_6cf0c0_alignment_contacts_state_and_root_motion_candidate` | `game` 0069CA50 | 235 | [player_25_f1.c](../../src/game/player/player_25_f1.c) | Its name says: update actor 6cf0c0 alignment contacts state and root motion |
| `dispatch_actor_61c3e0_root_with_surface_modes_and_collision_admission_candidate` | `game` 005EAF10 | 252 | [player_3.c](../../src/game/player/player_3.c) | Its name says: dispatch actor 61c3e0 root with surface modes and collision admission |
| `func_005FED60` | `game` 005FED60 | 252 | [push_and_scripted_2.c](../../src/game/player/push_and_scripted/push_and_scripted_2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_animation\_track\_flags\_82 |
| `actor_action_one_states43_66_offset_motion2021_recovery_candidate` | `game` 006407B0 | 253 | [player_5.c](../../src/game/player/player_5.c) | Its name says: actor action one states43 66 offset motion2021 recovery |
| `actor_action_three_primary_dispatch` | `game` 00563270 | 254 | [struggle_3.c](../../src/game/player/struggle/struggle_3.c) | Its name says: actor action three primary dispatch |
| `create_traced_surface_mark_with_forward_and_downward_fallback_candidate` | `game` 005419D0 | 255 | [player_29_f1.c](../../src/game/player/player_29_f1.c) | Its name says: create traced surface mark with forward and downward fallback |
| `service_partner_statesa3_throughac_with_link_phase_and_recovery_candidate` | `game` 005FC940 | 258 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Its name says: service partner statesa3 throughac with link phase and recovery |
| `Net_RecvFlagMsg` | `game` 0064C130 | 258 | [draft](../../src/game/player/player_5.c#L1379) | A flag message from another player (online): 0 an event flag, 1 a flag word, 2 / 3 a mark taken or given back (the server's word on it when we're it, is\_session\_up), 4 several flag words' values, 5 ... |
| `actor_action_one_state3a_contact_bounded_root_compensation_candidate` | `game` 00646150 | 261 | [player_5.c](../../src/game/player/player_5.c) | Its name says: actor action one state3a contact bounded root compensation |
| `func_0063F820` | `game` 0063F820 | 264 | [player_3.c](../../src/game/player/player_3.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `Char_UpdateHangingBones` | `game` 005EA470 | 269 | [draft](../../src/game/player/player.c#L1327) | Cindy's hanging bones (kind 7 in her first costume): two pairs, each hung from two points on bones 0 and 2 toward the matching points on the other one, and kept out of the capsules between bones 0-1 ... |
| `func_00601530` | `game` 00601530 | 275 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Called by func\_005FBF80. Calls Char\_GetLinked |
| `align_states13_47_and_interpolate_motion_offset_endpoint_candidate` | `game` 005FE8F0 | 283 | [push_and_scripted_2.c](../../src/game/player/push_and_scripted/push_and_scripted_2.c) | Its name says: align states13 47 and interpolate motion offset endpoint |
| `actor_action_one_states35_5e_63_height_cycles_and_exit_candidate` | `game` 00641A90 | 285 | [player_5.c](../../src/game/player/player_5.c) | Its name says: actor action one states35 5e 63 height cycles and exit |
| `actor_action_one_state5f_anchor_motion_and_model_root_compensation_candidate` | `game` 0063D300 | 290 | [player_5.c](../../src/game/player/player_5.c) | Its name says: actor action one state5f anchor motion and model root compensation |
| `tick_actor_route_endpoint_and_room_transfer_sequence_candidate` | `game` 005F46A0 | 292 | [draft](../../src/game/player/commands/commands_f1.c#L38) | Its name says: tick actor route endpoint and room transfer sequence |
| `actor_action_one_state1a_align_motion204a_and_external_gate_candidate` | `game` 0063D7A0 | 299 | [player_2.c](../../src/game/player/player_2.c) | Its name says: actor action one state1a align motion204a and external gate |
| `func_00655B10` | `game` 00655B10 | 304 | [player_4.c](../../src/game/player/player_4.c) | Calls Thing\_GetPlayerDistance, Enemy\_DecayKnockDown, GMutant\_NextStaggerMotion |
| `align_action30_offset_goal_wait_with_timeout_then_play_two_stage_exit_motion` | `game` 0055A440 | 307 | [char_align_action30to_goal.c](../../src/game/player/char_align_action30to_goal.c) | Its name says: align action30 offset goal wait with timeout then play two stage exit motion |
| `Char_TiltToGround` | `game` 00633D80 | 309 | [draft](../../src/game/player/player.c#L2277) | Tilts o to the ground under it (when 0x548 bit 0 is on; players and NPCs start it when 0xBA0 bit 3 is set): three floor heights around it give the slope, and the matrix is blended toward it by unkB90 ... |
| `tick_state12_target_alignment_and_three_descriptor_root_sequence_candidate` | `game` 0068F690 | 309 | [reaction_steps.c](../../src/game/player/reaction_steps.c) | Its name says: tick state12 target alignment and three descriptor root sequence |
| `evaluate_timeline_pose_as_single_key_or_quadratic_position_and_degree_angles` | `game` 005412D0 | 316 | [player_29_f1.c](../../src/game/player/player_29_f1.c) | Its name says: evaluate timeline pose as single key or quadratic position and degree angles |
| `Char_SlideToDoorSpot` | `game` 0063BCB0 | 319 | [draft](../../src/game/player/player.c#L5041) | (Char\_StepToDoorSpot's how 1, or when 0xBA0 & 0x80) Getting to a door's spot by sliding there: near enough (40) in 8 / 16 frames with the door's motion (0xF0), else walking the start motion's frames ... |
| `func_0069C4C0` | `game` 0069C4C0 | 319 | [player_3.c](../../src/game/player/player_3.c) | Called by dispatch\_record\_relocation\_queries\_when\_auxiliary\_gate\_zero\_candidate. Calls Room\_RemoveFirstResource3200, Leechman\_IsRoomClosed, ... |
| `Char_StepNetPush` | `game` 00632DC0 | 321 | [draft](../../src/game/player/player.c#L2836) | (Online) another player's push (0xD80 a frame for 0xD90 frames, ending at 0xD74 facing 0xD8C), while standing or walking: 2 while it lasts, 1 on its last frame, 0 when there's none (out of those ... |
| `Char_GetTurnSpeed` | `game` 0062DBC0 | 330 | [draft](../../src/game/player/player.c#L3818) | How fast the character turns this frame (0x10000 a turn): by its action, condition and weapon, doubled at 30 fps; while aiming (0xBA0 & 0x2000) scaled by how far it has to turn |
| `actor_action_one_state67_align_wait_and_consume_root_distance_candidate` | `game` 00645C10 | 333 | [player_5.c](../../src/game/player/player_5.c) | Its name says: actor action one state67 align wait and consume root distance |
| `actor_action_two_secondary_resource_animation_candidate` | `game` 00646570 | 345 | [player_5.c](../../src/game/player/player_5.c) | Its name says: actor action two secondary resource animation |
| `func_0063F060` | `game` 0063F060 | 347 | [player_2.c](../../src/game/player/player_2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, set\_actor\_flag\_10000\_and\_local\_status\_byte\_on\_authority\_candidate |
| `tick_action_four_zero_health_motion_then_gauge_dependent_recovery_or_terminal_state_candidate` | `game` 00599D80 | 350 | [hurt.c](../../src/game/player/hurt/hurt.c) | Its name says: tick action four zero health motion then gauge dependent recovery or terminal state |
| `Coll_SphereCapsule` | `game` 005E9EE0 | 353 | [draft](../../src/game/player/player.c#L1216) | Whether a sphere at p of radius r touches capsule c; if so out is where p is pushed out to (c's radius from its axis, or from the end it is past) |
| `run_state60_flagged_motion_recovery_timer_and_directional_finish_candidate` | `game` 005FF150 | 376 | [push_and_scripted_2.c](../../src/game/player/push_and_scripted/push_and_scripted_2.c) | Its name says: run state60 flagged motion recovery timer and directional finish |
| `Char_StepDoor` | `game` 0063CAD0 | 376 | [draft](../../src/game/player/player.c#L4755) | Going through a door (collision\_proxy\_classify\_kind\_zero\_room\_mask\_contact\_and\_publish\_target\_candidate set it up): (0) stands where it should, (1-3) Char\_StepToDoorSpot until (4) the door motion ... |
| `instantiate_table_driven_render_effect_or_delayed_effect_spawner` | `game` 00650200 | 382 | [player_31_f1.c](../../src/game/player/player_31_f1.c) | Its name says: instantiate table driven render effect or delayed effect spawner |
| `func_005595F0` | `game` 005595F0 | 383 | [player_7.c](../../src/game/player/player_7.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_005FBF80` | `game` 005FBF80 | 395 | [draft](../../src/game/player/push_and_scripted/push_and_scripted_7_f1.c#L36) | Keeps two characters in a paired action together: ends it when the partner leaves, otherwise plays both motions |
| `func_0063FED0` | `game` 0063FED0 | 428 | [player_3.c](../../src/game/player/player_3.c) | Calls Char\_TakeMotionChange, refresh\_actor\_b9b\_class\_from\_flags\_and\_percentage\_candidate, Char\_SaveStart |
| `Face_UpdateEyes` | `game` 005E9600 | 444 | [draft](../../src/game/player/player.c#L1040) | Turns face n's eyes: each bone of each eye toward a point ahead of the head, pulled by its motion and drifting (0xE58), within its limits |
| `tick_secondary_three_surface_selected_fall_land_or_model_sink_sequence_candidate` | `game` 00597DD0 | 455 | [draft](../../src/game/player/hurt/hurt_f1.c#L43) | Runs a character's drop onto a surface: it looks at the floor under it to choose a fall, a landing or a sinking motion, plays it, and ends with the character knocked down |
| `func_005FD920` | `game` 005FD920 | 499 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `tick_secondary_three_ballistic_response_using_parameter_rows_two_and_three_candidate` | `game` 005990B0 | 517 | [hurt.c](../../src/game/player/hurt/hurt.c) | Its name says: tick secondary three ballistic response using parameter rows two and three |
| `Char_StepPickUp` | `game` 0063B470 | 526 | [draft](../../src/game/player/player.c#L4490) | Action 1/0x16: picking up item unkC7A (Char\_StartPickUp): (0-2) the motion for its height (or a carried one's), (3) until the frame it's taken, then asks for it (online: the server answers in unkB34, ... |
| `enter_reciprocal_actor_pair_control_with_alignment_and_dual_motion_candidate` | `game` 005FB660 | 581 | [push_and_scripted_5_f1.c](../../src/game/player/push_and_scripted/push_and_scripted_5_f1.c) | Its name says: enter reciprocal actor pair control with alignment and dual motion |
| `Char_StepToDoorSpot` | `game` 0063C1B0 | 583 | [draft](../../src/game/player/player.c#L4861) | Getting o to the spot (unkC34) and heading (unkC4C) before a door's motion (how: 0 walking, 1 ..., 2 / 3 other motions): turning on the spot if it's near (0xF2: in unk12 frames), else turning towards ... |
| `serialize_actor_state_message_candidate` | `game` 0064C620 | 585 | [draft](../../src/game/player/player_6.c#L588) | Its name says: serialize actor state message |
| `func_00596850` | `game` 00596850 | 687 | [hurt_5.c](../../src/game/player/hurt/hurt_5.c) | Called by actor\_action\_three\_secondary\_dispatch, secondary\_three\_response\_alias\_to\_directional\_ballistic\_handler\_candidate, ... |
| `rebuild_target_distance_bearing_admission_caches_and_sorted_lists_candidate` | `game` 006A3B60 | 711 | [draft](../../src/game/player/player_11.c#L495) | Its name says: rebuild target distance bearing admission caches and sorted lists |
| `select_actor_numeric_locomotion_substate_from_target_delta_candidate` | `game` 006321D0 | 746 | [player.c](../../src/game/player/player.c) | Its name says: select actor numeric locomotion substate from target delta |
| `route_reciprocal_related_actor_control_states98_througha1_b5_dd_candidate` | `game` 005F61C0 | 762 | [commands.c](../../src/game/player/commands/commands.c) | Its name says: route reciprocal related actor control states98 througha1 b5 dd |
| `Char_UpdateHeadLook` | `game` 0062F9B0 | 905 | [draft](../../src/game/player/player.c#L511) | Where the head looks (mode, from the caller; forced to 0 while hurt (0xBA0 0x8038), and on motions with 0x211 bits 0x18 it is taken as already done): 0 back to the motion's own turn, 1 at the nearest ... |
| `actor_action_one_state40_explicit_resource_pair_transition_candidate` | `game` 00643B50 | 991 | [player_27_f1.c](../../src/game/player/player_27_f1.c) | Its name says: actor action one state40 explicit resource pair transition |
| `func_0064D140` | `game` 0064D140 | 1,159 | [player_3.c](../../src/game/player/player_3.c) | Calls Effect\_SpawnPlayerFollowers, get\_actor\_d90\_unsigned\_halfword, set\_actor\_d90\_target\_xyz |
| `actor_action_one_states38_3e_3f_resource_quantity_transition_candidate` | `game` 00642780 | 1,268 | [player_27_f1.c](../../src/game/player/player_27_f1.c) | Its name says: actor action one states38 3e 3f resource quantity transition |
| `request_auxiliary_actor_animation_sound_schedule_by_primary_motion` | `game` 00653870 | 2,213 | [draft](../../src/game/player/player_13.c#L38) | Kind 1's sounds (steps and the like) on frames of its motions; 0xD7D picks the other set |

## Game: rooms

Rooms: collision, objects, lighting, door slot motion, enemy sets walking between rooms, room sound tasks.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `filter_collision_record_by_type_masks` | `game` 005E6050 | 97 | [draft](../../src/game/rooms/collision/collision.c#L190) | Whether triangle t counts: its kind (low byte) is one of the bits of want's low half, its flags (high half) meet want's, it isn't one of skip's kinds or flags nor switched off (gCollGrids.unk40[0]), ... |
| `commit_admitted_scene_program_terminal_first_segment_matrix_candidate` | `game` 00683A80 | 131 | [draft](../../src/game/rooms/rooms_3.c#L522) | Starts switch n (when the room has it) as its zone says |
| `classify_segment_plane_crossing` | `game` 005E55D0 | 133 | [draft](../../src/game/rooms/collision/collision.c#L552) | Where sweep s crosses the plane through p with normal n (out): 1 when it starts behind it and ends in front, 2 the other way round; 0 when it doesn't cross (or stays on it) |
| `sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate` | `game` 005CD130 | 143 | [rooms_5.c](../../src/game/rooms/rooms_5.c) | Its name says: sample route point with random xz jitter and endpoint result |
| `func_005E8180` | `game` 005E8180 | 163 | [draft](../../src/game/rooms/collision/collision.c#L758) | The push off wall touch i for sweep s, into out (1; 0 when there is none): a face's out along its normal from the touch, an edge's away from the edge point; either as far as the sphere's centre then ... |
| `set_door_slot_pose_from_first_key` | `game` 00682CC0 | 192 | [draft](../../src/game/rooms/door_slot_motion_f1.c#L273) | Sets a door slot's pose from the first segment of its curve at the slot's time, without stepping the slot: the model slot's matrix is turned, slid or lifted by the curve's value, as the slot's mode ... |
| `task_slide_door_slot_along_z` | `game` 006841A0 | 211 | [draft](../../src/game/rooms/door_slot_motion_f1.c#L119) | Slides the door's model along its own z by the curve of the character's motion group, asking for the curve's sounds as the frames pass; at the end the task lets go of the slot |
| `initialize_variant_e_actor_motion_flags_and_surface_state_candidate` | `game` 005B0060 | 233 | [room_step_variant_eactor.c](../../src/game/rooms/room_step_variant_eactor.c) | Its name says: initialize variant e actor motion flags and surface state |
| `test_room_grid_object_direction_against_padded_static_mask_and_cell_owners_candidate` | `game` 0067D190 | 256 | [draft](../../src/game/rooms/objects/objects_10_f1.c#L115) | Its name says: test room grid object direction against padded static mask and cell owners |
| `service_record_route_substates_waits_point_progress_and_pose_transitions` | `game` 005A07C0 | 257 | [rooms_2.c](../../src/game/rooms/rooms_2.c) | Its name says: service record route substates waits point progress and pose transitions |
| `start_door_slot_program_for_character` | `game` 00682FC0 | 257 | [draft](../../src/game/rooms/door_slot_motion_f1.c#L32) | Claims the slot of the door model for the character going through it and starts the program the character's door action asks for |
| `select_top_two_eligible_lights` | `game` 00680EF0 | 274 | [draft](../../src/game/rooms/lights/lights.c#L603) | The two strongest lights of the second set at p (of the group, or any with 0) become the characters' other two lights (Scene b[1], b[2]); kind 0 lights over D\_00239CE0 count 0.5, kind 4 1, kind 2 ... |
| `advance_record_route_work_phase_and_select_next_segment_candidate` | `game` 006A23D0 | 289 | [rooms_4.c](../../src/game/rooms/rooms_4.c) | Its name says: advance record route work phase and select next segment |
| `tick_scene_slot_matrix_curve_and_scheduled_position_sound_candidate` | `game` 00682810 | 297 | [draft](../../src/game/rooms/rooms_3.c#L374) | Runs switch i's animation: its matrix is its model's, turned or moved by the keyframed value as its kind (unkA) says, once or twice a frame (gOptions.unkC) |
| `func_0067ED70` | `game` 0067ED70 | 325 | [draft](../../src/game/rooms/lights/lights.c#L79) | Called by Game\_ClearAllSubsystems |
| `query_swept_sphere_grid_and_collect_contacts_candidate` | `game` 005E63E0 | 427 | [draft](../../src/game/rooms/collision/collision.c#L415) | A sphere of radius r moving from from to to against the walls (the triangles of the four cells round to, then the objects' own) that filter\_collision\_record\_by\_type\_masks says count for want, skip ... |
| `interpolate_cutscene_light_position_colors_radius_and_mirror_kind_two_candidate` | `game` 00681820 | 473 | [draft](../../src/game/rooms/lights/lights_5_f1.c#L105) | Moves a cutscene light's work on by one frame: between its key and the next one (position by a curve, colours, radius and the last value in even steps), or fixed to the key when it is the last |
| `func_005E6A90` | `game` 005E6A90 | 507 | [draft](../../src/game/rooms/collision/collision.c#L636) | Whether sweep s touches triangle t (from its front): noted in D\_0070EE50 on (the plane at the sphere, or where the move crosses it; then the nearest point of an edge when that isn't in the triangle) |
| `func_005E7280` | `game` 005E7280 | 959 | [draft](../../src/game/rooms/collision/collision.c#L885) | Turns this frame's wall touches (D\_0070EE50 on) into one push for sweep s, added to push (no longer than D\_00239E70 of the move): faces each push; edges only when no face already covers them (the ... |

## Game: scripts

The scripts that run a room's events.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `script_op_arm_type33_records_in_two_pools` | `game` 00661F20 | 109 | [scripts_f1.c](../../src/game/scripts/scripts_f1.c) | Its name says: script op arm type33 records in two pools |
| `script_op_room_event_flag_trigger_candidate` | `game` 0065E1B0 | 125 | [scripts_2.c](../../src/game/scripts/scripts_2.c) | Its name says: script op room event flag trigger |
| `func_006D0150` | `game` 006D0150 | 132 | [scripts_11_f1.c](../../src/game/scripts/scripts_11_f1.c) | Calls Enemy\_FindFirstPlayerInPlay, func\_006D36F0, func\_006D3980 |
| `func_006D0840` | `game` 006D0840 | 141 | [scripts_2.c](../../src/game/scripts/scripts_2.c) | Called by func\_006D03B0, func\_006D11C0, func\_006D2160. Calls Enemy\_IsRunByThisMachine, func\_00604690 |
| `func_006D3B60` | `game` 006D3B60 | 155 | [scripts_f1.c](../../src/game/scripts/scripts_f1.c) | Called by func\_006D03B0, func\_006D1150. Calls or\_primary\_animation\_track\_flags\_82, func\_006D4380, func\_006D2B30 |
| `func_006D4070` | `game` 006D4070 | 174 | [scripts_7.c](../../src/game/scripts/scripts_7.c) | Called by func\_006CFD10. Calls Enemy\_IsRunByThisMachine, sample\_difficulty\_selector\_timer\_scale\_by\_actor\_parameter\_and\_global\_factor\_candidate, Enemy\_FindAttacker |
| `func_006CCEE0` | `game` 006CCEE0 | 179 | [draft](../../src/game/scripts/scripts_3.c#L148) | Called by Script\_RunThread. Calls interpret\_context\_filtered\_room\_script |
| `script_op_scenario1c_reassign_type1b_room_candidate` | `game` 006626A0 | 185 | [draft](../../src/game/scripts/scripts_13_f1.c#L72) | In scenario 0x1C, moves the type 0x1B enemy set named by the script op to the room a living player is in, unless two such sets already stand there, and marks the players that are out of game for that ... |
| `func_006CFD10` | `game` 006CFD10 | 197 | [scripts_17_f1.c](../../src/game/scripts/scripts_17_f1.c) | Called by func\_006BE760. Calls Thing\_GetPlayerDistance, Enemy\_UpdatePlayerInterest, Enemy\_DecayKnockDown |
| `func_006D1530` | `game` 006D1530 | 210 | [scripts_12_f1.c](../../src/game/scripts/scripts_12_f1.c) | Calls tick\_actor\_animation\_tracks\_candidate, Effect\_SpawnWithCounter, func\_006D36F0 |
| `func_006D0D40` | `game` 006D0D40 | 260 | [scripts_11_f1.c](../../src/game/scripts/scripts_11_f1.c) | Calls Thing\_PickTarget, Nav\_NeighbourToward, tick\_actor\_animation\_tracks\_candidate |
| `func_006D2160` | `game` 006D2160 | 269 | [scripts_f1.c](../../src/game/scripts/scripts_f1.c) | Calls Thing\_IsInView, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, or\_primary\_animation\_track\_flags\_82 |
| `func_006D03B0` | `game` 006D03B0 | 289 | [scripts_2.c](../../src/game/scripts/scripts_2.c) | Calls Thing\_PickTarget, or\_primary\_animation\_track\_flags\_82, tick\_actor\_animation\_tracks\_candidate |
| `func_006D25A0` | `game` 006D25A0 | 354 | [scripts_f1.c](../../src/game/scripts/scripts_f1.c) | Calls Thing\_IsInView, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, or\_primary\_animation\_track\_flags\_82 |
| `func_006D2C90` | `game` 006D2C90 | 417 | [scripts_2.c](../../src/game/scripts/scripts_2.c) | Calls tick\_actor\_animation\_tracks\_candidate, Enemy\_PlayVariedSoundAtFrame, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks |
| `func_006D1880` | `game` 006D1880 | 464 | [scripts_12_f1.c](../../src/game/scripts/scripts_12_f1.c) | Calls tick\_actor\_animation\_tracks\_candidate, Enemy\_PlayVariedSoundAtFrame, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks |

## Game: talk

Spoken lines and when they are said.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `tick_four_mode_axis_rotation_curve_task_with_packed_sound_and_commit_candidate` | `game` 00684600 | 201 | [draft](../../src/game/talk/speech/speech_5_f1.c#L204) | Its name says: tick four mode axis rotation curve task with packed sound and commit |
| `Speech_Update` | `game` 00687420 | 405 | [draft](../../src/game/talk/speech/speech.c#L1050) | Plays speech s on channel ch (0 ours, 1 the other's): fades in each line of its text, shows it letter by letter (some letters garbled when the speaker's unkDB8 is set), holds it, fades it out, and ... |

## Engine: controllers and keyboard

Controllers, vibration and USB keyboards.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `advance_vibration_pattern` | `main` 001B8F90 | 49 | [draft](../../src/engine/controllers_and_keyboard/vibe.c#L86) | Counts the current step down and sends the next step's motor bytes when it ends; stops the pattern after its last step |
| `update_player_ctrls` | `main` 001AF820 | 156 | [draft](../../src/engine/controllers_and_keyboard/ctrl.c#L152) | Updates every player's Ctrl from the pad input; a pad that is not connected is cleared first, but its fields are overwritten from the empty port right after, so only the button history ends up zero |
| `decode_controller_packet` | `main` 001A5600 | 205 | [draft](../../src/engine/controllers_and_keyboard/padread.c#L306) | Reads a port's data for this frame: flips the active-low buttons, maps the hardware bits to the game's bits through the pad's map, and scales the sticks |
| `read_pad_socket` | `main` 001A5C20 | 521 | [draft](../../src/engine/controllers_and_keyboard/padread.c#L187) | Read a socket: connect, read the button profile once, then the buttons and sticks every frame |

## Engine: drawing

Setting up the screen and sending things to be drawn, the in-game scene among them.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Camera_SetDefaults` | `submain` 00345480 | 103 | [draft](../../src/engine/drawing/ingame.c#L151) | The camera's defaults |
| `func_003424B0` | `submain` 003424B0 | 140 | [draft](../../src/engine/drawing/ingame.c#L398) | Draws an item thing: its bones (into world matrices from the room's object model's poses), then its model part |
| `Character_DrawBlobShadow` | `submain` 00343340 | 169 | [draft](../../src/engine/drawing/ingame.c#L1531) | Its name says: Character DrawBlobShadow |
| `flPS2DmaInterrupt` | `main` 0018CC10 | 191 | [draft](../../src/engine/drawing/dmaq.c#L231) | The DMA-end interrupt of the queue's channel: once the packet just sent has finished, sends the next queued entry |
| `func_00341EB0` | `submain` 00341EB0 | 200 | [draft](../../src/engine/drawing/ingame.c#L667) | Draws one object by its kind: players, NPCs and enemies through their model parts (with their lights), the room and items through their own routines, and objects with their own model (type 10) ... |
| `func_00341B80` | `submain` 00341B80 | 204 | [draft](../../src/engine/drawing/ingame.c#L251) | Calls begin\_render\_pass\_once, memset, Camera\_SendToRenderer |
| `Backdrop_UpdateColour` | `main` 001BA180 | 240 | [draft](../../src/engine/drawing/fade.c#L492) | The backdrop's colour: blended toward the next kind-2 action's by the time between them |
| `func_00348880` | `submain` 00348880 | 326 | [ingame.c](../../src/engine/drawing/ingame.c) | Called by func\_003479E0 |
| `func_003435F0` | `submain` 003435F0 | 520 | [draft](../../src/engine/drawing/ingame.c#L485) | Draws a model: each shown part with its materials and render state, or queued for sorted drawing (anim's alpha and glow parts), the env-mapped ones with their matrix; extra(obj, part) after each |
| `func_00342740` | `submain` 00342740 | 570 | [draft](../../src/engine/drawing/ingame.c#L1640) | Called by func\_00343330. Calls reset\_texture\_matrix, flmatInit, flSetRenderState |
| `func_00347D60` | `submain` 00347D60 | 581 | [ingame.c](../../src/engine/drawing/ingame.c) | Called by draw\_drop\_shadow. Calls sceVu0MulMatrix, sceVu0ApplyMatrix, sceVu0InnerProduct |
| `func_00345E50` | `submain` 00345E50 | 621 | [ingame.c](../../src/engine/drawing/ingame.c) | Calls truncate\_float, Points\_RotateAboutCenter, memcpy |

## Engine: files and disc

Reading files from the disc and the hard drive.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `load_nbd_bundle_by_name` | `main` 001A9DA0 | 145 | [draft](../../src/engine/files_and_disc/nbd_loading.c#L278) | Loads the NBD bundle NAME.NBD (from the room archive with flag 0x10000, else from COMMON\ in ROMDATA.AFS), or with no name the bundle of entry id, then takes in its textures and model |

## Engine: maths

Angles, vectors and matrices.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Geom_PitchAndHeadingTo` | `submain` 00346CD0 | 65 | [draft](../../src/engine/maths/geom.c#L55) | Its name says: Geom PitchAndHeadingTo |

## Engine: models and animation

3D models and how they move.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `flPS2ClayRetouchMaterialTag_sub` | `main` 0018BB50 | 62 | [draft](../../src/engine/models_and_animation/mesh_packets.c#L965) | Moves a group's chains after its memory moved: each NEXT tag's address follows the new base |
| `load_room_collision_files` | `main` 001D15D0 | 95 | [draft](../../src/engine/models_and_animation/charload.c#L568) | Its name says: load room collision files |
| `decode_motion_groups_20` | `main` 001D4880 | 157 | [draft](../../src/engine/models_and_animation/motionload.c#L115) | Reads a roster file's motion groups and builds the table of motion rows in a motion set |
| `flPS2GetClaySize` | `main` 00189A40 | 197 | [draft](../../src/engine/models_and_animation/mesh_packets.c#L264) | The mesh's primitives batched for the group's VU1 program: the counts, the materials used and the packet memory (its size and layout) for them |
| `flExecuteClay` | `main` 0018BC50 | 198 | [draft](../../src/engine/models_and_animation/mesh_packets.c#L1014) | Draws packet group n (1-based): its matrices (rebuilt when the drawing flags changed, copied or rebuilt when the group keeps none), its textures, then its VU1 program's packets, queued for DMA (the ... |
| `load_door_skeleton_matrices` | `main` 001D5DE0 | 203 | [draft](../../src/engine/models_and_animation/motionload.c#L496) | The room's door models (textures 0x1800-0x1FFF): for each skeleton root (door), its first bone, a number from the first unnumbered bone's scale, its position, and the world and pose matrices of its ... |
| `load_room_effects` | `main` 001D3E40 | 233 | [draft](../../src/engine/models_and_animation/charload.c#L452) | Reads the room's effects file (e%03d%02d%02d.bin) into a RoomEffects block; prints "ROOM EFFECT OVER!!" when it is too big |
| `reconcile_enemy_asset_caches` | `main` 001D2DC0 | 268 | [draft](../../src/engine/models_and_animation/enemyload.c#L887) | Loads what the room's enemy groups need for the scenario and lets go of what they no longer do |
| `flPS2SetMaterialData` | `main` 0018AF90 | 381 | [draft](../../src/engine/models_and_animation/mesh_packets.c#L698) | A material's part of the group's packet: a DMA call of its chain (chain) after the material's registers and colours for the VU program (by matKind), ending in an MSCNT. |
| `ConvertModelMeshAMO_NormalModel` | `main` 001A34C0 | 389 | [draft](../../src/engine/models_and_animation/chunk.c#L1520) | Convert a mesh without vertex weights: primitives as ConvertModelMeshAMO\_WeightModel's (no type), vertices of position, normal, colour and (when the mesh has UVs) UV: 0x24 bytes, or 0x1C without UVs ... |
| `ConvertModelMeshAMO_WeightModel` | `main` 001A3AE0 | 430 | [draft](../../src/engine/models_and_animation/chunk.c#L1373) | Convert a mesh with vertex weights: its primitives to a u16 list, its vertices to MeshVertex (colours to bytes, weights to 0-255 over at most 4 bones, the strongest last one taking what the rounding ... |
| `Vu1_SelectProgram` | `main` 001983E0 | 448 | [draft](../../src/engine/models_and_animation/vu1_headers.c#L178) | The VU1 program for the group: by its drawing flags (the low 24 bits; none above) and its mesh (flags \| format: 0x21035/0x121035 plain, 0x221135/0x321135 with bone weights) |
| `flPS2ConvClayData` | `main` 00189D60 | 1,043 | [draft](../../src/engine/models_and_animation/mesh_packets.c#L383) | Build the group's packets: per material, a DMA chain of batches (UNPACK of a header and up to vp->bufSize bytes of vertices, then MSCNT), each vertex as the VU program wants it (position with the ADC ... |

## Engine: movies

Playing the movies (CRI Sofdec).

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `build_movie_sprite_packet` | `submain` 003490F0 | 174 | [draft](../../src/engine/movies/movie.c#L295) | The sprite packet: the picture at (x, y), w x h on screen |

## Engine: not sorted yet

Code whose place nobody has worked out yet.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_00340040` | `submain` 00340040 | 2 | a new file | Nothing known yet |

## Engine: pictures and textures

Pictures, textures and video memory.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `locate_tim2_mip_pixels` | `main` 001A4E60 | 53 | [draft](../../src/engine/pictures_and_textures/tim2.c#L232) | The image of a mipmap level |
| `load_effect_movie` | `main` 001CF620 | 98 | [draft](../../src/engine/pictures_and_textures/ipu.c#L113) | Loads picture id's file (gEffectMovieFileFmt) into the work area and lays out the movie's buffers after it |

## Engine: sound

Sound effects and music.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `SdrSeReq` | `main` 001A67B0 | 72 | [draft](../../src/engine/sound/sdr.c#L325) | Its name says: SdrSeReq |
| `sdr_dmaadr_set` | `main` 001A6C70 | 73 | [draft](../../src/engine/sound/sdr.c#L793) | Its name says: sdr dmaadr set |
| `SdrSeChg` | `main` 001A69F0 | 78 | [draft](../../src/engine/sound/sdr.c#L385) | Its name says: SdrSeChg |
| `queue_sound_bank_transfers` | `main` 001AC250 | 103 | [draft](../../src/engine/sound/sebank.c#L360) | Its name says: queue sound bank transfers |
| `sending_req` | `main` 001A7A20 | 243 | [sdr.c](../../src/engine/sound/sdr.c) | Its name says: sending req |
| `merge_sound_bank_metadata` | `main` 001BCA40 | 938 | [draft](../../src/engine/sound/sebank.c#L1315) | Combines the headers of several sound banks into the single header of the merged bank |

## Engine: starting up

Starting the game, the options and running each frame.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `record_pool_reserve` | `main` 001B1AD0 | 69 | [draft](../../src/engine/starting_up/gamework.c#L94) | A part buffer of count entries for owner |
| `func_001AE160` | `main` 001AE160 | 76 | [draft](../../src/engine/starting_up/gameinit.c#L303) | Clears the game state and sets the starting flags of a new game |
| `flPS2DrawPreparation` | `main` 0019FEE0 | 103 | [draft](../../src/engine/starting_up/frame.c#L328) | Start the next frame: clear it (a full-screen sprite in the clear colour) and set the GS state |
| `decode_npc_set_file_to_spawns` | `main` 001D7720 | 159 | [draft](../../src/engine/starting_up/scenario.c#L334) | The room's NPC placements (r%03d.npc) |
| `refresh_spk_spm_resource_tables` | `main` 001D7320 | 222 | [draft](../../src/engine/starting_up/scenario.c#L604) | The room's speech data for the scene variant lookup\_scene\_auxiliary\_resource\_index picks: per character (and a shared one, slot 4) sp%02d%02d%02d.bin and spm...bin |
| `func_001B1E70` | `main` 001B1E70 | 308 | [draft](../../src/engine/starting_up/gamework.c#L180) | The enemy kinds (and their models) the room's enemy sets have now, for the two enemy groups: the lists before are kept in prev\*, and D\_0023BD84/5 say the group's table changed |

## Engine: text

Fonts and writing text on the screen.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `append_gs_image_upload_dma_packet` | `main` 001B56E0 | 94 | [draft](../../src/engine/text/font.c#L154) | GS packet: an image upload of w x h pixels from src to (dx, dy) in the buffer at dbp |
| `set_up_main_list_in_own_memory` | `main` 001B3DB0 | 159 | [draft](../../src/engine/text/font.c#L385) | Sets the main draw list up for font mode over the font file at font, with its packet buffers in the memory after the glyph buffers instead of the fixed ones |
| `draw_expanded_glyphs_with_shadow` | `main` 001B5C40 | 162 | [draft](../../src/engine/text/font.c#L1618) | Its name says: draw expanded glyphs with shadow |

## Menus: character select

Character select: the lookups behind the select screen and the record pages.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_0034D9C0` | `submain` 0034D9C0 | 385 | [scores_stats_and_restore.c](../../src/menus/character_select/scores_stats_and_restore.c) | Called by func\_0034BBC0. Calls memset, are\_all\_items\_found, add\_found\_documents\_to\_save |
| `capture_game_state` | `submain` 0034E1C0 | 518 | [draft](../../src/menus/character_select/scores_stats_and_restore.c#L1215) | Puts the whole game state into gSuspendedGame: the flags, the rooms' entry states and timers, the records, the first three players, the room's things, the enemies, the items, the doors and ... |

## Menus: collection

The Collection menu, its list screens and unlock flags.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `build_purchased_movie_groups` | `demo` 00555390 | 193 | [draft](../../src/menus/collection/collection_f1.c#L5351) | Its name says: build purchased movie groups |
| `step_brightness_screen` | `demo` 0054A100 | 322 | [draft](../../src/menus/collection/collection_f1.c#L1857) | The brightness screen: left and right (4, 8) set the brightness (two a step below 0x80 and from it, one above), shown as it goes; Circle (0x10) keeps it, 0x4000 resets it to 0x80 |
| `draw_collection_sixteen_entry_grid_with_lock_and_price_state` | `demo` 00555B30 | 473 | [draft](../../src/menus/collection/collection_f1.c#L5644) | The pictures list's page: sixteen cells (two rows of eight) from entry unk10, each with its picture (a lock until it is open), its number and its price, under the list's tabs, scroll bar and blinking ... |

## Menus: inventory map and files

The inventory screen, the item box, the map, the file reader and item messages.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `append_consecutive_item_icon_uploads` | `game` 006A71D0 | 64 | [draft](../../src/menus/inventory_map_and_files/files_and_map_17_f1.c#L73) | Adds the packets for a run of item icons to the item message, one after the other |
| `find_floor_of_room` | `game` 006A8860 | 66 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L615) | The floor of room at height y: the first whose parts include the room, among those of its group y is below the next one of; -1 if none |
| `draw_screen_tab_strip` | `game` 006AA100 | 66 | [draft](../../src/menus/inventory_map_and_files/files_and_map_9_f1.c#L171) | Draws the item message window's three column backgrounds, then the chosen column's highlight, and updates the background's scrolling picture |
| `store_position_record` | `game` 006B9A20 | 76 | [draft](../../src/menus/inventory_map_and_files/files_and_map_13_f1.c#L372) | Puts a position record into the table of 64 position records: a type 5 record is stored as type 4, a used slot with the same id is replaced, and when the table is full the oldest record is dropped to ... |
| `mark_room_seen` | `game` 006AB300 | 89 | [draft](../../src/menus/inventory_map_and_files/files_and_map_3.c#L354) | Marks a room as admitted on the map (reloading the map first if it is loaded) and marks every entry of the door record groups that belong to the room |
| `load_files_screen_data` | `game` 006A5A30 | 92 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L216) | Loads the files screen's background (once, into VRAM) and the room's file texts after it, past the map in the map buffer: where they are, or 0 |
| `func_006AAE20` | `game` 006AAE20 | 103 | [files_and_map_f1.c](../../src/menus/inventory_map_and_files/files_and_map_f1.c) | Called by queue\_menu\_background. Calls append\_background\_sprite, func\_006AAB60 |
| `func_006AE0F0` | `game` 006AE0F0 | 159 | [files_and_map_23_f1.c](../../src/menus/inventory_map_and_files/files_and_map_23_f1.c) | Called by func\_006B1D00. Calls fill\_item\_cell\_text |
| `func_006ABD70` | `game` 006ABD70 | 165 | [files_and_map_f1.c](../../src/menus/inventory_map_and_files/files_and_map_f1.c) | Called by Msg\_ShowNext, GamePhase\_ChangeRoom. Calls load\_loading\_message, set\_window\_text\_en, set\_window\_text\_jp |
| `func_006AAB60` | `game` 006AAB60 | 175 | [files_and_map_f1.c](../../src/menus/inventory_map_and_files/files_and_map_f1.c) | Called by func\_006AAE20. Calls bounce\_spark\_in\_box |
| `gameplay_ui_update_dispatch` | `game` 006AC510 | 175 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L872) | Once a frame: the in-game menu (opened with its buttons when it is closed) |
| `append_background_sprite` | `game` 006A9E20 | 176 | [draft](../../src/menus/inventory_map_and_files/files_and_map_15_f1.c#L295) | Appends one sprite of the files background to its draw packet: the alpha mode, the texture upload and the textured quad, scaled to the screen width |
| `func_006BA610` | `game` 006BA610 | 176 | [files_and_map_3.c](../../src/menus/inventory_map_and_files/files_and_map_3.c) | Called by gameplay\_ui\_update\_dispatch. Calls hide\_virus\_meter, register\_menu\_draw, close\_status\_menu |
| `append_item_icon_sprite` | `game` 006A8FA0 | 192 | [draft](../../src/menus/inventory_map_and_files/files_and_map_5.c#L148) | Appends the draw packet of an item icon: the upload of its texture, then one textured sprite scaled to the screen width and placed from the icon's own position |
| `initialize_map_texture_three_palettes` | `game` 006A69F0 | 219 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L460) | Sets the map module up from the opened map: its tables, its palettes (the second colour lit in the two other copies) and its two draw packets after them in p |
| `append_map_tile_sprite_packet_from_cached_uv_and_draw_state_candidate` | `game` 006A9620 | 220 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Its name says: append map tile sprite packet from cached uv and draw state |
| `place_inventory_cursor` | `game` 006AEA40 | 268 | [draft](../../src/menus/inventory_map_and_files/files_and_map_9_f1.c#L44) | Works out where the item menu's cursor sits on screen for list entry `entry` of player `player` and stores it, with the entry's double-width flag, in one of the menu's two cursor records (`second` ... |
| `func_006B4470` | `game` 006B4470 | 306 | [files_and_map_12_f1.c](../../src/menus/inventory_map_and_files/files_and_map_12_f1.c) | Called by func\_006B5B60. Calls draw\_item\_icon\_entry, draw\_local\_extra\_storage\_icon |
| `func_006AD960` | `game` 006AD960 | 307 | [files_and_map_5.c](../../src/menus/inventory_map_and_files/files_and_map_5.c) | Called by update\_item\_page, func\_006AE420. Calls find\_npc\_model\_name\_index, fill\_item\_cell\_text, ItemSlot\_GetInfo |
| `init_files_background` | `game` 006A6140 | 311 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L254) | Sets the files screen's background up from its image file: 16 palettes after the image, two upload packets after them, and 32 sparks at random |
| `func_006AE420` | `game` 006AE420 | 314 | [files_and_map_13_f1.c](../../src/menus/inventory_map_and_files/files_and_map_13_f1.c) | Called by pickup\_confirmation\_ui\_service, GamePhase\_Playing, gameplay\_ui\_update\_dispatch. Calls close\_status\_menu, hide\_virus\_meter, load\_item\_message\_files |
| `func_006B5B60` | `game` 006B5B60 | 349 | [files_and_map_3.c](../../src/menus/inventory_map_and_files/files_and_map_3.c) | Called by draw\_inventory\_screen. Calls draw\_ui\_sprites, func\_006B4470 |
| `func_006AA210` | `game` 006AA210 | 417 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Called by queue\_menu\_background. Calls append\_background\_sprite, write\_background\_scroll\_uv |
| `func_006B4C70` | `game` 006B4C70 | 431 | [files_and_map_3.c](../../src/menus/inventory_map_and_files/files_and_map_3.c) | Called by draw\_inventory\_screen. Calls is\_item\_page\_ready, item\_shows\_count, is\_countable\_item |
| `func_006A7360` | `game` 006A7360 | 542 | [files_and_map_7.c](../../src/menus/inventory_map_and_files/files_and_map_7.c) | Called by func\_006B72D0. Calls Map\_IsLevelShown, set\_item\_icon\_color, test\_room\_seen |
| `func_006B38E0` | `game` 006B38E0 | 640 | [files_and_map_8.c](../../src/menus/inventory_map_and_files/files_and_map_8.c) | Called by gameplay\_ui\_update\_dispatch. Calls close\_status\_menu, center\_map\_view\_on\_player, register\_menu\_draw |
| `func_006A7D60` | `game` 006A7D60 | 668 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Called by func\_006B72D0. Calls test\_room\_seen, get\_or\_mark\_marker\_group |
| `func_006AFBE0` | `game` 006AFBE0 | 873 | [files_and_map_15_f1.c](../../src/menus/inventory_map_and_files/files_and_map_15_f1.c) | Called by func\_006B1D00. Calls run\_item\_confirm\_screen\_a, run\_item\_confirm\_screen\_b, run\_room\_item\_take\_request |
| `func_006B0A40` | `game` 006B0A40 | 1,157 | [files_and_map_8.c](../../src/menus/inventory_map_and_files/files_and_map_8.c) | Called by func\_006B1D00. Calls run\_item\_action\_handler, clear\_item\_message, move\_bounded\_byte\_cursor |
| `func_006B1D00` | `game` 006B1D00 | 1,213 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Called by update\_item\_page. Calls ItemSlot\_GetInfo, fill\_item\_cell\_text, end\_item\_selection |
| `func_006B72D0` | `game` 006B72D0 | 1,255 | [files_and_map_19_f1.c](../../src/menus/inventory_map_and_files/files_and_map_19_f1.c) | Called by draw\_menu\_page. Calls send\_item\_icon\_packets, project\_integer\_world\_xz, project\_player\_to\_map\_view |

## Menus: title screen

The title screen, the menus before a game, the demos.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_00540040` | `demo` 00540040 | 2 | a new file | Nothing known yet |
| `start_character_wheel_turn` | `demo` 00545350 | 119 | [draft](../../src/menus/title_screen/title.c#L3985) | Starts a turn of the character wheel (sub 0: to the right) |
| `func_00552840` | `demo` 00552840 | 205 | [title.c](../../src/menus/title_screen/title.c) | Called by func\_00551F80. Calls set\_active\_font\_draw\_order, set\_font\_square\_size, set\_active\_font\_palette\_index |
| `draw_partner_step` | `demo` 00546D40 | 340 | [draft](../../src/menus/title_screen/title.c#L4791) | Its name says: draw partner step |
| `draw_difficulty_step` | `demo` 00547CF0 | 382 | [draft](../../src/menus/title_screen/title.c#L4877) | Draws the difficulty screen |
| `draw_character_step` | `demo` 00546500 | 528 | [draft](../../src/menus/title_screen/title.c#L4053) | Draws the character screen (or the item list, sel 6) |
| `run_partner_step` | `demo` 00547340 | 619 | [draft](../../src/menus/title_screen/title.c#L4255) | The select screen's partner step (state 10): chooses whether the player gets partners (gBootInfo[5] is 0 or 2), goes on to the difficulty step on confirm and back to the character step on cancel |
| `run_select_state_machine` | `demo` 00543050 | 636 | [draft](../../src/menus/title_screen/title.c#L2010) | The select screen: first the save data question, then the screens of the select itself |

## Online: connection

Talking to the online servers: the network connection itself.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `CngSessionStart_online` | `main` 001CBC30 | 50 | [draft](../../src/online/connection/device_and_session_start.c#L103) | Its name says: CngSessionStart online |
| `DeviceUpdateStatus` | `main` 001CB8D0 | 88 | [draft](../../src/online/connection/session_exit_f1.c#L44) | draft: 12 words differ; count is kept in s0 and the product id pointer in s4, the original has them the other way round |
| `CngRecvMsg` | `main` 001CBF40 | 100 | [draft](../../src/online/connection/session_traffic.c#L46) | The next message from the session into out, with its sender in \*id: a member leaving is taken out of the member list (4), game data is appended (1); 32 after a session error |
| `InetDisconnectAll` | `main` 001CEE40 | 381 | [connect_disconnect_step.c](../../src/online/connection/connect_disconnect_step.c) | Its name says: InetDisconnectAll |
| `mcsls_recv` | `main` 001C9D60 | 468 | [mcs_session_start.c](../../src/online/connection/mcs_session_start.c) | Its name says: mcsls recv |
| `prot_00` | `main` 001CD6B0 | 659 | [net_connection.c](../../src/online/connection/net_connection.c) | Its name says: prot 00 |
| `prot_01` | `main` 001CE100 | 782 | [net_connection.c](../../src/online/connection/net_connection.c) | Its name says: prot 01 |

## Online: game session

An online game while it runs: joining it, passing messages, who owns which item.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_00820040` | `netaq` 00820040 | 2 | a new file | Nothing known yet |
| `func_00820080` | `netaq` 00820080 | 311 | a new file | Called by process\_received\_messages. Calls disabled\_feature\_query\_zero, draw\_debug\_text\_at\_cursor, unpack\_bundled\_messages |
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
| `func_005BD010` | `netwk` 005BD010 | 182 | [mail_account_screens.c](../../src/online/lobby/accounts_and_records/mail_account_screens.c) | Called by run\_account\_screens\_frame. Calls fade\_screen\_out, is\_fade\_idle, stop\_music |
| `func_005AC750` | `netwk` 005AC750 | 200 | [online_results_and_rankings_short.c](../../src/online/lobby/accounts_and_records/online_results_and_rankings_short.c) | Called by run\_room\_entry\_steps. Calls cnLbc\_CheckInFloorOrder, create\_predefined\_modal\_text\_callback, start\_request\_timeout |
| `func_005B31B0` | `netwk` 005B31B0 | 467 | [online_results_and_rankings_short.c](../../src/online/lobby/accounts_and_records/online_results_and_rankings_short.c) | Called by dispatch\_handoff\_phases. Calls memcpy, strcmp, run\_chat\_line |

## Online: lobby, chat

Chat.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `mask_dictionary_terms` | `netwk` 005A8BF0 | 117 | [draft](../../src/online/lobby/chat/chat_window.c#L157) | Its name says: mask dictionary terms |
| `func_005A8650` | `netwk` 005A8650 | 274 | [chat_window.c](../../src/online/lobby/chat/chat_window.c) | Called by service\_room\_ready\_menu, func\_005ABAB0, func\_005B4890. Calls ui\_draw\_set\_size, read\_list\_next\_key, draw\_lobby\_text |

## Online: lobby, friends and mail

Friend lists and messages.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `MailScreen_NextAccount` | `netwk` 005BCC70 | 103 | [draft](../../src/online/lobby/friends_and_mail/mail_next.c#L24) | Moves the mail screen on to the next stored account, by why the screen opened: tries the next account, opens the account menu when there is a choice, or ends the screen when none is left |
| `func_005AACC0` | `netwk` 005AACC0 | 340 | [friend_list_screens.c](../../src/online/lobby/friends_and_mail/friend_list_screens.c) | Calls ui\_draw\_set\_size, ui\_draw\_set\_color, draw\_lobby\_text |
| `func_005B9B20` | `netwk` 005B9B20 | 399 | [member_list.c](../../src/online/lobby/friends_and_mail/member_list.c) | Called by run\_member\_page. Calls Menu\_MoveListCursor, cursor\_nav\_byte, request\_bank12\_sound\_by\_event |

## Online: lobby, keyboard

The on-screen and USB keyboards.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `palette_ng_sub` | `netwk` 00555860 | 116 | [draft](../../src/online/lobby/keyboard/f_sk_2.c#L59) | about 80 words off: the original keeps the switch value (andi v1) apart from the default value (andi t2) |
| `sk_cursor_mv` | `netwk` 00553BB0 | 186 | [draft](../../src/online/lobby/keyboard/f_sk.c#L508) | 22 words off: the original loads the keyboard pointer into v1 first; a2, a3 and the loop's temporaries shift |
| `roma_ck_sub` | `netwk` 005A6EB0 | 191 | [draft](../../src/online/lobby/keyboard/f_hk_2.c#L550) | Takes the romaji typed just before the cursor and, when it spells a syllable in roma\_tbl, replaces it in the letters typed with that syllable's kana in the form asked for (KBD\_KANA\_\*) |
| `func_005A5610` | `netwk` 005A5610 | 314 | [f_hk_2.c](../../src/online/lobby/keyboard/f_hk_2.c) | Called by sk\_cmd\_input. Calls cmd\_kakutei\_all, hk\_shift\_key\_ck, sk\_zenkaku\_ck |
| `func_005A7660` | `netwk` 005A7660 | 389 | [f_hk_2.c](../../src/online/lobby/keyboard/f_hk_2.c) | Called by func\_00554E60. Calls set\_font\_glyph\_sizes, strlen, sk\_letlenU |
| `func_00554E60` | `netwk` 00554E60 | 448 | [f_sk_d.c](../../src/online/lobby/keyboard/f_sk_d.c) | Called by draw\_overlay\_pool\_and\_avatars, Browser\_RunKeyboard, run\_settings\_screens. Calls emit\_scaled\_browser\_solid\_rectangle\_packet\_with\_caller\_depth, SetFilterMode, hk\_cursor\_check |

## Online: lobby, menus

The lobby's menus and options.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `lookup_grouped_obfuscated_item_label_or_scenario_item_literal` | `netwk` 00599D00 | 77 | [draft](../../src/online/lobby/menus/item_label.c#L30) | The label of item id: a fixed text from 10000 up, else the name found in the label file; 0 when the file is not loaded or has no such item |
| `func_005BCE30` | `netwk` 005BCE30 | 82 | [draft](../../src/online/lobby/menus/mail_wait_f1.c#L34) | 11 words differ: the countdown and the two flag tests use $v0 where the original uses $v1; the rest is the same |
| `choose_session_variant_avoiding_previous_choices_candidate` | `netwk` 00552C80 | 104 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Its name says: choose session variant avoiding previous choices |
| `prepare_avatar_bone_matrices_and_submit_visible_submeshes` | `netwk` 005487D0 | 114 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Its name says: prepare avatar bone matrices and submit visible submeshes |
| `emit_scaled_browser_solid_rectangle_packet_with_caller_depth` | `netwk` 00599040 | 126 | [countdown_and_sprites.c](../../src/online/lobby/menus/countdown_and_sprites.c) | Its name says: emit scaled browser solid rectangle packet with caller depth |
| `func_0054E540` | `netwk` 0054E540 | 131 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Calls cnLBS\_Get\_LoginWarningMessage, cnetGet\_Login\_DecideUserID, cnetGet\_Login\_DecideUserHandle |
| `run_auxiliary_resource_transition_and_restore_render_callback` | `netwk` 0054B250 | 138 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Its name says: run auxiliary resource transition and restore render callback |
| `initialize_eight_character_selection_ui_and_sixty_sprite_records` | `netwk` 005D34D0 | 138 | [end_of_netwk_short.c](../../src/online/lobby/menus/end_of_netwk_short.c) | Its name says: initialize eight character selection ui and sixty sprite records |
| `blend_actor_animation_track_and_root_motion_candidate_00545810` | `netwk` 00545810 | 141 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Its name says: blend actor animation track and root motion candidate 00545810 |
| `func_00549CE0` | `netwk` 00549CE0 | 155 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Called by submit\_visible\_lobby\_avatars. Calls memset, flSetRenderState, func\_00549C10 |
| `func_0054AFE0` | `netwk` 0054AFE0 | 155 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Called by run\_startup\_step. Calls test\_notice\_priority, start\_request\_timeout, cnLBS\_Answer\_LoginWarningMessage |
| `func_0054ED50` | `netwk` 0054ED50 | 160 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Called by bootstrap\_callback\_registry\_and\_local\_identity\_request. Calls memset, memcpy, mcsls\_get\_error\_code |
| `func_005D22C0` | `netwk` 005D22C0 | 171 | [draft](../../src/online/lobby/menus/end_of_netwk_short.c#L208) | Called by func\_005D2210. Calls fade\_screen\_out, configure\_stream\_channel\_level\_ramp, start\_request\_timeout |
| `draw_menu_page_lines` | `netwk` 005969D0 | 177 | [draft](../../src/online/lobby/menus/menu_page_lines.c#L30) | Draws a page's lines |
| `func_0054DF50` | `netwk` 0054DF50 | 180 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Calls cnLBS\_Get\_RoomLeaveUser, memcpy, lookup\_id\_to\_byte |
| `split_text_into_segments` | `netwk` 0054F690 | 186 | [draft](../../src/online/lobby/menus/online_front_end_small.c#L6555) | Splits the text at the cursor into at most 30 segments of start pointer and byte length; returns the next free segment |
| `dispatch_avatar_animation_frame_events_and_thresholds` | `netwk` 005452C0 | 192 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Its name says: dispatch avatar animation frame events and thresholds |
| `Prim_Tri` | `netwk` 00599240 | 194 | [countdown_and_sprites.c](../../src/online/lobby/menus/countdown_and_sprites.c) | Its name says: Prim Tri |
| `func_005D46E0` | `netwk` 005D46E0 | 203 | [end_of_netwk_short.c](../../src/online/lobby/menus/end_of_netwk_short.c) | Called by func\_005D40A0. Calls set\_active\_font\_draw\_order, set\_active\_font\_palette\_index, set\_font\_square\_size |
| `enumerate_select_and_submit_configuration_identity_records_candidate` | `netwk` 0054B480 | 222 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Its name says: enumerate select and submit configuration identity records |
| `animate_choice_arrow_visibility_and_alpha_phase` | `netwk` 00550500 | 222 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Its name says: animate choice arrow visibility and alpha phase |
| `func_00566820` | `netwk` 00566820 | 230 | [draft](../../src/online/lobby/menus/quit_input.c#L35) | Takes the confirm, cancel and direction input of the quit menu; a held direction repeats every 8th frame |
| `func_00541750` | `netwk` 00541750 | 245 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Called by func\_00541270. Calls fade\_screen\_out, clear\_overlay\_callback\_pool, memset |
| `bootstrap_callback_registry_and_local_identity_request` | `netwk` 0054A9F0 | 245 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Its name says: bootstrap callback registry and local identity request |
| `func_005D4C70` | `netwk` 005D4C70 | 253 | [end_of_netwk_short.c](../../src/online/lobby/menus/end_of_netwk_short.c) | Called by func\_005D4A70. Calls func\_005D4BD0 |
| `func_005D1CC0` | `netwk` 005D1CC0 | 256 | [end_of_netwk_short.c](../../src/online/lobby/menus/end_of_netwk_short.c) | Called by dispatch\_auto\_room\_search. Calls start\_request\_timeout, cnLbc\_CheckInFloorOrder, cnLBS\_RoomCreate |
| `bind_avatar_animation_track_and_prepare_root_blend` | `netwk` 00545BC0 | 293 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Its name says: bind avatar animation track and prepare root blend |
| `func_005D5070` | `netwk` 005D5070 | 297 | [end_of_netwk_short.c](../../src/online/lobby/menus/end_of_netwk_short.c) | Called by func\_005D46E0. Calls begin\_render\_pass\_once, flSetRenderState, set\_blend\_mode |
| `func_005D40A0` | `netwk` 005D40A0 | 400 | [end_of_netwk_short.c](../../src/online/lobby/menus/end_of_netwk_short.c) | Called by CharSelect\_Step. Calls init\_sprite\_layout, CharSelect\_SetPortraits, restore\_char\_carousel |
| `func_00595B30` | `netwk` 00595B30 | 403 | [countdown_and_sprites.c](../../src/online/lobby/menus/countdown_and_sprites.c) | Called by func\_005D5960. Calls Net\_McWorkInit, dialog\_open\_set, init\_card\_work |
| `func_00595450` | `netwk` 00595450 | 438 | [countdown_and_sprites.c](../../src/online/lobby/menus/countdown_and_sprites.c) | Called by SavedMembers\_StepDelete, presence\_list\_net\_tick, func\_005A9A20. Calls Net\_McWorkInit, memset, memcpy |
| `func_00549F50` | `netwk` 00549F50 | 461 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Called by update\_lobby\_avatars. Calls flvecCalcLength, AvatarGrid\_CheckPosition, flvecNormalize |
| `func_005C04F0` | `netwk` 005C04F0 | 605 | [front_end_menu_widgets_f1.c](../../src/online/lobby/menus/front_end_menu_widgets_f1.c) | Calls ui\_draw\_set\_color, ui\_draw\_set\_size, resolve\_profile\_record\_name |
| `func_005A9A20` | `netwk` 005A9A20 | 1,020 | [front_subscreen_f1.c](../../src/online/lobby/menus/front_subscreen_f1.c) | Called by func\_005A9930. Calls FriendData\_CopyToTemp, alloc\_message\_browser\_text\_cb, cursor\_nav\_byte |
| `func_005511B0` | `netwk` 005511B0 | 1,079 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Calls widget\_channel\_matches, ui\_draw\_set\_color, ui\_draw\_set\_size |

## Online: lobby, network settings

Setting up the network connection.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `offer_stored_settings` | `netwk` 005C92D0 | 134 | [draft](../../src/online/lobby/network_settings/settings_list.c#L104) | Looks on the memory card for the settings used last time and, when found, applies them without asking and waits for confirm; returns 1 then |
| `draw_sprites` | `netwk` 005CD550 | 156 | [draft](../../src/online/lobby/network_settings/settings_drawing.c#L1478) | Draws count sprites moved by x and y in one colour, mirroring each one's picture as its flip asks |
| `func_0058D780` | `netwk` 0058D780 | 209 | [network_screens.c](../../src/online/lobby/network_settings/network_screens.c) | Called by draw\_net\_screens. Calls memset, sprintf, Text\_WidenToDoubleByte |
| `func_0058A860` | `netwk` 0058A860 | 214 | [network_screens.c](../../src/online/lobby/network_settings/network_screens.c) | Calls close\_net\_screens\_when\_ready, Net\_fade\_kill, Net\_setBGcolor |
| `func_00596360` | `netwk` 00596360 | 226 | [network_text.c](../../src/online/lobby/network_settings/network_text.c) | Called by draw\_help\_page, draw\_short\_help\_page. Calls strchr, memset, ncm\_char\_length |
| `func_0058ABC0` | `netwk` 0058ABC0 | 288 | [network_screens.c](../../src/online/lobby/network_settings/network_screens.c) | Calls Ncm\_spr\_TITLE\_set, Ncm\_mssage\_disp\_req, close\_net\_screens\_when\_ready |
| `draw_net_screens` | `netwk` 0058E290 | 327 | [network_screens.c](../../src/online/lobby/network_settings/network_screens.c) | Its name says: draw net screens |
| `func_00591C30` | `netwk` 00591C30 | 408 | [network_save_dialog.c](../../src/online/lobby/network_settings/network_save_dialog.c) | Called by func\_00597740. Calls Net\_McWorkInit, init\_card\_work, start\_card\_save |
| `func_00596D90` | `netwk` 00596D90 | 415 | [network_front_end.c](../../src/online/lobby/network_settings/network_front_end.c) | Called by run\_net\_screens. Calls configure\_stream\_channel\_level\_ramp, stop\_frontend\_movie, set\_active\_font\_render\_flag |
| `dnas_connect_state_machine` | `netwk` 00593740 | 441 | [network_save_dialog.c](../../src/online/lobby/network_settings/network_save_dialog.c) | Its name says: dnas connect state machine |
| `func_00589920` | `netwk` 00589920 | 975 | [network_screens.c](../../src/online/lobby/network_settings/network_screens.c) | Calls close\_net\_screens\_when\_ready, Net\_setBGcolor, Net\_fade\_kill |
| `func_00593E30` | `netwk` 00593E30 | 1,273 | [network_save_dialog.c](../../src/online/lobby/network_settings/network_save_dialog.c) | Called by func\_00589920. Calls Net\_McWorkInit, McActInit, memset |
| `yn_netcnf_menu_move` | `netwk` 005C94F0 | 1,274 | [draft](../../src/online/lobby/network_settings/settings_menu_steps.c#L308) | One frame of the settings list screen |
| `func_00592290` | `netwk` 00592290 | 1,320 | [network_save_dialog.c](../../src/online/lobby/network_settings/network_save_dialog.c) | Called by func\_00597740. Calls Net\_McWorkInit, clear\_settings\_load\_buffer, load\_network\_card\_icon\_asset |
| `func_0058BB60` | `netwk` 0058BB60 | 1,584 | [network_screens.c](../../src/online/lobby/network_settings/network_screens.c) | Called by run\_auxiliary\_resource\_transition\_and\_restore\_render\_callback. Calls reset\_net\_screens, Net\_work\_init\_all, Net\_setBGcolor |
| `func_0058E810` | `netwk` 0058E810 | 3,250 | [network_screens.c](../../src/online/lobby/network_settings/network_screens.c) | Called by draw\_net\_screens. Calls use\_net\_picture, memset, memcpy |

## Online: lobby, rooms and floors

Choosing an area and a room, and waiting in it.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `AvatarScene_LoadFog` | `netwk` 00549A30 | 64 | [draft](../../src/online/lobby/rooms_and_floors/avatar_scene_f1.c#L76) | Its name says: AvatarScene LoadFog |
| `RoomSearch_UpdateRanges` | `netwk` 005AD260 | 68 | [draft](../../src/online/lobby/rooms_and_floors/arealist.c#L16) | Sets each list's range from its length, then lets the chosen place of each list narrow the range and place of the lists it links to |
| `RoomSearch_StepChoice` | `netwk` 005AD370 | 68 | [draft](../../src/online/lobby/rooms_and_floors/arealist.c#L67) | Moves the cursor of list n one place left or right, keeping it between its range's ends |
| `AvatarScene_LoadLights` | `netwk` 005498B0 | 95 | [draft](../../src/online/lobby/rooms_and_floors/avatar_scene_f1.c#L198) | Its name says: AvatarScene LoadLights |
| `QuickEntry_PickRoom` | `netwk` 005D1920 | 112 | [draft](../../src/online/lobby/rooms_and_floors/room_steps_f1.c#L116) | As in the other game: Picks the room to enter by itself: a waiting room (state 3) the player's kind may join, else an open one (state 1); after a set number of frames without either, gives up |
| `periph_async_poll_sm` | `netwk` 005D0900 | 139 | [game_start.c](../../src/online/lobby/rooms_and_floors/game_start.c) | Its name says: periph async poll sm |
| `place_or_walk_avatar_to_entry_position_and_face_camera` | `netwk` 00544BE0 | 151 | [avatar_scene_f1.c](../../src/online/lobby/rooms_and_floors/avatar_scene_f1.c) | Its name says: place or walk avatar to entry position and face camera |
| `func_005B2D90` | `netwk` 005B2D90 | 195 | [joined_room_screens.c](../../src/online/lobby/rooms_and_floors/joined_room_screens.c) | Called by dispatch\_handoff\_frontend. Calls strcmp, start\_request\_timeout, memcpy |
| `animate_pulsing_arrows_beside_active_room_configuration_value` | `netwk` 005B0B50 | 199 | [room_list_and_entry_widgets.c](../../src/online/lobby/rooms_and_floors/room_list_and_entry_widgets.c) | Its name says: animate pulsing arrows beside active room configuration value |
| `func_005AB6A0` | `netwk` 005AB6A0 | 202 | [room_join_and_create_steps.c](../../src/online/lobby/rooms_and_floors/room_join_and_create_steps.c) | Called by func\_005AB620. Calls fade\_screen\_in, clear\_overlay\_callback\_pool, run\_chat\_line |
| `func_005B5000` | `netwk` 005B5000 | 203 | [joined_room_screens_f1.c](../../src/online/lobby/rooms_and_floors/joined_room_screens_f1.c) | Calls ui\_draw\_set\_size, ui\_draw\_set\_color, sprintf |
| `func_005ADDF0` | `netwk` 005ADDF0 | 207 | [room_join_and_create_steps.c](../../src/online/lobby/rooms_and_floors/room_join_and_create_steps.c) | Called by dispatch\_room\_join\_frontend\_seven\_phases. Calls guard\_selected\_room\_status, cnLbc\_CheckInFloorOrder, create\_overlay\_layout\_lists |
| `func_005D0330` | `netwk` 005D0330 | 226 | [draft](../../src/online/lobby/rooms_and_floors/game_start.c#L665) | Draws the selected player's name, id, ranks and counts at the slot's positions |
| `func_005471F0` | `netwk` 005471F0 | 266 | [hit_geometry_f1.c](../../src/online/lobby/rooms_and_floors/hit_geometry_f1.c) | Called by update\_lobby\_avatars. Calls flvecApplyMat33, flvecCopy, hit\_cap\_pk |
| `AvatarScene_MoveDebugCamera` | `netwk` 005493C0 | 270 | [draft](../../src/online/lobby/rooms_and_floors/avatar_scene_f1.c#L411) | A developer camera: with the camera pad's buttons it moves and turns the lobby camera, faster with one button held and slower with another; one button combination puts it back where it started |
| `func_005B4890` | `netwk` 005B4890 | 306 | [joined_room_screens.c](../../src/online/lobby/rooms_and_floors/joined_room_screens.c) | Calls ui\_draw\_set\_size, ui\_draw\_set\_color, cnLbc\_CheckInFloorOrder |
| `draw_room_browser_rows_status_details_and_selection_highlight` | `netwk` 005AF010 | 323 | [room_list_and_entry_widgets.c](../../src/online/lobby/rooms_and_floors/room_list_and_entry_widgets.c) | Its name says: draw room browser rows status details and selection highlight |
| `SavedMembers_StepDelete` | `netwk` 005B6FD0 | 324 | [draft](../../src/online/lobby/rooms_and_floors/room_steps_f1.c#L211) | The delete question of the friend list: asks, removes the friend, saves, and moves the cursor back |
| `func_005B0EF0` | `netwk` 005B0EF0 | 459 | [room_list_and_entry_widgets.c](../../src/online/lobby/rooms_and_floors/room_list_and_entry_widgets.c) | Calls release\_overlay\_callback\_record, resolve\_profile\_record\_name, ui\_draw\_set\_size |
| `func_005B5420` | `netwk` 005B5420 | 1,030 | [joined_room_screens.c](../../src/online/lobby/rooms_and_floors/joined_room_screens.c) | Called by func\_005B2040, func\_005B31B0. Calls sprintf, emit\_display\_list\_line, memset |

## Online: lobby, talking to the server

The messages to and from the lobby server.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_0056B5B0` | `netwk` 0056B5B0 | 79 | [draft](../../src/online/lobby/talking_to_the_server/net_level1_list_f1.c#L103) | Called by func\_00569700 |
| `service_six_phase_legacy_blob_chunk_controller` | `netwk` 005D1380 | 138 | [net_downloads.c](../../src/online/lobby/talking_to_the_server/net_downloads.c) | Its name says: service six phase legacy blob chunk controller |
| `func_0056C450` | `netwk` 0056C450 | 154 | [draft](../../src/online/lobby/talking_to_the_server/net_level1_list_f1.c#L517) | Called by lay\_out\_arrived\_page, retry\_page\_load. Calls strncmp, clear\_form\_query, strcmp |
| `coordinate_profile_dictionary_and_avatar_scene_entry` | `netwk` 0054BBF0 | 230 | [net_login_f1.c](../../src/online/lobby/talking_to_the_server/net_login_f1.c) | Its name says: coordinate profile dictionary and avatar scene entry |
| `draw_id_and_handle_windows` | `netwk` 0054D3A0 | 331 | [draft](../../src/online/lobby/talking_to_the_server/lobby_events_f1.c#L95) | Its name says: draw id and handle windows |
| `func_0058B3D0` | `netwk` 0058B3D0 | 354 | [net_setup_patch_f1.c](../../src/online/lobby/talking_to_the_server/net_setup_patch_f1.c) | Calls Net\_LoadOverlay, Net\_setBGcolor, Net\_fade\_kill |
| `func_00597740` | `netwk` 00597740 | 736 | [cnf_work_f1.c](../../src/online/lobby/talking_to_the_server/cnf_work_f1.c) | Calls Ncm\_mssage\_disp\_req, init\_card\_work, start\_card\_save |
| `func_0056B6F0` | `netwk` 0056B6F0 | 854 | [draft](../../src/online/lobby/talking_to_the_server/net_level1_list_f1.c#L242) | Called by func\_00569700. Calls SetNextURL, Browser\_ResetToModeOne, memset |

## Online: lobby, web pages

The small web browser that shows the lobby's pages.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Browser_ColorSlot` | `netwk` 005634A0 | 80 | [draft](../../src/online/lobby/web_pages/drawing/text_colours.c#L28) | The browser's text colour as a palette slot: finds the one already made for color (0 means 1) and flag, else makes one in a free slot (2 to 15); 1 if none is free |
| `Page_DrawTextLine` | `netwk` 005743A0 | 108 | [draft](../../src/online/lobby/web_pages/drawing/one_line_of_text.c#L28) | Draws one line of text at (x, y) in half the brightness of the colour (0xAARRGGBB; the alpha is replaced), at the given size |
| `finish_cell_tag` | `netwk` 00581930 | 109 | [table_tags.c](../../src/online/lobby/web_pages/html_tags/table_tags.c) | Its name says: finish cell tag |
| `DlgMenu_Draw` | `netwk` 005728B0 | 116 | [draft](../../src/online/lobby/web_pages/drawing/page_objects_and_small_menu.c#L69) | The menu window's draw task: its frame, its three lines and a box around the chosen one |
| `upload_png_palette_with_clut_swizzle_and_binary_transparency` | `netwk` 005C5CE0 | 127 | [png_and_bmp.c](../../src/online/lobby/web_pages/pictures/png_and_bmp.c) | Its name says: upload png palette with clut swizzle and binary transparency |
| `MoveAndTransSet` | `netwk` 005631F0 | 128 | [draft](../../src/online/lobby/web_pages/drawing/queueing_the_passes.c#L38) | Each frame: sets the background colour (the page's own, or black while a dialog or fade has the screen) and queues the browser's draw layers in order: background, page objects, scroll bars and title, ... |
| `load_png_texture` | `netwk` 005C5AD0 | 132 | [png_and_bmp.c](../../src/online/lobby/web_pages/pictures/png_and_bmp.c) | Its name says: load png texture |
| `Browser_WaitForPage` | `netwk` 00562340 | 142 | [draft](../../src/online/lobby/web_pages/browser_steps/waiting_for_the_page.c#L41) | One frame of waiting for the requested page: asks CheckHTMLSource what has arrived and acts on its answer |
| `Browser_ReadPad` | `netwk` 00574EA0 | 149 | [resizing_a_memory_block.c](../../src/online/lobby/web_pages/loading_and_cache/resizing_a_memory_block.c) | Its name says: Browser ReadPad |
| `BrowserDlg_DrawPortalTop` | `netwk` 0057BEC0 | 155 | [shapes.c](../../src/online/lobby/web_pages/drawing/shapes.c) | Its name says: BrowserDlg DrawPortalTop |
| `Page_PointAt` | `netwk` 00569360 | 160 | [draft](../../src/online/lobby/web_pages/input_and_focus/item_under_the_pointer.c#L17) | Puts the focus on the page item under the pointer; over a scroll bar or over no item the focus stays as it was |
| `Page_DrawFocus` | `netwk` 0057ABD0 | 169 | [draft](../../src/online/lobby/web_pages/input_and_focus/drawing_the_focus.c#L36) | Marks the focused item: a button gets its skin piece, anything else a blinking frame cut off at the foot |
| `decode_png_rows_to_padded_rgb_alpha_or_eight_bit_indices` | `netwk` 005C5810 | 175 | [png_and_bmp.c](../../src/online/lobby/web_pages/pictures/png_and_bmp.c) | Its name says: decode png rows to padded rgb alpha or eight bit indices |
| `Prim_Sprite` | `netwk` 00574550 | 179 | [rectangles_and_sprites.c](../../src/online/lobby/web_pages/drawing/rectangles_and_sprites.c) | Its name says: Prim Sprite |
| `BrowserDlg_DrawOk` | `netwk` 0057B760 | 191 | [shapes.c](../../src/online/lobby/web_pages/drawing/shapes.c) | Its name says: BrowserDlg DrawOk |
| `png_decode_idat` | `netwk` 005C4D20 | 192 | [png_and_bmp.c](../../src/online/lobby/web_pages/pictures/png_and_bmp.c) | Its name says: png decode idat |
| `CheckAllImages` | `netwk` 00565760 | 220 | [asking_for_page_images.c](../../src/online/lobby/web_pages/pictures/asking_for_page_images.c) | Its name says: CheckAllImages |
| `CheckHTMLSource` | `netwk` 005652B0 | 221 | [text_colours.c](../../src/online/lobby/web_pages/drawing/text_colours.c) | Its name says: CheckHTMLSource |
| `DlgVScroll_Draw` | `netwk` 00571C20 | 231 | [draft](../../src/online/lobby/web_pages/drawing/windows_and_scroll_bars.c#L202) | Draws the vertical scroll bar: its two arrows, its track and, when the page can scroll, its thumb |
| `Layout_SpreadColumns` | `netwk` 00587250 | 242 | [draft](../../src/online/lobby/web_pages/page_layout/cell_widths.c#L331) | MH2's Layout\_SpreadColumns: gives a table's spare width to its columns by their widest and narrowest content |
| `Page_ScrollToItem` | `netwk` 00567210 | 244 | [draft](../../src/online/lobby/web_pages/input_and_focus/moving_the_focus.c#L20) | Draft: two instructions long, 167 of 244 words differ; the float to int scroll steps are written differently |
| `lay_out_arrived_page` | `netwk` 00562880 | 245 | [draft](../../src/online/lobby/web_pages/browser_steps/page_has_arrived.c#L26) | Takes the fetch result, then lays the new page out and scrolls to the anchor its address named |
| `func_00568600` | `netwk` 00568600 | 254 | [back_forward_and_reload.c](../../src/online/lobby/web_pages/input_and_focus/back_forward_and_reload.c) | Called by Dialog\_PageStep. Calls ScrollXY |
| `BrowserDlg_DrawYesNo` | `netwk` 0057B340 | 264 | [shapes.c](../../src/online/lobby/web_pages/drawing/shapes.c) | Its name says: BrowserDlg DrawYesNo |
| `func_0057BA60` | `netwk` 0057BA60 | 279 | [shapes.c](../../src/online/lobby/web_pages/drawing/shapes.c) | Called by DlgBox\_Draw. Calls drawDialogMenu, PageTex\_Get, Prim\_DrawSprite |
| `BrowserDlg_DrawMsgBox` | `netwk` 0057AE80 | 303 | [shapes.c](../../src/online/lobby/web_pages/drawing/shapes.c) | Its name says: BrowserDlg DrawMsgBox |
| `Html_Csv` | `netwk` 0057CF70 | 331 | [list_cursor_and_entries_f1.c](../../src/online/lobby/web_pages/input_and_focus/list_cursor_and_entries_f1.c) | Its name says: Html Csv |
| `Page_TileImage` | `netwk` 0057C130 | 337 | [shapes.c](../../src/online/lobby/web_pages/drawing/shapes.c) | Its name says: Page TileImage |
| `DlgInput_Draw` | `netwk` 00572D30 | 352 | [bars_menu_and_pointer.c](../../src/online/lobby/web_pages/drawing/bars_menu_and_pointer.c) | Its name says: DlgInput Draw |
| `func_0056ED60` | `netwk` 0056ED60 | 379 | [request_queue.c](../../src/online/lobby/web_pages/loading_and_cache/request_queue.c) | Called by wait\_for\_post\_answer, wait\_for\_last\_post\_answer, wait\_for\_answer\_then\_show\_error. Calls strncmp, bs\_route\_commit, ImgCache\_MakeTexture |
| `Dialog_ChoiceStep` | `netwk` 00566C00 | 382 | [dialog_steps.c](../../src/online/lobby/web_pages/dialogs/dialog_steps.c) | Its name says: Dialog ChoiceStep |
| `func_00568A00` | `netwk` 00568A00 | 406 | [back_forward_and_reload.c](../../src/online/lobby/web_pages/input_and_focus/back_forward_and_reload.c) | Called by Dialog\_PageStep |
| `parse_png_chunks_and_construct_padded_image_descriptor` | `netwk` 005C5180 | 419 | [png_and_bmp.c](../../src/online/lobby/web_pages/pictures/png_and_bmp.c) | Its name says: parse png chunks and construct padded image descriptor |
| `Dialog_PageStep` | `netwk` 00566050 | 480 | [dialog_steps.c](../../src/online/lobby/web_pages/dialogs/dialog_steps.c) | Its name says: Dialog PageStep |
| `DlgPointer_Draw` | `netwk` 005733E0 | 500 | [bars_menu_and_pointer.c](../../src/online/lobby/web_pages/drawing/bars_menu_and_pointer.c) | Its name says: DlgPointer Draw |
| `func_005C6600` | `netwk` 005C6600 | 527 | [png_and_bmp.c](../../src/online/lobby/web_pages/pictures/png_and_bmp.c) | Called by func\_0058BB60. Calls McActInit, Ncm\_mssage\_disp\_req, McActSave0Set |
| `func_00567B70` | `netwk` 00567B70 | 581 | [dialog_steps.c](../../src/online/lobby/web_pages/dialogs/dialog_steps.c) | Called by Dialog\_PageStep. Calls sinf, cosf, PageObj\_Activate |
| `func_0056A160` | `netwk` 0056A160 | 630 | [scrolling_and_pointer.c](../../src/online/lobby/web_pages/input_and_focus/scrolling_and_pointer.c) | Called by func\_00569700. Calls move\_page\_by\_pad, play\_confirm\_sound |
| `func_00569700` | `netwk` 00569700 | 662 | [scrolling_and_pointer.c](../../src/online/lobby/web_pages/input_and_focus/scrolling_and_pointer.c) | Called by Dialog\_PageStep. Calls play\_confirm\_sound, Browser\_OpenKeyboard, SetNextURL |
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
| `func_00821950` | `single` 00821950 | 111 | [draft](../../src/offline_mode/single.c#L1121) | Called by dispatch\_single\_gameplay\_message. Calls wrap\_and\_append\_single\_outgoing\_message |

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
| `shift_temp` | `netwk` 0059F360 | 68 | [draft](../../libraries/access/ask_kana_kanji/ime_nm.c#L1270) | Moves a record out of the temporary page that is being replaced into the new page's free space |
| `set_synref` | `netwk` 0059C160 | 71 | [draft](../../libraries/access/ask_kana_kanji/synref.c#L21) | Collects the dictionary record's entries into the reference list, without repeats and at most 32, keeping the longest reading length in \*longest |
| `srch_pword` | `netwk` 005A0960 | 74 | [draft](../../libraries/access/ask_kana_kanji/ime_nm.c#L757) | Finds the word of the prefix table that the typed kana start with, searching the entries for the first kana from the last; \*hit gets the longest part that matched |
| `func_005A4990` | `netwk` 005A4990 | 109 | [draft](../../libraries/access/ask_kana_kanji/ime_word.c#L32) | Call 0x1E adds and 0x1F deletes the word in a: a[0] the mode, a[1] the reading in Shift-JIS, a[2] the word, a[3] the part of speech, a[-1] the call number |
| `func_0059BD30` | `netwk` 0059BD30 | 124 | [draft](../../libraries/access/ask_kana_kanji/synonym.c#L54) | Fills result with the synonyms of the first len bytes of key: 1 when there are some, 0 when there are none, 2 on a read error and -3 with no dictionary |
| `setu_end` | `netwk` 0059B9C0 | 131 | [draft](../../libraries/access/ask_kana_kanji/imef.c#L635) | MH1's setu\_end: a character code (a0) is tested against lists of codes, with the kind byte flag deciding the answer |
| `inflate_trees_dynamic` | `netwk` 005C4090 | 133 | [draft](../../libraries/open_source/zlib/inflate.c#L761) | inflate\_trees\_dynamic: the literal/length and distance trees of a dynamic block |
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
