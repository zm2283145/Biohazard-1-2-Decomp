# Player

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **player**

**This folder:** The players' characters: moving, getting hurt, struggling free, pushing things.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [commands/](commands) | Starting, refusing and cancelling a character's actions | 81 |
| [hurt/](hurt) | Falling, getting up, being shoved and dying | 36 |
| [motion_events/](motion_events) | Sounds, attacks and effects that go with each character motion | 89 |
| [movement/](movement) | Standing, walking, running, turning and aiming from the controls | 84 |
| [push_and_scripted/](push_and_scripted) | Pushing objects, holding and releasing others, scripted walking | 109 |
| [struggle/](struggle) | Breaking free of a grab (button mashing) | 42 |

## Files here

### [action_tables_f1.c](action_tables_f1.c)

**File 1 only.**

### [action_tables_f2.c](action_tables_f2.c)

**File 2 only.**

### [actor_start_motion_track_f2.c](actor_start_motion_track_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Actor_StartTrackOfBank` | Starts motion `id` of a set on one track, in the first or the second set of tracks: its length, where it starts over, and its first pose |

### [aim_action_checks_f2.c](aim_action_checks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Strike_GetEndFrame` | The frame up to which a new press goes on with the blow |
| `Char_CheckNextBlow` | While it strikes: a press at the right time goes on with the next blow, one too early or too late spoils it |
| `Char_CheckAimStep` | Runs the check that goes with the step of action 2 |

### [aim_and_strike_checks_f2.c](aim_and_strike_checks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `start_step` | Starts a step of an action |
| `Char_CheckReadyWeapon` | From a weapon held ready: an automatic one (flag 8) is lowered when its button is let go or it is empty; else what the weapon does next |
| `Char_CheckAimTurnLeft` | While aiming and turning left: fire, step, aim at another target, reload while moving, or stop turning |
| `Char_CheckAimTurnRight` | Char_CheckAimTurnLeft for turning right |
| `Char_CheckNextStrike` | After a strike: the button pressed in time makes the next one follow, pressed at another time spoils it |
| `item_held` | Whether the room's item list still has an item |
| `check_hand_item` | Puts away an item in hand that is gone, and looks up which weapon the character holds |
| `aim_at_target` | !! aim_at_target |
| `raise_gun` | !! raise_gun |
| `Char_StepReadyWeapon` | The weapon is ready: what the character does next, by its buttons and what is near |
| `Char_CheckWalkWithWeapon` | Step 0x32, walking with the weapon drawn: what the character does next, by its buttons and what is near |

### [anim_channel_init_f1.c](anim_channel_init_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `initialize_actor_animation_channel_in_selected_node_bank_candidate` | Starts motion (a number in motion set `set`) on layer of o's first (which 0) or second model from frame start: clears the layer, sets its length and loop frame ... |

### [char_action_steps_f2.c](char_action_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `stand_again` | Lets the character stand again, its motion blended in over so many frames |
| `Char_StepHitTurned` | Motion kind 0x90: hit, the character turns its back to who hit it and staggers |
| `Char_StepStunned` | Motion kind 0x45: stunned for a time, longer by the low bits of its fourth action byte, then it falls the way the top bit says |
| `Char_StepScriptedStand` | Motion kind 0x46: the character puts its item away and plays the motion of its group until something else starts |

### [char_align_action30to_goal.c](char_align_action30to_goal.c)

| Function | What it does |
|---|---|
| `Char_AlignAction30ToGoal` |  |
| `Char_WaitByGoalThenTurnAway` | Action 0x30 at a spot 10 in front of the goal: walks there (unless within 40), plays motion 0x2001 and slides back onto it over 20 frames (10 at half rate); ... |

### [char_apply_motion_ref_f2.c](char_apply_motion_ref_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_ApplyMotionRefToLayers` | Starts a motion on layer `slot` (0 the whole body, 1 the upper one, 0xFF both): its set, how far it carries the body's sphere, its events and the bones that ... |

### [char_bind_face_motion_slot.c](char_bind_face_motion_slot.c)

| Function | What it does |
|---|---|
| `Eff_StepFollowCurveSix` | Ramps a follow effect's opacity and y-scale over 300 frames while stepping two looped key curves |
| `Eff_StepFollowCurveSeven` | Ramps a follow effect's opacity and y-scale up to 1.5 over 400 frames while stepping two looped key curves |
| `Char_LoadFaceMotion` | Loads the face motion of a message scene's character: its face matrix file (hpNN.mat by character for a player, hnNN.mat by its model for anyone else) into the ... |
| `Char_BindFaceMotionSlot` |  |

### [char_checks_f2.c](char_checks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_GetSideOfRange` | Which side of the range ahead of t (width wide) the character is on: 0 inside it, 1 past its positive end, 0xFF past its negative end |
| `Char_StepStandingReady` | A character standing ready: a player first looks for something to do in its zones |

### [char_death_and_door_walk_f2.c](char_death_and_door_walk_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `stand_again` | Stands the character up again: action 1, step 0, with its standing motion |
| `start_step` | Starts a step of an action |
| `Char_RunDeathAction` | Runs action 4, dying or leaving the game: lets go of everything, notes it for the end screen, and runs its step |
| `Char_CheckTakeItemStep` | Step 0x24's check: turns by the stick and, on the button, takes the item; online it asks the server and waits for the answer |
| `Char_TakeIfNearer` | Whether p is nearer than `best` in the same room and fit for what is asked (`how`): then its distance becomes `best`. Returns p, or NULL. Runs when ... |

### [char_door_spot_steps_f2.c](char_door_spot_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `stand_again` | Stands the character up again: action 1, step 0, with its standing motion |
| `Char_GetBlendByCondition` | How long a motion is mixed in, by the condition |
| `Char_StepTurnRoundAtDoor` | Step 0x1D: goes to the door's spot and goes through two motions there, which turn it round; one of three pairs by `act[3]`. Runs as entry 29 of the table that ... |

### [char_enter_down_or_dead.c](char_enter_down_or_dead.c)

| Function | What it does |
|---|---|
| `Char_EnterDownOrDead` | Enters downed state (or action 4 death when idle) after clearing poison/bleed and setting the down timer |

### [char_falls_and_wall_steps_f2.c](char_falls_and_wall_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `start_step` | Starts a step of an action |
| `Char_EnterDownOrDead` |  |
| `actor_action_one_state56_align_mode0` |  |
| `Char_StartPickUpItem` | Starts picking an item up, by hand height or from another's hands |

### [char_find_door_pose_f2.c](char_find_door_pose_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `FindDoor` | The zone of a door by its number, and by the side for one with two |
| `Char_FindDoorPose` | Where someone has to stand to use a door, and which way to look |

### [char_fire_held_weapon_f2.c](char_fire_held_weapon_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_FireHeldWeapon` | Fires the held weapon: finds the muzzle, makes the shot, and the sound, flash and effect that go with it |

### [char_hang_on_enemy_f2.c](char_hang_on_enemy_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_PlaceOnHoldingEnemy` | Puts a character where the enemy that holds it carries it: on another part, and another way from it, for each player |

### [char_hits_bleeding_and_head_turn_f2.c](char_hits_bleeding_and_head_turn_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_GuardBlockFrontHit` | Mark in his guard: a hit from the front does a third of the damage and does not throw him, or does not move him at all |
| `Char_TakeHitByKind` | Applies hit kind `kind` to the character: health and virus from tables by difficulty, twice as much when rule bit 8 is set, and perhaps poison unless it ... |
| `Char_UpdateBleedPoison` | Updates bleeding, poison and what a room does to a character: they take health now and then, and poison ends by itself |
| `Char_TurnHead` | Turns the head bone by the angles, a step a frame, within limits that are wider upwards for character 5 (Alyssa) |
| `classify_actor_action_A2` | What a request for a new action does to steps 0xA2, 0xA3 and 0xAD: 3 it is refused, 1 it is taken, 0 it is about something else |

### [char_hold_fire_step_f2.c](char_hold_fire_step_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_StepHoldFire` | While a weapon of hold style 9 is fired: stops when it is empty or the button is let go, and sets an event flag when enemies of two types were close for long ... |

### [char_pick_near_enemy_f2.c](char_pick_near_enemy_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_GetMiddle` | Where an enemy's middle is: its part of that name, or its own place |
| `Char_PickEnemyInReach` | The nearest enemy within `range` that the character sees, near enough in height and to the front, and keeps its set; NULL when there is none |

### [char_place_at_door_f2.c](char_place_at_door_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_PlaceAtDoor` | Places a character at door `door` of the room, with the action that fits the door; `how` 5 is walking on through it |

### [char_place_hand_item_f2.c](char_place_hand_item_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_PlaceHandItem` | Places the item in the hand: at the hand's bone, with the turn and offset of the weapon and the character's size |

### [char_place_hanging_ends_f2.c](char_place_hanging_ends_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_PlaceFourHangingEnds` | Places the ends of four parts that hang from two bones, and keeps them out of the body |

### [char_push_checks_and_sync_f2.c](char_push_checks_and_sync_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `stand_again` | Stands the character up again: action 1, step 0, with its standing motion |
| `start_step` | Starts a step of an action |
| `Char_CheckPushAnswer` | While it waits to push a thing of the room: goes on once the others have answered that it may and the thing is free, or asks again and stands when they have not |
| `Char_CheckPushTogether` | While it holds a thing of the room: lets go with the button; waits for the others who hold it too, and then pushes or lets go by the thing's state |
| `actor_action_one_state24_request_wait_and_motion_candidate` |  |
| `Char_NeedsPeriodicSync` | Whether the others have to be told again and again where the character is: in the steps in which it moves by itself |
| `Char_PlaceInNewRoom` | Puts a character into the room that has been loaded: at its place when nobody else plays, else on with its step or back to standing |
| `Char_CheckPushWhileHolding` | What a character who holds an object does next: joins the one who pushes it already, begins to push, or lets go |
| `Char_CheckPushWhilePushing` | What a character who pushes does next: when two push, the one with the lower number leads; it lets go when the stick is let go, the object is stuck or the ... |

### [char_pushed_and_progress_f2.c](char_pushed_and_progress_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Player_StepBeingMoved` | Moves a player that another machine runs along to where that machine says it is |
| `Player_ResetProgressF2` | Starts a player's chances and virus over: the virus by character and difficulty when online, and what the scenario adds |

### [char_run_hurt_step_f2.c](char_run_hurt_step_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_RunHurtStep` | Runs the step of a character that was hit, by its action: struck, thrown, falling or dying |

### [char_send_update_f2.c](char_send_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_SendOwnUpdate` | Tells the others what our character does (kind 1), what it did with items (7), or what lies on the object it stands extern union { u8 _non_gp[16]; struct { u8 ... |

### [char_start_aim_pose_f2.c](char_start_aim_pose_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `StartAimTracks` | Starts the motions of the other end of the aim on both layers |
| `StartAimTrack` | Starts the motion of the other end of the aim on the upper layer |
| `Char_StartAimPose` | Starts the pose of the aim, on both layers, by how far up or down it is; step 1 is firing |
| `Char_StartAimPoseWhileWalking` | Starts the pose of the aim on the upper body alone, while the legs walk |

### [char_step_fall_to_death_f2.c](char_step_fall_to_death_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `add_speed` | Moves a place by a speed |
| `Char_StepFallToDeath` | Plays the motion of losing one's hold, then sinks the body faster and faster for two seconds, then is dead: drops what it carries and tells the others |

### [char_step_pass_door_f2.c](char_step_pass_door_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Id` | Returns its argument |
| `Char_StepPassDoor` | Steps to the door's spot, then plays the motion that takes it through, with the body moved by the motion |

### [char_step_scripted_offset.c](char_step_scripted_offset.c)

| Function | What it does |
|---|---|
| `OffsetValF32` | Preserves float expression evaluation order before accumulating into pos |
| `OffsetValS16` | Preserves short expression evaluation order before accumulating into rot |
| `Char_StepScriptedOffset` | Steps a scripted motion's pending 0x23 request, chest bone interpolation, and local displacement vector |
| `Face_BlendSixMatrices` | Blends face node n across six 8-matrix banks (0x200 bytes apart) by weights w[0..5]: blends row 0 as the look direction and row 1 as the up vector, initializes ... |
| `Char_StepFaceMotions` | Steps the eight face-motion slots of message scenes: each of the five tracks gives a weight (0 to 100) between its two current keys, the sixth is what is left ... |

### [char_step_walk_while_aiming_f2.c](char_step_walk_while_aiming_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_StepWalkWhileAiming` | Walks on while the weapon stays up: the legs play the motion of the way they go, the upper body that of the weapon |

### [char_steps_f2.c](char_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_TurnRootMoveToStick` | Turns the way a motion moves a character to where the stick points: the longer of its x and z, and no less than 1.5 times its walking scale |
| `Char_StartMotionGroup20` | Starts the motion for the commands 0x2002 to 0x2051 when it is not running yet |
| `Char_AdvanceWithAimTrack` | Goes on with a character's motion and mixes its aiming layers in by how far it aims up or down (0x2000 is all the way) |
| `Char_StepMotionKind144` | Motion kind 0x90: cannot be hit, cries out, stands still and plays its motion to the end; then Char_KnockDownF2 goes on |
| `Players_GiveStartItems` | Gives every character the item it starts with, by who it is; in scenario 0x14 item 0xF comes empty |
| `Grid_FindOccupantUnder` | Finds the thing on the room's grid that a character at pos stands on: within 10 of its top |
| `Npc_StandByThenHide` | Has an NPC stand by (way 3) until our player's flag 0x02000000 is set or the NPC is done, then hides it |
| `Npc_RunPhaseHandler` | Runs the handler of the NPC's phase: one set while its record says 0, another while it says 1 |
| `Script_CallForPlayers` | Script op: calls func_007E97D0 with the op's value for one player, for all (4), or for the player of a given character |

### [char_swept_push_and_door_steps_f2.c](char_swept_push_and_door_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `stand_again` | Stands the character up again: action 1, step 0, with its standing motion |
| `start_step` | Starts a step of an action |
| `Char_StepSweptOff` | Step 0x90: is swept off by who hit it: falls into the water where there is some, else takes a hit; then gets up |
| `Char_StepHitByOwnDoor` | Motion kinds 0x38 and 0xA: goes to a door's spot and strikes the door, which then throws it back |
| `Char_StepGoIntoHiding` | Step 0x6C: puts its weapon away and goes behind a door to hide, for 1 to 10 seconds |
| `Char_StepClimbOffRoomModel` | Motion kind 0xB: climbs off a thing of the room, with another motion for a high one, and gives its place on it free |
| `Char_StartWeaponKindMotion` | Starts a motion by the kind of weapon and the condition: the first of two (`how` 0), the second (1), or none (2) |
| `Char_KeepOffWallAhead` | Moves the character back from what stands within 200 units ahead: 41 units away from it, or 141 from a thing of the room |
| `Char_FindSideOfRoomModel` | Which side of a thing of the room is within 200 units ahead, 10 units to one side: 1 to 4, or 0 when there is none |

### [climb_and_push_steps_f2.c](climb_and_push_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_StepClimbOnto` | Steps 0x13 and 0x47: walks to its spot at an object and climbs over the low or the high one |
| `Char_StepClimbDown` | Steps 0x14, 0x3B and 0x41: walks to its spot and climbs down, one motion for each |
| `Char_StepClimbOntoRoomModel` | Step 0x36: walks to the object it is to climb, waits until it may when others play along, and climbs onto it; by a height of 100 or 200 units |
| `Char_StepPushRoomModel` | Step 0xB2: pushes an object, faster when someone helps; whoever comes second keeps in step with the first |
| `Char_StepLeaveLadder` | Steps 0x35, 0x5E and 0x63: climbs the rungs that are left, then steps off the ladder |
| `Char_StepLieThenGetUp` | Step 0x60: lies down when it does not yet, waits, and gets up to the side its head is at |
| `Char_StepHoldMotionUntilTold` | Step 0x2E: plays one of five motions up to a frame, waits there until it is told to go on, and plays the rest |

### [crawl_and_weapon_steps.c](crawl_and_weapon_steps.c)

| Function | What it does |
|---|---|
| `lower_raised_weapon` | Lowers the weapon back to action 1 idle motion over blend frames |
| `Char_StepCrawlUnder` | Steps crawling under an obstacle (action 1 steps 0x43 and 0x66): shifts pos forward by walkOn, plays motion 0x2021 while pulling the model's root and bone Z ... |
| `Char_StepProbeWalkTo` | Steps a contact-bounded approach walk (action 1 step 0x3A, File 2 0x3B): probes ahead up to walkOn and caps the travel 55 units short of a hit, steps ... |
| `Char_StepWeaponAction` | Dispatches action 2 (weapon and upper-body steps) by act[1] through D_006DF100 after setting flag 0x100 (and clearing status 0x400 in File 2) |
| `Char_StepRaiseWeapon` | Steps action 2 step 0 (raising the weapon in hand): computes the turn rate toward the aimed enemy or walk goal over 10 frames (5 at half rate), plays the hold ... |

### [door_walk_on.c](door_walk_on.c)

| Function | What it does |
|---|---|
| `Char_StepDoorWalkOn` | Steps a character through a doorway (action 1 step 0x2A in File 1, 0x2B in File 2): announces leaving the room when at a door, picks forward (sub-steps 2..3) ... |

### [eff_step_parent_delayed_uv_grid.c](eff_step_parent_delayed_uv_grid.c)

| Function | What it does |
|---|---|
| `Eff_StepParentDelayedUvGrid` | Caches a follow effect's parent position and steps its 2x4 UV grid every two frames after a 22-frame delay |

### [effect_table_spawner_f1.c](effect_table_spawner_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `instantiate_table_driven_render_effect_or_delayed_effect_spawner` | Looks up `abs(id)` in D_006DFAB0 and allocates either a delayed spawner (when bit 0x100 is set and id >= 0) or an active multi-part render effect attached to ... |

### [fall_and_collapse_steps_f2.c](fall_and_collapse_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Actor_StepFall` | Falls: into water, to the floor or into a pit, and gets up, swims or is gone there |
| `Char_DieFromBlowAhead` | Action 4, step 4: turns to whoever hit it, staggers and dies; a blow from behind only knocks it down |
| `Char_StepCollapse` | Goes down with no health left and lies there |

### [ground_vectors.c](ground_vectors.c)

### [hanging_bones_f1.c](hanging_bones_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_UpdateHangingBones` | Cindy's hanging bones (kind 7 in her first costume): two pairs, each hung from two points on bones 0 and 2 toward the matching points on the other one, and ... |

### [held_and_dragged_f2.c](held_and_dragged_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_HeldAndDragged` |  |
| `Char_HeldAtSideOfEnemy` | Action 5, step 5: the character is drawn to a spot at the side of the enemy that caught it, hurt there again and again, and stands up when the enemy lets go |

### [held_and_struggle_steps_f2.c](held_and_struggle_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `stand_again` | Stands the character up again: action 1, step 0, with its standing motion |
| `start_step` | Starts a step of an action |
| `Char_StepThrownDown` | Motion kinds 0x27 and 0x31: is thrown down, in one of two ways, then gets up or stands again |
| `Char_CheckStruggleFree` | Step 0x81's check: mashing frees the character, to the side its wall leaves open |
| `Char_CheckHeldByMany` | Step 0xC8's check: a player nearby who helps, mashing, or the time running out ends it, the last by the scenario |
| `Char_AnswerHitByMotion` | Answers a hit by the motion kind the character is in: a new step for one who is held, crawls or hangs, or no health left |
| `Char_UseHandItemAtDoorSpot` |  |
| `Char_PrioritizeControls` |  |

### [held_by_enemy_steps_f2.c](held_by_enemy_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_HeldByLicker` | Step 0: turned the way a licker stands; free again, it staggers and stands, or falls when its health is gone |
| `Char_HeldFacingEnemy` | Step 2: turned to the enemy, who is told once the character is in place, and what its last movement was |
| `Char_HeldWhereItStands` | Step 6: held where it stands, bitten at each end of its motion |
| `Char_HeldFaceToFace` | Step 7: eased round to face the enemy, bitten, then pushes it away |
| `Char_HeldInWater` | Step 14: held in the water; after four bites it is dead |
| `Char_HeldAtBoneThenThrown` | Step 15: kept at a bone of the enemy, and thrown back at the end |
| `Char_HeldAtSpotOfEnemy` | Step 17: eased to a spot before the enemy or behind it, and turned as that one stands |
| `Char_HeldThenDroppedInWater` | Step 18: held as the enemy stands, then dropped into the water |

### [interaction_marker_f1.c](interaction_marker_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `InteractionJob_QueueMarker` | Sets where the character stands and which way to face, then queues the reaction once |

### [interpolate_position_smooth.c](interpolate_position_smooth.c)

| Function | What it does |
|---|---|
| `interpolate_position_smooth` |  |

### [motion_set_find_animation_f1.c](motion_set_find_animation_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `lookup_first_nonzero_actor_motion_variant_descriptor_entry_candidate` | Returns the first nonzero animation entry of an actor's motion set for motion `id`, or the entry read last |

### [motion_set_find_animation_f2.c](motion_set_find_animation_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `MotionSet_FindMotion` | Which animation of a set belongs to motion `id`: the first that is there of the ones it has |

### [motion_step_sounds.c](motion_step_sounds.c)

| Function | What it does |
|---|---|
| `func_005EA8B0` | Plays the frame-timed step and impact sounds for the actor's secondary motion clip at 0x1F2, choosing between dry and water sound ids from the actor's surface ... |

### [nearness_lists.c](nearness_lists.c)

| Function | What it does |
|---|---|
| `get_enemy_target` | Written this way so it rebuilds the original exactly; the game plays the same |
| `rebuild_target_distance_bearing_admission_caches_and_sorted_lists_candidate` | Works out who is how far from whom, in which direction and out of whose sight: the players from each other (offline), from the enemies and from the NPCs, and ... |

### [npc_dispatch_command_step.c](npc_dispatch_command_step.c)

| Function | What it does |
|---|---|
| `Npc_DispatchCommandStep` | @bug: case 0 lacks a break and falls into case 1, and case 2's hurt/dead branch falls into case 3 |

### [npc_step_motion_eight_idle_f1.c](npc_step_motion_eight_idle_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Npc_StepMotionEightIdle` | Starts movement way 8 with request 0x640 when the NPC's 0x114C flag is set, then returns to way 0 once done |

### [pair_turn_bone_by_timer_f2.c](pair_turn_bone_by_timer_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Pair_TurnBoneByTimer` | Turns a bone while two of different size hold each other, less and less as the timer runs out |

### [player.c](player.c)

| Function | What it does |
|---|---|
| `Char_GetBonePos` | Where o's bone b is (its position when it has no skeleton) |
| `Char_TurnHead` |  |
| `Char_ReadHeadTurn` | The head's turn (from the skeleton's head bone) as angles |
| `Char_UpdateHeadLook` | Where the head looks (mode, from the caller; forced to 0 while hurt (0xBA0 0x8038), and on motions with 0x211 bits 0x18 it is taken as already done): 0 back to ... |
| `tick_actor_ce8_highbyte_direction_from_ba4_priority_adapter` | Runs advance_actor_ce8_highbyte_increase_candidate for flag 0x4000 (unkBA4), else advance_actor_ce8_highbyte_decrease_candidate for 0x8000 |
| `Net_ReportHit` | o was hit by its attacker (unkB24) on behalf of player 0x149 (or 0x14B): an online hit counts (D_00389692) and is reported (messages 7 and 8) unless both are ... |
| `Char_SetStopStatus` | o stops (unkBD0) with status 0x10000; for our own player D_003065A8 is set |
| `Player_StepHeldStill` | Our player's control step while it is held still (ST_HOLD): hidden, or shown standing (action 4, 1) |
| `Face_LinkBones` | Links the face's bones (a list ended by 0xFF) to their parents |
| `Char_LinkFace` | Links the bones of the character's face, picked by kind, costume, NPC model and the zombie form (0x54D); nothing for a character without one (0xFF) |
| `Face_UpdateEyes` | Turns face n's eyes: each bone of each eye toward a point ahead of the head, pulled by its motion and drifting (0xE58), within its limits |
| `hit_cap_pk` |  |
| `Char_FaceType` | Which face tables o uses: its type, or for online players 0 (0xFF: none) by 0xFAC |
| `Char_FaceForm` | A player's face table: 1 once 0xBB4 is set, else 3 (zombie form 1) or 0 |
| `Char_UpdateFace` |  |
| `Char_StepMove` | A character's move for the frame (ours, or anyone's with D_0048BF88): the step itself (Char_MoveCollSphere, noting how far it went in 0xCF4), the floor it ends ... |
| `Char_GetStepTo` | Steps from o's position to to over frames frames (snapping straight to to when more than 500 away) |
| `S16Val` | An s16 read into a local: the call loads it before its other arguments (as the original does) |
| `Char_GetTurnStepTo` | The turn per frame from o's heading to to over frames frames |
| `Char_SetUpPush` | Sets up o's push (0xD74 and 0xD8C over 0xD90 frames) |
| `Char_PickEndAction` | o is put down (status 0x18) with action 1 step 0x60 (sub-step step); one that is out (0x800) or held (0x143 bit 8) instead goes to action 4 (status 0x40000800, ... |
| `Char_UpdateBleedPoison` | Bleeding (0xBA0 & 1: 1 damage every 20 frames) and poison (& 2: 5 every 60, for a random 40-150 seconds, then it wears off), while above 1 health; 0x18 cleared ... |
| `Player_UpdateVirus` |  |
| `Char_TakeHitByKind` | Character o is hit by kind: our own player (or, online, a character we run) takes damage from the kind's sets, picked at random by difficulty, and staggers by ... |
| `Char_GetCritFactor` | Damage factor of o's hit with item: 2 on a critical (the weapon's chance plus o's unkBB0, sure with status 0x800), else 1 |
| `Char_KnockDown` | o is knocked down: facing the hit (from model point 0x874) or not picks the motion; already hurt (unk544) or out (status 0x80) it goes to action 3 step 0x11 / ... |
| `Char_KnockDownF2` | File 2's knock-down (0x0063C500): Char_KnockDown with a second argument |
| `Char_TickAuxiliary` | tick_room29_type3717_inventory_quantities_and_transform_at_zero_candidate for o, unless it's ours and the map's request is on, or in motion 0x15 |
| `Player_UpdateDyingInfection` | Infected for good (0xBA4 & 0x1000): no virus gauge, and once dying (0xBA0 & 0x18) it turns after 3 (6 at 60 fps) minutes |
| `test_actor_category_two_substate_forty_one_candidate` | Whether o (character 2) is in motion 0x41 |
| `Char_GuardBlockFrontHit` | Mark (character 1) guarding, in motion kind 0x41 or motion 0x1049, blocks a hit from in front unless it is of strength 2: the hit comes along the line from the ... |
| `Char_StartUseItem` | o starts to use item (motion 0x17, action 1/0x2F) unless it's gone or o can't now |
| `Char_StartPickUp` | o starts to pick up item (motion 9, action 1/0x16) at the height it lies (or 2: carried by someone); 1 if it can't |
| `Char_TickGaugeFlags` | (Offline) a player not in our scenario: kept still |
| `Char_StartColorFade` | Starts o's colour fade (status 0x8000): alpha a over b frames, as 0xFFFFFF \| a &lt;&lt; 24 and the step (a / b) &lt;&lt; 24 |
| `Char_TiltToGround` |  |
| `remap_actor_substate_after_surface_type_change_candidate` | Walking from one kind of floor onto the other: a character in action 1 (and without 0x54A bit 1) whose step is in the other floor's table takes the same step ... |
| `Angle_Ease` | h eased (Hermite, 0 to 1) from \*from to \*to over n frames, t in |
| `Char_IsOutOfGame` | Whether the character is out of the game (gone, or status 0x5E0); with a != 0 always 0 |
| `Char_SaveStart` | Remembers o's position and heading as where its action started |
| `Char_ClearStart` | Clears the remembered start (0xD94-0xDA0) |
| `Char_TakeMotionChange` | Takes o's pending motion change (unkBA4 4): 0 none (or the step is 0xFF), 2 with flag 0x80, else 1 |
| `Char_UpdateFloor` | The floor under a character (50 above its feet), and its fall: on kind-3 ground the height it falls from (0x170) is reset; when it is hit (status 0x88) there, ... |
| `sample_actor_surface_height_type81_candidate` | The kind 0x81 surface at o (looked for from 1000 above it): 0x188 whether there is one, 0x184 its height |
| `clear_class_zero_actor_d2c_word_candidate` | Clears a player's unkD2C |
| `Char_RunAction` | Runs o's action handler (D_006DEC90) |
| `Player_CountHit` | Counts a hit on player o (unkD30, up to 0xFFFF) |
| `increment_actor_counter_d2c_unless_disabled` | A player's frame counters (0xD2C, 0xD28): counting unless stopped (-1) |
| `increment_actor_counter_d28_unless_disabled` | A player's second frame counter (0xD28), as increment_actor_counter_d2c_unless_disabled's |
| `Char_Recover` | Restores o's health (1), clears status bits 1 / 2, or both, by what; then serialize_actor_state_message_candidate 0xE |
| `Char_CheckDeath` | Out of health, standing or walking (action 1, 2): NPCs die at once (action 4/0); players die (4/3, 0xBA0 \|= 0x120) unless something holds them (0x1F0: 0x80 ... |
| `Char_ProbeAhead` | Probes dist ahead of o (10 up) for what is there (mask, 0: all but walls): its kind (0x528 the point, 0x534 the surface), 0 for nothing |
| `Char_Get` | Character n of type 0 (a player), 1 (an NPC) or 2 (the thing of enemy set slot n) |
| `reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate` | Takes calculate_actor_cdd_reduction_from_input_edges_or_owned_actor_gate_candidate (twice with bit 7 set) from the low 7 bits of unkCDD, down to 0; returns ... |
| `Char_TouchZones` | Sets off the trigger zones at the player (what 0), just ahead of it (1, 3) or what is in front of it (2, dispatch_first_proxy_outside_polygon), for zone kind ... |
| `Char_StepNetPush` |  |
| `Char_PlaceHandItem` | Puts the item in o's hand on bone bone (15: the left hand, mirrored): its matrix from the bone's, turned and moved as the weapon table says for the character |
| `Char_RunStep` | Action 1 (standing, walking): its step, unless held (0xBA4 & 4) |
| `Char_StartReaction` | A pending reaction (0xAD4, which 0xAD5) starts, unless the player is busy (0xBA0 & 0x80) |
| `Player_SetStickButtons` | Sets the stick buttons of a character from its stick and the camera; the WALK_ macros above hold what the games read differently |
| `test_actor_action_one_or_two_substate_context_admission_candidate` | likely: Char_IsMinorStepChange (medium; Player_Step sends no message for these changes) File 2 does not let action 1 steps 0xC to 0xE or 0x32 through, and in ... |
| `periodically_serialize_selected_actor_substate_set_candidate` | likely: Player_SendWalkUpdate (medium; every 30 frames serialize_actor_state_message_candidate(o, 2) while walking) |
| `Player_Step` | A player's frame: the position and angles before the move kept, controls and the action's step (for those we run), then the after-step, breathing and 0xBA0 & ... |
| `service_actor_resource_and_pose_helpers_without_action_dispatch_candidate` | The reduced per-frame step: the floor, a pending event, death and the action, breathing |
| `Char_TakePendingHit` | NOT USED BY FILE 2: its own is in game/player/player_46_f2.c |
| `Char_RunSecondaryAction` | Runs the action's after-step (jtbl_006DECD0 by act[0]) |
| `Char_ActAppear` | Action 0: the character appears (then the action's kind runs at once) |
| `Char_RunKindStep` | Clears the status bit before calling the handler for this step of the action |
| `Char_GetTurnSpeed` | How fast the character turns this frame (0x10000 a turn): by its action, condition and weapon, doubled at 30 fps; while aiming (0xBA0 & 0x2000) scaled by how ... |
| `Char_StepTurn` | Kind 1/2 of action 1: turning on the spot (act[1] 1 one way, else the other) |
| `Char_GetDistance` | How far pos is from o |
| `Char_GetFloorDistance` | How far pos is from o across the floor (the height left out) |
| `Char_GetLinked` | The character 0xC66 names (a player's number, or with 0x8000 func_00634C00's); NULL for 0xFFFF |
| `Char_GetNetId` | o's identity for the network: a player's number, or an NPC's model + 1 with bit 0x8000 |
| `Char_IsFloorKind1Ahead` | Whether the floor 30 ahead of o (50 up; behind it when it moves backwards, 0x4EC &lt; 0) is of kind 1; out gets the point |
| `Char_StartWalkMotion` | Starts walk motion n (0-2) unless it already plays (act[2] = 1), carrying the frame over when the walk kind is the same; on a floor of another kind (or while ... |
| `Char_StepWalk` | Action 1, steps 3-5: walking (turning left 4, right 5), its motion 0x2003 at the walking speed |
| `Char_StepTurnRound` | Action 1, step 0x15 (?): turning round on the spot (motion 0x200A, then 0x200B), then standing |
| `Char_StepRun` |  |
| `Char_StepWalkLayer` | Steps an extra motion layer along with the main one (twice as fast with gOptionsHalfRate set) |
| `Char_StepPickUp` | Action 1/0x16: picking up item unkC7A (Char_StartPickUp): (0-2) the motion for its height (or a carried one's), (3) until the frame it's taken, then asks for ... |
| `Char_StepTakeInHand` | Action 1/0x2F: taking item unkC7F in hand (Char_StartUseItem): (0) the motion, the item into the hand (or put away if it's the one held), its effect's frames; ... |
| `vec_add_yz` |  |

### [player_f2.c](player_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00543FD0` | Returns b combined with the byte the current scene's table gives for entry D_00472F10[a] |
| `func_00554C10` | Returns 0 |
| `func_00555A60` | Tells whether the actor may break off its action: when the zone and idle checks start another one, or when a control in mask 0xB3F is held and its policy ... |
| `f2_func_00555F80` | For a player (type 0), runs the zone and idle checks; returns 1 when they start an action |
| `func_00556370` | For a player (type 0), runs the zone and idle checks; returns 1 when they start an action |
| `func_00556590` | Tells whether the actor may break off its action: when the zone and idle checks start another one, or when a control in mask 0xB3F is held and its policy ... |
| `func_00557E10` | The heading the held direction buttons give a character: the stick's when none is held (or with status 0x800000), otherwise its own plus the turn D_00717620 ... |
| `f2_func_00557EC0` | Tells whether the character's aim target (0xCE4) is gone: no longer there, or an enemy with flag 1 |
| `func_005582B0` | When control bit 8 is released, puts the actor in action 1, substate 0xCD, and returns 1 |
| `func_00558300` | When control bit 4 is released, puts the actor in action 1, substate 0xCD, and returns 1 |
| `func_0055B2F0` | Sets an enemy up: turns its matrix to its angles, then starts it in action 1 with 1 health and its four timers at 0, or leaves it hidden in action 4 when it ... |
| `func_0055BA30` | Returns 0 |
| `func_0055BA40` | Returns 0 |
| `func_0055BA50` | Returns 0 |
| `func_0055BA60` | Returns 0 |
| `func_0055BB50` | Returns 0 |
| `func_0055BCA0` | Returns 0 |
| `func_0055BCB0` | Returns 0 |
| `func_0055BED0` | Returns 0 |
| `func_0055BEE0` | Returns 0 |
| `func_0055BEF0` | Returns 0 |
| `func_0055E5E0` | Sets an animation track of the actor from its resource and records the chosen motion on that layer |
| `func_0055E640` | Sets an animation track of the actor from its second resource and records the chosen motion on that layer |
| `func_0056A560` | Keeps motion id playing on o: advances it when it is already the second motion of a character in state 1, otherwise starts it (with a slower blend for 0x15F) |
| `Char_StartMotionIfNew` | Starts motion id on o unless it is already the current one, which it then just advances |
| `func_005D5510` | Starts motion 2, then runs the actor's next step when the animation ends |
| `func_00601D60` | Returns 0 |
| `func_00601D70` | Returns 0 |
| `func_00601E60` | Returns 0 |
| `func_00601E70` | Returns 0 |
| `func_00601E80` | Returns 0 |
| `func_00601E90` | Returns 0 |
| `func_00601EA0` | Returns 0 |
| `func_00602590` | Returns 0 |
| `func_006025A0` | Returns 0 |
| `func_006025B0` | Returns 0 |
| `func_00602600` | Returns 0 |
| `func_00602810` | When control bit 8 is released, puts the actor in action 1, substate 0x81, and returns 1 |
| `func_00602860` | When control bit 4 is released, puts the actor in action 1, substate 0x81, and returns 1 |
| `func_006028B0` | Returns 0 |
| `func_006028C0` | While control bit 1 is not held, puts the actor in action 1, substate 0x8A, and returns 1 |
| `func_00602910` | Returns 0 |
| `func_00602920` | While control bit 1 is not held, puts the actor in action 1, substate 0x8A, and returns 1 |
| `func_00602970` | Returns 0 |
| `func_00602980` | Returns 0 |
| `func_00602990` | Returns 0 |
| `func_00602AC0` | Returns 0 |
| `func_00620110` | Returns 0 |
| `func_00630940` | Looks for a target for the enemy, unless byte unk39 of its enemy set is on; returns 0 when there is none |
| `func_00638950` | Sets the actor a push to pos that lasts frames frames (at least 1), with no step or turn of its own yet |
| `func_00640860` | Empty function |
| `func_006448A0` | Empty function |
| `func_00652CA0` | Empty function |
| `func_00652D20` | Calls Char_StepFaceMotions |
| `func_006A3F90` | Returns 0 |
| `func_00701F00` | Whether this player owns the actor's room, where the session asks for an owner |
| `func_007036F0` | State 5 of an NPC: steps its return to the saved place |
| `func_00703700` | State 6 of an NPC: steps its walk to the end of its route and into the next room |
| `func_00703710` | State 3 of an NPC (dying): looks for a change of its command |
| `func_00708350` | Whether this player owns the actor's room, where the session asks for an owner |
| `func_00555E80` | Tells whether the player breaks off its action: when the zone and idle checks or the reload check start another one, or, once its motion passed its mark, when ... |

### [player_2.c](player_2.c)

| Function | What it does |
|---|---|
| `service_active_category_ten_model_records_in_fixed_sixteen_slot_bank` | Updates the objects in use among the 16 at D_00360104, when GameState.unk28 is set |
| `enter_primary_one_secondary_cf_and_publish_state_mode_three` | Starts action 1, step 0xCF and tells the others (message 3) |
| `enter_primary_one_secondary_ce_and_publish_state_mode_three` | Starts action 1, step 0xCE and tells the others (message 3) |
| `enter_primary_one_state_cd_when_f7c_bit8_is_set` | Letting go of left starts action 1, step 0xCD; returns 1 when it did |
| `enter_primary_one_state_cd_when_f7c_bit4_is_set` | Letting go of right starts action 1, step 0xCD; returns 1 when it did |
| `initialize_numeric_action27_contact` | Plays the looping motion of action 0x27 and ticks its animation |
| `Char_StepSideRoll` | Rolls to one side (substate 0xD0 or 0xD1); by what the probe finds there it rolls on, stops after one of two distances and enters that follow-up substate, or ... |
| `classify_rotated_side_offset_forward_probe_surface_bits_candidate` | Which side wall a sideways roll would meet: a probe 10 to the given side (0x4000 or the other) at height 10, reaching 100 forward along the facing, against ... |
| `Wall_Set` |  |
| `Char_PushOffFrontWall` | Moves a character off a wall ahead of it: a probe at height 10 from its position to 100 ahead along its facing, against every collision kind; on a hit it is ... |
| `play_d2_d3_recovery_motion` | Plays the motion of step 0xD2 or 0xD3, turns a quarter turn to that step's side and goes back to step 0xCD |
| `allocate_eight_moving_work_variants_only_in_scenario1_room17` | Makes the eight scrolling effects of scenario 1's room 0x17, when eight are free |
| `scroll_room_work_effect` | An effect that starts at a position of the table by its number and moves along z; every 150 frames, if it has reached 0 or less, it jumps back to a fixed far z |
| `set_cdd_metric_sixty_then_enter_primary_one_state_b9` | Starts action 1, step 0xB9 with the button-mash count at 60 |
| `enter_primary_one_secondary_be_and_publish_state_mode_three` | Starts action 1, step 0xBE and tells the others (message 3) |
| `enter_primary_one_secondary_c2_and_publish_state_mode_three` | Starts action 1, step 0xC2 and tells the others (message 3) |
| `enter_primary_one_secondary_c3_and_publish_state_mode_three` | Starts action 1, step 0xC3 and tells the others (message 3) |
| `func_00558920` | Returns 0 |
| `func_00558A40` | Returns 0 |
| `func_00558A50` | Returns 0 |
| `choose_phase_three_or_four_from_scripted_probability_or_frame120_to130_input_window` | Chooses phase 3 or 4 when in step 2: for an NPC, rolls against D_006D58F0 by health or status level; for a player, checks confirmation press inside frame ... |
| `func_00558BE0` | Returns 0 |
| `func_00558BF0` | Returns 0 |
| `func_00558C00` | Returns 0 |
| `func_00558C10` | Returns 0 |
| `func_00558D00` | Returns 0 |
| `func_00558E50` | Returns 0 |
| `func_00558E60` | Returns 0 |
| `func_00559000` | Returns 0 |
| `func_00559010` | Returns 0 |
| `play_hidden_flag_action30` | Plays motion D_006D5960 without a shadow, then goes on to step 0xC8 |
| `delay_action3d_motion` | Waits D_0023A7F8 frames, plays motion D_006D5980 without a shadow, completes the event job's request and stands |
| `play_ba0_flagged_action30` | Plays motion D_006D5988 without a shadow, completes the event job's request and stands |
| `play_ba0_flagged_action30_with_banks` | A second copy of play_ba0_flagged_action30 in File 2: it also starts the track banks with the motion, and after the motion it goes to step 0xFF, which clears ... |
| `select_all_track_motion_from_actor_bank51c_adapter_candidate_0055BC70` | Starts a motion of the actor's own motion set on all layers |
| `apply_three_signed_angles_to_selected_model_node_matrix40` | Sets the local matrix of one of the model's bones from three angles |
| `tick_track_frame` | Advances one animation track by the frame speed (doubled when the flag is set) and applies the frame it reaches to the model |
| `initialize_animation_channel` | Starts a motion of the character's own set (motions[2]) on a layer, from frame start |
| `lookup_actor_motion_variant_through_current_descriptor_adapter_candidate` | Looks up a motion's variant in the actor's own motion set |
| `update_resource_instance_list_and_conditional_followup_candidate` |  |
| `actor_action_one_ce2_f80_transition` | Once the motion is past its cancel frame (0xCE2 & 0x80), any held button of 0xF3F ends it: action 1, step 0 starts and runs at once |
| `set_actor_flag400_and_reset_motion_candidate` | Sets status 0x400 (File 2: 0x10) and, for our own player, drops what it holds |
| `publish_actor_category_model_variant_and_pose_dirty_bytes` | Sets the character and its form (0x54D), with its first costume and a shadow |
| `HitDir_Sub` |  |
| `emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate` | A character's hit effect, at one of four model nodes picked at random for its reaction (D_006E77F0), moved along the line from it to whoever hit it: the smoke ... |
| `get_actor_d90_unsigned_halfword` | The frames left of the push (0xD90) |
| `get_actor_primary_or_fallback_related_identity_byte` | The byte at 0x14B, or the one at 0x149 when 0x14A is 0xFF |
| `clear_actor_ba0_bit_80000` | Clears status 0x80000 |
| `func_00634C00` | The NPC in use with model number id (their model + 1), or NULL |
| `clear_nonnull_class_zero_actor_d28_word` | Clears a player's word at 0xD28 |
| `actor_gauge_threshold_adapter_for_zero_fifty_eighty_ninety_percent_candidate` | The virus points at which o's gauge reaches level 0 to 3 (0, 50, 80 and 90 percent) |
| `clear_actor_flag_200000_candidate` | Clears status 0x200000 |
| `actor_dispatch_noop` | Empty function |
| `actor_action_one_state0c_secondary_noop` | Empty function |
| `actor_action_one_state19_secondary_noop` | Empty function |
| `actor_action_one_state1f_secondary_noop` | Empty function |
| `Char_StepDoorMotion` | Walks to the door spot, then plays the door's motion from the table and starts the door at the motion's event frame |
| `actor_action_one_state30_clear_actor_active1_candidate` | Action 1, step 0x30: the character stays where it is, hidden |
| `actor_action_one_state32_noop` | Empty function |
| `actor_action_two_state11` | Levels the gun, plays motion D_0023AC60 and stands |
| `service_scripted_motion_callback_only_for_secondary23` | Runs the scripted motion while the actor is in step 0x23 |
| `select_scripted_animation_tick_factor_one_or_half_from_b40` | The animation speed: 1, or a half while byte 0xB40 is set |
| `select_scripted_blend_duration_factor_one_or_two_from_b40` | The factor for blend times: 1, or 2 while byte 0xB40 is set |
| `reset_room_entity_payload_and_owner_change_queue_counts` |  |

### [player_3.c](player_3.c)

| Function | What it does |
|---|---|
| `Value` | x itself |
| `Reciprocal` |  |
| `align_actor_to_saved_goal` | Walks to a spot, plays a motion, turns a quarter turn with the next one and goes on to step 0xCD (steps 0xCE and 0xCF turn opposite ways) |
| `play_d4_d5_two_stage_motion` | Plays two motions one after the other (a pair each for steps 0xD4 and 0xD5), then holds still until told to stand up |
| `play_paired_related_actor_motion` | Plays one half of a paired motion while the character it is linked to plays the other, then runs the zone's action |
| `configure_actor_animation_track_candidate` | Starts motion (in ms) on layer of o from frame start, blending over blend frames |
| `initialize_each_bank_track_and_store_motion_selector_candidate` | Starts motion on every layer the set has (from start, blending over blend frames) and notes it in each layer |
| `advance_animation_track_frame_and_boundary_flags` | Advances layer l by speed (backwards when negative) |
| `advance_actor_animation_track_and_extract_motion_candidate` |  |
| `tick_actor_animation_tracks_candidate` | Advances o's motion layers by speed (layer 0 last); the result is layer 0's (-1 when it is held) |
| `blend_actor_animation_track` | Advances layer's blend: mixes the motion in (and, on layer 0, the root position) |
| `consume_model_root_translation_delta` | Takes the root's motion since the last frame (from where it was, 0x508) into o's 0x4E4, and clears it |
| `compose_actor_model_node_basis_from_signed16_angle_triple_candidate` | Builds the rotation r (x, y, z) into o's model part k's matrix (+0x40) |
| `clear_active_byte_zero_for_both_actor_animation_track_banks` | Clears the start-over mark of every motion layer of o (both copies, 0x1F0 and 0x370) |
| `activate_actor_animation_track_banks` | Marks every motion layer of o (both copies, 0x1F0 and 0x370) to start over |
| `or_primary_animation_track_flags_82` | Sets bits 1 and 7 of the first motion layer's flags (0x1F1) |
| `initialize_scalar_frame_record_bind` | Starts motion set ms on anim's layer 0 at frame start and fills layer l: the start, the motion's length, its loop frame (not below 0) and loop flag |
| `bind_primary_whole_model_motion_with_frame_blend_flags_and_initial_root_delta` | Starts motion on the whole model of o (one layer, ids from a table of 200 per hundred) from frame start, blending over blend frames, clears the root travel, ... |
| `tick_primary_animation_and_accumulate_root_motion_across_wrap_boundary` | Advances o's layer 0 motion by speed, adds the root travel across a wrap and poses it; the frame advance's result |
| `blend_actor_primary_and_secondary_channel_nodes_candidate` | Mixes layer's motion into o's other motion by w (and inv), when it has one |
| `advance_and_evaluate_actor_animation_channel_in_bank_candidate` | Advances layer of o's first (which 0) or second motion by speed (twice at 30 fps) and poses it; advance_animation_track_frame_and_boundary_flags's result, -1 ... |
| `lookup_actor_current_descriptor_motion_variant_entry_candidate` | lookup_first_nonzero_actor_motion_variant_descriptor_entry_candidate with o's motion set (0x518) |
| `evaluate_curve_matrix` | Sets the owner's matrix from six curves at a time (translation x y z, then rotation x y z); returns 1 once a curve has run out of keys |
| `update_ramp_follow_effect` | Update of a follow effect: for its first 600 frames a scalar rises from 0 to 75/256, then it eases to 128/256 over 200 frames and stays at 0.5; two other ... |
| `advance_uv_grid` | Steps a texture sheet by one frame: after an initial delay it moves one cell every interval frames, a column along u and a row along v, and starts again from ... |
| `func_005C1060` | Whether player p may open the map now (in one of its plain standing or moving actions): 0 no, 1 yes, 2 yes but hurt (status 0x480) |
| `dispatch_actor_61c3e0_root_with_surface_modes_and_collision_admission_candidate` | Updates the Licker for one frame: target bearing, hit intake, action dispatch, slope/surface following, and matrix build |
| `initialize_actor_61c3e0_channels_surface_basis_and_saved_activation_candidate` | Action 0 of the Licker: initializes its ceiling height, surface alignment, timers, and starting action |
| `dispatch_actor_61c3e0_motion_primary_track_sound_crossings_candidate` | Plays the sounds of the 61c3e0 actor's primary motions as their listed frames pass |
| `sample_actor_category_cdd_reduction_at_global_byte_cadence_candidate` | Every 10th frame (every 5th with gOptionsHalfRate set) returns 10 with the character's chance in percent (D_006E6C30), else 0 |
| `choose_actor_gauge_flag` | Sets or clears flag 0x800000 of a computer-controlled partner at random, with the chance (in percent) the character table gives; every other actor always gets ... |
| `set_actor_d90_target_xyz` | Starts a push of the actor to p over n frames (one at least), without a step or a turn yet |
| `advance_actor_ce8_highbyte_increase_candidate` | Counts down the actor's colour fade and raises its colour value by a step each call; at the end, clears the fade flag |
| `advance_actor_ce8_highbyte_decrease_candidate` | Counts down the actor's colour fade and lowers its colour value by a step each call; at the end, clears the fade flag |
| `start_actor_ce8_highbyte_increase` | Starts a fade-up of the actor's top colour byte from a value over a number of steps |
| `Char_TestPickTarget` | The target test of pick_related_actor: other, when it is in use and shown, no farther than \*bound (measured flat) and passes the mode's test, becomes the pick ... |
| `pick_related_actor_in_slots` | Offers each player of another kind to the target test and returns the last result that is not 0 |
| `pick_related_actor` | Like pick_related_actor_in_slots, then goes on through the list of NPCs in use |
| `check_yaw_opposite_heading` | Whether the actor's heading is within limit of the opposite of the direction it pushes against; a zero limit always passes |
| `force_player_terminal_state` | Puts our player in its terminal state (health 0, status flags set, held items dropped, action 4, substate 7) and sends it to the others; with restore 1 the ... |
| `actor_gauge_threshold` | The integer count of virus points a percentage of the character's full gauge is worth, plus 5 |
| `start_action_one_for_request` | Starts the substate of action 1 that fits a requested state code (on floor kind 4 always the one for 0x2D) |
| `test_actor_action_code_byte54f_is_21` | Tells whether the actor's action code is 0x21 to 0x24 |
| `admit_target_actor_resource_use_set_turn_delta_and_apply_effect_candidate` | Starts o using item slot on p: turns towards p over a few frames and applies the effect; an item used up is taken from o |
| `start_nearby_related_actor_request_and_clear_interaction_bytes_candidate` | Starts a request with a nearby eligible actor and clears the interaction bytes; returns 0 when it started and 1 when no actor was found |
| `set_actor_xyz_and_clear_delta` | Puts the actor at pos, now and for the last frame, and clears its speed; an AI partner (byte 0xFF0) also gets its goal and action reset |
| `func_0063F5D0` | Goes through a door: walks to its spot, plays motion 0x2053, marks the player as leaving at frame 500, then fades out and changes room |
| `Char_WalkThroughDoorForActions42And65` | Action 0x42 or 0x65 at a door (motion kind 7): walks to the door spot (0x65 by the third way), then walks on through it for the door's walk-on distance, 0x42 ... |
| `func_0063FC40` | Goes through a door from where it stands: plays motion 0x205D (step 0x44) or 0x205E for the frames the door type's row gives, then fades out and changes room |
| `actor_action_six_secondary_initialize_and_tick` | Runs action 6, a scripted motion: clears the movement and the motion layers at step 0, shows the actor at step 1, then plays the script's motion and its ... |
| `func_0064A670` | Empties the tables at 0x70F670, 0x70F770 and 0x70F7B0 and sets the first word of 0x70F670 to the options' word at 0x74 plus 0x6000 |
| `dispatch_actor_67ce70_primary_motion_sound_variant_and_collision_crossings_candidate` | Plays the sounds, variant sounds and collision events of the 67ce70 actor's motions as their listed frames pass |
| `apply_received_scene_ack_tuple_for_packet_sender_candidate` | A player told us it got an item (byte 2 who, byte 4 on which): marks it, online only |
| `Char_SendOwnState` | Online, our own player tells the others its state: kind 1 its action, place, facing, health, status and the rest of what they show (clearing status bit ... |
| `unregister_first_room_entity_matching` | Removes the first room entity with the given kind and id from the registry |
| `copy_entire_room_entity_registry_state` | Copies the room entity registry (0x848 bytes) to the caller's buffer, or back from it when the flag is set |
| `bind_effect_resource_id_model_index` | Binds an effect resource id to the actor and finds its model index in the catalogue |
| `claim_first_of_four_auxiliary_actor_attachment_slots` | Claims the first free of four attachment slots and returns its index, or 0xFF when all are taken |
| `release_auxiliary_actor_attachment_slot` | Frees one of the four actor attachment slots when the index is valid |
| `func_00652B30` | Copies a list of 32-byte records into the room table and stores their count |
| `route_auxiliary_descriptor_position` | Sends the position and heading of an auxiliary descriptor to the other players |
| `dispatch_motion66_68_6e_6f_c8_c9_ca_d2_d3_d4_crossing_events_candidate` | Requests the sounds and attack and collision events of the actor's motions as their listed frames pass |
| `dispatch_idle_wander_secondary` | Runs the handler for the actor's current substate |
| `roll_relocation_timers` | Rolls a percentage against the weighted wait table to set the record's wait time, then sets its resource refresh time |
| `MotionEvents_006C5480` | Plays the sounds and applies the collision events of the 6f18a0 actor as its motions pass their listed frames; one placed by a variant other than 0 is left to ... |

### [player_4.c](player_4.c)

| Function | What it does |
|---|---|
| `U8Val` | A u8 read into a local: the call loads it before m->targetRoom (as the original does) |
| `play_single_descriptor10_transition` | Plays the motion D_006D5820 of action 0x27, then puts the actor in action 1, substate 0xCD |
| `play_numeric_action2a_descriptor` | Plays the motion D_006D5920 of action 0x2A, then puts the actor in action 1, substate 0xBA |
| `initialize_action3b_then_play` | Plays the motion D_006DC328 of action 0x3B and holds its last frame |
| `initialize_compact_resource_record_route` | Sets the timers of a compact record by its state |
| `service_scene_record_request` | Runs the update for a scene record by its type |
| `service_auxiliary_descriptor_delayed` | A thing mark's step: 1 places it after its wait, 2 moves it round 7 spots every 150 frames |
| `service_compact_record_delayed_route` | An enemy mark's step: 1 after its wait, 3  |
| `dispatch_scene_record_operation` | The scenario's own handler for a mark (by gOptions.scenario); 0 when it has none |
| `send_or_apply_scenario_flag_owner_byte` | Sets a scenario flag's owner byte and, in an online session, sends the change to the others |
| `request_or_release_timed_claim_slot_using_local_session_owner` | Takes or releases a timed claim slot for this player and, in an online session, sends the change to the others |
| `route_claim_slot_owner_timer_update` | Online: tells the others about a thing's holder |
| `service_disconnected_timed_claim_owners` | Releases the timed claims of players who have left the session |
| `cancel_four_pending_commands` | Cancels the four pending commands of each player slot and tells the others, unless the session is idle |
| `decrement_remote_claim_timers` | Counts down the timers of claims held by other players and releases a claim when its timer runs out |
| `apply_pending_route_edge_values` | File 2 has 32 switches (at 0x4F00) and sends only the entries it fills |
| `Switch_HoldCounter` | Moves a held switch's counter by value (a fifth of it for a room's column 1 bit) and tells the others as message 4 when the switch is still not done |
| `route_six_byte_type_six_two_argument` | Tells the others enemy i's unk2E (v) |
| `route_eight_byte_type_seven_three` | Tells the others three bytes (a, b, c) as message 7 |
| `apply_type_D_resource_notification_only` | For a message about our player (its byte 3): show_item_notice_lines with its word at 4 and bytes 2 and 6 |
| `test_room_entity_registry_contains_kind` | Tells whether the room's registry already holds an entry with the given type and id |
| `register_unique_room_entity_kind_and_id_in_first_free_slot` | Adds a type and id to the room's registry of 64 entries, unless it is already there |
| `derive_entity_registry_owner` | Returns the owner of a room entity (its room's first owner plus 1), 0xFF when it has none, or 0 for unknown types |
| `service_room_entity_owner_changes_and_flush_queued_payloads` | Once a frame: sends the marks' changes (and the queued 5-byte messages) to the others |
| `find_entity_registry_index_matching_kind` | The mark (type, id) of a player (-1: none), or -1 |
| `enqueue_four_byte_entity_payload_for_matching_registry_owner` | Queues a 5-byte message about that mark: its index and b[0..3] |
| `RoomMark_ApplyUpdate` | One mark's state from a message: kind 0 the four state bytes, kind 1 (unless is_session_up) the owner |
| `RoomMark_ReadMessage` | A mark-state message: kind 0 carries one mark, otherwise pairs of (id, byte) fill the rest |
| `test_registry_entity_owned_by_current_local_actor` | Whether (type, id) is marked by us (owner is the player number plus one) |
| `invalidate_registry_owner` | Player's marks lose their owner (0xFF) when it leaves |
| `publish_changed_local_actor_action` | Once a frame: tells (serialize_actor_state_message_candidate) when our character's effects change |
| `test_registry_kind_two_actor_id_owned_locally` | Whether o's enemy slot (type 2, id unkB98) has a mark of our player's (owner is the player number plus one) |
| `invalidate_local_registry_ownership` | (Online) tells the others we are leaving the game |
| `find_resource_id` | Where id is in the frame scratch's list of s16s (count at 0x820, ids from 0x824); -1 when it is not there |
| `pack_actor_transition_selector_message_and_update_local_record_mirror_candidate` | Sends an NPC's state (kinds 0-7) to the other players, keeping its D_3614F0 record up to date |
| `apply_auxiliary_actor_descriptor` | Receives an NPC's state message (pack_actor_transition_selector_message_and_update_local_record_mirror_candidate's kinds) into its D_3614F0 record and the NPC |
| `route_auxiliary_descriptor_room_and_parameter_type_eight_message` | Sends the descriptor's position and id with two parameter bytes as message 9 (type 8), then publishes the actor transition for the record carrying the same id |

### [player_4_port_f2.c](player_4_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Identity_U8` | Hands back the number it is given, unchanged; it calls nothing and changes nothing in the game |
| `Char_PlayMotion27ThenIdle` |  |
| `Char_PlayMotion2AThenNext` |  |
| `initialize_action3b_then_play` |  |
| `initialize_auxiliary_descriptor_route` |  |
| `initialize_compact_resource_record_route` |  |
| `service_scene_record_request` |  |
| `service_auxiliary_descriptor_delayed` |  |
| `service_compact_record_delayed_route` |  |
| `dispatch_scene_record_operation` |  |
| `send_or_apply_scenario_flag_owner_byte` |  |
| `request_or_release_timed_claim_slot_using_local_session_owner` |  |
| `route_claim_slot_owner_timer_update` |  |
| `service_disconnected_timed_claim_owners` |  |
| `cancel_four_pending_commands` |  |
| `decrement_remote_claim_timers` |  |
| `apply_pending_route_edge_values` |  |
| `Switch_HoldCounter` |  |
| `route_six_byte_type_six_two_argument` |  |
| `route_eight_byte_type_seven_three` |  |
| `apply_type_D_resource_notification_only` |  |
| `test_room_entity_registry_contains_kind` | Answers 1 when the room marks already hold a mark for this person or monster group (type: 0 a player, 1 an NPC, 2 an enemy set; id: its number), else 0 |
| `register_unique_room_entity_kind_and_id_in_first_free_slot` |  |
| `derive_entity_registry_owner` |  |
| `find_entity_registry_index_matching_kind` | Finds the room mark of one person or monster group (type and id, as for register_unique_room_entity_kind_and_id_in_first_free_slot) that the given player's ... |
| `enqueue_four_byte_entity_payload_for_matching_registry_owner` |  |
| `RoomMark_ApplyUpdate` |  |
| `RoomMark_ReadMessage` |  |
| `test_registry_entity_owned_by_current_local_actor` |  |
| `invalidate_registry_owner` |  |
| `publish_changed_local_actor_action` |  |
| `test_registry_kind_two_actor_id_owned_locally` |  |
| `invalidate_local_registry_ownership` |  |
| `find_resource_id` |  |
| `Npc_SendActionToOthers` |  |
| `apply_auxiliary_actor_descriptor` | Takes news of an NPC from another player's machine (the kinds Npc_SendActionToOthers lists, plus kind 8 from ... |
| `route_auxiliary_descriptor_room_and_parameter_type_eight_message` |  |

Drafts that do not match the game yet: `service_room_entity_owner_changes_and_flush_queued_payloads`.

### [player_5.c](player_5.c)

| Function | What it does |
|---|---|
| `actor_action_one_state0f_motion205d` |  |
| `actor_action_one_state10_motion205e` |  |
| `actor_action_one_state18_align` |  |
| `Char_AlignAndHoldForPickupConfirm` | Action one, step 0x1A: (0) walks to its spot (unless within 40), (10) plays motion 0x204A and slides to where its root travel takes it, logging event 0xF when ... |
| `actor_action_one_state1b_root_distance` |  |
| `actor_action_one_state1c_motion204c` | Plays motion 0x204C, then returns the actor to its idle state when it ends |
| `actor_action_one_state1d_motion_three` |  |
| `actor_action_one_state1e_motion_three` |  |
| `actor_action_one_state39_anchor` |  |
| `actor_action_one_state20_motion204d` | Plays motion 0x204D, then returns the actor to its idle state when it ends |
| `actor_action_one_states21_22_motion` | NOT USED BY FILE 2: its own is in game/player/player_47_f2.c |
| `actor_action_one_state24_request_wait_and_motion_candidate` | Plays motions 0x2051 and 0x2056; at frame 70 of the second it starts the action nine task and the periodic bone effect, then waits for a pick-up (pickUpAsked ... |
| `actor_action_one_state25_completion` | Plays motion 0x2057, then at the end of its animation plays motion 0x2051 and returns the actor to action 1 |
| `actor_action_one_state2d_snap` |  |
| `actor_action_one_states45_5c_consume` |  |
| `actor_action_one_state46_motion2018` | Plays motion 0x2018, then returns the actor to its idle state when it ends |
| `Char_StepScriptedPickUp` | Action 1 sub-action 0x2E, a scripted pick-up: (0) plays the pick-up motion for its height (act[3]; 5 and over only wait), (1) until the frame it takes the item ... |
| `actor_action_one_state31_motion2017` | Plays motion 0x2017, then returns the actor to its idle state when it ends or passes frame 18 |
| `actor_action_one_state34_motion205f_hold` | Starts motion 0x205F and holds it, ticking the animation |
| `actor_action_one_state36_align` |  |
| `actor_action_one_state37_disable` |  |
| `actor_action_one_states48_49_direct` |  |
| `actor_action_one_state4a_motion1010_hold` | Starts motion 0x1010 and holds it, ticking the animation |
| `actor_action_one_states4b_4c_turn` |  |
| `actor_action_one_states53_54_55` |  |
| `actor_action_one_state56_align_mode0` |  |
| `actor_action_one_state57_align_mode3` |  |
| `actor_action_one_state58_vertical` |  |
| `actor_action_one_state59_motion101a` |  |
| `actor_action_one_state5a_halfturn` |  |
| `actor_action_one_state62_class` |  |
| `Char_WalkThroughDoorAndLeave` | Action one, step 0x38 (going through a door on foot): walks to the door spot (opening the door for action 0x67), then after 30 frames (15 at half rate) walks ... |
| `Net_SendFlagWord` | A flag word change of gRoomState (row, bit, on, col) told to the others (online) |
| `Net_RecvFlagMsg` |  |
| `classify_timed_claim_slot_against_local` | Mark i's state for us: 0 ours (online, only when its value is up to date), else 2 when gClaimTimes has it, 1 when not |
| `State5f_Add` |  |
| `State5f_VecAdd` |  |
| `actor_action_one_state5f_anchor_motion_and_model_root_compensation_candidate` | Action one, step 0x5F: plays the door-opening motion at the stand spot, offsets the character's position by the first root travel and applies the inverse ... |

### [player_6.c](player_6.c)

| Function | What it does |
|---|---|
| `play_action30_descriptor709288` | Plays the motion D_006D5958 of action 0x30, ends the player's job that waits for it and puts the actor back in action 1, standing (motion 0x2050); a pending ... |
| `play_action30_descriptor709298` | As play_action30_descriptor709288, with the motion D_006D5968 |
| `hold_action30_descriptor7092c8` | Plays the motion D_006D5998 of action 0x30 and stays in it |
| `play_ba0_ba4_flagged_action30` | Plays the motion D_006D59A0 of action 0x30, then puts the actor in action 1, substate 0xC8 |
| `hold_action30_descriptor7092d8` | Plays the motion D_006D59A8 of action 0x30 and stays in it |
| `play_ba0_ba4_flagged_action30_c5` | As play_ba0_ba4_flagged_action30, with the motion D_006D59B0 and substate 0xC5 |
| `Char_StepSinkToDeath` | Plays the motion D_006D59B8 of action 0x30, then sinks the model's root (falling faster each frame) for 60 frames (120 at the full frame rate) and dies: health ... |
| `Player_GetHealthLevel` | likely: Player_GetHealthLevel (high; a player's health in four steps; not applied: another overlay has its own function at this address) |
| `Player_GetVirusLevel` | Player i's virus gauge in four steps: 0 below 50%, 1 below 80%, 2 below 90%, 3 |
| `test_actor_action_one_substate_admission_set_candidate` | Whether o (action 1) is in one of the steps that count as standing for the others |
| `notify_progression_gauge_threshold_crossings_candidate` | (Online) the message for our virus passing 50, 70 or 90% (0x21-0x23) going from to to |
| `Player_GetVirusPercent` | Our player's virus gauge, in % (o isn't used) |
| `Virus_ToPercent` | A virus count n as our player's % |
| `classify_selected_actor_stat_percent` | That in four steps: 0 below 50%, 1 below 80%, 2 below 90%, 3 |
| `actor_action_one_states4d_4e_4f` | Action 1, substates 0x4D to 0x4F: holds motion 0x1011 while standing still (0x4D) or turning one way (0x4E) or the other (0x4F); a pending motion change goes ... |
| `actor_action_one_states50_51_52` | As actor_action_one_states4d_4e_4f, for substates 0x50 to 0x52 and motion 0x1015 |
| `clear_actor_action_latches_and_send_compact_sequenced_event_candidate` | About item: online, our player tells the server (kinds 1, 3, 5 are new requests, answered in unkB34); offline those are granted at once |
| `set_actor_room_object_reply_code` | The server's answer r (1 yes, 2 no) to player to's (1-based) item request req |
| `classify_timed_claim_slot_with_explicit_owner_fallback` | Tells who holds a timed claim slot: 0 the owner (online: us, with its two values at 0x48AE50 and 0x48AE70 equal), 1 nobody (its value at 0x48AE30 is 0), 2 ... |

### [player_7.c](player_7.c)

| Function | What it does |
|---|---|
| `interrupt_metric_state_to_bc` | Puts the actor in substate 0xBC when a control bit is held, or in 0xBB when its metric has changed; returns 1 for 0xBC and 0 otherwise |
| `enter_primary_one_state_bc` | Puts the actor in action 1, substate 0xBC once its metric has run out and a flag is set; returns 0 |
| `initialize_action2a_motion` | Plays the motion D_006D5928 of action 0x2A and stays in it |
| `initialize_action2a_motion_transition` | Plays the motion D_006D5930 of action 0x2A and stays in it |
| `play_action2a_descriptor709268` | Plays the motion D_006D5938 of action 0x2A, then puts the actor back in action 1, standing (motion 0x2050) |
| `play_action2a_descriptor709270` | As play_action2a_descriptor709268, with the motion D_006D5940 |
| `Char_SlideIntoSpotThenEndState` | Motion kind 0x30 at a spot 10 ahead of it: walks there (unless within 40), then slides into place on motion D_006D5950 |
| `configure_animation_from_actor_resource518_then_store_selected_motion_halfword` | Starts a motion of the player's own set (motions[1]) on a layer and records its id there |
| `initialize_parentless_follow_work_render_fields_and_clear_twenty_two_byte_scratch` | Sets up a follower's render fields (scale 1, visible), moves it to its next action and clears a 22-byte scratch area |
| `count_matching_resource_contents_across_actor_four_and_thirty_two_slot_banks_candidate` | How many items of id code are among the character's 4 extra items and the 32 at 0xC88 |
| `test_mode_selected_active_actor_ba4_flag_one_thousand_candidate` | Whether our player is active and has flag 0x1000 |
| `adjust_actor_signed_health_with_mode_clamp_and_zero_result_candidate` | Takes delta off the health (mode 0, not with status 0x400000) or adds it (mode 1), up to the maximum; returns 1 when none is left |
| `gate_actor_health_adjustment_and_refresh_remote_class_candidate` | Changes the health of a character that is ours to run (adjust_actor_signed_health...); for one in another room also its condition |
| `calculate_actor_cdd_reduction_from_input_edges_or_owned_actor_gate_candidate` | How much this frame's buttons take off the button-mash count: a direction 1 (File 2: 2) and an action button 2 (File 2: 1) |
| `request_off_room_actor_numeric_channel_mode_zero_or_action_two_pair_candidate` | For a player in another room, plays the sound of the item in hand (mode 0), or sound 1 while in action 2, step 2 (mode 1) |
| `publish_terminal_state` | Tells the other players that our character is out: sends its state as room 0 and action 1, substate 0x30, then what it drops, and puts back its status, action ... |
| `tick_delayed_effect_spawner` | Counts down a delay and, when it runs out, starts an effect at its own position and reloads the delay |

### [player_8.c](player_8.c)

| Function | What it does |
|---|---|
| `Npc_Alloc` | A free NPC (keeping its kind), put first in the list (last with back) |
| `construct_auxiliary_actor_from_owned_template_and_standard_callbacks` | A new NPC of model, at the origin with its model type's size, health and motions |
| `select_actor_attached_resource_candidate` |  |
| `func_005E91A0` |  |
| `func_00652AC0` | Whether NPC record i's model is one the scenario loads (1) or not (-1) |
| `instantiate_enabled_auxiliary_actor_descriptors_for_room_policy` | Places the scenario's NPCs from their records: each enabled one is built, registered when marked, set up and given the step routine of its model |
| `func_00651660` | The NPCs in our scenario when the room starts |
| `func_00651340` | Runs every NPC in our scenario for a frame: flags from its record, its step routine, floor triggers, movement, collision and the floor it stands on |
| `Npc_FindRecord` | The (first unplaced) NPC record of a model: its hp (if >= 0) and its flags (top bits: 0x80000000 clear, 0x40000000 set, 0x20000000 assign the low byte); flags2 ... |
| `func_00652360` |  |
| `Npc_PlaceModel` | The NPC of a model (in this variant) is placed at (x, y, z); its map mark shown |
| `set_inactive_auxiliary_descriptor_room_position_and_heading` | Where an unplaced NPC of a model will be: its scenario, position and heading |
| `Npc_UnplaceModel` | The NPC of a model is no longer placed |
| `Npc_FindByModel` | The NPC with model id (0xBB4), or NULL |

### [player_9_f2.c](player_9_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00654B50` | Walk action handler: step 0 starts motion 2 and refreshes the route goal |
| `func_00655440` | Chase action handler: step 0 starts motion 2 and sets the chase goal; step 1 turns toward it (or straight at the target when the room has no route points) and ... |
| `func_00655D20` | Action handler of an enemy at an item pickup: step 0 starts motion 0x19 at the nearest pickup with a timer of 300 ticks |
| `func_00655F50` | Action handler of an enemy that grows: step 0 starts motion 0x1A, sets its colour to full and its size to D_00239D14 when the motion is at frame 0, and starts ... |
| `func_00656080` | Action handler: step 0 starts motion 3 or 4 by the action's step and attaches a contact descriptor, step 1 plays it inside the z limits D_007201F8 and ... |
| `func_006561C0` | Action handler: step 0 starts motion 5, step 1 plays it at the speed from gEnemySpeeds, keeps the actor's x position at or below 11488 and hands the actor over ... |
| `func_00656EC0` | Action handler: step 0 starts motion 0x1F and calls func_00654000 and Enemy_WakeHiddenEnemy, step 1 starts motion 1 at frame 100, and step 2 waits until ... |
| `func_006580D0` | Action handler of a hidden enemy: step 0 hides and resets it and raises flag 1 of its set |
| `func_00658550` | Action handler of an enemy that comes out: step 0 shows it with full health, clears its set's flags, starts motion 2 and remembers its position; step 1 clears ... |
| `func_006F3350` | Idle action handler: step 0 starts motion 2 |
| `func_006F34A0` | The same steps as func_006F3350 with motion 3 |
| `func_006F3600` | The same steps as func_006F3350 with motion 4 |
| `func_006F5B10` | Action handler with four steps that play motions 0x18, 0x14 and 0x16 in turn and finish with motion 7 |
| `func_006F76F0` | Moves the actor by its speed at 0x4E4 turned to its heading, scaled by its size (unless flag 8 at 0x546 skips that once) and multiplied by the factor at 0xF0 |
| `func_006FF110` | Action handler: step 0 starts the motion numbered like the action's step, step 1 counts down the timer at 0xE while it plays, step 2 waits for the animation to ... |
| `func_007001B0` | Action handler: step 0 finds the pose for the door (0xAD0) and picks the next step: 1 when the actor is within 40 of it and 2 when not, plus 3 for the numbers ... |
| `func_00701450` | Action handler: step 0 sets the timer at 0xE to 180 ticks over gFrameStep and starts motion 5, step 1 plays it and, when the timer ends, hides the actor, goes ... |
| `func_00704F40` | The same steps as func_006FF110 for the enemy kind that uses func_00708360 and func_00708430 |
| `func_00706010` | The same steps as func_007001B0 for another enemy kind; it also clears the counter at 0xD66 and starts motion 3 unless motion 0x6E already plays |
| `func_00707600` | The same steps as func_00701450 for the enemy kind that uses func_00708360, func_00707740 and func_00707800 |
| `func_00708C60` | The same measurement as func_006D5740, allowed by func_00708D00 |

### [player_10.c](player_10.c)

| Function | What it does |
|---|---|
| `interrupt_to_c4_on_roster_c3_phase_two_else_consume_twenty_metric_units` | Held until the player works the 20 units of unkCDD down (step 0xC6) or another character helps from step 0xC3 (step 0xC4) |
| `interrupt_on_early_roster_c3_else_consume_metric_with_old_zero_timeout` | As interrupt_to_c4_on_roster_c3_phase_two_else_consume_twenty_metric_units with 60 units and 1200 frames (600 at double speed), after which step 0xCA follows |
| `coordinate_phase_two_against_eight_roster_actor_states_c4_c5_c8_c9` | In sub-step 2: goes on and tells the others when a character is in step 0xC4, waits while one is in 0xC5, 0xC8 or 0xC9, and with none of these ends (sub-step ... |
| `consume_control_requests_then_choose_d0_d1_or_primary_three_state14` | Reads the controls in a waiting step: the action button and zones first, then step 0xD0 or 0xD1 by direction, or action 3 step 0x14 on controls 0x440 |
| `test_actor_inactive_flagged_or_selected_action_one_response_states_candidate` | Whether a character cannot be disturbed now: hidden, out of action, or in one of thirteen motions of action 1 |
| `execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate` | Offline, takes a partner through the door it is at; out of our room it is hidden and its colour fade ended |
| `admit_owner_periodic_effect_for_flagged_motion_states_except_substate34` | Whether a poisoned character gives off its effect: not in flag 0x10000, and only in some motions |
| `dispatch_eight_follow_work_variants_to_parent_grid_or_timed_scalar_handlers` | Update of a following effect, by its number (0 to 7); any other ends it |
| `admit_cached_steering_target_inside_five_hundred_and_update_distance_band` | Whether an enemy can glide to the pose another player sent: it has one in action 1 with an allowed step (0 to 9 and 11 to 13), less than 500 away |
| `admit_received_actor_command_by_opcode_distance_and_yaw_difference_candidate` | Whether an enemy can glide to the pose another player sent: it has one in action 1 with an allowed step (0, 1 and 3 to 14), less than 500 away |
| `admit_actor_60bd20_received_command_by_state_distance_and_yaw_candidate` | Whether an enemy can glide to the pose another player sent: it has one in action 1 with an allowed step (1 to 7), less than 500 away |

### [player_11.c](player_11.c)

| Function | What it does |
|---|---|
| `adjust_actor_bac_progression_gauge_with_authority_modifier_and_cap_event_gates` | Changes the progression gauge (unkBAC) of o by amount: mode 0 adds it, when none of unkBB6/BB8/BBA, status bit 0x400000 or flag 0x1000 holds, and returns 1 ... |
| `Char_StepStand` | Idles in the standing pose: starts the stand motion, then plays it out and its follow-up |
| `actor_action_one_states_09_0a_0b` | Turns the character while it walks forward, with the walk motion running at its own speed |
| `Char_StepDoorAlign` | Walks to the door spot, then eases the character onto it, facing it, before going on to the next state |
| `actor_action_two_states0f_10_event_followup_descriptor_candidate` | Action two, steps 0xF and 0x10: plays D_006DC4A8, then waits for the event byte 0x116 and plays 0x3089 before going back to idle |
| `initialize_claim_owner_arrays` | Clears the claim owner tables and the four pending command slots |
| `clear_four_pending_command_slots` | Clears the four session members' pending command slots |
| `Rel_SortByDistance` | Sorts n distances, and their ids alike, nearest first |

### [player_12.c](player_12.c)

| Function | What it does |
|---|---|
| `Player_RoomStartOwn` | Us (or, online, a player of this machine) |
| `Player_RoomStartOther` | The others |
| `Player_RoomStart` | A player's state when a room starts |
| `Players_RoomStart` | The players when a room starts, then what goes with them |
| `Players_Update` | Once a frame: the players (offline, each one is "us" in turn while it runs) |
| `func_00631290` | Takes the room's start points from f and puts each player not yet placed (and not in one of the 0x5E0 states) on its own |

Drafts that do not match the game yet: `postprocess_eight_actor_slots_room_motion_state_and_authority_statistics_candidate`.

### [player_13.c](player_13.c)

| Function | What it does |
|---|---|
| `consume_motion_x_distance_budget_and_set_phase_when_nonpositive` | Counts t's distance left down by its speed (unk4E4); at 0 the speed is cleared and act[2] becomes step |
| `restore_model_node_track_ids_from_kind_table` | Gives each part of t's model (0x24, or 0x49 with unk54D at 1) its word from D_006D7330 |
| `func_005A1680` | Clears the word at 0xC6 of the model parts that motion n (set n / 100, number n % 100 of t's motion file) lists |
| `blend_motion_when_requested_differs_but_write_current_id_to520_candidate` | Keeps t in motion: starts it (blend 10, the old one noted in unk520) when layer 0 holds another, else advances the motion a frame |
| `func_0055F500` | A number for the motion D_0023BE58's first layer holds: 3, 4, 2 (0xD2 to 0xD4), 5 (0xCA), else 0 |
| `Motion_StartWithLayout` |  |
| `Motion_StepWithLayout` | Steps o's motion by tick: single-layer sets with a compatible node layout advance layer 0 while its part track ids are cleared and restored; incompatible ... |

### [player_14.c](player_14.c)

| Function | What it does |
|---|---|
| `clear_all_eight_primary_actor_slots_8700_bytes_candidate` | Clears the table of the eight primary actors |
| `func_00651040` | Clears a pool of ten records and lists each one in its free table |
| `clear_sixty_four_auxiliary_actor_persistent_descriptors` | Clears the 64 persistent descriptors of the auxiliary actors |
| `func_00651E10` | Clears one entry of a table, or the whole table when the index is 0xFF |
| `clear_room_owned_entity_registry_and_pending_message_buffers` | Clears the registry of the room's entities and its pending message buffers |

### [player_15.c](player_15.c)

| Function | What it does |
|---|---|
| `initialize_category_ten_work_matrix_then_service_state_one_model_update` | A job: step 0 sets its matrix (0x30) to identity and goes on as step 1, bind_requested_timeline_motion_update_pose_and_rebuild_model_node_tree; step 2 idles |
| `reset_actor_progression_modifiers_for_configured_actor_count_candidate` |  |
| `draw_visible_auxiliary_actor_callbacks` | Draws each visible auxiliary actor that is within range, with its held object, and marks the others as not drawn |

### [player_16.c](player_16.c)

| Function | What it does |
|---|---|
| `reset_active_actor_progression_and_temporary_modifiers_from_runtime_category_table_candidate` | Resets an active actor's progress and temporary modifiers from its category table and, offline, its AI state |
| `initialize_or_restore_actor_slot_models` | Sets up actor obj as a character of the given type: its slot's model and parts, health, size, speeds and motions |
| `refresh_actor_b9b_class_from_flags_and_percentage_candidate` | Sets the actor's health class (0 to 3) from its flags and its health percentage; returns 0 |

### [player_17.c](player_17.c)

| Function | What it does |
|---|---|
| `construct_secondary_follow_work_with_parent_variant_and_shared_render_callback` | A new effect in list 1 for target, updated by dispatch_eight_follow_work_variants_to_parent_grid_or_timed_scalar_handlers, with b |
| `spawn_seven_parentless_follow_work_variants_in_scenario1_room14` | In room 0x14 of scenario 1, with at least 8 effects free: makes the seven effects 1 to 7 of ... |

### [player_18.c](player_18.c)

| Function | What it does |
|---|---|
| `initialize_actor_parity_idle_motion64` | Shows the actor, sets its start values and starts idle motion 0x64 |
| `func_00691C40` | Plays a random idle motion with a random wait and puts the actor in substate 1 when the longer timer ends |
| `Actor_WanderRandomly` | The actor wanders for a random time, changing its turning speed now and then and turning sharply while it touches a wall |

### [player_19.c](player_19.c)

| Function | What it does |
|---|---|
| `initialize_scene_record_request` | Runs the setup for a scene record by its type |

### [player_20_f2.c](player_20_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005D7F70` | Step handler: step 0 shows the enemy, sets event flag 0x43 unless it is already set, plays sound 0x34 and motion 0x19 and attaches contact descriptor 0x4A; ... |
| `func_0062D980` | Step handler of an enemy that comes back: step 0 shows it with motion 8, full colour and full health, clears its set's flags (byte 0x45) and arms a timer of ... |

Drafts that do not match the game yet: `Pick_Step`, `func_0070D990`.

### [player_21_f2.c](player_21_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006F4440` | Action handler of a fall: step 0 starts motion 0x1A and takes the fall's acceleration from D_00239D4C; steps 1 and 2 add the fall speed (0xD1C) to the actor's ... |
| `func_00657BE0` | Fade-out action handler: step 0 clears the health and sets a timer of 60 ticks (over gFrameStep), step 1 fades the actor's alpha while it runs and then sets ... |
| `func_006F3760` | The idle steps of func_006F3350 (f_actions1.c) with motion 5 or 0x1B at random |

### [player_22_f2.c](player_22_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Scr_IfPlayerTestF2` | Op 0x156 (File 2): as File 1's, with one more test: 8 passes when the player is in the game and the room that D_003065B2 names is args[3], else it falls into ... |
| `func_00701F10` | Starts the motion on the actor with the given blend, or only advances it if it already plays that motion; same as GMutant_SetMotion with the tables D_0071A0A4 ... |
| `func_00708360` | Same as func_00701F10 with the layer table D_007501F0 |
| `func_00701FE0` | Resets the thing for its next choice: clears its counters at 0xD6B and 0xD6E and its knock-down build-up, leaves it out of hits, runs func_007020D0, then gives ... |
| `func_00708890` | Whether it may head for the next door of its route: only on the machine that owns its room, not while its target choice is 3 or 5 or it wants any player more ... |
| `func_00708950` | With a target in D_24B2EC closer than 500, sets its route goal to the target and tests (turned round for the test) whether it notices it from behind: 1 when it ... |

### [player_23_f2.c](player_23_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `apply_variant_delayed_render_scalar_ramp_and_two_by_four_uv_sequence` | Update of a delayed effect: a scalar ramps from 0 to 1 over 60 frames after a variant-set delay, while a 2 by 4 texture sheet steps |

### [player_24_f2.c](player_24_f2.c)

**File 2 only.**

### [player_25_f1.c](player_25_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Motion_IsLayoutCompatible` | Answers 1 when the character's animation slot suits the single-layer temporary track path, else 0 |
| `override_hit_reaction` | Replaces the pending hit reaction of some hit classes with a fixed action (a fall, a recoil or a stagger), returning 1 when it did; class 0x28 just clears the ... |
| `ready_held_item_use` | While in action 5, presses the 0x440 buttons for a computer-controlled partner, and when the held item's row allows it sets the 0x80 bit of unkCDD and returns 1 |
| `prepare_contact_alignment` | Prepares an alignment target at the given radius from the contact point, facing the contact normal's direction; with a tolerance it refuses (returning 0) when ... |
| `initialize_custom_actor` | Gives an NPC with a custom id its health, modifiers, size and speeds from the record of its id: the health is drawn at random from the record's band |
| `func_00637ED0` | Takes a player out of play: releases its room ownership and held grid object, then starts its down action (dropping its held items), and announces the state ... |
| `reset_player_frame_and_step` | Clears the transient per-frame fields of a player (draw flags, held item slot, item action, hit counters), gives it a shadow unless the room has none, wipes a ... |
| `postprocess_eight_actor_slots_room_motion_state_and_authority_statistics_candidate` | Once a frame, after the players' update: their motions, and the play record |
| `advance_item_use_phase_a` | Uses the held item when the use animation reaches its event frame, then ends the action early once the item stack is full or its use is done |
| `refresh_scripted_actor_up_alignment_and_commit_local_world_motion` | Copies the actor's position into its matrix when it is in action 1, substate 0xF, and rebuilds its up-direction alignment |
| `route_or_apply_selected_actor_resource_notification_and_peer_cache` | Offline, applies a resource notice; online, sends our own player's notices to the others and, when the link is idle and the other player is in the same room, ... |
| `route_registry_member_state_type_one_notice` | Sends a type-1 member state notice for our player |
| `mark_member_bit` | Sets one member's bit in the session mask |
| `allocate_render_work` | Creates a render work item for an effect resource id and returns it, or NULL when the resource is not found |
| `dispatch_actor_6bda50_eight_command_states_and_common_post_steps_candidate` | Runs the handler for the NPC's current command state, then its common updates |
| `classify_command_admission` | Runs the NPC's script phases while it lives; when it is hurt or dead, sets its state, zeroes its health and sends the change |
| `func_0069C4C0` | When the record's wait runs out, moves its leechman (type 0x1B) to another room on the list: the first try that finds rooms with fewer than two other leechmen, ... |
| `dispatch_record_relocation_queries_when_auxiliary_gate_zero_candidate` | While the gate byte is 0, mode 0 rolls the relocation timers and mode 1 runs func_0069C4C0; returns the result, or 0 |
| `update_actor_6cf0c0_alignment_contacts_state_and_root_motion_candidate` | Runs the giant spider for one frame: keeps its floor and ceiling heights, remembers where it was, measures its target, answers a hit, runs its action, moves it ... |

Drafts that do not match the game yet: `advance_actor_motion_with_temporary_node_track_ids_candidate`.

### [player_26_f2.c](player_26_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00557680` | Starts action 2 of a character: substate 9 with the gun raised or lowered for our own character or an NPC whose gWeapons entry has flag 2, otherwise substate 1 |
| `func_00557760` | Stops a player's movement when it is the local one, not frozen, holding button 1 and within 20 of its target |
| `func_0055BA70` | Decides how a wait in step 2 goes on: to step 3 once a character is in action 1, step 0xC4; no change while one is in 0xC5, 0xC8 or 0xC9; otherwise step 0xFF. ... |
| `func_0055BB60` | A character that mashes free: joins a character waiting in step 0xC3 (as 0xC4) and returns 1; otherwise step 0 sets the count unkCDD to 0x14, then the presses ... |
| `f2_func_0055C520` | Plays one motion of action 0x30 once, runs func_00590380 and returns the actor to its standing action and motion 0x2050; a motion change on the way ends it ... |
| `func_0055C870` | Plays another motion of action 0x30 once, runs func_00590380 and returns the actor to its standing action and motion 0x2050; a motion change on the way ends it ... |
| `func_0055D440` | Plays one motion of action 0x30 and ticks its animation |
| `func_0055D830` | Plays another motion of action 0x30 and ticks its animation |
| `func_00561940` | Runs an enemy's action for the frame: ticks its timer, answers a hit (func_00562600 for answer 1), runs the handler for the action, queues its drawing and ... |
| `func_00569950` | Updates the enemy's interest in the players and runs the handler for its current substate |
| `func_0056A380` | Sets up a thing's wait: in action 1 step 0 a random variant (1 to 3) and a long random wait, in step 1 a coin toss |
| `f2_func_0057A480` | Saves the actor's action and substate, enters a new action and substate and sets its control value to 24 |
| `func_0057A790` | Steps the count at 0xC57 up to 10 (down 0) or down to 0 (down 1), and turns model bone 3 about Z by it |
| `func_0057CD80` | Starts motion idx of the thing's kind on layer `layer`: points the layer at its bank with the entry's start frame |
| `set_first_matching_record2e` | Sets unk2E of the first enemy set entry of group `group` with number `sub` to v and tells the other players |
| `func_0058D260` | Saves the enemy's action and sends it to action 1, substate 6 when unkBA3 is set, otherwise 1 |
| `func_0058DBF0` | Puts effect 0x89 where the point D_00718728 of model bone 12 is, unless the floor under that point moved on by D_00718738 is above the enemy's level (0x184) |
| `func_005D4E30` | Updates the enemy's interest in the players, looks for a target in some phases, shows it on its first frame, runs the handler for its current phase and hides ... |
| `func_005D8BC0` | Keeps the enemy hidden with no motion and no movement while it waits |
| `func_005D93C0` | Picks the enemy's next step by the distance to its target: within 450 units action 1, substate 2, or 3 when it was in 2; further away substate 9 |
| `func_005DA1D0` | Puts the actor at one of four fixed positions and facings |
| `func_005DA8D0` | Copies one of twelve fixed positions into the output; returns 1 when the index is valid |
| `func_005DA960` | Returns which of the six entries of D_007530B0 starts with a and b, or -1 |
| `dispatch_actor_61c3e0_motion_primary_track_sound_crossings_candidate` | Motion events of things of kind 0x14: the sounds of each motion as its listed frames pass |
| `func_0062A270` | Updates the enemy's interest in the players, looks for a target in phases 4 to 8, shows it on its first frame and runs the handler for its current phase |
| `func_00630ED0` | Same test as func_005E9B10 for nine modes, only for a visible actor, with the near limit at 10 units |
| `func_00631000` | Motion events of things of kind 0x24: the sounds of each motion as its listed frames pass |
| `func_006333B0` | Knocks a character down (action 1, substate 0x60, status 8 in place of 0x60) and tells the others; returns 0 |
| `func_00638EE0` | Once every 30 frames, sends our character's state (message 2) to the others when func_00638BB0 asks for it |
| `func_0063AB00` | A player's frame counter unkD28 (File 2's 0xD2C): counting unless stopped (-1) |
| `func_0063C390` | Returns the factor on an attack's damage, 1 or 2: offline by the attack's own chance, online by the next bit of the character's pattern unkBBF, which is turned ... |
| `func_0063D070` | Combines two held items (File 1's combine_items): a recipe that applies at once is done on the spot, anything else starts the combine action on the actor |
| `func_0063DF50` | Tells whether the item in the character's hand is item 0x13 |
| `func_0063E070` | In scene 0x14, case 0 gives a character flag 0x10000000 and 6 minutes of frames (by the frame rate) in unkC62 |
| `func_0063E590` |  |
| `func_0063E600` |  |
| `func_0064BDD0` | Holds motion 0x1011, turning the actor one way in substate 0x4E and the other in 0x4F; a motion change sends it to substate 0x4A |
| `func_0064BF20` | Holds motion 0x1015, turning the actor one way in substate 0x51 and the other in 0x52; a motion change sends it to substate 0x4A |
| `func_0064A530` | Finishes a head-look request: when the flag at 0xB54 bit 2 is set it clears it and re-runs Char_UpdateHeadLook (mode 0 while 0xB48 is 2, else mode 4 and the ... |
| `func_00653F50` | In rooms 0x15 to 0x17, when the event flag numbered by the room variant is up, hides the actor and puts it in action 1; in room 0xA variant 0x20 it only hides ... |
| `func_006586C0` | Hides the actor and keeps it flagged; its first phase also clears unk4E4 |
| `func_00658B00` | Puts the actor in action 1 with substate 0 on one roll in four and substate 1 otherwise |
| `func_00658B50` | Puts the actor in action 1 with substate 0 on one roll in four and substate 1 otherwise |
| `func_00658BA0` | Sends the enemy to action 1, substate 0xD while it is more than 50 units short of x 0x2CE0, otherwise to substate 0 once func_0065AC00 returns 0 |
| `func_0065A050` | Throws the actor up at speed v: sets that speed and the gravity (the frame rate's factor), and the timer to the frames until it is h below where it started |
| `func_0065B730` | Motion events of things of kind 0x1D: the sounds and attacks of each motion as its listed frames pass |
| `func_0065BE00` | Motion events of things of kind 0x12: the sounds, attacks and effects of each motion as its listed frames pass |
| `func_0065C450` | Motion events of a thing: the sounds, effects and camera shake of motions 0x64, 0x65, 0xAF to 0xB1, 0x107, 0x108 and 0x147 |
| `func_00663960` | Clears bit 0 of byte 7 in the non-player character record with the given unk4 and unk3; returns 1 if there is one |
| `dispatch_motion66_68_6e_6f_c8_c9_ca_d2_d3_d4_crossing_events_candidate` | Motion events of things of kind 0x13: the sounds, attacks and hit effects of each motion as its listed frames pass |
| `func_006FE5E0` | Clears the actor's "told the others" byte and runs the handler for its current substate |
| `func_00701BC0` | Sets flag 1 on the actor and runs the handler for its current substate |
| `func_00702650` | Tells whether the check of the way 40 units ahead of the actor succeeds |
| `func_00703A00` | Gives an NPC flag 0x4000 and puts it into state 0 |
| `func_00703ED0` | Clears the actor's "told the others" byte and runs the handler for its current substate |
| `func_007043D0` | Clears the actor's "told the others" byte and runs the handler for its current substate |
| `func_00708010` | Sets flags 0x201 on the actor and runs the handler for its current substate |
| `func_00708AF0` | Tells whether the check of the way 40 units ahead of the actor succeeds |

### [player_27_f1.c](player_27_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `advance_actor_frame_request_and_select_completion_phase_b_candidate` |  |
| `advance_actor_frame_request_and_select_completion_phase_c_candidate` |  |
| `func_0064A530` | Finishes a head-look request: when the flag at 0xB3C bit 2 is set it clears it and re-runs Char_UpdateHeadLook (mode 0 while 0xB48 is 2, else mode 4 and the ... |
| `consume_actor_6d_alignment_local_and_world_deltas_and_commit_matrix_candidate_0064B0F0` | Rebuilds the actor matrix from its rotation (times the quaternion at 0xD18 when 0xBA3 is set), moves the position by the local delta (rotated) plus the world ... |
| `optionally_send_scene_ack_tuple_then_apply_local_ack_candidate` | Sends the scene acknowledgement tuple (kind 0x10 and five halfwords) when the session sub-mode is 1 or 2 and the local slot has not acknowledged, then applies ... |
| `func_00652820` | Finds the active entry of the first list (gNpcList) whose character byte is who |
| `dispatch_class64_script_phases` | In room 0x64, runs the handler for the NPC's script phase (0x1150): phases 0 to 13 repeat a wait, a walk and a random motion for points 0 to 4, and 14, 20 and ... |
| `enter_actor_action_one_substate_e1` | Puts the actor in action 1, substate 0xE1, saves its start state and publishes the change |

### [player_28_f2.c](player_28_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `f2_func_00561F90` | Starts motion 0x12F, then returns the actor to action 1 or moves it to action 4, substate 2 by its health when the animation ends |
| `func_00562040` | Starts motion 0x130, then returns the actor to action 1 or moves it to action 4, substate 2 by its health when the animation ends |
| `func_00562250` | Starts motion 0x132 and clears the actor's counters, then returns it to action 1 when the animation ends |
| `func_00562920` | Starts motion 0x131 from frame 150 in action 4, or motion 0x64 otherwise, on all tracks |
| `func_00569B70` | Plays motion 0x96 or 0x97 with model bone 4 squashed to three quarters of its height, then returns the enemy to action 1 when it ends |
| `func_00579C50` | Starts a motion with a contact descriptor, then moves the actor to its next state, or to a flagged one when its flag is set |
| `func_00579FA0` | Sets the actor's byte 0x32 to 0xFF and flags 0x201, runs the handler for its current substate and then func_0057A790 |
| `func_0057A140` | Starts motion 0x12D and clears the actor's counters, then returns it to action 1 when the animation ends |
| `func_0057A730` | Starts motion 0x12C from frame 110 in action 4, or motion 0x64 otherwise, on all tracks |
| `Enemy_StartMotionLayers` | Starts motion id of the thing's kind on each layer of its bank, each at its start frame (layers past two use the first) |
| `func_0057CC60` | Starts motion id of the thing's kind on each layer of its bank that is not marked (byte 0x1FF of the layer), each at its start frame; a marked layer is only ... |
| `func_0058B9D0` | Tracks the actor's target, picks a new one in the chase substates and runs the handler for its current substate |
| `func_0058BA50` | Starts motion 0, then moves the actor on when the animation ends or reacts to a target, with a sound for some actors |
| `func_0058BCD0` | Plays motion 0 until the actor's timer runs out, then runs func_0058D2D0 |
| `func_0058C260` | Starts motion 8 with the actor 108 below the height at 0x184, then runs its next step when the animation ends |
| `func_0058C310` | Starts motion 7 with the actor 108 below the height at 0x184, then runs its next step when the animation ends |
| `func_0058D080` | Starts motion 0xF with the actor flagged, then moves it to action 4 when the animation ends |
| `func_0058DA60` | Starts motion 0x10 (or motion 0 outside action 4) on all tracks and activates the track banks |
| `func_005D6720` | Plays motion 0xF to its end, then moves the actor to action 1, substate 5 |
| `func_005D67B0` | Plays motion 0x10 to its end, then moves the actor to action 1, substate 5 |
| `func_005D6F60` | Attacks with motion 0x11, with contact body 0xCD in scenes 0x15 to 0x17 and in room 0xC of scene 0x28, 0x2E elsewhere; runs the next step when it ends |
| `func_005D7060` | Attacks with motion 0x12, or 0x13 for variants 3 and 5, with two contact bodies, then runs the enemy's next step when the motion ends |
| `func_005D7900` | Starts motion 0x14, then runs the actor's next step when the animation ends |
| `func_005D7B00` | Starts motion 0x16 with a timer and, in room 0x1B, sets event flag 0x3C when the timer ends |
| `func_005D9E40` | Starts motion 0x17 (or motion 0 outside action 4) on all tracks and activates the track banks |
| `snap_actor_to_nearest_point` | Finds which of the four fixed points is closest to any visible player, within 1000 units, and puts the actor there with the point's yaw |
| `func_005DA710` | Finds the door an enemy takes next: in room 4 with byte 0xBBB clear it is 5, otherwise the one toward the next room on its set's route (func_005DA7D0, ... |
| `func_0062A330` | Loops the motion in act[3] for the actor's count (once unless it is motion 0), then picks another step, or answers a target found meanwhile |
| `func_0062A430` | Plays motion 7 once: picks another step when it ends, or answers a target found meanwhile |
| `func_0062D0A0` | Starts motion 0x28, then runs the actor's next step or moves it to action 4 by its health when the animation ends |
| `map_signed_response_kind_to_motion8_9_or_zero_and_activate` | Starts motion 8 for response 2 or 6, motion 9 for 7 and motion 0 for any other |
| `func_00631CE0` | Sends our character's state (message 6) once after flag unkFCA is set, when the entry of gWeapons for what it holds has bit 8 |
| `update_held_item` | Per-frame work of the item in hand (bit 31 of the status word asked for it): clears that bit, then uses the item by the actor's class, whether the actor is the ... |
| `restore_actor_by_mode` | Heals the actor by mode: restores its full health and/or clears its status bits 1 and 2, then sends the actor state message |
| `func_0063ACA0` | Works out where to stand `dist` away from the point at 0x524, along the direction at 0x530, and stores that spot and the heading back toward the point (0xABC ... |
| `func_0063DF80` | Asks Grid_FindOccupantUnder about the point 100 units beyond the spot at 0xABC, in the quarter turn the actor faces, for the room object record 0xCC0, and ... |
| `func_00654A80` | Starts motion 0, counts down the actor's wait and moves it on, or reacts to a target |
| `func_00654FD0` | Plays motion 0 until the actor's timer runs out, then hands it over to its target |
| `func_00656BF0` | Starts motion 0x1B with a contact descriptor, then runs the actor's next step when the animation ends |
| `func_00656E00` | Starts motion 0x1E with two contact descriptors, then moves the actor to action 1, substate 0xD when the animation ends |
| `func_00657120` | Plays motion 0xE to its end, then moves the actor to action 4, substate 0 |
| `func_00657410` | Starts motion 0xC, then runs the actor's next step or moves it to action 3, substate 4 by its health when the animation ends |
| `func_006574B0` | Starts motion 0xD, then runs the actor's next step or moves it to action 3, substate 4 by its health when the animation ends |
| `f2_func_00657550` | Plays motion 0xE to its end, then moves the actor to action 4, substate 0 |
| `func_006575E0` | Starts motion 0x10, then runs the actor's next step or moves it to action 4, substate 4 by its health when the animation ends |
| `func_006577B0` | Turns the actor by its previous state, starts motion 0x11, then moves it to action 4, substate 1 or 2 by its health when the animation ends |
| `func_006F20D0` | Plays motion 0 until event flag 0x55 is set, then motion 1 to its end, and fades the enemy out by 8 a frame into action 4 |
| `func_006F3A70` | Starts motion 7, then moves the actor to action 1, substate 8 once it passes frame 20 |
| `func_006F4DE0` | Moves to the next phase, clears the actor's tilt, sets a countdown and a speed and starts motion 9 |
| `func_006F5A60` | Starts motion 0x10, then starts motion 7 and moves the actor to action 1, substate 8 when the animation ends |
| `func_006F6C00` | Shows the actor, sets a wait from its data and starts its motion, then moves it on when the wait ends |
| `func_006FE7E0` | Waits out the actor's timer in its current motion, then runs func_00701FE0 |
| `func_007000E0` | Starts motion 0x1B on the actor and ticks it until its animation ends, then runs the next step |
| `func_00701AC0` | Reacts to a hit with the motion D_24A590 gives for its direction (0xB37), turning it half round first when motion D_0071A0D4 was playing, then runs ... |
| `func_00704610` | Counts down the actor's wait and, when it ends, moves it to its next step |
| `func_00705370` | Starts motion 0x1B on the actor and ticks it until its animation ends, then runs the next step |
| `func_00705410` | Tests whether the first motion layer is inside the strike window of one of four motions, like Thanatos_IsInStrikeFrames with this actor's own motions and frames |
| `func_00707F10` | Reacts to a hit with the motion D_24A5C8 gives for its direction (0xB37), turning it half round first when motion D_0071A0D4 was playing, then runs ... |
| `func_00709C00` | Starts a motion in its first substate and steps the animation in its second |
| `func_0070BA50` | Starts a motion and ticks it, then moves the actor on when the animation ends or a target appears |
| `func_0070C2B0` | Plays motion 0 with motion 0x29 on layers 4 and 5, then turns the actor half a turn and returns it to action 1 in the substate kept in act[3], unless ... |
| `func_00561D50` | Shows the actor with full colour as its step 0 begins, then runs the step from jtbl_249724 (func_00561D90) |
| `func_00561D90` | Starts motion 0xF0; once its frame reaches 100 it runs func_005B0270 once (flagged in hasGoal), joins hits and collision again and plays sound 0xD; when the ... |
| `func_005620F0` | Runs the actor's step from jtbl_00717C48: func_00562110, func_00562250, func_005622F0 |
| `func_00562110` | Step 0: starts motion 0x131, forgets its targets and plays sound 3, and waits its motion's length over the frame step more; then plays the motion out, counts ... |
| `func_00569C70` | Action 2: runs its step from jtbl_249740 (two steps) |
| `func_0058C570` | Action 2: runs its step from D_00718700 (func_0058C590, func_0058C710, func_0058C850, func_0058C9F0, func_0058CCC0) |
| `func_0058C590` | Step 0 of action 2: plays motion 9 with two sounds and hides part 0 meanwhile, then comes up out of the water (158 below the water line) with motion 2, ... |
| `func_0058CFA0` | Action 3 (hurt): cannot be hit once its health is gone, raises the hurt flag of its set and runs the step from jtbl_249798 (func_0058D000, func_0058D080) |
| `func_0058D000` | Hurt step 0: starts motion 0xE (unless already playing) standing, then hands over to func_0058D2D0 when it ends |
| `func_0058D130` | Action 4 (dead): runs its step from jtbl_2497A0 (func_0058D150) |
| `func_0058D150` | Dead step 0: unhittable and out of others' notice; with no health left it starts motion 0x10 (turned back from motion 0xF's heading), marks its set dead and ... |
| `func_006F4E50` | The same step as the crow's func_005B7A30 through its own copy of Crow_SetMotion: rises by its speed, kept 20 below the room's ceiling for variants other than ... |
| `func_00709C60` | Starts `motion` on each of the thing's layers, each layer's motion picked by func_00709D40, blended over 8 frames (no blend when no motion played yet), and ... |
| `func_00709D40` | The motion layer `layer` plays for func_00709C60's motion: 0x6A to 0x6D, and for motion 2 a random one of three from the kind's row (kind 0xF D_00750300, kind ... |

### [player_29.c](player_29.c)

| Function | What it does |
|---|---|
| `apply_variant_delayed_render_scalar_ramp_and_two_by_four_uv_sequence` | Update of a delayed effect: a scalar ramps from 0 to 1 over 60 frames after a variant-set delay, while a 2 by 4 texture sheet steps |
| `bind_requested_timeline_motion_update_pose_and_rebuild_model_node_tree` | Starts the requested motion on its timeline, updates the pose and rebuilds the model's node matrices |
| `Npc_EvalTimelinePose` | Evaluates an actor's timeline pose from its keyframe (single key when endFrame is 0xFFFF, else quadratic Bezier position and linear degree-to-angle ... |

### [player_30_f2.c](player_30_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005D4F40` | Idle step handler: step 0 starts motion 0 and, right after action 0, arms a wait of 60 ticks; a variant 4 enemy goes to step 2 |
| `func_005D50A0` | Walk step handler: step 0 starts motion 3 and, when the room has route points, refreshes the route goal (keeping the old one when the previous action was the ... |
| `func_005D5770` | Turn step handler: step 0 picks motion 8 or 7 and a turn rate by the side its target is on (the bearing at 0xBF4); step 1 turns the actor each frame and hands ... |
| `func_005D6240` | Sets player flag 0x2B while the actor is below 4500 on the Z axis |
| `func_005D6320` | Step handler: step 0 sets track flags and starts motion 0xC, step 1 starts motion 4 when it ends, and step 2 turns the actor toward the fixed point at ... |
| `func_005D6BB0` | Slides the actor back to a saved place: step 0 divides the move at 0xCC8 and the turn by 20 frames and starts motion 3; step 1 applies them each frame and, ... |
| `func_005D6D30` | Step handler: runs the per-step function (second action byte) from the table, and hides the actor and ends it in action 5, step 6 once it is no longer in its ... |
| `func_005D79A0` | The same step handler for the kind that raises flag 0x10 of its set (byte 0x45) and passes the set's number to the step function |
| `func_005D7BF0` | The same step handler for the kind that also sets flags 0x301 at 0xCB0 and, on its first step, bit 0 of byte 0x115 |
| `func_005D8C20` | Picks the actor's next step by its variant (byte 4): 0 chooses step 9 or 2 at random, 4, 2 and 3 run their own start functions, anything else starts step 1 |
| `func_005D9440` | Calls Actor_SetAction with 2 and 4 while the actor is below 3900 on the Z axis, otherwise with 1 and 0xD |
| `func_005D9490` | Picks the step for Actor_SetAction |
| `func_005D97B0` | Picks the next step in action 1: step 7 when the target is more than 0x2000 to either side, a random one of two steps from a table when it is within 600 units, ... |
| `func_005D98B0` | Arms the actor's timers for its next step: clears 0xC and 0xE, then in action 1 sets 0xE to a random wait (180 to 299 ticks for steps 1 and 0x11, 60 to 119 for ... |
| `Actor_ChangeMotionSlow` | Starts motion `motion` with a 40 frame blend (16 times gFrameStep for motion 0x10) unless it is already playing, in which case it only advances the animation ... |
| `func_005DA620` | Moves an enemy that is ours to run along its room route: its set's route position is looked up from the room (in room 4 with byte 0xBBB 0) or advanced, then ... |
| `func_005DA7D0` | The room after the set's current one on its route (D_00753180, two bytes a stop), looking from the set's route position (byte 0x40) on and wrapping after five ... |
| `func_0060FFA0` | Shows the actor on its first step and starts motion 0x64 on every track bank; after that it advances the animation tracks |
| `func_00620160` | When flag 0x80 of the actor's byte at 0xCEA is set and one of the buttons 0xF3F is held, sets flag 0x20, enters action 1 with motion 0x2050, sends the state ... |
| `func_0062A6D0` | Turn step handler: step 0 picks the turn direction and motion 0x11 or 0x10 by the fourth action byte; step 1 turns the actor each frame, rerolls its step when ... |
| `func_0062D320` | The same step handler with motion 0x27, for the kind that also sets byte 0x32 to 0xFF; it hands over to action 4, step 1 |
| `func_0062D410` | Fade-out step handler: step 0 sets the timers to 60 ticks (over gFrameStep); step 1 fades the actor's colour and alpha to 0 as the timer runs down, then hands ... |
| `reroll_actor_step` | Saves the actor's action and step and restarts it in action 1: steps 0 to 3 are followed by a new one of them at random (mostly 2), any other by step 0, with ... |
| `choose_response_action` | Picks the actor's next action from the interaction response code for its target: code 1 gives action 1 step 6 or 7 by chance; code 3 runs ... |
| `func_0062E170` | Picks the actor's next step: while it has health left, restarts action 1 or hands over to func_0062E1D0 by its second action byte; otherwise starts action 4, ... |
| `func_00630260` | While its set's byte 0x39 is set and it is not in action 1 step 9 or 0xA, keeps the enemy hidden |
| `func_00630BD0` | Starts the motion for the actor's step: 0x27 in action 4, 0 in action 5, otherwise the one named by its fourth action byte, then activates the track banks |
| `func_00634EE0` | Copies the position of bone `idx` of the actor's model into `out`, or the actor's own position when it has no model or no bones |
| `ready_held_item_use` | In action 5 with flag 0x800000 set, lets a player use the item in hand (an offline partner counts as holding the buttons 0x440): when the weapon's flags at ... |
| `choose_actor_gauge_flag` | Sets or clears flag 0x800000 of a player |
| `func_0063A6B0` | Runs func_0063A470 against every player other than the actor itself and returns the last non-zero result |
| `func_0063A750` | Runs func_0063A470 against every actor of another kind in the table and every actor of the linked list, and returns the last non-zero result |
| `kill_player_actor` | Kills our own player (the first one offline): drops what they hold, sets action 4 step 7 with the dead status flags and sends that state |
| `func_0063BCD0` | The actor's virus count as a percentage of what its character can take |
| `actor_gauge_threshold` | The virus count that is `percent` of what the player's character can take, plus 5 |
| `roll_eight_chances` | Rolls eight times against a percentage (the argument plus the value at 0xBD4, plus 5 when the actor has item 0x1A3, kept between 0 and 100) and returns a byte ... |
| `func_0063D680` | Starts action 1, step 0xB8 unless the blocking test 7 says no; returns 1 when blocked, 0 when started |
| `publish_terminal_state` | For the local player's actor: sends its full state and, if it carries held-item flags, an item event, while the actor is briefly in action 0x30; then restores ... |
| `func_0063E180` | Offline, scales a partner's two counters at 0x138 and 0x14E by the difficulty's factor (D_00728430) |
| `func_0063E290` | The room object record under the actor, when its height is within 90 units of the actor's; NULL otherwise |
| `func_0063E350` |  |
| `func_0063E440` |  |
| `reset_player_frame_and_step` | Clears the actor's per-frame fields, then runs the start-of-frame helpers (position displacement and matrix) |
| `func_0065A490` | Whether player `id` cannot be caught: not in the game or down, failing the id's flag test, in state 0x1A, 0xA0 or 0xB0 (byte 0x54B), in state 0x90 with byte ... |
| `claim_timed_slot` | Claims or releases a player's timed slot and, in a running session, sends the new state to the other players |
| `func_006F21D0` | Hides the actor and sets its byte 0x32 to 0xFF |
| `func_006F6BE0` | Runs the handler for the actor's current substate |
| `func_006FB020` | Job: shows the message of the job's third argument for 60 frames and ends the job; unless test_selected_player_BA0_mask20000 allows the local player, the map ... |
| `func_006FE170` | Runs the handler for the actor's current substate |
| `func_006FE870` | Hides the actor: its flags at 0x546 become 0xF, its bytes 0x32 and 0xC55 0xFF and 0 |
| `func_006FF230` | Runs the handler for the actor's current substate |
| `func_00703560` | Per-frame update of an NPC: the handler of its state, its common resources and pose, then the messages about it |
| `func_007046A0` | Hides the actor: its flags at 0x546 become 0xF, its bytes 0x32 and 0xC55 0xFF and 0 |
| `func_00707E90` | Runs the interaction update of mode 2 for player p with b - 0x10 |
| `func_00708D80` | Puts the actor in action 0xA, step 0 |
| `func_00709BF0` | Hides the actor |
| `func_0070D200` | Sets bit 4 of byte 0x45 of the actor's enemy set |
| `func_0070DE40` | Saves the actor's action and step, starts the given ones with their timers (func_0070DE90) and sets its message number (0xC54) to 1 |
| `func_0070FA20` | Whether the actor stands in the box x 6250 to 6850, z 6550 to 7150 |
| `func_00710190` | Puts the actor in action 1, step 8 |
| `func_0058BB30` | Enemy_StepFollowRoute's walk step for another enemy: step 0 starts motion 1 (unless it is already playing) and sets its route goal; step 1 hands over to ... |
| `func_006FB9F0` | Job: ends at once for a computer partner; otherwise sets script counter 2 to the difficulty's entry of D_0074EF10 (the first row offline, the second online), ... |

### [player_31_f1.c](player_31_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `classify_actor_action_A2` | An action request (kind 1) for action 0xA2 or 0xAD: 3 when the actor's byte 0x54F is not 0x16 (0x3B) or it already runs that action, else 1; 0 for every other ... |

### [player_32_f2.c](player_32_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005625B0` | Saves the actor's action and step, starts the given ones with their timers (func_00562600) and sets its message number (0xC54) to 0x18 |
| `func_005628D0` | Starts the motion on all tracks when the actor is not already in it, otherwise steps the animation |
| `func_0056A330` | Saves the actor's action and step, starts the given ones with their timers (func_0056A380) and sets its message number (0xC54) to 0x18 |
| `func_0057A6E0` | Starts the motion on all tracks when the actor is not already in it, otherwise steps the animation |
| `func_0058C3C0` |  |
| `func_0058D5F0` | Saves the actor's action and step, starts the given ones with their timers (func_0058D640) and sets its message number (0xC54) to 1 |
| `Actor_SetAction` | Saves the actor's action and step, starts the given ones with their timers (func_005D98B0) and sets its message number (0xC54) to 1 |
| `func_00601BB0` | Puts the actor in action 1, step 0, with flag 0x1000 and its byte at 0xBE8 set, and sends its state to the other players |
| `play_reaction_motion20_until_completion_then_select_health_dependent_recovery` | Plays reaction motion 0x20 and, when it ends, picks the recovery that matches the actor's health |
| `probe_sideways_and_turn` | Traces a segment of the preset length sideways from the actor (to the left or right of `yaw` by a quarter turn); when it hits something, turns the actor ... |
| `func_00630E60` | In action 1, step 0xB, takes the actor's position as that of the last frame; then builds its tilt (the quaternion at 0xD30) from the vector at 0xD18 and ... |
| `func_00630FE0` | Puts the actor in action 1, step 0xC |
| `func_00631C50` | For a player-kind actor, counts a point at 0xFCA up to 255 while its weapon has flag 8; otherwise copies the actor's byte at 0xC8C to 0xC8F, sets bit 0x20 of ... |
| `func_00633B30` | Tells whether an action state may be left: true for the listed kinds in byte 0x54B, for kind 0x1A unless step 0x34 is current, and for action 2 step 0x32 |
| `func_00635240` | Stops a character's head look: clears its mode, its turn, its angles, the one it looks at and the wait before it looks for another |
| `func_00638E50` | Tells whether the actor in action 2 is in step 1, 0x32, or step 2 with flag 8 on its weapon |
| `func_0063A420` | Clears flag 0x08000000 of the actor |
| `func_0063AAE0` | Clears a player's frame count at 0xD2C |
| `func_0063E0D0` | Finds an actor by its number: 0xFF is none, 0x80 to 0x87 the players, from 0x88 the actors func_00634C00 finds, and below 0x80 the thing of that enemy set |
| `func_00648FB0` |  |
| `func_006490D0` |  |
| `func_006491F0` |  |
| `func_006538F0` | Hides the actor and sets its byte at 0xC9E |
| `func_00653E60` | Hides the actor and sets its byte at 0xC9E |
| `Enemy_ChangeAction` | Saves the actor's action and step, starts the given ones with their timers (func_00659200) and sets its message number (0xC54) to 1 |
| `func_0065B640` | Puts the actor in action 1, step 0xE |
| `func_0065F590` | Online, stores the server's answer to a pick-up (0xB4C) and the request it answers (0xB4D) in player n - 1 |
| `func_0065FDB0` | Clears the claim owner tables (File 1's initialize_claim_owner_arrays without the pending commands) |
| `MotionEvents_00697BA0` | Motion events of things of kind 0x21: the sounds and attacks of each motion as its listed frames pass; some attacks depend on the variant (0xBD2) |
| `func_006F3020` | Picks the actor's target and runs the handler for its current substate |
| `func_006F4D00` | Runs the handler for the actor's current substate when it has a target |
| `func_006F4D40` | Runs the handler for the actor's current step (six steps) |
| `func_006F5500` | Runs the handler for the actor's current step (six steps) |
| `func_006F5A10` | Flags the actor's slot and runs the handler for its current substate |
| `func_006F64C0` | When the actor's timer is set and it has fallen to its resting height, runs its landing step and clears the timer |
| `func_006F6510` | Sets the actor's flags (4 in unk54A, 0x201 in unkC94) and its byte 0x32 to 0xFF, then runs the handler for its current substate |
| `func_006F6830` | Runs the handler for the actor's current substate |
| `func_006F6B80` | Hides the actor and sets the flags and values that keep it out of play |
| `func_006F6E50` | Sends an enemy that has a target after it: action 1, substate 7, or func_006F6CE0's idle step while its interest in that player is under 250 and no countdown ... |
| `func_006F74C0` | Puts the actor in action 3 with substate 7 or 6, by a flag |
| `func_006F76E0` | Stores x, y and z in a vector |
| `func_006FC0C0` | Resets the actor to kind 3 and tells the other actor to wait for an interaction (code 5) |
| `func_006FD380` | Job: clears the byte at 0x491192, waits until it has every bit of args[0], then sets event flag args[1] as ours and ends |
| `func_006FE890` | Runs the handler for the actor's current substate |
| `func_006FF600` | Works out the turn step and the number of frames the actor needs to face a target point |
| `func_00700190` | Runs the handler for the actor's current substate |
| `func_00701A70` | Flags the actor's slot and runs the handler for its current substate |
| `func_00703720` | Steps the actor's retry sequence |
| `func_00703730` | Empty function |
| `func_007046C0` | Runs the handler for the actor's current substate |
| `func_00705060` | Runs the handler for the actor's current substate |
| `func_00705530` | Works out the turn step and the number of frames the actor needs to face a target point |
| `func_00707740` | Moves the actor's record along its route to the next point and updates its position |
| `func_00707EC0` | Flags the actor's enemy set, clears its "told the others" byte and runs the handler for its current substate |
| `func_00708D00` | Tells whether the actor's saved action (0xCDA) is 1, 5 or 6; the two branches on its definition test the same |
| `func_00562600` | Sets the timers of a new step: action 1 step 0 picks one of three variants and waits 300 to 479 frames; action 3 step 0 picks a variant; action 4 step 0 waits ... |
| `f2_func_0065B660` | Sets the colours of the model's first material: for kind 0 with unk4 1 the first colour from D_007202E0 and the second from D_007202F0, otherwise grey (0.1 ... |
| `func_006FC0F0` | Once per job: for args[0] 0x1D or 0x1E, gives the character its stand position (4550, 0, 7740 facing 0x8000, or 4550, 0, 7550 facing 0) with a walk-on of 170, ... |
| `func_006FD540` | Job: shows room camera args[0] for args[1] frames with the player held (reaction 5) and the status menu closed, then gives the camera and the player back and ... |
| `func_006FD630` | Job: as func_006FD540, but at the end sets event flag args[2] as ours and leaves the camera forced |

Drafts that do not match the game yet: `func_0062E1D0`, `func_00639CF0`.

### [player_32_port_f2.c](player_32_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RelocKey` | Gives a character's byte unkBCD (what it holds is not known yet) |
| `func_005625B0` |  |
| `func_00562600` |  |
| `Actor_StartMotionIfNew` |  |
| `func_0056A330` |  |
| `func_0057A6E0` |  |
| `func_0058C3C0` |  |
| `func_0058D5F0` |  |
| `Actor_SetAction` |  |
| `func_00601BB0` |  |
| `play_reaction_motion20_until_completion_then_select_health_dependent_recovery` |  |
| `Health_GetReactChance` | The chance in per cent, by how much health is left: 4, 8, 20 or 80 |
| `Scissortail_ReactToHit` | What the scissortail does after a hit (Scissortail_PickNextStep and func_0062D0A0 hand over to it) |
| `probe_sideways_and_turn` |  |
| `func_00630E60` |  |
| `func_00630FE0` |  |
| `func_00631C50` |  |
| `func_00633B30` |  |
| `Char_ResetHeadLook` |  |
| `Char_IsAiming` |  |
| `Vec3_BlendSpeedingUp` |  |
| `func_0063A420` |  |
| `func_0063AAE0` |  |
| `Actor_FindByNumber` |  |
| `Char_LoadWhileHeld` |  |
| `Char_LoadWhileHeldB` |  |
| `Char_LoadWhileHeldC` |  |
| `func_006538F0` |  |
| `func_00653E60` |  |
| `Enemy_ChangeAction` |  |
| `func_0065B640` |  |
| `f2_func_0065B660` |  |
| `func_0065F590` |  |
| `Claim_ClearOwners` |  |
| `MotionEvents_00697BA0` |  |
| `func_006F3020` |  |
| `func_006F4D00` |  |
| `func_006F4D40` |  |
| `func_006F5500` |  |
| `func_006F5A10` |  |
| `func_006F64C0` |  |
| `func_006F6510` |  |
| `func_006F6830` |  |
| `func_006F6B80` |  |
| `Enemy_GoAfterTarget` |  |
| `func_006F74C0` |  |
| `Vec3_Set` |  |
| `func_006FC0C0` |  |
| `func_006FC0F0` |  |
| `Job_WaitForBitsSetFlag` |  |
| `func_006FD540` |  |
| `func_006FD630` |  |
| `func_006FE890` |  |
| `func_006FF600` |  |
| `func_00700190` |  |
| `func_00701A70` |  |
| `func_00703720` |  |
| `func_00703730` |  |
| `func_007046C0` |  |
| `func_00705060` |  |
| `func_00705530` |  |
| `func_00707740` |  |
| `func_00707EC0` |  |
| `func_00708D00` |  |

Drafts that do not match the game yet: `interpolate_position_smooth`.

### [player_33_f1.c](player_33_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `start_random_motion_c_variant` | Keeps the place of the character the NPC found, starts way 0xC with one of four variants at random and, when that ends, tells the others and moves the script on |
| `repeat_motion_c_variant_one_after_nearby_target_fcc_completion_candidate` | Waits in way 9 until a character is within 300 units, then starts way 0xC toward it (variant 1) and goes back to waiting when that ends |

### [player_34_f2.c](player_34_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00640100` | Resets an actor's per-room state when it changes rooms: clears its flags and speed, clears its twelve motion layers, clears the link words at 0xCF0 to 0xCF8 ... |
| `func_00641A80` | Action handler of a player: step 0 enters state 0x1A (byte 0x54B) and falls into step 1, which starts motion 0x205D, blending over 6 frames unless it comes ... |
| `func_00641C10` | The same steps as func_00641A80 with motion 0x205E, asking Zone_CheckLiftFloor with 1 |
| `func_00644680` | Action handler: step 0 enters state 0xD, step 1 starts motion 0x204B and starts adding up the root motion's x, step 2 adds each frame's move until the sum ... |
| `func_00645DD0` | Action handler for entering a door: step 0 enters state 0xB, requests the room owner when the actor has the byte at 0xABA, remembers the door spot from the ... |
| `func_00647490` | Action handler: step 0 refreshes the actor's class, moves it to its saved position and starts the effect, step 1 starts motion 0x205D or 0x205E by the action ... |
| `func_006481F0` | Action handler of a player: starts motion 0x205F (blending over 6 frames, or at once from motion 0x205C) and then plays it at the speed at 0xBC0 |
| `func_0064B9D0` | Action handler: steps 0 and 1 pick the motion by the action's step (0x48 or 0x49, the second possibly swapped for the value at 0xFF2 and with a random wait of ... |
| `func_0064C1B0` | Action handler of a player going to a door: step 0 keeps the spot at 0xABC and the heading at 0xAC8 and starts walking there, and steps go on until the player ... |
| `func_0064C340` | Action handler for leaving a door: on a motion change it restarts the action 1 step 0x4A; otherwise step 0 remembers the door spot from the actor's members and ... |
| `func_0064C4F0` | Action handler for a door jump: step 0 remembers the door spot and steps toward it; later steps start motion 0x1018, wait for it, fall until the actor reaches ... |
| `Char_PlayConditionMotion` | Action handler: picks the motion from the table D_00728F40 by the byte at 0xBB3 and the actor's condition (column 3 while flag 8 is set), starts it and waits ... |
| `func_00651290` | Action handler: step 0 enters state 0x80 and clears the speed vector, step 1 starts the motion reference D_0071E018; step 2 jumps to step 3 (motion 0x307B) ... |
| `func_006537A0` | Start of an actor that belongs to an enemy of kind 0x40: builds its matrix, hides it, sets its defaults and takes the first active enemy of that kind as its ... |
| `func_00653E70` | Moves the actor by its speed at 0x4E4, turned by its rotation, with only the height kept and scaled by 0xC58, times the factor at 0xF0 |
| `func_00654140` | Counts the visible enemies of kind 0x3F that are in action 2, for an actor whose variant byte at 5 is 2; 0 for any other |
| `func_006562A0` | Action handler that slides the actor to a saved place: step 0 divides the move at 0xCC8 and the turn by 10 frames and starts motion 2; step 1 applies them each ... |
| `func_00656420` | State dispatcher: on the first step it shows the enemy at its type's size and sets its collision mask and its value from D_00720940; every frame it runs the ... |
| `func_00656FE0` | The same state dispatcher for the state with the handlers at D_00720190; every frame it also raises flag 0x10 of the enemy's set and sets byte 0x32 to 0xFF ... |
| `func_00657680` | The same state dispatcher for the state with the handlers at D_007201B0; it sets byte 0x32 to 0xFF once the health is gone and only sizes the enemy in steps 0 ... |
| `func_00657A80` | Action handler of a dead enemy: step 0 clears its health and starts motion 0x13, turning it round when it came from motion 0x18; step 1 starts motion 0x14 ... |
| `func_00657D70` | Action handler: step 0 clears the actor's health, marks its enemy set and, in room 0xA variant 0x20, puts the actor at its fixed spot and raises event flag ... |
| `func_006582F0` | Action handler: step 0 shows the actor, restores its full health, sends the action record and, when func_0065A7E0 accepts, starts motion 0xA, otherwise it ... |
| `Enemy_PickNextAction` | Picks the enemy's next action: remembers the current action and step, clears the phases, runs the chooser for its variant (byte 5) and arms its timers |
| `func_00658F80` | Picks the enemy's next state: 1 step 0xD while it is more than 50 short of the x limit 11488, 2 step 5 when the player passes the interaction test, 2 step 6 ... |
| `func_006594C0` | Starts the answer to a hit: remembers the player the enemy holds, passes a pending 1 at 0xB36 on to that player as 6, works out which side the player is on, ... |
| `Actor_ChangeMotion` | Starts the given motion on the actor with the given start frame and a blend picked by the motion it comes from and goes to (20 into or out of 0x1F or from ... |
| `func_0065AB10` | Finds which of the three z positions in D_007201F8 is nearest to the actor, within 1000 |
| `func_0065AC00` | When the room is ours to run and the timer at 0xD28 is spent, notes which of the three z positions the enemy is nearest to and picks action 1 step 0xB or 0xC ... |
| `f2_func_0065B4E0` | Hides the actor, unless its variant byte at 5 is 2: while Options.scenario is 0x15 to 0x17 and the event flag numbered like the current room is set, and in ... |
| `func_0065C9F0` | Plays a sound once the actor's motion crosses `frame`: the base number plus 16 times the actor's variant (byte 5), plus a random offset below `count` when that ... |
| `func_0065FA00` | Frees the claim slots whose owner is gone: offline a character that is out of the game, online one that has left the session |
| `func_00677C70` | Walks the actor toward the point at 0xD84 and picks its next action when it is within 50 of it |
| `func_00678A10` | Step of a slow chase: plays its motion, keeps its goal and turns toward it at a quarter of the turn limit |
| `func_00679230` | The same steps as func_006562A0 over 20 frames, starting motion 3 when byte 0xCE2 says the place is far and motion 2 when it is near |
| `func_00679730` | The same grab step as Zombie_SecondGrabHold, for the grab that Zombie_FirstGrabConnect (f_chase2.c) starts |
| `func_006F4B70` | The same steps as func_006562A0 over 20 frames, starting motion 7 through func_006F7500 |
| `func_006F6060` | Action handler of a fall: plays motions 0x11, 0x14 and 0x17 in turn and then goes to action 4, step 1 when its set's byte 0x44 is 1 and step 0 otherwise |
| `func_006FF070` | Runs the handler for the actor's current step, unless byte 0xD6B is 0 and it can pick a target: then func_00702300 may start the next action when func_006FEF60 ... |
| `func_007024A0` | Looks behind the actor: takes the position of the player at D_24B2C4 as its goal (0xC60) and returns the number of the first of the four players that the ... |
| `func_007027C0` | The same steps as func_006562A0, starting motion 5 through func_00701F10 |
| `func_00708DA0` | The same steps as func_006562A0, starting motion 4 or 3 by byte 0xCE2 unless motion 0x6E or 0x6F already plays |
| `func_0070C5C0` | The same steps as func_006562A0 over 20 frames, with the motion routines func_0070E6D0 and func_0070E890 |

### [player_36_f2.c](player_36_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `dispatch_step_5D7DE0` | Runs the handler for the actor's current step; on the first tick it first sets the actor's alpha (0xCE7) to full and its 0x115 flag |
| `hold_actor_hidden_until_scene_ready` | Holds the actor hidden: step 0 hides it, step 1 ends the action when the scene flags ask for it, otherwise, once we own its room and the flag of its enemy set ... |
| `update_pose_following_effect` | Render work that follows an actor's pose: it starts with a 60 tick pause, then shows only while the source actor is in action 1 step 0xB6 or 0x40 with motion ... |
| `play_target_motion_then_respond` | While the actor has a target, plays motion 0x12 with a contact descriptor, waits for the animation (timed from a table) and then responds to the target |
| `dispatch_step_62C6B0` | Runs the handler for the actor's current step after flagging its enemy set (0x10), marking it when it has no health left and, on the first tick, showing it ... |
| `play_category_motion_then_follow_up` | Starts a category motion chosen by the action's variant, waits for the animation to end, then switches to the follow-up action |
| `play_reaction_then_enter_action_4` | Plays reaction motion 0x21 and, when the animation ends, switches to action 4 step 0 |
| `dispatch_step_62CF20` | Runs the handler for the actor's current step after marking it when it has no health left and, on the first tick, showing it with full colour |
| `run_reaction_motion_steps` | Reaction action: step 0 starts the motion (turning the actor a little when it was playing motion 0x23 or 0x24; an actor with no health left goes to step 2), ... |
| `Char_PickEndAction` | Sends the actor to its dying state or to a recovery state by its flags, drops what it holds and tells the others |
| `Player_GetVirusPercent` | Returns the current player's virus percentage |
| `test_actor_inactive_flagged_or_selected_action_one_response_states_candidate` | Tells whether the actor is hidden, flagged out, or in one of the action 1 states that must not be broken off |
| `nudge_actor_by_surface_offset` | Carries the actor along with the room object it stands on (one whose word at 0x2C is set), unless its flags forbid it; returns whether it moved |
| `func_00654900` | State dispatcher of an enemy's free actions: runs Enemy_UpdatePlayerInterest, which counts how often it came close to a player, looks for a target in steps 3 ... |
| `func_00651660` | Runs the per-frame update of every active actor in the list that is in the local player's room |
| `Npc_UnplaceModel` | Marks the first free record of an NPC model as not placed (File 2 skips records with the byte at 3 set) |
| `func_006E7BD0` | Once, hands the player's actor the interaction proxy named by the job (its own position and heading become the place to stand), then waits 150 frames and ends ... |
| `func_006F2010` | Puts the actor into its start pose: builds its matrix from its rotation, clears its counters and flags and starts action 4 (hidden) when event flag 0x55 is up, ... |
| `func_006F5200` | Moves to the next action step, sets a blend length from the frame rate and spreads its velocity and the return to level pitch over that time |
| `func_006F5440` | Keeps the actor at or above its floor limit, finds the floor 500 units above its position down to it, and starts func_005B29C0 when it dropped through that ... |
| `Enemy_EnterActionStep` | Saves the actor's action and substate, enters a new action and substate and sets its control value (0x20 in action 10, 1 otherwise) |
| `func_006FD260` | Starts effect 12 at four positions, giving each the job's first two values, then ends the job |
| `func_006FF560` | Returns 1 while motion 0x82 is between frame 0 and 28 or motion 0xD3 is between frame 150 and 168, otherwise 0 |
| `func_00701590` | Samples a node's first route point, which it does not use, and updates the actor's record with a random descriptor index 0 to 7 |
| `func_00702570` | Tells whether the actor's motion at 0x1F2 is 0x6E, 0x6F or 0x70 and differs from the one at 0x212 |
| `func_00702B90` | Applies the actor's two stored angle triples (at 0xD2C and 0xD3E) to model nodes (the first to the node at 0xD3D and to node 4, the second to the node at ... |
| `func_007037C0` | Runs the handler for the NPC's current phase (four phases) |
| `func_00704EA0` | Runs the handler of the actor's current step; while the byte at 0xD6B is 0 and it finds a target it goes to Thanatos_PickAttackSecondCopy or func_007086A0 ... |
| `func_00705610` | Follows the actor's target: with no target runs func_00708430; when the target gate admits it hands over to Thanatos_PickAttackSecondCopy; otherwise runs the ... |
| `func_00708A10` | Same test as func_00702570, for another kind's table |
| `func_00708F90` | Counts the frames in which func_00708350 holds and after 30 of them sets byte 0xC54 to 0x47 and starts again |
| `func_00709220` | Same as func_00702B90, for another kind |
| `func_00709800` | Step 0 sets the x and z scales to 1.0 and calls func_00709C60, step 1 runs func_00709E40, any other step hides the actor |
| `func_0070EBA0` | Looks up the first live actors of kind 0xF and 0x2A in the actor list and links them at 0xD38 and 0xD3C when not linked yet |
| `func_0070F9B0` | Switches the actor to action 4 (step 2 when it has no health left, step 0 when func_0070FC40 allows); returns 1 when it switched |
| `func_00702220` | Thanatos_PickSpottedAction's copy without the room check and with its own random pick (D_24B2C8) and counter (D_24B2D0): picks one of sixteen actions at random ... |
| `func_00705AA0` | 1 when the target in D_24B2EC should be dropped: a player or NPC who is out of the game, has bit 0x400 or 8 of 0xBB8 set or is in motion kind 0xA; any other ... |
| `func_007086A0` | Thanatos_PickSpottedAction's copy without the room check and with its own random pick (D_24B2F0) and counter (D_24B2F8): picks one of sixteen actions at random ... |
| `func_0070F8F0` | Whether, in motion 0 or 1, neither linked actor (kinds 0xF and 0x2A) is in motion 1 or 2 (a missing one counts as not) |
| `func_0070FDC0` | Wakes the first live actor of kind 0x3E whose unk4 is id: one frame less on its timer than this one, its angles cleared and, when byte 0xC56 names a player in ... |

### [player_37_f2.c](player_37_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005D5220` | Starts motion 1, then sends the actor to action 1, substate 9 when the animation ends |
| `func_005D52A0` | Starts motion 0 and counts down the actor's wait, then runs its next step |
| `func_005D5890` | Starts motion 0xC, then sends the actor to action 1, substate 6 when the animation ends |
| `func_005D7A70` | Starts motion 0x15 and clears the actor's counter, then runs its next step when the animation ends |
| `init_actor_frame_counts` | In step 0 sets the byte at 0xCE5 to 30 and the timer at 0x12 to half a second (15 or 30 frames, by the 30-frames option); always returns 0 |
| `Effect_SpawnUnderOwnerPeriodically` | Render work that, while its owner is flagged 2, in this room and above the height at 0x184 (tested when unk188 is 1), creates effect 7 at the owner's floor ... |
| `func_0062AAB0` | Walks after the target in motion 8: turns toward the goal (or the target, when gNavNodeCount is 0) by at most unkBDA a frame, and answers the target when the ... |
| `func_0062AC70` | Walks after the target in motion 9: turns toward the goal (or the target, when gNavNodeCount is 0) by at most unkBDC a frame, and answers the target when the ... |
| `dispatch_step_62D530` | Runs the handler for the actor's current step after setting the actor's flags and, on the first tick, its full colour |
| `load_spawn_table_and_place_actors` | Loads the table of start positions and places every active actor that has not started yet at the position and heading its slot names |
| `func_006511E0` | Takes one thing out of the room's thing list, queues it in D_00386BA0 (up to 10) and clears its 0x1180 bytes, keeping its kind |
| `func_00652820` | Finds the active entry of the first list (gNpcList) whose character byte is who |
| `func_006757F0` | Starts the actor's chosen motion (re-picking it unless the actor came from the matching state) and clears its counters |
| `func_006783F0` | Moves to the next phase and starts motion 0x13 |
| `f2_func_00678E60` | Plays motion 0x13 and waits for the target to be near, then counts down a wait and moves the actor to action 4 |
| `func_00678FE0` | Plays motion 0x12 and waits for the target to be near, then counts down a wait and moves the actor to action 4 |
| `func_00679180` | Moves to the next phase and starts motion 0x13 |
| `func_00679920` | When the animation reaches its end, moves to the next phase and starts motion 0x29 with a count of 4 |
| `func_006F21E0` | Starts the given motion (with a blend unless the actor is in action 0) or ticks it when it is already playing |
| `func_006F3080` | Idles with motion 0 for a random number of loops, then picks the next idle step (func_006F6CE0) |
| `func_006F3200` | Idles with motion 1 once, then picks the next idle step (func_006F6CE0) |
| `func_006F38F0` | Idles with motion 6 for a random number of loops, then picks the next idle step (func_006F6CE0) |
| `func_006F42C0` | Slides the actor up to a height limit while its rotation eases back, then moves to action 5, substate 3 |
| `func_006F6550` | Plays motion 0x15 on the actor and restarts it when told to |
| `func_006F6850` | Keeps the actor hidden until its record is active, then shows it, starts motion 7 and turns it each frame |
| `func_006F6CE0` | Saves the actor's action and picks the next substate of action 1: one of the other two in its D_0074ECE0 row (by unkB9F), or 9 when the substate was 7 or more |
| `func_006F70A0` | Reads the enemy's step when it has a target and is in action 1; nothing uses it |
| `func_006F70D0` | The same timer set-up for the other actor kind |
| `func_006F7430` | Puts the actor in action 3 and picks its substate from the given kind and whether it has a flag set |
| `func_007036D0` | Sets the actor's mode to 2 and its first state byte to 1 |
| `func_00703740` | Runs the NPC's command sequence while it lives; when it is hurt or dead, sets its state and sends the change |
| `func_007039B0` | Sets flag 0x4000 on the actor and clears bit 0 of its control value, then runs the next step when the actor is idle |
| `func_0070BCC0` | Starts motion 0 and counts down the actor's wait, then runs its next step |
| `func_006F2740` | Wild Things' enemy-set operation: runs a route record of kind x 0 or 1; y 0 starts it, y 1 moves it on (as Route_StepKind0Record, with a second kind) |
| `func_006F7500` | File 2's second copy of Crow_SetMotion, which this actor calls: changes motion only when it is playing a different one; action 1 blends for five frames per ... |

### [player_38_f2.c](player_38_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `U16Val` |  |
| `func_0055B610` | Returns 10 for a distance up to 100 units and one more for every 10 units beyond that (40 at 400) |
| `dispatch_scene_record_operation` | Runs the scene's own record operation for the five scenes (6, 10, 15, 26 and 40) that have one |
| `func_00579820` | Updates the enemy's interest in the players, shows it in full colour on its first frame, runs the handler for its substate and turns model bone 3 one step ... |
| `func_00579BE0` | Shows the enemy in full colour on its first frame, runs the handler for its substate and turns model bone 3 one step back |
| `func_0057A4D0` | Clears the enemy's wait; in action 4, substate 0 it gets the wait gGameDifficulty's difficulty gives for byte 0xC47 |
| `func_0057E600` | Takes the cached candidate as the target when it is a player or an enemy (class 0 or 1) and answers 1, else clears byte 0xB36 and answers 0 |
| `Thing_RunDash` | Dashes ahead in motion 0xA with its contact bodies attached |
| `Thing_RunStrike` | Strikes with the contact bodies attached for the length of the motion; when the hit lands it goes to action 1, substate 0xF (before frame 60 of the motion) or ... |
| `Thing_RunCollapse` | Collapses: on entering it clears the health, sets the room flag 0x34 (outside room 27) and the reaction settings, then waits out the motion |
| `adjust_actor_signed_health_with_mode_clamp_and_zero_result_candidate` | Changes a character's health by delta: mode 0 hurts (returns 1 when it reaches 0), mode 1 heals up to the maximum |
| `Char_ChangeVirusGauge` | Adds (mode 0) or removes (mode 1) virus gauge for the player character being updated; a type 1 character is ignored |
| `Char_TouchZones` | Triggers the zones around a character: what 0 at its feet, 1 in front (further for kind 6), 2 the polygon-exit proxy in front, 3 close in front |
| `func_00637630` | Settles a character after its move: pushes it out of the walls (keeping how far it moved in unkCF4), puts it on the floor under it, half way there each frame ... |
| `Char_IsFloorKind1Ahead` | Checks the floor at a point 30 units ahead of the character (behind it while it moves backwards) and 50 up: 1 when it is a kind-1 floor within 50 of the ... |
| `hand_actor_over_to_target` | Hands the actor over to its target: saves its action, clears its steps and runs the handler its byte at 5 selects; with a score below 250 (0xC00) it calls ... |
| `func_00661890` | Makes an effect of the kind that resource id has in the resource table; returns it, or NULL |

### [player_39_f2.c](player_39_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740` | Starts the motion on every track of the actor's bank |
| `func_0058B600` | Returns the sum of four 16-bit counters |
| `func_005DA920` | Returns entry i (0 to 11) of a halfword table, or 0 when out of range |
| `optionally_send_scene_ack_tuple_then_apply_local_ack_candidate` | Sends the scene acknowledgement tuple (kind 0x10 and five halfwords) when the session sub-mode is 1 or 2 and the local slot has not acknowledged, then applies ... |
| `func_006F75E0` | Sets the two flags that tell whether the actor is far from or close to its target, by its motion and the distance |
| `func_006FA8A0` | Builds the four entries of the code menu's table: a mark that shows the selected one and a glyph for each digit |
| `func_005719B0` | Ends a job: tells the actor it is done when the job's count is 0, clears the player flags it set and clears the job |
| `func_006FD2F0` | Runs the job's handler for its kind: from the second table offline for players other than the first |
| `func_00703650` | Clears the NPC's counters and command bytes, puts it in action 0 and shows it |
| `func_00703A60` | Saves the NPC's position, facing, room and value unk1150 in its D_003614F0 record |
| `func_00710E20` | Runs the job's handler for its kind: from the second table offline for players other than the first |
| `func_00714760` | Runs the job's handler for its kind: from the second table offline for players other than the first |

Drafts that do not match the game yet: `construct_auxiliary_actor_with_alternate_behavior_and_optional_child_slot`.

### [player_41_f2.c](player_41_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0062B5F0` | Moves the actor to its saved position and heading over 20 frames, playing motion 9 (far) or 8 (near), then puts its saved action back |
| `func_0065B580` | When the actor's saved action is 1 and its step one of those listed, works out the way and the turn back to the saved position; returns 1 when it is between 10 ... |
| `func_006F77F0` | Applies the pending deltas of a variant E actor: builds its matrix from its three angles (the turn-angle builder unless its first state byte is 2), moves the ... |
| `func_006F78F0` | Traces a segment of `length` forward from a variant E actor's position, turned by its pitch and its heading plus yawOffset, against the room; when it hits, ... |
| `func_006FC230` | Job: goes on to state 3, keeping the state it was in as its step, while the character has flag 0x40 of unkBA4 (a partner also has to be in room unk22); ... |
| `func_007100D0` | When the actor's saved action is 1 and its step one of those listed, works out the way and the turn back to the saved position; returns 1 when it is between 10 ... |
| `func_006F7F80` | A task that sinks an effect: after `delay` frames it finds the effect of kind `id` and moves it down by -200 / 60 a frame for 60 frames, then ends |
| `func_006FCFF0` | Job: ends at once for a computer partner; otherwise sets event flag args[0] as the player's when script counter 0 has reached the time D_0074FD60 gives for the ... |

### [player_41_port_f2.c](player_41_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_SlideToSavedPos` |  |
| `func_0065B580` |  |
| `Actor_ApplyPush` |  |
| `Actor_ProbeForward` |  |
| `func_006F7F80` |  |
| `Job_WaitForActor` |  |
| `func_006FCFF0` |  |
| `Enemy_IsNearSavedPlaceB` |  |
| `Task_FadeKindEffects` | Fades the first effect of each of eleven kinds in or out over half a second, or at once, and frees itself when all are done |

### [player_42_f2.c](player_42_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00653730` | Sets the actor's flags, runs the handler for its action, and then its next step when its flag byte is clear |
| `func_00659FD0` | Starts the actor's motion: motion 0x16 from frame 350 in action 4, substate 4, otherwise motion 0 |
| `func_006FEC20` | The same steps as func_00704A70 for another enemy kind, with a one frame wait at the end, after which it goes back to action 1 |
| `func_006FEDF0` | Action handler: step 0 turns the actor toward the point at 0xC60 by the shorter way (motion 6 or 7), step 1 keeps turning until the point is in view and then ... |
| `func_00704A70` | Action handler of a turn round: plays motion 8, waits a frame, flips the heading and plays motion 9 from frame 4, waits 60 ticks (over gFrameStep) and then ... |
| `func_00704C20` | Same as func_006FEDF0 for another actor kind, starting the motions through func_00708360 and ending with motion 3 |

### [player_43_f2.c](player_43_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00660FD0` | Sends the 5-byte message (id, 8, local player, 0, local player) with command 6 |
| `func_006FFCC0` | Returns 1 when the player record in D_24B2C4 is in play and not busy, or the actor's byte at 0xC4A when that record's type is not 0 or 1 |
| `func_00705F50` | Moves the actor toward its target when one is picked, otherwise runs the handler for its current phase |
| `func_006FFC20` | Returns 0 while the player record in D_24B2C4 is in play and not busy, else 1; for a record whose type is not 0 or 1, 1 when the actor's byte at 0xC4A is 0 |
| `func_00705B40` | Returns 1 when the player record in D_24B2EC is in play and not busy, or the actor's byte at 0xC4A when that record's type is not 0 or 1 |

Drafts that do not match the game yet: `func_00661020`.

### [player_44_f2.c](player_44_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_007025B0` | Returns whether the straight path from a point 20 units above the actor to the other actor is blocked on the first collision grid |
| `func_00708A50` | Returns whether the straight path from a point 20 units above the actor to the other actor is blocked on the first collision grid |
| `func_006F5390` | Moves the actor by its velocity (0xD18) and the velocity by its acceleration (0xCC); when the animation ends, turns it half a circle and starts the next motion |
| `func_006F52C0` | Moves the actor by its velocity (0xD18) and the velocity by its acceleration (0xCC) and tips it by its pitch step; when the count at 0xE runs out it levels the ... |
| `func_0070DD70` | Sends the actor to func_0070D990 when gNavNodeCount is not above 0 or it is within 500 units of the fixed point; otherwise starts step 4 when the point is ... |

### [player_45_f2.c](player_45_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `test_and_apply_related_actor_interaction_admission_candidate` | Tells whether a related actor may start interacting with character p: it must be in range and view, not blocked, and either close and flagged or not hidden by ... |
| `test_actor_flags_and_mode_specific_resource_action_blocking_candidate` | Tells whether the character cannot start the resource action `what` now: a busy status, a wrong action step, or a step that blocks it |
| `select_actor_target_response_then_adjust_approach_turn_and_restore_phase` | Reacts to the character's target: an idle or roaming step while the set is quiet or its score for the target is low, else the chosen response, then the ... |
| `set_actor_ba0_state_bit_and_initialize_mode_two_random_counters_candidate` | Sets the state bit for mode 1, 2 or 4 of the character's status; mode 2 also seeds its two random countdowns (halved in the second room variant) and starts the ... |

### [player_46_f2.c](player_46_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_TakePendingHit` | Applies the hit this character took this frame: a fall into a pit kills it, a bleeding character loses reserve health, otherwise it takes the damage and reacts ... |
| `MotionEvents_007102B0` | Motion events of things of kind 0x2C (D_00718320): the sounds, attacks, effects and camera shakes of each motion as its listed frames pass, then, while it ... |
| `func_00710C10` | Shakes the camera by entry idx of D_0024A610 when the thing's motion passes the frame |
| `func_00710C80` | Moves the first or second phase of the thing into its next mode when its motion passes the frame: kinds 0 and 1 start mode 2 (when it was in mode 1), kind 2 ... |
| `func_00710D60` | Starts effect `effect`, at full size and tinted by D_00750AE0, at the thing's bone `bone` (at its own height) when its motion passes the frame |

### [player_47_f2.c](player_47_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `actor_action_one_states21_22_motion` | Plays the list of motions of action 1 step 0x21 or 0x22, turning a remote player by the stored step meanwhile, then returns the character to idle |
| `func_00703840` | Clears the actor's transition bytes and counts one more transition |
| `func_00703860` | Raises flag 0x4000, resets the step and shows the actor when flag 0x8000000 is clear, and runs the two follow-up steps when bit 0x400 of the global flags is set |
| `func_007038F0` | Sets the actor up for the pose 0x65B in state 8 and runs the two follow-up steps |

### [player_48.c](player_48.c)

| Function | What it does |
|---|---|
| `combine_items` | Combines two held items: a recipe that applies at once is done on the spot, anything else starts the combine action on the actor |
| `func_0064A660` | (empty) |
| `func_0064A6E0` | Calls Char_StepFaceMotions |
| `request_sound_crossings_for_primary_clip67d440_family_candidate` | Plays the sounds of the primary motions of the 67d440 actor family as their listed frames pass |
| `claim_timed_slot` | Claims or releases a player's timed slot and, in a running session, sends the new state to the other players |
| `tick_follow_effect` | Tick of an effect that follows a matrix and carries parts: copies the followed matrix, applies the offset, restarts when asked and evaluates the parts' scalar ... |
| `Effect_PlaceChildPartFromTrack` | Places a child part of an effect from the effect's track number id (counted from 1): its translation (turned by the matrix the effect follows), angles and ... |
| `Effect_TickFacingCamera` | Tick of an effect that faces the camera: its offset is turned by a basis built from the camera's view direction and up vector and placed at the camera, and its ... |
| `func_006511E0` | Takes one thing out of the room's thing list, queues it in D_00386BA0 (up to 10) and clears its 0x1170 bytes, keeping its kind |
| `initialize_command_state_one` | Marks the actor's record (D_003614F0) with flags 9, clears the action bytes and the held state, and selects the script start from the byte-0x1040 word: 0x28 ... |
| `enter_command_state_two` | Sets the NPC's command state to 2, shows it and runs its related record retry sequence |
| `tail_enter_command_625930_without` | Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments |
| `tail_enter_command_625c50_from_6bda50` | Calls tick_actor_route_endpoint_and_room_transfer_sequence_candidate with its arguments |
| `tail_enter_command_625670_from_6bda50` | Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments |
| `tail_route_actor_motion_10a4_from_6bda50` | Runs the NPC's related record retry sequence |
| `actor_6bda50_command_state_four_noop` | (empty) |
| `advance_class64_script_phase` | Moves an NPC's script on one phase and clears its sub-phase state |
| `select_motion_nine` | Puts the actor in action 2, mode 9 and, when its partner is within 300 units, tells the others and moves the script on |
| `steer_motion_seven` | Walks to one of five fixed script positions chosen by idx; when within 100 units, publishes the transition message and advances the class 64 script phase |
| `steer_motion_two` | Walks to the fixed script position (D_006FB840); within 100 units it publishes the transition message and advances the class 64 script phase |
| `recompute_near_fixed_position_motion_e_state_and_stage_second_point_candidate` | Walks to the fixed script position (D_006FB850) while more than 50 units away |
| `return_zero_o2_terminal_adapter` | Returns 0 |
| `Char_UseHandItemAtDoorSpot` | The last entry of the player's scripted action table: walks to the door spot (standPos, standHeading), plays motion D_0023B3E8 with the top flag of the item in ... |

### [player_become_zombie_port_f2.c](player_become_zombie_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Player_BecomeZombie` | A player's virus gauge is full: the character dies and is out of play (its gauge set to the maximum) |

### [player_disassociate_item.c](player_disassociate_item.c)

| Function | What it does |
|---|---|
| `admit_resource_disassociation_action_and_clear_matching_current_equipment_candidate` | Starts dropping or giving item `slot` (motion 0x15, action 1 step 0x24) and sends event 2, returning 1 when the room item is inactive or the character cannot ... |

### [player_head_look_f2.c](player_head_look_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_UpdateHeadLook` | Turns the head for a frame, by mode: 0 back to the motion's own turn, 1 at the nearest enemy in view within 1000, another one after a while, 2 at the room's ... |

### [player_helper_actor.c](player_helper_actor.c)

| Function | What it does |
|---|---|
| `construct_auxiliary_actor_with_alternate_behavior_and_optional_child_slot` | Creates an auxiliary actor of kind `kind` (health, size and look from gNpcModelTable); mode 1 also claims one of the four attachment slots |

### [player_npc_pool_port_f2.c](player_npc_pool_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Npc_Alloc` |  |
| `construct_auxiliary_actor_from_owned_template_and_standard_callbacks` |  |
| `select_actor_attached_resource_candidate` |  |
| `func_005E91A0` |  |
| `func_00652AC0` |  |
| `Npc_PlaceFromScenario` | Places the room's NPCs from their 64 records (D_003614F0): each placed record (flag 1) whose model the room loads becomes an NPC with the record's place, ... |
| `func_00651660` |  |
| `func_00651340` |  |
| `Npc_FindRecord` |  |
| `func_00652360` |  |
| `Npc_PlaceModel` |  |
| `Npc_PlaceModelVariant` | Places the NPC whose record has this model and variant, with nothing asked of it; one that only comes at times is left out by chance |
| `set_inactive_auxiliary_descriptor_room_position_and_heading` |  |
| `Npc_UnplaceModel` |  |
| `Npc_FindByModel` |  |
| `Npc_DispatchCommandStep` |  |

### [player_param_tables_f1.c](player_param_tables_f1.c)

**File 1 only.**

### [player_param_tables_f2.c](player_param_tables_f2.c)

**File 2 only.**

### [players_after_update_f2.c](players_after_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Players_AfterUpdate` | After the players' update: what they hold, their zones, head look and face, and the numbers of the score of our own |

### [push_walk_steps.c](push_walk_steps.c)

| Function | What it does |
|---|---|
| `Char_ChoosePushStep` | Picks the walking step that fits how a character is moved to a place (pushStep a frame, pushTurn for its heading): standing, turning on the spot, walking ... |

### [reaction_steps.c](reaction_steps.c)

| Function | What it does |
|---|---|
| `Reaction18_EnterStep12` | Puts the character into step 0x12 of action 1, saves where it starts and sends its state to the other players; slot 24 (0x18) of the reaction table |
| `Reaction21_EnterAction3Step13` | Puts the character into step 0x13 of action 3, saves where it starts and sends its state to the other players; slot 33 (0x21) of the reaction table |
| `Reaction02_EnterStep1D` | Puts the character into step 0x1D of action 1, saves where it starts and sends its state to the other players; slot 2 of the reaction table |
| `Reaction03_EnterStep1A` | Puts the character into step 0x1A of action 1, saves where it starts and sends its state to the other players; slot 3 of the reaction table |
| `Reaction04_EnterStep6B` | Puts the character into step 0x6B of action 1, saves where it starts and sends its state to the other players; slot 4 of the reaction table |
| `Reaction0F_EnterStep70` | Puts the character into step 0x70 of action 1, saves where it starts and does not send its state; slot 15 (0xF) of the reaction table |
| `Reaction11_EnterStep6C` | Puts the character into step 0x6C of action 1, saves where it starts and does not send its state; slot 17 (0x11) of the reaction table |
| `Reaction14_EnterStepC2` | Puts the character into step 0xC2 of action 1, saves where it starts and sends its state to the other players; slot 20 (0x14) of the reaction table |
| `Reaction15_EnterStepC3` | Puts the character into step 0xC3 of action 1, saves where it starts and sends its state to the other players; slot 21 (0x15) of the reaction table |
| `Reaction1B_EnterStepCE` | Puts the character into step 0xCE of action 1, saves where it starts and sends its state to the other players; slot 27 (0x1B) of the reaction table |
| `Reaction1D_EnterStep61` | Puts the character into step 0x61 of action 1, saves where it starts and sends its state to the other players; slot 29 (0x1D) of the reaction table |
| `Reaction1E_EnterStep39` | Puts the character into step 0x39 of action 1, saves where it starts and sends its state to the other players; slot 30 (0x1E) of the reaction table |
| `Reaction1F_EnterStep7F` | Puts the character into step 0x7F of action 1, saves where it starts and sends its state to the other players; slot 31 (0x1F) of the reaction table |
| `Reaction20_EnterStep80` | Puts the character into step 0x80 of action 1, saves where it starts and does not send its state; slot 32 (0x20) of the reaction table |
| `Reaction2A_EnterStep41` | Puts the character into step 0x41 of action 1, saves where it starts and sends its state to the other players; slot 42 (0x2A) of the reaction table |
| `Actor_EnterStepB6` | Puts the character into step 0xB6 of action 1, saves where it starts and sends its state (message kind 1); it is not in the table, func_0061FFC0 calls it ... |
| `Action1_RunStep12` | File 1 only |

### [receive_char_update.c](receive_char_update.c)

| Function | What it does |
|---|---|
| `Char_ReceiveUpdate` | Takes over a message another machine sent about character number `from` (1 to 4) or an NPC it runs, by kind: 1 its whole state, 2 where it is, 3 the door it ... |

### [recovery_prompt_f1.c](recovery_prompt_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Job_RollRoomPairFlags` | Job: rolls this game's random flags |
| `Job_AskThenRecoverPlayer` | args[1] is the question |
| `FlagCode_Test` |  |
| `FlagCode_TestBit` |  |
| `Job_RunCodeMenuForTwoFlags` | Runs the code menu while the room offers it (bit 22 of the second event flag word): confirm, edit, then compare the digits with the code picked by player flags ... |

### [reload_steps.c](reload_steps.c)

| Function | What it does |
|---|---|
| `Char_StepCombineItems` | Loads one item with another, both picked on the item screen (loadItem, loadWith; action 1, step 0x40) |
| `Char_StepReload` | Loads the weapon in hand (action 1, steps 0x38, 0x3E and 0x3F) from what the character carries: a whole magazine if it has one, else round by round, with the ... |

### [scripted_actor_motion.c](scripted_actor_motion.c)

| Function | What it does |
|---|---|
| `initialize_or_advance_scripted_actor_motion_and_apply_pending_track_two_motion` | Starts a scripted actor's motion on its first step and advances it afterwards, applying a pending second track motion |

### [send_char_update.c](send_char_update.c)

| Function | What it does |
|---|---|
| `serialize_actor_state_message_candidate` | Sends the other machines a message of a kind about a character this one runs (our player, or an NPC whose status says so): 1 its whole state, 2 where it is, 3 ... |

### [shoulder_partner.c](shoulder_partner.c)

| Function | What it does |
|---|---|
| `Char_ShoulderPartner` | Action 1, step 0x97: waits for the partner, steps beside it while both turn, plays the motions that put its arm over the character's shoulder, and goes on to ... |

### [shoulder_partner_steps_f2.c](shoulder_partner_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_TurnWithPartner` | Turns the two about the place between them, faster for a player with status flag 0x800000, and puts both where they belong |
| `Char_StepLeanOnPartner` | Steps 0xA3 to 0xAC: is held at the shoulder by its partner, with some health back when it lay on the floor, and comes off when the partner lets go |

### [shoulder_partner_steps_port2_f2.c](shoulder_partner_steps_port2_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_TurnWithPartner` |  |
| `Char_StepLeanOnPartner` |  |
| `Char_StepSupportPartner` | Walks with a partner on the shoulder: stands again when the partner is gone, let go, dead or in another room; else plays both motions together, by the way it ... |

### [sphere_capsule.c](sphere_capsule.c)

| Function | What it does |
|---|---|
| `hit_sphr_sphr` | Whether spheres (a, ra) and (b, rb) touch |
| `Coll_SphereCapsule` | Whether a sphere at center of radius sphereRadius touches capsule cap; if so out is where the center is pushed out to (the capsule's radius from its axis, or ... |

### [step_to_door_spot.c](step_to_door_spot.c)

| Function | What it does |
|---|---|
| `turn_left` | How far a character still has to turn |
| `Char_StepToDoorSpot` | Brings a character to the spot (moveStart) and heading (moveHeading) from which it goes through a door, a step a call; `how` is 0 when it walks, 1 to slide ... |

### [vec_blends_with_speed_f2.c](vec_blends_with_speed_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `interpolate_position_smooth` |  |
| `Vec3_BlendSpeedingUp` | Finds the point between two that is reached at a time, faster and faster |

### [walk_through_door_steps_f2.c](walk_through_door_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `stand_on_floor_at` | Finds the floor at `spot` for the character, who stays where it is |
| `hold_model_back` | Draws our own character where its model still is on the way |
| `draw_model_back` | Holds the model back by the way that is left |
| `hold_until_there` | Lets the model come after the character; there, it goes on with its next step |
| `Char_SlideToDoorSpot` | Goes to its place at a door by sliding there while its motion plays |
| `Char_WalkThroughDoorAndLeave` |  |
| `Char_StepWalkInFromDoor` | Steps 0x2C and 0x68: comes in through a door |
| `Char_StepProbeWalkTo` |  |
| `Char_StepCrawlUnder` |  |

Made by `tools/signs.py`.
