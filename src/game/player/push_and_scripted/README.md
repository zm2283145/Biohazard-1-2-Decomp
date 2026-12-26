# Push and scripted

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [player](..) > **push and scripted**

**This folder:** Pushing objects, holding and releasing others, scripted walking.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [push_and_scripted.c](push_and_scripted.c)

| Function | What it does |
|---|---|
| `func_005F7770` | Returns 0 |
| `func_005F7780` | Returns 0 |
| `roll_gauge_boost_or_reset` | In its third step an actor either gains 15 on its gauge (up to 100) and says line 0x16, or loses the gauge and says line 0x17, on a coin flip; returns 1 when ... |
| `actor_category_zero_transition_predicate_candidate_005F7CA0` | A player's zone and idle checks; returns 1 when they started an action |
| `actor_category_zero_transition_predicate_candidate_005F7CE0` | A player's zone and idle checks; returns 1 when they started an action |
| `actor_category_zero_transition_predicate_candidate_005F7D20` | A player's zone and idle checks; returns 1 when they started an action |
| `func_005F7D60` | Returns 0 |
| `route_actor_by_stick` | Moves the character through phases 2 to 4: leaves phase 2 on button 0x80 or once the stick's y is above -0x40, ends phase 3 at frame 10 of the second motion, ... |
| `actor_category_zero_transition_predicate_candidate_005F7E80` | A player's zone and idle checks; returns 1 when they started an action |
| `actor_category_zero_transition_predicate_candidate_005F7EC0` | A player's zone and idle checks; returns 1 when they started an action |
| `steer_actor_yaw` | In phases 0xA and 0xB turns the character by the left and right buttons (bits 8 and 4) and ends the phase when a held button is released; returns 1 when the ... |
| `gate_actor_phase4_5_exit_by_gauge_cap_and_ce2_pair_candidate` | Ends a held action whose count reaches the character's limit or whose control is let go; in sub-step 5, below the limit, lets o walk off once the motion allows ... |
| `route_actor_phase2_3_request_release_to_phase5_or_action2f_candidate_005F8110` | When control 0x10 or 0x440 is let go, ends the held action: from sub-step 2 with its closing motion, from sub-step 3 with step 0xF |
| `actor_category_zero_transition_predicate_candidate_005F81F0` | A player's zone and idle checks; returns 1 when they started an action |
| `actor_category_zero_transition_predicate_candidate_005F8230` | A player's zone and idle checks; returns 1 when they started an action |
| `actor_category_zero_transition_predicate_candidate_005F82E0` | A player's zone and idle checks; returns 1 when they started an action |
| `play_resource_flagged_descriptor2d5` | Plays motion D_006DC118 with the door's model moving along and the top flag of the item in hand's object set, then turns half round and goes on to step 0x6D. ... |
| `play_resource_release_descriptors2d7_26e` | Plays motion D_006DC120 with the door's model moving along and the top flag of the item in hand's object cleared, turns half round with motion D_006DC140 and ... |
| `snap_saved_target_and_loop_descriptor2d4` | Puts o at the door's spot and heading at once and holds motion D_006DC130 there |
| `delay_resource_release` | Waits 30 frames, then plays motion D_006DC148 with the top flag of the item in hand's object cleared and a sound at frame 16, and stands |
| `steer_states77_78_79` | Steps 0x77 to 0x79 of action 1: holds the moving motion D_006DC188 going straight on (0x77) or turning one way or the other (0x78, 0x79); interrupted, it goes ... |
| `steer_states7a_7b_7c` | As steer_states77_78_79, for steps 0x7A to 0x7C and motion D_006DC190 |
| `align_then_play_descriptor399` | Goes to a spot, plays motion D_006DC1D0 without a shadow and goes on to step 0x81 |
| `play_descriptors39c_39e_clear_mask2` | Plays motions D_006DC1F0 and D_006DC200 without a shadow, then stands |
| `play_side_motion_and_classify_collision` | Moves sideways (step 0x82 to one side, others to the other) without a shadow; what the probe to that side finds stops the movement or sends o on to step 0x80 |
| `Char_WalkToSpotThenPlayDoorEntry` | Starts an interaction at a door: walks to its spot (unless within 40), plays the entry motion (one for door type 0x18 and one for the others) while sliding ... |
| `finish_interaction_then_loop_ab9_pair` | Ends an interaction and holds its waiting motion, one for door type 0x18 and one for the others |
| `clear_interaction_flags_play_ab9_pair` | Leaves the zone it was using, plays the second motion of finish_interaction_then_loop_ab9_pair's two sets and stands |
| `loop_ab9_pair_descriptor_plus_three` | Holds the third motion of the same two sets |
| `play_ab9_pair_descriptor_plus_four` | Plays the fourth motion of the same two sets, then stands |
| `func_005FABC0` | Plays motion D_0023AC48, then stands |
| `Char_StepReleasePair` | Releases a paired actor: plays the release motion and clears the hold flag on both characters |
| `Char_StepGetRevived` | Gets up after a partner's help: a dying character (status 8) becomes danger and, at 0 health, gets 10 to 19 back; the local player counts it in D_0038968C and ... |
| `validate_room_object` | Turns o square to the grid and holds motion D_006DC360 at a room grid object; when the object is gone o stands |
| `validate_room_object_play_descriptor21c` | Plays motion D_006DC368 at a room grid object; when the object is gone o stands |
| `request_room_object_sound` | Plays the room grid object's sound and motion D_006DC370, sends request 4 about the object, then stands |
| `send_object_action4_play_descriptor21d` | Sends request 4 about the room grid object o uses, plays motion D_006DC378, then stands |
| `finish_shared_room_object_descriptor21b` | Ends o's push of a room grid object: turns o square to the grid and holds motion D_006DC388; when the object is gone o stands |
| `play_visual36_descriptors125_126` | Plays motions D_006DC3B0 and D_006DC3B8 one after the other, then stands |
| `hold_visual1e_secondary_descriptor` | Holds motion D_006DC410 on top of the standing one until sub-step 0xFF, then plays D_006DC418 and stands; the standing motion is the unhurt one whatever its ... |
| `actor_action_two_state14_event_followup` | Plays the blow D_006DC428 and, when it hit something (0x116), the follow-up D_006DC430, then stands |
| `actor_action_two_state15_descriptor_hold` | Plays motion D_006DC440, then holds D_006DC448 with the gun level until sub-step 0xFF asks for the closing motion D_006DC450, and stands |
| `actor_action_two_state18_frame16` | Plays motion D_006DC4B0, uses up the carried item 0x198 at frame 16 and stands |
| `actor_action_two_state19_short` | As actor_action_two_state1b, with motion D_006DC4D0 and 10 frames (24 in File 2; half at double speed) |
| `actor_action_two_state1b` | Levels the gun and plays motion D_0023AC50, with 0x32 set to 60 frames (30 at double speed), then stands |
| `play_visual_42_then_return` | Plays motion D_0023AC58, then stands |
| `Char_PosePairNode13` | In a paired action, bends node 13 of the character o as the pair's timer runs down |
| `count_other_visual_state8_actors_sharing_room_object_id_candidate` | Counts the other players whose action code (unk54F) is 8 and whose unkCB0 is this actor's |
| `play_visual33_exit_descriptors` | Plays the motion that ends an interaction (steps 0x92 to 0x95, another one when in danger), then stands; the first two also make a sound (kind 0 in File 1, 3 ... |

### [push_and_scripted_f1.c](push_and_scripted_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `StartObjectAction` | Starts action 1 with the given step |
| `route_shared_room_object_flag_owner_and_phase3_direction_candidate` | Settles who owns a room object several players push: an actor without an object restarts action 1 in motion 0x2050; one next to another pusher of the same ... |
| `arbitrate_shared_object` | Gives up a shared room object when another player holding the same one has a lower player number: an actor without an object restarts action 1 in motion ... |
| `Char_JoinSharedObjectPush` | Joins a push of a shared room object: an actor without an object stands again in motion 0x2050, one whose flags word (0xF80) lacks bit 0 goes to step 0xB1 |

### [push_and_scripted_f2.c](push_and_scripted_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00604230` | Returns 0 |
| `func_00604240` | Returns 0 |
| `func_006049E0` | In step 3 a coin flip either raises the player's value at 0xBD4 by 10 (to at most 100) and shows text 0x16, or clears it and shows text 0x17 |
| `func_00604B80` | Returns 0 |
| `route_actor_by_stick` | Action-phase handler: phase 2 moves to phase 3 on flag 0x80 or when the stick value at 0xFB6 is above -0x40, phase 3 ends once the value at 0x204 reaches 10, ... |
| `check_virus_gauge_full` | Action-phase handler: a player whose virus count has reached the character's limit drops what they hold and goes to action 4 step 9 (returning 1) |
| `steer_actor_yaw` | Action-phase handler for steps 0xA and 0xB: turns the actor left or right by 364 units a frame (twice that with the option byte set) while the left or right ... |
| `func_00605820` | Action-state handler: marks the actor busy (status flags, byte 0x54B = 0x2B), starts the motion set entry at D_0071DC78 (phase 0 sets the state up and falls ... |
| `play_descriptor_2d6_with_task` | Plays the motion reference of descriptor 0x2D6 with the actor flags set and binds a callback task, waits for the animation and then returns to the base action ... |
| `steer_by_state_75_76` | Turns the actor by its turn speed, one way in step 0x75 and the other in step 0x76, while it holds motion 0x2DE; goes to action 1 step 0x74 when the motion set ... |
| `steer_states77_78_79` | Plays motion 0x2DE: step 0x77 without turning, steps 0x78 and 0x79 turning the actor one way or the other by its turn speed; goes to action 1 step 0x74 when ... |
| `steer_states7a_7b_7c` | Plays motion 0x2DF: step 0x7A without turning, steps 0x7B and 0x7C turning the actor one way or the other by its turn speed; goes to action 1 step 0x74 when ... |
| `play_descriptor_2dd_then_state_74` | Plays the motion reference of descriptor 0x2DD, waits for the animation and switches to action 1 step 0x74 |
| `play_descriptor_2e1_then_return` | Plays the motion reference of descriptor 0x2E1, waits for the animation and then returns to the base action with motion 0x2050 |
| `play_descriptor2e3_turn_half_circle` | Plays the motion reference of descriptor 0x2E3, then turns the actor half a circle and switches to action 1 step 0x74 |
| `play_visual37_descriptorf6` | Plays visual 0x37 at the global animation speed: starts its motion reference, waits for the animation and then returns to the base action with motion 0x2050 |
| `play_visual_42_then_return` | Plays visual 0x42 at unit rate: starts its motion reference, waits for the animation and then returns to the base action with motion 0x2050 |
| `func_0060F750` | The player with status flag 0x20000000 whose byte at 0xCC0 equals the given actor's; NULL when there is none |
| `func_0060F7C0` | Passes the pool entry of the actor's character to func_007101B0 when the entry is in use and shown |

### [push_and_scripted_2.c](push_and_scripted_2.c)

| Function | What it does |
|---|---|
| `play_descriptor_2dd_then_state_74` | Plays the motion D_006DC198 of action 0x2D, then puts the actor in action 1, substate 0x74 |
| `play_descriptor_2e1_then_return` | Plays the motion D_006DC1A0 of action 0x2D, then puts the actor back in action 1, standing (motion 0x2050) |
| `play_descriptor2e3_turn_half_circle` | Plays the motion D_006DC1C8 of action 0x2D, then turns the actor half a circle and puts it in action 1, substate 0x74 |
| `play_visual37_descriptorf6` | Plays the motion D_006DC3C0 of action 0x37 at speed D_00239DDC, then puts the actor back in action 1, standing (motion 0x2050); a pending motion change puts it ... |
| `play_descriptor_2d6_with_task` | Plays the motion D_006DC128 of action 0x2B, with the task that holds the room model unkABB, then puts the actor back in action 1, standing (motion 0x2050) |
| `initialize_resource_flag` | Clears the top flag of the object in hand, then plays the motion D_006DC138 of action 0x2B and stays in it |

### [push_and_scripted_3.c](push_and_scripted_3.c)

| Function | What it does |
|---|---|
| `Char_StepTilt` | Tilts the character to the ground over the length of a motion, holds the pose, then tilts it back up |
| `Char_StepTiltTurn` | Tilts like Char_StepTilt, but turns the character half way round first and times the tilt against half the motion |
| `steer_by_state_75_76` | Steers the character left or right while it plays the turn-in-place motion |

### [push_and_scripted_4.c](push_and_scripted_4.c)

| Function | What it does |
|---|---|
| `actor_action_two_state17_frame40` | Plays the motion D_006DC4A0 names and goes on to step 0x10 when it ends; entered at sub-step 5, it goes on to step 0xF at frame 40 |
| `align_scripted_target_wait_then_move` | Walks to a spot and heading, waits there for a set number of frames, then walks on for a set distance and stands |
| `play_visual3f_motion2034_and_emit_sound` | Plays the motion D_006E77E0 names, with sound 0x28 (or 0x38 in File 2) at the frame given for the character's motion set and condition, then stands |

### [push_and_scripted_5_f1.c](push_and_scripted_5_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `play_visual34_descriptor16d` | Plays the motion D_006DC2C0 of action 0x34, then puts the actor back in action 1, standing (motion 0x2050) |
| `play_visual34_descriptor16e` | As play_visual34_descriptor16d, with the motion D_006DC2C8 |
| `initialize_visual31_and_loop` | Plays the motion D_006DC1D8 of action 0x31 and stays in it |

### [push_and_scripted_6_f1.c](push_and_scripted_6_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `initialize_visual_state2d` | Plays the motion D_006DC170 of action 0x2D and stays in it |

### [push_and_scripted_7_f1.c](push_and_scripted_7_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_005FBF80` | Keeps two characters in a paired action together: ends it when the partner leaves, otherwise plays both motions |

### [push_and_scripted_8_f1.c](push_and_scripted_8_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `route_room_object_request_count_and_direction_states_candidate` | Decides, from the server's answer (online) or the number of other actors sharing the room object, whether the actor keeps pushing it or lets go |

### [push_and_scripted_9_f2.c](push_and_scripted_9_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00604AC0` | For a player (type 0), runs the zone and idle checks; returns 1 when they start an action |
| `func_00604B00` | For a player (type 0), runs the zone and idle checks; returns 1 when they start an action |
| `func_00604B40` | For a player (type 0), runs the zone and idle checks; returns 1 when they start an action |
| `func_00604CA0` | For a player (type 0), runs the zone and idle checks; returns 1 when they start an action |
| `func_00604E00` | For a player (type 0), runs the zone and idle checks; returns 1 when they start an action |
| `route_actor_phase2_3_request_release` | Ends a held action once button 0x10, or both buttons of 0x440, are let go: step 2 goes on to step 5 and tells the others, step 3 goes to action 2, substate 0xF |
| `func_00605130` | For a player (type 0), runs the zone and idle checks; returns 1 when they start an action |
| `func_00605170` | For a player (type 0), runs the zone and idle checks; returns 1 when they start an action |
| `func_00605220` | For a player (type 0), runs the zone and idle checks; returns 1 when they start an action |
| `func_00605260` | Ends a held action once button 0x20, or both buttons of 0x440, are let go: step 2 goes on to step 5 and tells the others, step 3 goes to action 2, substate 0x13 |
| `func_00606390` | Plays the looping motion of action 0x2D and ticks its animation |

### [push_and_scripted_10_f2.c](push_and_scripted_10_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0060D7E0` | Plays the motion D_0071E010 to its end and goes on to action 2, substate 0x10; from step 5 it goes to substate 0xF as soon as frame 40 is past |
| `func_0060E340` | Plays the motion D_0071E088 to its end and goes on to action 2, substate 0x14; from step 5 it goes to substate 0x13 as soon as frame 40 is past |

### [push_and_scripted_11_f2.c](push_and_scripted_11_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00607050` | Plays the looping motion of action 0x31 and ticks its animation |

### [push_and_scripted_12_f1.c](push_and_scripted_12_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_StepBeingRevived` | Steps 0xA3 to 0xAC of a character being helped up: while the partner is in its helping steps (0x98 to 0xA1) it holds motion kind 0x3B, logging event 6 with the ... |

### [push_together_f1.c](push_together_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `count_helpers` | How many others push the same object with this character |
| `Char_PushTogether` | Pushes an object of the room, together with whoever pushes it too: more hands push faster |

### [turn_linked_push_f1.c](turn_linked_push_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Vec3_Add` |  |
| `Char_TurnLinkedPush` | Turns a character and its linked partner around their shared push pivot for paired push states 0x98-0xA0 |

Made by `tools/signs.py`.
