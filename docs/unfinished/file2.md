# File 2: functions that are left

132 functions, shortest first in each subject. [How to take one](../DECOMPILING.md). [Both games' subjects](../UNFINISHED.md).

**Goes in** is the file that has the function before it in the game. A *draft* is C that does not give the
game's bytes yet.
*The other game's C* is finished there, but differs here.

## Game: effects

Smoke, sparks, blood and other effects.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_006E75A0` | `game` 006E75A0 | 195 | [effect_release_and_spawn_jobs_f2.c](../../src/game/effects/effect_release_and_spawn_jobs_f2.c) | Calls Job\_Clear |
| `func_00661AF0` | `game` 00661AF0 | 228 | [effect_parts_and_fragments_f2.c](../../src/game/effects/effect_parts_and_fragments_f2.c) | Called by Effect\_UpdateTimedParts. Calls Effect\_SampleTrackPose, Key\_Interpolate, Effect\_SampleTextureOffsets |
| `func_00561240` | `game` 00561240 | 301 | [effect_spawns_by_kind_f2.c](../../src/game/effects/effect_spawns_by_kind_f2.c) | Calls Grid\_ShortenSegment, Grid\_FirstTriangleHit, Effect\_Free |

## Game: enemies

One folder or file per enemy, and what they share.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Enemy45_IsStrongerHit` | `game` 005E9A70 | 19 | [draft](../../src/game/enemies/zombie/zombie_f2.c#L801) | Whether it is in action 3, step 0, after a hit of any kind but 0 (byte 0x140) |
| `Enemy_FadeAwareness` | `game` 00613B60 | 35 | [draft](../../src/game/enemies/targeting/targeting_f2.c#L215) | Lowers how well t knows a player, NPC or enemy, by a step that shrinks as kind's divisor grows; it goes back to 0 when it leaves 0 to 0x1FFF. |
| `Zombie_ChooseStateByHomeDistance` | `game` 00684E60 | 53 | [zombie_20_f2.c](../../src/game/enemies/zombie/zombie_20_f2.c) | Its name says: Zombie ChooseStateByHomeDistance |
| `func_006D0CA0` | `game` 006D0CA0 | 93 | [enemy_steps_and_timers_f2.c](../../src/game/enemies/enemy_steps_and_timers_f2.c) | Called by Thanatos\_StepStand. Calls Enemy\_FindNextRouteDoorPose, Thanatos\_GetRoomFloorBand, func\_006D4BB0 |
| `func_00683140` | `game` 00683140 | 104 | [draft](../../src/game/enemies/zombie/zombie_16_f2.c#L477) | Probes the point 25 units ahead of the actor: by the interaction status read from the room masks it either advances the action to motion 0x34 or checks the probe result, hands over to the category ... |
| `Enemy58_BreakWithLightB` | `game` 006B5150 | 120 | [type_58_run_actions_f2.c](../../src/game/enemies/type_58/type_58_run_actions_f2.c) | Its name says: Enemy58 BreakWithLightB |
| `func_00663560` | `game` 00674640 | 125 | [low_detail_zombie.c](../../src/game/enemies/low_detail_zombie.c) | Called by apply\_model\_style\_override\_and\_advance\_interaction\_records\_candidate |
| `GiantBee_SetStepTimers` | `game` 006AA290 | 174 | [draft](../../src/game/enemies/giant_bee/giant_bee_move_f2.c#L141) | Sets the wait (timer1) and the heading to keep that a step of action 1 starts with |
| `func_006F04C0` | `game` 006F04C0 | 199 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Called by Enemy\_WriteRouteMsg59, Enemy\_WritePlaceActionMsg60, Enemy\_WriteGoalStepMsg |
| `func_00605140` | `game` 006137F0 | 211 | [targeting.c](../../src/game/enemies/targeting/targeting.c) | Called by Enemy\_ScoreTargetInView. Calls func\_00605490 |
| `func_00683880` | `game` 00683880 | 219 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Calls construct\_actor\_attached\_type32\_effect\_unless\_definition\_excludes\_candidate, create\_three\_model\_works, unpack\_linked\_interaction\_proxy\_endpoint\_bank\_and\_id\_candidate |
| `func_005E68C0` | `game` 005E68C0 | 226 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Calls resolve\_interaction\_pose\_through\_two\_id\_banks\_candidate, Enemy45\_SetStep, Enemy45\_GoOnWithMotion |
| `func_00687210` | `game` 00687210 | 234 | [zombie.c](../../src/game/enemies/zombie/zombie.c) | Called by Zombie\_FallBySide, Zombie\_LieThenGetUp, func\_0067C5D0. Calls Zombie\_HasAltBody, Char\_FindFloor |
| `func_005FD4D0` | `game` 005FD4D0 | 238 | [licker_steps_f2.c](../../src/game/enemies/licker/licker_steps_f2.c) | Called by func\_005F8070. Calls Grid\_ShortenSegment, Licker\_BuildMatrixAndMove |
| `func_006825F0` | `game` 006825F0 | 242 | [zombie_11_f2.c](../../src/game/enemies/zombie/zombie_11_f2.c) | Calls Zombie\_SetMotion, tick\_actor\_animation\_tracks\_candidate, spawn\_random\_resource\_periodic\_effect\_and\_update\_packed\_cycle\_candidate |
| `Zombie_SetWait` | `game` 00685AF0 | 280 | [zombie_steps.c](../../src/game/enemies/zombie/zombie_steps.c) | As in the other game: Sets an enemy's wait before its next move from its action and step: a fixed, random or difficulty-scaled number of frames (-1 when a downed fighter should not wait at all) |
| `func_00629DC0` | `game` 00629DC0 | 298 | [scissortail_update_port_f2.c](../../src/game/enemies/scissortail/scissortail_update_port_f2.c) | Calls Scissortail\_ProbeNearestWall, build\_up\_alignment\_quaternion\_for\_one\_or\_two\_modes\_candidate, Coll\_GetFloorHeight |
| `func_005ED090` | `game` 005ED090 | 306 | [enemy_dying_steps_f2.c](../../src/game/enemies/enemy_dying_steps_f2.c) | Calls flip\_cached\_target\_bearing\_half\_turn\_and\_return\_signed16\_candidate, AlphaHunter\_ChangeMotionF2, tick\_actor\_animation\_tracks\_candidate |
| `func_005FCD30` | `game` 005FCD30 | 311 | [enemy_steps_and_timers_f2.c](../../src/game/enemies/enemy_steps_and_timers_f2.c) | Called by func\_005F8070. Calls Enemy\_FindAttacker, clear\_class\_zero\_actor\_d2c\_word\_candidate, Enemy\_ApplyHitDamage |
| `func_005B71A0` | `game` 005B71A0 | 364 | [perch_and_landing.c](../../src/game/enemies/crow/perch_and_landing.c) | Calls Crow\_SetMotion, activate\_actor\_animation\_track\_banks, flGetHierarchySI |
| `load_scenario_emd_records_and_expand_selected_spawn_group_candidate` | `game` 00695FB0 | 383 | [the other game's C](../../src/game/enemies/placement/placement_enemy_list.c#L132) | Loads the scenario's list of enemies from the disc (e%03d.emd, or sgl\_e%03d.emd offline) and copies the enemies of this difficulty and game variant into the table of enemy sets, noting where each ... |

## Game: game flow

Starting a game, changing rooms, event flags, record points, the results.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `configure_scene_actor` | `game` 005C4F30 | 98 | [draft](../../src/game/game_flow/game_setup/event_message_scene_f2.c#L54) | REWRITE \| 27 words off (97 vs 98) \| confidence high \| next: the original keeps the found index as an s8 in s4 and tests it again after the stores (dsll32/dsra32 pairs) |
| `func_00598D10` | `game` 00598D10 | 147 | [door_zones.c](../../src/game/game_flow/door_zones.c) | Called by Zone\_ContainsCharacter |
| `func_00598990` | `game` 00598990 | 221 | [door_zones.c](../../src/game/game_flow/door_zones.c) | Calls Zone\_GetCentre, set\_missing\_session\_flag |
| `func_005C10C0` | `game` 005C10C0 | 258 | [message_data.c](../../src/game/game_flow/messages/message_data.c) | Called by MsgPlay\_End, Msg\_PlayQueued. Calls Effect\_FreeAllInList, Msg\_ClearActors, Npcs\_ReleaseModels |
| `Msg_ReserveCharacters` | `game` 005C48F0 | 308 | [draft](../../src/game/game_flow/messages/message_actors_f2.c#L174) | Draft (185 against 308 instructions): the original writes the free-character search out four times, where the two helpers here would become inline code, and reserves before configuring in one branch |
| `func_005BF950` | `game` 005C4160 | 336 | [event_messages.c](../../src/game/game_flow/game_setup/event_messages.c) | Called by Msg\_LoadResources. Calls Msg\_ReserveCharacters, Msg\_ReleasePlayerModels, publish\_actor\_category\_model\_variant\_and\_pose\_dirty\_bytes |
| `func_005CFFF0` | `game` 005CFFF0 | 427 | [screen_pictures.c](../../src/game/game_flow/room_change/screen_pictures.c) | Called by GameTask\_RunPhase. Calls GamePhase\_Enter, func\_005D06A0 |
| `func_005D06A0` | `game` 005D06A0 | 485 | [screen_pictures.c](../../src/game/game_flow/room_change/screen_pictures.c) | Called by func\_005CFFF0. Calls GamePhase\_Enter, ErrorPicture\_Load, ErrorPicture\_Draw |

## Game: items

Items in the room and in the inventory.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_0061FFC0` | `game` 0061FFC0 | 57 | [draft](../../src/game/items/items_f2.c#L95) | Handles an item pickup by the kind of the item (the half word at 0x3967D6 + 0x3C a row): kind 0x193 runs Actor\_EnterStepB6, kind 0xA0 also marks the local player, and the kinds 0x2CF4, 0x2B02 and ... |
| `pickup_confirmation_ui_service` | `game` 005C8600 | 253 | [item_actions.c](../../src/game/items/item_actions/item_actions.c) | As in the other game: Runs the item pick-up confirmation prompt, partner/NPC handoff checks, and pack-slot placement |
| `func_00631EE0` | `game` 00631EE0 | 259 | [item_use_steps_f2.c](../../src/game/items/item_use_steps_f2.c) | Called by update\_held\_item. Calls request\_authority\_actor\_controller\_vibration\_pattern\_from\_selector\_or\_resource\_candidate, Effect\_SpawnAtBoneByKind, Weapon\_SelectMotionSet |
| `func_005C79B0` | `game` 005C79B0 | 329 | [item_pair_action_port_f2.c](../../src/game/items/inventory/item_pair_action_port_f2.c) | Calls Item\_GetCombineKind, Item\_FindPairAction, Char\_SaveStart |

## Game: not sorted yet

Code whose place nobody has worked out yet.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_0054CF20` | `game` 0054CF20 | 109 | [not_sorted_yet_13.c](../../src/game/not_sorted_yet/not_sorted_yet_13.c) | Calls Task\_Free |
| `func_00544E90` | `game` 00544E90 | 116 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Called by Effect\_UpdateHeldSpray, func\_005AF2E0. Calls Effect\_AllocForId, Effect\_SelectVariant, Effect\_FindDefinition |
| `func_005AF2E0` | `game` 005AF2E0 | 138 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Called by func\_00631EE0, func\_006B3030. Calls Effect\_SpawnStandard, Effect\_SetTint, func\_00544E90 |
| `func_00548520` | `game` 00547EE0 | 179 | [draft](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c#L541) | Spawns the hit effects of a shot fx owned by owner, by the owner's kind (byte 3) and the effect kind: kinds 0 and 2 one effect at pos (or fx's position), kind 3 the same dropped to a floor of kind ... |
| `func_005B0DC0` | `game` 005B0DC0 | 195 | [not_sorted_yet_2.c](../../src/game/not_sorted_yet/not_sorted_yet_2.c) | Called by Job\_RunSwitchedLamps, func\_005B2C80. Calls Effect\_AllocForId, Effect\_SelectVariant |
| `RoomCamera_UpdateOverride` | `game` 00594BD0 | 204 | [draft](../../src/game/not_sorted_yet/effects_pools_and_room_camera.c#L678) | Once a frame, runs the room camera's special views: following a character who uses an item (kind 1) or goes through a door (kind 2), a timed forced camera (kinds 3 and 4) and a camera task with four ... |
| `Enemy_RunKnockbacks` | `game` 0057C370 | 212 | [draft](../../src/game/not_sorted_yet/enemy_messages_knockback_and_motions.c#L195) | Runs an enemy's two knockbacks (a push that fades out), with their strengths in defs |
| `Char_FindThingInView` | `game` 006328D0 | 216 | [draft](../../src/game/not_sorted_yet/character_common_work.c#L87) | The nth enemy in o's view, nearest first, or NULL. It has to be up and about (0xC94 bit 0 clear), within range, at most 300 above and 100 below, in sight, and within half of fov of o's heading: by ... |
| `spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate` | `game` 005AF680 | 221 | [char_lerp_breath_nodes.c](../../src/game/not_sorted_yet/char_lerp_breath_nodes.c) | As in the other game: Makes the effect group for a contact kind (below 0x44) at pos, by the resource D\_006D7B30 gives it: none for -1; 0x46 and 0x4B, 0x79 (with resource 0x2A), 0x50 (moving at 2 each ... |
| `CollisionProxy_LoadRoomRecords` | `game` 005975C0 | 224 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c#L397) | Builds one collision proxy for each record in the room's proxy list |
| `Zone_Trigger` | `game` 005AE270 | 264 | [not_sorted_yet_2.c](../../src/game/not_sorted_yet/not_sorted_yet_2.c) | As in the other game: Sets off the trigger zone that a character or enemy of the given kind steps into at a position (the first by its order number, within 200 units below to its bottom); r is the ... |
| `Zone_FindEnemyTargetPose` | `game` 00550110 | 272 | [not_sorted_yet_8.c](../../src/game/not_sorted_yet/not_sorted_yet_8.c) | Its name says: Zone FindEnemyTargetPose |
| `func_005B22E0` | `game` 005B22E0 | 277 | [motions_shots_and_room_part_tasks.c](../../src/game/not_sorted_yet/motions_shots_and_room_part_tasks.c) | Called by Effect\_SpawnContactByKind, emit\_actor\_contact\_effect\_from\_random\_model\_node\_and\_related\_actor\_candidate. Calls Effect\_Spawn, func\_0068E020 |
| `func_006B3030` | `game` 006B3030 | 305 | [not_sorted_yet_30_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c) | Calls Char\_IsAvailableToEnemy, Actor\_IsPlayerInClearLine, rotate\_xyz\_by\_three\_packed\_signed16\_angles\_candidate |
| `func_005A7050` | `game` 005A7050 | 311 | [not_sorted_yet_13.c](../../src/game/not_sorted_yet/not_sorted_yet_13.c) | Called by Char\_StepAim, Char\_StepFire, Char\_StepAimMotion. Calls Char\_StartMotion, Char\_GetMotionSet, Actor\_StartTrackOfBank |
| `func_00553460` | `game` 00553460 | 314 | [not_sorted_yet_17.c](../../src/game/not_sorted_yet/not_sorted_yet_17.c) | Called by Shot\_Update. Calls Coll\_GetFloorHeight, create\_shot, attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet |
| `Contact_SweepCone` | `game` 005AD9E0 | 315 | [contact_sweep_tracked_point_port_f2.c](../../src/game/not_sorted_yet/contact_sweep_tracked_point_port_f2.c) | Its name says: Contact SweepCone |
| `Item_SelectUseAction` | `game` 00557160 | 326 | [not_sorted_yet_17.c](../../src/game/not_sorted_yet/not_sorted_yet_17.c) | As in the other game: Chooses the character action (reload, melee, throw, heal or weapon use) for the held item and weapon flags, starts it and saves the action start |
| `func_005A5000` | `game` 005A5000 | 326 | [motions_shots_and_room_part_tasks.c](../../src/game/not_sorted_yet/motions_shots_and_room_part_tasks.c) | Called by Char\_StartMotion, Char\_StartMotionRef, Char\_BlendTwoMotions. Calls Char\_UnpackMotionRef, Char\_OrMotionTrackEvents, Char\_GetMotionSet |
| `func_005A8320` | `game` 005A8320 | 326 | [motions_shots_and_room_part_tasks.c](../../src/game/not_sorted_yet/motions_shots_and_room_part_tasks.c) | Called by Char\_StepAimWhileWalking. Calls Char\_GetMotionLoopFrame, Char\_GetMotionRef, activate\_actor\_animation\_track\_banks |
| `render_registered_timer_digits_or_pulsing_status_glyph_candidate` | `game` 0058EEE0 | 341 | [not_sorted_yet_11.c](../../src/game/not_sorted_yet/not_sorted_yet_11.c) | Its name says: render registered timer digits or pulsing status glyph |
| `func_005B66F0` | `game` 005B66F0 | 391 | [not_sorted_yet_39_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_39_f2.c) | Calls tick\_actor\_animation\_tracks\_candidate, Thing\_PickTarget, Crow\_SetMotion |
| `func_0059CC00` | `game` 0059CC00 | 402 | [trigger_zones.c](../../src/game/not_sorted_yet/trigger_zones.c) | Calls Char\_KillAndDropItems, Char\_StartStanding, Char\_StepGetUp |
| `func_005B2C80` | `game` 005B2C80 | 491 | [not_sorted_yet_30_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_30_f2.c) | Called by Job\_ShowDoorBlows, Job\_ShowDoorBlowsB, Job\_WatchDoorDamage. Calls Effect\_StartTurnedDelayed, Effect\_SpawnStandard, Effect\_SpawnRolledFragment |

## Game: other characters

Characters the computer plays.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_006F89F0` | `game` 006F89F0 | 62 | [draft](../../src/game/other_characters/scripted_jobs/scripted_jobs_f2.c#L124) | File 2: one phase of the scripted character's job: walks the character (way 1) to one of two set places ((7830, 1500, 3550), or in room 0x41 (13955, 400, 3480), which also sets its status bit 0x4000; ... |
| `func_006CA7A0` | `game` 006CA7A0 | 178 | [npc_models_0x65_0x67_f2.c](../../src/game/other_characters/commands/npc_models_0x65_0x67_f2.c) | Called by Npc65\_RunScenarioScript. Calls Npc\_WalkTo, Char\_GetDistance |

## Game: player

The players' characters: moving, getting hurt, struggling free, pushing things.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_00661020` | `game` 00661020 | 22 | [draft](../../src/game/player/player_43_f2.c#L83) | Sets a bit in the byte row of the game state that the arguments name |
| `func_0070D990` | `game` 0070D990 | 49 | [draft](../../src/game/player/player_20_f2.c#L139) | Unless func\_0070F9B0 reports the actor busy, remembers the actor's action and step, then (when it belongs to another room owner, is hurt or cannot continue) restarts it in action 1 with a random step |
| `func_007101B0` | `game` 007101B0 | 64 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_0060F7C0. Calls Enemy44\_HurtFirstPart, Enemy44\_StartGlowChange, Enemy44\_StartTrackMotion |
| `func_0055F9D0` | `game` 0055F9D0 | 88 | [player_3.c](../../src/game/player/player_3.c) | Called by lookup\_actor\_motion\_variant\_through\_current\_descriptor\_adapter\_candidate, lookup\_actor\_current\_descriptor\_motion\_variant\_entry\_candidate |
| `func_00639CF0` | `game` 00639CF0 | 88 | [draft](../../src/game/player/player_32_f2.c#L491) | The same movement with another Hermite curve (start slope 0, end slope 3) |
| `choose_phase_three_or_four_from_scripted_probability_or_frame120_to130_input_window` | `game` 0055B8B0 | 94 | [draft](../../src/game/player/player_2.c#L606) | Its name says: choose phase three or four from scripted probability or frame120 to130 input window |
| `service_room_entity_owner_changes_and_flush_queued_payloads` | `game` 006607E0 | 129 | [draft](../../src/game/player/player_4.c#L982) | Once a frame: sends the marks' changes (and the queued 5-byte messages) to the others |
| `func_00569C90` | `game` 00569C90 | 134 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls Enemy12\_ReachForHead, attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet, tick\_actor\_animation\_tracks\_candidate |
| `Char_DoZoneAction` | `game` 00623C40 | 135 | [draft](../../src/game/player/movement/action_checks.c#L423) | Does the action of a door or zone the character asked for (doorPending, doorAction): starts the step that D\_006DD9B0 gives for it (while a status flag is set only some actions are allowed) |
| `Char_PosePairNode13` | `game` 0060F090 | 153 | [char_action_steps_f2.c](../../src/game/player/char_action_steps_f2.c) | As in the other game: In a paired action, bends node 13 of the character o as the pair's timer runs down |
| `Char_SendOwnState` | `game` 0065DB60 | 175 | [send_char_update.c](../../src/game/player/send_char_update.c) | As in the other game: Online, our own player tells the others its state: kind 1 its action, place, facing, health, status and the rest of what they show (clearing status bit 0x8000000 first), kind 7 ... |
| `Char_UpdateFace` | `game` 005F64A0 | 188 | [draft](../../src/game/player/player.c#L1237) | Its name says: Char UpdateFace |
| `func_0055DA90` | `game` 0055DA90 | 189 | [player_6.c](../../src/game/player/player_6.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_animation\_track\_flags\_82 |
| `func_0063E650` | `game` 0063E650 | 200 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Called by nudge\_actor\_by\_surface\_offset. Calls func\_0063E350, func\_0063E590 |
| `func_005F8070` | `game` 005F8070 | 243 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls Enemy\_MeasureTargetDistance, Licker\_GetHeadingToPoint, Enemy\_DecayKnockDown |
| `func_005F8440` | `game` 005F8440 | 243 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls Licker\_ProbeSurfaces, build\_up\_alignment\_quaternion\_for\_one\_or\_two\_modes\_candidate, Licker\_ClearLookHistory |
| `func_00544990` | `game` 00544990 | 257 | [player_29.c](../../src/game/player/player_29.c) | Called by Hit\_SweepLine. Calls trace\_contact\_surface, Grid\_FirstTriangleHit, Coll\_PutOnFloor |
| `func_005F7600` | `game` 005F7600 | 259 | [sphere_capsule.c](../../src/game/player/sphere_capsule.c) | Called by Char\_UpdateFace. Calls hit\_cap\_pk, Coll\_SphereCapsule |
| `Char_PlaceHandItem` | `game` 00636CB0 | 259 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | As in the other game: Puts the item in o's hand on bone bone (15: the left hand, mirrored): its matrix from the bone's, turned and moved as the weapon table says for the character |
| `func_0060E6C0` | `game` 0060E6C0 | 265 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `Char_TiltToGround` | `game` 00639500 | 309 | [draft](../../src/game/player/player.c#L2177) | Tilts o to the ground under it (when 0x548 bit 0 is on; players and NPCs start it when 0xBA0 bit 3 is set): three floor heights around it give the slope, and the matrix is blended toward it by unkB90 ... |
| `func_00600A70` | `game` 00600A70 | 313 | [commands_f2.c](../../src/game/player/commands/commands_f2.c) | Called by Npc67\_EndRoute, Npc65\_EndRoute, func\_006A09D0. Calls resolve\_interaction\_pose\_through\_two\_id\_banks\_candidate, queue\_actor\_control\_publication\_mode\_candidate, Npc\_SetState |
| `Char_GetTurnSpeed` | `game` 00632DA0 | 326 | [draft](../../src/game/player/player.c#L3773) | How fast the character turns this frame (0x10000 a turn): by its action, condition and weapon, doubled at 30 fps; while aiming (0xBA0 & 0x2000) scaled by how far it has to turn |
| `func_0062B8A0` | `game` 0062B8A0 | 332 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Calls select\_category\_motion\_with\_previous\_state\_blend\_and\_special\_initial\_frame\_policy, activate\_actor\_animation\_track\_banks, attach\_contact\_descriptor\_from\_three\_banks\_to\_owner\_packet |
| `Char_StepDoor` | `game` 006434F0 | 376 | [draft](../../src/game/player/player.c#L4780) | Going through a door (collision\_proxy\_classify\_kind\_zero\_room\_mask\_contact\_and\_publish\_target\_candidate set it up): (0) stands where it should, (1-3) Char\_StepToDoorSpot until (4) the door motion ... |
| `instantiate_table_driven_render_effect_or_delayed_effect_spawner` | `game` 00661170 | 396 | [char_hits_bleeding_and_head_turn_f2.c](../../src/game/player/char_hits_bleeding_and_head_turn_f2.c) | As in the other game: Looks up `abs(id)` in D\_006DFAB0 and allocates either a delayed spawner (when bit 0x100 is set and id >= 0) or an active multi-part render effect attached to `on` at `pos` and ... |
| `Face_UpdateEyes` | `game` 005F6790 | 444 | [draft](../../src/game/player/player.c#L1051) | Turns face n's eyes: each bone of each eye toward a point ahead of the head, pulled by its motion and drifting (0xE58), within its limits |
| `func_00608D70` | `game` 00608D70 | 489 | [shoulder_partner.c](../../src/game/player/shoulder_partner.c) | Calls Char\_GetLinked, Char\_TakeMotionChange, Char\_SaveStart |

## Game: rooms

Rooms: collision, objects, lighting, door slot motion, enemy sets walking between rooms, room sound tasks.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_006E4290` | `game` 006E4290 | 63 | [room_model_and_choice_jobs_f2.c](../../src/game/rooms/room_model_and_choice_jobs_f2.c) | Calls Effect\_SpawnWithFloorMark, Effect\_SpawnWithCounter, Job\_Clear |
| `filter_collision_record_by_type_masks` | `game` 005F3070 | 96 | [draft](../../src/game/rooms/collision/collision.c#L191) | Whether triangle t counts: its kind (low byte) is one of the bits of want's low half, its flags (high half) meet want's, it isn't one of skip's kinds or flags nor switched off (gCollGrids.unk40[0]), ... |
| `func_006FADD0` | `game` 006FADD0 | 148 | [room_door_and_choice_jobs_f2.c](../../src/game/rooms/room_door_and_choice_jobs_f2.c) | Calls Job\_Clear |
| `func_0068BF70` | `game` 0068BF70 | 157 | [objects_8_f2.c](../../src/game/rooms/objects/objects_8_f2.c) | Called by Char\_StepClimbOntoRoomModel. Calls RoomObj\_GetPos |
| `Coll_PushOutVector` | `game` 005F5160 | 163 | [draft](../../src/game/rooms/collision/collision.c#L802) | The push off wall touch i for sweep s, into out (1; 0 when there is none): a face's out along its normal from the touch, an edge's away from the edge point; either as far as the sphere's centre then ... |
| `func_0058E6A0` | `game` 0058E6A0 | 190 | [climb_and_press_jobs_f2.c](../../src/game/rooms/climb_and_press_jobs_f2.c) | Calls test\_selected\_control\_lock\_byte\_or\_player\_BA0\_mask80000\_candidate, request\_or\_release\_timed\_claim\_slot\_using\_local\_session\_owner, Actor\_QueueReaction |
| `func_0070AE60` | `game` 0070AE60 | 194 | [enemy_set_routes_f2.c](../../src/game/rooms/enemy_set_routes_f2.c) | Calls bind\_model\_slot\_to\_external\_pose\_and\_copy\_current\_pose, unbind\_model\_slot\_and\_clear\_external\_pose\_pointer, Task\_Free |
| `func_00690E30` | `game` 00690E30 | 266 | [door_slot_motion_f2.c](../../src/game/rooms/door_slot_motion_f2.c) | Called by Actor\_StartDoorModelProgram. Calls Room\_FindModelIndex, bind\_model\_slot\_to\_external\_pose\_and\_copy\_current\_pose |
| `func_006900C0` | `game` 006900C0 | 279 | [weapon_select_motion_set.c](../../src/game/rooms/lights/weapon_select_motion_set.c) | Calls ItemActor\_UpdateHeldOrRoom, evaluate\_float\_time\_pairs\_linear\_and\_mark\_end\_candidate |
| `func_006B2460` | `game` 006B2460 | 297 | [rooms_4.c](../../src/game/rooms/rooms_4.c) | Called by run\_underbelly\_enemy\_set\_operation, run\_desperate\_times\_enemy\_set\_operation, func\_00545410. Calls lookup\_record\_route\_sequence\_for\_type\_bank\_and\_selector\_candidate, ... |
| `func_0055A470` | `game` 0055A470 | 365 | [ask_and_answer_jobs_f2.c](../../src/game/rooms/ask_and_answer_jobs_f2.c) | Calls Actor\_QueueReaction, display\_indexed\_task\_message\_without\_extra\_parameter\_candidate, PlayerFlag\_Put |
| `query_swept_sphere_grid_and_collect_contacts_candidate` | `game` 005F33D0 | 427 | [draft](../../src/game/rooms/collision/collision.c#L416) | A sphere of radius r moving from from to to against the walls (the triangles of the four cells round to, then the objects' own) that filter\_collision\_record\_by\_type\_masks says count for want, skip ... |
| `func_0068F4A0` | `game` 0068F4A0 | 451 | [lights_4_f2.c](../../src/game/rooms/lights/lights_4_f2.c) | Called by Msg\_Play. Calls query\_floor\_height\_and\_return\_class\_with\_local\_scratch\_candidate |

## Game: scripts

The scripts that run a room's events.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_0066EF90` | `game` 0066EF90 | 38 | [draft](../../src/game/scripts/scripts_f2.c#L551) | Script op: finds the room entity table entry whose id equals the op's first word (remapped through gRoomNpcIds from 200 up) and unregisters it |
| `func_006CCEE0` | `game` 006D6FE0 | 177 | [draft](../../src/game/scripts/scripts_3.c#L148) | Called by Script\_RunThread. Calls interpret\_context\_filtered\_room\_script |
| `task_slide_door_slot_along_z` | `game` 00692020 | 210 | [draft](../../src/game/scripts/scripts_20_f2.c#L94) | REWRITE \| 150 words off (200 vs 210) \| confidence high \| next: the original copies the matrix with 8-byte moves from a pointer pair it advances; keep the key and cue pointers in saved registers |

## Game: sound

Sound effects.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_006ACB10` | `game` 006ACB10 | 236 | [sound_f2.c](../../src/game/sound/sound_f2.c) | Calls Enemy\_MeasureTargetDistance, GiantSpider\_GetYawToPoint, Enemy\_DecayKnockDown |
| `select_interaction_response_code_from_actor_policy_and_contact_candidate` | `game` 0057A8E0 | 475 | [sound_6_f2.c](../../src/game/sound/sound_6_f2.c) | Its name says: select interaction response code from actor policy and contact |

## Game: talk

Spoken lines and when they are said.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Speech_Update` | `game` 00694DE0 | 395 | [the other game's C](../../src/game/talk/speech/speech.c#L1095) | Plays speech s on channel ch (0 ours, 1 the other's): fades in each line of its text, shows it letter by letter (some letters garbled when the speaker's unkDB8 is set), holds it, fades it out, and ... |

## Game: weapons

Weapons and ammunition: a character aiming, firing, firing again and putting the weapon away.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_005A7750` | `game` 005A7750 | 271 | [aim_pose_and_combo_f2.c](../../src/game/weapons/aim_pose_and_combo_f2.c) | Called by Char\_StepAimWhileWalking. Calls Char\_GetMotionRef, Char\_GetMotionSet, Actor\_StartTrackOfBank |

## Menus: inventory map and files

The inventory screen, the item box, the map, the file reader and item messages.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `store_position_record` | `game` 006C9570 | 76 | [files_and_map_f2.c](../../src/menus/inventory_map_and_files/files_and_map_f2.c) | Its name says: store position record |
| `find_floor_of_room` | `game` 006B8130 | 78 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L633) | The floor of room at height y: the first whose parts include the room, among those of its group y is below the next one of; -1 if none |
| `mark_room_seen` | `game` 006BAF10 | 89 | [draft](../../src/menus/inventory_map_and_files/files_and_map_3.c#L363) | Marks a room as admitted on the map (reloading the map first if it is loaded) and marks every entry of the door record groups that belong to the room |
| `func_006AE0F0` | `game` 006BDB50 | 157 | [item_notices_f2.c](../../src/menus/inventory_map_and_files/item_notices_f2.c) | Called by ItemMenu\_Run. Calls fill\_item\_cell\_text |
| `append_item_icon_sprite` | `game` 006B88A0 | 192 | [draft](../../src/menus/inventory_map_and_files/files_and_map_5.c#L154) | Appends the draw packet of an item icon: the upload of its texture, then one textured sprite scaled to the screen width and placed from the icon's own position |
| `gameplay_ui_update_dispatch` | `game` 006BBDC0 | 192 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L890) | Once a frame: the in-game menu (opened with its buttons when it is closed) |
| `append_map_tile_sprite_packet_from_cached_uv_and_draw_state_candidate` | `game` 006B8F20 | 220 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Its name says: append map tile sprite packet from cached uv and draw state |
| `func_006B6110` | `game` 006B6110 | 224 | [files_and_map_port_f2.c](../../src/menus/inventory_map_and_files/files_and_map_port_f2.c) | Called by open\_map\_view. Calls append\_palette\_uploads, append\_map\_psm4\_texture\_upload\_reference |
| `place_inventory_cursor` | `game` 006BE460 | 266 | [draft](../../src/menus/inventory_map_and_files/item_screen_f2.c#L298) | Works out where the item cursor of a player's slot sits on the item screen: the cell for the player's place among the other players in the room, then the cells laid two to a row (a full-width item ... |
| `Menu_LoadPlayerItems` | `game` 006BD3C0 | 305 | [files_and_map_5.c](../../src/menus/inventory_map_and_files/files_and_map_5.c) | Its name says: Menu LoadPlayerItems |
| `init_files_background` | `game` 006B5960 | 309 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L255) | Sets the files screen's background up from its image file: 16 palettes after the image, two upload packets after them, and 32 sparks at random |
| `draw_player_item_panel` | `game` 006C5750 | 347 | [files_and_map_3.c](../../src/menus/inventory_map_and_files/files_and_map_3.c) | As in the other game: Draws one character's status card, item slot frames, cursor highlights, item icons and special slot on the item screen |
| `func_006AA210` | `game` 006B9B10 | 415 | [files_background_f2.c](../../src/menus/inventory_map_and_files/files_background_f2.c) | As in the other game: Queues the inventory screen's background sprites: the ECG scrolling strip tinted for the local player's health level, the four player pocket backdrops, the selected slot cursor, ... |
| `func_006B4C70` | `game` 006C47F0 | 431 | [files_and_map_3.c](../../src/menus/inventory_map_and_files/files_and_map_3.c) | Called by draw\_inventory\_screen. Calls is\_item\_page\_ready, item\_shows\_count, is\_countable\_item |

## Online: game session, keeping players in step

Telling the other players of an online game what happens here, and acting on what they tell.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Char_PickPlayerToHelp` | `game` 00625420 | 126 | [draft](../../src/online/game_session/keeping_players_in_step/online.c#L149) | (file notes) players helped up Picks a player within 100 units that this player can help: one standing, walking or in motion kind 3 that is in danger or dying |

## Libraries: engine

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `D_00100158` | `main` 00100158 | 8 | a new file | Its name says: D 00100158 |
| `D_0011D37C` | `main` 0011D2FC | 9 | [tlbfunc_8.c](../../libraries/sony/libkernl/tlbfunc_8.c) | Its name says: D 0011D37C |
| `D_0010012C` | `main` 0010012C | 11 | a new file | Its name says: D 0010012C |
| `D_00100178` | `main` 00100178 | 40 | a new file | Its name says: D 00100178 |
| `memcpy` | `main` 00107AB8 | 44 | [libc_125660.c](../../libraries/open_source/newlib/libc_125660.c) | Its name says: memcpy |
| `Sofdec_latch_first_published_picture_baseline_with_B_reference_policy_candidate` | `main` 0016EEF0 | 66 | [draft](../../libraries/cri/sofdec/sfmpv_scan5.c#L291) | Records the start offset of the video: the time code of the current picture less the stream's start time |
| `func_001840A8` | `main` 001840A8 | 157 | [draft](../../libraries/sony/not_identified/func_002B8260_f2.c#L23) | Called by func\_00184320. Calls strcmp, strlen, func\_00182B88 |

Made by `tools/todo.py`.
