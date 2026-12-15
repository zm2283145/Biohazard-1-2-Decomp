# File 2: functions that are left

1,790 functions, shortest first in each subject. [How to take one](../DECOMPILING.md). [Both games' subjects](../UNFINISHED.md).

**Goes in** is the file that has the function before it in the game. A *draft* is C that does not give the
game's bytes yet.
*The other game's C* is finished there, but differs here.

## Game: camera

The camera: the room's fixed cameras, rails and paths, which one is in use, and the cut-scene camera.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `RoomCam_Choose` | `game` 00594F00 | 231 | [draft](../../src/game/camera/room_cameras.c#L621) | Once a frame: picks the camera (the one held by unk6, else the highest-priority one whose zone our player is in, keeping the current one among equals); a new camera waits up to 8 frames when it ranks ... |

## Game: combat

Hit shapes and damage.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `clamp_admitted_actor_z_behind_registered` | `game` 006CE480 | 76 | [draft](../../src/game/combat/hit_shapes/hit_shapes.c#L639) | Keeps players behind wall w: offline every player in the current room, online only ours |
| `tick_registered_actor_collision_shapes_and_auxiliary_boundary_candidate` | `game` 006CBE40 | 89 | [the other game's C](../../src/game/combat/hit_shapes/hit_shapes_2.c#L40) | The hit shapes' work for a frame: gives every held character with a shadow def of some size its hit shape and shadow, pushes the ones that overlap apart, keeps the players behind the registered wall ... |
| `func_006CE5B0` | `game` 006CE5B0 | 175 | [hit_shapes.c](../../src/game/combat/hit_shapes/hit_shapes.c) | Calls count\_frames\_in\_same\_cell, Thing\_GetPlayerDistance, decrement\_actor\_c2e\_timer |
| `func_006BE9F0` | `game` 006CE870 | 200 | [hit_shapes.c](../../src/game/combat/hit_shapes/hit_shapes.c) | Called by func\_006CE5B0, func\_006D9E50. Calls apply\_three\_signed\_angles\_to\_selected\_model\_node\_matrix40 |
| `apply_actor_pair_horizontal_separation` | `game` 006CC460 | 245 | [the other game's C](../../src/game/combat/hit_shapes/hit_shapes.c#L444) | Pushes hit entries ki and kj apart by push: the lighter one (0x199) all the way, else the one that moved, else both half; online, each pair only so often (0x1E1) |
| `resolve_directed_angular_volume_contact_point_candidate` | `game` 006CDD10 | 274 | [hit_shapes_4.c](../../src/game/combat/hit_shapes/hit_shapes_4.c) | Its name says: resolve directed angular volume contact point |
| `select_deepest_admitted_actor_overlap_resolve_shape_pair_and_apply_candidate` | `game` 006CBFB0 | 297 | [draft](../../src/game/combat/hit_shapes/hit_shapes.c#L510) | Hit entry i (o, shape w) against the others of the kinds in mask: the one overlapping most (ahead of o, for kind 1) is pushed off; 1 when there was one |
| `func_006BD1F0` | `game` 006CD060 | 692 | [draft](../../src/game/combat/hit_shapes/hit_shapes.c#L191) | Capsule a against capsule b (radii summed): 1 when they overlap, with how to push a off (out of b) in push |

## Game: effects

Smoke, sparks, blood and other effects.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `sample_piece_type_eleven_channels_as_one_minus_value_over_sixteen` | `game` 00564560 | 71 | [effects.c](../../src/game/effects/effects.c) | Its name says: sample piece type eleven channels as one minus value over sixteen |
| `sample_and_scale_piece_type_eleven_channels_by_supplied_float` | `game` 00564680 | 74 | [effects.c](../../src/game/effects/effects.c) | As in the other game: Samples each type-11 channel of a piece and stores one minus its value over 16, times scale |
| `func_006E7AA0` | `game` 006E7AA0 | 74 | [effects_10_f2.c](../../src/game/effects/effects_10_f2.c) | Calls Job\_Clear |
| `sample_child_transform_into_matrix_work_candidate` | `game` 006272B0 | 96 | [pool_4_f2.c](../../src/game/effects/pool/pool_4_f2.c) | As in the other game: Samples one child part's scale, translation and angles from the effect's scene track and places them in the part's transform; returns 1, or 0 when there is no part or no track id |
| `select_actor_weapon_wmd_channel_set_and_reset_curve_completion_candidate` | `game` 0068FF20 | 103 | [effects_12_f2.c](../../src/game/effects/effects_12_f2.c) | Its name says: select actor weapon wmd channel set and reset curve completion |
| `func_0068FD80` | `game` 0068FD80 | 104 | [effects_12_f2.c](../../src/game/effects/effects_12_f2.c) | Nothing known yet |
| `func_00628C60` | `game` 00628C60 | 107 | [effects_8_f2.c](../../src/game/effects/effects_8_f2.c) | Calls build\_render\_work\_matrix\_from\_short\_angles\_and\_position\_candidate, func\_00620530 |
| `func_00628840` | `game` 00628840 | 110 | [effects_16_f2.c](../../src/game/effects/effects_16_f2.c) | Calls sample\_child\_transform\_with\_flags\_and\_actor\_offsets\_candidate, release\_render\_work\_child\_matrix\_records\_candidate, add\_delta\_clamped\_to\_channels |
| `func_00563720` | `game` 00563720 | 113 | [effects_f2.c](../../src/game/effects/effects_f2.c) | Nothing known yet |
| `spawn_actor_surface_height_effects_by_mode_candidate` | `game` 005BDA10 | 121 | [effects_5.c](../../src/game/effects/effects_5.c) | Its name says: spawn actor surface height effects by mode |
| `func_00563A60` | `game` 00563A60 | 122 | [effects_10_f2.c](../../src/game/effects/effects_10_f2.c) | Calls create\_render\_work\_for\_resolved\_resource\_candidate, select\_render\_work\_resource\_variant\_candidate, func\_00620530 |
| `func_006E78B0` | `game` 006E78B0 | 123 | [effects_10_f2.c](../../src/game/effects/effects_10_f2.c) | Calls Zone\_Contains, EvFlag\_Clear |
| `func_006E63C0` | `game` 006E63C0 | 128 | [effects_12_f2.c](../../src/game/effects/effects_12_f2.c) | Calls initialize\_confirmation\_selection\_and\_register\_draw\_callback\_candidate, display\_indexed\_task\_message\_and\_two\_confirmation\_strings\_candidate, ... |
| `func_0055F220` | `game` 005630F0 | 130 | [landing_effects_f2.c](../../src/game/effects/landing_effects_f2.c) | Calls Thing\_RotateVector, spawn\_surface\_effect89 |
| `func_00623A10` | `game` 00629700 | 130 | [effects.c](../../src/game/effects/effects.c) | Calls release\_render\_work\_child\_matrix\_records\_candidate, sample\_child\_transform\_into\_matrix\_work\_candidate, func\_00620530 |
| `func_006E72F0` | `game` 006E72F0 | 136 | [effects_10_f2.c](../../src/game/effects/effects_10_f2.c) | Calls publish\_actor\_pending\_interaction\_code\_candidate, initialize\_confirmation\_selection\_and\_register\_draw\_callback\_candidate, display\_indexed\_task\_message\_and\_two\_confirmation\_strings\_candidate |
| `func_006E75A0` | `game` 006E75A0 | 195 | [effects_10_f2.c](../../src/game/effects/effects_10_f2.c) | Calls Job\_Clear |
| `sample_child_transform_with_flags_and_actor_offsets_candidate` | `game` 00627430 | 200 | [pool_4_f2.c](../../src/game/effects/pool/pool_4_f2.c) | Its name says: sample child transform with flags and actor offsets |
| `sample_parent_bound_effect_then_hold_fade_and_emit_type1e_parent_particles` | `game` 00628200 | 213 | [effects_16_f2.c](../../src/game/effects/effects_16_f2.c) | Its name says: sample parent bound effect then hold fade and emit type1e parent particles |
| `sample_scene_track_group_into_piece_scale_translation_and_angle_channels` | `game` 005641B0 | 223 | [draft](../../src/game/effects/effects_6_f2.c#L40) | Samples every channel of one part's tracks at the effect's frame into out: position and scale (the key's value over 16) and the three angles as 16-bit turns |
| `func_006900C0` | `game` 006900C0 | 279 | [effects_12_f2.c](../../src/game/effects/effects_12_f2.c) | Calls evaluate\_float\_time\_pairs\_linear\_and\_mark\_end\_candidate, func\_00567520 |
| `func_006E65C0` | `game` 006E65C0 | 280 | [effects_12_f2.c](../../src/game/effects/effects_12_f2.c) | Calls publish\_actor\_pending\_interaction\_code\_candidate, publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, initialize\_confirmation\_selection\_and\_register\_draw\_callback\_candidate |
| `func_005B99B0` | `game` 005BDFF0 | 298 | [draft](../../src/game/effects/effects.c#L191) | The splashes a character makes: for each of its bones in D\_006D8220 (e's unk4 picks the set in D\_0023A940), one where the bone is in the water's band and one where it crosses its surface (or moves ... |

## Game: enemies

One folder or file per enemy, and what they share.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `f2_func_00668200` | `game` 00668200 | 16 | [g_mutant.c](../../src/game/enemies/g_mutant/g_mutant.c) | Calls select\_actor\_state\_one\_pattern\_with\_health\_weighted\_rejection, func\_00658520 |
| `f2_func_00687AD0` | `game` 00687AD0 | 16 | [action_checks.c](../../src/game/enemies/zombie/action_checks.c) | Called by func\_00675DF0, func\_00675F30, func\_00676230. Calls select\_actor\_height\_and\_related\_flag\_action\_transition\_candidate, func\_00687720 |
| `func_005E9A70` | `game` 005E9A70 | 19 | [draft](../../src/game/enemies/zombie/zombie_f2.c#L770) | Whether it is in action 3, step 0, after a hit of any kind but 0 (byte 0x140) |
| `func_006CAF10` | `game` 006CAF10 | 23 | [severed_arms_3.c](../../src/game/enemies/severed_arms/severed_arms_3.c) | Calls func\_00604750 |
| `draw_signed_byte_row_value_divide_clock` | `game` 006112B0 | 29 | [draft](../../src/game/enemies/targeting/targeting_2.c#L39) | One of the eight waits in row of D\_006F7700 at random, in game frames (at least 1) |
| `Thing_IsInView` | `game` 00613CF0 | 34 | [the other game's C](../../src/game/enemies/targeting/targeting.c#L172) | Whether the point to is inside t's view, range wide (0x10000: all round) |
| `func_00613B60` | `game` 00613B60 | 35 | [draft](../../src/game/enemies/targeting/targeting_f2.c#L211) | Lowers how well t knows a player, NPC or enemy, by a step that shrinks as kind's divisor grows; it goes back to 0 when it leaves 0 to 0x1FFF. |
| `func_00656CA0` | `game` 00668170 | 36 | [the other game's C](../../src/game/enemies/g_mutant/g_mutant.c#L243) | Starts motion 7, then picks the actor's next state when the animation ends |
| `func_00679370` | `game` 00686C00 | 37 | [the other game's C](../../src/game/enemies/zombie/zombie_3.c#L428) | func\_00678E60 without blending |
| `func_00613D80` | `game` 00613D80 | 41 | [draft](../../src/game/enemies/targeting/targeting_f2.c#L233) | Where the direction from `from` to `to` lies in a's view, range wide: 0xFFFF for an all-round view (0x10000), 0x8002 or 0x8001 in view on one side of its heading or the other, 2 or 1 out of view on ... |
| `f2_func_0067C1A0` | `game` 0067C1A0 | 48 | [zombie_11_f2.c](../../src/game/enemies/zombie/zombie_11_f2.c) | Calls func\_00678E60 |
| `func_006B17E0` | `game` 006B17E0 | 49 | [giant_spider_f2.c](../../src/game/enemies/giant_spider/giant_spider_f2.c) | Nothing known yet |
| `func_0069F6D0` | `game` 0069F6D0 | 50 | [caterpillar_6_f2.c](../../src/game/enemies/caterpillar/caterpillar_6_f2.c) | Called by func\_006985B0. Calls func\_005B2BF0 |
| `func_00684070` | `game` 00684070 | 53 | [zombie_14_f2.c](../../src/game/enemies/zombie/zombie_14_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, classify\_interaction\_status\_from\_room\_masks\_and\_scene\_slot\_state\_candidate, func\_00678E60 |
| `choose_home_circle_state` | `game` 00684E60 | 53 | [zombie_20_f2.c](../../src/game/enemies/zombie/zombie_20_f2.c) | Its name says: choose home circle state |
| `func_00657EE0` | `game` 006692E0 | 56 | [g_mutant_f2.c](../../src/game/enemies/g_mutant/g_mutant_f2.c) | Called by func\_00658420. Calls Thing\_PickTarget, gate\_related\_actor\_admission\_by\_room\_owner\_authority\_candidate, tick\_actor\_animation\_tracks\_candidate |
| `func_00675A60` | `game` 00675A60 | 59 | [zombie.c](../../src/game/enemies/zombie/zombie.c) | Calls save\_actor\_prior\_state\_then\_route\_initial\_authority\_bank\_candidate, refresh\_heading\_selected\_route\_goal\_on\_initialize\_or\_arrival\_candidate, ... |
| `func_005817F0` | `game` 005817F0 | 60 | [gamma_hunter_7_f2.c](../../src/game/enemies/gamma_hunter/gamma_hunter_7_f2.c) | Calls select\_actor\_family\_motion\_descriptor\_with\_transition\_specific\_blend\_candidate, activate\_actor\_animation\_track\_banks, set\_actor\_family\_primary\_substate\_and\_reinitialize\_phase\_timer |
| `init_joint_oscillators` | `game` 006A3400 | 63 | [queen_leech_f2.c](../../src/game/enemies/queen_leech/queen_leech_f2.c) | Its name says: init joint oscillators |
| `func_006EFE00` | `game` 006EFE00 | 63 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by func\_006E8B00, func\_006E8E90, func\_006E92D0 |
| `func_00581BA0` | `game` 00581BA0 | 65 | [gamma_hunter_7_f2.c](../../src/game/enemies/gamma_hunter/gamma_hunter_7_f2.c) | Calls select\_actor\_family\_motion\_descriptor\_with\_transition\_specific\_blend\_candidate, activate\_actor\_animation\_track\_banks, set\_actor\_family\_primary\_substate\_and\_reinitialize\_phase\_timer |
| `func_006CB2D0` | `game` 006CB2D0 | 65 | [severed_arms.c](../../src/game/enemies/severed_arms/severed_arms.c) | Calls tick\_actor\_animation\_tracks\_candidate, func\_0057E600, func\_006BBB60 |
| `func_00580B60` | `game` 00580B60 | 68 | [gamma_hunter.c](../../src/game/enemies/gamma_hunter/gamma_hunter.c) | Calls select\_actor\_family\_motion\_descriptor\_with\_transition\_specific\_blend\_candidate, tick\_actor\_animation\_tracks\_candidate, ... |
| `func_0069DD90` | `game` 0069DD90 | 68 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Calls dispatch\_contact\_effect\_for\_stored\_reference\_and\_clear\_target\_class\_word\_candidate, or\_primary\_animation\_track\_flags\_82, ... |
| `select_actor_state_one_pattern_with_health_weighted_rejection` | `game` 0066AD20 | 71 | [draft](../../src/game/enemies/g_mutant/g_mutant_2.c#L55) | Starts action 1 at the next step of its pattern, with a random wait and the next route point in the direction it faces |
| `f2_func_0069DEA0` | `game` 0069DEA0 | 71 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, func\_0069F480 |
| `func_00580360` | `game` 00580360 | 73 | [gamma_hunter.c](../../src/game/enemies/gamma_hunter/gamma_hunter.c) | Calls select\_actor\_family\_motion\_descriptor\_with\_transition\_specific\_blend\_candidate, attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet, tick\_actor\_animation\_tracks\_candidate |
| `func_00580710` | `game` 00580710 | 73 | [gamma_hunter.c](../../src/game/enemies/gamma_hunter/gamma_hunter.c) | Calls select\_actor\_family\_motion\_descriptor\_with\_transition\_specific\_blend\_candidate, attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet, tick\_actor\_animation\_tracks\_candidate |
| `func_00686E80` | `game` 00686E80 | 73 | [zombie_11_f2.c](../../src/game/enemies/zombie/zombie_11_f2.c) | Called by func\_00685F50. Calls func\_00686D10, func\_00679510 |
| `f2_func_005E6050` | `game` 005E6050 | 74 | [draft](../../src/game/enemies/zombie/zombie_f2.c#L364) | Action 2, step 1: attacks in motion 5, turning to its target between frames 6 and 16; then starts action 1, step 7 |
| `func_005E6320` | `game` 005E6320 | 74 | [draft](../../src/game/enemies/zombie/zombie_f2.c#L401) | Action 2, step 4: attacks in motion 8, turning to its target between frames 6 and 16; then starts action 1, step 2 |
| `func_00684220` | `game` 00684220 | 76 | [zombie_13_f2.c](../../src/game/enemies/zombie/zombie_13_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, save\_previous\_actor\_state\_enter\_requested\_state\_and\_initialize\_parameters\_candidate\_00678180 |
| `sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate` | `game` 00611330 | 77 | [draft](../../src/game/enemies/targeting/targeting_3.c#L67) | One of kind's eight waits at random, by the difficulty (D\_006F7740, in seconds), scaled by the percentage the weapon that hit t has in D\_006F79E0, in game frames (at least 1) |
| `func_00688440` | `game` 00688440 | 77 | [zombie_18_f2.c](../../src/game/enemies/zombie/zombie_18_f2.c) | Called by func\_00674C50, func\_006829C0. Calls func\_00688580 |
| `func_006EC930` | `game` 006EC930 | 77 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by func\_006E84A0. Calls decode\_three\_signed18bit\_xyz\_fields\_to\_integer\_words\_candidate, read\_low\_order\_integer\_bits, start\_actor\_follow |
| `func_006EE0E0` | `game` 006EE0E0 | 77 | [common_update_10_f2.c](../../src/game/enemies/common_update/common_update_10_f2.c) | Called by func\_006E84A0. Calls dispatch\_actor\_snapshot\_terminal, dispatch\_actor\_snapshot\_pose\_policy, func\_006EFE00 |
| `func_006AA0B0` | `game` 006AA0B0 | 78 | [contact.c](../../src/game/enemies/giant_bee/contact.c) | Calls Thing\_PickTarget, save\_actor\_6c\_state\_and\_initialize\_requested\_action\_candidate, select\_interaction\_response\_code\_from\_actor\_policy\_and\_contact\_candidate |
| `func_006EB9E0` | `game` 006EB9E0 | 79 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by construct\_actor\_state\_message\_by\_opcode\_and\_update\_snapshot\_candidate. Calls encode\_float\_xyz, append\_low\_order\_integer\_bits |
| `func_006EF3F0` | `game` 006EF3F0 | 80 | [common_update_10_f2.c](../../src/game/enemies/common_update/common_update_10_f2.c) | Called by func\_006E84A0. Calls dispatch\_actor\_snapshot\_terminal, dispatch\_actor\_snapshot\_pose\_policy, func\_006EFE00 |
| `f2_func_005813A0` | `game` 005813A0 | 82 | [gamma_hunter.c](../../src/game/enemies/gamma_hunter/gamma_hunter.c) | Calls select\_actor\_family\_motion\_descriptor\_with\_transition\_specific\_blend\_candidate, activate\_actor\_animation\_track\_banks, set\_actor\_family\_primary\_substate\_and\_reinitialize\_phase\_timer |
| `resolve_next_route_edge_pose` | `game` 00615790 | 82 | [common_update_8_f2.c](../../src/game/enemies/common_update/common_update_8_f2.c) | As in the other game: When the enemy's route of rooms leads out of the room it is in, gives the door it takes, and the frame and place to go through it from, and returns 1; 0 otherwise |
| `func_006EB720` | `game` 006EB720 | 82 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by construct\_actor\_state\_message\_by\_opcode\_and\_update\_snapshot\_candidate. Calls encode\_float\_xyz, append\_low\_order\_integer\_bits |
| `func_006EC7E0` | `game` 006EC7E0 | 82 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by construct\_actor\_state\_message\_by\_opcode\_and\_update\_snapshot\_candidate, func\_006EC020. Calls encode\_float\_xyz, append\_low\_order\_integer\_bits, clear\_work\_byte45\_bit20\_candidate |
| `func_006ECBE0` | `game` 006ECBE0 | 82 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by func\_006E84A0. Calls decode\_three\_signed18bit\_xyz\_fields\_to\_integer\_words\_candidate, read\_low\_order\_integer\_bits, start\_actor\_follow |
| `clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate` | `game` 005DE700 | 84 | [the other game's C](../../src/game/enemies/dog/dog.c#L467) | Sets the timers a step starts with, then picks its variant |
| `func_00613E30` | `game` 00613E30 | 85 | [targeting_f2.c](../../src/game/enemies/targeting/targeting_f2.c) | Called by func\_006564A0, f2\_func\_00669530, func\_006994C0. Calls Thing\_IsInView, derive\_positive\_counter, func\_00611600 |
| `func_0068DF90` | `game` 006A28D0 | 85 | [the other game's C](../../src/game/enemies/queen_leech/queen_leech_2.c#L47) | Sets the queen leech up: player unkC26 becomes its target (set to 0 when the closest player is player 0 or there is none, left as it was for players 1 to 3), func\_0068E200 runs, and it takes its ... |
| `func_006EA510` | `game` 006EA510 | 85 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by func\_006E84A0. Calls decode\_three\_signed18bit\_xyz\_fields\_to\_integer\_words\_candidate, read\_low\_order\_integer\_bits, func\_006EFE00 |
| `func_006EBB20` | `game` 006EBB20 | 85 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by func\_006E84A0. Calls decode\_three\_signed18bit\_xyz\_fields\_to\_integer\_words\_candidate, read\_low\_order\_integer\_bits, func\_006EFE00 |
| `func_006EE5A0` | `game` 006EE5A0 | 85 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by construct\_actor\_state\_message\_by\_opcode\_and\_update\_snapshot\_candidate. Calls func\_006F04C0 |
| `restore_motion_after_surface_transition` | `game` 005FEFF0 | 86 | [licker_3_f2.c](../../src/game/enemies/licker/licker_3_f2.c) | As in the other game: Goes back to the motion of a step (the argument) after a change to another surface |
| `func_005BC090` | `game` 005BC090 | 88 | [tentacle_tip.c](../../src/game/enemies/tentacle_tip/tentacle_tip.c) | Calls read\_category\_resource\_float\_at\_bba\_index, lookup\_record\_relocation\_descriptor\_by\_two\_keys\_and\_slot\_candidate, conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate |
| `func_006EB870` | `game` 006EB870 | 89 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by func\_006E84A0. Calls decode\_three\_signed18bit\_xyz\_fields\_to\_integer\_words\_candidate, read\_low\_order\_integer\_bits, func\_006EFE00 |
| `func_006ECA70` | `game` 006ECA70 | 89 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by construct\_actor\_state\_message\_by\_opcode\_and\_update\_snapshot\_candidate, func\_006EC250. Calls encode\_float\_xyz, append\_low\_order\_integer\_bits, clear\_work\_byte45\_bit20\_candidate |
| `reflect_entity_yaw_across_horizontal_axis_derived_from_vector_candidate` | `game` 0057C980 | 90 | [enemies_f2.c](../../src/game/enemies/enemies_f2.c) | Its name says: reflect entity yaw across horizontal axis derived from vector |
| `f2_func_005E7280` | `game` 005E7280 | 91 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Calls lookup\_record\_relocation\_descriptor\_by\_two\_keys\_and\_slot\_candidate, func\_006050D0, func\_005E90D0 |
| `func_006ED1C0` | `game` 006ED1C0 | 91 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by func\_006E84A0. Calls decode\_three\_signed18bit\_xyz\_fields\_to\_integer\_words\_candidate, read\_low\_order\_integer\_bits, func\_006EFE00 |
| `func_00584E10` | `game` 00584E10 | 92 | [regis_licker_f2.c](../../src/game/enemies/regis_licker/regis_licker_f2.c) | Calls select\_related\_actor\_motion\_or\_tick\_when\_already\_selected\_candidate, tick\_actor\_animation\_tracks\_candidate, set\_related\_actor\_action\_and\_initialize\_transition\_candidate |
| `func_005E94F0` | `game` 005E94F0 | 92 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Called by glide\_actor\_to\_stored\_point, turn\_to\_target\_then\_play\_motion, bind\_target\_and\_play\_motion. Calls tick\_actor\_animation\_tracks\_candidate, func\_0057CD80, func\_0057CB50 |
| `f2_func_006693C0` | `game` 006693C0 | 92 | [g_mutant_f2.c](../../src/game/enemies/g_mutant/g_mutant_f2.c) | Calls Thing\_IsInView, func\_00658760 |
| `func_00679280` | `game` 00686A90 | 92 | [the other game's C](../../src/game/enemies/zombie/zombie_3.c#L401) | func\_00678E60 from frame start, with fewer special blends |
| `primary_one_state0_alternate_descriptor_on_animation_cycle_candidate` | `game` 0057EC00 | 95 | [gamma_hunter_6_f2.c](../../src/game/enemies/gamma_hunter/gamma_hunter_6_f2.c) | Its name says: primary one state0 alternate descriptor on animation cycle |
| `choose_related_actor_followup_from_counter_and_target_geometry_candidate` | `game` 005850C0 | 95 | [regis_licker_f2.c](../../src/game/enemies/regis_licker/regis_licker_f2.c) | Its name says: choose related actor followup from counter and target geometry |
| `func_0057D4E0` | `game` 0057D4E0 | 96 | [enemies_f2.c](../../src/game/enemies/enemies_f2.c) | Called by send\_type33\_record\_position\_event\_and\_refresh\_linked\_entity\_candidate, send\_type3a\_record\_state\_auxiliary\_position\_event\_candidate, f2\_func\_0057C0F0. Calls func\_0057D430 |
| `choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate` | `game` 005FC750 | 96 | [the other game's C](../../src/game/enemies/licker/licker_3.c#L27) | Picks the next action toward its target, unless scenario 2 wants it elsewhere (start\_room23\_mask\_action) |
| `func_0062E560` | `game` 0062E560 | 96 | [scissortail_4.c](../../src/game/enemies/scissortail/scissortail_4.c) | Called by reroll\_actor\_step, select\_actor\_target\_response\_then\_adjust\_approach\_turn\_and\_restore\_phase, func\_00629A80. Calls ... |
| `func_00685690` | `game` 00685690 | 96 | [zombie_4.c](../../src/game/enemies/zombie/zombie_4.c) | Calls Thing\_Notices, save\_previous\_actor\_state\_enter\_requested\_state\_and\_initialize\_parameters\_candidate\_00678180, publish\_actor\_category\_dependent\_c36\_event\_selector\_candidate |
| `func_006EEEC0` | `game` 006EEEC0 | 96 | [common_update_10_f2.c](../../src/game/enemies/common_update/common_update_10_f2.c) | Called by func\_006E84A0. Calls Nav\_GetNodePos, dispatch\_actor\_snapshot\_terminal, dispatch\_actor\_snapshot\_pose\_policy |
| `func_005FC9A0` | `game` 005FC9A0 | 97 | [licker_14_f2.c](../../src/game/enemies/licker/licker_14_f2.c) | Called by func\_005FCB30 |
| `func_006EE700` | `game` 006EE700 | 99 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by func\_006E84A0. Calls restore\_sparse\_target\_score\_rows\_from\_four\_compact\_rank\_words\_candidate, func\_006EFE00 |
| `func_005859F0` | `game` 005859F0 | 100 | [regis_licker_4.c](../../src/game/enemies/regis_licker/regis_licker_4.c) | Called by func\_00583B20. Calls Thing\_PickTarget, test\_and\_apply\_related\_actor\_interaction\_admission\_candidate, set\_related\_actor\_action\_and\_initialize\_transition\_candidate |
| `func_005E5A30` | `game` 005E5A30 | 100 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Calls flGetHierarchySI, Nav\_GetNodePos, activate\_actor\_animation\_track\_banks |
| `func_00611B60` | `game` 00611B60 | 100 | [targeting_6_f2.c](../../src/game/enemies/targeting/targeting_6_f2.c) | Called by func\_0055B390. Calls Char\_IsOutOfGame, test\_actor\_category\_two\_substate\_forty\_one\_candidate, Thing\_MeasurePlayerDistance |
| `f2_func_00581A00` | `game` 00581A00 | 101 | [gamma_hunter_7_f2.c](../../src/game/enemies/gamma_hunter/gamma_hunter_7_f2.c) | Calls select\_actor\_family\_motion\_descriptor\_with\_transition\_specific\_blend\_candidate, tick\_actor\_animation\_tracks\_candidate, activate\_actor\_animation\_track\_banks |
| `redirect_target_motion_when_surface_variant_changes_ahead_candidate` | `game` 00583880 | 101 | [gamma_hunter_4.c](../../src/game/enemies/gamma_hunter/gamma_hunter_4.c) | Its name says: redirect target motion when surface variant changes ahead |
| `func_005ED670` | `game` 005ED670 | 101 | [alpha_hunter_2_f2.c](../../src/game/enemies/alpha_hunter/alpha_hunter_2_f2.c) | Calls switch\_actor\_60f710\_motion\_with\_primary\_scaled\_blend\_or\_tick\_candidate\_005F0C30, request\_actor\_motion\_without\_blend\_or\_advance\_when\_already\_current\_candidate\_005F0D10, ... |
| `func_00612FE0` | `game` 00612FE0 | 101 | [targeting_3.c](../../src/game/enemies/targeting/targeting_3.c) | Called by func\_00604870. Calls Thing\_MeasureNpcDistance, Char\_IsOutOfGame, func\_00613B60 |
| `func_005F8A50` | `game` 005F8A50 | 102 | [licker_2.c](../../src/game/enemies/licker/licker_2.c) | Calls request\_actor\_61c3e0\_motion\_with\_transition\_blend\_or\_advance\_candidate\_005FEA40, activate\_actor\_animation\_track\_banks, refresh\_heading\_selected\_route\_goal\_on\_initialize\_or\_arrival\_candidate |
| `func_00683140` | `game` 00683140 | 104 | [draft](../../src/game/enemies/zombie/zombie_16_f2.c#L463) | Probes the point 25 units ahead of the actor: by the interaction status read from the room masks it either advances the action to motion 0x34 or checks the probe result, hands over to the category ... |
| `func_0055ECC0` | `game` 00562B90 | 106 | [rusted_rods_f2.c](../../src/game/enemies/rusted_rods/rusted_rods_f2.c) | Calls initialize\_unmarked\_bank\_tracks\_from\_slot\_selected\_six\_byte\_motion\_record\_candidate, activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate |
| `func_00581D90` | `game` 00581D90 | 106 | [gamma_hunter_f2.c](../../src/game/enemies/gamma_hunter/gamma_hunter_f2.c) | Calls select\_actor\_family\_motion\_descriptor\_with\_transition\_specific\_blend\_candidate, tick\_actor\_animation\_tracks\_candidate, activate\_actor\_animation\_track\_banks |
| `func_005E51D0` | `game` 005E51D0 | 106 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Calls activate\_actor\_animation\_track\_banks, refresh\_heading\_selected\_route\_goal\_on\_initialize\_or\_arrival\_candidate, turn\_actor\_toward\_world\_position\_with\_bounded\_step\_candidate |
| `func_0067B430` | `game` 0067B430 | 106 | [zombie_4.c](../../src/game/enemies/zombie/zombie_4.c) | Calls tick\_actor\_animation\_tracks\_candidate, save\_previous\_actor\_state\_enter\_requested\_state\_and\_initialize\_parameters\_candidate\_00678180, func\_0057E600 |
| `func_00688140` | `game` 00688140 | 106 | [zombie_11_f2.c](../../src/game/enemies/zombie/zombie_11_f2.c) | Called by func\_00674C50. Calls test\_actor\_room\_owner\_authority\_when\_session\_submode\_requires\_it\_candidate, refresh\_actor\_control\_and\_store\_explicit\_substate\_candidate, ... |
| `allocate_actor_model_node_and_initialize_descriptor_selected_resources_candidate` | `game` 00695B50 | 106 | [placement_6.c](../../src/game/enemies/placement/placement_6.c) | Its name says: allocate actor model node and initialize descriptor selected resources |
| `func_005DC920` | `game` 005DC920 | 107 | [dog_4.c](../../src/game/enemies/dog/dog_4.c) | Calls switch\_actor\_motion\_with\_state\_dependent\_blend\_or\_tick\_existing\_candidate, attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet, tick\_actor\_animation\_tracks\_candidate |
| `func_00613180` | `game` 00613180 | 107 | [targeting_3.c](../../src/game/enemies/targeting/targeting_3.c) | Called by func\_00604870. Calls Coll\_IsBlockedOnGrid0, Thing\_IsInView |
| `func_00582A40` | `game` 00582A40 | 108 | [gamma_hunter.c](../../src/game/enemies/gamma_hunter/gamma_hunter.c) | Called by func\_0057E750 |
| `func_005DC3B0` | `game` 005DC3B0 | 109 | [dog_4.c](../../src/game/enemies/dog/dog_4.c) | Calls switch\_actor\_motion\_with\_state\_dependent\_blend\_or\_tick\_existing\_candidate, tick\_actor\_animation\_tracks\_candidate, S16\_ClampAbs |
| `choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate` | `game` 005DE340 | 109 | [dog_8_f2.c](../../src/game/enemies/dog/dog_8_f2.c) | Its name says: choose actor 6055e0 next action with policy cached target and turn interposition |
| `primary_three_state2_route_finished_response_by_health_and_variants_candidate` | `game` 00580D50 | 110 | [gamma_hunter.c](../../src/game/enemies/gamma_hunter/gamma_hunter.c) | Its name says: primary three state2 route finished response by health and variants |
| `func_005DB170` | `game` 005DB170 | 110 | [dog_9_f2.c](../../src/game/enemies/dog/dog_9_f2.c) | Calls switch\_actor\_motion\_with\_state\_dependent\_blend\_or\_tick\_existing\_candidate, activate\_actor\_animation\_track\_banks, refresh\_heading\_selected\_route\_goal\_on\_initialize\_or\_arrival\_candidate |
| `func_0066B020` | `game` 0066B020 | 111 | [g_mutant_4_f2.c](../../src/game/enemies/g_mutant/g_mutant_4_f2.c) | Called by func\_00666FE0. Calls f2\_func\_00552030, func\_00658760 |
| `func_0055EF70` | `game` 00562E40 | 112 | [rusted_rods_f2.c](../../src/game/enemies/rusted_rods/rusted_rods_f2.c) | Calls initialize\_unmarked\_bank\_tracks\_from\_slot\_selected\_six\_byte\_motion\_record\_candidate, tick\_actor\_animation\_tracks\_candidate, crossing\_gated\_collision\_flag\_and\_descriptor\_update\_candidate |
| `func_00581630` | `game` 00581630 | 112 | [gamma_hunter_7_f2.c](../../src/game/enemies/gamma_hunter/gamma_hunter_7_f2.c) | Calls select\_actor\_family\_motion\_descriptor\_with\_transition\_specific\_blend\_candidate, tick\_actor\_animation\_tracks\_candidate, activate\_actor\_animation\_track\_banks |
| `func_00682BC0` | `game` 00682BC0 | 113 | [zombie_11_f2.c](../../src/game/enemies/zombie/zombie_11_f2.c) | Calls Thing\_RotateVector, classify\_interaction\_status\_from\_room\_masks\_and\_scene\_slot\_state\_candidate, save\_previous\_actor\_state\_enter\_requested\_state\_and\_initialize\_parameters\_candidate\_00678180 |
| `func_00605BB0` | `game` 006144B0 | 114 | [common_update_3.c](../../src/game/enemies/common_update/common_update_3.c) | Called by bind\_target\_and\_play\_motion, route\_actor\_target\_gate\_to\_controlled\_reset\_or\_category\_idle\_candidate, func\_005E6790. Calls ... |
| `func_0062B160` | `game` 0062B160 | 114 | [scissortail.c](../../src/game/enemies/scissortail/scissortail.c) | Calls conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate, select\_category\_motion\_with\_previous\_state\_blend\_and\_special\_initial\_frame\_policy, tick\_actor\_animation\_tracks\_candidate |
| `func_005FB5D0` | `game` 005FB5D0 | 115 | [licker_14_f2.c](../../src/game/enemies/licker/licker_14_f2.c) | Calls request\_actor\_61c3e0\_motion\_with\_transition\_blend\_or\_advance\_candidate\_005FEA40, tick\_actor\_animation\_tracks\_candidate, ... |
| `func_005FBA20` | `game` 005FBA20 | 115 | [licker_14_f2.c](../../src/game/enemies/licker/licker_14_f2.c) | Calls request\_actor\_61c3e0\_motion\_with\_transition\_blend\_or\_advance\_candidate\_005FEA40, tick\_actor\_animation\_tracks\_candidate, ... |
| `func_00578FA0` | `game` 0057D9A0 | 116 | [draft](../../src/game/enemies/common/common_2.c#L177) | Makes a splash or another floor effect under part of the enemy's model, by kind, when the motion passes frame |
| `func_005DBB40` | `game` 005DBB40 | 116 | [dog_9_f2.c](../../src/game/enemies/dog/dog_9_f2.c) | Calls switch\_actor\_motion\_with\_state\_dependent\_blend\_or\_tick\_existing\_candidate, tick\_actor\_animation\_tracks\_candidate, save\_previous\_primary\_secondary\_and\_reset\_actor\_state\_then\_seed\_timers\_candidate |
| `accumulate_root_translation` | `game` 005DEAF0 | 116 | [dog_f2.c](../../src/game/enemies/dog/dog_f2.c) | As in the other game: Moves the dog by its motion's movement this frame, turned and scaled as the dog is |
| `func_005FC400` | `game` 005FC400 | 116 | [licker_15_f2.c](../../src/game/enemies/licker/licker_15_f2.c) | Called by select\_actor\_61c3e0\_descriptor\_action\_with\_narrow\_bearing\_alignment\_candidate, choose\_actor\_61c3e0\_descriptor\_action\_with\_near\_bearing\_interposition\_candidate. Calls ... |
| `func_005E8EF0` | `game` 005E8EF0 | 118 | [zombie_11_f2.c](../../src/game/enemies/zombie/zombie_11_f2.c) | Called by bind\_target\_and\_play\_motion, func\_005E5380, func\_005E5A30. Calls test\_actor\_room\_owner\_authority\_when\_session\_submode\_requires\_it\_candidate, ... |
| `tick_actor_61c3e0_primary_three_source_relative_horizontal_recoil_and_fall_candidate` | `game` 005FB1D0 | 118 | [licker_11.c](../../src/game/enemies/licker/licker_11.c) | Its name says: tick actor 61c3e0 primary three source relative horizontal recoil and fall |
| `func_00582F70` | `game` 00582F70 | 119 | [gamma_hunter_4.c](../../src/game/enemies/gamma_hunter/gamma_hunter_4.c) | Called by func\_0057E750. Calls Coll\_GetFloorHeight |
| `func_006ECD30` | `game` 006ECD30 | 119 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by construct\_actor\_state\_message\_by\_opcode\_and\_update\_snapshot\_candidate, func\_006EC4A0. Calls encode\_float\_xyz, append\_low\_order\_integer\_bits, clear\_work\_byte45\_bit20\_candidate |
| `func_005ECEB0` | `game` 005ECEB0 | 120 | [alpha_hunter_f2.c](../../src/game/enemies/alpha_hunter/alpha_hunter_f2.c) | Calls switch\_actor\_60f710\_motion\_with\_primary\_scaled\_blend\_or\_tick\_candidate\_005F0C30, tick\_actor\_animation\_tracks\_candidate, save\_actor\_60f710\_state\_transition\_and\_select\_event\_code\_candidate |
| `func_00612E00` | `game` 00612E00 | 120 | [targeting_3.c](../../src/game/enemies/targeting/targeting_3.c) | Called by func\_00604870. Calls Char\_IsOutOfGame, Thing\_MeasurePlayerDistance, func\_00613B60 |
| `func_0069C690` | `game` 0069C690 | 120 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, func\_0069ED00, func\_0069E7B0 |
| `func_006EC070` | `game` 006EC070 | 120 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by func\_006E84A0. Calls decode\_three\_signed18bit\_xyz\_fields\_to\_integer\_words\_candidate, read\_low\_order\_integer\_bits, dispatch\_actor\_snapshot\_terminal |
| `func_0062E370` | `game` 0062E370 | 121 | [scissortail_4.c](../../src/game/enemies/scissortail/scissortail_4.c) | Called by func\_0062E560 |
| `func_00697200` | `game` 00697200 | 122 | [placement_f2.c](../../src/game/enemies/placement/placement_f2.c) | Called by func\_00696610 |
| `func_006897A0` | `game` 006973F0 | 122 | [draft](../../src/game/enemies/placement/placement.c#L477) | Once a frame: the enemy sets' timers (a tick every 5 seconds of play), then each thing's update |
| `related_actor_six_phase_motion_eight_nine_a_sequence_candidate` | `game` 00584A40 | 123 | [regis_licker.c](../../src/game/enemies/regis_licker/regis_licker.c) | Its name says: related actor six phase motion eight nine a sequence |
| `func_005E6450` | `game` 005E6450 | 123 | [zombie_11_f2.c](../../src/game/enemies/zombie/zombie_11_f2.c) | Calls turn\_actor\_yaw\_by\_signed\_error\_with\_bounded\_step\_candidate, tick\_actor\_animation\_tracks\_candidate, move\_actor\_by\_rotated\_offset |
| `func_005E7090` | `game` 005E7090 | 123 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Calls activate\_actor\_animation\_track\_banks, move\_actor\_by\_rotated\_offset, tick\_actor\_animation\_tracks\_candidate |
| `func_005DB3C0` | `game` 005DB3C0 | 124 | [dog.c](../../src/game/enemies/dog/dog.c) | Calls switch\_actor\_motion\_with\_state\_dependent\_blend\_or\_tick\_existing\_candidate, activate\_actor\_animation\_track\_banks, maintain\_target\_chase\_goal\_with\_periodic\_proxy\_and\_ray\_admission\_candidate |
| `func_006852F0` | `game` 006852F0 | 124 | [zombie_3.c](../../src/game/enemies/zombie/zombie_3.c) | Calls save\_previous\_actor\_state\_enter\_requested\_state\_and\_initialize\_parameters\_candidate\_00678180, query\_actor\_rotated\_probe\_and\_dynamic\_two\_bit\_state\_candidate, ... |
| `func_00663560` | `game` 00674640 | 125 | [crowd.c](../../src/game/enemies/crowd/crowd.c) | Called by apply\_model\_style\_override\_and\_advance\_interaction\_records\_candidate |
| `func_0069C390` | `game` 0069C390 | 125 | [caterpillar_5_f2.c](../../src/game/enemies/caterpillar/caterpillar_5_f2.c) | Called by func\_0069B530 |
| `func_005FCB30` | `game` 005FCB30 | 126 | [licker_14_f2.c](../../src/game/enemies/licker/licker_14_f2.c) | Called by select\_actor\_61c3e0\_primary\_one\_idle\_variant\_and\_reseed\_candidate, select\_actor\_61c3e0\_descriptor\_action\_with\_narrow\_bearing\_alignment\_candidate, ... |
| `func_005FA5B0` | `game` 005FA5B0 | 127 | [licker_10.c](../../src/game/enemies/licker/licker_10.c) | Calls request\_actor\_61c3e0\_motion\_with\_transition\_blend\_or\_advance\_candidate\_005FEA40, activate\_actor\_animation\_track\_banks, attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet |
| `find_nearest_route_point_index_for_neighbor_filters_candidate` | `game` 005CE490 | 128 | [zombie.c](../../src/game/enemies/zombie/zombie.c) | Its name says: find nearest route point index for neighbor filters |
| `func_005ECFA0` | `game` 005F9E10 | 128 | [licker_9.c](../../src/game/enemies/licker/licker_9.c) | Calls probe\_four\_cardinal\_surfaces\_and\_return\_selected\_yaw\_difference\_candidate, request\_actor\_61c3e0\_motion\_with\_transition\_blend\_or\_advance\_candidate\_005FEA40, activate\_actor\_animation\_track\_banks |
| `func_006EC2A0` | `game` 006EC2A0 | 128 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by func\_006E84A0. Calls decode\_three\_signed18bit\_xyz\_fields\_to\_integer\_words\_candidate, read\_low\_order\_integer\_bits, dispatch\_actor\_snapshot\_terminal |
| `func_0057ED80` | `game` 0057ED80 | 129 | [gamma_hunter_6_f2.c](../../src/game/enemies/gamma_hunter/gamma_hunter_6_f2.c) | Calls select\_actor\_family\_motion\_descriptor\_with\_transition\_specific\_blend\_candidate, activate\_actor\_animation\_track\_banks, refresh\_heading\_selected\_route\_goal\_on\_initialize\_or\_arrival\_candidate |
| `func_00677980` | `game` 00677980 | 129 | [zombie_4.c](../../src/game/enemies/zombie/zombie_4.c) | Calls tick\_actor\_animation\_tracks\_candidate, maintain\_target\_chase\_goal\_with\_periodic\_proxy\_and\_ray\_admission\_candidate, turn\_actor\_toward\_world\_position\_with\_bounded\_step\_candidate |
| `func_00663350` | `game` 00674430 | 130 | [crowd.c](../../src/game/enemies/crowd/crowd.c) | Calls publish\_base\_lighting\_block |
| `func_005EAD30` | `game` 005EAD30 | 131 | [alpha_hunter_f2.c](../../src/game/enemies/alpha_hunter/alpha_hunter_f2.c) | Calls maintain\_target\_chase\_goal\_with\_periodic\_proxy\_and\_ray\_admission\_candidate, switch\_actor\_60f710\_motion\_with\_primary\_scaled\_blend\_or\_tick\_candidate\_005F0C30, activate\_actor\_animation\_track\_banks |
| `func_0062AF50` | `game` 0062AF50 | 131 | [scissortail.c](../../src/game/enemies/scissortail/scissortail.c) | Calls conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate, select\_category\_motion\_with\_previous\_state\_blend\_and\_special\_initial\_frame\_policy, tick\_actor\_animation\_tracks\_candidate |
| `func_006AA550` | `game` 006AA550 | 131 | [giant_bee_f2.c](../../src/game/enemies/giant_bee/giant_bee_f2.c) | Called by func\_006A58C0. Calls Thing\_GetHeldObject, clear\_class\_zero\_actor\_d2c\_word\_candidate, apply\_actor\_damage\_and\_classify\_authorized\_death\_or\_accumulated\_response\_candidate |
| `func_00611EC0` | `game` 00611EC0 | 133 | [targeting.c](../../src/game/enemies/targeting/targeting.c) | Calls dispatch\_actor\_contact\_effect\_type\_to\_bounded\_emission\_helpers\_candidate |
| `primary_one_state4_target_approach_with_distance_and_timer_exit_candidate` | `game` 0057F1B0 | 134 | [gamma_hunter.c](../../src/game/enemies/gamma_hunter/gamma_hunter.c) | Its name says: primary one state4 target approach with distance and timer exit |
| `func_005DCD90` | `game` 005DCD90 | 136 | [dog_8_f2.c](../../src/game/enemies/dog/dog_8_f2.c) | Calls Thing\_GetPlayerBackAngle, switch\_actor\_motion\_with\_state\_dependent\_blend\_or\_tick\_existing\_candidate, set\_ballistic\_timer\_scaled |
| `func_005F3350` | `game` 005FF570 | 136 | [licker_3.c](../../src/game/enemies/licker/licker_3.c) | Called by tick\_actor\_61c3e0\_two\_axis\_random\_tracking\_and\_return\_cycle\_candidate |
| `func_005BC1F0` | `game` 005BC1F0 | 137 | [tentacle_tip.c](../../src/game/enemies/tentacle_tip/tentacle_tip.c) | Calls conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate, select\_variant\_f\_motion\_or\_tick\_when\_already\_selected\_candidate\_005BCC30, ... |
| `func_006D5130` | `game` 006D5130 | 137 | [thanatos.c](../../src/game/enemies/thanatos/thanatos.c) | Called by func\_006CE5B0. Calls sample\_difficulty\_selector\_timer\_scale\_by\_actor\_parameter\_and\_global\_factor\_candidate, Thing\_GetHeldObject, ... |
| `tick_actor_6f18a0_primary_three_staged_response_and_hold_candidate` | `game` 006D4440 | 141 | [thanatos_3.c](../../src/game/enemies/thanatos/thanatos_3.c) | Its name says: tick actor 6f18a0 primary three staged response and hold |
| `func_005F0DD0` | `game` 005F0DD0 | 142 | [alpha_hunter_f2.c](../../src/game/enemies/alpha_hunter/alpha_hunter_f2.c) | Called by choose\_actor\_60f710\_idle\_or\_roam\_secondary\_with\_rng\_candidate, set\_actor\_60f710\_primary\_one\_secondary\_three\_and\_reseed\_candidate, ... |
| `apply_related_actor_damage_and_choose_reaction_action_candidate` | `game` 005853A0 | 146 | [regis_licker_2.c](../../src/game/enemies/regis_licker/regis_licker_2.c) | Its name says: apply related actor damage and choose reaction action |
| `func_005DAD30` | `game` 005DAD30 | 148 | [dog_8_f2.c](../../src/game/enemies/dog/dog_8_f2.c) | Calls clear\_actor\_upper\_body\_turn\_interpolation\_offsets\_candidate, clear\_and\_seed\_actor\_state\_countdowns\_then\_choose\_action\_variant\_candidate, ... |
| `func_0068EBF0` | `game` 006A3500 | 148 | [queen_leech_f2.c](../../src/game/enemies/queen_leech/queen_leech_f2.c) | Called by func\_006A0C10 |
| `func_005EAAD0` | `game` 005EAAD0 | 150 | [alpha_hunter_f2.c](../../src/game/enemies/alpha_hunter/alpha_hunter_f2.c) | Calls maintain\_target\_chase\_goal\_with\_periodic\_proxy\_and\_ray\_admission\_candidate, switch\_actor\_60f710\_motion\_with\_primary\_scaled\_blend\_or\_tick\_candidate\_005F0C30, activate\_actor\_animation\_track\_banks |
| `func_00611900` | `game` 00611900 | 151 | [targeting_6_f2.c](../../src/game/enemies/targeting/targeting_6_f2.c) | Called by gate\_related\_actor\_admission\_by\_room\_owner\_authority\_candidate, func\_00699BD0, func\_0069A390. Calls Char\_IsOutOfGame, test\_actor\_category\_two\_substate\_forty\_one\_candidate, ... |
| `func_006ECF10` | `game` 006ECF10 | 151 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by func\_006E84A0. Calls decode\_three\_signed18bit\_xyz\_fields\_to\_integer\_words\_candidate, read\_low\_order\_integer\_bits, Thing\_GetHeldObject |
| `func_005E78B0` | `game` 005E78B0 | 152 | [zombie_11_f2.c](../../src/game/enemies/zombie/zombie_11_f2.c) | Calls Thing\_RotateVector, classify\_interaction\_status\_from\_room\_masks\_and\_scene\_slot\_state\_candidate, move\_actor\_by\_rotated\_offset |
| `func_005EA0E0` | `game` 005EA0E0 | 152 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Calls Thing\_UpdateTargetRelation, decrement\_actor\_c2e\_timer, conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate |
| `func_005EDBF0` | `game` 005EDBF0 | 152 | [alpha_hunter_f2.c](../../src/game/enemies/alpha_hunter/alpha_hunter_f2.c) | Calls switch\_actor\_60f710\_motion\_with\_primary\_scaled\_blend\_or\_tick\_candidate\_005F0C30, request\_actor\_motion\_without\_blend\_or\_advance\_when\_already\_current\_candidate\_005F0D10, ... |
| `choose_related_actor_pitch_blend_from_node_direction_candidate` | `game` 005856D0 | 153 | [regis_licker_2_f2.c](../../src/game/enemies/regis_licker/regis_licker_2_f2.c) | Its name says: choose related actor pitch blend from node direction |
| `func_0057ADB0` | `game` 0057F8C0 | 156 | [gamma_hunter_4.c](../../src/game/enemies/gamma_hunter/gamma_hunter_4.c) | Calls select\_actor\_family\_motion\_descriptor\_with\_transition\_specific\_blend\_candidate, activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate |
| `func_005E9800` | `game` 005E9800 | 156 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Called by func\_005E5380, f2\_func\_005E5490, func\_005E5620. Calls test\_actor\_room\_owner\_authority\_when\_session\_submode\_requires\_it\_candidate, Thing\_Notices, func\_005E90D0 |
| `probe_four_cardinal_surfaces_and_return_selected_yaw_difference_candidate` | `game` 005FE370 | 157 | [draft](../../src/game/enemies/licker/licker_14_f2.c#L95) | Looks for a wall in front of, behind and on both sides of the licker |
| `func_005FE700` | `game` 005FE700 | 157 | [licker_12_f2.c](../../src/game/enemies/licker/licker_12_f2.c) | Called by func\_005F8070. Calls Coll\_GetFloorHeight |
| `func_0062FD50` | `game` 0062FD50 | 157 | [licker_f2.c](../../src/game/enemies/licker/licker_f2.c) | Called by func\_00629DC0. Calls shorten\_segment\_endpoint\_across\_grid\_lists\_and\_global\_list\_copy\_contact\_type\_candidate |
| `func_006B0C20` | `game` 006B0C20 | 157 | [surface.c](../../src/game/enemies/giant_spider/surface.c) | Called by func\_006ACEC0. Calls shorten\_segment\_endpoint\_across\_grid\_lists\_and\_global\_list\_copy\_contact\_type\_candidate |
| `func_00580490` | `game` 00580490 | 158 | [gamma_hunter.c](../../src/game/enemies/gamma_hunter/gamma_hunter.c) | Calls select\_actor\_family\_motion\_descriptor\_with\_transition\_specific\_blend\_candidate, activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate |
| `func_00580840` | `game` 00580840 | 158 | [gamma_hunter.c](../../src/game/enemies/gamma_hunter/gamma_hunter.c) | Calls select\_actor\_family\_motion\_descriptor\_with\_transition\_specific\_blend\_candidate, activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate |
| `func_005DE0C0` | `game` 005DE0C0 | 159 | [dog_8_f2.c](../../src/game/enemies/dog/dog_8_f2.c) | Called by choose\_actor\_6055e0\_next\_action\_with\_policy\_cached\_target\_and\_turn\_interposition\_candidate. Calls Thing\_GetPlayerDirection, test\_and\_apply\_related\_actor\_interaction\_admission\_candidate, ... |
| `Thing_GetHeldObject` | `game` 00614680 | 160 | [the other game's C](../../src/game/enemies/common_update/common_update_3.c#L197) | Who or what hit t: the character, enemy or object that bytes 0x14A (its kind) and 0x14B (its number) name, else bytes 0x148 and 0x149 |
| `func_005DDB90` | `game` 005DDB90 | 162 | [dog_4.c](../../src/game/enemies/dog/dog_4.c) | Calls switch\_actor\_motion\_with\_state\_dependent\_blend\_or\_tick\_existing\_candidate, conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate, tick\_actor\_animation\_tracks\_candidate |
| `func_005E9D30` | `game` 005E9D30 | 162 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Called by aim\_actor\_turn\_at\_target |
| `func_0062FFD0` | `game` 0062FFD0 | 163 | [licker_f2.c](../../src/game/enemies/licker/licker_f2.c) | Called by func\_00629A80. Calls Coll\_GetFloorHeight |
| `func_005E57A0` | `game` 005E57A0 | 164 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Calls Thing\_PickTarget, resolve\_next\_route\_edge\_pose, activate\_actor\_animation\_track\_banks |
| `func_005D8920` | `game` 005DE850 | 166 | [dog_f2.c](../../src/game/enemies/dog/dog_f2.c) | Called by tick\_enemy\_with\_animated\_move. Calls Thing\_GetHeldObject, clear\_class\_zero\_actor\_d2c\_word\_candidate, apply\_actor\_damage\_and\_classify\_authorized\_death\_or\_accumulated\_response\_candidate |
| `tick_actor_60f710_primary_three_secondary_three_ballistic_recoil_candidate` | `game` 005EC9A0 | 166 | [alpha_hunter_5.c](../../src/game/enemies/alpha_hunter/alpha_hunter_5.c) | Its name says: tick actor 60f710 primary three secondary three ballistic recoil |
| `func_00667560` | `game` 00667560 | 166 | [g_mutant.c](../../src/game/enemies/g_mutant/g_mutant.c) | Calls select\_actor\_state\_one\_pattern\_with\_health\_weighted\_rejection, func\_00615170 |
| `func_005E9250` | `game` 005E9250 | 168 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Called by func\_005E4B60. Calls Thing\_GetHeldObject, clear\_class\_zero\_actor\_d2c\_word\_candidate, apply\_actor\_damage\_and\_classify\_authorized\_death\_or\_accumulated\_response\_candidate |
| `func_00695390` | `game` 006A7B00 | 172 | [giant_bee.c](../../src/game/enemies/giant_bee/giant_bee.c) | Calls select\_actor\_6c\_motion\_with\_state\_dependent\_blend\_or\_advance\_existing\_candidate, activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate |
| `func_006BBC80` | `game` 006CBAC0 | 172 | [severed_arms_f2.c](../../src/game/enemies/severed_arms/severed_arms_f2.c) | Called by tick\_actor\_6edec0\_snapshot\_response\_primary\_dispatch\_and\_joint\_slots\_candidate. Calls Thing\_GetHeldObject, clear\_class\_zero\_actor\_d2c\_word\_candidate, ... |
| `func_005E3C10` | `game` 005F0970 | 173 | [alpha_hunter_2.c](../../src/game/enemies/alpha_hunter/alpha_hunter_2.c) | Called by func\_005E3AF0 |
| `func_00688580` | `game` 00688580 | 173 | [zombie_18_f2.c](../../src/game/enemies/zombie/zombie_18_f2.c) | Called by func\_00688440 |
| `tick_actor_61c3e0_two_axis_random_tracking_and_return_cycle_candidate` | `game` 005FF2B0 | 174 | [licker_3.c](../../src/game/enemies/licker/licker_3.c) | Its name says: tick actor 61c3e0 two axis random tracking and return cycle |
| `run_alignment_transition_motion_then_restore_secondary_and_toggle_alignment_mode_when_selected` | `game` 0062B330 | 174 | [scissortail.c](../../src/game/enemies/scissortail/scissortail.c) | Its name says: run alignment transition motion then restore secondary and toggle alignment mode when selected |
| `initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate` | `game` 006AA290 | 174 | [draft](../../src/game/enemies/giant_bee/giant_bee_2.c#L61) | Sets the wait (unkE) and the heading to keep (unkC) that a step of action 1 starts with |
| `func_005EDEC0` | `game` 005EDEC0 | 175 | [alpha_hunter_f2.c](../../src/game/enemies/alpha_hunter/alpha_hunter_f2.c) | Calls switch\_actor\_60f710\_motion\_with\_primary\_scaled\_blend\_or\_tick\_candidate\_005F0C30, activate\_actor\_animation\_track\_banks, conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate |
| `Thing_PickTarget` | `game` 00612150 | 175 | [the other game's C](../../src/game/enemies/targeting/targeting.c#L115) | Picks t's target among those it knows well enough (unkBF8 above range): a player (unkBA4 0), a player before an NPC (1) or an NPC before a player (2) |
| `func_0069D500` | `game` 0069D500 | 175 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, bind\_cached\_target |
| `func_005EE6E0` | `game` 005EE6E0 | 176 | [alpha_hunter_6_f2.c](../../src/game/enemies/alpha_hunter/alpha_hunter_6_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, EvFlag\_PutAsOurs, request\_actor\_motion\_without\_blend\_or\_advance\_when\_already\_current\_candidate\_005F0D10 |
| `maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate` | `game` 006154C0 | 177 | [the other game's C](../../src/game/enemies/common_update/common_update_4.c#L110) | Keeps t on its way to its target |
| `func_0069E4E0` | `game` 0069E4E0 | 177 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Called by func\_006985B0. Calls Thing\_GetHeldObject, apply\_actor\_damage\_and\_classify\_authorized\_death\_or\_accumulated\_response\_candidate, clear\_class\_zero\_actor\_d2c\_word\_candidate |
| `select_variant_f_unoccupied_related_node_attachment_candidate` | `game` 005BCF40 | 178 | [tentacle_tip_3.c](../../src/game/enemies/tentacle_tip/tentacle_tip_3.c) | Its name says: select variant f unoccupied related node attachment |
| `animate_random_start_flag_wait` | `game` 006807E0 | 179 | [draft](../../src/game/enemies/zombie/zombie.c#L832) | An enemy waiting for event flag 0xBB1 (in its own time, 0xBB2 tenths of a second): it idles (motion 0x58 from a random frame) until the flag is set, then starts motion 0x25 or 0x10 (or, in step 2, ... |
| `func_0069F110` | `game` 0069F110 | 179 | [caterpillar_5_f2.c](../../src/game/enemies/caterpillar/caterpillar_5_f2.c) | Called by func\_006985B0. Calls apply\_three\_signed\_angles\_to\_selected\_model\_node\_matrix40, func\_0069F3E0 |
| `func_005DC750` | `game` 005E2C90 | 180 | [type_30.c](../../src/game/enemies/type_30/type_30.c) | Calls Thing\_GetPlayerBackAngle, initialize\_variant\_f\_vertical\_flight\_count\_from\_height\_candidate\_005DDCD0, switch\_actor\_60bd20\_motion\_with\_zero\_offset\_and\_state\_blend\_candidate |
| `func_005FC130` | `game` 005FC130 | 180 | [licker_15_f2.c](../../src/game/enemies/licker/licker_15_f2.c) | Called by func\_005FC400. Calls Thing\_IsPlayerHidden, test\_actor\_and\_related\_flag176\_bit\_zero\_candidate |
| `variant_f_motion5_6_contact_launch_and_landing_flags_candidate` | `game` 005BB2F0 | 181 | [tentacle_tip.c](../../src/game/enemies/tentacle_tip/tentacle_tip.c) | Its name says: variant f motion5 6 contact launch and landing flags |
| `func_005FE090` | `game` 005FE090 | 181 | [licker_f2.c](../../src/game/enemies/licker/licker_f2.c) | Called by func\_005F8A50, func\_005F90A0, func\_005F9240. Calls shorten\_segment\_endpoint\_across\_grid\_lists\_and\_global\_list\_copy\_contact\_type\_candidate, S16\_ClampAbs, func\_005FF800 |
| `func_0069CDF0` | `game` 0069CDF0 | 182 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Calls clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate, func\_0069F480 |
| `func_005D9E80` | `game` 005DF7F0 | 183 | [dog_3.c](../../src/game/enemies/dog/dog_3.c) | Called by select\_target\_or\_fixed\_upper\_body\_turn\_and\_interpolation\_count\_candidate |
| `func_005E8020` | `game` 005E8020 | 185 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Calls activate\_actor\_animation\_track\_banks, turn\_actor\_yaw\_by\_signed\_error\_with\_bounded\_step\_candidate, tick\_actor\_animation\_tracks\_candidate |
| `func_00612410` | `game` 00612410 | 185 | [targeting_f2.c](../../src/game/enemies/targeting/targeting_f2.c) | Called by Thing\_PickTarget. Calls Thing\_MeasurePlayerDistance, func\_006128C0 |
| `f2_func_00669530` | `game` 00669530 | 186 | [g_mutant_f2.c](../../src/game/enemies/g_mutant/g_mutant_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, select\_actor\_state\_five\_pattern\_and\_random\_route\_hold, Thing\_IsInView |
| `func_006EC4F0` | `game` 006EC4F0 | 186 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by func\_006E84A0. Calls decode\_three\_signed18bit\_xyz\_fields\_to\_integer\_words\_candidate, read\_low\_order\_integer\_bits, Thing\_GetHeldObject |
| `func_005EA340` | `game` 005EA340 | 187 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Calls switch\_actor\_60f710\_motion\_with\_primary\_scaled\_blend\_or\_tick\_candidate\_005F0C30, func\_005E3A90, func\_005F0DD0 |
| `func_005EAFE0` | `game` 005EAFE0 | 187 | [alpha_hunter_2_f2.c](../../src/game/enemies/alpha_hunter/alpha_hunter_2_f2.c) | Calls switch\_actor\_60f710\_motion\_with\_primary\_scaled\_blend\_or\_tick\_candidate\_005F0C30, tick\_actor\_animation\_tracks\_candidate, Coll\_GetFloorHeight |
| `f2_func_00584740` | `game` 00584740 | 189 | [regis_licker.c](../../src/game/enemies/regis_licker/regis_licker.c) | Calls select\_related\_actor\_motion\_or\_tick\_when\_already\_selected\_candidate, activate\_actor\_animation\_track\_banks, S16\_ClampAbs |
| `func_005EB2D0` | `game` 005EB2D0 | 189 | [alpha_hunter_2_f2.c](../../src/game/enemies/alpha_hunter/alpha_hunter_2_f2.c) | Calls switch\_actor\_60f710\_motion\_with\_primary\_scaled\_blend\_or\_tick\_candidate\_005F0C30, tick\_actor\_animation\_tracks\_candidate, Coll\_GetFloorHeight |
| `func_005F1A50` | `game` 005F1A50 | 191 | [alpha_hunter_2_f2.c](../../src/game/enemies/alpha_hunter/alpha_hunter_2_f2.c) | Called by start\_slot\_restore\_action, func\_005EC680, func\_005ECD50. Calls Char\_FindFloor |
| `tick_surface_leap` | `game` 005FAD30 | 191 | [licker_3_f2.c](../../src/game/enemies/licker/licker_3_f2.c) | Its name says: tick surface leap |
| `func_00583150` | `game` 00583150 | 193 | [gamma_hunter_4.c](../../src/game/enemies/gamma_hunter/gamma_hunter_4.c) | Called by choose\_actor\_family\_next\_state\_from\_contact\_policy\_and\_target\_geometry\_candidate. Calls set\_actor\_family\_primary\_substate\_and\_reinitialize\_phase\_timer, ... |
| `func_0067C850` | `game` 0067C850 | 195 | [zombie_13_f2.c](../../src/game/enemies/zombie/zombie_13_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, save\_previous\_actor\_state\_enter\_requested\_state\_and\_initialize\_parameters\_candidate\_00678180, func\_00678E60 |
| `func_006959B0` | `game` 006A8120 | 195 | [giant_bee_4_f2.c](../../src/game/enemies/giant_bee/giant_bee_4_f2.c) | Calls select\_actor\_6c\_motion\_with\_state\_dependent\_blend\_or\_advance\_existing\_candidate, activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate |
| `func_006A9040` | `game` 006A9040 | 195 | [giant_bee_f2.c](../../src/game/enemies/giant_bee/giant_bee_f2.c) | Calls select\_actor\_6c\_motion\_with\_state\_dependent\_blend\_or\_advance\_existing\_candidate, activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate |
| `func_006564A0` | `game` 00667970 | 197 | [g_mutant.c](../../src/game/enemies/g_mutant/g_mutant.c) | Called by func\_00656A00. Calls Nav\_NeighbourToward, tick\_actor\_animation\_tracks\_candidate, select\_actor\_state\_one\_pattern\_with\_health\_weighted\_rejection |
| `func_00674C50` | `game` 00674C50 | 197 | [crowd.c](../../src/game/enemies/crowd/crowd.c) | Calls Thing\_UpdateTargetRelation, decrement\_actor\_c2e\_timer, conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate |
| `func_005D9380` | `game` 005DEF10 | 198 | [dog_f2.c](../../src/game/enemies/dog/dog_f2.c) | Called by tick\_enemy\_with\_animated\_move. Calls Coll\_GetFloorHeight |
| `func_00604870` | `game` 00612AE0 | 198 | [targeting_3.c](../../src/game/enemies/targeting/targeting_3.c) | Called by func\_00604750. Calls func\_00612FE0, func\_00612E00, func\_00613180 |
| `func_005EC680` | `game` 005EC680 | 199 | [alpha_hunter_5.c](../../src/game/enemies/alpha_hunter/alpha_hunter_5.c) | Calls switch\_actor\_60f710\_motion\_with\_primary\_scaled\_blend\_or\_tick\_candidate\_005F0C30, tick\_actor\_animation\_tracks\_candidate, save\_actor\_60f710\_state\_transition\_and\_select\_event\_code\_candidate |
| `func_0062FA30` | `game` 0062FA30 | 199 | [licker_f2.c](../../src/game/enemies/licker/licker_f2.c) | Called by func\_0062A500, func\_0062AAB0, func\_0062AC70. Calls shorten\_segment\_endpoint\_across\_grid\_lists\_and\_global\_list\_copy\_contact\_type\_candidate, heading\_to\_target\_aligned, S16\_ClampAbs |
| `func_006F04C0` | `game` 006F04C0 | 199 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by func\_006EDAE0, func\_006EDE40, func\_006EE5A0 |
| `func_0069E9E0` | `game` 0069E9E0 | 200 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Called by func\_00698D70, func\_00699010, func\_006994C0. Calls tick\_actor\_animation\_tracks\_candidate, func\_0069F620, func\_0069F630 |
| `func_006A6FC0` | `game` 006A6FC0 | 200 | [giant_bee.c](../../src/game/enemies/giant_bee/giant_bee.c) | Calls select\_actor\_6c\_motion\_with\_state\_dependent\_blend\_or\_advance\_existing\_candidate, activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate |
| `func_005DD0B0` | `game` 005DD0B0 | 204 | [dog_f2.c](../../src/game/enemies/dog/dog_f2.c) | Calls switch\_actor\_motion\_with\_state\_dependent\_blend\_or\_tick\_existing\_candidate, save\_previous\_primary\_secondary\_and\_reset\_actor\_state\_then\_seed\_timers\_candidate, tick\_actor\_animation\_tracks\_candidate |
| `func_005E6D50` | `game` 005E6D50 | 205 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Calls activate\_actor\_animation\_track\_banks, turn\_actor\_yaw\_by\_signed\_error\_with\_bounded\_step\_candidate, tick\_actor\_animation\_tracks\_candidate |
| `func_005FA7B0` | `game` 005FA7B0 | 211 | [licker_10.c](../../src/game/enemies/licker/licker_10.c) | Calls request\_actor\_61c3e0\_motion\_with\_transition\_blend\_or\_advance\_candidate\_005FEA40, activate\_actor\_animation\_track\_banks, get\_oriented\_heading |
| `func_00605140` | `game` 006137F0 | 211 | [targeting.c](../../src/game/enemies/targeting/targeting.c) | Called by func\_006133F0. Calls func\_00605490 |
| `func_00657550` | `game` 00668A10 | 211 | [g_mutant_5_f2.c](../../src/game/enemies/g_mutant/g_mutant_5_f2.c) | Calls sample\_difficulty\_selector\_timer\_scale\_by\_actor\_parameter\_and\_global\_factor\_candidate, Thing\_GetHeldObject, tick\_actor\_animation\_tracks\_candidate |
| `func_0069FB20` | `game` 0069FB20 | 212 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Called by func\_006985B0. Calls compose\_actor\_model\_node\_basis\_from\_signed16\_angle\_triple\_candidate |
| `func_006AF830` | `game` 006AF830 | 212 | [giant_spider.c](../../src/game/enemies/giant_spider/giant_spider.c) | Called by func\_006ACB10. Calls Thing\_GetHeldObject, Thing\_GetPlayerAngle, clear\_class\_zero\_actor\_d2c\_word\_candidate |
| `func_005EE380` | `game` 005EE380 | 213 | [alpha_hunter_6_f2.c](../../src/game/enemies/alpha_hunter/alpha_hunter_6_f2.c) | Calls conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate, request\_actor\_motion\_without\_blend\_or\_advance\_when\_already\_current\_candidate\_005F0D10, tick\_actor\_animation\_tracks\_candidate |
| `func_00580000` | `game` 00580000 | 214 | [gamma_hunter.c](../../src/game/enemies/gamma_hunter/gamma_hunter.c) | Calls select\_actor\_family\_motion\_descriptor\_with\_transition\_specific\_blend\_candidate, shorten\_segment\_endpoint\_across\_grid\_lists\_and\_global\_list\_copy\_contact\_type\_candidate, ... |
| `func_0062EDA0` | `game` 0062EDA0 | 215 | [licker_f2.c](../../src/game/enemies/licker/licker_f2.c) | Called by func\_00629A80. Calls shorten\_segment\_endpoint\_across\_grid\_lists\_and\_global\_list\_copy\_contact\_type\_candidate, probe\_sideways\_and\_turn, func\_0062ECA0 |
| `func_006B0F80` | `game` 006B0F80 | 217 | [giant_spider_f2.c](../../src/game/enemies/giant_spider/giant_spider_f2.c) | Called by func\_006ACB10. Calls Coll\_GetFloorHeight |
| `func_00683880` | `game` 00683880 | 219 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Calls construct\_actor\_attached\_type32\_effect\_unless\_definition\_excludes\_candidate, create\_three\_model\_works, unpack\_linked\_interaction\_proxy\_endpoint\_bank\_and\_id\_candidate |
| `func_0069B1C0` | `game` 0069B1C0 | 220 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, bind\_cached\_target |
| `func_005ECC20` | `game` 005F9A90 | 223 | [licker_9.c](../../src/game/enemies/licker/licker_9.c) | Calls request\_actor\_61c3e0\_motion\_with\_transition\_blend\_or\_advance\_candidate\_005FEA40, tick\_actor\_animation\_tracks\_candidate, restore\_motion\_after\_surface\_transition |
| `prepare_actor_61c3e0_goal_distance_scale_and_pitch_blended_action_candidate` | `game` 005FEB20 | 225 | [licker_16_f2.c](../../src/game/enemies/licker/licker_16_f2.c) | Its name says: prepare actor 61c3e0 goal distance scale and pitch blended action |
| `func_005E68C0` | `game` 005E68C0 | 226 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Calls resolve\_interaction\_pose\_through\_two\_id\_banks\_candidate, activate\_actor\_animation\_track\_banks, Coll\_IsBlockedOnGrid0 |
| `func_006133F0` | `game` 006133F0 | 227 | [targeting_f2.c](../../src/game/enemies/targeting/targeting_f2.c) | Called by func\_00612E00, func\_00612FE0. Calls Thing\_MeasurePlayerDistance, read\_cached\_target\_auxiliary\_byte\_unless\_actor\_flag10\_candidate, test\_actor\_category\_two\_substate\_forty\_one\_candidate |
| `func_005EBF50` | `game` 005EBF50 | 228 | [alpha_hunter_f2.c](../../src/game/enemies/alpha_hunter/alpha_hunter_f2.c) | Calls switch\_actor\_60f710\_motion\_with\_primary\_scaled\_blend\_or\_tick\_candidate\_005F0C30, tick\_actor\_animation\_tracks\_candidate, turn\_actor\_yaw\_by\_signed\_error\_with\_bounded\_step\_candidate |
| `func_0057AA10` | `game` 0057F520 | 230 | [gamma_hunter_4.c](../../src/game/enemies/gamma_hunter/gamma_hunter_4.c) | Calls select\_actor\_family\_motion\_descriptor\_with\_transition\_specific\_blend\_candidate, tick\_actor\_animation\_tracks\_candidate, activate\_actor\_animation\_track\_banks |
| `func_00668670` | `game` 00668670 | 231 | [g_mutant_5_f2.c](../../src/game/enemies/g_mutant/g_mutant_5_f2.c) | Calls sample\_difficulty\_selector\_timer\_scale\_by\_actor\_parameter\_and\_global\_factor\_candidate, Thing\_GetHeldObject, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks |
| `func_005DC570` | `game` 005DC570 | 233 | [dog_4.c](../../src/game/enemies/dog/dog_4.c) | Calls choose\_actor\_6055e0\_next\_action\_with\_policy\_cached\_target\_and\_turn\_interposition\_candidate, switch\_actor\_motion\_with\_state\_dependent\_blend\_or\_tick\_existing\_candidate, ... |
| `func_005B8940` | `game` 005BD210 | 234 | [tentacle_tip_3.c](../../src/game/enemies/tentacle_tip/tentacle_tip_3.c) | Called by variant\_f\_six\_phase\_related\_node\_attachment\_and\_release\_candidate. Calls Thing\_GetPlayerBackAngle |
| `func_00687210` | `game` 00687210 | 234 | [zombie.c](../../src/game/enemies/zombie/zombie.c) | Called by func\_0067C5D0, func\_0067C710, func\_0067C850. Calls Enemy\_IsSecondForm, Char\_FindFloor |
| `func_0057FC50` | `game` 0057FC50 | 236 | [gamma_hunter.c](../../src/game/enemies/gamma_hunter/gamma_hunter.c) | Calls shorten\_segment\_endpoint\_across\_grid\_lists\_and\_global\_list\_copy\_contact\_type\_candidate, Coll\_GetFloorHeight, set\_actor\_family\_primary\_substate\_and\_reinitialize\_phase\_timer |
| `func_0062E6E0` | `game` 0062E6E0 | 236 | [scissortail_4.c](../../src/game/enemies/scissortail/scissortail_4.c) | Called by func\_00629A80. Calls Thing\_GetHeldObject, clear\_class\_zero\_actor\_d2c\_word\_candidate, apply\_actor\_damage\_and\_classify\_authorized\_death\_or\_accumulated\_response\_candidate |
| `func_005FD4D0` | `game` 005FD4D0 | 238 | [licker_f2.c](../../src/game/enemies/licker/licker_f2.c) | Called by func\_005F8070. Calls shorten\_segment\_endpoint\_across\_grid\_lists\_and\_global\_list\_copy\_contact\_type\_candidate, func\_005FD3D0 |
| `func_006825F0` | `game` 006825F0 | 242 | [zombie_11_f2.c](../../src/game/enemies/zombie/zombie_11_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, spawn\_random\_resource\_periodic\_effect\_and\_update\_packed\_cycle\_candidate, Thing\_PickTarget |
| `func_00659040` | `game` 0066A440 | 243 | [g_mutant_7_f2.c](../../src/game/enemies/g_mutant/g_mutant_7_f2.c) | Called by func\_00666FE0. Calls compose\_actor\_model\_node\_basis\_from\_signed16\_angle\_triple\_candidate |
| `func_0067D020` | `game` 0067D020 | 243 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Calls activate\_actor\_animation\_track\_banks, test\_actor\_room\_owner\_authority\_when\_session\_submode\_requires\_it\_candidate, ... |
| `func_0067D4E0` | `game` 0067D4E0 | 244 | [zombie_2.c](../../src/game/enemies/zombie/zombie_2.c) | Calls activate\_actor\_animation\_track\_banks, test\_actor\_room\_owner\_authority\_when\_session\_submode\_requires\_it\_candidate, ... |
| `func_005DB5B0` | `game` 005DB5B0 | 247 | [dog.c](../../src/game/enemies/dog/dog.c) | Calls switch\_actor\_motion\_with\_state\_dependent\_blend\_or\_tick\_existing\_candidate, activate\_actor\_animation\_track\_banks, maintain\_target\_chase\_goal\_with\_periodic\_proxy\_and\_ray\_admission\_candidate |
| `func_005EFDC0` | `game` 005EFDC0 | 249 | [alpha_hunter_2_f2.c](../../src/game/enemies/alpha_hunter/alpha_hunter_2_f2.c) | Called by func\_005EA0E0. Calls Thing\_GetHeldObject, clear\_class\_zero\_actor\_d2c\_word\_candidate, apply\_actor\_damage\_and\_classify\_authorized\_death\_or\_accumulated\_response\_candidate |
| `variant_f_six_phase_related_node_attachment_and_release_candidate` | `game` 005BB5D0 | 250 | [tentacle_tip.c](../../src/game/enemies/tentacle_tip/tentacle_tip.c) | Its name says: variant f six phase related node attachment and release |
| `func_0066A8D0` | `game` 0066A8D0 | 251 | [g_mutant.c](../../src/game/enemies/g_mutant/g_mutant.c) | Called by func\_00666FE0. Calls Thing\_GetHeldObject, return\_cached\_target\_bearing\_relative\_to\_source\_yaw\_minus4000\_candidate, return\_geometric\_target\_bearing\_relative |
| `func_00694FA0` | `game` 006A7710 | 252 | [giant_bee.c](../../src/game/enemies/giant_bee/giant_bee.c) | Calls select\_actor\_6c\_motion\_with\_state\_dependent\_blend\_or\_advance\_existing\_candidate, activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate |
| `func_00584340` | `game` 00584340 | 255 | [regis_licker.c](../../src/game/enemies/regis_licker/regis_licker.c) | Calls select\_related\_actor\_motion\_or\_tick\_when\_already\_selected\_candidate, activate\_actor\_animation\_track\_banks, attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet |
| `func_005DB9E0` | `game` 005E1F20 | 256 | [type_30.c](../../src/game/enemies/type_30/type_30.c) | Calls switch\_actor\_60bd20\_motion\_with\_zero\_offset\_and\_state\_blend\_candidate, tick\_actor\_animation\_tracks\_candidate, derive\_actor\_60bd20\_symmetric\_ballistic\_duration\_and\_vertical\_step\_candidate |
| `evaluate_six_node_rotation_translation_curves_and_queue_each_instance` | `game` 00674840 | 258 | [crowd.c](../../src/game/enemies/crowd/crowd.c) | Its name says: evaluate six node rotation translation curves and queue each instance |
| `func_00698940` | `game` 00698940 | 258 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Calls func\_00615170, func\_0069F480 |
| `func_0057E760` | `game` 00583460 | 261 | [gamma_hunter_4.c](../../src/game/enemies/gamma_hunter/gamma_hunter_4.c) | Called by primary\_three\_state2\_route\_finished\_response\_by\_health\_and\_variants\_candidate, primary\_three\_state3\_ballistic\_response\_away\_from\_bound\_entity\_candidate, Thing\_RunReviveTurn. Calls ... |
| `func_00678E60` | `game` 00686670 | 264 | [the other game's C](../../src/game/enemies/zombie/zombie_3.c#L168) | Starts motion (mode 1: configure\_one\_animation\_track\_from\_category\_motion\_descriptor\_candidate's way); the same motion just runs on |
| `func_0069D0D0` | `game` 0069D0D0 | 265 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, bind\_cached\_target |
| `func_006782F0` | `game` 00685AF0 | 280 | [zombie_2.c](../../src/game/enemies/zombie/zombie_2.c) | Called by save\_actor\_prior\_state\_then\_route\_initial\_authority\_bank\_candidate, choose\_home\_circle\_state, choose\_actor\_initial\_substate\_nineteen. Calls ... |
| `func_006976A0` | `game` 006976A0 | 282 | [placement_f2.c](../../src/game/enemies/placement/placement_f2.c) | Called by func\_00696610. Calls select\_actor\_collision\_numeric\_mask\_by\_category\_and\_session\_mode\_candidate |
| `func_005825D0` | `game` 005825D0 | 283 | [gamma_hunter.c](../../src/game/enemies/gamma_hunter/gamma_hunter.c) | Called by func\_0057E750. Calls Thing\_GetHeldObject, Thing\_GetPlayerAngle, clear\_class\_zero\_actor\_d2c\_word\_candidate |
| `func_0061C440` | `game` 0061C440 | 283 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `primary_three_state3_ballistic_response_away_from_bound_entity_candidate` | `game` 00580F10 | 290 | [gamma_hunter.c](../../src/game/enemies/gamma_hunter/gamma_hunter.c) | Its name says: primary three state3 ballistic response away from bound entity |
| `func_00699010` | `game` 00699010 | 290 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, flGetHierarchySI, Nav\_GetNodePos |
| `func_0069B530` | `game` 0069B530 | 291 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Calls Coll\_IsBlockedOnGrid0, Nav\_NextPoint, attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet |
| `func_005ED090` | `game` 005ED090 | 306 | [alpha_hunter_f2.c](../../src/game/enemies/alpha_hunter/alpha_hunter_f2.c) | Calls flip\_cached\_target\_bearing\_half\_turn\_and\_return\_signed16\_candidate, switch\_actor\_60f710\_motion\_with\_primary\_scaled\_blend\_or\_tick\_candidate\_005F0C30, tick\_actor\_animation\_tracks\_candidate |
| `func_005FCD30` | `game` 005FCD30 | 311 | [licker_14_f2.c](../../src/game/enemies/licker/licker_14_f2.c) | Called by func\_005F8070. Calls Thing\_GetHeldObject, clear\_class\_zero\_actor\_d2c\_word\_candidate, apply\_actor\_damage\_and\_classify\_authorized\_death\_or\_accumulated\_response\_candidate |
| `func_0061A2F0` | `game` 0061A2F0 | 314 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_005DBEC0` | `game` 005DBEC0 | 315 | [dog_4.c](../../src/game/enemies/dog/dog_4.c) | Calls switch\_actor\_motion\_with\_state\_dependent\_blend\_or\_tick\_existing\_candidate, attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet, tick\_actor\_animation\_tracks\_candidate |
| `func_0061B760` | `game` 0061B760 | 328 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, serialize\_actor\_state\_message\_candidate |
| `func_006CF0E0` | `game` 006CF0E0 | 335 | [thanatos_2.c](../../src/game/enemies/thanatos/thanatos_2.c) | Calls send\_once\_actor\_event\_from\_four\_scenario\_tables\_candidate, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, EvFlag\_PutAsOurs |
| `select_target_or_fixed_upper_body_turn_and_interpolation_count_candidate` | `game` 005DF250 | 358 | [dog_3.c](../../src/game/enemies/dog/dog_3.c) | Its name says: select target or fixed upper body turn and interpolation count |
| `func_00618BA0` | `game` 00618BA0 | 374 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `load_scenario_emd_records_and_expand_selected_spawn_group_candidate` | `game` 00695FB0 | 383 | [draft](../../src/game/enemies/placement/placement_3.c#L126) | Loads the scenario's enemy list (e%03d.emd, or sgl\_e%03d.emd offline) and copies the enemies of this difficulty and of this game's variant (0 to 3) into D\_0071A030, noting where each room's enemies ... |
| `func_0061E030` | `game` 0061E030 | 395 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_005F1230` | `game` 005F1230 | 411 | [alpha_hunter_2_f2.c](../../src/game/enemies/alpha_hunter/alpha_hunter_2_f2.c) | Called by choose\_actor\_60f710\_next\_target\_action\_or\_secondary\_three\_candidate, func\_005EA9D0, func\_005EAAD0. Calls test\_actor\_room\_owner\_authority\_when\_session\_submode\_requires\_it\_candidate, ... |
| `func_005E8310` | `game` 005E8310 | 415 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Calls unpack\_linked\_interaction\_proxy\_endpoint\_bank\_and\_id\_candidate, dispatch\_interaction\_update\_mode\_zero\_through\_five\_adapter\_candidate, resolve\_interaction\_pose\_through\_two\_id\_banks\_candidate |
| `func_0061F8B0` | `game` 0061F8B0 | 418 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_00619C50` | `game` 00619C50 | 421 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_005EEB50` | `game` 005EEB50 | 441 | [alpha_hunter_f2.c](../../src/game/enemies/alpha_hunter/alpha_hunter_f2.c) | Calls request\_actor\_motion\_without\_blend\_or\_advance\_when\_already\_current\_candidate\_005F0D10, dispatch\_interaction\_update\_mode\_zero\_through\_five\_adapter\_candidate, ... |
| `func_006994C0` | `game` 006994C0 | 451 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Calls Thing\_IsInView, Thing\_PickTarget, tick\_actor\_animation\_tracks\_candidate |
| `func_00685F50` | `game` 00685F50 | 453 | [zombie_2.c](../../src/game/enemies/zombie/zombie_2.c) | Called by func\_00674C50. Calls Thing\_GetHeldObject, clear\_class\_zero\_actor\_d2c\_word\_candidate, apply\_actor\_damage\_and\_classify\_authorized\_death\_or\_accumulated\_response\_candidate |
| `func_00617530` | `game` 00617530 | 476 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_0061A7E0` | `game` 0061A7E0 | 490 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_0061BC80` | `game` 0061BC80 | 493 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_00699BD0` | `game` 00699BD0 | 495 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, Thing\_IsInView, resolve\_actor\_route\_goal |
| `func_0061AF90` | `game` 0061AF90 | 499 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_005FD890` | `game` 005FD890 | 510 | [licker_f2.c](../../src/game/enemies/licker/licker_f2.c) | Called by func\_005F8070. Calls shorten\_segment\_endpoint\_across\_grid\_lists\_and\_global\_list\_copy\_contact\_type\_candidate, snap\_actor\_to\_surface, ... |
| `func_005EF370` | `game` 005EF370 | 512 | [alpha_hunter_2_f2.c](../../src/game/enemies/alpha_hunter/alpha_hunter_2_f2.c) | Calls request\_actor\_motion\_without\_blend\_or\_advance\_when\_already\_current\_candidate\_005F0D10, unpack\_linked\_interaction\_proxy\_endpoint\_bank\_and\_id\_candidate, ... |
| `func_0061E660` | `game` 0061E660 | 512 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_00658830` | `game` 00669C30 | 515 | [g_mutant_7_f2.c](../../src/game/enemies/g_mutant/g_mutant_7_f2.c) | Called by func\_00666FE0 |
| `func_0069BB50` | `game` 0069BB50 | 526 | [caterpillar_5_f2.c](../../src/game/enemies/caterpillar/caterpillar_5_f2.c) | Calls Thing\_IsInView, Nav\_NeighbourToward, tick\_actor\_animation\_tracks\_candidate |
| `func_0062F100` | `game` 0062F100 | 588 | [licker_f2.c](../../src/game/enemies/licker/licker_f2.c) | Called by func\_00629A80. Calls probe\_sideways\_and\_turn, shorten\_segment\_endpoint\_across\_grid\_lists\_and\_global\_list\_copy\_contact\_type\_candidate, snap\_actor\_to\_support |
| `func_0069FE70` | `game` 0069FE70 | 598 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Called by func\_006985B0. Calls Char\_FindFloor, Thing\_RotateVector |
| `func_0061EE60` | `game` 0061EE60 | 660 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_00619180` | `game` 00619180 | 689 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_0069A390` | `game` 0069A390 | 694 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, Nav\_NeighbourToward, or\_primary\_animation\_track\_flags\_82 |
| `func_0061D4A0` | `game` 0061D4A0 | 737 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, serialize\_actor\_state\_message\_candidate |
| `func_0061C8B0` | `game` 0061C8B0 | 762 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_00696610` | `game` 00696610 | 763 | [placement_f2.c](../../src/game/enemies/placement/placement_f2.c) | Called by func\_006965E0. Calls load\_descriptor\_selected\_actor\_texture\_model\_and\_sound\_resources\_candidate, func\_006958A0, func\_006976A0 |
| `func_00617CA0` | `game` 00617CA0 | 958 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |

## Game: game flow

Starting a game, changing rooms, event flags, record points, the results.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `prepare_variant_e_delta` | `game` 005BA550 | 42 | [the other game's C](../../src/game/game_flow/game_flow.c#L103) | The same for a variant E actor with a saved target of kind 8, 9, 12 or 13; it does not note whether the place is more than 200 units away |
| `release_actor_model_resource_slot_candidate` | `game` 005BFDB0 | 42 | [draft](../../src/game/game_flow/game_setup/game_setup_4.c#L186) | Releases the model and resource record held in an actor slot and marks the slot empty |
| `func_005BFE90` | `game` 005C46A0 | 42 | [draft](../../src/game/game_flow/game_setup/game_setup_9_f2.c#L72) | Copies up to 15 entries of the actor slot's record list into the slot's two arrays and counts them |
| `func_005BEF00` | `game` 005BEF00 | 55 | [game_setup.c](../../src/game/game_flow/game_setup/game_setup.c) | Called by func\_005BA9D0. Calls ensure\_actor\_model\_resource\_slot\_candidate |
| `func_00543CE0` | `game` 00543CE0 | 56 | [flags_and_messages.c](../../src/game/game_flow/flags_and_messages/flags_and_messages.c) | Called by func\_0065CCD0. Calls start\_switch\_anim\_1d, start\_switch\_anim\_c |
| `func_005440F0` | `game` 005440F0 | 59 | [game_flow.c](../../src/game/game_flow/game_flow.c) | Called by func\_00598990 |
| `func_005C5680` | `game` 005C5680 | 70 | [game_setup_f2.c](../../src/game/game_flow/game_setup/game_setup_f2.c) | Called by test\_actor\_flags\_and\_mode\_specific\_resource\_action\_blocking\_candidate, func\_005C6DD0, func\_0063D2F0 |
| `tick_actor_6d6de0_approach_fixed_scenario_position_candidate` | `game` 006B4800 | 70 | [draft](../../src/game/game_flow/game_flow_8_f2.c#L37) | REWRITE \| 46 words off (59 vs 70) \| confidence high \| next: the original copies the target vector with an 8-byte move and a word; keep it in a local array and copy it to the actor first |
| `consume_seven_cutscene_entity_streams_at_exact_frame_candidate` | `game` 005C2780 | 84 | [draft](../../src/game/game_flow/game_setup/game_setup.c#L824) | Each frame of a message: the sets' moves due now |
| `func_005CEB70` | `game` 005CEB70 | 92 | [room_change.c](../../src/game/game_flow/room_change/room_change.c) | Called by dispatch\_scenario\_phase. Calls reload\_current\_scene\_and\_reinitialize\_roster\_actor\_bindings\_candidate, finalize\_room\_loading\_and\_recreate\_actor\_resource\_instances\_candidate, ... |
| `configure_scene_actor` | `game` 005C4F30 | 98 | [draft](../../src/game/game_flow/game_setup/game_setup_9_f2.c#L98) | REWRITE \| 27 words off (97 vs 98) \| confidence high \| next: the original keeps the found index as an s8 in s4 and tests it again after the stores (dsll32/dsra32 pairs) |
| `func_005C14D0` | `game` 005C14D0 | 99 | [game_setup_2.c](../../src/game/game_flow/game_setup/game_setup_2.c) | Called by func\_005CF640. Calls release\_actor\_model\_resource\_slot\_candidate, func\_005C10C0 |
| `func_005C3440` | `game` 005C3440 | 102 | [game_setup_3.c](../../src/game/game_flow/game_setup/game_setup_3.c) | Nothing known yet |
| `func_005BF080` | `game` 005C3890 | 103 | [the other game's C](../../src/game/game_flow/game_setup/game_setup_3.c#L489) | Called by func\_005BDC80 |
| `func_005BEBF0` | `game` 005BEBF0 | 105 | [game_setup.c](../../src/game/game_flow/game_setup/game_setup.c) | Called by reset\_pools\_initialize\_roster\_and\_session\_actor\_flags\_candidate |
| `func_005C2350` | `game` 005C2350 | 106 | [game_setup_3.c](../../src/game/game_flow/game_setup/game_setup_3.c) | Called by func\_005CF640. Calls Msg\_ShowNext, hide\_roster\_and\_teardown\_room\_resources\_by\_transition\_flags\_candidate, func\_005C1F60 |
| `func_005D1BA0` | `game` 005D1BA0 | 109 | [room_change_5_f2.c](../../src/game/game_flow/room_change/room_change_5_f2.c) | Called by func\_005D1D60, func\_005D2710, func\_005D2B60. Calls func\_005D1B20, func\_006C8F70 |
| `sequence_eight_phase_scenario_room_destination_resource_transition_candidate_005CF3D0` | `game` 005CF3D0 | 128 | [draft](../../src/game/game_flow/room_change/room_change_4_f2.c#L44) | REWRITE \| 111 words off (140 vs 128) \| confidence high \| next: the original tests the phase with a jump table and gives case 5 and 6 the same increment as two separate stores |
| `func_005D1D50` | `game` 005D2FB0 | 134 | [room_change.c](../../src/game/game_flow/room_change/room_change.c) | Called by func\_005D2050, func\_005D20E0 |
| `func_005D2B60` | `game` 005D2B60 | 136 | [room_change_5_f2.c](../../src/game/game_flow/room_change/room_change_5_f2.c) | Called by update\_scene\_work. Calls func\_005D1BA0, func\_005D1B20, func\_005D2050 |
| `func_005D37A0` | `game` 005D37A0 | 150 | [room_change_5_f2.c](../../src/game/game_flow/room_change/room_change_5_f2.c) | Called by func\_005D3A00. Calls init\_scene\_work, draw\_scene\_backdrop, set\_scenario\_primary\_and\_clear\_three\_subphases\_and\_timer\_candidate |
| `func_00543A60` | `game` 00543A60 | 158 | [flags_and_messages.c](../../src/game/game_flow/flags_and_messages/flags_and_messages.c) | Called by func\_0065CCD0, func\_0065FE20, f2\_func\_006600E0. Calls Zone\_FindDoor, start\_switch\_anim\_1d, FlagWord\_Clear |
| `func_005CEED0` | `game` 005CEED0 | 175 | [room_change_2.c](../../src/game/game_flow/room_change/room_change_2.c) | Called by dispatch\_scenario\_phase. Calls gameplay\_ui\_update\_dispatch, service\_scenario\_gameplay\_workers\_with\_signed\_control\_flag\_and\_late\_phase\_gate\_candidate, read\_signed\_scenario\_gameplay\_gate\_byte |
| `func_006CA7A0` | `game` 006CA7A0 | 178 | [game_flow_7_f2.c](../../src/game/game_flow/game_flow_7_f2.c) | Called by func\_006CA760. Calls Npc\_WalkTo, Char\_GetDistance |
| `func_005C0A40` | `game` 005C0A40 | 181 | [game_setup_2.c](../../src/game/game_flow/game_setup/game_setup_2.c) | Called by func\_005CF640. Calls Msg\_ShowNext, initialize\_temporary\_scene\_actor\_storage\_candidate, hide\_roster\_and\_teardown\_room\_resources\_by\_transition\_flags\_candidate |
| `func_005D3A00` | `game` 005D3A00 | 183 | [room_change_5_f2.c](../../src/game/game_flow/room_change/room_change_5_f2.c) | Called by dispatch\_scenario\_phase. Calls set\_scenario\_primary\_and\_clear\_three\_subphases\_and\_timer\_candidate, draw\_scene\_backdrop, func\_005D37A0 |
| `func_005C2DA0` | `game` 005C2DA0 | 186 | [game_setup_12_f2.c](../../src/game/game_flow/game_setup/game_setup_12_f2.c) | Nothing known yet |
| `func_005C08C0` | `game` 005C50C0 | 205 | [game_setup.c](../../src/game/game_flow/game_setup/game_setup.c) | Called by func\_005BCD80 |
| `Msg_LoadShown` | `game` 005C1780 | 243 | [the other game's C](../../src/game/game_flow/game_setup/game_setup_3.c#L376) | Load the messages being shown (D\_0048BF60.msgs: file dm&lt;text>&lt;text>&lt;speaker>.bin each) and merge their tables in work memory |
| `func_005C1F60` | `game` 005C1F60 | 252 | [game_setup_3.c](../../src/game/game_flow/game_setup/game_setup_3.c) | Called by func\_005C2350. Calls MsgCam\_UpdateKeys, MsgCam\_UpdateCut, tick\_scene\_countdown\_and\_clear\_completion\_word |
| `func_005C10C0` | `game` 005C10C0 | 258 | [game_setup_2.c](../../src/game/game_flow/game_setup/game_setup_2.c) | Called by func\_005C14D0, func\_005C2350. Calls initialize\_temporary\_scene\_actor\_storage\_candidate, release\_npc\_models\_and\_reload\_range, ... |
| `func_005CF640` | `game` 005CF640 | 264 | [room_change_2.c](../../src/game/game_flow/room_change/room_change_2.c) | Called by dispatch\_scenario\_phase. Calls service\_scenario\_gameplay\_workers\_with\_signed\_control\_flag\_and\_late\_phase\_gate\_candidate, update\_active\_transition\_actors\_in\_fixed\_and\_linked\_sets\_candidate, ... |
| `func_005D2710` | `game` 005D2710 | 274 | [room_change_5_f2.c](../../src/game/game_flow/room_change/room_change_5_f2.c) | Called by update\_scene\_work. Calls Player\_GetVirusPercent, func\_005D1BA0, func\_005D1B20 |
| `reserve_and_allocate_scene_character_instances_candidate` | `game` 005C48F0 | 308 | [draft](../../src/game/game_flow/game_setup/game_setup_12_f2.c#L259) | REWRITE \| 213 words off (185 vs 308) \| confidence high \| next: the original writes the free-character search out four times (the two helpers become inline code) and reserves before configuring in one ... |
| `func_005D3D80` | `game` 005D3D80 | 329 | [room_change_6_f2.c](../../src/game/game_flow/room_change/room_change_6_f2.c) | Called by dispatch\_scenario\_phase. Calls initialize\_scenario\_from\_launch\_record\_and\_room\_zero\_candidate, reset\_pools\_initialize\_roster\_and\_session\_actor\_flags\_candidate, ... |
| `func_005BF950` | `game` 005C4160 | 336 | [game_setup_3.c](../../src/game/game_flow/game_setup/game_setup_3.c) | Called by func\_005BC430. Calls reserve\_and\_allocate\_scene\_character\_instances\_candidate, publish\_actor\_category\_model\_variant\_and\_pose\_dirty\_bytes, ensure\_actor\_model\_resource\_slot\_candidate |
| `func_005CFFF0` | `game` 005CFFF0 | 427 | [room_change.c](../../src/game/game_flow/room_change/room_change.c) | Called by dispatch\_scenario\_phase. Calls set\_scenario\_primary\_and\_clear\_three\_subphases\_and\_timer\_candidate, func\_005D06A0 |
| `func_005D06A0` | `game` 005D06A0 | 485 | [room_change.c](../../src/game/game_flow/room_change/room_change.c) | Called by func\_005CFFF0. Calls set\_scenario\_primary\_and\_clear\_three\_subphases\_and\_timer\_candidate, func\_005CEB60, func\_005CEBF0 |
| `func_005D1D60` | `game` 005D1D60 | 620 | [room_change_5_f2.c](../../src/game/game_flow/room_change/room_change_5_f2.c) | Called by update\_scene\_work. Calls func\_005D1BA0, func\_005D1B20, func\_005D20E0 |
| `func_005D0FE0` | `game` 005D0FE0 | 705 | [room_change_5_f2.c](../../src/game/game_flow/room_change/room_change_5_f2.c) | Called by func\_005D37A0. Calls func\_005D2170 |
| `func_0034F0B0` | `submain` 0034F0B0 | 815 | [records.c](../../src/game/game_flow/records.c) | Calls get\_session\_mode\_byte, can\_show\_player, func\_003501F0 |

## Game: items

Items in the room and in the inventory.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `rebind_resource_instance_content_and_indexed_blocks_candidate` | `game` 00565350 | 33 | [room_items_f2.c](../../src/game/items/room_items/room_items_f2.c) | As in the other game: Points an item's thing at an item id: its update function and its bone matrices from the room's model |
| `func_0061FFC0` | `game` 0061FFC0 | 57 | [draft](../../src/game/items/items_f2.c#L91) | Handles an item pickup by the kind of the item (the half word at 0x3967D6 + 0x3C a row): kind 0x193 runs func\_00601CC0, kind 0xA0 also marks the local player, and the kinds 0x2CF4, 0x2B02 and 0x3201 ... |
| `allocate_resource_instance_with_delayed_update_callback_candidate` | `game` 005650F0 | 73 | [room_items.c](../../src/game/items/room_items/room_items.c) | As in the other game: Starts an item thing for model id with a delayed update, its animation frame halved at the game's slow speed |
| `func_00566280` | `game` 00566280 | 73 | [room_items.c](../../src/game/items/room_items/room_items.c) | Called by Item\_ReloadRoom. Calls Char\_GetItemRoom, ItemSlot\_New, Char\_AddItem |
| `func_00586650` | `game` 00586650 | 84 | [inventory_10_f2.c](../../src/game/items/inventory/inventory_10_f2.c) | Called by func\_0065DE20. Calls ItemSlot\_TypeInfo, func\_00584800, func\_00586F60 |
| `func_00567390` | `game` 00567390 | 98 | [room_items_4_f2.c](../../src/game/items/room_items/room_items_4_f2.c) | Calls test\_resource\_contact\_actor\_selector\_and\_expected\_boolean\_candidate, request\_mode0\_spk\_text\_with\_explicit\_lifetime\_priority\_and\_zero\_delay, Item\_CanTake |
| `func_0057D270` | `game` 0057D270 | 100 | [items_f2.c](../../src/game/items/items_f2.c) | Called by func\_0054C600 |
| `func_00586DD0` | `game` 00586DD0 | 100 | [inventory_12_f2.c](../../src/game/items/inventory/inventory_12_f2.c) | Called by apply\_owned\_resource\_effect\_by\_exact\_template\_mask\_candidate. Calls Char\_FindItemSlot, func\_0058AC30, func\_0058A4D0 |
| `func_005C5B60` | `game` 005C5B60 | 106 | [item_actions.c](../../src/game/items/item_actions/item_actions.c) | Called by func\_005C6DD0. Calls apply\_owned\_resource\_effect\_by\_exact\_template\_mask\_candidate, Char\_TouchZones, copy\_fixed\_scene\_text\_and\_set\_clock\_scaled\_counter\_candidate |
| `func_00566E60` | `game` 00566E60 | 109 | [room_items_6_f2.c](../../src/game/items/room_items/room_items_6_f2.c) | Called by update\_resource\_instance\_list\_and\_conditional\_followup\_candidate. Calls f2\_func\_0058AA70, func\_0058A920 |
| `func_005CA610` | `game` 005CA610 | 110 | [item_actions_f2.c](../../src/game/items/item_actions/item_actions_f2.c) | Called by apply\_resource\_pair\_quantity\_operation\_then\_acquire\_or\_detach\_owner\_candidate, assign\_resource\_owner\_then\_remove\_previous\_owner\_references\_candidate |
| `func_00567520` | `game` 00567520 | 120 | [room_items_4_f2.c](../../src/game/items/room_items/room_items_4_f2.c) | Called by func\_006900C0. Calls ItemSlot\_PutAway, release\_marked\_instance, func\_00651300 |
| `func_0057D080` | `game` 0057D080 | 122 | [items_f2.c](../../src/game/items/items_f2.c) | Called by func\_0054C600 |
| `func_005663B0` | `game` 005663B0 | 129 | [room_items.c](../../src/game/items/room_items/room_items.c) | Called by func\_00567520. Calls spawn\_random\_resource\_periodic\_effect\_and\_update\_packed\_cycle\_candidate |
| `append_eligible_owned_resources_and_regroup_auxiliary_list_candidate` | `game` 0058ACC0 | 153 | [inventory_8_f2.c](../../src/game/items/inventory/inventory_8_f2.c) | Its name says: append eligible owned resources and regroup auxiliary list |
| `func_0058B360` | `game` 0058B360 | 166 | [inventory_10_f2.c](../../src/game/items/inventory/inventory_10_f2.c) | Called by Item\_Combine |
| `sequence_selected_resource_disassociation_request_reply_and_action_two_five_candidate` | `game` 005C7F30 | 187 | [item_actions.c](../../src/game/items/item_actions/item_actions.c) | Its name says: sequence selected resource disassociation request reply and action two five |
| `apply_resource_pair_quantity_operation_then_acquire_or_detach_owner_candidate` | `game` 005C8BB0 | 196 | [draft](../../src/game/items/item_actions/item_actions_5.c#L158) | Combines the room item `item` with the carried item `held`. `mode` 0 is our own character's request and 1 another player's |
| `func_005C6DD0` | `game` 005C6DD0 | 211 | [item_actions_4.c](../../src/game/items/item_actions/item_actions_4.c) | Called by func\_005C8220. Calls ItemSlot\_TestFlags, test\_actor\_flags\_and\_mode\_specific\_resource\_action\_blocking\_candidate, Char\_GetLinked |
| `swap_owned_resource_contents_with_peer_claims_and_authority_reporting_candidate` | `game` 005C9280 | 249 | [item_actions_7.c](../../src/game/items/item_actions/item_actions_7.c) | Its name says: swap owned resource contents with peer claims and authority reporting |
| `func_005C8600` | `game` 005C8600 | 253 | [item_actions.c](../../src/game/items/item_actions/item_actions.c) | Called by func\_00641F50, func\_006441B0. Calls publish\_unowned\_item\_position, Item\_TakeConfirmed, clear\_actor\_action\_latches\_and\_send\_compact\_sequenced\_event\_candidate |
| `test_actor_inventory_resource_predicate_by_selector_candidate` | `game` 00589C10 | 320 | [inventory_5.c](../../src/game/items/inventory/inventory_5.c) | Its name says: test actor inventory resource predicate by selector |
| `consume_actor_content_one_nine_eight_with_parameterized_instance_paths_candidate` | `game` 005C9CE0 | 323 | [item_actions_f2.c](../../src/game/items/item_actions/item_actions_f2.c) | Its name says: consume actor content one nine eight with parameterized instance paths |
| `func_005C79B0` | `game` 005C79B0 | 329 | [item_actions_6.c](../../src/game/items/item_actions/item_actions_6.c) | Calls Item\_GetCombineKind, Char\_SaveStart, serialize\_actor\_state\_message\_candidate |
| `func_005C9740` | `game` 005C9740 | 359 | [item_actions_f2.c](../../src/game/items/item_actions/item_actions_f2.c) | Called by Char\_StepUseItem, func\_0065DE20. Calls Char\_TakeOutItem, Char\_GetHeldWeaponKind, Char\_TidyItems |
| `func_005C72C0` | `game` 005C72C0 | 444 | [item_actions_6.c](../../src/game/items/item_actions/item_actions_6.c) | Called by func\_005C79B0, func\_0063D070. Calls ItemSlot\_GetInfo, ItemSlot\_TestFlags, test\_actor\_flags\_and\_mode\_specific\_resource\_action\_blocking\_candidate |

## Game: not sorted yet

Code whose place nobody has worked out yet.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_00543040` | `game` 00543040 | 2 | a new file | Nothing known yet |
| `copy_packed_three_span_scene_parameter` | `game` 00563C90 | 35 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_3.c#L914) | Copies block src's tables to dst and points out at them |
| `func_0059BF30` | `game` 0059BF30 | 35 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_31_f2.c#L1026) | REG-ONLY, 13 words, 9 attempts: z and who swap saved registers (s0/s1) |
| `func_00553F40` | `game` 00553F40 | 39 | [not_sorted_yet_17.c](../../src/game/not_sorted_yet/not_sorted_yet_17.c) | Called by Shot\_Update. Calls clear\_pose\_work\_active\_and\_render\_flags\_then\_return\_pool\_record, f2\_func\_005B3E00 |
| `func_00712C60` | `game` 00712C60 | 41 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Calls Job\_Clear, func\_005521C0 |
| `copy_matching_model_component_parameters_into_instance_component_bank_candidate` | `game` 005A4270 | 43 | [not_sorted_yet_6.c](../../src/game/not_sorted_yet/not_sorted_yet_6.c) | As in the other game: Copies the parameters of the model component with the given id into the matching slot of the instance's component bank |
| `func_005B7DE0` | `game` 005B7DE0 | 48 | [not_sorted_yet_30_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c) | Called by func\_005B7C80 |
| `func_005B8020` | `game` 005B8020 | 48 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Called by func\_005B7C80, func\_005B7EA0, func\_005B7F70. Calls Coll\_GetFloorHeight, func\_005B29C0 |
| `func_0070AC80` | `game` 0070AC80 | 48 | [not_sorted_yet_30_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c) | Called by func\_0070A2C0 |
| `func_00714B80` | `game` 00714B80 | 48 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Calls EvFlag\_PutAsOurs, func\_00715040 |
| `func_0058FEA0` | `game` 0058FEA0 | 53 | [not_sorted_yet_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_f2.c) | Calls claim\_timed\_slot, classify\_timed\_claim\_slot\_with\_explicit\_owner\_fallback, request\_mode0\_spk\_text\_with\_explicit\_lifetime\_priority\_and\_zero\_delay |
| `func_00714230` | `game` 00714230 | 55 | [not_sorted_yet_33_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_33_f2.c) | Calls publish\_actor\_pending\_interaction\_code\_candidate |
| `func_0058FD90` | `game` 0058FD90 | 56 | [not_sorted_yet_30_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c) | Calls request\_or\_release\_timed\_claim\_slot\_using\_local\_session\_owner, publish\_actor\_pending\_interaction\_code\_candidate |
| `func_00590440` | `game` 00590440 | 56 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Calls set\_callback\_cancel\_phase, publish\_actor\_pending\_interaction\_code\_candidate, set\_bounded\_byte\_bank\_flag |
| `func_005B7A30` | `game` 005B7A30 | 56 | [not_sorted_yet_30_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c) | Called by func\_005B7920, func\_005B80E0. Calls S16\_ClampAbs, tick\_actor\_animation\_tracks\_candidate, activate\_actor\_animation\_track\_banks |
| `func_005B8FD0` | `game` 005B8FD0 | 56 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Calls activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate, func\_005B9FC0 |
| `func_005B9FC0` | `game` 005B9FC0 | 56 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_41_f2.c#L217) | OTHER, 4 words: the original sets a dead v0 = 5 on the path for any action but 0 and 1 (52 against 56 words); no source form tried kept it |
| `func_006B3710` | `game` 006B3710 | 56 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Called by func\_006B3030. Calls Coll\_IsBlockedOnGrid0 |
| `func_00713FD0` | `game` 00713FD0 | 56 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Called by render\_registered\_timer\_digits\_or\_pulsing\_status\_glyph\_candidate, func\_00713EE0. Calls func\_007140B0 |
| `func_005B3D10` | `game` 005B3D10 | 57 | [not_sorted_yet_35_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_35_f2.c) | Called by MotEvent\_Effect. Calls create\_render\_work\_for\_resolved\_resource\_candidate |
| `func_005AF1F0` | `game` 005AF1F0 | 58 | [not_sorted_yet_14.c](../../src/game/not_sorted_yet/not_sorted_yet_14.c) | Called by dispatch\_actor\_contact\_effect\_type\_to\_bounded\_emission\_helpers\_candidate. Calls create\_render\_work\_for\_resolved\_resource\_candidate, select\_render\_work\_resource\_variant\_candidate, ... |
| `func_00713EE0` | `game` 00713EE0 | 59 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Calls Job\_Clear, PlayerFlag\_Put, func\_00713FD0 |
| `func_0059BFC0` | `game` 0059BFC0 | 60 | [not_sorted_yet_5.c](../../src/game/not_sorted_yet/not_sorted_yet_5.c) | Calls choose\_forward\_xz\_rectangle\_exit\_side\_and\_inset\_target\_candidate, func\_0068ACB0 |
| `func_005B84D0` | `game` 005B84D0 | 61 | [not_sorted_yet_30_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, activate\_actor\_animation\_track\_banks, func\_005B9FC0 |
| `func_005511F0` | `game` 005511F0 | 62 | [not_sorted_yet_31_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_31_f2.c) | Called by func\_00551050. Calls Thing\_GetHeldObject, clear\_class\_zero\_actor\_d2c\_word\_candidate, apply\_actor\_damage\_and\_classify\_authorized\_death\_or\_accumulated\_response\_candidate |
| `func_005A5520` | `game` 005A5520 | 62 | [not_sorted_yet_6.c](../../src/game/not_sorted_yet/not_sorted_yet_6.c) | Called by func\_0061A7E0, func\_0061BC80. Calls Char\_UnpackMotionRef, Char\_GetMotionSet, initialize\_actor\_animation\_channel\_in\_selected\_node\_bank\_candidate |
| `func_005B96A0` | `game` 005B96A0 | 62 | [not_sorted_yet_35_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_35_f2.c) | Calls activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate, func\_005B9FC0 |
| `func_005B0270` | `game` 005B0270 | 63 | [not_sorted_yet_2.c](../../src/game/not_sorted_yet/not_sorted_yet_2.c) | Called by func\_00561D50. Calls create\_child\_render\_work\_and\_optional\_parent\_matrix\_candidate |
| `func_0070AB80` | `game` 0070AB80 | 64 | [not_sorted_yet_30_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c) | Called by func\_0070A0A0 |
| `f2_func_005B92F0` | `game` 005B92F0 | 65 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Calls activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate, func\_005B9FC0 |
| `func_00545300` | `game` 00545300 | 66 | [not_sorted_yet_3.c](../../src/game/not_sorted_yet/not_sorted_yet_3.c) | Called by func\_00545060 |
| `func_005BD6C0` | `game` 005BD6C0 | 68 | [not_sorted_yet_30_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c) | Called by MotEvent\_Effect. Calls create\_render\_work\_for\_resolved\_resource\_candidate, select\_render\_work\_resource\_variant\_candidate, resolve\_global\_scene\_track\_header\_and\_relative\_group\_pointer |
| `func_00712B50` | `game` 00712B50 | 68 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Calls Zone\_Contains |
| `func_0058F440` | `game` 0058F440 | 69 | [not_sorted_yet_11.c](../../src/game/not_sorted_yet/not_sorted_yet_11.c) | Called by render\_registered\_timer\_digits\_or\_pulsing\_status\_glyph\_candidate |
| `func_005901D0` | `game` 005901D0 | 69 | [not_sorted_yet_3.c](../../src/game/not_sorted_yet/not_sorted_yet_3.c) | Calls PlayerFlag\_Put, request\_or\_release\_timed\_claim\_slot\_using\_local\_session\_owner, Job\_Clear |
| `collision_proxy_publish_room_grid_contact_after_facing_admission_candidate` | `game` 0059BE10 | 69 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c#L526) | REWRITE \| 33 words off (71 vs 69) \| confidence high \| next: the original reads the facing constant into the stack with an 8-byte move then a word; keep the object pointer in s2 |
| `offset_effect_position_from_actor_or_model_node_candidate` | `game` 005BDED0 | 70 | [not_sorted_yet_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_f2.c) | Its name says: offset effect position from actor or model node |
| `emit_child_resources66_67_from_work_matrix_and_surface_height_candidate` | `game` 0054EAC0 | 72 | [not_sorted_yet_33_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_33_f2.c) | Its name says: emit child resources66 67 from work matrix and surface height |
| `func_0070B920` | `game` 0070B920 | 73 | [not_sorted_yet_35_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_35_f2.c) | Calls Thing\_PickTarget, func\_00604750 |
| `func_00579560` | `game` 00579560 | 74 | [not_sorted_yet_15.c](../../src/game/not_sorted_yet/not_sorted_yet_15.c) | Calls Thing\_UpdateTargetDistance, Thing\_GetTargetAngle, decrement\_actor\_c2e\_timer |
| `func_0058F560` | `game` 0058F560 | 74 | [not_sorted_yet_11.c](../../src/game/not_sorted_yet/not_sorted_yet_11.c) | Called by render\_registered\_timer\_digits\_or\_pulsing\_status\_glyph\_candidate |
| `is_motion_resource_node_layout_compatible_candidate` | `game` 005A3B10 | 74 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Its name says: is motion resource node layout compatible |
| `func_0070A140` | `game` 0070A140 | 75 | [not_sorted_yet_37_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_37_f2.c) | Nothing known yet |
| `func_00590010` | `game` 00590010 | 76 | [not_sorted_yet_30_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c) | Called by func\_00590380. Calls publish\_actor\_pending\_interaction\_code\_candidate, request\_mode0\_spk\_text\_with\_explicit\_lifetime\_priority\_and\_zero\_delay, PlayerFlag\_Put |
| `f2_func_0057C0F0` | `game` 0057C0F0 | 78 | [not_sorted_yet_3.c](../../src/game/not_sorted_yet/not_sorted_yet_3.c) | Called by func\_006F23F0. Calls encode\_float\_xyz, func\_0057D4E0 |
| `Npc_WayStand` | `game` 005929D0 | 78 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_5.c#L1116) | Way 0 (standing about): after two frames, a character not busy with something (actions 3-5, 7) goes back to standing |
| `func_005BCAF0` | `game` 005BCAF0 | 79 | [not_sorted_yet_41_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_41_f2.c) | Called by func\_005BA620 |
| `func_005BD7D0` | `game` 005BD7D0 | 79 | [not_sorted_yet_30_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c) | Calls rotate\_vector\_by\_low16\_turn\_angle\_about\_y\_candidate, advance\_room\_gated\_effect\_channels\_and\_countdown\_by\_two\_candidate |
| `func_005A4AB0` | `game` 005A4AB0 | 80 | [not_sorted_yet_6.c](../../src/game/not_sorted_yet/not_sorted_yet_6.c) | Called by Char\_StartMotion. Calls or\_primary\_animation\_track\_flags\_82, Char\_StartMotionRef |
| `func_005BCD40` | `game` 005BCD40 | 81 | [not_sorted_yet_30_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c) | Called by refresh\_variant\_f\_contact\_and\_priority\_target\_returning\_boolean\_candidate. Calls Char\_IsOutOfGame |
| `func_005A8F20` | `game` 005A8F20 | 83 | [not_sorted_yet_21.c](../../src/game/not_sorted_yet/not_sorted_yet_21.c) | Calls func\_00680CA0, func\_0068E550, func\_005436F0 |
| `func_005BA620` | `game` 005BA620 | 83 | [not_sorted_yet_30_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c) | Calls Thing\_UpdateTargetDistance, Thing\_GetTargetAngle, conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate |
| `func_00712A00` | `game` 00712A00 | 83 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Calls Job\_Clear, func\_005521C0 |
| `func_005A7B90` | `game` 005A7B90 | 85 | [not_sorted_yet_31_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_31_f2.c) | Called by func\_00651A50. Calls dispatch\_actor\_category\_cleanup\_candidate, advance\_and\_evaluate\_actor\_animation\_channel\_in\_bank\_candidate, blend\_actor\_primary\_and\_secondary\_channel\_nodes\_candidate |
| `func_005BC990` | `game` 005BC990 | 85 | [not_sorted_yet_41_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_41_f2.c) | Called by func\_005BA620. Calls Thing\_GetHeldObject, clear\_class\_zero\_actor\_d2c\_word\_candidate, apply\_actor\_damage\_and\_classify\_authorized\_death\_or\_accumulated\_response\_candidate |
| `func_0059F2C0` | `game` 0059F2C0 | 86 | [not_sorted_yet_37_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_37_f2.c) | Called by func\_0059CC00. Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_animation\_track\_flags\_82 |
| `func_005521C0` | `game` 005521C0 | 87 | [not_sorted_yet_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_f2.c) | Called by f2\_func\_005521B0, func\_0058AB30, func\_006B5120. Calls attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet, func\_00551E30 |
| `func_005B7C80` | `game` 005B7C80 | 87 | [not_sorted_yet_30_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c) | Called by func\_005B7920, func\_005B80E0. Calls tick\_actor\_animation\_tracks\_candidate, test\_entity\_reference\_descriptor\_resolves\_to\_object\_candidate, activate\_actor\_animation\_track\_banks |
| `func_005B8B20` | `game` 005B8B20 | 88 | [not_sorted_yet_35_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_35_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, func\_005B9FC0, func\_005B9AF0 |
| `select_admitted_response_motion_avoiding_previous_candidate_from_direction_and_impact_class` | `game` 005A6EE0 | 89 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_13.c#L464) | Its name says: select admitted response motion avoiding previous candidate from direction and impact class |
| `func_005AE980` | `game` 005B17A0 | 89 | [not_sorted_yet_5.c](../../src/game/not_sorted_yet/not_sorted_yet_5.c) | Called by func\_005AE8E0. Calls create\_render\_work\_for\_resolved\_resource\_candidate, select\_render\_work\_resource\_variant\_candidate |
| `func_005AA550` | `game` 005AA550 | 90 | [not_sorted_yet_2.c](../../src/game/not_sorted_yet/not_sorted_yet_2.c) | Calls RoomLight\_SetCurrent, func\_005436F0 |
| `dispatch_class_zero_owner_contact_effect_basis_by_scene_event_candidate` | `game` 005AF510 | 90 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c#L577) | REWRITE \| 59 words off (91 vs 90) \| confidence high \| next: the original stores the up vector and the cleared matrix translation as raw words (sw $zero); set them through s32 views |
| `func_005B7B10` | `game` 005B7B10 | 90 | [not_sorted_yet_30_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c) | Called by func\_005B7920, func\_005B80E0. Calls tick\_actor\_animation\_tracks\_candidate, activate\_actor\_animation\_track\_banks, attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet |
| `func_0054DF80` | `game` 0054DF80 | 91 | [not_sorted_yet_35_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_35_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, start\_actor\_ce8\_highbyte\_increase |
| `func_0055F580` | `game` 00563450 | 91 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | As in the other game: Sets up a spinning particle: random spin speeds, a delay of 5, and a random drift direction and push |
| `func_005A33A0` | `game` 005A33A0 | 92 | [not_sorted_yet_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_f2.c) | Called by func\_0059D250. Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_animation\_track\_flags\_82 |
| `f2_func_00552030` | `game` 00552030 | 93 | [not_sorted_yet_6.c](../../src/game/not_sorted_yet/not_sorted_yet_6.c) | Called by func\_0066B020. Calls func\_00551E30 |
| `func_0070B4E0` | `game` 0070B4E0 | 93 | [not_sorted_yet_35_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_35_f2.c) | Calls Thing\_UpdateTargetRelation, conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate, build\_rotated\_actor\_displacement\_candidate\_0062CA30 |
| `func_00583B20` | `game` 00583B20 | 94 | [not_sorted_yet_30_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c) | Calls Thing\_UpdateTargetDistance, Thing\_GetTargetAngle, apply\_related\_actor\_damage\_and\_choose\_reaction\_action\_candidate |
| `func_0059EA10` | `game` 0059EA10 | 94 | [not_sorted_yet_37_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_37_f2.c) | Called by func\_0059CC00. Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_animation\_track\_flags\_82 |
| `func_005B7020` | `game` 005B7020 | 94 | [not_sorted_yet_39_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_39_f2.c) | Calls activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate, func\_005B9FC0 |
| `record_contact_actor_identity_pairs_and_increment_related_response_serial_candidate` | `game` 00548FE0 | 95 | [not_sorted_yet_5.c](../../src/game/not_sorted_yet/not_sorted_yet_5.c) | Its name says: record contact actor identity pairs and increment related response serial |
| `func_006F1DD0` | `game` 006F1DD0 | 95 | [not_sorted_yet_30_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c) | Called by func\_006F0950. Calls Thing\_GetHeldObject, clear\_class\_zero\_actor\_d2c\_word\_candidate, apply\_actor\_damage\_and\_classify\_authorized\_death\_or\_accumulated\_response\_candidate |
| `func_005B7750` | `game` 005B7750 | 97 | [not_sorted_yet_39_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_39_f2.c) | Calls activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate, func\_005B9FC0 |
| `construct_actor_bone_offset_resource65_with_callback57fd50_candidate` | `game` 0054E930 | 98 | [not_sorted_yet_33_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_33_f2.c) | Its name says: construct actor bone offset resource65 with callback57fd50 |
| `emit_periodic_random_resource_effect_at_owner_joint_during_motion_d0_candidate` | `game` 005A9D70 | 98 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Its name says: emit periodic random resource effect at owner joint during motion d0 |
| `func_005AFE00` | `game` 005AFE00 | 98 | [not_sorted_yet_2.c](../../src/game/not_sorted_yet/not_sorted_yet_2.c) | Called by Zone\_RunPeriodicEffect. Calls create\_child\_render\_work\_and\_optional\_parent\_matrix\_candidate, set\_render\_work\_and\_children\_three\_float\_parameter\_override\_candidate |
| `func_006B3580` | `game` 006B3580 | 98 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Called by func\_006B2F50. Calls test\_actor\_room\_owner\_authority\_when\_session\_submode\_requires\_it\_candidate, Coll\_IsBlockedOnGrid0 |
| `func_006E6180` | `game` 006E6180 | 98 | [not_sorted_yet_11.c](../../src/game/not_sorted_yet/not_sorted_yet_11.c) | Calls Job\_Clear |
| `func_00550EC0` | `game` 00550EC0 | 99 | [not_sorted_yet_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_f2.c) | Calls EvFlag\_PutAsOurs |
| `func_005B6340` | `game` 005B6340 | 99 | [not_sorted_yet_33_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_33_f2.c) | Calls activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate, rotate\_variant\_e\_followup\_state\_using\_category\_cycle\_candidate |
| `find_segment_contact_point_against_sphere_radius_candidate` | `game` 00549BC0 | 100 | [not_sorted_yet_5.c](../../src/game/not_sorted_yet/not_sorted_yet_5.c) | Its name says: find segment contact point against sphere radius |
| `func_005524F0` | `game` 00551EA0 | 100 | [not_sorted_yet_6.c](../../src/game/not_sorted_yet/not_sorted_yet_6.c) | As in the other game: Creates a shot of weapon `item` for an actor in the current room, flying by the given matrix, position and angles for 180 frames |
| `func_00579690` | `game` 00579690 | 100 | [not_sorted_yet_15.c](../../src/game/not_sorted_yet/not_sorted_yet_15.c) | Calls func\_0057A4D0, func\_0057A730 |
| `send_type3a_record_state_auxiliary_position_event_candidate` | `game` 0057BB60 | 100 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Its name says: send type3a record state auxiliary position event |
| `f2_func_005B6D10` | `game` 005B6D10 | 100 | [not_sorted_yet_39_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_39_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, Coll\_GetFloorHeight, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks |
| `func_005B8710` | `game` 005B8710 | 100 | [not_sorted_yet_35_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_35_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, activate\_actor\_animation\_track\_banks, func\_005B9FC0 |
| `func_0059BC30` | `game` 0059BC30 | 101 | [not_sorted_yet_30_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c) | Calls clear\_gameplay\_ui\_owner\_gate\_and\_close\_candidate, random\_content\_value\_by\_difficulty, request\_mode2\_spk\_text |
| `func_005A00B0` | `game` 005A00B0 | 101 | [not_sorted_yet_42_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_42_f2.c) | Called by func\_0059CC00. Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_Get |
| `func_00709660` | `game` 00709660 | 101 | [not_sorted_yet_33_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_33_f2.c) | Calls func\_00709C60 |
| `func_00550CF0` | `game` 0054FD40 | 103 | [not_sorted_yet_31_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_31_f2.c) | Called by dispatch\_interaction\_update\_mode\_zero\_through\_five\_adapter\_candidate |
| `func_0054E0F0` | `game` 0054E0F0 | 104 | [not_sorted_yet_35_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_35_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `func_0057B590` | `game` 0057B590 | 104 | [not_sorted_yet_9.c](../../src/game/not_sorted_yet/not_sorted_yet_9.c) | Called by func\_005DA620. Calls sample\_first\_route\_point\_with\_unrestricted\_following\_node\_candidate, encode\_float\_xyz, publish\_shared\_record\_message |
| `func_005B5760` | `game` 005B5760 | 104 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Calls Thing\_UpdateTargetRelation, decrement\_actor\_c2e\_timer, conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate |
| `func_0070A9D0` | `game` 0070A9D0 | 104 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Calls select\_all\_track\_motion\_from\_actor\_bank51c\_adapter\_candidate\_0055E740, read\_category\_resource\_float\_at\_bba\_index |
| `func_00714C40` | `game` 00714C40 | 104 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Calls Job\_Clear, EvFlag\_PutAsOurs, func\_006333B0 |
| `func_00550F10` | `game` 0054FF60 | 105 | [not_sorted_yet_8.c](../../src/game/not_sorted_yet/not_sorted_yet_8.c) | Called by transition\_substates\_0f\_10\_34\_from\_selector\_gates\_candidate, func\_00641A80, func\_00641C10. Calls func\_00550E90 |
| `func_0054CF20` | `game` 0054CF20 | 109 | [not_sorted_yet_13.c](../../src/game/not_sorted_yet/not_sorted_yet_13.c) | Calls func\_005436F0 |
| `launch_owner_state_dependent_pose_work_then_release_below_floor` | `game` 00553CE0 | 109 | [not_sorted_yet_12.c](../../src/game/not_sorted_yet/not_sorted_yet_12.c) | Its name says: launch owner state dependent pose work then release below floor |
| `edit_selected_halfword_digit_with_wrapping_and_four_column_cursor_candidate` | `game` 006DFD40 | 109 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_3.c#L1340) | Up and down change the digit under the cursor (0 to `max`, wrapping), left and right move it, circle moves the screen on and triangle puts it back to step `back`; then draws the code under message ... |
| `func_006FA6E0` | `game` 006FA6E0 | 109 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Called by func\_006FA250, func\_006FCCF0. Calls display\_indexed\_task\_message\_without\_extra\_parameter\_candidate, display\_at\_most\_two\_resource\_pointer\_lines\_at\_coordinates\_candidate, func\_006FA8A0 |
| `func_0057E750` | `game` 0057E750 | 110 | [not_sorted_yet_31_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_31_f2.c) | Calls Thing\_UpdateTargetDistance, Thing\_GetTargetAngle, decrement\_actor\_c2e\_timer |
| `follow_resource_instance_from_normalized_actor_joint_basis_and_scaled_offset_candidate` | `game` 005A9900 | 111 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Its name says: follow resource instance from normalized actor joint basis and scaled offset |
| `func_00547F50` | `game` 00547910 | 112 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Calls build\_render\_work\_matrix\_from\_short\_angles\_and\_position\_candidate |
| `func_00555740` | `game` 00555740 | 112 | [not_sorted_yet_3.c](../../src/game/not_sorted_yet/not_sorted_yet_3.c) | Called by func\_00554C20. Calls Char\_CheckZonesAndIdle, Char\_SaveStart, apply\_ordered\_action\_two\_control\_resource\_target\_and\_repeat\_timing\_policy |
| `emit_bounded_jittered_effect7b_burst_with_mode_selected_delay_candidate` | `game` 00547C60 | 113 | [not_sorted_yet_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_f2.c) | Its name says: emit bounded jittered effect7b burst with mode selected delay |
| `func_005A7CF0` | `game` 005A7CF0 | 113 | [not_sorted_yet_31_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_31_f2.c) | Called by func\_00651A50. Calls Char\_GetMotionRef, func\_005A5000 |
| `tick_signed_byte_counter_and_emit_actor_node_effect69_candidate` | `game` 005B0370 | 113 | [not_sorted_yet_2.c](../../src/game/not_sorted_yet/not_sorted_yet_2.c) | Its name says: tick signed byte counter and emit actor node effect69 |
| `interpolate_paired_model_node_y_offsets_when_actor_special_mode_is_enabled_candidate` | `game` 005A6B00 | 114 | [not_sorted_yet_5.c](../../src/game/not_sorted_yet/not_sorted_yet_5.c) | Its name says: interpolate paired model node y offsets when actor special mode is enabled |
| `func_005AAB90` | `game` 005AAB90 | 114 | [not_sorted_yet_4.c](../../src/game/not_sorted_yet/not_sorted_yet_4.c) | Calls func\_005436F0 |
| `update_actor_record_position_from_resolved_interaction_descriptor_candidate` | `game` 0057B3C0 | 115 | [not_sorted_yet_9.c](../../src/game/not_sorted_yet/not_sorted_yet_9.c) | Its name says: update actor record position from resolved interaction descriptor |
| `func_00544E90` | `game` 00544E90 | 116 | [not_sorted_yet_3.c](../../src/game/not_sorted_yet/not_sorted_yet_3.c) | Called by func\_00545060, func\_005AF2E0. Calls create\_render\_work\_for\_resolved\_resource\_candidate, select\_render\_work\_resource\_variant\_candidate, ... |
| `initialize_and_tick_action_four_terminal_motion_1043_or_1044_candidate` | `game` 005A2930 | 116 | [not_sorted_yet_42_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_42_f2.c) | Its name says: initialize and tick action four terminal motion 1043 or 1044 |
| `func_005A7F90` | `game` 005A94C0 | 116 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Calls func\_005436F0 |
| `func_00714DE0` | `game` 00714DE0 | 117 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Calls create\_callback\_task, resolve\_resource\_byte\_id\_table32, Job\_Clear |
| `func_0054C600` | `game` 0054C600 | 118 | [not_sorted_yet_5.c](../../src/game/not_sorted_yet/not_sorted_yet_5.c) | Called by func\_0054A040, func\_0054A860, func\_0054ADF0. Calls Coll\_GetPairKind, func\_0063C390, func\_0057CE40 |
| `func_005BBE30` | `game` 005BBE30 | 120 | [not_sorted_yet_35_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_35_f2.c) | Calls read\_category\_resource\_float\_at\_bba\_index, spawn\_linked\_effects\_72\_73\_74, conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate |
| `func_00561750` | `game` 00561750 | 124 | [not_sorted_yet_2.c](../../src/game/not_sorted_yet/not_sorted_yet_2.c) | Calls func\_00620530 |
| `func_005A7D80` | `game` 005A90C0 | 124 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Called by func\_005A7D30, func\_005A90B0. Calls func\_00680CA0, func\_005436F0 |
| `func_005AB190` | `game` 005AB190 | 124 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Calls func\_005ABAA0, func\_005436F0 |
| `func_005E4B60` | `game` 005E4B60 | 124 | [not_sorted_yet_30_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c) | Calls Thing\_UpdateTargetRelation, decrement\_actor\_c2e\_timer, conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate |
| `func_0054D0E0` | `game` 0054D0E0 | 127 | [not_sorted_yet_13.c](../../src/game/not_sorted_yet/not_sorted_yet_13.c) | Calls func\_005436F0 |
| `func_00551360` | `game` 00551360 | 127 | [not_sorted_yet_31_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_31_f2.c) | Called by func\_005510E0, func\_005511F0. Calls Char\_IsOutOfGame |
| `tick_resource_transition_wait_restore_and_callback_cleanup_candidate` | `game` 0058EC20 | 127 | [not_sorted_yet_30_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c) | Its name says: tick resource transition wait restore and callback cleanup |
| `func_00551560` | `game` 00551560 | 128 | [not_sorted_yet_31_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_31_f2.c) | Called by func\_00551050, func\_005510E0. Calls Coll\_GetFloorHeight, func\_005524F0 |
| `func_005A92B0` | `game` 005A92B0 | 129 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Calls func\_00680CA0, func\_005436F0 |
| `func_005B3430` | `game` 005B3430 | 129 | [not_sorted_yet_30_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c) | Called by func\_005B2C80. Calls create\_render\_work\_for\_resolved\_resource\_candidate |
| `find_nearest_two_sided_triangle_segment_hit_in_record_list_candidate` | `game` 0054B7E0 | 132 | [not_sorted_yet_5.c](../../src/game/not_sorted_yet/not_sorted_yet_5.c) | Its name says: find nearest two sided triangle segment hit in record list |
| `func_006E6F20` | `game` 006E6F20 | 132 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Calls EvFlag\_PutAsOurs, spawn\_effect\_by\_id\_palette\_with\_optional\_vector\_and\_counter\_candidate, Job\_Clear |
| `func_005A7530` | `game` 005A7530 | 133 | [not_sorted_yet_31_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_31_f2.c) | Called by Char\_StepAim, Char\_StepFire, Char\_StepAimMotion. Calls dispatch\_actor\_category\_cleanup\_candidate, advance\_and\_evaluate\_actor\_animation\_channel\_in\_bank\_candidate, ... |
| `func_005AF2E0` | `game` 005AF2E0 | 138 | [not_sorted_yet_14.c](../../src/game/not_sorted_yet/not_sorted_yet_14.c) | Called by func\_00631EE0, func\_006B3030. Calls create\_child\_render\_work\_with\_default\_callback\_tail\_adapter\_candidate, set\_render\_work\_and\_children\_three\_float\_parameter\_override\_candidate, ... |
| `func_005B29C0` | `game` 005B29C0 | 139 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Called by func\_0055B680, func\_005B8020, func\_005B8F80. Calls create\_child\_render\_work\_and\_optional\_parent\_matrix\_candidate, Coll\_GetFloorHeight, ... |
| `func_00548800` | `game` 00548800 | 140 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Calls select\_all\_track\_motion\_from\_actor\_bank51c\_adapter\_candidate\_0055E740, activate\_actor\_animation\_track\_banks, func\_00548D70 |
| `func_005B90B0` | `game` 005B90B0 | 141 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, lookup\_record\_relocation\_descriptor\_by\_two\_keys\_and\_slot\_candidate, func\_006050D0 |
| `func_005B9400` | `game` 005B9400 | 141 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, EvFlag\_PutAsOurs, activate\_actor\_animation\_track\_banks |
| `func_005BA770` | `game` 005BA770 | 141 | [not_sorted_yet_30_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c) | Calls read\_category\_resource\_float\_at\_bba\_index, reset\_variant\_f\_base\_motion\_with\_action4\_special\_case\_candidate, func\_005B7E40 |
| `func_0054B2B0` | `game` 0054B2B0 | 142 | [not_sorted_yet_5.c](../../src/game/not_sorted_yet/not_sorted_yet_5.c) | Called by func\_0054A040, func\_0054A860, func\_0054ADF0 |
| `func_0059D250` | `game` 0059D250 | 142 | [not_sorted_yet_8.c](../../src/game/not_sorted_yet/not_sorted_yet_8.c) | Calls ItemSlot\_PutAway, Char\_DropHeldItems, initialize\_and\_tick\_action\_four\_terminal\_motion\_1043\_or\_1044\_candidate |
| `collision_proxy_set_policy_selected_flag` | `game` 0059A1E0 | 145 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_8.c#L662) | A kind-3 zone stepped in: its sound (and message), for whom it's meant |
| `func_006DF670` | `game` 006DF670 | 145 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Calls publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, PlayerFlag\_Put, publish\_actor\_pending\_interaction\_code\_candidate |
| `tick_FB7_three_explicit_yaw_alignment_and_control_request_completion_candidate` | `game` 005930B0 | 146 | [not_sorted_yet_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_f2.c) | Its name says: tick FB7 three explicit yaw alignment and control request completion |
| `func_00598D10` | `game` 00598D10 | 147 | [not_sorted_yet_8.c](../../src/game/not_sorted_yet/not_sorted_yet_8.c) | Called by func\_005AE690 |
| `func_005A04D0` | `game` 005A04D0 | 147 | [not_sorted_yet_42_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_42_f2.c) | Called by func\_0059CC00. Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_Get |
| `func_00548B10` | `game` 00548B10 | 149 | [not_sorted_yet_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_f2.c) | Calls attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet, tick\_actor\_animation\_tracks\_candidate, func\_00604750 |
| `func_0059F420` | `game` 0059F420 | 149 | [not_sorted_yet_37_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_37_f2.c) | Called by func\_0059CC00. Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_Get |
| `func_005A1770` | `game` 005A1770 | 153 | [not_sorted_yet_42_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_42_f2.c) | Called by func\_0059CC00. Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_Get |
| `func_005AAE20` | `game` 005AAE20 | 155 | [not_sorted_yet_5.c](../../src/game/not_sorted_yet/not_sorted_yet_5.c) | Called by func\_006F8060, func\_006FDDF0, func\_0070B170. Calls func\_00543600 |
| `func_00712790` | `game` 00712790 | 155 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Calls initialize\_confirmation\_selection\_and\_register\_draw\_callback\_candidate, display\_indexed\_task\_message\_and\_two\_confirmation\_strings\_candidate, ... |
| `func_005A8A90` | `game` 005A8A90 | 156 | [not_sorted_yet_2.c](../../src/game/not_sorted_yet/not_sorted_yet_2.c) | Called by apply\_model\_style\_override\_and\_advance\_interaction\_records\_candidate. Calls tick\_scene\_slot\_matrix\_curve\_and\_scheduled\_position\_sound\_candidate, ... |
| `func_005B9C70` | `game` 005B9C70 | 157 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Called by func\_005B5760. Calls Thing\_GetHeldObject, flip\_cached\_target\_bearing\_half\_turn\_and\_return\_signed16\_candidate, clear\_class\_zero\_actor\_d2c\_word\_candidate |
| `func_005AE690` | `game` 005AE690 | 158 | [not_sorted_yet_2.c](../../src/game/not_sorted_yet/not_sorted_yet_2.c) | Called by func\_005AE270. Calls Zone\_ItemAllows, func\_00598D10 |
| `choose_forward_xz_rectangle_exit_side_and_inset_target_candidate` | `game` 0054BC30 | 159 | [not_sorted_yet_5.c](../../src/game/not_sorted_yet/not_sorted_yet_5.c) | Its name says: choose forward xz rectangle exit side and inset target |
| `func_0054D2E0` | `game` 0054D2E0 | 159 | [not_sorted_yet_13.c](../../src/game/not_sorted_yet/not_sorted_yet_13.c) | Calls func\_005436F0 |
| `func_005A0250` | `game` 005A0250 | 160 | [not_sorted_yet_42_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_42_f2.c) | Called by func\_0059CC00. Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_Get |
| `func_005A19E0` | `game` 005A19E0 | 160 | [not_sorted_yet_42_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_42_f2.c) | Called by func\_0059CC00. Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_Get |
| `f2_func_005A2130` | `game` 005A2130 | 160 | [not_sorted_yet_42_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_42_f2.c) | Called by func\_0059CC00. Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_Get |
| `func_005B88A0` | `game` 005B88A0 | 160 | [not_sorted_yet_35_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_35_f2.c) | Calls activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate, func\_005B9FC0 |
| `func_0057E910` | `game` 0057E910 | 161 | [not_sorted_yet_31_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_31_f2.c) | Calls select\_actor\_resume\_motion, construct\_actor\_attached\_type32\_effect\_unless\_definition\_excludes\_candidate, func\_0057D780 |
| `func_005A1EA0` | `game` 005A1EA0 | 161 | [not_sorted_yet_42_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_42_f2.c) | Called by func\_0059CC00. Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_Get |
| `func_005B6590` | `game` 005BBBA0 | 164 | [not_sorted_yet_35_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_35_f2.c) | Calls Thing\_GetPlayerBackAngle, select\_variant\_f\_motion\_or\_tick\_when\_already\_selected\_candidate\_005BCC30, initialize\_variant\_f\_vertical\_flight\_count\_from\_height\_candidate\_005B85F0 |
| `func_00583CA0` | `game` 00583CA0 | 167 | [not_sorted_yet_30_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c) | Calls initialize\_related\_actor\_transition\_counter\_or\_random\_variant\_candidate, initialize\_related\_actor\_default\_or\_action\_four\_motion\_candidate |
| `func_0059E4B0` | `game` 0059E4B0 | 167 | [not_sorted_yet_37_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_37_f2.c) | Called by func\_0059CC00. Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_animation\_track\_flags\_82 |
| `spawn_table_selected_actor_effect_and_position_notification_candidate` | `game` 005AFA00 | 167 | [not_sorted_yet_14.c](../../src/game/not_sorted_yet/not_sorted_yet_14.c) | Its name says: spawn table selected actor effect and position notification |
| `func_00545060` | `game` 00545060 | 168 | [not_sorted_yet_3.c](../../src/game/not_sorted_yet/not_sorted_yet_3.c) | Calls release\_render\_work\_child\_matrix\_records\_candidate, sample\_child\_transform\_into\_matrix\_work\_candidate, func\_00620530 |
| `advance_fifty_unit_pose_projectile_then_select_contact_replacement_and_release` | `game` 00553A30 | 170 | [not_sorted_yet_12.c](../../src/game/not_sorted_yet/not_sorted_yet_12.c) | Its name says: advance fifty unit pose projectile then select contact replacement and release |
| `func_005A8590` | `game` 005A9AC0 | 170 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Calls ItemObj\_New, ItemObj\_Free, f2\_func\_005B3B70 |
| `func_005B36D0` | `game` 005B36D0 | 170 | [not_sorted_yet_30_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c) | Called by func\_0070A2C0, func\_0070CD70. Calls create\_child\_render\_work\_and\_optional\_parent\_matrix\_candidate |
| `func_0059E750` | `game` 0059E750 | 175 | [not_sorted_yet_37_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_37_f2.c) | Called by func\_0059CC00. Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_animation\_track\_flags\_82 |
| `func_0070B660` | `game` 0070B660 | 175 | [not_sorted_yet_35_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_35_f2.c) | Calls EvFlag\_PutAsOurs, func\_0070EBA0, func\_0070FAC0 |
| `func_005AB380` | `game` 005AB380 | 177 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Calls func\_005ABAA0, func\_005436F0 |
| `func_005E4D50` | `game` 005E4D50 | 178 | [not_sorted_yet_30_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c) | Calls func\_005E9C10, func\_005EA0B0, func\_005E94F0 |
| `func_00548520` | `game` 00547EE0 | 179 | [not_sorted_yet_3.c](../../src/game/not_sorted_yet/not_sorted_yet_3.c) | Called by launch\_pose\_arc\_toward\_selected\_actor\_then\_emit\_four\_landing\_children, tick\_upward\_falling\_pose\_work, launch\_owner\_state\_dependent\_pose\_work\_then\_release\_below\_floor. Calls ... |
| `func_005B1210` | `game` 005B1210 | 180 | [not_sorted_yet_16.c](../../src/game/not_sorted_yet/not_sorted_yet_16.c) | Called by func\_005B14E0, func\_006E4290, func\_006FDD90. Calls create\_child\_render\_work\_and\_optional\_parent\_matrix\_candidate, Coll\_GetFloorHeight |
| `spawn_actor_effect_c6_with_random_mode_count_candidate` | `game` 005AFF90 | 181 | [not_sorted_yet_2.c](../../src/game/not_sorted_yet/not_sorted_yet_2.c) | Its name says: spawn actor effect c6 with random mode count |
| `func_0058FA30` | `game` 0058FA30 | 182 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Calls set\_callback\_cancel\_phase, publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, publish\_actor\_pending\_interaction\_code\_candidate |
| `find_segment_sphere_boundary_point_with_additional_admission_margin_candidate` | `game` 00549D50 | 186 | [not_sorted_yet_5.c](../../src/game/not_sorted_yet/not_sorted_yet_5.c) | Its name says: find segment sphere boundary point with additional admission margin |
| `func_005B8C80` | `game` 005B8C80 | 189 | [not_sorted_yet_35_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_35_f2.c) | Calls activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate, Coll\_GetFloorHeight |
| `func_0058E6A0` | `game` 0058E6A0 | 190 | [not_sorted_yet_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_f2.c) | Calls request\_or\_release\_timed\_claim\_slot\_using\_local\_session\_owner, publish\_actor\_pending\_interaction\_code\_candidate, classify\_timed\_claim\_slot\_against\_local |
| `func_005B5900` | `game` 005B5900 | 192 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Calls Char\_FindFloor, Coll\_GetFloorHeight, activate\_actor\_animation\_track\_banks |
| `find_nearest_radius_triangle_contact_in_filtered_record_list_candidate` | `game` 0054BEB0 | 193 | [not_sorted_yet_5.c](../../src/game/not_sorted_yet/not_sorted_yet_5.c) | Its name says: find nearest radius triangle contact in filtered record list |
| `func_005A36D0` | `game` 005A36D0 | 193 | [not_sorted_yet_33_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_33_f2.c) | Called by func\_005A39E0 |
| `func_005549B0` | `game` 005546E0 | 194 | [not_sorted_yet_12.c](../../src/game/not_sorted_yet/not_sorted_yet_12.c) | Calls create\_render\_work\_for\_resolved\_resource\_candidate, sample\_joint\_effect\_children\_and\_advance\_two\_step\_render\_counters, release\_room\_gated\_effect\_resources |
| `func_005B0DC0` | `game` 005B0DC0 | 195 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Called by func\_005B2C80, func\_006FBAE0. Calls create\_render\_work\_for\_resolved\_resource\_candidate, select\_render\_work\_resource\_variant\_candidate |
| `func_005B06E0` | `game` 005B06E0 | 196 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Called by dispatch\_actor\_contact\_effect\_type\_to\_bounded\_emission\_helpers\_candidate. Calls create\_child\_render\_work\_with\_default\_callback\_tail\_adapter\_candidate, ... |
| `func_00556050` | `game` 00556050 | 198 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Called by func\_00554C20. Calls Char\_CheckZonesAndIdle, serialize\_actor\_state\_message\_candidate, EvFlag\_PutAsOurs |
| `func_006FDE40` | `game` 006FDE40 | 202 | [not_sorted_yet_33_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_33_f2.c) | Called by func\_00703AB0. Calls Thing\_GetPlayerDistance, periodically\_spawn\_effect80\_near\_random\_actor\_node\_candidate, decrement\_actor\_c2e\_timer |
| `tick_camera_override_modes_effect_tasks` | `game` 00594BD0 | 204 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_4.c#L616) | Once a frame |
| `Char_GetStrideFrame` | `game` 005A7EC0 | 204 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_5.c#L1358) | The frame a switch to motion (0x2003, 0x2005, 0x2010, 0x2013) starts on, keeping the stride's phase from the current one; else Char\_MapFrameToMotion's |
| `func_00547680` | `game` 00547040 | 207 | [not_sorted_yet_3.c](../../src/game/not_sorted_yet/not_sorted_yet_3.c) | Calls interpolate\_one\_eighteen\_work\_parameters |
| `func_00547AA0` | `game` 00547460 | 208 | [not_sorted_yet_3.c](../../src/game/not_sorted_yet/not_sorted_yet_3.c) | Called by func\_00547A70. Calls sample\_scene\_track\_group\_into\_piece\_scale\_translation\_and\_angle\_channels, sample\_piece\_type\_eleven\_channels\_as\_one\_minus\_value\_over\_sixteen, func\_00547E10 |
| `func_005B8180` | `game` 005B8180 | 209 | [not_sorted_yet_30_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c) | Calls activate\_actor\_animation\_track\_banks, spawn\_actor\_effect\_c6\_with\_random\_mode\_count\_candidate, tick\_actor\_animation\_tracks\_candidate |
| `func_00577870` | `game` 0057C370 | 212 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_9.c#L192) | Runs t's two knockbacks (k, with their strengths in defs) |
| `func_006328D0` | `game` 006328D0 | 216 | [character_common_work.c](../../src/game/not_sorted_yet/character_common_work.c) | Called by Char\_UpdateHeadLook, Player\_SetStickButtons |
| `func_005AB730` | `game` 005AB730 | 220 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Calls func\_005ABAA0, func\_005436F0 |
| `func_00598990` | `game` 00598990 | 221 | [not_sorted_yet_8.c](../../src/game/not_sorted_yet/not_sorted_yet_8.c) | Calls set\_missing\_session\_flag, func\_005440F0 |
| `func_005A11B0` | `game` 005A11B0 | 221 | [not_sorted_yet_42_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_42_f2.c) | Called by func\_0059CC00. Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_Get |
| `spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate` | `game` 005AF680 | 221 | [not_sorted_yet_14.c](../../src/game/not_sorted_yet/not_sorted_yet_14.c) | Its name says: spawn contact style effect group with special resources and mutable position |
| `load_relative_collision_proxy_records_and_type_specific_room_state_candidate` | `game` 005975C0 | 224 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c#L428) | JUMP-TABLE \| 145 words off (213 vs 224) \| confidence high \| next: the original tests the type through a 14-entry jump table whose cases 11 to 13 share one store with case 8; keep the switch dense |
| `func_00714800` | `game` 00714800 | 224 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Calls publish\_actor\_pending\_interaction\_code\_candidate, display\_indexed\_task\_message\_without\_extra\_parameter\_candidate, PlayerFlag\_Put |
| `collision_proxy_consume_query_or_destroy_inventory_content_and_publish_flag_candidate` | `game` 0059A430 | 226 | [not_sorted_yet_8.c](../../src/game/not_sorted_yet/not_sorted_yet_8.c) | Its name says: collision proxy consume query or destroy inventory content and publish flag |
| `func_0054C7E0` | `game` 0054C7E0 | 227 | [not_sorted_yet_5.c](../../src/game/not_sorted_yet/not_sorted_yet_5.c) | Calls func\_005436F0 |
| `func_0054DBF0` | `game` 0054DBF0 | 228 | [not_sorted_yet_35_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_35_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `func_005489B0` | `game` 00548370 | 229 | [not_sorted_yet_4.c](../../src/game/not_sorted_yet/not_sorted_yet_4.c) | Called by func\_00548970. Calls Coll\_GetFloorHeight, request\_actor\_bank\_twelve\_sound\_at\_explicit\_position\_when\_actor\_tags\_present, create\_child\_render\_work\_and\_optional\_parent\_matrix\_candidate |
| `solve_two_link_model_constraint` | `game` 005A5A20 | 239 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_2.c#L1463) | The chain's first bone: aims the two bones at the target (0xAC), bending at the middle by the cosine rule, or straight when it is out of reach; the up vector by mode (0 none, 1 in the parent's frame, ... |
| `spawn_table_counted_directional_type19_effect_burst_candidate` | `game` 005B09F0 | 241 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Its name says: spawn table counted directional type19 effect burst |
| `create_type84_proxy` | `game` 0059C120 | 243 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_8.c#L382) | For a door-like area a (type 0, on model p.w[3]): a new type 0x84 area, the same box in the model's frame with its two corners nearest the model's plane pushed half its depth out and the other two ... |
| `func_0059A800` | `game` 0059A800 | 250 | [not_sorted_yet_8.c](../../src/game/not_sorted_yet/not_sorted_yet_8.c) | Calls Map\_IsLevelShown, Map\_ShowLevel, install\_callback\_record\_in\_mode\_selected\_bank\_without\_clearing\_payload\_candidate |
| `func_005B9E50` | `game` 005BE4A0 | 254 | [not_sorted_yet_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_f2.c) | Calls Coll\_GetFloorHeight, create\_child\_render\_work\_and\_optional\_parent\_matrix\_candidate, func\_00620530 |
| `Char_StartMotion` | `game` 005A4BF0 | 255 | [the other game's C](../../src/game/not_sorted_yet/not_sorted_yet_6.c#L1298) | Starts motion id on o (a and b: the blend and the start frame, it seems) |
| `func_005B1910` | `game` 005B1910 | 259 | [not_sorted_yet_5.c](../../src/game/not_sorted_yet/not_sorted_yet_5.c) | Called by ItemObj\_New, allocate\_resource\_instance\_with\_delayed\_update\_callback\_candidate, func\_00565220. Calls create\_child\_render\_work\_and\_optional\_parent\_matrix\_candidate |
| `func_006DF8C0` | `game` 006DF8C0 | 261 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Calls PlayerFlag\_Put, publish\_actor\_pending\_interaction\_code\_candidate, publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate |
| `func_005AE270` | `game` 005AE270 | 264 | [not_sorted_yet_2.c](../../src/game/not_sorted_yet/not_sorted_yet_2.c) | Called by maintain\_target\_chase\_goal\_with\_periodic\_proxy\_and\_ray\_admission\_candidate, Char\_TouchZones, postprocess\_eight\_actor\_slots\_room\_motion\_state\_and\_authority\_statistics\_candidate. Calls ... |
| `dispatch_actor_contact_effect_type_to_bounded_emission_helpers_candidate` | `game` 005AECD0 | 265 | [not_sorted_yet_3.c](../../src/game/not_sorted_yet/not_sorted_yet_3.c) | Its name says: dispatch actor contact effect type to bounded emission helpers |
| `func_00690E30` | `game` 00690E30 | 266 | [not_sorted_yet_4.c](../../src/game/not_sorted_yet/not_sorted_yet_4.c) | Called by select\_actor\_scene\_matrix\_program\_argument\_preserving\_tail\_adapter\_candidate. Calls find\_first\_byte\_id, bind\_model\_slot\_to\_external\_pose\_and\_copy\_current\_pose |
| `func_006FA250` | `game` 006FA250 | 266 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Calls publish\_actor\_pending\_interaction\_code\_candidate, publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, initialize\_confirmation\_selection\_and\_register\_draw\_callback\_candidate |
| `query_grid_a_radius_contact_with_fixed_two_by_two_neighborhood_candidate` | `game` 0054C1C0 | 271 | [not_sorted_yet_5.c](../../src/game/not_sorted_yet/not_sorted_yet_5.c) | Its name says: query grid a radius contact with fixed two by two neighborhood |
| `func_005A7750` | `game` 005A7750 | 271 | [not_sorted_yet_31_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_31_f2.c) | Called by func\_00651A50. Calls Char\_GetMotionRef, Char\_GetMotionSet, initialize\_actor\_animation\_channel\_in\_selected\_node\_bank\_candidate |
| `func_005510C0` | `game` 00550110 | 272 | [not_sorted_yet_8.c](../../src/game/not_sorted_yet/not_sorted_yet_8.c) | Called by resolve\_interaction\_pose\_through\_two\_id\_banks\_candidate |
| `func_006DF220` | `game` 006DF220 | 275 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Calls publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, initialize\_confirmation\_selection\_and\_register\_draw\_callback\_candidate, ... |
| `func_005508A0` | `game` 0054F8F0 | 276 | [not_sorted_yet_31_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_31_f2.c) | Called by dispatch\_interaction\_update\_mode\_zero\_through\_five\_adapter\_candidate, route\_encoded\_interaction\_id\_to\_kind0\_or\_kind1\_actor\_placement. Calls publish\_actor\_pending\_interaction\_code\_candidate |
| `func_005B22E0` | `game` 005B22E0 | 277 | [not_sorted_yet_6.c](../../src/game/not_sorted_yet/not_sorted_yet_6.c) | Called by dispatch\_actor\_contact\_effect\_type\_to\_bounded\_emission\_helpers\_candidate, emit\_actor\_contact\_effect\_from\_random\_model\_node\_and\_related\_actor\_candidate. Calls ... |
| `construct_two_link_constraint_frames` | `game` 005A5DE0 | 279 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_2.c#L1570) | (angle goes in f12 wherever it is listed; listed third, callers load it first, as the original does) |
| `func_0058E240` | `game` 0058E240 | 280 | [not_sorted_yet_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_f2.c) | Calls publish\_actor\_pending\_interaction\_code\_candidate, request\_or\_release\_timed\_claim\_slot\_using\_local\_session\_owner, classify\_timed\_claim\_slot\_against\_local |
| `collision_proxy_classify_scene_anchor_actor_phase_with_facing_gate_candidate` | `game` 0059ABF0 | 294 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_44_f2.c#L398) | REWRITE \| 206 words off (210 vs 294) \| confidence medium \| next: the original keeps the offset vector choice and the final kind choice as separate branches for each actor type and writes the vectors ... |
| `func_005534E0` | `game` 00552F50 | 299 | [not_sorted_yet_12.c](../../src/game/not_sorted_yet/not_sorted_yet_12.c) | Called by Shot\_Update. Calls attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet, add\_rotated\_local\_velocity\_to\_pose\_work\_xyz, Coll\_GetFloorHeight |
| `func_0054ADF0` | `game` 0054ADF0 | 301 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_44_f2.c#L298) | REWRITE \| 243 words off (145 vs 301) \| confidence high \| next: the original writes the best-hit record out twice; the keep-the-best state is three separate floats (best point) and a distance |
| `func_006B3030` | `game` 006B3030 | 305 | [not_sorted_yet_30_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c) | Calls rotate\_xyz\_by\_three\_packed\_signed16\_angles\_candidate, func\_006B3500, func\_006B3710 |
| `func_005A7050` | `game` 005A7050 | 311 | [not_sorted_yet_31_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_31_f2.c) | Called by Char\_StepAim, Char\_StepFire, Char\_StepAimMotion. Calls Char\_StartMotion, Char\_GetMotionSet, initialize\_actor\_animation\_channel\_in\_selected\_node\_bank\_candidate |
| `update_child_resource65_delay_follow_and_detach_work_candidate` | `game` 0054EBE0 | 312 | [not_sorted_yet_33_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_33_f2.c) | Its name says: update child resource65 delay follow and detach work |
| `func_0054A860` | `game` 0054A860 | 314 | [not_sorted_yet_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_f2.c) | Called by query\_cached\_owner\_point\_sweep\_with\_radius\_against\_actors\_and\_scene\_candidate. Calls find\_segment\_sphere\_boundary\_point\_with\_additional\_admission\_margin\_candidate, ... |
| `func_00553460` | `game` 00553460 | 314 | [not_sorted_yet_17.c](../../src/game/not_sorted_yet/not_sorted_yet_17.c) | Called by Shot\_Update. Calls Coll\_GetFloorHeight, create\_shot, attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet |
| `func_005AD9E0` | `game` 005AD9E0 | 315 | [not_sorted_yet_31_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_31_f2.c) | Called by service\_linked\_contact\_packets\_dispatch. Calls shorten\_segment\_endpoint\_across\_grid\_lists\_and\_global\_list\_copy\_contact\_type\_candidate, ... |
| `select_resource_use_action_from_quantity_class_template_and_character_flags` | `game` 00557160 | 326 | [not_sorted_yet_17.c](../../src/game/not_sorted_yet/not_sorted_yet_17.c) | Its name says: select resource use action from quantity class template and character flags |
| `func_005A5000` | `game` 005A5000 | 326 | [not_sorted_yet_6.c](../../src/game/not_sorted_yet/not_sorted_yet_6.c) | Called by Char\_StartMotion, Char\_StartMotionRef, func\_005A5520. Calls Char\_UnpackMotionRef, or\_packed\_low\_and\_high\_nibbles\_into\_two\_primary\_animation\_channel\_flags\_candidate, Char\_GetMotionSet |
| `func_005A8320` | `game` 005A8320 | 326 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Called by func\_00651A50. Calls Char\_GetMotionLoopFrame, Char\_GetMotionRef, activate\_actor\_animation\_track\_banks |
| `render_registered_timer_digits_or_pulsing_status_glyph_candidate` | `game` 0058EEE0 | 341 | [not_sorted_yet_11.c](../../src/game/not_sorted_yet/not_sorted_yet_11.c) | Its name says: render registered timer digits or pulsing status glyph |
| `func_005A23B0` | `game` 005A23B0 | 349 | [not_sorted_yet_42_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_42_f2.c) | Called by func\_0059D250. Calls Char\_TakeMotionChange, Char\_SaveStart, set\_head\_node\_height\_by\_mode |
| `func_0054E290` | `game` 0054E290 | 355 | [not_sorted_yet_35_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_35_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `apply_ordered_action_two_control_resource_target_and_repeat_timing_policy` | `game` 005551A0 | 359 | [not_sorted_yet_3.c](../../src/game/not_sorted_yet/not_sorted_yet_3.c) | Its name says: apply ordered action two control resource target and repeat timing policy |
| `func_005B71A0` | `game` 005B71A0 | 364 | [not_sorted_yet_39_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_39_f2.c) | Calls activate\_actor\_animation\_track\_banks, flGetHierarchySI, Nav\_NeighbourToward |
| `func_005AD410` | `game` 005AD410 | 371 | [not_sorted_yet_31_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_31_f2.c) | Called by service\_linked\_contact\_packets\_dispatch. Calls shorten\_segment\_endpoint\_across\_grid\_lists\_and\_global\_list\_copy\_contact\_type\_candidate, ... |
| `func_005AC8E0` | `game` 005AC8E0 | 387 | [not_sorted_yet_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_f2.c) | Called by service\_linked\_contact\_packets\_dispatch. Calls shorten\_segment\_endpoint\_across\_grid\_lists\_and\_global\_list\_copy\_contact\_type\_candidate, ... |
| `func_005B66F0` | `game` 005B66F0 | 391 | [not_sorted_yet_39_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_39_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, Thing\_PickTarget, activate\_actor\_animation\_track\_banks |
| `func_0059CC00` | `game` 0059CC00 | 402 | [not_sorted_yet_8.c](../../src/game/not_sorted_yet/not_sorted_yet_8.c) | Calls Char\_StepSideDrop, Char\_SaveStart, Char\_StartMotion |
| `test_point_plus_y10_against_six_authored` | `game` 00545DB0 | 412 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_7.c#L437) | Whether p (10 up) is inside area z's box (eight corners, s32 x y z) |
| `func_00595EB0` | `game` 00595EB0 | 416 | [not_sorted_yet_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_f2.c) | Called by RoomCam\_Choose. Calls UnitNormalVectorCCW, func\_00595E50 |
| `func_007120E0` | `game` 007120E0 | 424 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Calls publish\_actor\_pending\_interaction\_code\_candidate, publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, initialize\_confirmation\_selection\_and\_register\_draw\_callback\_candidate |
| `func_00674FC0` | `game` 00674FC0 | 435 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Calls Enemy\_IsSecondForm, construct\_actor\_attached\_type32\_effect\_unless\_definition\_excludes\_candidate, create\_three\_model\_works |
| `func_00550220` | `game` 0054F210 | 439 | [not_sorted_yet_31_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_31_f2.c) | Called by dispatch\_interaction\_update\_mode\_zero\_through\_five\_adapter\_candidate, route\_encoded\_interaction\_id\_to\_kind0\_or\_kind1\_actor\_placement. Calls FlagWord\_ClearTold, func\_00590B40 |
| `service_linked_contact_packets_dispatch` | `game` 005AC1E0 | 445 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_18.c#L103) | Once a frame: runs each attack's hit test, books its damage and ends the spent ones |
| `func_0054A040` | `game` 0054A040 | 449 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_44_f2.c#L142) | REWRITE \| 330 words off (263 vs 449) \| confidence high \| next: the original writes the best-hit record out four times (two per hit group) and keeps the best point as three separate floats; inline ... |
| `func_0070A2C0` | `game` 0070A2C0 | 449 | [not_sorted_yet_28_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_28_f2.c) | Calls select\_all\_track\_motion\_from\_actor\_bank51c\_adapter\_candidate\_0055E740, activate\_actor\_animation\_track\_banks, attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet |
| `func_0059EB90` | `game` 0059EB90 | 458 | [not_sorted_yet_37_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_37_f2.c) | Called by func\_0059CC00. Calls Char\_TakeMotionChange, Char\_SaveStart, Coll\_GetFloorHeight |
| `func_005DFD50` | `game` 005DFD50 | 479 | [not_sorted_yet_30_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c) | Calls request\_actor\_sound\_on\_primary\_animation\_frame\_crossing\_candidate, crossing\_gated\_collision\_flag\_and\_descriptor\_update\_candidate, func\_005E04D0 |
| `func_005B2C80` | `game` 005B2C80 | 491 | [not_sorted_yet_30_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c) | Called by func\_0055AD20, func\_005B3A50, func\_006E3900. Calls create\_child\_render\_work\_with\_default\_callback\_tail\_adapter\_candidate, func\_005B10D0, func\_005B3430 |
| `func_005A0960` | `game` 005A0960 | 531 | [not_sorted_yet_42_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_42_f2.c) | Called by func\_0059CC00. Calls Char\_TakeMotionChange, Char\_SaveStart, emit\_actor\_contact\_effect\_from\_random\_model\_node\_and\_related\_actor\_candidate |
| `func_0059B180` | `game` 0059B180 | 583 | [not_sorted_yet_41_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_41_f2.c) | Calls install\_callback\_record\_in\_mode\_selected\_bank\_without\_clearing\_payload\_candidate, EvFlag\_PutAsOurs, PlayerFlag\_Put |
| `func_005F56B0` | `game` 005F56B0 | 748 | [not_sorted_yet_4.c](../../src/game/not_sorted_yet/not_sorted_yet_4.c) | Calls request\_actor\_sound\_on\_primary\_animation\_frame\_crossing\_candidate, func\_005F6260 |
| `func_0059D490` | `game` 0059D490 | 956 | [not_sorted_yet_8.c](../../src/game/not_sorted_yet/not_sorted_yet_8.c) | Called by func\_0059CC00, func\_0059F680, f2\_func\_0059F8D0. Calls Char\_TakeMotionChange, Char\_SaveStart, emit\_actor\_contact\_effect\_from\_random\_model\_node\_and\_related\_actor\_candidate |
| `func_00599220` | `game` 00599220 | 966 | [not_sorted_yet_3.c](../../src/game/not_sorted_yet/not_sorted_yet_3.c) | Calls FlagWord\_SetTold, clear\_gameplay\_ui\_owner\_gate\_and\_close\_candidate, request\_mode2\_spk\_text |
| `func_005979B0` | `game` 005979B0 | 1,016 | [not_sorted_yet_8.c](../../src/game/not_sorted_yet/not_sorted_yet_8.c) | Calls FlagWord\_SetTold, clear\_gameplay\_ui\_owner\_gate\_and\_close\_candidate, request\_mode2\_spk\_text |

## Game: other characters

Characters the computer plays.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_006F8240` | `game` 006F8240 | 60 | [scripted_jobs.c](../../src/game/other_characters/scripted_jobs/scripted_jobs.c) | Called by func\_006F80B0. Calls test\_registry\_entity\_owned\_by\_current\_local\_actor, pack\_actor\_transition\_selector\_message\_and\_update\_local\_record\_mirror\_candidate, ... |
| `func_00712EB0` | `game` 00712EB0 | 60 | [other_characters_f2.c](../../src/game/other_characters/other_characters_f2.c) | Called by func\_00712D10. Calls test\_registry\_entity\_owned\_by\_current\_local\_actor, pack\_actor\_transition\_selector\_message\_and\_update\_local\_record\_mirror\_candidate, ... |
| `func_006F89F0` | `game` 006F89F0 | 62 | [draft](../../src/game/other_characters/scripted_jobs/scripted_jobs_f2.c#L79) | Walks the actor to one of two fixed points (the second while in state 0x41) and holds state 1 while it is not frozen |
| `f2_func_006A48F0` | `game` 006A48F0 | 70 | [commands_f2.c](../../src/game/other_characters/commands/commands_f2.c) | Called by func\_006A4720 |
| `func_00713080` | `game` 00713080 | 70 | [other_characters_5_f2.c](../../src/game/other_characters/other_characters_5_f2.c) | Called by func\_00712FF0. Calls func\_007133F0, func\_007134E0, func\_007135B0 |
| `func_006FA100` | `game` 006FA100 | 73 | [scripted_jobs_3_f2.c](../../src/game/other_characters/scripted_jobs/scripted_jobs_3_f2.c) | Calls func\_00620530 |
| `func_006F9780` | `game` 006F9780 | 78 | [scripted_jobs_3_f2.c](../../src/game/other_characters/scripted_jobs/scripted_jobs_3_f2.c) | Called by func\_006F87C0. Calls refresh\_script\_target\_from\_625230\_with\_eight\_tick\_change\_cooldown\_candidate |
| `func_006A0AB0` | `game` 006A0AB0 | 87 | [draft](../../src/game/other_characters/other_characters_2_f2.c#L81) | Step 0 enters state 9 and, when its remembered actor is near (under 300) and that actor's row flag 1 is clear, copies that actor's position and enters state 0xC with step 1; step 1 sends the ... |
| `func_006F87C0` | `game` 006F87C0 | 137 | [scripted_jobs_f2.c](../../src/game/other_characters/scripted_jobs/scripted_jobs_f2.c) | Called by func\_006F8410. Calls Char\_GetDistance, Npc\_StopFollowing, func\_006F9780 |
| `func_006F9420` | `game` 006F9420 | 147 | [scripted_jobs_f2.c](../../src/game/other_characters/scripted_jobs/scripted_jobs_f2.c) | Called by func\_006F87C0. Calls Coll\_IsBlockedOnGrid0, Nav\_GetNodePos, Char\_GetDistance |
| `func_006F9E30` | `game` 006F9E30 | 178 | [scripted_jobs_3_f2.c](../../src/game/other_characters/scripted_jobs/scripted_jobs_3_f2.c) | Calls create\_child\_render\_work\_and\_optional\_parent\_matrix\_candidate, func\_00620530 |
| `func_006F8410` | `game` 006F8410 | 198 | [scripted_jobs_3_f2.c](../../src/game/other_characters/scripted_jobs/scripted_jobs_3_f2.c) | Called by func\_006F8380. Calls pack\_actor\_transition\_selector\_message\_and\_update\_local\_record\_mirror\_candidate, EvFlag\_PutAsOurs, func\_006F87C0 |
| `func_006F99C0` | `game` 006F99C0 | 198 | [scripted_jobs.c](../../src/game/other_characters/scripted_jobs/scripted_jobs.c) | Called by func\_006F87C0. Calls unpack\_linked\_interaction\_proxy\_endpoint\_bank\_and\_id\_candidate, test\_scene\_route\_node\_edges\_for\_signed\_byte\_neighbor\_candidate, ... |
| `func_006A58C0` | `game` 006A58C0 | 221 | [start_command.c](../../src/game/other_characters/command_steps/start_command.c) | Calls Thing\_UpdateTargetRelation, decrement\_actor\_c2e\_timer, initialize\_actor\_6c\_action\_timers\_and\_saved\_yaw\_parameter\_candidate |
| `func_006F8DF0` | `game` 006F8DF0 | 254 | [scripted_jobs_3_f2.c](../../src/game/other_characters/scripted_jobs/scripted_jobs_3_f2.c) | Called by func\_006F8410. Calls Coll\_IsBlockedOnGrid0, Char\_GetDistance, pack\_actor\_transition\_selector\_message\_and\_update\_local\_record\_mirror\_candidate |
| `func_006A5C40` | `game` 006A5C40 | 260 | [start_command.c](../../src/game/other_characters/command_steps/start_command.c) | Calls Char\_FindFloor, Coll\_GetFloorHeight, select\_actor\_6c\_motion\_with\_state\_dependent\_blend\_or\_advance\_existing\_candidate |

## Game: partner ai

The partners the computer plays offline: choosing a goal, walking, fighting, using items, talking.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `select_position_node_query_mode` | `single` 007EDC40 | 80 | [draft](../../src/game/partner_ai/places_and_zones.c#L597) | Its name says: select position node query mode |
| `classify_single_node_reverse_edge_action` | `single` 007D9630 | 101 | [draft](../../src/game/partner_ai/going_to_other_rooms.c#L306) | What the way into place of room is: 4, 5, 8, 9 or 11 from the ways of the places it leads to, else by its switch; -1 when nothing |
| `classify_item_capacity_or_combine` | `single` 007E3DD0 | 130 | [draft](../../src/game/partner_ai/picking_up_items.c#L39) | Its name says: classify item capacity or combine |
| `find_nearest_kind7_zone` | `single` 007E37F0 | 138 | [draft](../../src/game/partner_ai/fighting_plans_f2.c#L57) | Its name says: find nearest kind7 zone |
| `find_compatible_partner_id` | `single` 007E7F40 | 146 | [the other game's C](../../src/game/partner_ai/weapons.c#L248) | File 2: 23 instructions differ (saved registers), so File 2 still links its assembly |
| `collect_matching_region_objects` | `single` 007D9CF0 | 147 | [draft](../../src/game/partner_ai/places_and_zones.c#L513) | The zones (on, and not unk3D) at pos (kind 0x85: at the partner; 0x80/0x81 within r) whose top is near pos's height, into out by priority (unk32); how many |
| `estimate_actor_travel_units` | `single` 007DA3E0 | 155 | [draft](../../src/game/partner_ai/places_and_zones.c#L380) | How many frames motion takes the partner from `from` to `to`, by its speed for the motion's row (rows 0-6 also by unkB9B); half as many while D\_0030659C. |
| `queue_single_actor_reaction_from_policy` | `single` 007EA6F0 | 167 | [the other game's C](../../src/game/partner_ai/talking.c#L27) | Queues a remark (what, 0-12) for the partner, by chance: 0x109A frames on, it says 0x1099 |
| `choose_weighted_admitted_room_node` | `single` 007D6410 | 181 | [draft](../../src/game/partner_ai/places_and_zones.c#L145) | A place of room `room` to go to (not `not`; with check 1 only ones find\_single\_cross\_room\_link\_by\_triplet allows) that the partner can reach, picked at random by the places' weights; -1 none |
| `send_partner_near_enemy` | `single` 007E2C70 | 182 | [draft](../../src/game/partner_ai/aiming_and_keeping_distance.c#L64) | The partner heads for a place by the watched enemy: kinds 0-2 and 4-6 by its danger distance 0-2, toward it or (4-6) away; kind 3 by the player's position, in the player's room |
| `acquire_or_replace_single_inventory_item` | `single` 007E4CF0 | 202 | [the other game's C](../../src/game/partner_ai/picking_up_items.c#L623) | The partner takes item (at 0) or combines it with at: from the floor or from the player who holds it (unkD92 says which, for the others online) |
| `service_inventory_event_mask` | `single` 007EB0C0 | 283 | [the other game's C](../../src/game/partner_ai/picking_up_items.c#L774) | The partner's requests (0x1096: 1 pick up an item, 2 ..., 4, 8 items), each taken once: 1 when one starts its thinking step (7, 8, 9); none while test\_single\_actor\_busy\_state |
| `pick_partner_item_for_request` | `single` 007E8BA0 | 293 | [draft](../../src/game/partner_ai/helping_the_player_f2.c#L124) | For a lead's request item (0x136, 0x137, 0x13A, 0x13C), picks the partner's item among its 0xF-0x12 (the one asked for first, an empty one at once) into \*out; 1 when the item picked isn't needed |
| `combine_char_specific_items` | `single` 007E55A0 | 304 | [draft](../../src/game/partner_ai/using_items.c#L202) | The partner combines items its character knows how to: character 3's 0x195 (with D\_0083A248's, some only hurt or ...), character 4's 0x19A and pairs Item\_GetCombineKind rates, character 7's 0x12C ... |
| `reevaluate_goal_from_weights` | `single` 007EAA30 | 418 | [the other game's C](../../src/game/partner_ai/choosing_a_goal.c#L72) | The partner picks what to think about (set\_single\_actor\_goal\_and\_clear\_nested\_state\_candidate's step) when it may: the urgent cases first, then its strongest wish (unk10C8) |
| `func_007E74C0` | `single` 007E74C0 | 419 | [helping_the_player_f2.c](../../src/game/partner_ai/helping_the_player_f2.c) | Called by service\_inventory\_event\_mask. Calls flatten\_single\_actor\_carried\_item\_ids, combine\_inventory\_pair, pick\_partner\_item\_for\_request |

## Game: player

The players' characters: moving, getting hurt, struggling free, pushing things.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `f2_func_00666FB0` | `game` 00666FB0 | 11 | [player_3.c](../../src/game/player/player_3.c) | Calls func\_005524F0 |
| `func_00666F60` | `game` 00666F60 | 20 | [player_3.c](../../src/game/player/player_3.c) | Called by f2\_func\_00665A40. Calls animation\_event\_crosses\_frame\_candidate\_00543460 |
| `func_00661020` | `game` 00661020 | 22 | [draft](../../src/game/player/player_43_f2.c#L76) | Sets a bit in the byte row of the game state that the arguments name |
| `func_00710070` | `game` 00710070 | 23 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_0070C3B0, func\_0070C880, func\_0070DA60 |
| `func_007017F0` | `game` 007017F0 | 29 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_00700430, func\_00700D00. Calls Thing\_IsInView |
| `func_007079F0` | `game` 007079F0 | 29 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Called by func\_007062D0, func\_00706EC0. Calls Thing\_IsInView |
| `dispatch_actor_secondary_action_immediately_candidate` | `game` 006407D0 | 34 | [the other game's C](../../src/game/player/player.c#L3722) | Runs the action's after-step (jtbl\_006DECD0 by act[0]) |
| `func_00705B40` | `game` 00705B40 | 35 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_007056D0. Calls Char\_IsOutOfGame |
| `parse_type_zero_single` | `game` 00660BD0 | 38 | [draft](../../src/game/player/player_4.c#L1014) | A mark-state message: kind 0 carries one mark, otherwise pairs of (id, byte) fill the rest |
| `func_006FFC20` | `game` 006FFC20 | 38 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Called by func\_006FF7F0. Calls Char\_IsOutOfGame |
| `func_00705AA0` | `game` 00705AA0 | 38 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_007056D0, func\_00705BD0. Calls Char\_IsOutOfGame |
| `func_0055FC40` | `game` 0055FC40 | 39 | [player_3.c](../../src/game/player/player_3.c) | Nothing known yet |
| `func_00709FE0` | `game` 00709FE0 | 45 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Nothing known yet |
| `func_00710D60` | `game` 00710D60 | 46 | [player_46_f2.c](../../src/game/player/player_46_f2.c) | Called by MotionEvents\_007102B0. Calls animation\_event\_crosses\_frame\_candidate\_00543460, func\_005B2850 |
| `func_0070F8F0` | `game` 0070F8F0 | 47 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_0070BB10, func\_0070BD50, func\_0070BF10 |
| `func_00708890` | `game` 00708890 | 48 | [player_22_f2.c](../../src/game/player/player_22_f2.c) | Called by func\_00708430. Calls resolve\_next\_route\_edge\_pose, func\_00708350 |
| `func_00708950` | `game` 00708950 | 48 | [player_22_f2.c](../../src/game/player/player_22_f2.c) | Called by func\_00708550. Calls gate\_related\_actor\_admission\_by\_room\_owner\_authority\_candidate |
| `func_0070FDC0` | `game` 0070FDC0 | 48 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_0070CD70. Calls Thing\_GetPlayerBackAngle |
| `func_006F2740` | `game` 006F2740 | 49 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Called by dispatch\_scene\_record\_operation. Calls initialize\_record\_route\_work\_phase\_from\_flags\_candidate, func\_006F2270, func\_006B2460 |
| `func_0070D990` | `game` 0070D990 | 49 | [draft](../../src/game/player/player_20_f2.c#L134) | Unless func\_0070F9B0 reports the actor busy, remembers the actor's action and step, then (when it belongs to another room owner, is hurt or cannot continue) restarts it in action 1 with a random step |
| `f2_func_0065B660` | `game` 0065B660 | 50 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Nothing known yet |
| `admit_resource_disassociation_action_and_clear_matching_current_equipment_candidate` | `game` 0063D220 | 52 | [draft](../../src/game/player/player_11.c#L131) | Its name says: admit resource disassociation action and clear matching current equipment |
| `func_006FC0F0` | `game` 006FC0F0 | 53 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls publish\_actor\_pending\_interaction\_code\_candidate |
| `func_006FCFF0` | `game` 006FCFF0 | 53 | [player_41_f2.c](../../src/game/player/player_41_f2.c) | Calls Job\_Clear, PlayerFlag\_Put |
| `route_auxiliary_descriptor_room_and_parameter_type_eight_message` | `game` 00664300 | 54 | [player_3.c](../../src/game/player/player_3.c) | As in the other game: Sends the descriptor's position and id with two parameter bytes as message 9 (type 8), then publishes the actor transition for the record carrying the same id |
| `func_006F7F80` | `game` 006F7F80 | 55 | [player_41_f2.c](../../src/game/player/player_41_f2.c) | Calls func\_005ABAA0, func\_005436F0 |
| `func_0058CFA0` | `game` 0058CFA0 | 56 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, func\_0058D9D0, func\_0058D2D0 |
| `func_0065CA90` | `game` 0065CA90 | 56 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Called by func\_0065BE00, func\_0065C450. Calls animation\_event\_crosses\_frame\_candidate\_00543460, func\_005B2850 |
| `func_006F4E50` | `game` 006F4E50 | 56 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Called by func\_006F4D40, func\_006F5500. Calls S16\_ClampAbs, tick\_actor\_animation\_tracks\_candidate, activate\_actor\_animation\_track\_banks |
| `func_006F7500` | `game` 006F7500 | 56 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Called by func\_006F2D10, func\_006F3080, func\_006F3200. Calls func\_0057CB50 |
| `func_00702220` | `game` 00702220 | 56 | [player_22_f2.c](../../src/game/player/player_22_f2.c) | Called by func\_006FE8B0, func\_006FF070 |
| `func_007086A0` | `game` 007086A0 | 56 | [player_22_f2.c](../../src/game/player/player_22_f2.c) | Called by func\_007046E0, func\_00704EA0, func\_00705F50 |
| `func_00709C60` | `game` 00709C60 | 56 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Called by func\_00709660, func\_00709800, func\_00709870. Calls activate\_actor\_animation\_track\_banks, func\_00709D40, func\_0055E640 |
| `func_0055FB50` | `game` 0055FB50 | 59 | [player_3.c](../../src/game/player/player_3.c) | Called by Char\_StepShotEnd, func\_0064D5C0, func\_00650B80. Calls evaluate\_float\_time\_pairs\_linear\_and\_mark\_end\_candidate |
| `advance_actor_motion_with_temporary_node_track_ids_candidate` | `game` 005A4090 | 59 | [player_13.c](../../src/game/player/player_13.c) | Its name says: advance actor motion with temporary node track ids |
| `func_00661080` | `game` 00661080 | 59 | [player_43_f2.c](../../src/game/player/player_43_f2.c) | Called by func\_0065DE20 |
| `func_006FB9F0` | `game` 006FB9F0 | 59 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Calls Job\_Clear |
| `func_006FD540` | `game` 006FD540 | 59 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls publish\_actor\_pending\_interaction\_code\_candidate, publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, clear\_current\_notification\_and\_refresh\_camera\_view\_dispatch\_candidate |
| `func_00701FE0` | `game` 00701FE0 | 59 | [player_22_f2.c](../../src/game/player/player_22_f2.c) | Called by func\_006FE600, func\_006FE7E0, func\_006FE8B0. Calls func\_007020D0 |
| `func_0070F800` | `game` 0070F800 | 59 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_0070D230, func\_0070E070, func\_0070F340. Calls func\_0070E4B0 |
| `func_006FD630` | `game` 006FD630 | 60 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls publish\_actor\_pending\_interaction\_code\_candidate, publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, EvFlag\_PutAsOurs |
| `func_00709D40` | `game` 00709D40 | 61 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Called by func\_00709C60, func\_00709E40 |
| `func_00555E80` | `game` 00555E80 | 62 | [player_f2.c](../../src/game/player/player_f2.c) | Called by func\_00554C20. Calls Char\_CheckZonesAndIdle, Char\_CheckUseHandItem, Char\_SaveStart |
| `func_00561E90` | `game` 00561E90 | 62 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, func\_005628D0, func\_005625B0 |
| `func_0055B680` | `game` 0055B680 | 63 | [player_38_f2.c](../../src/game/player/player_38_f2.c) | Calls attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet, func\_005B29C0 |
| `func_007101B0` | `game` 007101B0 | 64 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_0060F7C0. Calls func\_0070FAC0, func\_0070F800, func\_0070E4B0 |
| `func_006590F0` | `game` 006590F0 | 65 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Called by func\_00659200. Calls ItemObj\_FindNearestPickup |
| `func_00562600` | `game` 00562600 | 66 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Called by func\_00561940, func\_00561A30, func\_005625B0. Calls sample\_difficulty\_selector\_timer\_scale\_by\_actor\_parameter\_and\_global\_factor\_candidate |
| `func_006FF6E0` | `game` 006FF6E0 | 66 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls gate\_related\_actor\_admission\_by\_room\_owner\_authority\_candidate, tick\_actor\_animation\_tracks\_candidate, func\_00701FE0 |
| `func_0056A450` | `game` 0056A450 | 67 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Called by func\_00569650. Calls Thing\_GetHeldObject, Net\_ReportHit, initialize\_two\_twenty\_byte\_slots\_from\_one\_of\_four\_byte\_pairs\_candidate |
| `func_0057B240` | `game` 0057B240 | 67 | [player_45_f2.c](../../src/game/player/player_45_f2.c) | Called by test\_and\_apply\_related\_actor\_interaction\_admission\_candidate. Calls read\_relative\_target\_bearing\_or\_actor\_override\_candidate, read\_secondary\_relative\_bearing\_or\_actor\_override\_candidate |
| `initialize_or_advance_scripted_actor_motion_and_apply_pending_track_two_motion` | `game` 00652A60 | 67 | [player_2.c](../../src/game/player/player_2.c) | As in the other game: Starts a scripted actor's motion on its first step and advances it afterwards, applying a pending second track motion |
| `func_00708780` | `game` 00708780 | 67 | [player_22_f2.c](../../src/game/player/player_22_f2.c) | Called by func\_007046E0, func\_00704EA0, func\_00705610. Calls draw\_signed\_byte\_row\_value\_divide\_clock, func\_00708350 |
| `f2_func_00556610` | `game` 00556610 | 68 | [player_f2.c](../../src/game/player/player_f2.c) | Called by func\_00554C20. Calls Char\_CheckZonesAndIdle, serialize\_actor\_state\_message\_candidate, apply\_ordered\_action\_two\_control\_resource\_target\_and\_repeat\_timing\_policy |
| `func_006FEF60` | `game` 006FEF60 | 68 | [player_42_f2.c](../../src/game/player/player_42_f2.c) | Called by func\_006FE8B0, func\_006FF070. Calls gate\_related\_actor\_admission\_by\_room\_owner\_authority\_candidate, func\_00701F00 |
| `func_00704D90` | `game` 00704D90 | 68 | [player_42_f2.c](../../src/game/player/player_42_f2.c) | Called by func\_007046E0, func\_00704EA0, func\_00705F50. Calls gate\_related\_actor\_admission\_by\_room\_owner\_authority\_candidate, func\_00708350 |
| `func_00561C30` | `game` 00561C30 | 70 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, func\_005628D0, func\_005625B0 |
| `func_00708430` | `game` 00708430 | 70 | [player_22_f2.c](../../src/game/player/player_22_f2.c) | Called by func\_007043F0, func\_00704610, func\_007046E0. Calls func\_00708890, func\_00708550 |
| `func_00705410` | `game` 00705410 | 71 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Called by func\_00705080 |
| `func_00557820` | `game` 00557820 | 72 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Called by func\_00651A50 |
| `func_00569650` | `game` 00569650 | 72 | [struggle_f2.c](../../src/game/player/struggle/struggle_f2.c) | Calls Thing\_UpdateTargetDistance, Thing\_GetTargetAngle, conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate |
| `func_006F6F10` | `game` 006F6F10 | 72 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Called by func\_006F3B10. Calls Thing\_Notices, func\_006F70D0 |
| `func_0058D130` | `game` 0058D130 | 73 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate, func\_0058D9D0 |
| `func_0058DAC0` | `game` 0058DAC0 | 73 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Called by func\_0058B640. Calls Coll\_GetFloorHeight |
| `func_005C58F0` | `game` 005C58F0 | 74 | [player_45_f2.c](../../src/game/player/player_45_f2.c) | Called by gameplay\_ui\_update\_dispatch |
| `f2_func_00667370` | `game` 00667370 | 75 | [player_3.c](../../src/game/player/player_3.c) | Calls spawn\_effect\_7a, func\_0066B3A0 |
| `func_006FCEC0` | `game` 006FCEC0 | 76 | [player_41_f2.c](../../src/game/player/player_41_f2.c) | Calls Job\_Clear |
| `func_0070D540` | `game` 0070D540 | 76 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Calls func\_0070E6D0, func\_0070FC40, func\_006050D0 |
| `claim_and_bind_face_motion_instance_candidate` | `game` 00652FC0 | 77 | [player_f2.c](../../src/game/player/player_f2.c) | Its name says: claim and bind face motion instance |
| `func_0070E890` | `game` 0070E890 | 77 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_0070BA50, func\_0070BB10, func\_0070BCC0. Calls dispatch\_actor\_category\_cleanup\_candidate, advance\_actor\_animation\_track\_and\_extract\_motion\_candidate, func\_0070E4B0 |
| `func_006FD400` | `game` 006FD400 | 79 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls publish\_actor\_pending\_interaction\_code\_candidate, publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, find\_linked\_interaction\_proxy\_kind\_one\_by\_id\_candidate |
| `func_00561D50` | `game` 00561D50 | 80 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet, func\_005628D0 |
| `func_0057A000` | `game` 0057A000 | 80 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, select\_all\_track\_motion\_from\_actor\_bank51c\_adapter\_candidate\_0055E740, func\_0057A6E0 |
| `func_0058C710` | `game` 0058C710 | 80 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls activate\_actor\_animation\_track\_banks, attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet, tick\_actor\_animation\_tracks\_candidate |
| `func_00654000` | `game` 00654000 | 80 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Called by func\_00656EC0 |
| `func_00702680` | `game` 00702680 | 80 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Called by func\_007001B0, func\_00702650. Calls Thing\_RotateVector, Coll\_IsBlockedOnGrid0 |
| `func_00708B20` | `game` 00708B20 | 80 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Called by func\_00706010, func\_00708AF0. Calls Thing\_RotateVector, Coll\_IsBlockedOnGrid0 |
| `func_0070C740` | `game` 0070C740 | 80 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet, func\_0070E6D0, func\_0070E890 |
| `func_007020D0` | `game` 007020D0 | 82 | [player_22_f2.c](../../src/game/player/player_22_f2.c) | Called by func\_00701FE0. Calls func\_00701F00, func\_007024A0 |
| `func_00708550` | `game` 00708550 | 82 | [player_22_f2.c](../../src/game/player/player_22_f2.c) | Called by func\_00708430. Calls func\_00708350, func\_00708950 |
| `func_0062E1D0` | `game` 0062E1D0 | 84 | [draft](../../src/game/player/player_32_f2.c#L306) | Rolls a chance from the actor's health fraction (4, 8, 20 or 80 per cent); on success the actor starts action 1 step 9 or 4 (and phase 2 in two states), otherwise it picks a response to its target |
| `f2_func_00656CA0` | `game` 00656CA0 | 85 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate, hand\_actor\_over\_to\_target |
| `func_006FD0D0` | `game` 006FD0D0 | 86 | [player_41_f2.c](../../src/game/player/player_41_f2.c) | Calls publish\_actor\_pending\_interaction\_code\_candidate, initialize\_confirmation\_selection\_and\_register\_draw\_callback\_candidate, display\_indexed\_task\_message\_and\_two\_confirmation\_strings\_candidate |
| `func_007002D0` | `game` 007002D0 | 86 | [player_9_f2.c](../../src/game/player/player_9_f2.c) | Calls Nav\_NextPoint, tick\_actor\_animation\_tracks\_candidate, func\_00702650 |
| `interpolate_position_smooth` | `game` 00639B90 | 87 | [draft](../../src/game/player/player_32_f2.c#L472) | Moves from `from` toward `to` along the straight line by the fraction x / y of the distance, eased by a Hermite curve |
| `func_006402B0` | `game` 006402B0 | 87 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Called by finalize\_room\_loading\_and\_recreate\_actor\_resource\_instances\_candidate. Calls construct\_context\_attached\_type15\_effect\_with\_random\_counter\_candidate, func\_00640100 |
| `func_006F50A0` | `game` 006F50A0 | 87 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Called by func\_006F4D40, func\_006F5500. Calls tick\_actor\_animation\_tracks\_candidate, test\_entity\_reference\_descriptor\_resolves\_to\_object\_candidate, activate\_actor\_animation\_track\_banks |
| `f2_func_0055D6D0` | `game` 0055D6D0 | 88 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_animation\_track\_flags\_82 |
| `func_0055D930` | `game` 0055D930 | 88 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_animation\_track\_flags\_82 |
| `func_0055F9D0` | `game` 0055F9D0 | 88 | [player_3.c](../../src/game/player/player_3.c) | Called by lookup\_actor\_motion\_variant\_through\_current\_descriptor\_adapter\_candidate, lookup\_actor\_current\_descriptor\_motion\_variant\_entry\_candidate |
| `func_005620F0` | `game` 005620F0 | 88 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, select\_all\_track\_motion\_from\_actor\_bank51c\_adapter\_candidate\_0055E740, func\_005628D0 |
| `func_00605D00` | `game` 00605D00 | 88 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_00639CF0` | `game` 00639CF0 | 88 | [draft](../../src/game/player/player_32_f2.c#L497) | The same movement with another Hermite curve (start slope 0, end slope 3) |
| `func_00660390` | `game` 00660390 | 88 | [player_4.c](../../src/game/player/player_4.c) | Called by func\_006BEF50, func\_006BF0C0. Calls func\_006ACE70 |
| `func_006FBEC0` | `game` 006FBEC0 | 88 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Calls Job\_Clear |
| `func_0058D640` | `game` 0058D640 | 89 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Called by func\_0058B640, func\_0058B7E0, func\_0058D260 |
| `func_0070BF10` | `game` 0070BF10 | 89 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Calls S16\_ClampAbs, func\_0070E6D0, func\_006050D0 |
| `func_0065A670` | `game` 0065A670 | 90 | [player_40_f2.c](../../src/game/player/player_40_f2.c) | Called by func\_006544C0, func\_00654900, func\_00655F50 |
| `func_006F4F30` | `game` 006F4F30 | 90 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Called by func\_006F4D40, func\_006F5500. Calls tick\_actor\_animation\_tracks\_candidate, activate\_actor\_animation\_track\_banks, attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet |
| `func_006F58A0` | `game` 006F58A0 | 91 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Called by func\_006F55A0. Calls func\_00634EE0 |
| `func_006F2270` | `game` 006F2270 | 93 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Called by func\_006F2740. Calls find\_signed\_byte, write\_record40\_and\_optionally\_send\_type39\_event\_candidate, build\_previous\_current\_next\_route\_node |
| `func_0070F1C0` | `game` 0070F1C0 | 93 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_0070B4E0. Calls EvFlag\_PutAsOurs, Net\_ReportHit, conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate |
| `bind_requested_timeline_motion_update_pose_and_rebuild_model_node_tree` | `game` 00544320 | 94 | [player_15.c](../../src/game/player/player_15.c) | As in the other game: Starts the requested motion on its timeline, updates the pose and rebuilds the model's node matrices |
| `choose_phase_three_or_four_from_scripted_probability_or_frame120_to130_input_window` | `game` 0055B8B0 | 94 | [draft](../../src/game/player/player_2.c#L464) | Its name says: choose phase three or four from scripted probability or frame120 to130 input window |
| `func_00631D60` | `game` 00631D60 | 94 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Called by update\_held\_item. Calls apply\_owned\_resource\_quantity\_policy, Char\_TakeOutItem, Char\_GetHeldWeaponKind |
| `func_00700B80` | `game` 00700B80 | 94 | [player_9_f2.c](../../src/game/player/player_9_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, unpack\_linked\_interaction\_proxy\_endpoint\_bank\_and\_id\_candidate, func\_00701F10 |
| `func_0070FAC0` | `game` 0070FAC0 | 94 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_0070B660, func\_0070D230, func\_0070E070. Calls conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate |
| `func_006F7A10` | `game` 006F7A10 | 96 | [player_41_f2.c](../../src/game/player/player_41_f2.c) | Calls func\_005ABAA0, func\_005436F0 |
| `func_0070FC40` | `game` 0070FC40 | 96 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_0070B660, func\_0070D540, func\_0070E070. Calls conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate |
| `func_0055D540` | `game` 0055D540 | 97 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_animation\_track\_flags\_82 |
| `func_005D6DD0` | `game` 005D6DD0 | 97 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Calls activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate, attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet |
| `func_0070C880` | `game` 0070C880 | 97 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet, S16\_ClampAbs, func\_0070E6D0 |
| `func_006E8D00` | `game` 006E8D00 | 98 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by construct\_actor\_state\_message\_by\_opcode\_and\_update\_snapshot\_candidate. Calls encode\_float\_xyz, append\_low\_order\_integer\_bits, clear\_work\_byte45\_bit20\_candidate |
| `func_00710EB0` | `game` 00710EB0 | 98 | [player_39_f2.c](../../src/game/player/player_39_f2.c) | Calls Job\_Clear |
| `func_0060EF00` | `game` 0060EF00 | 99 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `publish_shared_record_message` | `game` 006E7C90 | 99 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | As in the other game: Sends the message at D\_0071A000 to the other players, when the enemy is ours to run: with unkB9A set we must own the enemy itself, else the room it is in |
| `func_00706140` | `game` 00706140 | 99 | [player_9_f2.c](../../src/game/player/player_9_f2.c) | Calls Nav\_NextPoint, tick\_actor\_animation\_tracks\_candidate, func\_00708AF0 |
| `func_0055DD90` | `game` 0055DD90 | 100 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_animation\_track\_flags\_82 |
| `func_00606CB0` | `game` 00606CB0 | 100 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `func_006F4130` | `game` 006F4130 | 100 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, Coll\_GetFloorHeight, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks |
| `func_0058C850` | `game` 0058C850 | 101 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls func\_0058D2D0, func\_0058D5F0 |
| `func_0058B640` | `game` 0058B640 | 102 | [player_39_f2.c](../../src/game/player/player_39_f2.c) | Calls Thing\_UpdateTargetRelation, decrement\_actor\_c2e\_timer, conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate |
| `func_00607640` | `game` 00607640 | 102 | [push_and_scripted_11_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_11_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_0058BB30` | `game` 0058BB30 | 103 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls activate\_actor\_animation\_track\_banks, refresh\_heading\_selected\_route\_goal\_on\_initialize\_or\_arrival\_candidate, Thing\_PickTarget |
| `func_0062D180` | `game` 0062D180 | 103 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls select\_category\_motion\_with\_previous\_state\_blend\_and\_special\_initial\_frame\_policy, tick\_actor\_animation\_tracks\_candidate, activate\_actor\_animation\_track\_banks |
| `func_0062D590` | `game` 0062D590 | 103 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Calls lookup\_record\_relocation\_descriptor\_by\_two\_keys\_and\_slot\_candidate, conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate, func\_006290E0 |
| `func_00702300` | `game` 00702300 | 103 | [player_22_f2.c](../../src/game/player/player_22_f2.c) | Called by func\_006FE8B0, func\_006FF070, func\_006FF6E0. Calls draw\_signed\_byte\_row\_value\_divide\_clock, func\_00701F00 |
| `func_005610A0` | `game` 005610A0 | 104 | [player_3.c](../../src/game/player/player_3.c) | Called by MotEvent\_Effect, func\_00631EE0. Calls create\_render\_work\_for\_resolved\_resource\_candidate, calculate\_turn16\_xz\_bearing\_transformed |
| `func_0058C570` | `game` 0058C570 | 104 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet, tick\_actor\_animation\_tracks\_candidate, activate\_actor\_animation\_track\_banks |
| `func_00709E40` | `game` 00709E40 | 104 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Called by func\_00709800, func\_00709870, func\_00709C00. Calls advance\_actor\_animation\_track\_and\_extract\_motion\_candidate, func\_00709D40, func\_0055E640 |
| `func_005DA470` | `game` 005DA470 | 105 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Called by func\_005D5920, f2\_func\_005D6060, func\_005D6450. Calls Nav\_NextPoint, conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate, S16\_ClampAbs |
| `func_0060ED50` | `game` 0060ED50 | 105 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_animation\_track\_flags\_82 |
| `func_006E8950` | `game` 006E8950 | 105 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by construct\_actor\_state\_message\_by\_opcode\_and\_update\_snapshot\_candidate. Calls encode\_float\_xyz, append\_low\_order\_integer\_bits, clear\_work\_byte45\_bit20\_candidate |
| `cache_parent_xyz_then_animate_two_by_four_uv_grid_after_twenty_two_count_delay` | `game` 00560520 | 106 | [player_10.c](../../src/game/player/player_10.c) | Its name says: cache parent xyz then animate two by four uv grid after twenty two count delay |
| `f2_func_00621BA0` | `game` 00621BA0 | 106 | [movement_2.c](../../src/game/player/movement/movement_2.c) | Calls actor\_primary\_transition\_disabled\_zero\_stub\_e950, Char\_CheckObstacle, gate\_control\_request\_consumption\_by\_local\_input\_candidate |
| `func_00658DD0` | `game` 00658DD0 | 106 | [player_40_f2.c](../../src/game/player/player_40_f2.c) | Calls test\_and\_apply\_related\_actor\_interaction\_admission\_candidate |
| `request_or_release_timed_claim_slot_using_local_session_owner` | `game` 0065F600 | 106 | [the other game's C](../../src/game/player/player_4.c#L579) | Takes or releases a timed claim slot for this player and, in an online session, sends the change to the others |
| `func_00711040` | `game` 00711040 | 106 | [player_39_f2.c](../../src/game/player/player_39_f2.c) | Calls publish\_actor\_pending\_interaction\_code\_candidate, request\_or\_release\_timed\_claim\_slot\_using\_local\_session\_owner, classify\_timed\_claim\_slot\_against\_local |
| `func_0065A100` | `game` 0065A100 | 107 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Called by func\_00656530. Calls test\_actor\_and\_related\_flag176\_bit\_zero\_candidate, test\_actor\_inactive\_flagged\_or\_selected\_action\_one\_response\_states\_candidate |
| `func_00652910` | `game` 00663AD0 | 107 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Called by func\_00651340. Calls tick\_actor\_related\_record\_retry\_sequence\_candidate, Npc\_GetLifeState, route\_actor\_command\_transition\_result\_or\_retry\_related\_record\_candidate |
| `func_0070BB10` | `game` 0070BB10 | 108 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls refresh\_heading\_selected\_route\_goal\_on\_initialize\_or\_arrival\_candidate, Thing\_PickTarget, S16\_ClampAbs |
| `func_00558A30` | `game` 00558A30 | 109 | [player_13.c](../../src/game/player/player_13.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_animation\_track\_flags\_82 |
| `func_00607DE0` | `game` 00607DE0 | 109 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `func_006219E0` | `game` 006219E0 | 109 | [movement_2.c](../../src/game/player/movement/movement_2.c) | Calls actor\_primary\_transition\_disabled\_zero\_stub\_e950, Char\_CheckObstacle, gate\_control\_request\_consumption\_by\_local\_input\_candidate |
| `func_006FCB30` | `game` 006FCB30 | 109 | [player_41_f2.c](../../src/game/player/player_41_f2.c) | Calls Job\_Clear, resolve\_resource\_byte\_id\_table32 |
| `func_00621F30` | `game` 00621F30 | 110 | [movement_2.c](../../src/game/player/movement/movement_2.c) | Calls actor\_primary\_transition\_disabled\_zero\_stub\_e950, Char\_CheckObstacle, gate\_control\_request\_consumption\_by\_local\_input\_candidate |
| `func_00562710` | `game` 00562710 | 111 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Called by func\_00561940. Calls Thing\_GetHeldObject, clear\_class\_zero\_actor\_d2c\_word\_candidate, apply\_actor\_damage\_and\_classify\_authorized\_death\_or\_accumulated\_response\_candidate |
| `func_005D9EA0` | `game` 005D9EA0 | 111 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Called by Thing\_RunDash, func\_005D7170, func\_005D7540. Calls Coll\_IsBlockedOnGrid0 |
| `Char_RunKindStep` | `game` 00640870 | 111 | [the other game's C](../../src/game/player/player.c#L3741) | Runs the handler of the action's step (act[1], jtbl\_006DED10), with status 0x200 cleared |
| `func_0057A520` | `game` 0057A520 | 112 | [player_38_f2.c](../../src/game/player/player_38_f2.c) | Called by func\_00579560. Calls Thing\_GetHeldObject, clear\_class\_zero\_actor\_d2c\_word\_candidate, apply\_actor\_damage\_and\_classify\_authorized\_death\_or\_accumulated\_response\_candidate |
| `func_006634C0` | `game` 006634C0 | 112 | [player_8.c](../../src/game/player/player_8.c) | Called by func\_0066EF40. Calls register\_unique\_room\_entity\_kind\_and\_id\_in\_first\_free\_slot |
| `func_0070BD50` | `game` 0070BD50 | 112 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Calls maintain\_target\_chase\_goal\_with\_periodic\_proxy\_and\_ray\_admission\_candidate, S16\_ClampAbs, func\_0070E890 |
| `func_0070E6D0` | `game` 0070E6D0 | 112 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_0070BA50, func\_0070BB10, func\_0070BCC0. Calls func\_0070E4B0 |
| `func_005D5340` | `game` 005D5340 | 113 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Calls activate\_actor\_animation\_track\_banks, S16\_ClampAbs, tick\_actor\_animation\_tracks\_candidate |
| `func_0063C500` | `game` 0063C500 | 113 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Called by func\_0059D490, func\_0059E750, func\_0059EB90. Calls Char\_DropHeldItems, Char\_SaveStart, select\_terminal\_or\_recovery\_action\_from\_ba0\_and\_actor143\_flags\_candidate |
| `func_0070E9D0` | `game` 0070E9D0 | 113 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_0070B660. Calls func\_0070E4B0 |
| `func_00555AE0` | `game` 00555AE0 | 114 | [player_f2.c](../../src/game/player/player_f2.c) | Called by func\_00554C20. Calls Char\_CheckZonesAndIdle, Char\_SaveStart, apply\_ordered\_action\_two\_control\_resource\_target\_and\_repeat\_timing\_policy |
| `func_00555CB0` | `game` 00555CB0 | 114 | [player_f2.c](../../src/game/player/player_f2.c) | Called by func\_00554C20. Calls Char\_CheckZonesAndIdle, Char\_SaveStart, apply\_ordered\_action\_two\_control\_resource\_target\_and\_repeat\_timing\_policy |
| `func_006210D0` | `game` 006210D0 | 114 | [movement_2.c](../../src/game/player/movement/movement_2.c) | Calls Char\_CheckObstacle, gate\_control\_request\_consumption\_by\_local\_input\_candidate, Char\_CheckZonesAndIdle |
| `f2_func_006600E0` | `game` 006600E0 | 114 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Called by func\_006B2B60. Calls func\_00543A60 |
| `func_006FCCF0` | `game` 006FCCF0 | 114 | [player_41_f2.c](../../src/game/player/player_41_f2.c) | Calls publish\_actor\_pending\_interaction\_code\_candidate, compare\_four\_task\_digit\_bytes\_code, EvFlag\_PutAsOurs |
| `func_005699A0` | `game` 005699A0 | 115 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate, Thing\_PickTarget |
| `func_00607140` | `game` 00607140 | 115 | [push_and_scripted_11_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_11_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_animation\_track\_flags\_82 |
| `func_0062A500` | `game` 0062A500 | 115 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls select\_category\_motion\_with\_previous\_state\_blend\_and\_special\_initial\_frame\_policy, activate\_actor\_animation\_track\_banks, refresh\_heading\_selected\_route\_goal\_on\_initialize\_or\_arrival\_candidate |
| `consume_scripted_motion_request_sequence_node_offsets_and_apply_counted_local_displacement` | `game` 00652700 | 116 | [player_2.c](../../src/game/player/player_2.c) | Its name says: consume scripted motion request sequence node offsets and apply counted local displacement |
| `func_00569770` | `game` 00569770 | 117 | [struggle_f2.c](../../src/game/player/struggle/struggle_f2.c) | Calls Coll\_GetFloorHeight, select\_all\_track\_motion\_from\_actor\_bank51c\_adapter\_candidate\_0055E740, activate\_actor\_animation\_track\_banks |
| `func_005D5590` | `game` 005D5590 | 117 | [player_f2.c](../../src/game/player/player_f2.c) | Calls Nav\_NextPoint, tick\_actor\_animation\_tracks\_candidate, S16\_ClampAbs |
| `func_005D95D0` | `game` 005D95D0 | 117 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_005D8C20, func\_005D8CF0. Calls func\_005D9860 |
| `run_contact_source_knockback_with_nine_horizontal_steps_then_vertical_landing` | `game` 0062CB20 | 117 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Its name says: run contact source knockback with nine horizontal steps then vertical landing |
| `func_0063D2F0` | `game` 0063D2F0 | 117 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls Char\_SaveStart, func\_005C5680 |
| `func_005563B0` | `game` 005563B0 | 118 | [player_f2.c](../../src/game/player/player_f2.c) | Called by func\_00554C20. Calls Char\_CheckZonesAndIdle, apply\_ordered\_action\_two\_control\_resource\_target\_and\_repeat\_timing\_policy |
| `Char_GetStepTo` | `game` 00637970 | 118 | [draft](../../src/game/player/player.c#L1557) | Its name says: Char GetStepTo |
| `func_0070DE90` | `game` 0070DE90 | 118 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_0070B4E0, func\_0070B660, func\_0070D990. Calls sample\_difficulty\_selector\_timer\_scale\_by\_actor\_parameter\_and\_global\_factor\_candidate |
| `f2_func_005D6060` | `game` 005D6060 | 119 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Calls activate\_actor\_animation\_track\_banks, conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate, tick\_actor\_animation\_tracks\_candidate |
| `func_00621D50` | `game` 00621D50 | 119 | [movement_2.c](../../src/game/player/movement/movement_2.c) | Calls actor\_primary\_transition\_disabled\_zero\_stub\_e950, Char\_CheckObstacle, gate\_control\_request\_consumption\_by\_local\_input\_candidate |
| `func_0063D860` | `game` 0063D860 | 120 | [player.c](../../src/game/player/player.c) | Called by initialize\_or\_restore\_actor\_slot\_models |
| `f2_func_006578A0` | `game` 006578A0 | 120 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, hand\_actor\_over\_to\_target, func\_00659EA0 |
| `f2_func_0065A2B0` | `game` 0065A2B0 | 120 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Called by f2\_func\_006567C0 |
| `func_006FE600` | `game` 006FE600 | 120 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, spawn\_effect\_by\_id\_palette\_with\_optional\_vector\_and\_counter\_candidate, tick\_actor\_animation\_tracks\_candidate |
| `func_00622570` | `game` 00622570 | 121 | [movement_5_f2.c](../../src/game/player/movement/movement_5_f2.c) | Calls actor\_primary\_transition\_disabled\_zero\_stub\_e950, Char\_CheckObstacle, gate\_control\_request\_consumption\_by\_local\_input\_candidate |
| `func_006597A0` | `game` 006597A0 | 121 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls apply\_actor\_damage\_and\_classify\_authorized\_death\_or\_accumulated\_response\_candidate, refresh\_actor\_control\_and\_store\_explicit\_substate\_candidate, ... |
| `func_00661900` | `game` 00661900 | 121 | [player_38_f2.c](../../src/game/player/player_38_f2.c) | Calls release\_render\_work\_child\_matrix\_records\_candidate, func\_00620530, func\_00661AF0 |
| `func_00701600` | `game` 00701600 | 121 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_00700B80, func\_00701450 |
| `func_00707800` | `game` 00707800 | 121 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Called by func\_00706A10, func\_00707600 |
| `func_0058BD70` | `game` 0058BD70 | 122 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls activate\_actor\_animation\_track\_banks, maintain\_target\_chase\_goal\_with\_periodic\_proxy\_and\_ray\_admission\_candidate, S16\_ClampAbs |
| `route_actor_command_transition_result_or_retry_related_record_candidate` | `game` 005FFDF0 | 122 | [the other game's C](../../src/game/player/commands/commands.c#L52) | Runs an NPC's conversation turn while it lives; when it is dying or dead, notes that (state 3 or 4) and tells the others |
| `func_006220F0` | `game` 006220F0 | 122 | [movement_2.c](../../src/game/player/movement/movement_2.c) | Calls actor\_primary\_transition\_disabled\_zero\_stub\_e950, Char\_CheckObstacle, gate\_control\_request\_consumption\_by\_local\_input\_candidate |
| `func_0070EFD0` | `game` 0070EFD0 | 122 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_0070D990, func\_0070DA60. Calls Char\_IsOutOfGame, Thing\_GetPlayerDistance, func\_00710070 |
| `func_0070FE80` | `game` 0070FE80 | 122 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_0070CD70. Calls func\_00710070 |
| `func_00559050` | `game` 00559050 | 123 | [player_13.c](../../src/game/player/player_13.c) | Called by func\_00558740, func\_00602610, func\_00607140. Calls shorten\_segment\_endpoint\_across\_grid\_lists\_and\_global\_list\_copy\_contact\_type\_candidate |
| `func_0058B7E0` | `game` 0058B7E0 | 123 | [player_39_f2.c](../../src/game/player/player_39_f2.c) | Calls construct\_actor\_attached\_type32\_effect\_unless\_definition\_excludes\_candidate, func\_0058D640, func\_0058DA60 |
| `func_006595B0` | `game` 006595B0 | 123 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls apply\_actor\_damage\_and\_classify\_authorized\_death\_or\_accumulated\_response\_candidate, refresh\_actor\_control\_and\_store\_explicit\_substate\_candidate, ... |
| `func_0060A230` | `game` 0060A230 | 124 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_00633540` | `game` 00633540 | 124 | [player_2.c](../../src/game/player/player_2.c) | Called by Player\_UpdateVirus, func\_005A23B0. Calls restore\_actor\_by\_mode, clear\_gameplay\_ui\_owner\_gate\_and\_close\_candidate, Char\_DropHeldItems |
| `f2_func_00558E50` | `game` 00558E50 | 125 | [player_13.c](../../src/game/player/player_13.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_animation\_track\_flags\_82 |
| `func_00558440` | `game` 00559240 | 126 | [player_13.c](../../src/game/player/player_13.c) | Called by initialize\_numeric\_action27\_contact. Calls shorten\_segment\_endpoint\_across\_grid\_lists\_and\_global\_list\_copy\_contact\_type\_candidate |
| `func_00561A30` | `game` 00561A30 | 126 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls func\_00562600, func\_00562920 |
| `func_00567D90` | `game` 00567D90 | 127 | [struggle_4_f2.c](../../src/game/player/struggle/struggle_4_f2.c) | Calls Char\_TakeMotionChange, toggle\_camera\_override\_mode\_one\_to\_zero\_other\_modes\_to\_three\_candidate, choose\_actor\_gauge\_flag |
| `func_00602610` | `game` 00602610 | 127 | [player_f2.c](../../src/game/player/player_f2.c) | Calls actor\_primary\_transition\_disabled\_zero\_stub\_f680, lookup\_actor\_current\_descriptor\_motion\_variant\_entry\_candidate, reduce\_actor\_cdd\_low\_seven\_bit\_metric\_preserving\_high\_bit\_candidate |
| `func_00701870` | `game` 00701870 | 127 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Calls dispatch\_interaction\_update\_mode\_zero\_through\_five\_adapter\_candidate, tick\_actor\_animation\_tracks\_candidate, func\_00701F10 |
| `func_005D89C0` | `game` 005D89C0 | 128 | [player_20_f2.c](../../src/game/player/player_20_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate, func\_005D9DB0 |
| `func_0060C890` | `game` 0060C890 | 128 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_animation\_track\_flags\_82 |
| `func_006E8B00` | `game` 006E8B00 | 128 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_006E84A0. Calls decode\_three\_signed18bit\_xyz\_fields\_to\_integer\_words\_candidate, read\_low\_order\_integer\_bits, dispatch\_actor\_snapshot\_terminal |
| `func_006E90D0` | `game` 006E90D0 | 128 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by construct\_actor\_state\_message\_by\_opcode\_and\_update\_snapshot\_candidate. Calls encode\_float\_xyz, append\_low\_order\_integer\_bits, clear\_work\_byte45\_bit20\_candidate |
| `func_00607FA0` | `game` 00607FA0 | 129 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `service_room_entity_owner_changes_and_flush_queued_payloads` | `game` 006607E0 | 129 | [draft](../../src/game/player/player_4.c#L895) | Once a frame: sends the marks' changes (and the queued 5-byte messages) to the others |
| `func_00556BE0` | `game` 00556BE0 | 131 | [player_f2.c](../../src/game/player/player_f2.c) | Called by func\_00554C20. Calls Char\_CheckZonesAndIdle, apply\_ordered\_action\_two\_control\_resource\_target\_and\_repeat\_timing\_policy |
| `func_0055BCC0` | `game` 0055BCC0 | 131 | [player_f2.c](../../src/game/player/player_f2.c) | Calls Char\_SaveStart, reduce\_actor\_cdd\_low\_seven\_bit\_metric\_preserving\_high\_bit\_candidate |
| `func_00659C90` | `game` 00659C90 | 131 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Called by func\_006541C0 |
| `func_00606E40` | `game` 00606E40 | 132 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_animation\_track\_flags\_82 |
| `func_0070C3B0` | `game` 0070C3B0 | 132 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls S16\_ClampAbs, func\_0070E6D0, func\_00710070 |
| `func_0058D7B0` | `game` 0058D7B0 | 133 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Called by func\_0058B640. Calls Thing\_GetHeldObject, Thing\_GetPlayerAngle, clear\_class\_zero\_actor\_d2c\_word\_candidate |
| `func_006E9580` | `game` 006E9580 | 133 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by construct\_actor\_state\_message\_by\_opcode\_and\_update\_snapshot\_candidate. Calls encode\_float\_xyz, append\_low\_order\_integer\_bits, clear\_work\_byte45\_bit20\_candidate |
| `func_00634500` | `game` 00634500 | 134 | [player.c](../../src/game/player/player.c) | Called by Char\_TakePendingHit. Calls Char\_SaveStart |
| `func_006FABB0` | `game` 006FABB0 | 134 | [player_39_f2.c](../../src/game/player/player_39_f2.c) | Calls publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, publish\_actor\_pending\_interaction\_code\_candidate, display\_indexed\_task\_message\_without\_extra\_parameter\_candidate |
| `func_0056A5D0` | `game` 0056A5D0 | 135 | [player_f2.c](../../src/game/player/player_f2.c) | Called by func\_00569B70, func\_00569C70, func\_00569EB0. Calls build\_direction\_pair\_quaternion\_from\_normalized\_sum\_candidate |
| `Char_DoZoneAction` | `game` 00623C40 | 135 | [draft](../../src/game/player/movement/movement.c#L511) | A zone's action for the player (0xAB8 asked, 0xAB9 which): the step D\_006DD9B0 gives (while busy only some), or with b 0 and not walking, ... |
| `func_006272C0` | `game` 0062CD00 | 135 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Calls Thing\_GetPlayerBackAngle, derive\_actor\_ballistic\_duration\_from\_global\_acceleration\_height\_and\_initial\_velocity, select\_category\_motion\_with\_previous\_state\_blend\_and\_special\_initial\_frame\_policy |
| `f2_func_0065B2C0` | `game` 0065B2C0 | 135 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Called by f2\_func\_00656CA0. Calls Coll\_GetFloorHeight |
| `func_00638990` | `game` 00638990 | 136 | [player_f2.c](../../src/game/player/player_f2.c) | Called by Players\_Update. Calls Char\_SetUpPush, func\_00638BB0, func\_00637BE0 |
| `func_0065B0A0` | `game` 0065B0A0 | 136 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Called by func\_00654D70, func\_00655070, func\_006555E0. Calls Coll\_GetFloorHeight |
| `func_006FC910` | `game` 006FC910 | 136 | [player_41_f2.c](../../src/game/player/player_41_f2.c) | Calls publish\_actor\_pending\_interaction\_code\_candidate, publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, initialize\_confirmation\_selection\_and\_register\_draw\_callback\_candidate |
| `func_007043F0` | `game` 007043F0 | 136 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, flGetHierarchySI, Nav\_GetNodePos |
| `func_0070E4B0` | `game` 0070E4B0 | 136 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_0070C2B0, func\_0070C3B0, func\_0070D230. Calls configure\_actor\_animation\_track\_candidate, advance\_actor\_animation\_track\_and\_extract\_motion\_candidate |
| `func_0063F970` | `game` 0063F970 | 137 | [player_16.c](../../src/game/player/player_16.c) | Called by reset\_actor\_progression\_modifiers\_for\_configured\_actor\_count\_candidate |
| `func_0070C080` | `game` 0070C080 | 138 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Calls S16\_ClampAbs, func\_0070E6D0, func\_006050D0 |
| `func_006217B0` | `game` 006217B0 | 139 | [movement_2.c](../../src/game/player/movement/movement_2.c) | Calls actor\_primary\_transition\_disabled\_zero\_stub\_f680, actor\_primary\_transition\_disabled\_zero\_stub\_e950, Char\_CheckObstacle |
| `func_0060A420` | `game` 0060A420 | 140 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_006F65F0` | `game` 006F65F0 | 141 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, lookup\_record\_relocation\_descriptor\_by\_two\_keys\_and\_slot\_candidate, func\_006050D0 |
| `func_006F6940` | `game` 006F6940 | 141 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, EvFlag\_PutAsOurs, activate\_actor\_animation\_track\_banks |
| `func_00569C70` | `game` 00569C70 | 142 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet, tick\_actor\_animation\_tracks\_candidate, func\_0056A560 |
| `func_00708FE0` | `game` 00708FE0 | 142 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_00703AB0. Calls sample\_difficulty\_selector\_timer\_scale\_by\_actor\_parameter\_and\_global\_factor\_candidate, Thing\_GetHeldObject, ... |
| `func_00605930` | `game` 00605930 | 143 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, set\_resource\_instance\_high\_flag |
| `func_0063FBF0` | `game` 0063FBF0 | 143 | [player_15.c](../../src/game/player/player_15.c) | Called by func\_00640100. Calls ItemSlot\_ClearAllReservations, deactivate\_type\_four\_position\_records, Char\_DoZoneAction |
| `func_006E8E90` | `game` 006E8E90 | 143 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_006E84A0. Calls decode\_three\_signed18bit\_xyz\_fields\_to\_integer\_words\_candidate, read\_low\_order\_integer\_bits, dispatch\_actor\_snapshot\_terminal |
| `func_006FB7B0` | `game` 006FB7B0 | 143 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Calls publish\_actor\_pending\_interaction\_code\_candidate, publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, initialize\_confirmation\_selection\_and\_register\_draw\_callback\_candidate |
| `func_0063A470` | `game` 0063A470 | 144 | [player_2.c](../../src/game/player/player_2.c) | Called by func\_0063A6B0, func\_0063A750. Calls Char\_IsInFrontOf |
| `func_0065A7E0` | `game` 0065A7E0 | 144 | [player_40_f2.c](../../src/game/player/player_40_f2.c) | Called by func\_006582F0. Calls shorten\_segment\_endpoint\_across\_grid\_lists\_and\_global\_list\_copy\_contact\_type\_candidate, build\_up\_alignment\_quaternion\_for\_one\_or\_two\_modes\_candidate |
| `func_0063CA10` | `game` 0063CA10 | 146 | [player.c](../../src/game/player/player.c) | Called by Char\_TakePendingHit. Calls Char\_Get |
| `func_00702940` | `game` 00702940 | 146 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Called by func\_006FDE40. Calls sample\_difficulty\_selector\_timer\_scale\_by\_actor\_parameter\_and\_global\_factor\_candidate, Thing\_GetHeldObject, ... |
| `f2_func_005DA220` | `game` 005DA220 | 147 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Called by func\_005D5340. Calls Nav\_NextPoint, conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate, Coll\_IsBlockedOnGrid0 |
| `func_006039C0` | `game` 006039C0 | 147 | [player_f2.c](../../src/game/player/player_f2.c) | Calls Char\_GetLinked, Char\_SaveStart, Char\_FindItemSlot |
| `func_00605340` | `game` 00605340 | 147 | [push_and_scripted_9_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_9_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_006227C0` | `game` 006227C0 | 147 | [movement_2.c](../../src/game/player/movement/movement_2.c) | Calls Char\_CheckZonesAndIdle, turn\_actor\_yaw\_from\_f80\_and\_snap, ItemSlot\_PutAway |
| `func_006FA960` | `game` 006FA960 | 147 | [player_39_f2.c](../../src/game/player/player_39_f2.c) | Calls publish\_actor\_pending\_interaction\_code\_candidate, publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, initialize\_confirmation\_selection\_and\_register\_draw\_callback\_candidate |
| `func_0060CA90` | `game` 0060CA90 | 148 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `func_0062D730` | `game` 0062D730 | 148 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Calls select\_category\_motion\_with\_previous\_state\_blend\_and\_special\_initial\_frame\_policy, conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate, tick\_actor\_animation\_tracks\_candidate |
| `func_006FADD0` | `game` 006FADD0 | 148 | [player_39_f2.c](../../src/game/player/player_39_f2.c) | Calls Job\_Clear |
| `animate_follow_variant_seven_scalar_y_scale_and_shorter_first_curve_loop` | `game` 00560D50 | 149 | [player_3.c](../../src/game/player/player_3.c) | Its name says: animate follow variant seven scalar y scale and shorter first curve loop |
| `f2_func_00558BF0` | `game` 00558BF0 | 150 | [player_13.c](../../src/game/player/player_13.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_animation\_track\_flags\_82 |
| `func_006571B0` | `game` 006571B0 | 150 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls Thing\_GetPlayerBackAngle, tick\_actor\_animation\_tracks\_candidate, func\_0065A050 |
| `func_00579D40` | `game` 00579D40 | 151 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls activate\_actor\_animation\_track\_banks, create\_callback\_task, tick\_actor\_animation\_tracks\_candidate |
| `func_0060A960` | `game` 0060A960 | 152 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_0060EAF0` | `game` 0060EAF0 | 152 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `func_00654D70` | `game` 00654D70 | 152 | [player_9_f2.c](../../src/game/player/player_9_f2.c) | Calls activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate, func\_00659EA0 |
| `compose_related_actor_pair_node0d_pose_correction_from_timer_candidate` | `game` 0060F090 | 153 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Its name says: compose related actor pair node0d pose correction from timer |
| `run_normal_directed_reaction_launch_then_convert_to_vertical_landing_motion23` | `game` 0062C8B0 | 153 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Its name says: run normal directed reaction launch then convert to vertical landing motion23 |
| `func_0060B070` | `game` 0060B070 | 155 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_0062DDA0` | `game` 0062DDA0 | 155 | [player_45_f2.c](../../src/game/player/player_45_f2.c) | Called by choose\_response\_action. Calls heading\_to\_target\_aligned |
| `func_0055B390` | `game` 0055B390 | 157 | [player_f2.c](../../src/game/player/player_f2.c) | Calls test\_actor\_room\_owner\_authority\_when\_session\_submode\_requires\_it\_candidate, Thing\_MeasurePlayerDistance, func\_00611B60 |
| `animate_follow_variant_six_scalar_y_scale_and_two_looped_parameter_curves` | `game` 00560AD0 | 157 | [player_3.c](../../src/game/player/player_3.c) | Its name says: animate follow variant six scalar y scale and two looped parameter curves |
| `func_006F71B0` | `game` 006F71B0 | 157 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Called by func\_006F2B70. Calls Thing\_GetHeldObject, flip\_cached\_target\_bearing\_half\_turn\_and\_return\_signed16\_candidate, clear\_class\_zero\_actor\_d2c\_word\_candidate |
| `func_00648D30` | `game` 00648D30 | 158 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_animation\_track\_flags\_82 |
| `func_007111F0` | `game` 007111F0 | 158 | [player_39_f2.c](../../src/game/player/player_39_f2.c) | Calls publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, Job\_Clear, initialize\_confirmation\_selection\_and\_register\_draw\_callback\_candidate |
| `func_00605E60` | `game` 00605E60 | 160 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, set\_resource\_instance\_high\_flag |
| `func_006F5DE0` | `game` 006F5DE0 | 160 | [player_43_f2.c](../../src/game/player/player_43_f2.c) | Calls activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate, func\_006F7500 |
| `initialize_actor_animation_channel_in_selected_node_bank_candidate` | `game` 0055F660 | 161 | [player_2.c](../../src/game/player/player_2.c) | Its name says: initialize actor animation channel in selected node bank |
| `func_005D80E0` | `game` 005D80E0 | 161 | [player_20_f2.c](../../src/game/player/player_20_f2.c) | Calls conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate, snap\_actor\_to\_nearest\_point, func\_005D9860 |
| `func_00605590` | `game` 00605590 | 161 | [push_and_scripted_9_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_9_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_0064A6F0` | `game` 00652D30 | 161 | [player_f2.c](../../src/game/player/player_f2.c) | Called by func\_005BC430 |
| `func_00656530` | `game` 00656530 | 162 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls activate\_actor\_animation\_track\_banks, attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet, tick\_actor\_animation\_tracks\_candidate |
| `func_0060CF10` | `game` 0060CF10 | 165 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_00638BB0` | `game` 00638BB0 | 166 | [player_f2.c](../../src/game/player/player_f2.c) | Called by serialize\_actor\_state\_message\_candidate, func\_00638990, func\_00638EE0 |
| `func_00640A30` | `game` 00640A30 | 166 | [player_f2.c](../../src/game/player/player_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `f2_func_00558440` | `game` 00558440 | 167 | [player_2.c](../../src/game/player/player_2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `func_0057A1E0` | `game` 0057A1E0 | 167 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, func\_0057A6E0 |
| `func_0059FBD0` | `game` 0059FBD0 | 167 | [hurt.c](../../src/game/player/hurt/hurt.c) | Called by func\_0059CC00. Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_Get |
| `func_005D5DC0` | `game` 005D5DC0 | 167 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Calls test\_registry\_entity\_owned\_by\_current\_local\_actor, tick\_actor\_animation\_tracks\_candidate, S16\_ClampAbs |
| `func_005D7170` | `game` 005D7170 | 168 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls activate\_actor\_animation\_track\_banks, attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet, Nav\_NextPoint |
| `func_005D7540` | `game` 005D7540 | 168 | [player_38_f2.c](../../src/game/player/player_38_f2.c) | Calls PlayerFlag\_Put, activate\_actor\_animation\_track\_banks, attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet |
| `func_006081B0` | `game` 006081B0 | 168 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_006E92D0` | `game` 006E92D0 | 169 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_006E84A0. Calls decode\_three\_signed18bit\_xyz\_fields\_to\_integer\_words\_candidate, read\_low\_order\_integer\_bits, Thing\_GetHeldObject |
| `func_006FD720` | `game` 006FD720 | 170 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls resolve\_resource\_byte\_id\_table32, bind\_model\_slot\_to\_external\_pose\_and\_copy\_current\_pose, unbind\_model\_slot\_and\_clear\_external\_pose\_pointer |
| `func_005D8370` | `game` 005D8370 | 171 | [player_20_f2.c](../../src/game/player/player_20_f2.c) | Calls conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate, EvFlag\_PutAsOurs, attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet |
| `func_006060E0` | `game` 006060E0 | 172 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_006FC2D0` | `game` 006FC2D0 | 172 | [player_41_f2.c](../../src/game/player/player_41_f2.c) | Calls Job\_Clear, EvFlag\_PutAsOurs, func\_006FC580 |
| `func_00603C10` | `game` 00603C10 | 173 | [player_f2.c](../../src/game/player/player_f2.c) | Calls Char\_SaveStart, Char\_StartMotion, activate\_actor\_animation\_track\_banks |
| `emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate` | `game` 00637370 | 173 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Its name says: emit actor contact effect from random model node and related actor |
| `advance_face_motion_weights_and_apply_node_matrices_candidate` | `game` 00653100 | 173 | [player_f2.c](../../src/game/player/player_f2.c) | Its name says: advance face motion weights and apply node matrices |
| `func_0065FE20` | `game` 0065FE20 | 173 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Called by service\_linked\_contact\_packets\_dispatch. Calls FlagWord\_SetTold, Zone\_FindDoor, func\_00543A60 |
| `func_006E97A0` | `game` 006E97A0 | 173 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_006E84A0. Calls decode\_three\_signed18bit\_xyz\_fields\_to\_integer\_words\_candidate, read\_low\_order\_integer\_bits, Thing\_GetHeldObject |
| `func_005622F0` | `game` 005622F0 | 175 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, func\_005628D0 |
| `func_00659200` | `game` 00659200 | 175 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Called by hand\_actor\_over\_to\_target, func\_006541C0, func\_006544C0. Calls func\_006590F0 |
| `send_local_player_actor_full_or_auxiliary_state_event_candidate` | `game` 0065DB60 | 175 | [player_3.c](../../src/game/player/player_3.c) | Its name says: send local player actor full or auxiliary state event |
| `func_00678B10` | `game` 00678B10 | 175 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls resolve\_next\_route\_edge\_pose, save\_previous\_actor\_state\_enter\_requested\_state\_and\_initialize\_parameters\_candidate\_00678180, activate\_actor\_animation\_track\_banks |
| `func_00604720` | `game` 00604720 | 176 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Calls Char\_SaveStart, Char\_StartMotion, activate\_actor\_animation\_track\_banks |
| `construct_auxiliary_actor_with_alternate_behavior_and_optional_child_slot` | `game` 00662A00 | 176 | [draft](../../src/game/player/player_39_f2.c#L369) | REWRITE \| 60 words off (176 vs 176) \| confidence high \| next: the original re-reads the table record for every field and keeps two copies of the four-float block (reads it back from the actor) |
| `func_005D8CF0` | `game` 005D8CF0 | 177 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by Thing\_RunStrike, func\_005D4F40, func\_005D50A0. Calls test\_and\_apply\_related\_actor\_interaction\_admission\_candidate, func\_005D8C20, func\_005D9860 |
| `func_00620210` | `game` 00620210 | 177 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Calls Char\_CheckZonesAndIdle, enter\_substate\_b7\_from\_flag80\_and\_f78\_bit20, enter\_action\_two\_state15\_for\_selected\_character\_one\_candidate |
| `func_006448B0` | `game` 006448B0 | 177 | [player_f2.c](../../src/game/player/player_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `func_0058C9F0` | `game` 0058C9F0 | 179 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet, tick\_actor\_animation\_tracks\_candidate, func\_0058D2D0 |
| `func_0063FE30` | `game` 0063FE30 | 179 | [player_15.c](../../src/game/player/player_15.c) | Called by func\_00640100. Calls Char\_SaveStart, Char\_StartMotion, activate\_actor\_animation\_track\_banks |
| `actor_action_one_state24_request_wait_and_motion_candidate` | `game` 006450E0 | 179 | [player_47_f2.c](../../src/game/player/player_47_f2.c) | Its name says: actor action one state24 request wait and motion |
| `func_005D6450` | `game` 005D6450 | 180 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Calls activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate, Coll\_IsBlockedOnGrid0 |
| `func_0058CCC0` | `game` 0058CCC0 | 184 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls activate\_actor\_animation\_track\_banks, test\_actor\_and\_related\_flag176\_bit\_zero\_candidate, tick\_actor\_animation\_tracks\_candidate |
| `func_00558740` | `game` 00558740 | 186 | [player_13.c](../../src/game/player/player_13.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_animation\_track\_flags\_82 |
| `func_00655A30` | `game` 00655A30 | 186 | [player_9_f2.c](../../src/game/player/player_9_f2.c) | Calls ItemObj\_FindNearestPickup, hand\_actor\_over\_to\_target, activate\_actor\_animation\_track\_banks |
| `Char_UpdateFace` | `game` 005F64A0 | 188 | [draft](../../src/game/player/player.c#L1410) | Its name says: Char UpdateFace |
| `func_00705080` | `game` 00705080 | 188 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, Thing\_IsInView, func\_00708360 |
| `func_0055DA90` | `game` 0055DA90 | 189 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_animation\_track\_flags\_82 |
| `func_0058BF60` | `game` 0058BF60 | 189 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate, func\_0058D9D0 |
| `func_006541C0` | `game` 006541C0 | 189 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls Thing\_UpdateTargetRelation, conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate, enqueue\_work\_pointer\_with\_tags2\_7 |
| `func_00659990` | `game` 00659990 | 189 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls apply\_actor\_damage\_and\_classify\_authorized\_death\_or\_accumulated\_response\_candidate, initialize\_two\_twenty\_byte\_slots\_from\_one\_of\_four\_byte\_pairs\_candidate |
| `func_00634F40` | `game` 00634F40 | 190 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by Char\_UpdateHeadLook |
| `func_006F61C0` | `game` 006F61C0 | 190 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate, Coll\_GetFloorHeight |
| `func_006F55A0` | `game` 006F55A0 | 191 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls activate\_actor\_animation\_track\_banks, spawn\_actor\_effect\_c6\_with\_random\_mode\_count\_candidate, tick\_actor\_animation\_tracks\_candidate |
| `func_0070D230` | `game` 0070D230 | 193 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Calls conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate, spawn\_scaled\_effect\_by\_table, func\_0070E6D0 |
| `bind_primary_whole_model_motion_with_frame_blend_flags_and_initial_root_delta` | `game` 0055F170 | 194 | [player_2.c](../../src/game/player/player_2.c) | Its name says: bind primary whole model motion with frame blend flags and initial root delta |
| `func_0060A650` | `game` 0060A650 | 194 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `Char_CheckActionButton` | `game` 00624020 | 194 | [the other game's C](../../src/game/player/movement/movement.c#L1525) | The action button's requests (unkC78, unkC74) when o may act: a reaction pending, online select\_nearby\_eligible\_related\_actor\_and\_record\_request\_candidate's, Char\_DoZoneAction's (3), a pick-up (1: ... |
| `func_00647960` | `game` 00647960 | 194 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_00609F20` | `game` 00609F20 | 195 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_GetLinked, gate\_actor\_health\_adjustment\_and\_refresh\_remote\_class\_candidate, Char\_TakeMotionChange |
| `actor_action_one_state2e_motion_gate_and_bd0_handshake_candidate` | `game` 00647650 | 195 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Its name says: actor action one state2e motion gate and bd0 handshake |
| `func_006626F0` | `game` 006626F0 | 195 | [player_15.c](../../src/game/player/player_15.c) | Called by func\_00662DC0. Calls Npc\_Alloc, compact\_resource\_heap\_around\_two\_parameterized\_load\_calls\_candidate, refresh\_actor\_b9b\_class\_from\_flags\_and\_percentage\_candidate |
| `func_006FF250` | `game` 006FF250 | 195 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Calls clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate, Thing\_IsInView |
| `func_00708040` | `game` 00708040 | 195 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls dispatch\_contact\_effect\_for\_stored\_reference\_and\_clear\_target\_class\_word\_candidate, Player\_CountHit, EvFlag\_PutAsOurs |
| `func_00701BF0` | `game` 00701BF0 | 196 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls dispatch\_contact\_effect\_for\_stored\_reference\_and\_clear\_target\_class\_word\_candidate, Player\_CountHit, EvFlag\_PutAsOurs |
| `func_0070DA60` | `game` 0070DA60 | 196 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_0070BA50, func\_0070BB10, func\_0070BCC0. Calls test\_and\_apply\_related\_actor\_interaction\_admission\_candidate, func\_0070F9B0, func\_0070EFD0 |
| `func_005D4540` | `game` 005D4540 | 197 | [action_step_starts.c](../../src/game/player/commands/action_step_starts.c) | Calls PlayerFlag\_Put, Thing\_UpdateTargetRelation, decrement\_actor\_c2e\_timer |
| `func_0058D2D0` | `game` 0058D2D0 | 198 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Called by func\_0058BA50, func\_0058BB30, func\_0058BCD0. Calls test\_and\_apply\_related\_actor\_interaction\_admission\_candidate, func\_0058D260, func\_0058D640 |
| `configure_actor_motion_with_node_layout_admission_candidate` | `game` 005A3D70 | 200 | [player_13.c](../../src/game/player/player_13.c) | Its name says: configure actor motion with node layout admission |
| `func_0063E650` | `game` 0063E650 | 200 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Called by nudge\_actor\_by\_surface\_offset. Calls func\_0063E350, func\_0063E590 |
| `func_0070D670` | `game` 0070D670 | 200 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Calls conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate, EvFlag\_PutAsOurs, func\_0070E890 |
| `MotEvent_Effect` | `game` 0056B150 | 202 | [draft](../../src/game/player/motion_events/motion_events_2.c#L165) | A hit or effect at a frame of the players' motion events |
| `func_00607310` | `game` 00607310 | 203 | [push_and_scripted_11_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_11_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `Char_StepWalk` | `game` 00641080 | 204 | [the other game's C](../../src/game/player/player.c#L4125) | Action 1, steps 3-5: walking (turning left 4, right 5), its motion 0x2003 at the walking speed |
| `func_00632420` | `game` 00632420 | 205 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Called by Char\_PickAimTarget |
| `func_005798A0` | `game` 005798A0 | 207 | [player_38_f2.c](../../src/game/player/player_38_f2.c) | Calls initialize\_animation\_channel, blend\_actor\_primary\_and\_secondary\_channel\_nodes\_candidate, activate\_actor\_animation\_track\_banks |
| `func_00629A80` | `game` 00629A80 | 208 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Calls Thing\_UpdateTargetDistance, heading\_to\_target\_aligned, decrement\_actor\_c2e\_timer |
| `func_006F23F0` | `game` 006F23F0 | 209 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Called by func\_006F2740. Calls build\_previous\_current\_next\_route\_node, sample\_route\_point\_with\_random\_xz\_jitter\_and\_endpoint\_result\_candidate, write\_record\_position |
| `func_00640410` | `game` 00640410 | 211 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Called by Players\_Update, reset\_player\_frame\_and\_step. Calls sample\_actor\_surface\_height\_type81\_candidate, Char\_UpdateFloor, increment\_actor\_counter\_d2c\_unless\_disabled |
| `func_00639F40` | `game` 00639F40 | 212 | [player.c](../../src/game/player/player.c) | Called by postprocess\_eight\_actor\_slots\_room\_motion\_state\_and\_authority\_statistics\_candidate, func\_00651660. Calls Coll\_GetFloorHeight, Char\_SaveStart |
| `func_00647EA0` | `game` 00647EA0 | 212 | [player_5.c](../../src/game/player/player_5.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `func_0063BEF0` | `game` 0063BEF0 | 213 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_00617530, func\_00617CA0, func\_00618BA0. Calls request\_authority\_actor\_controller\_vibration\_pattern\_from\_selector\_or\_resource\_candidate, ... |
| `func_0070CA10` | `game` 0070CA10 | 213 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls test\_actor\_and\_related\_flag176\_bit\_zero\_candidate, func\_0070DA60, func\_0070E890 |
| `func_00603ED0` | `game` 00603ED0 | 216 | [player_f2.c](../../src/game/player/player_f2.c) | Calls Char\_SaveStart, Char\_StartMotion, activate\_actor\_animation\_track\_banks |
| `blend_six_face_matrix_banks_and_rebuild_basis_candidate` | `game` 006533C0 | 217 | [player_f2.c](../../src/game/player/player_f2.c) | Its name says: blend six face matrix banks and rebuild basis |
| `func_006985B0` | `game` 006985B0 | 218 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls Thing\_GetPlayerDistance, decrement\_actor\_c2e\_timer, apply\_local\_motion\_offset\_through\_actor |
| `func_006FE8B0` | `game` 006FE8B0 | 218 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls Thing\_PickTarget, Nav\_NeighbourToward, tick\_actor\_animation\_tracks\_candidate |
| `func_007031F0` | `game` 007031F0 | 219 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_006FDE40. Calls read\_cached\_target\_auxiliary\_byte\_unless\_actor\_flag10\_candidate, Coll\_IsBlockedOnGrid0, apply\_three\_signed\_angles\_to\_selected\_model\_node\_matrix40 |
| `func_007092A0` | `game` 007092A0 | 219 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_00703AB0. Calls read\_cached\_target\_auxiliary\_byte\_unless\_actor\_flag10\_candidate, Coll\_IsBlockedOnGrid0, apply\_three\_signed\_angles\_to\_selected\_model\_node\_matrix40 |
| `func_005D6840` | `game` 005D6840 | 220 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls activate\_actor\_animation\_track\_banks, S16\_ClampAbs, tick\_actor\_animation\_tracks\_candidate |
| `func_00705BD0` | `game` 00705BD0 | 221 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Calls test\_actor\_room\_owner\_authority\_when\_session\_submode\_requires\_it\_candidate, Thing\_PickTarget, Thing\_IsInView |
| `func_00709870` | `game` 00709870 | 221 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Calls animation\_event\_crosses\_frame\_candidate\_00543460, func\_00709C60, func\_00709E40 |
| `func_00658700` | `game` 00658700 | 222 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate, lookup\_record\_relocation\_descriptor\_by\_two\_keys\_and\_slot\_candidate, tick\_actor\_animation\_tracks\_candidate |
| `func_006454E0` | `game` 006454E0 | 223 | [player_5.c](../../src/game/player/player_5.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `service_action_five_secondary_one_two_metric_and_extended_recovery_states` | `game` 00568200 | 225 | [struggle_f2.c](../../src/game/player/struggle/struggle_f2.c) | Its name says: service action five secondary one two metric and extended recovery states |
| `probe_oriented_lateral_segment_and_admit_turn_on_height_or_missing_contact_candidate` | `game` 006304E0 | 225 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Its name says: probe oriented lateral segment and admit turn on height or missing contact |
| `func_006FFD50` | `game` 006FFD50 | 225 | [player_43_f2.c](../../src/game/player/player_43_f2.c) | Calls attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet, tick\_actor\_animation\_tracks\_candidate, Thing\_PickTarget |
| `func_006FB080` | `game` 006FB080 | 226 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Calls test\_inventory\_resource\_ID\_low\_byte, publish\_actor\_pending\_interaction\_code\_candidate, publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate |
| `func_006FC580` | `game` 006FC580 | 226 | [player_41_f2.c](../../src/game/player/player_41_f2.c) | Called by func\_006FC2D0 |
| `func_007046E0` | `game` 007046E0 | 227 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls Thing\_PickTarget, Nav\_NeighbourToward, tick\_actor\_animation\_tracks\_candidate |
| `func_006516C0` | `game` 006516C0 | 228 | [player_2.c](../../src/game/player/player_2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_0065CCD0` | `game` 0065CCD0 | 228 | [player_5.c](../../src/game/player/player_5.c) | Calls EvFlag\_Set, EvFlag\_Clear, FlagWord\_Set |
| `func_00661AF0` | `game` 00661AF0 | 228 | [player_38_f2.c](../../src/game/player/player_38_f2.c) | Called by func\_00661900. Calls sample\_scene\_track\_group\_into\_piece\_scale\_translation\_and\_angle\_channels, Key\_Interpolate, sample\_texture\_offsets |
| `func_00666FE0` | `game` 00666FE0 | 228 | [player_3.c](../../src/game/player/player_3.c) | Calls Thing\_GetPlayerDistance, decrement\_actor\_c2e\_timer, enqueue\_work\_pointer\_with\_tags2\_7 |
| `func_005D8620` | `game` 005D8620 | 229 | [player_20_f2.c](../../src/game/player/player_20_f2.c) | Calls conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate, EvFlag\_PutAsOurs, attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet |
| `func_0070EC30` | `game` 0070EC30 | 230 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_0070B4E0. Calls advance\_actor\_animation\_track\_and\_extract\_motion\_candidate, Char\_IsOutOfGame, Thing\_GetPlayerDistance |
| `func_006FB410` | `game` 006FB410 | 232 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Calls test\_inventory\_resource\_ID\_low\_byte, publish\_actor\_pending\_interaction\_code\_candidate, publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate |
| `func_005EA8B0` | `game` 005F7A10 | 233 | [player.c](../../src/game/player/player.c) | Calls request\_actor\_sound\_on\_primary\_animation\_frame\_crossing\_candidate |
| `transition_substates_0f_10_34_from_selector_gates_candidate` | `game` 00624940 | 233 | [movement_2.c](../../src/game/player/movement/movement_2.c) | Its name says: transition substates 0f 10 34 from selector gates |
| `f2_func_0065ACF0` | `game` 0065ACF0 | 236 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Called by func\_006541C0. Calls Coll\_GetFloorHeight |
| `postprocess_eight_actor_slots_room_motion_state_and_authority_statistics_candidate` | `game` 0063F040 | 238 | [draft](../../src/game/player/player_12.c#L563) | Once a frame, after the players' update: their motions, and the play record |
| `func_006FD9D0` | `game` 006FD9D0 | 239 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls bind\_model\_slot\_to\_external\_pose\_and\_copy\_current\_pose |
| `func_005D99E0` | `game` 005D99E0 | 241 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_005D4540. Calls Thing\_GetHeldObject, clear\_class\_zero\_actor\_d2c\_word\_candidate, apply\_actor\_damage\_and\_classify\_authorized\_death\_or\_accumulated\_response\_candidate |
| `func_005F8070` | `game` 005F8070 | 243 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls Thing\_UpdateTargetDistance, decrement\_actor\_c2e\_timer, conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate |
| `func_005F8440` | `game` 005F8440 | 243 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls probe\_four\_cardinal\_surfaces\_and\_return\_selected\_yaw\_difference\_candidate, build\_up\_alignment\_quaternion\_for\_one\_or\_two\_modes\_candidate, clear\_actor\_61c3e0\_compact\_tracking\_history\_fields |
| `func_00655070` | `game` 00655070 | 243 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate, S16\_ClampAbs |
| `func_007056D0` | `game` 007056D0 | 244 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Calls Thing\_PickTarget, tick\_actor\_animation\_tracks\_candidate, gate\_related\_actor\_admission\_by\_room\_owner\_authority\_candidate |
| `func_00638F60` | `game` 00638F60 | 245 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Called by func\_00640410 |
| `func_0060D400` | `game` 0060D400 | 246 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_animation\_track\_flags\_82 |
| `func_006413B0` | `game` 006413B0 | 248 | [player.c](../../src/game/player/player.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_006FBAE0` | `game` 006FBAE0 | 248 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Calls Job\_Clear, create\_callback\_task, resolve\_resource\_byte\_id\_table32 |
| `consume_actor_cooperation_request_kind2_candidate` | `game` 006244F0 | 250 | [the other game's C](../../src/game/player/movement/movement.c#L965) | A character's pending hit (unkC64 2): what hit it (unkC65) decides the reaction |
| `func_006F7B90` | `game` 006F7B90 | 250 | [player_41_f2.c](../../src/game/player/player_41_f2.c) | Calls bind\_model\_slot\_to\_external\_pose\_and\_copy\_current\_pose, unbind\_model\_slot\_and\_clear\_external\_pose\_pointer, func\_005436F0 |
| `func_005D8FC0` | `game` 005D8FC0 | 253 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_005D5920, f2\_func\_005D6060, func\_005D8CF0. Calls test\_and\_apply\_related\_actor\_interaction\_admission\_candidate, func\_005D9860 |
| `actor_action_one_states43_66_offset_motion2021_recovery_candidate` | `game` 00647090 | 253 | [player_5.c](../../src/game/player/player_5.c) | Its name says: actor action one states43 66 offset motion2021 recovery |
| `f2_func_0060DD80` | `game` 0060DD80 | 254 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_0063DA40` | `game` 0063DA40 | 255 | [player.c](../../src/game/player/player.c) | Called by tick\_original\_options\_edit\_defaults\_quit. Calls ItemSlot\_ClearReservations, restore\_actor\_by\_mode, Char\_DropHeldItems |
| `func_00544990` | `game` 00544990 | 257 | [player_15.c](../../src/game/player/player_15.c) | Called by func\_0054A040. Calls trace\_contact\_surface, query\_grid\_b\_first\_list\_with\_triangle\_segment\_hit\_candidate, Coll\_PutOnFloor |
| `func_005F3C90` | `game` 00600040 | 258 | [the other game's C](../../src/game/player/commands/commands_3.c#L142) | Finds what the NPC looks for (0xFCD's way, 0xFF6) into 0x1024: 0 the player numbered, 1 the character, 2 the NPC of that model, 3 the thing of that kind, 4/5 the nearest/farthest player in its room ... |
| `func_005F7600` | `game` 005F7600 | 259 | [player.c](../../src/game/player/player.c) | Called by Char\_UpdateFace. Calls hit\_cap\_pk, Coll\_SphereCapsule |
| `func_00631EE0` | `game` 00631EE0 | 259 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Called by update\_held\_item. Calls request\_authority\_actor\_controller\_vibration\_pattern\_from\_selector\_or\_resource\_candidate, select\_actor\_weapon\_wmd\_channel\_set\_and\_reset\_curve\_completion\_candidate, ... |
| `func_00636CB0` | `game` 00636CB0 | 259 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Called by consume\_actor\_content\_one\_nine\_eight\_with\_parameterized\_instance\_paths\_candidate. Calls get\_resource\_action\_class\_as\_signed\_byte\_adapter\_candidate |
| `actor_action_one_state3a_contact_bounded_root_compensation_candidate` | `game` 0064D1A0 | 261 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Its name says: actor action one state3a contact bounded root compensation |
| `func_00703AB0` | `game` 00703AB0 | 261 | [player_39_f2.c](../../src/game/player/player_39_f2.c) | Calls Thing\_GetPlayerDistance, decrement\_actor\_c2e\_timer, send\_once\_actor\_event\_from\_four\_scenario\_tables\_candidate |
| `func_00707A70` | `game` 00707A70 | 261 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls dispatch\_interaction\_update\_mode\_zero\_through\_five\_adapter\_candidate, classify\_interaction\_status\_from\_room\_masks\_and\_scene\_slot\_state\_candidate, ... |
| `func_0060E6C0` | `game` 0060E6C0 | 265 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `func_006FF7F0` | `game` 006FF7F0 | 265 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls Thing\_PickTarget, tick\_actor\_animation\_tracks\_candidate, gate\_related\_actor\_admission\_by\_room\_owner\_authority\_candidate |
| `f2_func_006567C0` | `game` 006567C0 | 266 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate, attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet |
| `func_0062C280` | `game` 0062C280 | 268 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Calls select\_category\_motion\_with\_previous\_state\_blend\_and\_special\_initial\_frame\_policy, tick\_actor\_animation\_tracks\_candidate, activate\_actor\_animation\_track\_banks |
| `func_0070E070` | `game` 0070E070 | 269 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_0070B4E0. Calls Thing\_GetHeldObject, initialize\_two\_twenty\_byte\_slots\_from\_one\_of\_four\_byte\_pairs\_candidate, ... |
| `func_00646040` | `game` 00646040 | 271 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `func_006544C0` | `game` 006544C0 | 272 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls EvFlag\_PutAsOurs, func\_0065A670, func\_0065AB10 |
| `func_006FE190` | `game` 006FE190 | 273 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Calls clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, func\_00615170, func\_00701F10 |
| `func_006555E0` | `game` 006555E0 | 275 | [player_9_f2.c](../../src/game/player/player_9_f2.c) | Calls ItemObj\_FindNearestPickup, hand\_actor\_over\_to\_target, activate\_actor\_animation\_track\_banks |
| `func_0060F300` | `game` 0060F300 | 276 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Called by func\_00608D70. Calls Char\_GetLinked |
| `func_00569EB0` | `game` 00569EB0 | 286 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls activate\_actor\_animation\_track\_banks, create\_callback\_task, tick\_actor\_animation\_tracks\_candidate |
| `func_00554C20` | `game` 00554C20 | 289 | [player_f2.c](../../src/game/player/player_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `actor_action_one_state5f_anchor_motion_and_model_root_compensation_candidate` | `game` 00643D20 | 290 | [player_5.c](../../src/game/player/player_5.c) | Its name says: actor action one state5f anchor motion and model root compensation |
| `func_0070CD70` | `game` 0070CD70 | 291 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls animation\_event\_crosses\_frame\_candidate\_00543460, func\_0070E6D0, func\_0070E890 |
| `func_00711470` | `game` 00711470 | 293 | [player_39_f2.c](../../src/game/player/player_39_f2.c) | Calls publish\_actor\_pending\_interaction\_code\_candidate, initialize\_confirmation\_selection\_and\_register\_draw\_callback\_candidate, display\_indexed\_task\_message\_and\_two\_confirmation\_strings\_candidate |
| `func_005D5920` | `game` 005D5920 | 295 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Calls activate\_actor\_animation\_track\_banks, conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate, tick\_actor\_animation\_tracks\_candidate |
| `func_0060ABC0` | `game` 0060ABC0 | 297 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_TakeMotionChange, or\_primary\_animation\_track\_flags\_82, Char\_StartMotionRef |
| `func_00706A10` | `game` 00706A10 | 297 | [player_9_f2.c](../../src/game/player/player_9_f2.c) | Calls classify\_interaction\_status\_from\_room\_masks\_and\_scene\_slot\_state\_candidate, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, ... |
| `func_00629DC0` | `game` 00629DC0 | 298 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Calls build\_up\_alignment\_quaternion\_for\_one\_or\_two\_modes\_candidate, Coll\_GetFloorHeight, func\_0062FD50 |
| `func_0062BDD0` | `game` 0062BDD0 | 298 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Calls select\_category\_motion\_with\_previous\_state\_blend\_and\_special\_initial\_frame\_policy, activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate |
| `Char_UpdateBleedPoison` | `game` 00633C30 | 298 | [the other game's C](../../src/game/player/player.c#L1635) | Bleeding (0xBA0 & 1: 1 damage every 20 frames) and poison (& 2: 5 every 60, for a random 40-150 seconds, then it wears off), while above 1 health; 0x18 cleared while alive |
| `func_006E84A0` | `game` 006E84A0 | 300 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Calls func\_006E8B00, func\_006E8E90, func\_006E92D0 |
| `func_00561240` | `game` 00561240 | 301 | [player_3.c](../../src/game/player/player_3.c) | Calls shorten\_segment\_endpoint\_across\_grid\_lists\_and\_global\_list\_copy\_contact\_type\_candidate, query\_grid\_b\_first\_list\_with\_triangle\_segment\_hit\_candidate, func\_00620530 |
| `func_0070F340` | `game` 0070F340 | 302 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_0070B4E0. Calls advance\_actor\_animation\_track\_and\_extract\_motion\_candidate, conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate, func\_0070E4B0 |
| `func_00556720` | `game` 00556720 | 303 | [player_f2.c](../../src/game/player/player_f2.c) | Called by apply\_ordered\_action\_two\_control\_resource\_target\_and\_repeat\_timing\_policy, func\_00554C20, func\_00555740. Calls Char\_CheckZonesAndIdle, Char\_TakeOutItem, Char\_GetHeldWeaponKind |
| `func_006441B0` | `game` 006441B0 | 305 | [player_5.c](../../src/game/player/player_5.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `func_00604250` | `game` 00604250 | 307 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Calls Char\_SaveStart, Char\_StartMotion, activate\_actor\_animation\_track\_banks |
| `Char_TiltToGround` | `game` 00639500 | 309 | [draft](../../src/game/player/player.c#L2243) | Tilts o to the ground under it (when 0x548 bit 0 is on; players and NPCs start it when 0xBA0 bit 3 is set): three floor heights around it give the slope, and the matrix is blended toward it by unkB90 ... |
| `func_00703EF0` | `game` 00703EF0 | 310 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, func\_00615170, func\_00708360 |
| `func_00600A70` | `game` 00600A70 | 313 | [commands_f2.c](../../src/game/player/commands/commands_f2.c) | Called by func\_006A09D0, func\_006A4660, func\_006A4BB0. Calls resolve\_interaction\_pose\_through\_two\_id\_banks\_candidate, queue\_actor\_control\_publication\_mode\_candidate, Npc\_SetState |
| `func_0055CD70` | `game` 0055CD70 | 314 | [player_39_f2.c](../../src/game/player/player_39_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `evaluate_timeline_pose_as_single_key_or_quadratic_position_and_degree_angles` | `game` 005444A0 | 316 | [player_15.c](../../src/game/player/player_15.c) | Its name says: evaluate timeline pose as single key or quadratic position and degree angles |
| `f2_func_006482D0` | `game` 006482D0 | 318 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_animation\_track\_flags\_82 |
| `func_006A3FA0` | `game` 006A3FA0 | 320 | [player_f2.c](../../src/game/player/player_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_0060C370` | `game` 0060C370 | 325 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, refresh\_actor\_b9b\_class\_from\_flags\_and\_percentage\_candidate |
| `func_00662DC0` | `game` 00662DC0 | 325 | [player_3.c](../../src/game/player/player_3.c) | Called by finalize\_room\_loading\_and\_recreate\_actor\_resource\_instances\_candidate. Calls register\_unique\_room\_entity\_kind\_and\_id\_in\_first\_free\_slot, ... |
| `Char_GetTurnSpeed` | `game` 00632DA0 | 326 | [draft](../../src/game/player/player.c#L3748) | How fast the character turns this frame (0x10000 a turn): by its action, condition and weapon, doubled at 30 fps; while aiming (0xBA0 & 0x2000) scaled by how far it has to turn |
| `Char_CheckObstacle` | `game` 00623720 | 327 | [draft](../../src/game/player/movement/movement.c#L335) | What is ahead (Char\_ProbeAhead's kinds, 55 ahead, 75 in danger, behind when backing): 0x20 at a step, ledge or the like starts climbing it (1/0x13, 0x47, 0x14, 0x3B, 0x56-0x58); then a wall 96 ahead ... |
| `func_0062B8A0` | `game` 0062B8A0 | 332 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Calls select\_category\_motion\_with\_previous\_state\_blend\_and\_special\_initial\_frame\_policy, activate\_actor\_animation\_track\_banks, attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet |
| `func_006427B0` | `game` 006427B0 | 333 | [player.c](../../src/game/player/player.c) | Called by Char\_StepToDoorSpot. Calls Char\_StartMotion, Char\_GetMotionRef, Char\_UnpackMotionRef |
| `func_0064CC50` | `game` 0064CC50 | 340 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `func_00653900` | `game` 00653900 | 342 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls or\_primary\_animation\_track\_flags\_82, select\_all\_track\_motion\_from\_actor\_bank51c\_adapter\_candidate\_0055E740, activate\_actor\_animation\_track\_banks |
| `func_0060BE10` | `game` 0060BE10 | 344 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_animation\_track\_flags\_82 |
| `func_006487D0` | `game` 006487D0 | 344 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_0063F060` | `game` 00645860 | 347 | [player_5.c](../../src/game/player/player_5.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, set\_actor\_flag\_10000\_and\_local\_status\_byte\_on\_authority\_candidate |
| `func_0064D5C0` | `game` 0064D5C0 | 351 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls Char\_GetHeldWeaponKind, Char\_TakeMotionChange, Char\_SaveStart |
| `Coll_SphereCapsule` | `game` 005F7070 | 353 | [draft](../../src/game/player/player.c#L1201) | Whether a sphere at p of radius r touches capsule c; if so out is where p is pushed out to (c's radius from its axis, or from the end it is past) |
| `func_0060B880` | `game` 0060B880 | 353 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_animation\_track\_flags\_82 |
| `pack_actor_transition_selector_message_and_update_local_record_mirror_candidate` | `game` 00663D10 | 356 | [the other game's C](../../src/game/player/player_4.c#L1146) | Sends an NPC's state (kinds 0-7) to the other players, keeping its D\_3614F0 record up to date |
| `func_006F45C0` | `game` 006F45C0 | 364 | [player_21_f2.c](../../src/game/player/player_21_f2.c) | Calls activate\_actor\_animation\_track\_banks, flGetHierarchySI, Nav\_NeighbourToward |
| `func_005D4860` | `game` 005D4860 | 372 | [action_step_starts.c](../../src/game/player/commands/action_step_starts.c) | Calls EvFlag\_PutAsOurs, conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate, func\_005D98B0 |
| `func_00702C10` | `game` 00702C10 | 373 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_00701BF0. Calls Char\_FindFloor, Thing\_RotateVector |
| `Char_StepDoor` | `game` 006434F0 | 376 | [draft](../../src/game/player/player.c#L4669) | Going through a door (collision\_proxy\_classify\_kind\_zero\_room\_mask\_contact\_and\_publish\_target\_candidate set it up): (0) stands where it should, (1-3) Char\_StepToDoorSpot until (4) the door motion ... |
| `Char_CheckTurn` | `game` 00622BE0 | 389 | [the other game's C](../../src/game/player/movement/movement.c#L640) | Turning (left 8, right 4 in 0xF80): standing turns at once; walking and the other motions turn their way, pressed (0xF78) for a quick turn, held (act[2] 1) to keep turning |
| `func_0055BF00` | `game` 0055BF00 | 390 | [player_f2.c](../../src/game/player/player_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_006F3B10` | `game` 006F3B10 | 391 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, Thing\_PickTarget, activate\_actor\_animation\_track\_banks |
| `func_00651A50` | `game` 00651A50 | 395 | [player_2.c](../../src/game/player/player_2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `instantiate_table_driven_render_effect_or_delayed_effect_spawner` | `game` 00661170 | 396 | [player_43_f2.c](../../src/game/player/player_43_f2.c) | Its name says: instantiate table driven render effect or delayed effect spawner |
| `func_005CAB40` | `game` 005CAB40 | 403 | [player_6.c](../../src/game/player/player_6.c) | Called by func\_00694970. Calls TalkCond\_TimerRunning, TalkCond\_TimerValue, TalkCond\_HasItem |
| `func_006098B0` | `game` 006098B0 | 411 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_GetLinked, Char\_SaveStart, Char\_StartMotion |
| `construct_actor_state_message_by_opcode_and_update_snapshot_candidate` | `game` 006E7E20 | 414 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Its name says: construct actor state message by opcode and update snapshot |
| `func_00652080` | `game` 00652080 | 416 | [player_2.c](../../src/game/player/player_2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_006643E0` | `game` 006643E0 | 428 | [player_3.c](../../src/game/player/player_3.c) | Calls func\_00594380 |
| `Face_UpdateEyes` | `game` 005F6790 | 444 | [draft](../../src/game/player/player.c#L1029) | Turns face n's eyes: each bone of each eye toward a point ahead of the head, pulled by its motion and drifting (0xE58), within its limits |
| `func_00628FB0` | `game` 00628FB0 | 446 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Calls create\_orange\_light\_task, sample\_child\_transform\_with\_flags\_and\_actor\_offsets\_candidate, release\_render\_work\_child\_matrix\_records\_candidate |
| `func_007062D0` | `game` 007062D0 | 463 | [player_9_f2.c](../../src/game/player/player_9_f2.c) | Calls Thing\_IsInView, tick\_actor\_animation\_tracks\_candidate, step\_actor\_heading\_to\_point |
| `func_00706EC0` | `game` 00706EC0 | 464 | [player_9_f2.c](../../src/game/player/player_9_f2.c) | Calls Thing\_IsInView, tick\_actor\_animation\_tracks\_candidate, step\_actor\_heading\_to\_point |
| `func_00700430` | `game` 00700430 | 465 | [player_9_f2.c](../../src/game/player/player_9_f2.c) | Calls Thing\_IsInView, tick\_actor\_animation\_tracks\_candidate, step\_actor\_heading\_to\_point |
| `func_00646710` | `game` 00646710 | 466 | [player_3.c](../../src/game/player/player_3.c) | Calls Char\_TakeMotionChange, refresh\_actor\_b9b\_class\_from\_flags\_and\_percentage\_candidate, Char\_SaveStart |
| `func_00700D00` | `game` 00700D00 | 466 | [player_9_f2.c](../../src/game/player/player_9_f2.c) | Calls Thing\_IsInView, tick\_actor\_animation\_tracks\_candidate, step\_actor\_heading\_to\_point |
| `func_00608D70` | `game` 00608D70 | 489 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_GetLinked, Char\_TakeMotionChange, Char\_SaveStart |
| `Char_StepToDoorSpot` | `game` 00642CF0 | 510 | [draft](../../src/game/player/player.c#L4772) | Getting o to the spot (unkC34) and heading (unkC4C) before a door's motion (how: 0 walking, 1 ..., 2 / 3 other motions): turning on the spot if it's near (0xF2: in unk12 frames), else turning towards ... |
| `func_00641F50` | `game` 00641F50 | 533 | [player.c](../../src/game/player/player.c) | Calls clear\_actor\_action\_latches\_and\_send\_compact\_sequenced\_event\_candidate, Char\_SaveStart, serialize\_actor\_state\_message\_candidate |
| `func_00608450` | `game` 00608450 | 582 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_GetLinked, Char\_TakeMotionChange, Char\_SaveStart |
| `serialize_actor_state_message_candidate` | `game` 0065D140 | 646 | [draft](../../src/game/player/player_6.c#L572) | Its name says: serialize actor state message |
| `rebuild_target_distance_bearing_admission_caches_and_sorted_lists_candidate` | `game` 006B3800 | 716 | [draft](../../src/game/player/player_11.c#L484) | Its name says: rebuild target distance bearing admission caches and sorted lists |
| `func_00637BE0` | `game` 00637BE0 | 858 | [player.c](../../src/game/player/player.c) | Called by func\_00638990. Calls Char\_SaveStart, Char\_StartMotion, activate\_actor\_animation\_track\_banks |
| `Char_UpdateHeadLook` | `game` 00635270 | 883 | [draft](../../src/game/player/player.c#L507) | Where the head looks (mode, from the caller; forced to 0 while hurt (0xBA0 0x8038), and on motions with 0x211 bits 0x18 it is taken as already done): 0 back to the motion's own turn, 1 at the nearest ... |
| `func_00602AD0` | `game` 00602AD0 | 953 | [player_f2.c](../../src/game/player/player_f2.c) | Calls Char\_GetLinked, Char\_SaveStart, Char\_CheckObstacle |
| `func_00664A90` | `game` 00664A90 | 1,004 | [player_3.c](../../src/game/player/player_3.c) | Calls Thing\_PickTarget, request\_actor\_sound\_on\_primary\_animation\_frame\_crossing\_candidate, crossing\_gated\_position\_audio\_with\_optional\_random\_range\_candidate |
| `func_0064A8A0` | `game` 0064A8A0 | 1,098 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `f2_func_00665A40` | `game` 00665A40 | 1,350 | [player_3.c](../../src/game/player/player_3.c) | Calls request\_actor\_sound\_on\_primary\_animation\_frame\_crossing\_candidate, crossing\_gated\_collision\_flag\_and\_descriptor\_update\_candidate, crossing\_gated\_actor\_action\_from\_saved\_abb\_byte\_candidate |
| `func_0065DE20` | `game` 0065DE20 | 1,359 | [player_3.c](../../src/game/player/player_3.c) | Calls get\_actor\_d90\_unsigned\_halfword, actor\_gauge\_threshold\_adapter\_for\_zero\_fifty\_eighty\_ninety\_percent\_candidate, Char\_GetHeldWeaponKind |
| `func_00649310` | `game` 00649310 | 1,378 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |

## Game: rooms

Collision, room objects and lighting.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_0067ED70` | `game` 0068C820 | 16 | [draft](../../src/game/rooms/lights/lights.c#L78) | Called by func\_005BA390 |
| `RoomObj_BuildBlockedGrid` | `game` 00689E90 | 33 | [the other game's C](../../src/game/rooms/objects/objects.c#L322) | Once a frame: the grid the room's solid objects block, per floor |
| `func_0055AF60` | `game` 0055AF60 | 37 | [rooms_f2.c](../../src/game/rooms/rooms_f2.c) | Calls create\_callback\_task, resolve\_resource\_byte\_id\_table32, Job\_Clear |
| `publish_scene_primary_color_adjustment` | `game` 0068D1B0 | 44 | [the other game's C](../../src/game/rooms/lights/lights.c#L281) | Sends the scene's primary colour, clamped with its offsets, to the render state, and its second colour when enabled |
| `func_00714410` | `game` 00714410 | 45 | [rooms_11_f2.c](../../src/game/rooms/rooms_11_f2.c) | Nothing known yet |
| `func_00713970` | `game` 00713970 | 51 | [rooms_f2.c](../../src/game/rooms/rooms_f2.c) | Called by func\_00713770 |
| `RoomObj_GetPos` | `game` 006889F0 | 57 | [the other game's C](../../src/game/rooms/objects/objects.c#L166) | Where slot s's thing stands: the room's origin plus its cells (50 units each), centred on what it takes up |
| `f2_func_0068D260` | `game` 0068D260 | 58 | [lights.c](../../src/game/rooms/lights/lights.c) | Nothing known yet |
| `create_orange_light_task` | `game` 0068DE70 | 59 | [lights_7_f2.c](../../src/game/rooms/lights/lights_7_f2.c) | As in the other game: Builds a light from the preset at D\_006EC170 placed at pos, binds it to the actor's surface group and starts the task that holds it with the actor; an actor that is not in step ... |
| `func_006B2B60` | `game` 006B2B60 | 67 | [rooms_f2.c](../../src/game/rooms/rooms_f2.c) | Called by func\_006B2460. Calls read\_record\_type\_route\_wait\_parameter\_candidate, test\_route\_edge\_bit\_in\_node\_halfword\_offset\_six\_candidate, test\_route\_edge\_bit\_in\_node\_halfword\_offset\_zero\_candidate |
| `func_00714650` | `game` 00714650 | 68 | [rooms_11_f2.c](../../src/game/rooms/rooms_11_f2.c) | Calls Job\_Clear, PlayerFlag\_Put |
| `f2_func_0068B150` | `game` 0068B150 | 72 | [objects_2_f2.c](../../src/game/rooms/objects/objects_2_f2.c) | Called by Char\_CheckObstacle, Players\_Update, func\_0063DA40. Calls world\_position\_to\_grid\_cell, func\_0068B020, func\_0068B270 |
| `func_0070B170` | `game` 0070B170 | 77 | [rooms_f2.c](../../src/game/rooms/rooms_f2.c) | Calls func\_005AAE20, func\_005436F0 |
| `func_0068ACB0` | `game` 0068ACB0 | 83 | [objects_2_f2.c](../../src/game/rooms/objects/objects_2_f2.c) | Called by func\_0059BFC0. Calls world\_position\_to\_grid\_cell, func\_0068B020 |
| `func_0068B920` | `game` 0068B920 | 83 | [draft](../../src/game/rooms/objects/objects_f2.c#L414) | Tells how a room object record can be used by the given actor: 1 when it is free or flagged 0x10, 2 to 6 by its flags, the side the actor faces and the slot tests, 0 when usable |
| `func_005598F0` | `game` 005598F0 | 93 | [rooms_f2.c](../../src/game/rooms/rooms_f2.c) | Calls publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, display\_indexed\_task\_message\_without\_extra\_parameter\_candidate, Job\_Clear |
| `func_00559A70` | `game` 00559A70 | 93 | [rooms_f2.c](../../src/game/rooms/rooms_f2.c) | Calls publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, display\_indexed\_task\_message\_without\_extra\_parameter\_candidate, Job\_Clear |
| `f2_func_00559DB0` | `game` 00559DB0 | 93 | [rooms_f2.c](../../src/game/rooms/rooms_f2.c) | Calls publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, display\_indexed\_task\_message\_without\_extra\_parameter\_candidate, Job\_Clear |
| `func_00689620` | `game` 00689620 | 94 | [objects_13_f2.c](../../src/game/rooms/objects/objects_13_f2.c) | Called by func\_00688950. Calls RoomObj\_GetAreaCorners, create\_active\_type81\_proxy, build\_room\_grid\_object\_pair\_of\_offset\_quads\_candidate |
| `func_005CDEB0` | `game` 005CDEB0 | 95 | [rooms_5.c](../../src/game/rooms/rooms_5.c) | Called by func\_006B2B60. Calls find\_route\_graph\_node\_list\_by\_signed\_id\_candidate, func\_005CCF30 |
| `func_0068B700` | `game` 0068B700 | 95 | [objects_f2.c](../../src/game/rooms/objects/objects_f2.c) | Nothing known yet |
| `filter_collision_record_by_type_masks` | `game` 005F3070 | 96 | [draft](../../src/game/rooms/collision/collision.c#L181) | Whether triangle t counts: its kind (low byte) is one of the bits of want's low half, its flags (high half) meet want's, it isn't one of skip's kinds or flags nor switched off (D\_003938A8.unk40[0]), ... |
| `func_007144D0` | `game` 007144D0 | 96 | [rooms_11_f2.c](../../src/game/rooms/rooms_11_f2.c) | Calls create\_child\_render\_work\_with\_default\_callback\_tail\_adapter\_candidate |
| `func_00559740` | `game` 00559740 | 106 | [rooms_f2.c](../../src/game/rooms/rooms_f2.c) | Calls publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, publish\_actor\_pending\_interaction\_code\_candidate, set\_control\_gate\_4bae8d |
| `choose_scene_slot_program_from_resource_type_and_room_variant_candidate` | `game` 00691260 | 109 | [draft](../../src/game/rooms/rooms_10_f2.c#L192) | REWRITE \| 44 words off (107 vs 109) \| confidence high \| next: the original keeps the program list pointer in v1 across the stores and reloads the step byte each time |
| `f2_func_005F54D0` | `game` 005F54D0 | 110 | [collision.c](../../src/game/rooms/collision/collision.c) | Called by RoomObj\_AddCollision |
| `f2_func_00559BF0` | `game` 00559BF0 | 111 | [rooms_f2.c](../../src/game/rooms/rooms_f2.c) | Calls publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, display\_indexed\_task\_message\_without\_extra\_parameter\_candidate, Job\_Clear |
| `func_0068C650` | `game` 0068C650 | 114 | [objects_2_f2.c](../../src/game/rooms/objects/objects_2_f2.c) | Called by func\_0054B4F0. Calls f2\_func\_0068B150 |
| `func_00559F30` | `game` 00559F30 | 117 | [rooms_f2.c](../../src/game/rooms/rooms_f2.c) | Calls publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, publish\_actor\_pending\_interaction\_code\_candidate, display\_indexed\_task\_message\_without\_extra\_parameter\_candidate |
| `func_00713770` | `game` 00713770 | 127 | [rooms_f2.c](../../src/game/rooms/rooms_f2.c) | Calls bind\_model\_slot\_to\_external\_pose\_and\_copy\_current\_pose, func\_00713970 |
| `commit_admitted_scene_program_terminal_first_segment_matrix_candidate` | `game` 00691910 | 131 | [draft](../../src/game/rooms/rooms_3.c#L511) | Starts switch n (when the room has it) as its zone says |
| `classify_segment_plane_crossing` | `game` 005F25F0 | 133 | [draft](../../src/game/rooms/collision/collision.c#L532) | Where sweep s crosses the plane through p with normal n (out): 1 when it starts behind it and ends in front, 2 the other way round; 0 when it doesn't cross (or stays on it) |
| `RoomObj_IsAtPushSide` | `game` 0068C1F0 | 138 | [the other game's C](../../src/game/rooms/objects/objects.c#L471) | Whether o, at the point it reaches (0x1AC through its matrix), is at a side of slot item's thing it faces from (by its heading, the slot's sides) and not on a cell of the slot |
| `func_0055AD20` | `game` 0055AD20 | 141 | [rooms_f2.c](../../src/game/rooms/rooms_f2.c) | Calls EvFlag\_PutAsOurs, Job\_Clear, func\_005B2C80 |
| `sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate` | `game` 005CE240 | 143 | [rooms_5.c](../../src/game/rooms/rooms_5.c) | Its name says: sample route point with random xz jitter and endpoint result |
| `f2_func_0068A170` | `game` 0068A170 | 144 | [objects_f2.c](../../src/game/rooms/objects/objects_f2.c) | Called by func\_00689F20. Calls publish\_room\_grid\_object\_center, func\_0068C420 |
| `func_0055B000` | `game` 0055B000 | 145 | [rooms_f2.c](../../src/game/rooms/rooms_f2.c) | Calls publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, publish\_actor\_pending\_interaction\_code\_candidate, display\_indexed\_task\_message\_without\_extra\_parameter\_candidate |
| `func_00689F20` | `game` 00689F20 | 146 | [objects_f2.c](../../src/game/rooms/objects/objects_f2.c) | Calls RoomObj\_GetAreaCorners, send\_local\_player\_actor\_full\_or\_auxiliary\_state\_event\_candidate, build\_room\_grid\_object\_pair\_of\_offset\_quads\_candidate |
| `func_0068BF70` | `game` 0068BF70 | 157 | [objects_8_f2.c](../../src/game/rooms/objects/objects_8_f2.c) | Called by func\_006487D0. Calls RoomObj\_GetPos |
| `func_005E8180` | `game` 005F5160 | 163 | [draft](../../src/game/rooms/collision/collision.c#L735) | The push off wall touch i for sweep s, into out (1; 0 when there is none): a face's out along its normal from the touch, an edge's away from the edge point; either as far as the sphere's centre then ... |
| `func_0055AA30` | `game` 0055AA30 | 186 | [rooms_f2.c](../../src/game/rooms/rooms_f2.c) | Calls initialize\_confirmation\_selection\_and\_register\_draw\_callback\_candidate, display\_indexed\_task\_message\_and\_two\_confirmation\_strings\_candidate, publish\_actor\_pending\_interaction\_code\_candidate |
| `evaluate_scene_slot_first_curve_segment_into_matrix_without_advancement_candidate` | `game` 00690B30 | 192 | [draft](../../src/game/rooms/rooms_12_f2.c#L53) | REWRITE \| 129 words off (122 vs 192) \| confidence high \| next: the original copies the model slot's matrix at the start of every arm with its own word loop (the first arm from D\_00470BB0, the others ... |
| `func_0070AE60` | `game` 0070AE60 | 194 | [rooms_f2.c](../../src/game/rooms/rooms_f2.c) | Calls bind\_model\_slot\_to\_external\_pose\_and\_copy\_current\_pose, unbind\_model\_slot\_and\_clear\_external\_pose\_pointer, func\_005436F0 |
| `func_0055A110` | `game` 0055A110 | 214 | [rooms_f2.c](../../src/game/rooms/rooms_f2.c) | Calls publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, initialize\_confirmation\_selection\_and\_register\_draw\_callback\_candidate, ... |
| `func_00689A90` | `game` 00689A90 | 254 | [objects_f2.c](../../src/game/rooms/objects/objects_f2.c) | Called by func\_0068B2E0. Calls world\_position\_to\_grid\_cell, func\_006899A0 |
| `tick_actor_variant_yaw_curve_matrix_task_with_owner_and_binding_cleanup_candidate` | `game` 00691C10 | 257 | [draft](../../src/game/rooms/rooms_10_f2.c#L70) | REWRITE \| 134 words off (245 vs 257) \| confidence high \| next: the original reads the owner pointer and the pass count once before the loop and keeps the matrix pointers in saved registers |
| `select_top_two_eligible_lights` | `game` 0068EB50 | 274 | [draft](../../src/game/rooms/lights/lights.c#L586) | The two strongest lights of the second set at p (of the group, or any with 0) become the characters' other two lights (Scene b[1], b[2]); kind 0 lights over D\_00239CE0 count 0.5, kind 4 1, kind 2 ... |
| `tick_scene_slot_matrix_curve_and_scheduled_position_sound_candidate` | `game` 00690680 | 297 | [draft](../../src/game/rooms/rooms_3.c#L365) | Runs switch i's animation: its matrix is its model's, turned or moved by the keyframed value as its kind (unkA) says, once or twice a frame (D\_00306590.unkC) |
| `func_006B2460` | `game` 006B2460 | 297 | [rooms_4.c](../../src/game/rooms/rooms_4.c) | Called by func\_00545410, func\_005454A0, func\_006F2740. Calls lookup\_record\_route\_sequence\_for\_type\_bank\_and\_selector\_candidate, test\_record\_byte44\_equals\_one, build\_previous\_current\_next\_route\_node |
| `f2_func_0068C860` | `game` 0068C860 | 325 | [objects_2_f2.c](../../src/game/rooms/objects/objects_2_f2.c) | Nothing known yet |
| `func_0055A470` | `game` 0055A470 | 365 | [rooms_f2.c](../../src/game/rooms/rooms_f2.c) | Calls publish\_actor\_pending\_interaction\_code\_candidate, display\_indexed\_task\_message\_without\_extra\_parameter\_candidate, PlayerFlag\_Put |
| `RoomObj_AddCollision` | `game` 0068A430 | 387 | [the other game's C](../../src/game/rooms/objects/objects.c#L251) | Slot s's box (its cells, at least 300 units high unless it has side areas) as collision walls; a side with something within 90 units in front of it is pushed out by that much |
| `query_swept_sphere_grid_and_collect_contacts_candidate` | `game` 005F33D0 | 427 | [draft](../../src/game/rooms/collision/collision.c#L396) | A sphere of radius r moving from from to to against the walls (the triangles of the four cells round to, then the objects' own) that filter\_collision\_record\_by\_type\_masks says count for want, skip ... |
| `func_0068F4A0` | `game` 0068F4A0 | 451 | [lights_4_f2.c](../../src/game/rooms/lights/lights_4_f2.c) | Called by func\_005C1F60. Calls query\_floor\_height\_and\_return\_class\_with\_local\_scratch\_candidate |
| `func_005E6A90` | `game` 005F3A80 | 507 | [draft](../../src/game/rooms/collision/collision.c#L614) | Whether sweep s touches triangle t (from its front): noted in D\_0070EE50 on (the plane at the sphere, or where the move crosses it; then the nearest point of an edge when that isn't in the triangle) |
| `func_005E7280` | `game` 005F4270 | 954 | [draft](../../src/game/rooms/collision/collision.c#L859) | Turns this frame's wall touches (D\_0070EE50 on) into one push for sweep s, added to push (no longer than D\_00239E70 of the move): faces each push; edges only when no face already covers them (the ... |

## Game: scripts

The scripts that run a room's events.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Scr_Skip` | `game` 0066C2B0 | 4 | [the other game's C](../../src/game/scripts/scripts.c#L270) | Op 0x03: goes forward args[0] instructions |
| `f2_func_0066C2C0` | `game` 0066C2C0 | 18 | [scripts_11_f2.c](../../src/game/scripts/scripts_11_f2.c) | Calls Script\_SkipInstructions |
| `f2_func_0066D3C0` | `game` 0066D3C0 | 21 | [scripts_f2.c](../../src/game/scripts/scripts_f2.c) | Calls select\_actor\_attached\_resource\_candidate |
| `func_0066E770` | `game` 0066E770 | 33 | [draft](../../src/game/scripts/scripts_f2.c#L468) | Script op: for each player whose byte at 0xBB0 equals the op's byte at +0, records the op's bytes at +4 and +8 in that player's row and, when the player's kind equals the local player, sets a flag |
| `Script_Update` | `game` 0066BD40 | 34 | [the other game's C](../../src/game/scripts/scripts_4.c#L235) | Each frame: the delayed flags, thread 0, clear\_active\_byte\_in\_sixteen\_interaction\_records, thread 1, then the zones of kind 11 |
| `func_006D2500` | `game` 006D2500 | 35 | [scripts_21_f2.c](../../src/game/scripts/scripts_21_f2.c) | Called by func\_006D16C0, func\_006D1C90. Calls Char\_IsOutOfGame |
| `script_op_flag_from_type12_region_entity_scan_candidate` | `game` 00673BA0 | 36 | [scripts_f2.c](../../src/game/scripts/scripts_f2.c) | Its name says: script op flag from type12 region entity scan |
| `func_0066EF90` | `game` 0066EF90 | 38 | [draft](../../src/game/scripts/scripts_f2.c#L529) | Script op: finds the room entity table entry whose id equals the op's first word (remapped through D\_0048BE80 from 200 up) and unregisters it |
| `func_006D2460` | `game` 006D2460 | 38 | [scripts_21_f2.c](../../src/game/scripts/scripts_21_f2.c) | Called by func\_006D16C0, func\_006D1C90. Calls Char\_IsOutOfGame |
| `func_00671450` | `game` 00671450 | 44 | [draft](../../src/game/scripts/scripts_f2.c#L684) | Script op: copies one halfword into the table at D\_004776E0, taken from the table at D\_007253B0 for values below 100 or from the scenario block otherwise; always returns 0 |
| `Script_SkipFalseIf` | `game` 0066BE60 | 48 | [the other game's C](../../src/game/scripts/scripts_4.c#L275) | A false if: skips to the matching else (0xE4, run what follows) or endif (0xE5) |
| `func_006D4A40` | `game` 006D4A40 | 54 | [scripts_f2.c](../../src/game/scripts/scripts_f2.c) | Called by func\_006C4410. Calls func\_006D4B20, func\_006D4F90 |
| `func_006E4F50` | `game` 006E4F50 | 54 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls PlayerFlag\_Put, Job\_Clear |
| `func_006D9680` | `game` 006D9680 | 55 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Nothing known yet |
| `f2_func_00673C30` | `game` 00673C30 | 57 | [scripts_f2.c](../../src/game/scripts/scripts_f2.c) | Calls Zone\_Contains, EvFlag\_PutAsOurs |
| `func_006E4390` | `game` 006E4390 | 59 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls spawn\_yaw\_effect5c\_then\_selector5\_directional\_burst\_candidate, Job\_Clear, func\_005B10D0 |
| `func_006D4BC0` | `game` 006D4BC0 | 60 | [scripts_f2.c](../../src/game/scripts/scripts_f2.c) | Called by func\_006CF660, func\_006D09B0. Calls func\_006D4B20 |
| `func_006E4290` | `game` 006E4290 | 63 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls spawn\_effect\_by\_id\_palette\_with\_optional\_vector\_and\_counter\_candidate, Job\_Clear, func\_005B1210 |
| `func_0066D2C0` | `game` 0066D2C0 | 64 | [scripts_f2.c](../../src/game/scripts/scripts_f2.c) | Calls select\_actor\_attached\_resource\_candidate |
| `func_006D3980` | `game` 006DDEA0 | 68 | [the other game's C](../../src/game/scripts/scripts_7.c#L34) | func\_006C4410 for another kind (start point D\_006F4D2C's second); a kind that has lost 1000 hp since unkD4E staggers (action 2-4) instead of func\_006D3A80 |
| `func_0066B860` | `game` 0066B860 | 69 | [draft](../../src/game/scripts/scripts_f2.c#L194) | Copies the stage tables into D\_0048AC10: the list ended by 0xFF at +0x20, then three groups (two header halfwords and a list ended by 0xFF each) and three lists ended by 0xFFFF; finally fills the ... |
| `func_006D4CB0` | `game` 006D4CB0 | 71 | [scripts_f2.c](../../src/game/scripts/scripts_f2.c) | Called by func\_006D16C0, func\_006D2F20. Calls draw\_signed\_byte\_row\_value\_divide\_clock, func\_006D4B20 |
| `func_006DA190` | `game` 006DA190 | 71 | [scripts_14_f2.c](../../src/game/scripts/scripts_14_f2.c) | Called by func\_006D9E50. Calls func\_00595390 |
| `Scr_IfDifficulty` | `game` 00671210 | 74 | [the other game's C](../../src/game/scripts/scripts.c#L1107) | Op 0xEE: if D\_0048BF60.unkBA compares with (byte) args[0] by (byte) args[1]: ==, !=, >=, &lt;=, >, &lt; |
| `func_0066D180` | `game` 0066D180 | 77 | [scripts_f2.c](../../src/game/scripts/scripts_f2.c) | Calls select\_actor\_attached\_resource\_candidate |
| `func_006D91C0` | `game` 006D91C0 | 77 | [scripts_3.c](../../src/game/scripts/scripts_3.c) | Nothing known yet |
| `func_006D46B0` | `game` 006D46B0 | 78 | [scripts_11_f2.c](../../src/game/scripts/scripts_11_f2.c) | Calls dispatch\_contact\_effect\_for\_stored\_reference\_and\_clear\_target\_class\_word\_candidate, Player\_CountHit, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks |
| `f2_func_0066BF20` | `game` 0066BF20 | 79 | [scripts_4.c](../../src/game/scripts/scripts_4.c) | Nothing known yet |
| `func_006D5370` | `game` 006D5370 | 79 | [scripts_f2.c](../../src/game/scripts/scripts_f2.c) | Called by func\_006CE5B0. Calls func\_006D4DD0 |
| `func_0066B720` | `game` 0066B720 | 80 | [scripts_f2.c](../../src/game/scripts/scripts_f2.c) | Calls func\_005A8880, func\_0066B860 |
| `func_006D36F0` | `game` 006DDBE0 | 80 | [the other game's C](../../src/game/scripts/scripts_10.c#L23) | func\_006C4300 for another kind: func\_006D3800, the banks from D\_007092A0[set], then func\_006D3880 and activate\_actor\_animation\_track\_banks |
| `func_006D0CA0` | `game` 006D0CA0 | 93 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Called by func\_006D0A70. Calls resolve\_next\_route\_edge\_pose, func\_006D4BB0, func\_006D4DD0 |
| `func_006DB550` | `game` 006DB550 | 101 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, func\_006D36F0, func\_006D3980 |
| `func_00673FC0` | `game` 00673FC0 | 104 | [scripts_11_f2.c](../../src/game/scripts/scripts_11_f2.c) | Calls ItemSlot\_NewOwned, Char\_AddExtraItem |
| `func_006D3DD0` | `game` 006DE300 | 106 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Called by func\_006DC560. Calls func\_006D4380 |
| `func_006E1080` | `game` 006E1080 | 106 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls resolve\_resource\_byte\_id\_table32, create\_callback\_task, install\_callback\_record\_in\_mode\_selected\_bank\_without\_clearing\_payload\_candidate |
| `func_0066F2C0` | `game` 0066F2C0 | 108 | [scripts_11_f2.c](../../src/game/scripts/scripts_11_f2.c) | Nothing known yet |
| `func_006D4DD0` | `game` 006D4DD0 | 110 | [scripts_f2.c](../../src/game/scripts/scripts_f2.c) | Called by func\_006CF660, func\_006D0CA0, func\_006D5370 |
| `place_actor_from_category_six_record_selected_by_id_and_side_bit_candidate` | `game` 006D65E0 | 111 | [scripts_11_f2.c](../../src/game/scripts/scripts_11_f2.c) | Its name says: place actor from category six record selected by id and side bit |
| `func_006D6AF0` | `game` 006D6AF0 | 111 | [scripts_f2.c](../../src/game/scripts/scripts_f2.c) | Calls spawn\_effect54\_with\_local\_vector, attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet, func\_0068DF60 |
| `func_006D4480` | `game` 006DE910 | 112 | [scripts_2.c](../../src/game/scripts/scripts_2.c) | Called by func\_006D9E50. Calls apply\_three\_signed\_angles\_to\_selected\_model\_node\_matrix40 |
| `func_006C1350` | `game` 006D1440 | 118 | [scripts_11_f2.c](../../src/game/scripts/scripts_11_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, Thing\_IsInView, func\_006C4300 |
| `func_006D3D60` | `game` 006D3D60 | 120 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, EvFlag\_PutAsOurs, func\_00595390 |
| `func_0066F780` | `game` 0066F780 | 121 | [scripts_2.c](../../src/game/scripts/scripts_2.c) | Calls PlayerFlag\_Put, create\_actor\_bound\_callback\_task, EvFlag\_PutAsOurs |
| `func_006E4500` | `game` 006E4500 | 123 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, publish\_actor\_pending\_interaction\_code\_candidate, display\_indexed\_task\_message\_without\_extra\_parameter\_candidate |
| `func_006C3270` | `game` 006D3660 | 129 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Called by func\_006D01E0, func\_006D3330 |
| `func_006DE5B0` | `game` 006DE5B0 | 131 | [scripts_f2.c](../../src/game/scripts/scripts_f2.c) | Called by func\_006D9E50. Calls sample\_difficulty\_selector\_timer\_scale\_by\_actor\_parameter\_and\_global\_factor\_candidate, Thing\_GetHeldObject, clear\_class\_zero\_actor\_d2c\_word\_candidate |
| `func_006DEF70` | `game` 006DEF70 | 133 | [scripts_f2.c](../../src/game/scripts/scripts_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_006D0A70` | `game` 006D0A70 | 139 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, func\_006C4300, func\_006D4BB0 |
| `func_006DAB90` | `game` 006DAB90 | 139 | [scripts_2.c](../../src/game/scripts/scripts_2.c) | Called by func\_006DA660, func\_006DB550, func\_006DC560. Calls func\_006DE5A0, func\_006128C0 |
| `func_006E07A0` | `game` 006E07A0 | 139 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls create\_callback\_task, resolve\_resource\_byte\_id\_table32, publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate |
| `func_006DD9A0` | `game` 006DD9A0 | 141 | [scripts_6.c](../../src/game/scripts/scripts_6.c) | Calls dispatch\_contact\_effect\_for\_stored\_reference\_and\_clear\_target\_class\_word\_candidate, Player\_CountHit, tick\_actor\_animation\_tracks\_candidate |
| `func_006E5310` | `game` 006E5310 | 142 | [scripts_16_f2.c](../../src/game/scripts/scripts_16_f2.c) | Calls bind\_model\_slot\_to\_external\_pose\_and\_copy\_current\_pose, EvFlag\_PutAsOurs, unbind\_model\_slot\_and\_clear\_external\_pose\_pointer |
| `func_006E4050` | `game` 006E4050 | 143 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls create\_callback\_task, resolve\_resource\_byte\_id\_table32, PlayerFlag\_Put |
| `func_006E3900` | `game` 006E3900 | 145 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls EvFlag\_PutAsOurs, Job\_Clear, func\_005B2C80 |
| `script_op_draw_eight_digit_tick_timer_candidate` | `game` 00672520 | 146 | [scripts_2.c](../../src/game/scripts/scripts_2.c) | Its name says: script op draw eight digit tick timer |
| `func_006E59F0` | `game` 006E59F0 | 146 | [scripts_16_f2.c](../../src/game/scripts/scripts_16_f2.c) | Calls bind\_model\_slot\_to\_external\_pose\_and\_copy\_current\_pose, unbind\_model\_slot\_and\_clear\_external\_pose\_pointer, func\_005436F0 |
| `func_006E09D0` | `game` 006E09D0 | 147 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, publish\_actor\_pending\_interaction\_code\_candidate, display\_indexed\_task\_message\_without\_extra\_parameter\_candidate |
| `func_006D3330` | `game` 006D3330 | 154 | [scripts_f2.c](../../src/game/scripts/scripts_f2.c) | Calls classify\_interaction\_status\_from\_room\_masks\_and\_scene\_slot\_state\_candidate, choose\_scene\_program\_from\_resource\_type\_and\_descriptor\_first\_byte\_candidate, tick\_actor\_animation\_tracks\_candidate |
| `func_006E5780` | `game` 006E5780 | 154 | [scripts_16_f2.c](../../src/game/scripts/scripts_16_f2.c) | Calls bind\_model\_slot\_to\_external\_pose\_and\_copy\_current\_pose, unbind\_model\_slot\_and\_clear\_external\_pose\_pointer, func\_005436F0 |
| `func_006D3B60` | `game` 006DE090 | 155 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Called by func\_006DA660, func\_006DB4C0. Calls or\_primary\_animation\_track\_flags\_82, func\_006D4380, func\_006D2B30 |
| `func_006E1230` | `game` 006E1230 | 159 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, publish\_actor\_pending\_interaction\_code\_candidate, display\_indexed\_task\_message\_without\_extra\_parameter\_candidate |
| `func_005D3990` | `game` 006E5E70 | 160 | [scripts_16_f2.c](../../src/game/scripts/scripts_16_f2.c) | Calls bind\_model\_slot\_to\_external\_pose\_and\_copy\_current\_pose, unbind\_model\_slot\_and\_clear\_external\_pose\_pointer, func\_005436F0 |
| `func_006D54B0` | `game` 006D54B0 | 164 | [scripts_f2.c](../../src/game/scripts/scripts_f2.c) | Called by func\_006CF660, func\_006D0A70, func\_006D16C0. Calls flGetHierarchySI, Nav\_GetNodePos, func\_006D4BB0 |
| `func_006DA2D0` | `game` 006DA2D0 | 169 | [scripts_f2.c](../../src/game/scripts/scripts_f2.c) | Calls func\_00615170, func\_006D36F0 |
| `func_006CCEE0` | `game` 006D6FE0 | 177 | [draft](../../src/game/scripts/scripts_3.c#L145) | Called by Script\_RunThread. Calls interpret\_context\_filtered\_room\_script |
| `func_006C5950` | `game` 006D5F80 | 180 | [scripts_11_f2.c](../../src/game/scripts/scripts_11_f2.c) | Called by initialize\_actor\_room\_and\_dispatch\_matching\_scene\_placement\_candidate |
| `func_006D38B0` | `game` 006D38B0 | 181 | [scripts_11_f2.c](../../src/game/scripts/scripts_11_f2.c) | Calls PlayerFlag\_Put, dispatch\_interaction\_update\_mode\_zero\_through\_five\_adapter\_candidate, classify\_interaction\_status\_from\_room\_masks\_and\_scene\_slot\_state\_candidate |
| `func_006E3600` | `game` 006E3600 | 189 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls publish\_actor\_pending\_interaction\_code\_candidate, PlayerFlag\_Put, create\_callback\_task |
| `func_006D9E50` | `game` 006D9E50 | 205 | [scripts_14_f2.c](../../src/game/scripts/scripts_14_f2.c) | Called by func\_006CE5B0. Calls Thing\_GetPlayerDistance, decrement\_actor\_c2e\_timer, periodically\_spawn\_effect80\_near\_random\_actor\_node\_candidate |
| `tick_actor_variant_local_z_curve_matrix_task_and_cleanup_candidate_00692020` | `game` 00692020 | 210 | [draft](../../src/game/scripts/scripts_20_f2.c#L91) | REWRITE \| 150 words off (200 vs 210) \| confidence high \| next: the original copies the matrix with 8-byte moves from a pointer pair it advances; keep the key and cue pointers in saved registers |
| `func_006D1530` | `game` 006DB930 | 210 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, spawn\_effect\_by\_id\_palette\_with\_optional\_vector\_and\_counter\_candidate, func\_006D36F0 |
| `func_006D2B90` | `game` 006D2B90 | 220 | [scripts_11_f2.c](../../src/game/scripts/scripts_11_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, spawn\_effect\_by\_id\_palette\_with\_optional\_vector\_and\_counter\_candidate |
| `func_006DFFC0` | `game` 006DFFC0 | 224 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, initialize\_confirmation\_selection\_and\_register\_draw\_callback\_candidate, ... |
| `place_actor_from_last_matching_category_one_scene_record_candidate` | `game` 006D6250 | 227 | [draft](../../src/game/scripts/scripts_23_f2.c#L75) | REWRITE \| 85 words off (185 vs 227) \| confidence high \| next: the original writes the similar cases (0, 7, 2 to 5) out instead of sharing the tail |
| `func_006D27E0` | `game` 006D27E0 | 233 | [scripts_11_f2.c](../../src/game/scripts/scripts_11_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, spawn\_effect\_by\_id\_palette\_with\_optional\_vector\_and\_counter\_candidate |
| `func_006CED00` | `game` 006CED00 | 236 | [scripts_f2.c](../../src/game/scripts/scripts_f2.c) | Calls func\_00615170, func\_006BF240, func\_006C4300 |
| `func_006D0E80` | `game` 006D0E80 | 238 | [scripts_11_f2.c](../../src/game/scripts/scripts_11_f2.c) | Calls clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, Thing\_IsInView, tick\_actor\_animation\_tracks\_candidate |
| `func_006E14B0` | `game` 006E14B0 | 242 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, publish\_actor\_pending\_interaction\_code\_candidate, create\_callback\_task |
| `func_006CFE00` | `game` 006CFE00 | 248 | [scripts_11_f2.c](../../src/game/scripts/scripts_11_f2.c) | Calls Thing\_PickTarget, Nav\_NeighbourToward, tick\_actor\_animation\_tracks\_candidate |
| `func_006E4B50` | `game` 006E4B50 | 253 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls EvFlag\_PutAsOurs, Job\_Clear, func\_005B2C80 |
| `func_006D2F20` | `game` 006D2F20 | 259 | [scripts_f2.c](../../src/game/scripts/scripts_f2.c) | Calls resolve\_next\_route\_edge\_pose, resolve\_interaction\_pose\_through\_two\_id\_banks\_candidate, resolve\_actor\_route\_goal\_with\_trace |
| `func_006DB080` | `game` 006DB080 | 271 | [scripts_11_f2.c](../../src/game/scripts/scripts_11_f2.c) | Calls Thing\_PickTarget, Nav\_NeighbourToward, tick\_actor\_animation\_tracks\_candidate |
| `func_006E0C20` | `game` 006E0C20 | 277 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, initialize\_confirmation\_selection\_and\_register\_draw\_callback\_candidate, ... |
| `func_006E46F0` | `game` 006E46F0 | 277 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, initialize\_confirmation\_selection\_and\_register\_draw\_callback\_candidate, ... |
| `func_006E0340` | `game` 006E0340 | 279 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, initialize\_confirmation\_selection\_and\_register\_draw\_callback\_candidate, ... |
| `func_006DC560` | `game` 006DC560 | 281 | [scripts_18_f2.c](../../src/game/scripts/scripts_18_f2.c) | Calls Thing\_IsInView, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, or\_primary\_animation\_track\_flags\_82 |
| `func_006E3B50` | `game` 006E3B50 | 320 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls publish\_selected\_notification\_ID\_duration\_and\_active\_record\_candidate, initialize\_confirmation\_selection\_and\_register\_draw\_callback\_candidate, ... |
| `func_006DA660` | `game` 006DA660 | 330 | [scripts_2.c](../../src/game/scripts/scripts_2.c) | Calls Thing\_PickTarget, or\_primary\_animation\_track\_flags\_82, tick\_actor\_animation\_tracks\_candidate |
| `func_006DC9D0` | `game` 006DC9D0 | 349 | [scripts_18_f2.c](../../src/game/scripts/scripts_18_f2.c) | Calls Thing\_IsInView, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, or\_primary\_animation\_track\_flags\_82 |
| `func_006D16C0` | `game` 006D16C0 | 370 | [scripts_21_f2.c](../../src/game/scripts/scripts_21_f2.c) | Calls Thing\_IsInView, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, or\_primary\_animation\_track\_flags\_82 |
| `func_006D01E0` | `game` 006D01E0 | 403 | [scripts_11_f2.c](../../src/game/scripts/scripts_11_f2.c) | Calls Coll\_IsBlockedOnGrid0, Nav\_NextPoint, Thing\_IsInView |
| `func_006CF660` | `game` 006CF660 | 407 | [scripts_f2.c](../../src/game/scripts/scripts_f2.c) | Calls Thing\_PickTarget, or\_primary\_animation\_track\_flags\_82, tick\_actor\_animation\_tracks\_candidate |
| `func_006DD160` | `game` 006DD160 | 418 | [scripts_2.c](../../src/game/scripts/scripts_2.c) | Calls tick\_actor\_animation\_tracks\_candidate, crossing\_gated\_actor\_audio\_variant\_with\_global\_parity\_or\_rng\_candidate, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks |
| `func_006D1880` | `game` 006DBC80 | 464 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, crossing\_gated\_actor\_audio\_variant\_with\_global\_parity\_or\_rng\_candidate, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks |
| `func_006D1C90` | `game` 006D1C90 | 497 | [scripts_21_f2.c](../../src/game/scripts/scripts_21_f2.c) | Calls Thing\_IsInView, clear\_active\_byte\_zero\_for\_both\_actor\_animation\_track\_banks, or\_primary\_animation\_track\_flags\_82 |
| `func_006E1880` | `game` 006E1880 | 1,887 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls resolve\_resource\_byte\_id\_table32, PlayerFlag\_Put, publish\_actor\_pending\_interaction\_code\_candidate |

## Game: sound

Sound effects.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_006F0C50` | `game` 006F0C50 | 66 | [sound_6_f2.c](../../src/game/sound/sound_6_f2.c) | Calls attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet, test\_entity\_reference\_descriptor\_resolves\_to\_object\_candidate |
| `func_006F0950` | `game` 006F0950 | 76 | [sound_6_f2.c](../../src/game/sound/sound_6_f2.c) | Calls Thing\_UpdateTargetRelation, decrement\_actor\_c2e\_timer, conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate |
| `func_007159C0` | `game` 007159C0 | 84 | [sound_f2.c](../../src/game/sound/sound_f2.c) | Calls resolve\_resource\_byte\_id\_table32, bind\_model\_slot\_to\_external\_pose\_and\_copy\_current\_pose |
| `func_006F2B70` | `game` 006F2B70 | 104 | [sound_f2.c](../../src/game/sound/sound_f2.c) | Calls Thing\_UpdateTargetRelation, decrement\_actor\_c2e\_timer, conditionally\_encode\_actor\_action\_and\_flush\_changed\_record\_candidate |
| `func_0060FDE0` | `game` 0060FDE0 | 110 | [sound_f2.c](../../src/game/sound/sound_f2.c) | Calls allocate\_type86\_quad\_record, enqueue\_work\_pointer\_with\_tags2\_7 |
| `func_006F0A80` | `game` 006F0A80 | 115 | [sound_6_f2.c](../../src/game/sound/sound_6_f2.c) | Calls activate\_actor\_animation\_track\_banks, func\_006F1F50, func\_00615C30 |
| `func_00715760` | `game` 00715760 | 150 | [sound_f2.c](../../src/game/sound/sound_f2.c) | Calls bind\_model\_slot\_to\_external\_pose\_and\_copy\_current\_pose, PlayerFlag\_Put, unbind\_model\_slot\_and\_clear\_external\_pose\_pointer |
| `animate_x_rotation_child_and_clear_two_parent_signal_halfwords_candidate` | `game` 007154D0 | 161 | [sound_f2.c](../../src/game/sound/sound_f2.c) | Its name says: animate x rotation child and clear two parent signal halfwords |
| `func_0060FB40` | `game` 0060FB40 | 166 | [sound_f2.c](../../src/game/sound/sound_f2.c) | Calls initialize\_animation\_channel, blend\_actor\_primary\_and\_secondary\_channel\_nodes\_candidate, activate\_actor\_animation\_track\_banks |
| `func_006F0D60` | `game` 006F0D60 | 173 | [sound_6_f2.c](../../src/game/sound/sound_6_f2.c) | Calls activate\_actor\_animation\_track\_banks, tick\_actor\_animation\_tracks\_candidate, func\_006F1F50 |
| `func_006F2D10` | `game` 006F2D10 | 193 | [sound_f2.c](../../src/game/sound/sound_f2.c) | Calls Char\_FindFloor, Coll\_GetFloorHeight, activate\_actor\_animation\_track\_banks |
| `func_006ACEC0` | `game` 006ACEC0 | 201 | [sound_f2.c](../../src/game/sound/sound_f2.c) | Calls build\_up\_alignment\_quaternion\_for\_one\_or\_two\_modes\_candidate, Coll\_GetFloorHeight, init\_action\_wait\_timers |
| `func_006ACB10` | `game` 006ACB10 | 236 | [sound_f2.c](../../src/game/sound/sound_f2.c) | Calls Thing\_UpdateTargetDistance, compute\_actor\_6d\_target\_heading, decrement\_actor\_c2e\_timer |
| `func_006F1500` | `game` 006F1500 | 237 | [sound_6_f2.c](../../src/game/sound/sound_6_f2.c) | Calls flGetHierarchySI, Nav\_NeighbourToward, activate\_actor\_animation\_track\_banks |
| `func_00715040` | `game` 00715040 | 292 | [sound_f2.c](../../src/game/sound/sound_f2.c) | Called by func\_00714B80. Calls Char\_FindItemSlot, func\_006AC490 |
| `func_006F1020` | `game` 006F1020 | 312 | [sound_6_f2.c](../../src/game/sound/sound_6_f2.c) | Calls flGetHierarchySI, Nav\_GetNodePos, Coll\_IsBlockedOnGrid0 |
| `select_interaction_response_code_from_actor_policy_and_contact_candidate` | `game` 0057A8E0 | 475 | [sound_6_f2.c](../../src/game/sound/sound_6_f2.c) | Its name says: select interaction response code from actor policy and contact |

## Game: talk

Spoken lines and when they are said.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `pack_actor_health_d14_and_ba0_status_with_thresholds_three_hundred_seven_hundred_candidate` | `game` 005CD290 | 47 | [draft](../../src/game/talk/conditions/conditions_4_f2.c#L165) | Packs the actor's health class (the 0xD18 counter in thresholds of 300 and 700, then its health percentage in thresholds of 2, 20 and 50) and its two status bits into one value |
| `func_006932F0` | `game` 006932F0 | 58 | [speech_f2.c](../../src/game/talk/speech/speech_f2.c) | Called by Talk\_Update. Calls func\_006BBD10, func\_006BBCB0 |
| `func_00694970` | `game` 00694970 | 99 | [speech_2.c](../../src/game/talk/speech/speech_2.c) | Called by func\_006937A0, func\_00694270, func\_00694530. Calls read\_selected\_active\_spk\_metadata, func\_005CAB40, func\_00692990 |
| `func_005CBF80` | `game` 005CBF80 | 100 | [conditions_2.c](../../src/game/talk/conditions/conditions_2.c) | Called by func\_005CAB40. Calls test\_actor\_c94\_bit8\_clear |
| `f2_func_005CC520` | `game` 005CC520 | 102 | [conditions_2.c](../../src/game/talk/conditions/conditions_2.c) | Called by func\_005CAB40. Calls func\_00651300 |
| `func_005CBDE0` | `game` 005CBDE0 | 104 | [conditions_2.c](../../src/game/talk/conditions/conditions_2.c) | Called by func\_005CAB40. Calls test\_actor\_c94\_bit8\_clear |
| `func_00693D40` | `game` 00693D40 | 107 | [speech_2_f2.c](../../src/game/talk/speech/speech_2_f2.c) | Called by func\_006937A0, func\_00694270. Calls read\_selected\_active\_spk\_metadata, increment\_selected\_spk\_history\_counter, func\_00692990 |
| `func_00694530` | `game` 00694530 | 110 | [speech.c](../../src/game/talk/speech/speech.c) | Called by func\_006937A0. Calls read\_selected\_active\_spk\_metadata, func\_00692990, func\_00694970 |
| `func_00694270` | `game` 00694270 | 173 | [speech.c](../../src/game/talk/speech/speech.c) | Called by Talk\_AnswerLast. Calls func\_00692990, func\_00694970, func\_00693D40 |
| `func_00693EF0` | `game` 00693EF0 | 176 | [speech_2_f2.c](../../src/game/talk/speech/speech_2_f2.c) | Called by func\_006937A0. Calls Char\_GetDistance |
| `Talk_Update` | `game` 006933E0 | 203 | [the other game's C](../../src/game/talk/speech/speech.c#L171) | Each frame: our player (online: each) asks to talk or not (a computer partner by its unk1098), then the kind-3 entries, every character's talking, and the speeches |
| `func_006937A0` | `game` 006937A0 | 234 | [speech.c](../../src/game/talk/speech/speech.c) | Called by Talk\_Update. Calls copy\_selected\_spk\_history\_key\_into\_pending\_category\_three\_candidate, Talk\_AnswerLast, func\_006AC490 |
| `func_00692E90` | `game` 00692E90 | 280 | [speech_f2.c](../../src/game/talk/speech/speech_f2.c) | Called by func\_00693B50. Calls Char\_GetDistance, Speech\_Alloc, set\_or\_clear\_auxiliary\_spk\_bit |
| `Speech_Update` | `game` 00694DE0 | 395 | [draft](../../src/game/talk/speech/speech.c#L1027) | Plays speech s on channel ch (0 ours, 1 the other's): fades in each line of its text, shows it letter by letter (some letters garbled when the speaker's unkDB8 is set), holds it, fades it out, and ... |

## Game: weapons

Weapons and ammunition: a character aiming, firing, firing again and putting the weapon away.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Char_StepBurstFire` | `game` 00650860 | 198 | [the other game's C](../../src/game/weapons/aiming_and_firing.c#L1140) | Fires a weapon that keeps going while loaded: up to three volleys, then back to aiming |
| `func_006502D0` | `game` 006502D0 | 353 | [aiming_and_firing.c](../../src/game/weapons/aiming_and_firing.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_00650B80` | `game` 00650B80 | 450 | [aiming_and_firing.c](../../src/game/weapons/aiming_and_firing.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_0064E5B0` | `game` 0064E5B0 | 602 | [aiming_and_firing.c](../../src/game/weapons/aiming_and_firing.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |

## Engine: controllers and keyboard

Controllers, vibration and USB keyboards.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `advance_vibration_pattern` | `main` 001BA0F0 | 49 | [draft](../../src/engine/controllers_and_keyboard/vibe.c#L80) | Counts the current step down and sends the next step's motor bytes when it ends; stops the pattern after its last step |
| `func_001AF820` | `main` 001B0430 | 156 | [draft](../../src/engine/controllers_and_keyboard/ctrl.c#L143) | Updates every player's controller from the pad input, clearing the ones that are not connected |
| `decode_controller_packet` | `main` 001A5CF0 | 205 | [draft](../../src/engine/controllers_and_keyboard/padread.c#L290) | This frame's buttons and sticks for a port |
| `service_input_device_init` | `main` 001A6310 | 521 | [draft](../../src/engine/controllers_and_keyboard/padread.c#L173) | Read a socket: connect, read the button profile once, then the buttons and sticks every frame |

## Engine: drawing

Setting up the screen and sending things to be drawn, the in-game scene among them.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `build_orthonormal_basis_from_xy_inputs_candidate` | `main` 00191330 | 54 | [draft](../../src/engine/drawing/projection.c#L288) | Row 0 is a normalised, row 2 the normalised cross product of a and b, row 1 completes the basis |
| `build_orthonormal_basis_from_xz_inputs_candidate` | `main` 00191410 | 54 | [projection.c](../../src/engine/drawing/projection.c) | Its name says: build orthonormal basis from xz inputs |
| `build_orthonormal_basis_from_yz_inputs_candidate` | `main` 001914F0 | 54 | [draft](../../src/engine/drawing/projection.c#L384) | Row 1 is a normalised, row 0 the normalised cross product of a and b, row 2 completes the basis |
| `build_orthonormal_basis_from_zy_inputs_candidate` | `main` 001915D0 | 54 | [draft](../../src/engine/drawing/projection.c#L335) | Row 2 is b normalised, row 0 the normalised cross product of a and b, row 1 completes the basis |
| `func_00345480` | `submain` 00348800 | 103 | [draft](../../src/engine/drawing/ingame.c#L140) | The camera's defaults |
| `func_00343340` | `submain` 003466C0 | 169 | [draft](../../src/engine/drawing/ingame.c#L1482) | Calls flmatInit, flmatScaleFactor33, reset\_world\_matrix |
| `flPS2DmaInterrupt` | `main` 0018CFF0 | 191 | [draft](../../src/engine/drawing/dmaq.c#L205) | Handles the DMA channel's interrupt and starts the next queued list |
| `func_001BA180` | `main` 001BB350 | 239 | [draft](../../src/engine/drawing/fade.c#L450) | The backdrop's colour: blended toward the next kind-2 action's by the time between them |
| `func_00348880` | `submain` 0034BCD0 | 329 | [ingame.c](../../src/engine/drawing/ingame.c) | Called by func\_003479E0 |
| `func_003435F0` | `submain` 00346970 | 520 | [draft](../../src/engine/drawing/ingame.c#L468) | Draws a model: each shown part with its materials and render state, or queued for sorted drawing (anim's alpha and glow parts), the env-mapped ones with their matrix; extra(obj, part) after each |
| `func_00342740` | `submain` 00345AC0 | 570 | [draft](../../src/engine/drawing/ingame.c#L1590) | Called by func\_003466B0. Calls reset\_world\_matrix, flmatInit, flSetRenderState |
| `func_00347D60` | `submain` 0034B190 | 581 | [ingame.c](../../src/engine/drawing/ingame.c) | Called by draw\_drop\_shadow. Calls sceVu0MulMatrix, sceVu0ApplyMatrix, sceVu0InnerProduct |
| `func_00345E50` | `submain` 003490B0 | 621 | [ingame.c](../../src/engine/drawing/ingame.c) | Calls truncate\_float, memcpy, flmatInit |

## Engine: files and disc

Reading files from the disc and the hard drive.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `load_nbd_bundle_by_name` | `main` 001AA480 | 145 | [draft](../../src/engine/files_and_disc/nbd_loading.c#L275) | Loads the NBD bundle NAME.NBD (from the room archive with flag 0x10000, else from COMMON\ in ROMDATA.AFS), or with no name the bundle of entry id, then takes in its textures and model |
| `func_001AA1F0` | `main` 001AA1F0 | 162 | [nbd_loading.c](../../src/engine/files_and_disc/nbd_loading.c) | Calls sprintf, read\_default\_archive\_member, memcpy |

## Engine: maths

Angles, vectors and matrices.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_00346CD0` | `submain` 00349F50 | 65 | [draft](../../src/engine/maths/geom.c#L50) | Called by get\_angles\_between\_actors, func\_0034A0E0. Calls flArcTan2, flConvertRtoS, func\_00341860 |
| `func_00345770` | `submain` 00345770 | 188 | [geom_f2.c](../../src/engine/maths/geom_f2.c) | Called by func\_00345030. Calls flmatInit, reset\_world\_matrix, flmatMul33 |
| `func_00345030` | `submain` 00345030 | 213 | [geom_f2.c](../../src/engine/maths/geom_f2.c) | Called by func\_00344CB0. Calls flmatGetTrans, disabled\_feature\_query\_zero, draw\_actor\_node\_axes |
| `func_00344CB0` | `submain` 00344CB0 | 223 | [geom_f2.c](../../src/engine/maths/geom_f2.c) | Calls initialize\_render\_state\_if\_flag\_clear, memset, flSetRenderState |

## Engine: memory

Handing out memory.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `flPS2ReleaseSystemMemory` | `main` 0018DAF0 | 2 | [the other game's C](../../src/engine/memory/system_heap.c#L58) | Releases a block of movable system memory by handle |

## Engine: memory cards

Saving to and loading from memory cards.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `draw_card_screen_message` | `main` 001C6200 | 186 | [draft](../../src/engine/memory_cards/save_screens.c#L1693) | File 2's form of draw\_card\_message, for the card screen on show: it also takes the %t mark, and draws every line of the text that follows |
| `func_001C2E20` | `main` 001C2E20 | 300 | [save_screens.c](../../src/engine/memory_cards/save_screens.c) | Called by boot\_sequence\_step. Calls read\_card\_icon\_asset, register\_unique\_render\_callback\_up, save\_screen\_check\_memory\_card |
| `func_001C4810` | `main` 001C4810 | 545 | [save_screens.c](../../src/engine/memory_cards/save_screens.c) | Called by func\_001C2E20. Calls get\_session\_mode\_byte, McActSave0Set, start\_save\_of\_file\_n |

## Engine: models and animation

3D models and how they move.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `load_enemy_motion_variant` | `main` 001D6630 | 50 | [the other game's C](../../src/engine/models_and_animation/enemyload.c#L764) | Loads type's motion file kind into a free buffer |
| `flPS2ClayRetouchMaterialTag_sub` | `main` 0018BF30 | 62 | [draft](../../src/engine/models_and_animation/mesh_packets.c#L950) | Moves a group's chains after its memory moved: each NEXT tag's address follows the new base |
| `load_paired_data_files` | `main` 001D5070 | 95 | [draft](../../src/engine/models_and_animation/charload.c#L549) | Its name says: load paired data files |
| `func_001DA1F0` | `main` 001DA1F0 | 135 | [draft](../../src/engine/models_and_animation/motionload.c#L708) | Reads the model's picture sets from data (a count, then from 0x10 one 8-byte record a set: id, part, number of materials, offset of the colours): makes a copy of each listed material with the set's ... |
| `precompute_root_matrix_caches` | `main` 001D9FC0 | 139 | [the other game's C](../../src/engine/models_and_animation/motionload.c#L387) | The room objects' bones (a skeleton root each): for each, its root bone's id and the world and bind-pose matrices of the bones under it |
| `construct_sparse_motion_rows` | `main` 001D8490 | 187 | [draft](../../src/engine/models_and_animation/motionload.c#L114) | Reads a roster file's motion groups and builds the table of motion rows in a motion set |
| `flPS2GetClaySize` | `main` 00189E20 | 197 | [draft](../../src/engine/models_and_animation/mesh_packets.c#L259) | The mesh's primitives batched for the group's VU1 program: the counts, the materials used and the packet memory (its size and layout) for them |
| `flExecuteClay` | `main` 0018C030 | 198 | [draft](../../src/engine/models_and_animation/mesh_packets.c#L997) | Draws packet group n (1-based): its matrices (rebuilt when the drawing flags changed, copied or rebuilt when the group keeps none), its textures, then its VU1 program's packets, queued for DMA (the ... |
| `precompute_rooted_skeleton_matrices` | `main` 001D9B70 | 203 | [draft](../../src/engine/models_and_animation/motionload.c#L480) | The room's door models (textures 0x1800-0x1FFF): for each skeleton root (door), its first bone, a number from the first unnumbered bone's scale, its position, and the world and pose matrices of its ... |
| `load_room_script_and_event_data` | `main` 001D7A60 | 232 | [draft](../../src/engine/models_and_animation/charload.c#L435) | Its name says: load room script and event data |
| `reconcile_mode1_asset_caches` | `main` 001D6860 | 268 | [draft](../../src/engine/models_and_animation/enemyload.c#L854) | Loads what the room's enemy groups need for the scenario and lets go of what they no longer do |
| `flPS2SetMaterialData` | `main` 0018B370 | 381 | [draft](../../src/engine/models_and_animation/mesh_packets.c#L689) | A material's part of the group's packet: a DMA call of its chain (chain) after the material's registers and colours for the VU program (by matKind), ending in an MSCNT. |
| `ConvertModelMeshAMO_NormalModel` | `main` 001A3BB0 | 389 | [draft](../../src/engine/models_and_animation/chunk.c#L1421) | Convert a mesh without vertex weights: primitives as ConvertModelMeshAMO\_WeightModel's (no type), vertices of position, normal, colour and (when the mesh has UVs) UV: 0x24 bytes, or 0x1C without UVs ... |
| `ConvertModelMeshAMO_WeightModel` | `main` 001A41D0 | 430 | [draft](../../src/engine/models_and_animation/chunk.c#L1276) | Convert a mesh with vertex weights: its primitives to a u16 list, its vertices to MeshVertex (colours to bytes, weights to 0-255 over at most 4 bones, the strongest last one taking what the rounding ... |
| `Vu1_SelectProgram` | `main` 00198AC0 | 448 | [draft](../../src/engine/models_and_animation/vu1_headers.c#L177) | The VU1 program for the group: by its drawing flags (the low 24 bits; none above) and its mesh (flags \| format: 0x21035/0x121035 plain, 0x221135/0x321135 with bone weights) |
| `flPS2ConvClayData` | `main` 0018A140 | 1,043 | [draft](../../src/engine/models_and_animation/mesh_packets.c#L377) | Build the group's packets: per material, a DMA chain of batches (UNPACK of a header and up to vp->bufSize bytes of vertices, then MSCNT), each vertex as the VU program wants it (position with the ADC ... |

## Engine: movies

Playing the movies (CRI Sofdec).

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_0034D220` | `submain` 0034D220 | 136 | [draft](../../src/engine/movies/movie_f2.c#L187) | Queues the voice file of every shown message (D\_0035F730 names it from the message's bytes) and starts them; online, in stage 6, a message 0x16 or 0x17 without a number is first replaced ... |
| `build_movie_sprite_packet` | `submain` 0034C5C0 | 174 | [draft](../../src/engine/movies/movie.c#L283) | The sprite packet: the picture at (x, y), w x h on screen |

## Engine: not sorted yet

Code whose place nobody has worked out yet.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_00343040` | `submain` 00343040 | 2 | a new file | Nothing known yet |
| `func_001D9290` | `main` 001D9290 | 52 | [draft](../../src/engine/not_sorted_yet/own4_f2.c#L629) | Loads the pictures of the third picture bundle under the ids 0x4200 up and stores each one's cache entry in the array given |
| `func_001C7230` | `main` 001C7230 | 54 | [draft](../../src/engine/not_sorted_yet/own4_f2.c#L132) | Decodes a profile container in place: each halfword after the 16-byte header is xored with a running key (the key starts at the halfword at 2 and steps by x \* 0xB0 mod 65363), and their sum has to ... |
| `request_bank0_event_sound` | `main` 001B82A0 | 56 | [draft](../../src/engine/not_sorted_yet/own4_f2.c#L240) | Asks for a sound effect from bank 0: 0x50 or 0x51 in three of the game's modes, else 0 or 1, plus 2 when the player's first counter is under 40 percent of the second |
| `encode_profile_container` | `main` 001C7050 | 71 | [draft](../../src/engine/not_sorted_yet/own4_f2.c#L492) | Encodes a profile container in place (the decoder is func\_001C7230): 16 random bytes, the header halfwords, then each halfword of the rest is added to the checksum at 4 and xored with a running key ... |
| `load_archive_pictures_to_memory` | `main` 001D6FE0 | 83 | [draft](../../src/engine/not_sorted_yet/own4_f2.c#L589) | Loads the last picture of one archive and the fourth of the language's own archive into the memory at dst (the second one 0x40-aligned after the first); the total size |
| `CngNetMcsP2PPoll` | `main` 001CF880 | 94 | [own1_f2.c](../../src/engine/not_sorted_yet/own1_f2.c) | As in the other game: Runs the peer-to-peer session each frame: waits for the network, sets the player order, then keeps it up |
| `func_00193270` | `main` 00193270 | 97 | [own2_f2.c](../../src/engine/not_sorted_yet/own2_f2.c) | Called by blend\_layer\_motion. Calls build\_orthonormal\_basis\_from\_xy\_inputs\_candidate |
| `func_001B85B0` | `main` 001B85B0 | 128 | [draft](../../src/engine/not_sorted_yet/own2_f2.c#L373) | Plays the actor's sound of one kind at the actor or at one of its bones, on a second channel too when the place asks for one |
| `f2_func_001B2B50` | `main` 001B2B50 | 203 | [own1_f2.c](../../src/engine/not_sorted_yet/own1_f2.c) | Called by func\_001B2B20 |
| `func_003512D0` | `submain` 003512D0 | 545 | [helpers_own1_f2.c](../../src/engine/not_sorted_yet/helpers_own1_f2.c) | Called by func\_0034F0B0 |
| `func_00351F10` | `submain` 00351F10 | 549 | [helpers_own1_f2.c](../../src/engine/not_sorted_yet/helpers_own1_f2.c) | Calls memset, memcpy |

## Engine: pictures and textures

Pictures, textures and video memory.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `locate_tim2_first_mip_payload` | `main` 001A5550 | 53 | [draft](../../src/engine/pictures_and_textures/tim2.c#L221) | The image of a mipmap level |
| `func_001CF620` | `main` 001D3170 | 98 | [draft](../../src/engine/pictures_and_textures/ipu.c#L99) | Loads picture id's file (D\_00234E60) into the work area and lays out the movie's buffers after it |

## Engine: sound

Sound effects and music.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `SdrSeReq` | `main` 001A6E60 | 66 | [draft](../../src/engine/sound/sdr.c#L305) | Its name says: SdrSeReq |
| `SdrSeChg` | `main` 001A7070 | 72 | [draft](../../src/engine/sound/sdr.c#L361) | Its name says: SdrSeChg |
| `sdr_dmaadr_set` | `main` 001A72A0 | 73 | [draft](../../src/engine/sound/sdr.c#L746) | Its name says: sdr dmaadr set |
| `queue_sound_bank_transfers` | `main` 001AC9D0 | 103 | [draft](../../src/engine/sound/sebank.c#L367) | Its name says: queue sound bank transfers |
| `func_001AD1B0` | `main` 001AD1B0 | 156 | [sebank.c](../../src/engine/sound/sebank.c) | Called by func\_001AC9C0. Calls pop\_sound\_bank\_queue\_slot, strcmp, memcpy |
| `func_001A7F00` | `main` 001A7F00 | 236 | [draft](../../src/engine/sound/sdr.c#L603) | sending\_req: pack one queued command; its opcode says how many bytes it takes |
| `merge_sound_bank_metadata` | `main` 001BE050 | 938 | [draft](../../src/engine/sound/sebank.c#L1271) | Combines the headers of several sound banks into the single header of the merged bank |

## Engine: starting up

Starting the game, the options and running each frame.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `record_pool_reserve` | `main` 001B2780 | 69 | [draft](../../src/engine/starting_up/gamework.c#L92) | A part buffer of count entries for owner |
| `flPS2DrawPreparation` | `main` 001A05C0 | 103 | [draft](../../src/engine/starting_up/frame.c#L310) | Start the next frame: clear it (a full-screen sprite in the clear colour) and set the GS state |
| `decode_npc_set_file_to_spawns` | `main` 001DB780 | 170 | [draft](../../src/engine/starting_up/scenario.c#L324) | The room's NPC placements (r%03d.npc) |
| `refresh_spk_spm_resource_tables` | `main` 001DB2E0 | 263 | [draft](../../src/engine/starting_up/scenario.c#L582) | The room's speech data for the scene variant lookup\_scene\_auxiliary\_resource\_index picks: per character (and a shared one, slot 4) sp%02d%02d%02d.bin and spm...bin |
| `build_texture_file_name` | `main` 001D4140 | 573 | [the other game's C](../../src/engine/starting_up/bootinit.c#L838) | The file name for texture id (kind 0) or model (kind 1); arg is the id's argument (low 16 bits a number, high 16 bits a sub-number) |

## Engine: text

Fonts and writing text on the screen.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_001C18D0` | `main` 001C18D0 | 42 | [draft](../../src/engine/text/text.c#L253) | The string for number: kind's own line when number is 0, else the numbered entry listed under number - 1 |
| `append_gs_image_upload_dma_packet` | `main` 001B6860 | 94 | [draft](../../src/engine/text/font.c#L141) | GS packet: an image upload of w x h pixels from src to (dx, dy) in the buffer at dbp |
| `func_001B3DB0` | `main` 001B4A80 | 159 | [draft](../../src/engine/text/font.c#L364) | Sets a second text list up for font `mode`, with its packet buffers in the space after the glyphs instead of the fixed ones |
| `append_preexpanded_text_bitmap_glyphs_with_horizontal_or_vertical_layout_candidate` | `main` 001B6DC0 | 162 | [draft](../../src/engine/text/font.c#L1529) | Its name says: append preexpanded text bitmap glyphs with horizontal or vertical layout |

## Menus: collection

The Collection menu, its list screens and unlock flags.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_00554870` | `demo` 00554870 | 25 | [draft](../../src/menus/collection/lists_f2.c#L206) | Runs the list screen's draw step when it is at step 9, 10 or 15 |
| `func_0054BC60` | `demo` 0054BC60 | 83 | [draft](../../src/menus/collection/listscreen_f2.c#L1011) | One of the yes/no window's boxes (D\_00568890[k]) growing open: across over unk70, down over unk74, faded by unk78 |
| `func_0055BC70` | `demo` 0055BC70 | 104 | [draft](../../src/menus/collection/lists_f2.c#L2902) | The pick screen's task step: fades in, runs func\_001C2A50 until func\_001C2E20 is done, then leaves (or, with gSaveJustLoaded set, sets D\_00308092 and the task's unk70) |
| `func_0055B3B0` | `demo` 0055B3B0 | 110 | [draft](../../src/menus/collection/lists_f2.c#L2681) | Starts each wheel entry's move to the next place (back: the previous one): from and to on the wheel (680 around, entries 40 apart past the end), the step per frame, and whether it's a short one |
| `func_00544EB0` | `demo` 00544EB0 | 122 | [draft](../../src/menus/collection/collection_f2.c#L678) | Zooms the picture (640 x 402) from shown toward zoom about its middle, keeping it over the screen |
| `func_0054C2F0` | `demo` 0054C2F0 | 167 | [draft](../../src/menus/collection/listscreen_f2.c#L1050) | Sorts the unlocked items of D\_00564FC0 into the seven groups (by D\_00567F00's group), keeping sel's item picked |
| `func_00561E20` | `demo` 00561E20 | 178 | [draft](../../src/menus/collection/lists_f2.c#L3396) | Fills the menu with the opened items of character id's range and those listed under it, and picks them into the work's rows; how many lines |
| `func_00552340` | `demo` 00552340 | 187 | [lists_f2.c](../../src/menus/collection/lists_f2.c) | Called by func\_00551980. Calls func\_005517C0 |
| `func_0055D0C0` | `demo` 0055D0C0 | 190 | [draft](../../src/menus/collection/lists_f2.c#L1451) | The brightness screen: its boxes (the sixth lit brighter), the marker moved by the brightness being set (shown as it goes), seven lines of text (the first centred and bigger) and the value from 0x80 ... |
| `func_0055DF80` | `demo` 0055DF80 | 227 | [draft](../../src/menus/collection/lists_f2.c#L1664) | The sound screen: its boxes (the picked line's lit), the two volume bars (lit up to each volume), the last two boxes, then the lines (mono or stereo, as sound says) |
| `func_0055D7A0` | `demo` 0055D7A0 | 287 | [lists_f2.c](../../src/menus/collection/lists_f2.c) | Calls set\_active\_font\_draw\_order\_word78, set\_active\_font\_palette\_index\_word, set\_font\_line\_and\_advance\_size |
| `func_00558430` | `demo` 00558430 | 333 | [lists_f2.c](../../src/menus/collection/lists_f2.c) | Called by func\_00552660. Calls unregister\_render\_callback, register\_unique\_render\_callback\_up, request\_bank\_twelve\_sound\_by\_event |
| `func_00558970` | `demo` 00558970 | 334 | [lists_f2.c](../../src/menus/collection/lists_f2.c) | Called by func\_00552660. Calls unregister\_render\_callback, register\_unique\_render\_callback\_up, request\_bank\_twelve\_sound\_by\_event |
| `func_00546870` | `demo` 00546870 | 335 | [collection_f2.c](../../src/menus/collection/collection_f2.c) | Called by func\_00546590, func\_005467A0 |
| `func_00562A20` | `demo` 00562A20 | 373 | [lists_f2.c](../../src/menus/collection/lists_f2.c) | Called by func\_005627B0. Calls request\_bank\_twelve\_sound\_by\_event, unregister\_render\_callback, register\_unique\_render\_callback\_up |
| `func_0054B2A0` | `demo` 0054B2A0 | 397 | [listscreen_f2.c](../../src/menus/collection/listscreen_f2.c) | Called by func\_00549DA0. Calls func\_0054BDB0, func\_0054B150, func\_0054AE10 |
| `func_00551980` | `demo` 00551980 | 400 | [lists_f2.c](../../src/menus/collection/lists_f2.c) | Called by func\_00552660. Calls func\_00551830, func\_00551810, func\_00551820 |
| `func_00557DC0` | `demo` 00557DC0 | 411 | [lists_f2.c](../../src/menus/collection/lists_f2.c) | Calls set\_active\_font\_draw\_order\_word78, set\_active\_font\_palette\_index\_word, set\_font\_line\_and\_advance\_size |
| `func_00557110` | `demo` 00557110 | 417 | [lists_f2.c](../../src/menus/collection/lists_f2.c) | Calls get\_character\_names, set\_active\_font\_draw\_order\_word78, set\_active\_font\_palette\_index\_word |
| `func_00553420` | `demo` 00553420 | 514 | [lists_f2.c](../../src/menus/collection/lists_f2.c) | Calls set\_active\_font\_draw\_order\_word78, set\_active\_font\_palette\_index\_word, set\_font\_line\_and\_advance\_size |
| `func_00555450` | `demo` 00555450 | 646 | [lists_f2.c](../../src/menus/collection/lists_f2.c) | Called by func\_00554870. Calls set\_active\_font\_packed\_rgba, set\_font\_line\_and\_advance\_size, set\_active\_font\_cursor\_xy |
| `func_00559050` | `demo` 00559050 | 652 | [lists_f2.c](../../src/menus/collection/lists_f2.c) | Called by func\_00552660. Calls request\_bank\_twelve\_sound\_by\_event, func\_00545A70, func\_0055B260 |
| `func_005548E0` | `demo` 005548E0 | 699 | [lists_f2.c](../../src/menus/collection/lists_f2.c) | Called by func\_00554870. Calls set\_active\_font\_packed\_rgba, set\_font\_line\_and\_advance\_size, set\_active\_font\_cursor\_xy |
| `func_00553C30` | `demo` 00553C30 | 768 | [lists_f2.c](../../src/menus/collection/lists_f2.c) | Called by func\_00552660. Calls unregister\_render\_callback, register\_unique\_render\_callback\_up, request\_bank\_twelve\_sound\_by\_event |
| `func_005562C0` | `demo` 005562C0 | 913 | [lists_f2.c](../../src/menus/collection/lists_f2.c) | Called by func\_00552660. Calls unregister\_render\_callback, register\_unique\_render\_callback\_up, request\_bank\_twelve\_sound\_by\_event |

## Menus: in game

The map screen's code and File 2's code entry, from GAME.BIN, not yet sorted by screen.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_006B4BC0` | `game` 006B4BC0 | 56 | [screens.c](../../src/menus/in_game/screens.c) | Called by mark\_player\_has\_item, func\_005C5600 |
| `func_006E6C00` | `game` 006E6C00 | 72 | [menus_f2.c](../../src/menus/in_game/menus_f2.c) | Calls resolve\_resource\_byte\_id\_table32, Job\_Clear, func\_0058EB60 |
| `func_006E6AA0` | `game` 006E6AA0 | 85 | [menus_f2.c](../../src/menus/in_game/menus_f2.c) | Calls publish\_actor\_pending\_interaction\_code\_candidate, request\_or\_release\_timed\_claim\_slot\_using\_local\_session\_owner, classify\_timed\_claim\_slot\_against\_local |
| `func_00711C30` | `game` 00711C30 | 117 | [menus_f2.c](../../src/menus/in_game/menus_f2.c) | Calls PlayerFlag\_Put, EvFlag\_PutAsOurs, Job\_Clear |
| `func_006E6D20` | `game` 006E6D20 | 122 | [menus_f2.c](../../src/menus/in_game/menus_f2.c) | Calls consume\_or\_transform\_matching\_primary\_inventory\_content\_candidate, request\_or\_release\_timed\_claim\_slot\_using\_local\_session\_owner, classify\_timed\_claim\_slot\_against\_local |
| `func_007119D0` | `game` 007119D0 | 150 | [menus_f2.c](../../src/menus/in_game/menus_f2.c) | Calls Job\_Clear, func\_0065CD90 |
| `func_00711E10` | `game` 00711E10 | 173 | [menus_f2.c](../../src/menus/in_game/menus_f2.c) | Calls publish\_actor\_pending\_interaction\_code\_candidate, request\_or\_release\_timed\_claim\_slot\_using\_local\_session\_owner, classify\_timed\_claim\_slot\_against\_local |

## Menus: inventory map and files

The inventory screen, the item box, the map, the file reader and item messages.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_006ABCB0` | `game` 006BB400 | 8 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Called by func\_006ABD70 |
| `f2_func_006B5330` | `game` 006B5330 | 23 | [files_and_map_f2.c](../../src/menus/inventory_map_and_files/files_and_map_f2.c) | Nothing known yet |
| `func_006AB4E0` | `game` 006BB0F0 | 25 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L792) | Loads the item messages (which -1: as the state says) |
| `func_006BACD0` | `game` 006BACD0 | 29 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Nothing known yet |
| `f2_func_006B5440` | `game` 006B5440 | 36 | [files_and_map_f2.c](../../src/menus/inventory_map_and_files/files_and_map_f2.c) | Called by load\_scene\_text\_packs, func\_006BAB40. Calls setup\_image\_packet\_buffers, f2\_func\_006B5740 |
| `f2_func_006BB420` | `game` 006BB420 | 40 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Nothing known yet |
| `func_006B4A60` | `game` 006B4A60 | 43 | [files_and_map_f2.c](../../src/menus/inventory_map_and_files/files_and_map_f2.c) | Called by func\_005C1F60. Calls lookup\_scene\_adx\_basename\_by\_scenario |
| `func_006BAC20` | `game` 006BAC20 | 43 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Nothing known yet |
| `func_006B4FE0` | `game` 006B4FE0 | 47 | [files_and_map_f2.c](../../src/menus/inventory_map_and_files/files_and_map_f2.c) | Nothing known yet |
| `func_006BC0C0` | `game` 006BC0C0 | 49 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Called by Char\_TakePendingHit, Player\_UpdateVirus, tick\_actor\_stat\_threshold\_notification. Calls func\_006AB4E0, func\_006AA980 |
| `func_006BCF00` | `game` 006BCF00 | 49 | [files_and_map_14_f2.c](../../src/menus/inventory_map_and_files/files_and_map_14_f2.c) | Called by Speech\_Update, func\_006ACE70 |
| `func_006BB320` | `game` 006BB320 | 56 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Called by func\_006ABD70 |
| `append_consecutive_item_icon_uploads` | `game` 006B68F0 | 64 | [files_and_map_2.c](../../src/menus/inventory_map_and_files/files_and_map_2.c) | Its name says: append consecutive item icon uploads |
| `func_006BD110` | `game` 006BD110 | 64 | [files_and_map_3.c](../../src/menus/inventory_map_and_files/files_and_map_3.c) | Called by rebuild\_visible\_player\_ui\_list\_with\_local\_player\_first\_candidate. Calls Player\_GetHealthLevel, Player\_GetVirusLevel |
| `func_006C66A0` | `game` 006C66A0 | 65 | [files_and_map_22_f2.c](../../src/menus/inventory_map_and_files/files_and_map_22_f2.c) | Called by func\_006AE420. Calls func\_006B6330 |
| `func_006AA100` | `game` 006B9A00 | 66 | [draft](../../src/menus/inventory_map_and_files/files_and_map_12_f2.c#L382) | REWRITE \| 61 words off (75 vs 66) \| confidence high \| next: the original keeps the work pointer in t9 across the calls (the callees leave it alone); the 36-byte copy is a word loop, so copy through ... |
| `func_006BE890` | `game` 006BE890 | 66 | [files_and_map_20_f2.c](../../src/menus/inventory_map_and_files/files_and_map_20_f2.c) | Called by func\_006B1D00. Calls ItemSlot\_GetInfo |
| `func_006BCD40` | `game` 006BCD40 | 76 | [files_and_map_20_f2.c](../../src/menus/inventory_map_and_files/files_and_map_20_f2.c) | Called by func\_006BEF50, func\_006BF0C0. Calls func\_006AAFC0, func\_006BC7B0 |
| `insert_or_replace_bounded_position_record_by_byte_id_candidate` | `game` 006C9570 | 76 | [files_and_map_f2.c](../../src/menus/inventory_map_and_files/files_and_map_f2.c) | Its name says: insert or replace bounded position record by byte id |
| `find_map_view_containing_room_with_height_layer_admission_candidate` | `game` 006B8130 | 78 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L646) | The floor of room at height y: the first whose parts include the room, among those of its group y is below the next one of; -1 if none |
| `func_006A7BE0` | `game` 006B73B0 | 80 | [the other game's C](../../src/menus/inventory_map_and_files/files_and_map.c#L605) | The map parts (byte 1 of each) of the floor room is on that belong to this scenario's variant of it, for the rooms with such parts |
| `rebuild_visible_player_ui_list_with_local_player_first_candidate` | `game` 006BD210 | 87 | [files_and_map_3.c](../../src/menus/inventory_map_and_files/files_and_map_3.c) | As in the other game: Rebuilds the menu's player list: our player first, then the others who are shown, 0xFF for the rest |
| `admit_map_room_and_mark_its_door_record_groups_candidate` | `game` 006BAF10 | 89 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L735) | Marks room (and the map parts it shows) seen |
| `func_006C6520` | `game` 006C6520 | 94 | [files_and_map_22_f2.c](../../src/menus/inventory_map_and_files/files_and_map_22_f2.c) | Called by func\_006C2D90. Calls test\_byte\_bank\_flag\_unbounded, func\_006B6330 |
| `func_006AAE20` | `game` 006BA710 | 101 | [files_and_map_14_f2.c](../../src/menus/inventory_map_and_files/files_and_map_14_f2.c) | Called by tick\_item\_message\_background\_and\_enqueue\_selected\_packet\_candidate. Calls func\_006BA450, func\_006A9E20 |
| `func_006C6850` | `game` 006C6850 | 112 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Called by func\_006B6F00. Calls get\_content\_property\_zero\_scaled, get\_content\_property\_signed\_half\_six, func\_00589890 |
| `func_006B4D50` | `game` 006B4D50 | 117 | [files_and_map_f2.c](../../src/menus/inventory_map_and_files/files_and_map_f2.c) | Nothing known yet |
| `tick_item_message_background_and_enqueue_selected_packet_candidate` | `game` 006B8390 | 127 | [files_and_map_2.c](../../src/menus/inventory_map_and_files/files_and_map_2.c) | Its name says: tick item message background and enqueue selected packet |
| `func_006B5120` | `game` 006B5120 | 132 | [files_and_map_f2.c](../../src/menus/inventory_map_and_files/files_and_map_f2.c) | Calls spawn\_scaled\_effect\_by\_table, construct\_dual\_pool\_white\_transient\_light\_from\_point\_surface\_query\_candidate, Thing\_GetHeldObject |
| `draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate` | `game` 006C91A0 | 132 | [the other game's C](../../src/menus/inventory_map_and_files/files_and_map_4.c#L104) | Draws n sprites in color |
| `f2_func_006B5740` | `game` 006B5740 | 135 | [draft](../../src/menus/inventory_map_and_files/files_and_map_12_f2.c#L317) | Lays out the two display packets of the GS list (one per buffer) from `base` and returns the 64-byte aligned end; halves the palette's alpha first in video mode 2 |
| `func_006CA2D0` | `game` 006CA2D0 | 148 | [files_and_map_12_f2.c](../../src/menus/inventory_map_and_files/files_and_map_12_f2.c) | Called by gameplay\_ui\_update\_dispatch. Calls reset\_ui\_aux\_flags\_and\_callback, enable\_shared\_ui\_render\_callback\_once, func\_0058FD10 |
| `func_006BDB50` | `game` 006BDB50 | 157 | [files_and_map_20_f2.c](../../src/menus/inventory_map_and_files/files_and_map_20_f2.c) | Called by func\_006B1D00. Calls func\_006ADE30 |
| `func_006ABD70` | `game` 006BB550 | 163 | [files_and_map_f2.c](../../src/menus/inventory_map_and_files/files_and_map_f2.c) | Called by Msg\_ShowNext, sequence\_eight\_phase\_scenario\_room\_destination\_resource\_transition\_candidate\_005CF3D0. Calls load\_loading\_messageF2, func\_006BB320, func\_006ABCB0 |
| `func_006BA450` | `game` 006BA450 | 173 | [files_and_map_14_f2.c](../../src/menus/inventory_map_and_files/files_and_map_14_f2.c) | Called by func\_006AAE20. Calls func\_006AAA50 |
| `func_006A9E20` | `game` 006B9720 | 176 | [files_and_map_2.c](../../src/menus/inventory_map_and_files/files_and_map_2.c) | Called by tick\_item\_message\_background\_and\_enqueue\_selected\_packet\_candidate, func\_006AA100, func\_006AA210. Calls append\_item\_message\_alpha\_mode\_state, append\_item\_message\_texture, ... |
| `func_006B5E40` | `game` 006B5E40 | 177 | [files_and_map_12_f2.c](../../src/menus/inventory_map_and_files/files_and_map_12_f2.c) | Called by load\_scene\_text\_packs, func\_006BAB40, func\_006AB4B0. Calls Map\_IsLevelShown, find\_map\_view\_containing\_room\_with\_height\_layer\_admission\_candidate, copy\_up\_to\_sixteen\_map\_view\_identifier |
| `func_006C5F60` | `game` 006C5F60 | 183 | [files_and_map_4.c](../../src/menus/inventory_map_and_files/files_and_map_4.c) | Called by func\_006B66F0. Calls draw\_counted\_ui\_atlas\_sprites\_or\_solid\_rectangles\_candidate |
| `append_item_icon_texture_upload_and_textured_sprite_packet_candidate` | `game` 006B88A0 | 192 | [draft](../../src/menus/inventory_map_and_files/files_and_map_5.c#L142) | Its name says: append item icon texture upload and textured sprite packet |
| `gameplay_ui_update_dispatch` | `game` 006BBDC0 | 192 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L1061) | Once a frame: the in-game menu (opened with its buttons when it is closed) |
| `append_map_tile_sprite_packet_from_cached_uv_and_draw_state_candidate` | `game` 006B8F20 | 220 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Its name says: append map tile sprite packet from cached uv and draw state |
| `func_006B6110` | `game` 006B6110 | 224 | [files_and_map_12_f2.c](../../src/menus/inventory_map_and_files/files_and_map_12_f2.c) | Called by func\_006B5E40. Calls append\_item\_message\_16\_color\_clut\_upload, append\_map\_psm4\_texture\_upload\_reference |
| `func_006BE460` | `game` 006BE460 | 266 | [draft](../../src/menus/inventory_map_and_files/files_and_map_12_f2.c#L529) | REWRITE \| 226 words off (259 vs 266) \| confidence high \| next: the original keeps the slot flag pointer and both coordinates across the three layout loops (one loop copy per mode), and each ... |
| `func_006AE420` | `game` 006BDE70 | 302 | [files_and_map_f2.c](../../src/menus/inventory_map_and_files/files_and_map_f2.c) | Called by gameplay\_ui\_update\_dispatch, func\_005C8600, func\_005CEED0. Calls reset\_ui\_aux\_flags\_and\_callback, enable\_shared\_ui\_render\_callback\_once, func\_006AE930 |
| `func_006C3FF0` | `game` 006C3FF0 | 304 | [files_and_map_16_f2.c](../../src/menus/inventory_map_and_files/files_and_map_16_f2.c) | Called by func\_006B5B60. Calls draw\_local\_extra\_storage\_icon, func\_006B4400 |
| `func_006AD960` | `game` 006BD3C0 | 305 | [files_and_map_5.c](../../src/menus/inventory_map_and_files/files_and_map_5.c) | Called by func\_006AE420, func\_006AF010. Calls ItemSlot\_GetInfo, snapshot\_local\_actor\_thirty\_two\_storage, func\_006AAFC0 |
| `func_006B5960` | `game` 006B5960 | 309 | [files_and_map_12_f2.c](../../src/menus/inventory_map_and_files/files_and_map_12_f2.c) | Called by func\_006B53D0. Calls append\_item\_message\_16\_color\_clut\_upload, func\_006AA0E0 |
| `func_006B5B60` | `game` 006C5750 | 347 | [files_and_map_3.c](../../src/menus/inventory_map_and_files/files_and_map_3.c) | Called by func\_006B60E0. Calls draw\_counted\_ui\_atlas\_sprites\_or\_solid\_rectangles\_candidate, func\_006C3FF0 |
| `func_006AA210` | `game` 006B9B10 | 415 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Called by tick\_item\_message\_background\_and\_enqueue\_selected\_packet\_candidate. Calls write\_item\_message\_background\_uv\_scroll, func\_006A9E20 |
| `func_006B4C70` | `game` 006C47F0 | 431 | [files_and_map_3.c](../../src/menus/inventory_map_and_files/files_and_map_3.c) | Called by func\_006B60E0. Calls test\_inventory\_primary\_modal\_action, test\_item\_detail\_shown, test\_numeric\_inventory\_content\_subset |
| `func_006B6B00` | `game` 006B6B00 | 553 | [files_and_map_f2.c](../../src/menus/inventory_map_and_files/files_and_map_f2.c) | Called by func\_006B72D0. Calls Map\_IsLevelShown, set\_item\_message\_packet\_rgba\_word\_candidate, set\_item\_message\_packet\_palette\_selection\_candidate |
| `func_006C33A0` | `game` 006C33A0 | 686 | [files_and_map_8.c](../../src/menus/inventory_map_and_files/files_and_map_8.c) | Called by gameplay\_ui\_update\_dispatch. Calls enable\_shared\_ui\_render\_callback\_once, find\_map\_view\_for\_actor\_room\_and\_rounded\_height\_candidate, Map\_IsLevelShown |
| `func_006B74F0` | `game` 006B74F0 | 699 | [files_and_map_f2.c](../../src/menus/inventory_map_and_files/files_and_map_f2.c) | Called by func\_006B72D0. Calls select\_marker\_group, func\_006BB080 |
| `func_006BF640` | `game` 006BF640 | 907 | [draft](../../src/menus/inventory_map_and_files/files_and_map_25_f2.c#L101) | REWRITE \| 700 words off (687 vs 907) \| confidence medium \| next: the original inlines both store-item branches and the three group scans; the callee-saved register s1 is compared in the sub-menu ... |
| `func_006C0520` | `game` 006C0520 | 1,155 | [draft](../../src/menus/inventory_map_and_files/files_and_map_25_f2.c#L444) | REWRITE \| 728 words off (1116 vs 1155) \| confidence medium \| next: the original spreads the item-box exits over many separate stores (the pair 3044/3038 is stored twice in four exits) and keeps ... |
| `func_006B1D00` | `game` 006C17D0 | 1,209 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Called by func\_006AF010. Calls ItemSlot\_GetInfo, clear\_inventory\_ui\_selection\_flag\_candidate, enable\_shared\_ui\_render\_callback\_once |
| `func_006B72D0` | `game` 006C6DD0 | 1,284 | [files_and_map_22_f2.c](../../src/menus/inventory_map_and_files/files_and_map_22_f2.c) | Called by registered\_ui\_render\_callback\_acquire. Calls enqueue\_item\_icon\_map\_packets, project\_integer\_world\_xz, count\_cbyte\_ui\_descriptors |

## Menus: title screen

The title screen, the menus before a game, the demos.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_00543040` | `demo` 00543040 | 2 | a new file | Nothing known yet |
| `func_00549290` | `demo` 00549290 | 123 | [draft](../../src/menus/title_screen/objmot_f2.c#L981) | Steps the viewer's motion by d (100 steps become one) to the next one o has; past either end twice, the motion is cleared |
| `func_0054E6B0` | `demo` 0054E6B0 | 205 | [own2_f2.c](../../src/menus/title_screen/own2_f2.c) | Called by func\_005442B0, func\_00564340. Calls flPS2\_Mem\_move16\_16A, convert\_color\_to\_half\_intensity, flPS2psAddQueue |
| `func_005412A0` | `demo` 0054FB00 | 214 | [the other game's C](../../src/menus/title_screen/title.c#L618) | Sub 1: attract mode, the two demo movies in turn (each with its own sound) |
| `func_00549650` | `demo` 00549650 | 222 | [objmot_f2.c](../../src/menus/title_screen/objmot_f2.c) | Called by func\_00547C50. Calls flSetRenderState, memset |
| `func_00563450` | `demo` 00563450 | 273 | [title.c](../../src/menus/title_screen/title.c) | Called by func\_005638A0. Calls set\_active\_font\_draw\_order\_word78, set\_active\_font\_palette\_index\_word, set\_active\_font\_packed\_rgba |
| `func_00552660` | `demo` 00552660 | 316 | [title.c](../../src/menus/title_screen/title.c) | Called by func\_00550C20. Calls request\_bank\_twelve\_sound\_by\_event, cancel\_profile\_fade\_clear\_fullscreen, load\_event\_list\_to\_addr |
| `func_00561230` | `demo` 00561230 | 391 | [title.c](../../src/menus/title_screen/title.c) | Called by func\_00562550. Calls memset, strcpy, sprintf |
| `f2_func_00552CF0` | `demo` 00552CF0 | 441 | [own1_f2.c](../../src/menus/title_screen/own1_f2.c) | Called by func\_00552660. Calls register\_unique\_render\_callback\_up, request\_bank\_twelve\_sound\_by\_event, configure\_stream\_channel\_level\_ramp |
| `func_005638A0` | `demo` 005638A0 | 679 | [title.c](../../src/menus/title_screen/title.c) | Calls set\_active\_font\_draw\_order\_word78, set\_font\_line\_and\_advance\_size, set\_active\_font\_palette\_index\_word |

## Online: connection

Talking to the online servers: the network connection itself.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `f2_func_001CC130` | `main` 001CC130 | 2 | [mcs_session_update.c](../../src/online/connection/mcs_session_update.c) | Called by CngNetMcsP2PInit |
| `CngSessionStart_online` | `main` 001CF790 | 50 | [draft](../../src/online/connection/device_and_session_start.c#L99) | Its name says: CngSessionStart online |
| `DeviceUpdateStatus` | `main` 001CF420 | 88 | [netdev_load_selected_driver.c](../../src/online/connection/netdev_load_selected_driver.c) | Its name says: DeviceUpdateStatus |
| `CngRecvMsg` | `main` 001CFAA0 | 100 | [draft](../../src/online/connection/session_traffic.c#L41) | The next message from the session into out, with its sender in \*id: a member leaving is taken out of the member list (4), game data is appended (1); 32 after a session error |
| `InetDisconnectAll` | `main` 001D29A0 | 381 | [connect_disconnect_step.c](../../src/online/connection/connect_disconnect_step.c) | Its name says: InetDisconnectAll |
| `mcsls_recv` | `main` 001CD7D0 | 472 | [mcs_session_start.c](../../src/online/connection/mcs_session_start.c) | Its name says: mcsls recv |
| `prot_00` | `main` 001D1210 | 659 | [net_connection.c](../../src/online/connection/net_connection.c) | Its name says: prot 00 |
| `prot_01` | `main` 001D1C60 | 782 | [net_connection.c](../../src/online/connection/net_connection.c) | Its name says: prot 01 |

## Online: game session

An online game while it runs: joining it, passing messages, who owns which item.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_007D2040` | `netaq` 007D2040 | 2 | a new file | Nothing known yet |
| `func_007D4B30` | `netaq` 007D4B30 | 225 | [draft](../../src/online/game_session/aq_msg.c#L1141) | Nothing known yet |
| `func_00820080` | `netaq` 007D2080 | 326 | a new file | Called by drain\_nine\_channel\_receive\_descriptors. Calls disabled\_feature\_query\_zero, draw\_debug\_text\_at\_cursor, apply\_aligned\_bundled\_gameplay\_updates |
| `func_007D5210` | `netaq` 007D5210 | 1,295 | [stubs_f2.c](../../src/online/game_session/stubs_f2.c) | Called by func\_00823050. Calls sprintf, copy\_record\_label\_one\_line, can\_take\_item\_code |

## Online: game session, keeping players in step

Telling the other players of an online game what happens here, and acting on what they tell.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_006ED460` | `game` 006ED460 | 66 | [enemy_messages_f2.c](../../src/online/game_session/keeping_players_in_step/enemy_messages_f2.c) | Called by func\_006E84A0. Calls decode\_three\_signed18bit\_xyz\_fields\_to\_integer\_words\_candidate, read\_low\_order\_integer\_bits, func\_006EFE00 |
| `func_006EAA80` | `game` 006EAA80 | 80 | [enemy_messages_f2.c](../../src/online/game_session/keeping_players_in_step/enemy_messages_f2.c) | Called by func\_006E84A0. Calls func\_006EFE00 |
| `func_006EA910` | `game` 006EA910 | 90 | [enemy_messages_f2.c](../../src/online/game_session/keeping_players_in_step/enemy_messages_f2.c) | Called by construct\_actor\_state\_message\_by\_opcode\_and\_update\_snapshot\_candidate |
| `func_006EAE40` | `game` 006EAE40 | 93 | [enemy_messages_f2.c](../../src/online/game_session/keeping_players_in_step/enemy_messages_f2.c) | Called by func\_006E84A0. Calls dispatch\_actor\_snapshot\_terminal, dispatch\_actor\_snapshot\_pose\_policy, func\_006EFE00 |
| `func_006EA790` | `game` 006EA790 | 95 | [enemy_messages_f2.c](../../src/online/game_session/keeping_players_in_step/enemy_messages_f2.c) | Called by func\_006E84A0. Calls Nav\_GetNodePos, dispatch\_actor\_snapshot\_terminal, dispatch\_actor\_snapshot\_pose\_policy |
| `func_006EEC40` | `game` 006EEC40 | 95 | [enemy_messages_f2.c](../../src/online/game_session/keeping_players_in_step/enemy_messages_f2.c) | Called by func\_006E84A0. Calls dispatch\_actor\_snapshot\_terminal, dispatch\_actor\_snapshot\_pose\_policy, func\_006EFE00 |
| `func_006E9EE0` | `game` 006E9EE0 | 110 | [enemy_messages_f2.c](../../src/online/game_session/keeping_players_in_step/enemy_messages_f2.c) | Called by construct\_actor\_state\_message\_by\_opcode\_and\_update\_snapshot\_candidate. Calls encode\_float\_xyz, append\_low\_order\_integer\_bits, clear\_work\_byte45\_bit20\_candidate |
| `func_006E9AD0` | `game` 006E9AD0 | 117 | [enemy_messages_f2.c](../../src/online/game_session/keeping_players_in_step/enemy_messages_f2.c) | Called by construct\_actor\_state\_message\_by\_opcode\_and\_update\_snapshot\_candidate. Calls encode\_float\_xyz, append\_low\_order\_integer\_bits, clear\_work\_byte45\_bit20\_candidate |
| `select_nearby_eligible_related_actor_and_record_request_candidate` | `game` 00625420 | 126 | [online.c](../../src/online/game_session/keeping_players_in_step/online.c) | Its name says: select nearby eligible related actor and record request |
| `func_006EA0A0` | `game` 006EA0A0 | 133 | [enemy_messages_f2.c](../../src/online/game_session/keeping_players_in_step/enemy_messages_f2.c) | Called by func\_006E84A0. Calls decode\_three\_signed18bit\_xyz\_fields\_to\_integer\_words\_candidate, read\_low\_order\_integer\_bits, dispatch\_actor\_snapshot\_terminal |
| `func_006E9CB0` | `game` 006E9CB0 | 140 | [enemy_messages_f2.c](../../src/online/game_session/keeping_players_in_step/enemy_messages_f2.c) | Called by func\_006E84A0. Calls decode\_three\_signed18bit\_xyz\_fields\_to\_integer\_words\_candidate, read\_low\_order\_integer\_bits, dispatch\_actor\_snapshot\_terminal |
| `func_006EDC10` | `game` 006EDC10 | 140 | [enemy_messages_f2.c](../../src/online/game_session/keeping_players_in_step/enemy_messages_f2.c) | Called by func\_006E84A0. Calls restore\_sparse\_target\_score\_rows\_from\_four\_compact\_rank\_words\_candidate, dispatch\_actor\_snapshot\_terminal, dispatch\_actor\_snapshot\_pose\_policy |

## Online: lobby

The online lobby: logging in, rooms, chat, mail.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_00543040` | `netwk` 00543040 | 2 | a new file | Nothing known yet |

## Online: lobby, accounts and records

Accounts, players' records and results.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_005BCE30` | `netwk` 005B52F0 | 81 | [online_results_and_rankings_small.c](../../src/online/lobby/accounts_and_records/online_results_and_rankings_small.c) | Called by roomlist\_screen\_tick. Calls CpInetGetStatus, set\_substate5\_with\_val, txn\_substate\_dispatch |
| `CharChoice_Build` | `netwk` 005AC570 | 107 | [the other game's C](../../src/online/lobby/accounts_and_records/online_results_and_rankings_small.c#L3029) | Its name says: CharChoice Build |
| `mask_dictionary_terms` | `netwk` 005A3C50 | 117 | [draft](../../src/online/lobby/accounts_and_records/online_results_and_rankings_small.c#L8687) | Its name says: mask dictionary terms |
| `func_005A31F0` | `netwk` 005A31F0 | 171 | [online_results_and_rankings_small.c](../../src/online/lobby/accounts_and_records/online_results_and_rankings_small.c) | Called by func\_0054C9F0. Calls PlayerList\_MarkSeen, strcpy, strlen |
| `func_005BD010` | `netwk` 005B54C0 | 173 | [online_results_and_rankings_small.c](../../src/online/lobby/accounts_and_records/online_results_and_rankings_small.c) | Called by roomlist\_screen\_tick. Calls ui\_sound\_play\_b, ui\_sound\_is\_idle, release\_audio\_channel\_zero\_adapter |
| `func_005AC750` | `netwk` 005A7490 | 179 | [online_results_and_rankings_short.c](../../src/online/lobby/accounts_and_records/online_results_and_rankings_short.c) | Called by join\_room\_router. Calls cnLbc\_CheckInFloorOrder, create\_predefined\_modal\_text\_callback, timeout\_counter\_reset |
| `func_005ADF40` | `netwk` 005ADF40 | 191 | [online_results_and_rankings_small.c](../../src/online/lobby/accounts_and_records/online_results_and_rankings_small.c) | Called by lobby\_page\_dispatcher. Calls strcmp, timeout\_counter\_reset, memcpy |
| `animate_pulsing_arrows_beside_active_room_configuration_value` | `netwk` 005AB8C0 | 198 | [online_results_and_rankings_small.c](../../src/online/lobby/accounts_and_records/online_results_and_rankings_small.c) | Its name says: animate pulsing arrows beside active room configuration value |
| `func_005ADDF0` | `netwk` 005A8C40 | 207 | [online_results_and_rankings_small.c](../../src/online/lobby/accounts_and_records/online_results_and_rankings_small.c) | Called by dispatch\_room\_join\_frontend\_seven\_phases. Calls guard\_selected\_room\_status, cnLbc\_CheckInFloorOrder, create\_overlay\_layout\_lists |
| `func_005AFB20` | `netwk` 005AFB20 | 273 | [online_results_and_rankings_small.c](../../src/online/lobby/accounts_and_records/online_results_and_rankings_small.c) | Calls ui\_draw\_set\_size, ui\_draw\_set\_color, cnLbc\_CheckInFloorOrder |
| `func_005A3680` | `netwk` 005A3680 | 276 | [online_results_and_rankings_small.c](../../src/online/lobby/accounts_and_records/online_results_and_rankings_small.c) | Called by PlazaMenu\_DrawPlayerCounts, service\_room\_ready\_menu, func\_005AFB20. Calls ui\_draw\_set\_size, ui\_draw\_set\_color, strlen |
| `draw_room_browser_rows_status_details_and_selection_highlight` | `netwk` 005A9DF0 | 298 | [online_results_and_rankings_small.c](../../src/online/lobby/accounts_and_records/online_results_and_rankings_small.c) | Its name says: draw room browser rows status details and selection highlight |
| `func_005AD3A0` | `netwk` 005AD3A0 | 302 | [online_results_and_rankings_small.c](../../src/online/lobby/accounts_and_records/online_results_and_rankings_small.c) | Called by func\_005B2040. Calls cursor\_nav\_byte, input\_pressed, request\_bank12\_sound\_by\_event |
| `func_005ABC60` | `netwk` 005ABC60 | 466 | [online_results_and_rankings_small.c](../../src/online/lobby/accounts_and_records/online_results_and_rankings_small.c) | Calls release\_overlay\_callback\_record, resolve\_profile\_record\_name, ui\_draw\_set\_size |
| `func_005B31B0` | `netwk` 005AE350 | 483 | [online_results_and_rankings_short_f2.c](../../src/online/lobby/accounts_and_records/online_results_and_rankings_short_f2.c) | Called by room\_subpage\_dispatcher. Calls memcpy, strcmp, softkbd\_try\_open |
| `func_005B05D0` | `netwk` 005B05D0 | 1,037 | [online_results_and_rankings_small.c](../../src/online/lobby/accounts_and_records/online_results_and_rankings_small.c) | Called by func\_005B2040, func\_005B31B0. Calls sprintf, emit\_display\_list\_line, memset |

## Online: lobby, chat

Chat.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_00594900` | `netwk` 00594900 | 205 | [pl78.c](../../src/online/lobby/chat/pl78.c) | Called by func\_005C9870. Calls flPS2\_Mem\_move16\_16A, convert\_color\_to\_half\_intensity, flPS2psAddQueue |

## Online: lobby, friends and mail

Friend lists and messages.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `MailScreen_NextAccount` | `netwk` 005B5130 | 103 | [draft](../../src/online/lobby/friends_and_mail/mail_next.c#L23) | Moves the mail screen on to the next stored account, by why the screen opened: tries the next account, opens the account menu when there is a choice, or ends the screen when none is left |
| `func_005CC360` | `netwk` 005CC360 | 285 | [message_dialogs_f2.c](../../src/online/lobby/friends_and_mail/message_dialogs_f2.c) | Called by FriendPage\_Run. Calls spawn\_message\_widget\_with\_data, memset, strncpy |
| `f2_func_005B1E90` | `netwk` 005B1E90 | 377 | [member_list.c](../../src/online/lobby/friends_and_mail/member_list.c) | Called by MemberPage\_Run. Calls cursor\_nav\_byte, request\_bank12\_sound\_by\_event, input\_pressed |

## Online: lobby, keyboard

The on-screen and USB keyboards.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `palette_ng_sub` | `netwk` 00555080 | 112 | [draft](../../src/online/lobby/keyboard/f_sk_2.c#L56) | about 80 words off: the original keeps the switch value (andi v1) apart from the default value (andi t2) |
| `roma_ck_sub` | `netwk` 005A1ED0 | 191 | [draft](../../src/online/lobby/keyboard/f_hk_2.c#L522) | Takes the romaji typed just before the cursor and, when it spells a syllable in roma\_tbl, replaces it in the letters typed with that syllable's kana in the form asked for (KBD\_KANA\_\*) |
| `SoftKeyboard_move` | `netwk` 00552F10 | 278 | [draft](../../src/online/lobby/keyboard/f_sk.c#L756) | Runs the keyboard for one frame: the USB keyboard, then the pad (held: the buttons held; pressed: those newly pressed) |
| `func_005A5610` | `netwk` 005A04B0 | 379 | [f_hk_2.c](../../src/online/lobby/keyboard/f_hk_2.c) | Called by sk\_cmd\_input. Calls cmd\_kakutei\_all, hk\_shift\_key\_ck, sk\_zenkaku\_ck |
| `func_005A2680` | `netwk` 005A2680 | 392 | [f_hk_2.c](../../src/online/lobby/keyboard/f_hk_2.c) | Called by func\_00554E60. Calls set\_font\_glyph\_sizes, strlen, sk\_letlenU |
| `func_00554E60` | `netwk` 005546F0 | 420 | [f_sk_d.c](../../src/online/lobby/keyboard/f_sk_d.c) | Called by draw\_overlay\_pool\_and\_avatars, Browser\_RunKeyboard, run\_settings\_screens. Calls emit\_scaled\_browser\_solid\_rectangle\_packet\_with\_caller\_depth, SetFilterMode, hk\_cursor\_check |

## Online: lobby, menus

The lobby's menus and options.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `lookup_grouped_obfuscated_item_label_or_scenario_item_literal` | `netwk` 005947C0 | 77 | [draft](../../src/online/lobby/menus/item_label.c#L29) | The label of item id: a fixed text from 10000 up, else the name found in the label file; 0 when the file is not loaded or has no such item |
| `load_resource_set` | `netwk` 00594410 | 96 | [draft](../../src/online/lobby/menus/title_wait_f2.c#L80) | Loads D\_005F6C50 into the work memory, unpacks its nine pictures into the resource cache (ids 0x4000 up) and gives the first seven handles to a and the last two to b |
| `TopInfo_StepNotice` | `netwk` 0054AC20 | 113 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | As in the other game: Steps the top information notice: asks the server for it, shows its message when this player's level says so, and waits for the confirm (circle) button |
| `emit_scaled_browser_solid_rectangle_packet_with_caller_depth` | `netwk` 00593B20 | 126 | [countdown_and_sprites.c](../../src/online/lobby/menus/countdown_and_sprites.c) | Its name says: emit scaled browser solid rectangle packet with caller depth |
| `load_png_texture` | `netwk` 005BD980 | 134 | [front_end_setup_f2.c](../../src/online/lobby/menus/front_end_setup_f2.c) | Its name says: load png texture |
| `func_005BDBA0` | `netwk` 005BDBA0 | 134 | [front_end_setup_f2.c](../../src/online/lobby/menus/front_end_setup_f2.c) | Called by load\_png\_texture. Calls Pal\_FindFree, flPS2GetPaletteInfoFromContext, flPS2GetSystemMemoryHandle |
| `run_auxiliary_resource_transition_and_restore_render_callback` | `netwk` 0054A4B0 | 137 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Its name says: run auxiliary resource transition and restore render callback |
| `func_0054AFE0` | `netwk` 0054A270 | 142 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Called by lobby\_menu\_state\_dispatch. Calls test\_notice\_priority, timeout\_counter\_reset, ui\_sound\_play\_b |
| `func_0054D040` | `netwk` 0054D040 | 163 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Calls cnLBS\_Get\_RoomLeaveUser, LobbyReq\_ChatData, memcpy |
| `func_0054D5A0` | `netwk` 0054D5A0 | 166 | [screen_widgets_f2.c](../../src/online/lobby/menus/screen_widgets_f2.c) | Calls cnLBS\_Get\_LoginWarningMessage, cnetGet\_Login\_DecideUserID, cnetGet\_Login\_DecideUserHandle |
| `func_005969D0` | `netwk` 005935D0 | 177 | [draft](../../src/online/lobby/menus/menu_page_lines.c#L29) | Draws a page's lines |
| `parse_rich_text_chunk_into_bounded_twelve_byte_segments` | `netwk` 0054E8D0 | 186 | [draft](../../src/online/lobby/menus/online_front_end_small.c#L6137) | Splits the text at the cursor into at most 30 segments of start pointer and byte length; returns the next free segment |
| `Prim_Tri` | `netwk` 00593D20 | 194 | [countdown_and_sprites.c](../../src/online/lobby/menus/countdown_and_sprites.c) | Its name says: Prim Tri |
| `func_005B01C0` | `netwk` 005B01C0 | 199 | [menu_screens_f2.c](../../src/online/lobby/menus/menu_screens_f2.c) | Calls ui\_draw\_set\_size, ui\_draw\_set\_color, sprintf |
| `f2_func_00553370` | `netwk` 00553370 | 200 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Called by SoftKeyboard\_move. Calls sk\_get\_key\_code, cmd\_prev\_bun, cmd\_next\_bun |
| `f2_func_0054DE90` | `netwk` 0054DE90 | 206 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Called by bootstrap\_callback\_registry\_and\_local\_identity\_request. Calls memset, memcpy, get\_session\_status\_code |
| `coordinate_profile_dictionary_and_avatar_scene_entry` | `netwk` 0054ADF0 | 209 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Its name says: coordinate profile dictionary and avatar scene entry |
| `enumerate_select_and_submit_configuration_identity_records_candidate` | `netwk` 0054A6E0 | 222 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Its name says: enumerate select and submit configuration identity records |
| `func_00566820` | `netwk` 00566980 | 230 | [draft](../../src/online/lobby/menus/quit_input.c#L34) | Takes the confirm, cancel and direction input of the quit menu; a held direction repeats every 8th frame |
| `bootstrap_callback_registry_and_local_identity_request` | `netwk` 00549C70 | 249 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Its name says: bootstrap callback registry and local identity request |
| `func_0054F740` | `netwk` 0054F740 | 254 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Calls release\_overlay\_callback\_record, func\_00191B60 |
| `func_0054C3B0` | `netwk` 0054C3B0 | 340 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Calls ui\_draw\_set\_size, ui\_draw\_set\_color, copy\_multibyte\_font\_pairs |
| `func_00595B30` | `netwk` 005925D0 | 403 | [countdown_and_sprites.c](../../src/online/lobby/menus/countdown_and_sprites.c) | Called by func\_005D5960. Calls Net\_McWorkInit, dialog\_open\_set, init\_card\_work |
| `func_00595450` | `netwk` 00591EF0 | 438 | [countdown_and_sprites.c](../../src/online/lobby/menus/countdown_and_sprites.c) | Called by presence\_list\_net\_tick, Mailbox\_StepAddSenderToFriends, f2\_func\_005B1E90. Calls Net\_McWorkInit, memset, memcpy |
| `func_005CDE80` | `netwk` 005CDE80 | 559 | [screen_widgets_f2.c](../../src/online/lobby/menus/screen_widgets_f2.c) | Calls ui\_draw\_set\_size, ui\_draw\_set\_color, sprintf |
| `func_005B8390` | `netwk` 005B8390 | 575 | [screen_widgets_f2.c](../../src/online/lobby/menus/screen_widgets_f2.c) | Calls Widget\_DrawTitle, ui\_draw\_set\_color, ui\_draw\_set\_size |
| `func_005511B0` | `netwk` 005505B0 | 991 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Calls widget\_channel\_matches, MsgPage\_DrawCentred, ui\_draw\_set\_color |

## Online: lobby, network settings

Setting up the network connection.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_00591AE0` | `netwk` 00591540 | 72 | [network_screens.c](../../src/online/lobby/network_settings/network_screens.c) | Called by func\_0058E630. Calls emit\_textured\_sprite\_from\_desc |
| `offer_stored_settings` | `netwk` 005C0750 | 134 | [draft](../../src/online/lobby/network_settings/settings_list.c#L99) | Looks on the memory card for the settings used last time and, when found, applies them without asking and waits for confirm; returns 1 then |
| `draw_sprites` | `netwk` 005C4D40 | 156 | [draft](../../src/online/lobby/network_settings/settings_drawing.c#L1207) | Draws count sprites moved by x and y in one colour, mirroring each one's picture as its flip asks |
| `func_0058D6A0` | `netwk` 0058D6A0 | 190 | [network_screens.c](../../src/online/lobby/network_settings/network_screens.c) | Called by draw\_net\_screens. Calls memset, sprintf, copy\_multibyte\_font\_pairs |
| `func_0058A860` | `netwk` 0058AE90 | 214 | [network_screens.c](../../src/online/lobby/network_settings/network_screens.c) | Called by func\_005C99F0. Calls close\_net\_screens\_when\_ready, Net\_fade\_kill, Net\_setBGcolor |
| `func_00596360` | `netwk` 00592EE0 | 258 | [network_text.c](../../src/online/lobby/network_settings/network_text.c) | Called by draw\_help\_page, draw\_short\_help\_page. Calls strchr, memset, ncm\_char\_length |
| `draw_net_screens` | `netwk` 0058E0C0 | 322 | [network_screens.c](../../src/online/lobby/network_settings/network_screens.c) | Its name says: draw net screens |
| `func_0058B1F0` | `netwk` 0058B1F0 | 326 | [network_screens.c](../../src/online/lobby/network_settings/network_screens.c) | Called by func\_005C99F0. Calls Ncm\_spr\_TITLE\_set, Ncm\_mssage\_disp\_req, close\_net\_screens\_when\_ready |
| `func_0058BA80` | `netwk` 0058BA80 | 370 | [network_screens_f2.c](../../src/online/lobby/network_settings/network_screens_f2.c) | Called by func\_005C99F0. Calls net\_screens\_start\_stop, Net\_setBGcolor, Net\_fade\_kill |
| `dnas_connect_state_machine` | `netwk` 00591670 | 441 | [network_save_dialog.c](../../src/online/lobby/network_settings/network_save_dialog.c) | Its name says: dnas connect state machine |
| `func_0058C250` | `netwk` 0058C250 | 1,095 | [network_screens.c](../../src/online/lobby/network_settings/network_screens.c) | Called by run\_auxiliary\_resource\_transition\_and\_restore\_render\_callback. Calls reset\_net\_screens, Net\_work\_init\_all, Net\_setBGcolor |
| `yn_netcnf_menu_move` | `netwk` 005C0970 | 1,307 | [draft](../../src/online/lobby/network_settings/settings_menu_steps.c#L305) | One frame of the settings list screen |
| `func_0058E630` | `netwk` 0058E630 | 3,012 | [network_screens.c](../../src/online/lobby/network_settings/network_screens.c) | Called by draw\_net\_screens. Calls use\_net\_picture, memset, memcpy |

## Online: lobby, rooms and floors

Choosing an area and a room, and waiting in it.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_005A8B70` | `netwk` 005A8B70 | 38 | [character_choice_f2.c](../../src/online/lobby/rooms_and_floors/character_choice_f2.c) | Called by func\_005AD980. Calls input\_pressed, wrap\_index\_mod, CharChoice\_IsTaken |
| `RoomSlots_Build` | `netwk` 005D3B70 | 62 | [draft](../../src/online/lobby/rooms_and_floors/room_slots_f2.c#L119) | Opens the room screen's three slot widgets and then its two count widgets, once per visit |
| `RoomSearch_UpdateRanges` | `netwk` 005A7F50 | 68 | [draft](../../src/online/lobby/rooms_and_floors/arealist.c#L15) | Sets each list's range from its length, then lets the chosen place of each list narrow the range and place of the lists it links to |
| `RoomSearch_StepChoice` | `netwk` 005A8060 | 68 | [draft](../../src/online/lobby/rooms_and_floors/arealist.c#L65) | Moves the cursor of list n one place left or right, keeping it between its range's ends |
| `periph_async_poll_sm` | `netwk` 005C81F0 | 139 | [game_start.c](../../src/online/lobby/rooms_and_floors/game_start.c) | Its name says: periph async poll sm |
| `func_005A5EC0` | `netwk` 005A5EC0 | 169 | [plaza_and_lobby_lists_f2.c](../../src/online/lobby/rooms_and_floors/plaza_and_lobby_lists_f2.c) | Called by PlazaMenu\_Run. Calls softkbd\_try\_open, input\_pressed, request\_bank12\_sound\_by\_event |
| `func_005D0330` | `netwk` 005C7C20 | 226 | [draft](../../src/online/lobby/rooms_and_floors/game_start.c#L643) | Draws the selected player's name, id, ranks and counts at the slot's positions |
| `func_005D2140` | `netwk` 005D2140 | 264 | [room_entry_f2.c](../../src/online/lobby/rooms_and_floors/room_entry_f2.c) | Called by RoomEntry\_Run. Calls timeout\_counter\_reset, cnLbc\_CheckInFloorOrder, cnLBS\_RoomCreate |

## Online: lobby, talking to the server

The messages to and from the lobby server.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_00557500` | `netwk` 00556E90 | 128 | [the other game's C](../../src/online/lobby/talking_to_the_server/lobby_record.c#L62) | Copies the player's record, as cnLBS\_Read\_PersonalRecord asked for it, into table: the number of entries, each entry's two parts (kind, values and state), then the players listed under each entry's ... |
| `service_six_phase_legacy_blob_chunk_controller` | `netwk` 005C8C70 | 138 | [net_downloads.c](../../src/online/lobby/talking_to_the_server/net_downloads.c) | Its name says: service six phase legacy blob chunk controller |
| `func_005BF8E0` | `netwk` 005B7FE0 | 187 | [the other game's C](../../src/online/lobby/talking_to_the_server/front_end_menu_screen.c#L95) | The menu screen's second step: moves the cursor; confirming takes the entry and goes on, cancelling returns -2 |
| `func_005C99F0` | `netwk` 005C99F0 | 380 | [cnf_work_f2.c](../../src/online/lobby/talking_to_the_server/cnf_work_f2.c) | Called by func\_005C97B0. Calls run\_join\_yes\_no, set\_active\_font\_control\_word\_a0, run\_network\_start\_steps |
| `func_005CADF0` | `netwk` 005CADF0 | 649 | [cnf_work_f2.c](../../src/online/lobby/talking_to_the_server/cnf_work_f2.c) | Called by func\_005CAD30. Calls McActSave0Set, McActResult, McActCheckSet |

## Online: lobby, web pages

The small web browser that shows the lobby's pages.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Disp_Send_PullDown` | `netwk` 00585370 | 65 | [adding_page_items.c](../../src/online/lobby/web_pages/drawing/adding_page_items.c) | As in the other game: Skips the white space at the start of an option's text and cuts it off at the end, remembers the longest text (bsw + 0x18) and, when nothing is blocked, adds the option with its ... |
| `func_0056B5B0` | `netwk` 0056C660 | 79 | [pointer_and_keys_f2.c](../../src/online/lobby/web_pages/input_and_focus/pointer_and_keys_f2.c) | Called by func\_0056A2F0 |
| `Browser_ColorSlot` | `netwk` 005633F0 | 80 | [draft](../../src/online/lobby/web_pages/drawing/text_colours.c#L26) | The browser's text colour as a palette slot: finds the one already made for color (0 means 1) and flag, else makes one in a free slot (2 to 15); 1 if none is free |
| `List_MoveCursor` | `netwk` 0056DC40 | 81 | [opening_and_running.c](../../src/online/lobby/web_pages/dialogs/opening_and_running.c) | As in the other game: Moves the cursor at D\_0023C094[2] up or down from the pad or the keyboard, keeps it in 1..arg0 and calls play\_cursor\_sound when it changed |
| `parse_list_entry_fields` | `netwk` 0057E2F0 | 92 | [parser.c](../../src/online/lobby/web_pages/reading_html/parser.c) | As in the other game: Reads a list entry's name and text from a comma-separated record, and sets the entry's state from the digit after them |
| `Page_DrawTextLine` | `netwk` 00575450 | 108 | [draft](../../src/online/lobby/web_pages/drawing/one_line_of_text.c#L21) | Draws one line of text at (x, y) in half the brightness of the 0xRRGGBB color, turning every '%' into a space so that it cannot act as a print format |
| `tagAct_340` | `netwk` 00582EA0 | 109 | [table_tags_f2.c](../../src/online/lobby/web_pages/html_tags/table_tags_f2.c) | Its name says: tagAct 340 |
| `DlgMenu_Draw` | `netwk` 00573950 | 116 | [draft](../../src/online/lobby/web_pages/drawing/page_objects_and_small_menu.c#L67) | The menu window's draw task: its frame, its three lines and a box around the chosen one |
| `MoveAndTransSet` | `netwk` 00563140 | 128 | [draft](../../src/online/lobby/web_pages/drawing/queueing_the_passes.c#L15) | Its name says: MoveAndTransSet |
| `func_00568010` | `netwk` 00568010 | 133 | [pointer_and_keys_f2.c](../../src/online/lobby/web_pages/input_and_focus/pointer_and_keys_f2.c) | Called by func\_00568230. Calls play\_cursor\_sound |
| `func_005678E0` | `netwk` 005678E0 | 136 | [dialog_steps.c](../../src/online/lobby/web_pages/dialogs/dialog_steps.c) | Calls strcmp, List\_MoveCursor, play\_confirm\_sound |
| `func_00567DD0` | `netwk` 00567DD0 | 141 | [pointer_and_keys_f2.c](../../src/online/lobby/web_pages/input_and_focus/pointer_and_keys_f2.c) | Called by func\_00568230. Calls play\_cursor\_sound |
| `func_00562340` | `netwk` 00562270 | 142 | [draft](../../src/online/lobby/web_pages/browser_steps/waiting_for_the_page.c#L28) | A frame of waiting for the page: acts on what CheckHTMLSource says about what has arrived |
| `Browser_ReadPad` | `netwk` 00576140 | 149 | [resizing_a_memory_block.c](../../src/online/lobby/web_pages/loading_and_cache/resizing_a_memory_block.c) | Its name says: Browser ReadPad |
| `func_0056C450` | `netwk` 0056D500 | 156 | [pointer_and_keys_f2.c](../../src/online/lobby/web_pages/input_and_focus/pointer_and_keys_f2.c) | Called by func\_00562880, func\_0056D090. Calls strncmp, strcmp, SetNextURL |
| `Page_PointAt` | `netwk` 00569E30 | 160 | [draft](../../src/online/lobby/web_pages/input_and_focus/item_under_the_pointer.c#L34) | Puts the focus on the page item under the pointer; over a scroll bar or over no item the focus stays as it was |
| `Page_DrawFocus` | `netwk` 0057BD70 | 167 | [draft](../../src/online/lobby/web_pages/input_and_focus/drawing_the_focus.c#L55) | Marks the focused item: a button gets its skin piece, anything else a blinking frame cut off at the foot |
| `decode_png_rows_to_padded_rgb_alpha_or_eight_bit_indices` | `netwk` 005BD670 | 175 | [png_and_bmp.c](../../src/online/lobby/web_pages/pictures/png_and_bmp.c) | Its name says: decode png rows to padded rgb alpha or eight bit indices |
| `DlgBox_Draw` | `netwk` 00574EF0 | 179 | [the other game's C](../../src/online/lobby/web_pages/drawing/windows_and_scroll_bars.c#L112) | Draws the dialog box by the layout its state gives |
| `func_0056CCC0` | `netwk` 0056DD90 | 182 | [the other game's C](../../src/online/lobby/web_pages/dialogs/signin_error.c#L41) | Puts up the error page for the sign-in error code: 1 when it did, 0 on the data page modes 1 and 2, -1 when there is no code (under 8 characters) or the page's mode is not 4 or 5 |
| `func_00575600` | `netwk` 00575600 | 182 | [rectangles_and_sprites.c](../../src/online/lobby/web_pages/drawing/rectangles_and_sprites.c) | Called by Prim\_DrawSprite. Calls flPS2\_Mem\_move16\_16A, convert\_color\_to\_half\_intensity, flPS2psAddQueue |
| `func_0057C8D0` | `netwk` 0057C8D0 | 185 | [shapes.c](../../src/online/lobby/web_pages/drawing/shapes.c) | Called by DlgBox\_Draw. Calls drawDialogMenu, PageTex\_Get, Prim\_DrawSprite |
| `png_decode_idat` | `netwk` 005BCB80 | 192 | [png_and_bmp.c](../../src/online/lobby/web_pages/pictures/png_and_bmp.c) | Its name says: png decode idat |
| `CheckHTMLSource` | `netwk` 00565200 | 195 | [text_colours.c](../../src/online/lobby/web_pages/drawing/text_colours.c) | Its name says: CheckHTMLSource |
| `CheckAllImages` | `netwk` 00565640 | 220 | [asking_for_page_images.c](../../src/online/lobby/web_pages/pictures/asking_for_page_images.c) | Its name says: CheckAllImages |
| `DlgVScroll_Draw` | `netwk` 00572CC0 | 231 | [draft](../../src/online/lobby/web_pages/drawing/windows_and_scroll_bars.c#L168) | The vertical scroll bar: its two arrows, its track and, when the page can scroll, its thumb |
| `func_00560F90` | `netwk` 00560E40 | 239 | [the other game's C](../../src/online/lobby/web_pages/browser_steps/starting.c#L43) | Clears the browser's work and loads its first pictures |
| `Layout_SpreadColumns` | `netwk` 005887C0 | 242 | [draft](../../src/online/lobby/web_pages/page_layout/cell_widths.c#L326) | MH2's Layout\_SpreadColumns: gives a table's spare width to its columns by their widest and narrowest content |
| `Page_ScrollToItem` | `netwk` 00567370 | 244 | [draft](../../src/online/lobby/web_pages/input_and_focus/moving_the_focus.c#L28) | Moves the focus to a page item, scrolling the page until the item shows, and returns 1 |
| `func_00562880` | `netwk` 005627D0 | 245 | [draft](../../src/online/lobby/web_pages/browser_steps/page_has_arrived.c#L39) | Takes the fetch result, then lays the new page out and scrolls to the anchor its address named |
| `func_00568600` | `netwk` 005690D0 | 254 | [back_forward_and_reload.c](../../src/online/lobby/web_pages/input_and_focus/back_forward_and_reload.c) | Called by func\_00566160. Calls ScrollXY |
| `func_0057C4C0` | `netwk` 0057C4C0 | 258 | [shapes.c](../../src/online/lobby/web_pages/drawing/shapes.c) | Called by DlgBox\_Draw. Calls drawDialogMenu, PageTex\_Get, Prim\_DrawSprite |
| `func_0057CBC0` | `netwk` 0057CBC0 | 273 | [shapes.c](../../src/online/lobby/web_pages/drawing/shapes.c) | Called by DlgBox\_Draw. Calls drawDialogMenu, PageTex\_Get, Prim\_DrawSprite |
| `func_0057C010` | `netwk` 0057C010 | 299 | [shapes.c](../../src/online/lobby/web_pages/drawing/shapes.c) | Called by DlgBox\_Draw. Calls drawDialogMenu, Draw\_RectClipped, BsStrtblGet |
| `Html_Csv` | `netwk` 0057E460 | 331 | [parser.c](../../src/online/lobby/web_pages/reading_html/parser.c) | Its name says: Html Csv |
| `Page_TileImage` | `netwk` 0057D620 | 337 | [shapes.c](../../src/online/lobby/web_pages/drawing/shapes.c) | Its name says: Page TileImage |
| `DlgInput_Draw` | `netwk` 00573DD0 | 352 | [bars_menu_and_pointer.c](../../src/online/lobby/web_pages/drawing/bars_menu_and_pointer.c) | Its name says: DlgInput Draw |
| `func_0056ED60` | `netwk` 0056FE00 | 379 | [request_queue.c](../../src/online/lobby/web_pages/loading_and_cache/request_queue.c) | Called by Page\_WaitPostThenLeave, CheckHTMLSource, CheckAllImages. Calls strncmp, bs\_route\_commit, ImgCache\_MakeTexture |
| `func_00566C00` | `netwk` 00566D60 | 382 | [dialog_steps.c](../../src/online/lobby/web_pages/dialogs/dialog_steps.c) | Calls play\_confirm\_sound, Dialog\_ResetBoxState, To\_ReqCancelWait |
| `func_0057D010` | `netwk` 0057D010 | 388 | [shapes.c](../../src/online/lobby/web_pages/drawing/shapes.c) | Called by DlgBox\_Draw. Calls strcmp, drawDialogMenu, PageTex\_Get |
| `func_00568A00` | `netwk` 005694D0 | 406 | [back_forward_and_reload.c](../../src/online/lobby/web_pages/input_and_focus/back_forward_and_reload.c) | Called by func\_00566160 |
| `func_005783D0` | `netwk` 00579690 | 413 | [the other game's C](../../src/online/lobby/web_pages/drawing/border_and_fade.c#L24) | Draws the frame around the page: plain borders, or the title bar and its buttons, then any fade |
| `parse_png_chunks_and_construct_padded_image_descriptor` | `netwk` 005BCFE0 | 419 | [png_and_bmp.c](../../src/online/lobby/web_pages/pictures/png_and_bmp.c) | Its name says: parse png chunks and construct padded image descriptor |
| `func_00566160` | `netwk` 00566160 | 497 | [scrolling_and_pointer.c](../../src/online/lobby/web_pages/input_and_focus/scrolling_and_pointer.c) | Calls Page\_Clamp, play\_confirm\_sound, BsRouteReloadCheck |
| `DlgPointer_Draw` | `netwk` 00574480 | 500 | [bars_menu_and_pointer.c](../../src/online/lobby/web_pages/drawing/bars_menu_and_pointer.c) | Its name says: DlgPointer Draw |
| `func_0056BBF0` | `netwk` 0056BBF0 | 668 | [pointer_and_keys_f2.c](../../src/online/lobby/web_pages/input_and_focus/pointer_and_keys_f2.c) | Called by func\_0056A2F0. Calls strlen, memcmp, strstr |
| `Page_DrawObj` | `netwk` 0057A550 | 689 | [shapes.c](../../src/online/lobby/web_pages/drawing/shapes.c) | Its name says: Page DrawObj |
| `func_0056A2F0` | `netwk` 0056A2F0 | 790 | [pointer_and_keys_f2.c](../../src/online/lobby/web_pages/input_and_focus/pointer_and_keys_f2.c) | Called by func\_00566160. Calls play\_confirm\_sound, Browser\_OpenKeyboard, SetNextURL |
| `func_0056AF50` | `netwk` 0056AF50 | 806 | [pointer_and_keys_f2.c](../../src/online/lobby/web_pages/input_and_focus/pointer_and_keys_f2.c) | Called by func\_0056A2F0. Calls play\_confirm\_sound, func\_0056CA50 |
| `func_00568230` | `netwk` 00568230 | 841 | [pointer_and_keys_f2.c](../../src/online/lobby/web_pages/input_and_focus/pointer_and_keys_f2.c) | Called by func\_00566160. Calls sinf, cosf, PageObj\_Activate |
| `Page_DrawDropList` | `netwk` 0057B020 | 850 | [shapes.c](../../src/online/lobby/web_pages/drawing/shapes.c) | Its name says: Page DrawDropList |
| `func_0056C7A0` | `netwk` 0056C7A0 | 855 | [pointer_and_keys_f2.c](../../src/online/lobby/web_pages/input_and_focus/pointer_and_keys_f2.c) | Called by func\_0056A2F0. Calls SetNextURL, memset, strlen |
| `draw_browser_atlas_skin_piece_or_composite_by_selector` | `netwk` 00577E00 | 901 | [shapes.c](../../src/online/lobby/web_pages/drawing/shapes.c) | Its name says: draw browser atlas skin piece or composite by selector |
| `AppendWork` | `netwk` 00563530 | 1,842 | [text_colours.c](../../src/online/lobby/web_pages/drawing/text_colours.c) | Its name says: AppendWork |

## Offline mode

Playing offline: the game's messages without a network. The partners' AI is in game/partner_ai.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_007D2040` | `single` 007D2040 | 2 | a new file | Nothing known yet |
| `func_00821950` | `single` 007D3980 | 109 | [draft](../../src/offline_mode/single.c#L1052) | Called by dispatch\_single\_gameplay\_message. Calls wrap\_and\_append\_single\_outgoing\_message |

## Libraries: disc check installer

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_006AF040` | `insdnas` 006AF040 | 2 | a new file | Nothing known yet |
| `func_006AF5A8` | `insdnas` 006AF5A8 | 223 | [draft](../../libraries/open_source/newlib/copy_in_insdnas/pagealloc_f2.c#L191) | Hands out a block of the smallest power of two that holds size bytes, 16 at least |

## Libraries: disc check library

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_006AF040` | `netdnas` 006AF040 | 2 | a new file | Nothing known yet |

## Libraries: engine

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `f2_func_00100000` | `main` 00100000 | 2 | a new file | Nothing known yet |
| `func_00116DBC` | `main` 00116D3C | 2 | [_sceSifCmdIntrHdlr.c](../../libraries/sony/libkernl/_sceSifCmdIntrHdlr.c) | Nothing known yet |
| `D_00100158` | `main` 00100158 | 8 | a new file | Its name says: D 00100158 |
| `D_0011D37C` | `main` 0011D2FC | 9 | [tlbfunc_8.c](../../libraries/sony/libkernl/tlbfunc_8.c) | Its name says: D 0011D37C |
| `D_0010012C` | `main` 0010012C | 11 | a new file | Its name says: D 0010012C |
| `thread_exit_syscall_with_embedded_cdvd_callback_registration_entry_candidate` | `main` 00100220 | 12 | [cdvd000.c](../../libraries/sony/libcdvd/cdvd000.c) | Its name says: thread exit syscall with embedded cdvd callback registration entry |
| `_copyRefImage` | `main` 00143BE8 | 16 | [mpc_2.c](../../libraries/sony/libmpeg/mpc_2.c) | Its name says:  copyRefImage |
| `mwsffrm_SaveFrmDetail` | `main` 0015DB20 | 17 | [mwsffrm_scan2.c](../../libraries/cri/sofdec/mwsffrm_scan2.c) | Its name says: mwsffrm SaveFrmDetail |
| `mwsffrm_CalcFrmCnt` | `main` 0015D980 | 19 | [mwsffrm_scan.c](../../libraries/cri/sofdec/mwsffrm_scan.c) | Its name says: mwsffrm CalcFrmCnt |
| `sfxzmv_GetZfrmInf` | `main` 0017D730 | 32 | [sfxz_scan2.c](../../libraries/cri/sofdec/sfxz_scan2.c) | Its name says: sfxzmv GetZfrmInf |
| `sceMc2CreateSocket` | `main` 00180AC8 | 36 | [the other game's C](../../libraries/sony/libmc2/func_002B4F10.c#L13) | Its name says: sceMc2CreateSocket |
| `memcmp` | `main` 00107A20 | 37 | [libc_125660.c](../../libraries/open_source/newlib/libc_125660.c) | Its name says: memcmp |
| `sfxcnv_CnvAlpFul2Ycc420plnToArgb8888` | `main` 0017AB20 | 38 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L63) | Converts the two alpha planes of a mode 241 frame with CFT's ARGB420 converter |
| `D_00100178` | `main` 00100178 | 40 | a new file | Its name says: D 00100178 |
| `sceSifWriteBackDCache` | `main` 00116C90 | 43 | [_sceSifCmdIntrHdlr.c](../../libraries/sony/libkernl/_sceSifCmdIntrHdlr.c) | Its name says: sceSifWriteBackDCache |
| `memcpy` | `main` 00107AB8 | 44 | [libc_125660.c](../../libraries/open_source/newlib/libc_125660.c) | Its name says: memcpy |
| `memset` | `main` 00107C70 | 48 | [newlib_2.c](../../libraries/open_source/newlib/newlib_2.c) | Its name says: memset |
| `sfxcnv_CnvAlphFulYcc420mbToArgb8888mb` | `main` 0017B620 | 48 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L197) | The macroblock frame with alpha in its lower half, to macroblock ARGB8888 |
| `sfxcnv_CnvOpeqYcc420plnToY84C44` | `main` 0017BCF0 | 51 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L271) | Converts planar YCC to Y84C44: a luma buffer and a chroma buffer |
| `sfxcnv_CnvYcc420mbToArgb8888` | `main` 0017AF48 | 54 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L119) | Converts a macroblock YCC frame to linear ARGB8888 |
| `sfxcnv_CnvYcc420mbToArgb8888mb` | `main` 0017B548 | 54 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L171) | The same conversion with a macroblock output |
| `sfxcnv_CnvYcc420plnToYuv422` | `main` 0017BA58 | 59 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L237) | Converts a planar YCC frame to YUV422 |
| `sfxcnv_CnvYcc420plnToArgb8888` | `main` 0017A928 | 60 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L30) | Converts a planar YCC frame to ARGB8888 |
| `CFT_Ycc420mbToArgb8888mbUserTable` | `main` 0014F390 | 61 | [cft.c](../../libraries/cri/sofdec/cft.c) | Its name says: CFT Ycc420mbToArgb8888mbUserTable |
| `sfxcnv_CnvYcc420plnToRgb888` | `main` 0017C9D8 | 61 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L302) | Converts a planar YCC frame to RGB888 |
| `sfxcnv_CnvAlphFulYcc420mbToArgb8888` | `main` 0017B020 | 63 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L145) | The macroblock frame with alpha in its lower half, to linear ARGB8888 |
| `Sofdec_latch_first_published_picture_baseline_with_B_reference_policy_candidate` | `main` 0016EEF0 | 66 | [draft](../../libraries/cri/sofdec/sfmpv_scan5.c#L291) | Records the start offset of the video: the time code of the current picture less the stream's start time |
| `sfmpv_SetFrmInf` | `main` 0016FC80 | 68 | [draft](../../libraries/cri/sofdec/sfmpv_scan.c#L351) | Fills the frame information handed to the application from the decoded frame and marks it as handed out |
| `strcpy` | `main` 0010AC68 | 69 | [newlib_3.c](../../libraries/open_source/newlib/newlib_3.c) | Its name says: strcpy |
| `sfxcnv_CnvAlphFulYcc420plnToArgb8888` | `main` 0017ABB8 | 70 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L86) | Converts a frame whose lower half holds alpha: the colour from the upper half, then the alpha over it |
| `CFT_Ycc420mbToArgb8888UserTable` | `main` 0014F4A8 | 71 | [cft.c](../../libraries/cri/sofdec/cft.c) | Its name says: CFT Ycc420mbToArgb8888UserTable |
| `func_00182D68` | `main` 00182D68 | 75 | [draft](../../libraries/sony/libmc2/libmc2_own_f2.c#L754) | Finds a cluster of the card in port whose FAT entry has the top bit clear, from where the last search ended and then once from the start; its number, 0x8101001C in \*err when there is none |
| `strlen` | `main` 0010AE00 | 78 | [strcspn.c](../../libraries/open_source/newlib/strcspn.c) | Its name says: strlen |
| `MPS_DecodeChunk` | `main` 001560C0 | 82 | [draft](../../libraries/cri/mpeg_video/mps_scan.c#L293) | Decodes a chunk of a system stream: its headers in turn, remembering the last system header of its kind |
| `MPV_publish_M2V_metadata_bitrate_VBV_and_GOP_fields_candidate` | `main` 0015B5D0 | 85 | [mpvhdr_scan.c](../../libraries/cri/mpeg_video/mpvhdr_scan.c) | Its name says: MPV publish M2V metadata bitrate VBV and GOP fields |
| `close_file_all` | `main` 0013C250 | 89 | [draft](../../libraries/cri/files/htci.c#L839) | Closes the cached files and empties the list; 0 when there is no list |
| `func_00187460` | `main` 00187460 | 93 | [draft](../../libraries/sony/libmc2/libmc2_own_f2.c#L713) | Lists the first (up to 16) clusters of the card, from the second on, that hold anything but erased words (0xFFFFFFFF) in their first 0x800 bytes' worth of pages: reads each one into D\_0027C840 and ... |
| `htCiLoadFcache` | `main` 0013C4F8 | 98 | [draft](../../libraries/cri/files/htci.c#L884) | Reads the file list flist and fills the file cache in fcbuf (dvCiLoadFcache's shape); the bytes used |
| `func_00100338` | `main` 00100358 | 103 | [cdvd000.c](../../libraries/sony/libcdvd/cdvd000.c) | Calls WaitSema, ExitDeleteThread, scePrintf |
| `derive_M2V_two_software_double_aspect_values_from_code_and_dimensions_candidate` | `main` 00150B90 | 104 | [m2vhdec_scan.c](../../libraries/cri/mpeg_video/m2vhdec_scan.c) | Its name says: derive M2V two software double aspect values from code and dimensions |
| `strncat` | `main` 0010AF38 | 107 | [strcspn.c](../../libraries/open_source/newlib/strcspn.c) | Its name says: strncat |
| `strncmp` | `main` 0010B0E8 | 110 | [strcspn.c](../../libraries/open_source/newlib/strcspn.c) | Its name says: strncmp |
| `sfxzmv_MakeZ16TblFromOrgZ32` | `main` 0017DBC0 | 116 | [sfxz.c](../../libraries/cri/sofdec/sfxz.c) | Its name says: sfxzmv MakeZ16TblFromOrgZ32 |
| `func_0017D988` | `main` 0017D908 | 134 | [sfxz.c](../../libraries/cri/sofdec/sfxz.c) | Nothing known yet |
| `sftst_DebWrite` | `main` 00178260 | 146 | [sfdtst.c](../../libraries/cri/sofdec/sfdtst.c) | Its name says: sftst DebWrite |
| `func_001840A8` | `main` 001840A8 | 157 | [draft](../../libraries/sony/not_identified/func_002B8260_f2.c#L23) | Called by func\_00184320. Calls strcmp, strlen, func\_00182B88 |
| `CFT_MakeArgb8888Alp3Tbl` | `main` 0014F898 | 171 | [cft.c](../../libraries/cri/sofdec/cft.c) | Its name says: CFT MakeArgb8888Alp3Tbl |
| `serialize_PS2RNA_group_control_deltas_into_DTX_command_block_candidate` | `main` 0013DCC0 | 174 | [ps2_rna.c](../../libraries/cri/adx/ps2_rna.c) | Its name says: serialize PS2RNA group control deltas into DTX command block |
| `mpvhdec_DecGscSj` | `main` 00159C70 | 176 | [mpvhdr_scan.c](../../libraries/cri/mpeg_video/mpvhdr_scan.c) | Its name says: mpvhdec DecGscSj |
| `cft_MakeYccTbl` | `main` 0014F5C8 | 179 | [cft.c](../../libraries/cri/sofdec/cft.c) | Its name says: cft MakeYccTbl |
| `Sofdec_reserve_or_reuse_picture_record_and_prepare_reference_request_candidate` | `main` 0016EBD8 | 198 | [sfmpv_scan9.c](../../libraries/cri/sofdec/sfmpv_scan9.c) | Its name says: Sofdec reserve or reuse picture record and prepare reference request |
| `service_CRI_file_stream_read_completion_and_reserve_next_sector_chunk_candidate` | `main` 001304C0 | 222 | [adx_stmc_f2.c](../../libraries/cri/adx/adx_stmc_f2.c) | Its name says: service CRI file stream read completion and reserve next sector chunk |
| `func_001831D8` | `main` 001831D8 | 230 | [func_002B7308_f2.c](../../libraries/sony/not_identified/func_002B7308_f2.c) | Called by func\_00181B18, func\_00183570. Calls strncmp, strcmp, func\_00188530 |
| `func_00184320` | `main` 00184320 | 276 | [libmc2_own_f2.c](../../libraries/sony/libmc2/libmc2_own_f2.c) | Called by func\_00185048, func\_00185138, func\_001856C8. Calls strlen, strcmp, strcpy |
| `func_00184A48` | `main` 00184A48 | 307 | [func_002B8AE8_f2.c](../../libraries/sony/not_identified/func_002B8AE8_f2.c) | Called by func\_00185138. Calls strcmp, func\_00187390, func\_001873B0 |
| `func_00186208` | `main` 00186208 | 327 | [func_002BA110_f2.c](../../libraries/sony/libmc2/func_002BA110_f2.c) | Called by func\_00181B18, func\_00185EB0. Calls strcmp, strcpy, strrchr |
| `func_00185138` | `main` 00185138 | 355 | [libmc2_own_f2.c](../../libraries/sony/libmc2/libmc2_own_f2.c) | Called by func\_00181B18. Calls memset, strrchr, func\_00183FA0 |
| `func_001858D0` | `main` 001858D0 | 375 | [func_002B96D0_f2.c](../../libraries/sony/libmc2/func_002B96D0_f2.c) | Called by func\_00181B18. Calls memcpy, func\_00183FA0, func\_00184048 |
| `mpvhdec_DecPscSj` | `main` 00159F30 | 379 | [mpvhdr_scan.c](../../libraries/cri/mpeg_video/mpvhdr_scan.c) | Its name says: mpvhdec DecPscSj |
| `mpvhdec_DecShcSj` | `main` 00159588 | 441 | [mpvhdr_scan.c](../../libraries/cri/mpeg_video/mpvhdr_scan.c) | Its name says: mpvhdec DecShcSj |
| `func_00183570` | `main` 00183570 | 587 | [func_002B7308_f2.c](../../libraries/sony/not_identified/func_002B7308_f2.c) | Called by func\_00181B18. Calls strncmp, memset, strcat |
| `cftraw_CnvMbRAW8toPlaneARGB` | `main` 0014CC78 | 2,494 | [cft.c](../../libraries/cri/sofdec/cft.c) | Its name says: cftraw CnvMbRAW8toPlaneARGB |
| `cftraw_CnvMbRAW8toARGB` | `main` 0014A510 | 2,521 | [cft.c](../../libraries/cri/sofdec/cft.c) | Its name says: cftraw CnvMbRAW8toARGB |

## Libraries: online lobby

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `sceNetcnfifDataInit` | `netwk` 005C6818 | 29 | [func_001A7420.c](../../libraries/sony/libkernl/copy_in_netwk/func_001A7420.c) | Its name says: sceNetcnfifDataInit |
| `shift_temp` | `netwk` 0059A090 | 68 | [draft](../../libraries/access/ask_kana_kanji/ime_nm.c#L1156) | Moves a record out of the temporary page that is being replaced into the new page's free space |
| `set_synref` | `netwk` 00596E90 | 71 | [draft](../../libraries/access/ask_kana_kanji/synref.c#L21) | Collects the dictionary record's entries into the reference list, without repeats and at most 32, keeping the longest reading length in \*longest |
| `srch_pword` | `netwk` 0059B690 | 74 | [draft](../../libraries/access/ask_kana_kanji/ime_nm.c#L643) | Finds the word of the prefix table that the typed kana start with, searching the entries for the first kana from the last; \*hit gets the longest part that matched |
| `func_005A4990` | `netwk` 0059F6C0 | 109 | [draft](../../libraries/access/ask_kana_kanji/ime_word.c#L32) | Call 0x1E adds and 0x1F deletes the word in a: a[0] the mode, a[1] the reading in Shift-JIS, a[2] the word, a[3] the part of speech, a[-1] the call number |
| `func_0059BD30` | `netwk` 00596A60 | 124 | [draft](../../libraries/access/ask_kana_kanji/synonym.c#L54) | Fills result with the synonyms of the first len bytes of key: 1 when there are some, 0 when there are none, 2 on a read error and -3 with no dictionary |
| `setu_end` | `netwk` 005966F0 | 131 | [draft](../../libraries/access/ask_kana_kanji/imef.c#L489) | MH1's setu\_end: a character code (a0) is tested against lists of codes, with the kind byte flag deciding the answer |
| `inflate_trees_dynamic` | `netwk` 005BBEF0 | 133 | [draft](../../libraries/open_source/zlib/inflate.c#L736) | inflate\_trees\_dynamic: the literal/length and distance trees of a dynamic block |
| `func_0059A980` | `netwk` 005956B0 | 182 | [draft](../../libraries/access/ask_kana_kanji/kana_reset.c#L90) | Clears the engine's state, work buffers and dictionary tables before it is set up |
| `huft_build` | `netwk` 005BB8B0 | 329 | [inflate.c](../../libraries/open_source/zlib/inflate.c) | Its name says: huft build |
| `func_0059FDA0` | `netwk` 0059AAD0 | 332 | [ime_nm.c](../../libraries/access/ask_kana_kanji/ime_nm.c) | Called by henkan. Calls is\_num, is\_alpha, is\_alphanum |

## Libraries: secure web library

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_006AF040` | `nethttp` 006AF040 | 2 | a new file | Nothing known yet |
| `MD5_Transform` | `nethttp` 006D73B8 | 64 | [draft](../../libraries/rsa/sslc/crypto/md5/run6_so_md5_digest.c#L112) | Hashes one 64 byte block given as bytes |
| `sceHTTPParseAuthInfo` | `nethttp` 006B7E88 | 70 | [draft](../../libraries/sony/libhttp/scehttpauth_parse.c#L123) | The first Authentication-Info or Proxy-Authenticate-Info header of resp as a structure, or 0 |
| `hashed_recv` | `nethttp` 006B0BF0 | 102 | [scehttp.c](../../libraries/sony/libhttp/scehttp.c) | Its name says: hashed recv |
| `bn_div_words` | `nethttp` 006C8E90 | 119 | [func_00BA8FA8.c](../../libraries/rsa/sslc/func_00BA8FA8.c) | Its name says: bn div words |
| `open_connection` | `nethttp` 006B4158 | 172 | [http_connect.c](../../libraries/sony/libhttp/http_connect.c) | Its name says: open connection |
| `scefd_ctrl` | `nethttp` 006C9740 | 178 | [func_00BA9810.c](../../libraries/rsa/sslc/func_00BA9810.c) | Its name says: scefd ctrl |
| `BN_bnme_set` | `nethttp` 006C6D60 | 184 | [bn_bnme.c](../../libraries/rsa/rcom/bn_bnme.c) | Its name says: BN bnme set |
| `read_headers` | `nethttp` 006B0620 | 196 | [scehttp_headers.c](../../libraries/sony/libhttp/scehttp_headers.c) | Its name says: read headers |
| `md5_block_small` | `nethttp` 006D6E88 | 221 | [draft](../../libraries/rsa/sslc/crypto/md5/run6_so_md5_digest.c#L137) | The 64 steps of MD5 over one block, with the constants and message order from tables |
| `lfree` | `nethttp` 006B9F00 | 262 | [scehttp_mem.c](../../libraries/sony/libhttp/scehttp_mem.c) | Its name says: lfree |
| `parsei` | `nethttp` 006B73F0 | 310 | [http_vectors.c](../../libraries/sony/libhttp/http_vectors.c) | Its name says: parsei |
| `sha1_block` | `nethttp` 006F45F0 | 328 | [func_00BD5818.c](../../libraries/rsa/sslc/func_00BD5818.c) | Its name says: sha1 block |
| `verify_cert_expiration` | `nethttp` 006BBE10 | 350 | [scehttps_https_ssl_setup.c](../../libraries/sony/libhttp/scehttps_https_ssl_setup.c) | Its name says: verify cert expiration |
| `SHA1_Update` | `nethttp` 006F3F18 | 369 | [func_00BD5818.c](../../libraries/rsa/sslc/func_00BD5818.c) | Its name says: SHA1 Update |
| `BN_div` | `nethttp` 006C3630 | 418 | [func_00BA3648.c](../../libraries/rsa/sslc/func_00BA3648.c) | Its name says: BN div |
| `parse` | `nethttp` 006B6D10 | 440 | [http_vectors.c](../../libraries/sony/libhttp/http_vectors.c) | Its name says: parse |
| `read_response` | `nethttp` 006B0D88 | 974 | [scehttp.c](../../libraries/sony/libhttp/scehttp.c) | Its name says: read response |

Made by `tools/todo.py`.
