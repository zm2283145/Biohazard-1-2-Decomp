# Rooms

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **rooms**

**This folder:** Rooms: collision, objects, lighting, door slot motion, enemy sets walking between rooms, room sound tasks.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [collision/](collision) | Floor heights, walls and triangles of the room | 21 |
| [lights/](lights) | The room's lighting and fog | 53 |
| [objects/](objects) | Objects in the room, the grid they stand on, and pushing them | 140 |

## Files here

### [ask_and_answer_jobs_f2.c](ask_and_answer_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_IsSet` | Whether event flag n is set |
| `Job_AskWhenTwoFlagsAreUp` | Asks once event flag 35 and one of two more are set; before that it only says that nothing happens |
| `Job_AskWhenFlag35IsUp` | Asks once event flag 35 is set; before that it shows line 37 |
| `Job_AskWhenFlag35IsUpB` | Asks once event flag 35 is set; before that it shows line 27 |
| `Job_AskWhenFlag35IsUpC` | Asks once event flag 35 is set; before that it shows line 12 |
| `Job_AskThenTryToOpen` | Asks, then waits a second and sets its flag, or only says no while flag 4 of the player is not set |
| `Job_AskThenSetFlagWithSound` | Asks, and for yes sets its flag with a sound |
| `Job_OfferOneOfFourItems` | Asks whether to use the first of four items that the character has and that was not used yet, uses it up and sets its flag |
| `Job_OfferItemLeftAtSpot` | Asks whether to use an item that our character left at a spot, uses it up and sets a flag |

### [ask_to_use_item_jobs_f2.c](ask_to_use_item_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_IsSet` | Whether event flag n is set |
| `Job_AskToUseItemHere` | Asks a player who has item 0x2D1E whether to use it here, and for a yes uses it up and sets its flags; one without it is told what is missing |
| `Job_AskThenSetFlag` | Asks the player in front of a camera, and for a yes sets its event flag with a sound |

### [blink_lamp_job_f2.c](blink_lamp_job_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Job_BlinkLampForCharacter` | When its flag is set, lets a lamp of the room come on, go dim and come on again, with a sound and a word from the character |

### [bone_tree_setup_f2.c](bone_tree_setup_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `init_bone_tree_mode2` | Builds a bone tree from skeleton `skel` by calling Bone_InitTree with mode 2 (its third argument, which it does not use, is 0) |
| `init_bone_tree_mode1` | Builds a bone tree from skeleton `skel` by calling Bone_InitTree with mode 1; the caller's third argument goes on unchanged (Bone_InitTree does not use it) |

### [climb_and_press_jobs_f2.c](climb_and_press_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Job_RunClimb` | Has the player climb at a zone that no one else has claimed: he goes to the spot, climbs, and the zone's flag is set |
| `Job_RunPressAlong` | Shows lines one after another, with a sound for each, and waits for the button after every one; then it sets its flag |
| `Job_AskToResetSetCounter` | Shows how many are left of what an enemy set counts and asks whether to count one off |

### [climb_and_press_jobs_port2_f2.c](climb_and_press_jobs_port2_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Job_RunClimb` |  |
| `Job_RunPressAlong` |  |
| `Job_AskToResetSetCounter` |  |
| `Job_RunStandAtSpot` | Has the player stand at a zone that no one else has claimed; Mark says no, as he is too big for it |

### [door_damage_and_zone_test_f2.c](door_damage_and_zone_test_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Flags_HasBit` | Whether a bit of a word is set |
| `Door_TakeDamage` | Takes damage off a door, or off one of the other things that can break: a door that is through opens, with its effect, when it is in the room that is shown |
| `Zone_ContainsCharacter` | Whether a zone has a point in it for this character: each kind of zone has a test of its own, such as whom it is for, whether its door is closed, or what is ... |
| `Zone_GetCentre` | Where the lines between the opposite corners of a zone cross, at the zone's height |

### [door_init_slot_program.c](door_init_slot_program.c)

| Function | What it does |
|---|---|
| `Npc_SendRouteArrivePacket` | Samples an enemy set's arrival point, sends packet 0x3A to other players, and refreshes its active enemy |
| `start_door_slot_program_from_zone` | Chooses a room door slot's program sequence from its door zone, binds its pose, and primes step 1 |

### [door_slide_along_z_f2.c](door_slide_along_z_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `task_slide_door_slot_along_z` | Slides a door along its own way ahead by its keys, with its sounds, leaves it where it ends, and frees itself |

### [door_slot_motion_f1.c](door_slot_motion_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `start_door_slot_program_for_character` | Claims the slot of the door model for the character going through it and starts the program the character's door action asks for |
| `func_00683D40` | Does nothing in File 1; File 2 starts the program of the door's slot from the same place |
| `task_slide_door_slot_along_z` | Slides the door's model along its own z by the curve of the character's motion group, asking for the curve's sounds as the frames pass; at the end the task ... |
| `task_swing_door_slot` | Swings the door's model about the vertical axis by the curve of the character's motion group, asking for the curve's sounds as the frames pass |
| `set_door_slot_pose_from_first_key` | Sets a door slot's pose from the first segment of its curve at the slot's time, without stepping the slot: the model slot's matrix is turned, slid or lifted by ... |
| `task_slide_door_slot_in_two_moves` | Slides the door's model along x by a keyframed curve (the second pair of the move lists), tells the task that started it when each part is done, and lets go of ... |

### [door_slot_motion_f2.c](door_slot_motion_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `start_door_slide_along_z_task` | For a player (type 0), starts the task that slides door model `model` along its own z; `set` picks the curve |
| `Offset` | Sets a door slot's pose from the first segment of its curve at the slot's time, without stepping the slot: the model slot's matrix is turned, slid or lifted by ... |
| `set_door_slot_pose_from_first_key` |  |
| `task_swing_door_slot` | Swings the door's model about the vertical axis by the curve of the character's motion group, asking for the curve's sounds as the frames pass |

### [door_spawn_splinters_f2.c](door_spawn_splinters_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Door_SpawnSplinters` | Lets ten splinters fly from a door that is hit, spread over its face, and a puff of dust with them |

### [enemy_action_dispatch_f2.c](enemy_action_dispatch_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `run_enemy_action_handler` | Runs the handler for an enemy's action and passes its event on; an enemy that has been hit goes to action 2 first when this machine owns the room |
| `tick_enemy_wait_step` | Counts down an enemy's wait step |

### [enemy_route_timers.c](enemy_route_timers.c)

### [enemy_set_route_steps_f2.c](enemy_set_route_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Room_FindRouteStep` | The next room on the way from one room to another in the scenario's routes, with the steps left and the door |
| `EnemySet_StartOnFixedRoute` | Starts an enemy set on the fixed route D_00753180: finds its room there and picks its first and last point; off the route when the room is not on it |

### [enemy_set_routes_f1.c](enemy_set_routes_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `run_hellfire_enemy_set_operation` | While the gate byte is 0, mode 0 chooses the enemy set's interaction step and mode 1 runs its route step; returns the step's result, or 0 |
| `get_enemy_type_route_value` | Returns the value that goes with an enemy type when it goes through a door (60 for most types) |
| `start_enemy_set_route` | Puts an enemy set on its route: finds its room in the route, moves it to the room's respawn point and on to the nearest route point and a jittered end point, ... |
| `poll_enemy_set_door_gate` | The gate of an enemy set walking along a route to room `to`: counts its wait down |
| `poll_enemy_set_two_way_door` | Checks that the route has a door to the target room in both directions |

### [enemy_set_routes_f2.c](enemy_set_routes_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EnemySet_MoveToRoomOnline` | Puts an enemy set in `room`. Only in an online session (submode 1 or 2) and for a set that is not scripted: it takes a route point for the move from its old ... |
| `search_room_route` | Searches the scenario's route graph depth first from room `from` to room `to`; D_0070E650 holds the rooms on the way, so none is entered twice |
| `get_enemy_type_route_value` | Returns the value that goes with an enemy type when it goes through a door (60 for most types) |
| `start_enemy_set_route` | Puts an enemy set on its route: finds its room in the route, moves it to the room's respawn point and on to the nearest route point and a jittered end point, ... |
| `poll_enemy_set_door_gate` | The gate of an enemy set walking along a route to room `to`: counts its wait down |
| `run_underbelly_enemy_set_operation` | The enemy set operation of Underbelly (scenario 10): for step 0 it starts the set's route the usual way (variant 0) or through func_006B2460 (variant 1) and ... |
| `run_desperate_times_enemy_set_operation` | The enemy set operation of Desperate Times (scenario 15): for step 0 it starts the set's route the usual way (variant 0) or through func_006B2460 (variant 1), ... |
| `func_006B2B60` | The gate of an enemy set at a two-way door to room `to`: 0 when the route has no door either way; when its wait has run out, reloads the wait and puts the ... |

### [enemy_set_routes_port_f2.c](enemy_set_routes_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EnemySet_MoveToRoomOnline` |  |
| `search_room_route` |  |
| `get_enemy_type_route_value` |  |
| `start_enemy_set_route` |  |
| `poll_enemy_set_door_gate` |  |
| `func_006B2B60` |  |
| `run_underbelly_enemy_set_operation` |  |
| `run_desperate_times_enemy_set_operation` |  |
| `Flags_HasBit` | !! Flags_HasBit |
| `Door_DamageAndTellOthers` | Damages a door when we play together, a fifth as much while it burns, and tells the others |

### [enemy_set_routes_port2_f2.c](enemy_set_routes_port2_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EnemySet_MoveToRoomOnline` |  |
| `search_room_route` |  |
| `get_enemy_type_route_value` |  |
| `start_enemy_set_route` |  |
| `poll_enemy_set_door_gate` |  |
| `func_006B2B60` |  |
| `run_underbelly_enemy_set_operation` |  |
| `run_desperate_times_enemy_set_operation` |  |
| `Flags_HasBit` | !! Flags_HasBit |
| `Door_DamageAndTellOthers` |  |
| `EnemySet_RunRouteSteps` | Moves a set of enemies along its route: it waits at each point, passes doors and breaks those that are shut, and when it has died or was left behind it comes ... |

### [five_splashes_job_f2.c](five_splashes_job_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Job_MakeFiveSplashes` | Makes a splash with its mark on the floor at each of up to five spots, and ends |

### [guide_and_count_jobs_f2.c](guide_and_count_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_IsSet` | Whether event flag n is set |
| `IsWorldFlagUp` | Whether flag n of all the world's flags is set |
| `OwnRow` | Which row of a table by player is ours: our number alone, 0 when we play together |
| `Job_CheckGuideStep` | Whether step `step` of what the players are guided through is done: an item, a partner, a flag or the zombies |
| `Job_WatchDoorDamage` | Watches the health of a door: makes a sound and an effect at each blow, sets a flag at half of it and another when it breaks |
| `Job_FlagPlayersLowInRooms` | Sets the flag of player 1 or 2 when he is below 30 units in one of three rooms, and ends when both are set |
| `EnemySets_CountListed` | Counts the enemy sets of the kinds that count: `all` of them and those that are `gone`. Returns 1 while one is alive |
| `Job_SetFlagsWhenListedGone` | Sets as many flags as there are players, and one more when no enemy that counts is left |
| `Job_CountTimeLeft` | Works out how many frames of the half hour are left and keeps them; the last three minutes set a flag |
| `Job_EnableZonesOfRoom` | Turns on zones of this room, one of each eight by chance, by the difficulty |
| `Task_StartRoomSounds` | Starts the sounds that go with the room, then ends |
| `Job_WalkThroughList` | Goes through the list that its argument names, and does nothing with it |
| `Job_SpawnEffectOnRoomPlayers` | Makes effect 0x1F at the head of every player who is in the room |

### [lock_puzzle_jobs_f2.c](lock_puzzle_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_IsSet` | Whether event flag n is set |
| `Job_RunThreeDigitLock` | A lock with three digits: asks, lets the player set them, and sets a flag when they are those of the counter |
| `Job_RunFourDigitLockB` | A lock with four digits: one of 16 codes, by chance, is right |
| `Job_RunLetterLock` | A lock with four signs, digits or letters: one of 16 codes, by chance, is right |
| `Job_RunSignLock` | A lock with four letters, or four digits: one of 16 codes, by chance, is right |

### [model_curve_while_room_f2.c](model_curve_while_room_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ModelTask_MoveByCurvesHere` | Moves a model of the room by the ten curves of its row in the room's file (three angles, a place and a sound), and puts it back where that is asked for |

### [model_keys_f1.c](model_keys_f1.c)

**File 1 only.**

### [model_keys_f2.c](model_keys_f2.c)

**File 2 only.**

### [pick_music_for_enemy_set_job_f2.c](pick_music_for_enemy_set_job_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Job_PickMusicForEnemySet` | Changes the music while a set of enemies is about, and back when they are gone |

### [plate_puzzle_job_f2.c](plate_puzzle_job_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_IsSet` | Whether event flag n is set |
| `Job_RunPlatePuzzle` | Lets the player move plates to the one free place, along the ways that a table allows, until each is in its own |

### [player_zone_actions_f2.c](player_zone_actions_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `handle_zone_action_phase` | One step of a character's action that looks for zone actions |
| `check_player_zones_and_idle` | For a player (type 0), runs the zone and idle checks; returns 1 when they start an action |

### [push_zone.c](push_zone.c)

| Function | What it does |
|---|---|
| `Count_PushContact` | Counts frames facing a pushable object from its push side |
| `Zone_MarkTouchingCharacter` | Asks the character in the zone to push its object unless already pushing that one |
| `Char_TurnToGridExitSide` | Faces the character toward a free side of the object and requests the second push action |

### [question_and_hold_camera_jobs_f2.c](question_and_hold_camera_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_IsSet` | Whether event flag n is set |
| `Job_AskThenShowTwoCameras` | Asks the player; for a yes sets a flag, shows a camera for a second and another for two |
| `Job_HoldPlayerWithCamera` | Keeps the player where it is for a second with a camera of the room on, and a prompt until its flag is set |

### [raise_model_job_f2.c](raise_model_job_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Job_RaiseModelAsEventRuns` | Raises a model of the room in front of a camera while the player is held; at once when its event was over before |

### [room_camera_and_door_jobs_f2.c](room_camera_and_door_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Job_HoldCameraFlag26` | Once flag 0x04000000 is set, the job holds the camera it names, then shows its line for 110 frames |
| `Job_HoldCameraFlag27` | Once flag 0x08000000 is set, the job holds the camera it names, then shows its line for 110 frames |
| `Job_HoldCameraFlag29` | Once flag 0x20000000 is set, the job holds the camera it names, then shows its line for 140 frames |
| `Task_LightFollowPlayer` | Points the room's light the way a player faces, or against it; off, it gives the room's light back and ends |
| `Door_MendAndMoveSwitch` | Mends door n of the room we are in and moves its switch to where the room's door bits say |
| `Effect_StartFiveFlares` | Starts five flares for an owner at a place: effect 0x15 at a place of kind 4, else 0x14 |
| `Char_StepLeaveGame` | Motion kind 0xA0: a character that is out of the game |

### [room_door_and_choice_jobs_f2.c](room_door_and_choice_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_IsSet` | Whether event flag n is set |
| `Job_ShowDoorDamage` | Shows a door being damaged: fragments and a sound at each blow, by the room, and its flag once it is broken |
| `Job_AskToSetFlag` | Asks the player and sets a flag with a sound for a yes |
| `Job_AskAndClaim` | Asks the player, and for a yes claims the thing: its flag is set, or a line says that someone else has it |
| `Job_AskWithCamera` | Asks the player with a camera of the room on, and sets a flag with a sound for a yes |
| `Job_ShowCameraUntilFlag` | Shows a camera and a prompt for a second, the player still |
| `Room_TurnModelByFlag` | Turns a model of the room one way while a flag is set and back when it is not, over 10 frames, with a sound |

### [room_flag_and_claim_jobs_f2.c](room_flag_and_claim_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_Test` | Whether event flag n is set |
| `Bank_SetFlag` | Sets flag n of a bank |
| `Job_RollThreeDigitCode` | Rolls a code of three digits, all different and none 0, and sets the scenario's flags 0x50 to 0x59 for its digits |
| `Job_RollFlagByDifficulty` | Sets one of the job's flags by chance, the first one less often when difficulty byte 0x47C8E0 is not 2, then two more |
| `Job_HoldCameraForTime` | Holds a camera of the room for so many frames, the player still; a player who is out ends it |
| `Job_SwapRoomModels` | Hides the room's model 3 and shows model 4, which rises; 8 frames later the scenario's job starts |
| `Job_ClaimSpot` | Claims a spot for our player and sets a flag when it is given; ends when the player is busy or another one has it |
| `Job_EndPlayerByScript` | Once per number: ends a player's part as the script says, by no health left, a full virus gauge or a flag of the player |

### [room_jobs_f2.c](room_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Job_StartCallbackAndRelease` | Starts the task that runs func_0070AE60, with the picture the job names, then ends the job and lets our player go on (reaction 0) |
| `Job_RunClaimSteps` | Runs the handler of the job's step; when its player has flag 0x04000000 or is in motion kind 0x16 or 0x3B, the thing it claimed is given back and it goes to ... |
| `Job_ShowObtainedFile` | Shows the file our player has just found and marks it found: the player waits (reaction 5), then goes on |
| `Job_RollSoundAndFlag` | One chance in args[4]: sets the job's player flag and plays its sound at its place |
| `Job_StartThreeEffects` | Calls Shot_CreateAt with effect 5 at three set places, then ends the job |
| `RoomPart_TurnByTimer` | Turns a part of the room about the upright axis by its timer, and leaves it where the room has it |
| `Job_SendToListedSpot` | Gives the character the place and heading that the list has for this scenario and the job's number, and has it walk there (reaction 0x18) |
| `Job_RunFirstUnsetStep` | Runs the first of ten steps whose event flag is not set yet, and sets the flag once Job_CheckGuideStep says it is done |

### [room_lock_and_prompt_jobs_f2.c](room_lock_and_prompt_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_IsSet` | Whether event flag n is set |
| `CodeMenu_TakeInput` | Takes the input of a code of four digits: up and down change a digit from 0 to max, left and right choose one, the action button goes on and the back button ... |
| `Job_RunFourDigitLock` | Runs a lock of four digits: the right code sets a flag of the scenario with a sound and a line |
| `Job_FlickerModelByFlag` | Makes a model of the room flicker with a sound every 20 frames while a flag is set |
| `Job_ShowTwoCamerasAndPrompt` | Once a flag is set, shows one camera for 40 frames, then the fourth with a prompt |
| `Job_ShowCameraAndPrompt` | Shows a camera and a prompt for a second, the player still |
| `Job_ShowCameraAndPromptB` | Job_ShowCameraAndPrompt that a second player's state ends as well |
| `Job_RollOneOfThree` | Rolls which of up to three things happens and sets its flag |
| `Job_KeepDoorWhole` | Keeps a door's health at 1000 and shakes its model at each blow, until the scenario's flag breaks it |
| `Job_UseItemAtSpot` | Uses an item at a spot: the player who claims it loses the item and sets the flags |
| `Job_FlagActionInZone` | Sets a flag when a player does action 0x2C in a zone, for 90 frames each; it clears another flag as long |
| `CodeInput_EditDigits` |  |

### [room_model_and_choice_jobs_f2.c](room_model_and_choice_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_IsSet` | Whether event flag n is set |
| `Job_ShowDoorBlows` | Shows the blows a door takes: a sound and dust at each one, others when it breaks, and then its flag |
| `Job_ShowDoorBlowsB` | Job_ShowDoorBlows for doors with a table of their own for the dust |
| `Job_RaiseModelWithPrompt` | Shows a camera and a prompt, raises a model of the room and waits a second |
| `Job_RaiseModelWithCamera` | Shows a camera for a second while a model of the room rises, then sets a flag of the player |
| `Job_TurnTwoModelsUntilRoll` | Turns two models of the room a step each time a flag of the scenario comes, until the number it rolled is reached; then sets its event flag |
| `Job_ShowCameraWithTwoSounds` | Shows a camera with two sounds, 20 frames apart, and three seconds later a prompt |
| `Job_ShowCameraForASecond` | Shows a camera for a second, with a prompt until its flag is set |
| `Job_AskWithCameraOnce` | Asks the player with a camera of the room on, and for a yes sets a flag that was not set, with a sound |
| `Job_AskWithCameraAndLine` | Asks the player with a camera of the room on, and for a yes sets two flags of the player, with a line or a sound |

### [room_step_variant_eactor.c](room_step_variant_eactor.c)

| Function | What it does |
|---|---|
| `Room_StepVariantEActor` | Runs a crow/variant-E enemy's per-frame hit, floor-height, action table, displacement, and sync steps |

### [room_switch_tables_f1.c](room_switch_tables_f1.c)

**File 1 only.**

### [room_switch_tables_f2.c](room_switch_tables_f2.c)

**File 2 only.**

### [room_timed_jobs_f2.c](room_timed_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_Test` | Whether event flag n is set |
| `Job_ShowFiveModelPairs` | Shows five pairs of the room's models again, a pair every 15 frames, then ends the job |
| `Job_PlayTwoChanceSounds` | Plays sound 0x68 or 0x69 by chance, twice, 32 frames apart, then sound 0x6A, and ends the job |
| `Job_AlternateTwoSounds` | Plays sounds 0x6D and 0x6E by turns, 150 and 900 frames apart |
| `Job_SendPlayerThroughDoor` | After 150 frames with the camera held, sends our player through the room's door 0 to the place the job names |
| `Job_RepeatEffectWhileFlags` | While the job's event flag and world flag are both set, starts effect 6 at our player every args[2] frames; ends when no effect can be made |
| `Job_SetFlagIfPlayerInZone` | Sets the job's flag when a player in action 1, step 0x2C stands in the zone of kind 0xC with the job's number |

### [room_variant_schedule_f2.c](room_variant_schedule_f2.c)

**File 2 only.**

### [rooms.c](rooms.c)

| Function | What it does |
|---|---|
| `Nav_ReadNodes` | Takes the nodes in f into nodes (and the n by n matrix after them into mat); returns how many there are |
| `Nav_SetUp` | Sets the room's nodes up from f |
| `Nav_GetCount` | How many route nodes there are |
| `Nav_GetNodes` | The route nodes |
| `Nav_GetNextNode` | The next node on the way from node from to node to (0xFF: none) |
| `Nav_GetNodePos` | Node i's spot into out |
| `count_distinct_signed_neighbor_indices` | How many different neighbours node n has |
| `Nav_NearestNode` | The node nearest pos |
| `flGetHierarchySI` | The node nearest pos among those of one group |
| `Bone_InitTree` | The node nearest pos (in group, unless negative; the name Bone_InitTree is wrong, see bones.c) |
| `Nav_NeighbourToward` | A neighbour of the node nearest pos to walk to (in group if not negative, within 45 degrees either side of ang if one is; at random, rather not back to node ... |
| `Nav_RandomNeighbour` | A neighbour of the node nearest pos to walk to, at random (rather not back to node from unless a random 0-3 is under limit); its spot into out (or pos itself ... |
| `Nav_NextPoint` | The next point on the way from b to a (through the room's nodes): the next node's spot, or a itself; the next node (-1 none) |
| `resolve_actor_route_goal` | As Nav_NextPoint for o (an object, its spot at +0x38): a itself if o can see it from the same node, and the node o is at if it can see the next one |
| `resolve_actor_route_goal_with_trace` | resolve_actor_route_goal without its unused argument |

### [rooms_2.c](rooms_2.c)

| Function | What it does |
|---|---|
| `choose_record_interaction_substate_or_prepare_route_relocation` | Picks the next step (o's byte 0x18) for an enemy set entry that is not enabled (8), marked by bits 1 and 2 of 0x45 (0x14 to 0x16) or free to walk (its route is ... |
| `func_005A1250` | Returns 0 |
| `publish_fixed_scenario_spawn_xyz_when_record_gate_is_set` | Writes the scenario's fixed position for an enemy set entry (by its byte 0x34) into it when the entry is enabled (byte 0x2E), and marks in w whether it did; ... |
| `publish_fixed_scenario_spawn_xyz_once_when_work_substate_zero` | The same, but only the first time the entry is enabled, and without clearing the mark |
| `route_variant_e_motion_specific_callback_parameters_candidate` | For two motions, sets the collision flag and descriptor update the actor needs, using values that depend on its action |
| `initialize_and_relocate_collision_grid` | Sets up the first grid from the room's file: copies its header, empties the objects' triangles and turns the cells' offsets into pointers |
| `initialize_and_relocate_floor_grid_b` | Sets up the second grid the same way, without emptying the objects' triangles |
| `lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate` | Looks up one 0x14-byte entry in the room's enemy respawn point file (.epp): the table is rows of (room, variant, offset) ending at 0xFF |
| `route_two_item_record_types_to_b6_or_b8_actor_command_candidate` |  |
| `start_switch_anim_c` | Starts the animation of switch n (from 0xC, by its zone's direction; 0x18 or 0x19 for types 1 and 3) |
| `start_switch_anim_1d` | Starts the animation of switch n (from 0x1D, by its zone's direction; 0x21 or 0x22 for types 1 and 3) |
| `request_position_sound_with_scenario_slot_byte_or_event_half_candidate` | Plays a sound at a position: its number is the scenario's byte for the slot, with the extra bits added |
| `clear_record_route_cursor_and_publish_ff_candidate` | Takes an enemy set off its route and tells the other players |
| `initialize_record_route_from_integer_xyz` | Starts an enemy set on its route: finds its room in the route, picks its first point and publishes its position |
| `service_record_route_substates_waits_point_progress_and_pose_transitions` |  |
| `advance_record_route_work_phase_and_select_next_segment_candidate` |  |

### [rooms_3.c](rooms_3.c)

| Function | What it does |
|---|---|
| `prepare_route_cursor` | Sets an entry's route cursor: the route point of its room nearest to its position, an end point sampled near it, and the wait (the halfword at 0x3C, in seconds) |
| `admit_route_node_progress_from_numeric_node_and_scenario_flag_mask` | Whether an enemy's way past node n is open: node 2 always, nodes 1, 5, 0xB and 0xD by an event flag each |
| `publish_next_route_node_transition_after_edge_lookup_and_optional_resampling` | Sends an enemy set into room to: finds the door, picks the points to enter by and tells the others |
| `wait_for_route_edge_then_transition_or_return_blocked_with_type_wait` | When its wait is over, sends an enemy set into room to and returns 1, or waits again and returns -1 while the door's bit in word 0 or 3 of the room's flags is ... |
| `service_bidirectional_route_edge_auxiliary_updates_before_node_transition` | An enemy set held up by a door: each time its wait is over it applies its type's value to both sides of the door, and it goes through once the door's bits in ... |
| `dispatch_actor_resource_operation_by_family_and_mode_candidate` | Runs the route work of an enemy set by its kind: mode 0 starts it, mode 1 moves it on |
| `func_00602160` |  |
| `Offset` | Runs switch i's animation: its matrix is its model's, turned or moved by the keyframed value as its kind (unkA) says, once or twice a frame (gOptions.unkC) |
| `tick_scene_slot_matrix_curve_and_scheduled_position_sound_candidate` |  |
| `choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate` | Sets switch n up as its zone (kind 0 or 2) says, in state 1: its animation by type, its model and first key |
| `commit_admitted_scene_program_terminal_first_segment_matrix_candidate` | Starts switch n (when the room has it) as its zone says |
| `restart_current_scene_program_curve_group_at_existing_cursor_candidate` |  |
| `restart_scene_slot_curve_from_direct_remap_selector_candidate` |  |

### [rooms_4.c](rooms_4.c)

| Function | What it does |
|---|---|
| `lookup_record_route_sequence_for_type_bank_and_selector_candidate` | Returns the route list of an enemy slot's type and room for the current scenario, or NULL when there is none |
| `find_signed_byte` | Returns the position of a room in a list that ends at a negative value, or -1 when it is not in it |
| `build_previous_current_next_route_node` | The rooms either side of `at` in ring (out[0] before, out[2] after, out[1] o's own 0x22), with wrap-around and 0 meaning o's own |
| `seed_record_route_work_timer` | Sets t's countdown (unk12) to ten times the slot's unk3C, or 150 when that is not positive |
| `read_record_type_route_wait_parameter_candidate` | The slot's type's entry in D_006FD620 |
| `test_record_byte44_equals_one` | Whether the slot's unk44 is 1 |
| `initialize_record_route_work` | Places t from record e: its unk10 and unk16 from the record's position and v (Route_FindNearestLinkPoint, ... |
| `initialize_record_route_work_phase_from_flags_candidate` | Sets t's unk18 from record e: 8 when its unk2E is 0; 0x14 or 0x15 (by test_record_byte44_equals_one) with bit 0 of unk45, 0x16 with bit 1; otherwise 10 when ... |
| `advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate` | Steps e's unk40 through list; back to 0 at a negative entry |
| `test_record_route_flag` | Whether record e has bit 0 of unk45, unk44 at 1 and its set's timer off (0xFF) |

### [rooms_5.c](rooms_5.c)

| Function | What it does |
|---|---|
| `lookup_direct_or_recursive_route_neighbor_and_edge_candidate` | The next room on the way from room `from` to `to` (scenario table D_006D8EB0): a direct link (3-byte entries, -1 ends) gives its door in \*next; else a search ... |
| `search_room_route` | Depth-first search of the scenario's route graph from room `from` to `to`: D_0070E650 holds the rooms on the way, so a room already on it is not entered again |
| `find_route_graph_node_list_by_signed_id_candidate` | The byte after the first byte of the first string in list (NULL ends it) that starts with v; NULL when none does |
| `test_scene_route_node_edges_for_signed_byte_neighbor_candidate` | Whether the node list of from (in the scenario's route table) names the neighbour id |
| `Coll_CellQuarter` | Which quarter of its grid-0 cell p is in: +1 in the far half along x, +2 along z |
| `Coll_IsOverGrid0` | Whether p is over grid 0 |

### [rooms_6_f1.c](rooms_6_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Record_AdvanceWorkTimer` | Counts a record's timer up and, once it passes its limit in seconds, sets the class's event flag and deactivates the record |

### [rooms_7.c](rooms_7.c)

| Function | What it does |
|---|---|
| `reset_runtime_route_point_records_and_count_candidate` | Clears the 32 route point records, marks each one's link as unset and resets the count |

### [scenario_callbacks_f1.c](scenario_callbacks_f1.c)

**File 1 only.**

### [scenario_callbacks_f2.c](scenario_callbacks_f2.c)

**File 2 only.**

### [scenario_flag_jobs_f2.c](scenario_flag_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_IsSetU` | Whether event flag n is set |
| `Job_TurnToNextFlag` | Finds which flag of a row has changed, or turns to the next one when it is time, and starts what belongs to it |
| `Job_AskThenToggleFlag` | Asks whether to throw a switch, with a camera of the room, and turns its event flag on or off |
| `ModelTask_SwingByKeys` | Swings a model of the room by a table of keys, with a sound as it starts |

### [scenario_room_tasks_f1.c](scenario_room_tasks_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `advance_enemy_set_route` | Sets an enemy set up for its next walk along its route, toward room `to`: steps the route cursor, picks the route points to walk to (the first, then a jittered ... |
| `below_freezing_play_yaw_limit_sound` | Follows the model of the kind this job's variant names; when its yaw passes the variant's threshold (one way, then the other) requests a sound and waits ten ... |
| `below_freezing_play_ambient_sound` | Every 30 frames plays one of two sounds at a fixed position |
| `below_freezing_play_kind16_sound` | Follows the first model of kind 16: every 20 frames that its first parameter is not positive, requests sound 0x44 at the model's position (its anchor matrix ... |
| `below_freezing_play_low_param_sound` | Follows the model of the kind this job's variant names and requests one of two sounds from it when either of its second and third parameters is at or below the ... |
| `below_freezing_play_flag_sounds` | Task step: plays sound 0x49 when event flag 0x40000 is set; otherwise, for variant 1, reserves room sound 0x47 at a fixed spot |
| `below_freezing_play_fixed_sound` | Task step: plays sound 8 of bank 1 at a fixed position and ends the task |
| `below_freezing_reserve_side_sound` | Reserves a room sound record at the fixed spot of the side the job's variant names (0 or 1), with that side's sound number, and ends the task |
| `below_freezing_wait_for_event_sound` | Task step: waits for flag 0x100000 and then plays sound 0x20 of bank 1 and ends the task |
| `hive_play_height_sound` | Follows the model of the kind this job's variant names and requests one of two sounds from it: for variant 0 when its third parameter sits between the small ... |
| `hive_play_ambient_sound` | Every 30 frames plays one of two sounds at a second fixed position |

### [scenario_room_tasks_f2.c](scenario_room_tasks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `set_room_offset_from_camera` | Puts the room at the x and z offset its current camera needs, taken from a table by the camera's kind; a camera of kind 12 or more has no entry, and the room ... |
| `advance_enemy_set_route` | Sets an enemy set up for its next walk along its route, toward room `to`: steps the route cursor, picks the route points to walk to (the first, then a jittered ... |
| `start_room_scenario_sound` | Task: in rooms 0x19, 0x1D, 0x1F and 0x20 hands that room's table to func_005AAE20, then frees its own task |

### [scenario_routes_f2.c](scenario_routes_f2.c)

**File 2 only.**

### [script_job_hooks_f2.c](script_job_hooks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `draw_choice_cursor` | Draws the cursor rectangle of a two-way choice (yes or no) once, on the left or the right choice; its width comes from a table indexed by the byte ... |
| `func_0057D6F0` | Sets `released` (a waiting enemy may start) of the first enemy set whose scene flag is `id` and whose group number is `variant` to `value` |
| `hold_flag_job_while_character_flagged` | Job: while the character has flag 0x40 set in `flags`, the global byte D_0048BF50 is 0 and (for a partner) the character is in the room the game goes to next, ... |

### [switched_lamps_jobs_f2.c](switched_lamps_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ModelTask_MoveWhenSwitched` | Moves or turns a model of the room by its keys each time its job is switched on, with a sound |
| `Job_SetLampPattern` | Picks one of four patterns, by the difficulty, and sets the flags of its lamps for step `k`; alone, also the variants of the rooms it changes |
| `Job_RunSwitchedLamps` | Makes the tasks of nine models, shows the lamps whose flags are set, and breaks those that are on when its flag comes |

### [table_copy.c](table_copy.c)

| Function | What it does |
|---|---|
| `RoomData_CopyThreeTables` | Copies the room block as one piece, then points at the three tables in the copy |

### [task_step_model_by_two_curves_f2.c](task_step_model_by_two_curves_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `add_height` | Adds a rise to a height |
| `Task_StepModelByTwoCurves` | Moves a part of the room along two curves, one across and one up, in the direction the part faces; at the end it writes the part back and frees the task |

### [turn_two_and_move_job_f2.c](turn_two_and_move_job_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Job_ShowModelsTurnAndMove` | Shows two models turn, and then a third one move, through two cameras; the player is held for as long |

### [variant_yaw_tables_f1.c](variant_yaw_tables_f1.c)

**File 1 only.**

### [variant_yaw_tables_f2.c](variant_yaw_tables_f2.c)

**File 2 only.**

### [zone_flag_and_reaction_f2.c](zone_flag_and_reaction_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zone_SetFlagOnEntry` |  |
| `Zone_StartReactionOnTouch` |  |
| `Zone_ShowMessageOnEntryF2` | Shows the zone's line when a player comes in: one of two by a flag, the character's own, or the next one each time |

### [zone_is_for_character_f2.c](zone_is_for_character_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zone_IsForCharacter` | Whether a zone is for this character: by who runs it, its number or its set |

### [zone_start_walk_through_f2.c](zone_start_walk_through_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zone_StartWalkThrough` | Lets the one who stepped in walk on through the way out: the door, the place to go to and the heading |

### [zone_trigger_f2.c](zone_trigger_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zone_Trigger` | Looks for the zones of the room that someone standing at a place sets off in the given way, and starts the first in order of them |

Made by `tools/signs.py`.
