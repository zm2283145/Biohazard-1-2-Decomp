# File 1: functions that are left

35 functions, shortest first in each subject. [How to take one](../DECOMPILING.md). [Both games' subjects](../UNFINISHED.md).

**Goes in** is the file that has the function before it in the game. A *draft* is C that does not give the
game's bytes yet.
*The other game's C* is finished there, but differs here.

## Game: enemies

One folder or file per enemy, and what they share.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Enemy_DecayInterest` | `game` 006054B0 | 34 | [draft](../../src/game/enemies/targeting/targeting_f1.c#L100) | Lowers how well t knows a player (group 0) or NPC (group 1), by a step that shrinks as the divisor grows; it goes back to 0 when it leaves 0 to 0x1FFF. |
| `Neptune_PickStartPosition` | `game` 0069A6E0 | 52 | [draft](../../src/game/enemies/neptune_shark/neptune_shark.c#L23) | Puts the shark at its start position: x 450 with the target's z, facing a quarter turn; two times in three it moves z to 5700 plus 100 times a roll of 0 to 19 |
| `func_006C0BE0` | `game` 006C0BE0 | 89 | [draft](../../src/game/enemies/thanatos/thanatos_6.c#L735) | Compares where it stands with the door it is heading for, by Thanatos\_GetRoomFloorBand's number for a place in the room |
| `func_00663560` | `game` 00663560 | 125 | [draft](../../src/game/enemies/low_detail_zombie_f1.c#L58) | Debug tool for the crowd: unless the session is in submode 1 or 2, the held pad bits 4/8 and 1/2 move the chosen figure's place in D\_00710A80 by 10 along x and z, a press of 0x20 picks the next ... |
| `func_00605140` | `game` 00605140 | 211 | [targeting.c](../../src/game/enemies/targeting/targeting.c) | Called by Enemy\_ScoreTargetInView. Calls func\_00605490 |

## Game: game flow

Starting a game, changing rooms, event flags, record points, the results.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `create_traced_surface_mark_with_forward_and_downward_fallback_candidate` | `game` 005419D0 | 255 | [message_attach_f1.c](../../src/game/game_flow/messages/message_attach_f1.c) | Its name says: create traced surface mark with forward and downward fallback |
| `Msg_ReserveCharacters` | `game` 005C00E0 | 308 | [draft](../../src/game/game_flow/messages/message_actors_f1.c#L48) | When a message starts: reserves and sets up the characters its entries ask for (by id, or from the listed players) and tells the game which ids are taken |
| `func_005BF950` | `game` 005BF950 | 336 | [event_messages.c](../../src/game/game_flow/game_setup/event_messages.c) | Called by Msg\_LoadResources. Calls Msg\_ReserveCharacters, Msg\_ReleasePlayerModels, publish\_actor\_category\_model\_variant\_and\_pose\_dirty\_bytes |

## Game: not sorted yet

Code whose place nobody has worked out yet.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Job_WatchRoomCounterWithBurstsB` | `game` 005714D0 | 162 | [draft](../../src/game/not_sorted_yet/place_actor_from_scene_record.c#L429) | The same job as Job\_WatchRoomCounterWithBurstsA with another set of effects, sounds and event flags (0x105 at 80, 0x104 at 0) |
| `func_00548520` | `game` 00548520 | 179 | [draft](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c#L541) | Spawns the hit effects of a shot fx owned by owner, by the owner's kind (byte 3) and the effect kind: kinds 0 and 2 one effect at pos (or fx's position), kind 3 the same dropped to a floor of kind ... |
| `Job_WatchRoomCounterWithBurstsA` | `game` 005711F0 | 181 | [draft](../../src/game/not_sorted_yet/place_actor_from_scene_record.c#L355) | A job that watches one of the room's counters |
| `Zone_ShowMessageOnEntry` | `game` 00593FE0 | 205 | [draft](../../src/game/not_sorted_yet/trigger_zones.c#L753) | A zone of kind 5 that a character steps into: shows its message (picked by a flag, an item or an event, per character, or one of a run counted by visits), forces a room camera when the zone names ... |
| `Char_FindThingInView` | `game` 0062D700 | 209 | [draft](../../src/game/not_sorted_yet/character_common_work.c#L87) | The nth enemy in o's view, nearest first, or NULL. It has to be up and about (0xC94 bit 0 clear), within range, at most 300 above and 100 below, in sight, and within half of fov of o's heading: by ... |
| `Enemy_RunKnockbacks` | `game` 00577870 | 212 | [draft](../../src/game/not_sorted_yet/enemy_messages_knockback_and_motions.c#L195) | Runs an enemy's two knockbacks (a push that fades out), with their strengths in defs |
| `func_00590D90` | `game` 00590D90 | 216 | [trigger_zones.c](../../src/game/not_sorted_yet/trigger_zones.c) | Calls Zone\_Alloc, create\_type84\_proxy, create\_inactive\_type85\_proxy |
| `RoomCamera_UpdateOverride` | `game` 0058E420 | 228 | [draft](../../src/game/not_sorted_yet/effects_pools_and_room_camera.c#L678) | Once a frame, runs the room camera's special views: following a character who uses an item (kind 1) or goes through a door (kind 2), a timed forced camera (kinds 3 and 4) and a camera task with four ... |
| `apply_ordered_action_two_control_resource_target_and_repeat_timing_policy` | `game` 00555210 | 256 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_51.c#L358) | The standing ready-weapon action of a player: takes the weapon out, starts the aim, the fire or the reload from the buttons, and counts down the repeat delay |
| `Job_AskThreeChoicesThenReply` | `game` 00545050 | 266 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_27.c#L519) | A job that asks a three-answer question |
| `Char_ApplyMotionRef` | `game` 005A4890 | 289 | [draft](../../src/game/not_sorted_yet/motions_shots_and_room_part_tasks.c#L1521) | Starts motion reference m on a character: sets its move per frame and the motions of its tracks |
| `select_interaction_response_code_from_actor_policy_and_contact_candidate` | `game` 00575E40 | 475 | [not_sorted_yet_14.c](../../src/game/not_sorted_yet/not_sorted_yet_14.c) | Its name says: select interaction response code from actor policy and contact |
| `tick_actor_category_twelve_two_stage_twelve_position_rotation_puzzle_candidate` | `game` 006CA940 | 695 | [job_step_pair_vertical_curve.c](../../src/game/not_sorted_yet/job_step_pair_vertical_curve.c) | Its name says: tick actor category twelve two stage twelve position rotation puzzle |

## Game: player

The players' characters: moving, getting hurt, struggling free, pushing things.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `lookup_first_nonzero_actor_motion_variant_descriptor_entry_candidate` | `game` 0055CEF0 | 87 | [draft](../../src/game/player/player_29.c#L36) | Returns the first nonzero entry of an actor's motion variant list, or the entry read last |
| `Char_UpdateFace` | `game` 005E9390 | 155 | [draft](../../src/game/player/player.c#L1209) | Its name says: Char UpdateFace |
| `Face_UpdateEyes` | `game` 005E9600 | 444 | [draft](../../src/game/player/player.c#L1023) | Turns face n's eyes: each bone of each eye toward a point ahead of the head, pulled by its motion and drifting (0xE58), within its limits |

## Game: rooms

Rooms: collision, objects, lighting, door slot motion, enemy sets walking between rooms, room sound tasks.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `filter_collision_record_by_type_masks` | `game` 005E6050 | 97 | [draft](../../src/game/rooms/collision/collision.c#L191) | Whether triangle t counts: its kind (low byte) is one of the bits of want's low half, its flags (high half) meet want's, it isn't one of skip's kinds or flags nor switched off (gCollGrids.unk40[0]), ... |
| `Coll_PushOutVector` | `game` 005E8180 | 163 | [draft](../../src/game/rooms/collision/collision.c#L802) | The push off wall touch i for sweep s, into out (1; 0 when there is none): a face's out along its normal from the touch, an edge's away from the edge point; either as far as the sphere's centre then ... |
| `test_room_grid_object_direction_against_padded_static_mask_and_cell_owners_candidate` | `game` 0067D190 | 256 | [draft](../../src/game/rooms/objects/objects_10_f1.c#L115) | Its name says: test room grid object direction against padded static mask and cell owners |
| `query_swept_sphere_grid_and_collect_contacts_candidate` | `game` 005E63E0 | 427 | [draft](../../src/game/rooms/collision/collision.c#L416) | A sphere of radius r moving from from to to against the walls (the triangles of the four cells round to, then the objects' own) that filter\_collision\_record\_by\_type\_masks says count for want, skip ... |
| `interpolate_cutscene_light_position_colors_radius_and_mirror_kind_two_candidate` | `game` 00681820 | 473 | [draft](../../src/game/rooms/lights/lights_5_f1.c#L89) | Moves a cutscene light's work on by one frame: between its key and the next one (position by a curve, colours, radius and the last value in even steps), or fixed to the key when it is the last |

## Menus: inventory map and files

The inventory screen, the item box, the map, the file reader and item messages.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `store_position_record` | `game` 006B9A20 | 76 | [draft](../../src/menus/inventory_map_and_files/files_and_map_13_f1.c#L634) | Puts a position record into the table of 64 position records: a type 5 record is stored as type 4, a used slot with the same id is replaced, and when the table is full the oldest record is dropped to ... |
| `func_006AE0F0` | `game` 006AE0F0 | 159 | [draft](../../src/menus/inventory_map_and_files/files_and_map_13_f1.c#L307) | Fills player n's item cells of the item screen from the player's pockets: the first four and, for a player in state 6 who is not us, the extra ones after them, up to the player's item count ... |
| `func_006B4C70` | `game` 006B4C70 | 431 | [files_and_map_3.c](../../src/menus/inventory_map_and_files/files_and_map_3.c) | Called by draw\_inventory\_screen. Calls is\_item\_page\_ready, item\_shows\_count, is\_countable\_item |

## Online: game session, keeping players in step

Telling the other players of an online game what happens here, and acting on what they tell.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Char_PickPlayerToHelp` | `game` 0061F060 | 105 | [draft](../../src/online/game_session/keeping_players_in_step/online.c#L149) | (file notes) players helped up Picks a player within 100 units that this player can help: one standing, walking or in motion kind 3 that is in danger or dying |

## Libraries: engine

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `memcpy` | `main` 00107B50 | 44 | [libc_125660.c](../../libraries/open_source/newlib/libc_125660.c) | Its name says: memcpy |
| `Sofdec_latch_first_published_picture_baseline_with_B_reference_policy_candidate` | `main` 0016EF70 | 66 | [draft](../../libraries/cri/sofdec/sfmpv_scan5.c#L291) | Records the start offset of the video: the time code of the current picture less the stream's start time |

Made by `tools/todo.py`.
