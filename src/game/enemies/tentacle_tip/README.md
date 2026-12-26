# Tentacle tip

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **tentacle tip**

**This folder:** The severed tentacle tip (enemy type 55): it drops in, crawls, clings to a player and falls dead.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [actions_f1.c](actions_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `TentacleTip_SeekItem` | Crawls in motion 2 toward the nearest room item, updating its target item if a closer one appears, and enters step 8 once within 20 units (or falls back to ... |
| `TentacleTip_CheckPoolFloor` | In scenario 0x1C, rooms 0x1D and 0x21, keeps the tentacle tip riding 3 units below a kind 0x81 water surface without a shadow, or restores its floor height and ... |
| `TentacleTip_FallDead` | Launches the killed tentacle tip along +x in motion 0xC until it hits the floor, plays splash effects and sound 0xC in motion 0xD, and enters action 4, step 3 ... |
| `TentacleTip_ClimbOutAndDrop` | Plays climb-out motion 0xE, drops in motion 0xF to the floor, lands in motion 0x10, clears its set's respawn byte, and enters a random idle step of action 1 |
| `TentacleTip_DropFromCeiling` | Plays ceiling-entry motion 6 until frame 50, drops to the floor if still above it, finishes motion 6, and enters action 1, step 0 |
| `TentacleTip_LeapToItem` | Turns toward its resource goal in motion 5, leaps in motion 6, and re-enters action 1, step 7 |
| `TentacleTip_PickAttachNode` | Picks the nearest unoccupied gTentacleAttachNodes attachment node on t->target and claims it |
| `TentacleTip_FollowAttachNode` | Positions and orients the tentacle tip at its claimed gTentacleAttachNodes bone or limb bone pair |

### [attach_nodes.c](attach_nodes.c)

### [follow_attach_node_f2.c](follow_attach_node_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `TentacleTip_FollowAttachNode` | Keeps the tip at the place where it holds on to its target, and turns it the way the body bends there |

### [init.c](init.c)

| Function | What it does |
|---|---|
| `TentacleTip_F32Val` | Identity helper that keeps t->pos[1] and t->pos[2] as the left add.s operand like g_mutant_f1.c |
| `TentacleTip_Init` | the substate of action 5 for a tip already cut off |
| `TentacleTip_ApplyRootMotion` | Rotates and scales the current animation frame's root displacement for attacks, climbs, or normal movement and adds it to t->pos |

### [shared_actions.c](shared_actions.c)

| Function | What it does |
|---|---|
| `TentacleTip_LeapAtTarget` | Plays windup motion 5, launches in motion 6, claims an attachment node on contact, and lands |
| `TentacleTip_ClingAndBite` | Clings to the target node across 6 sub-steps, dealing periodic bite hits until released |
| `TentacleTip_RecoilAndDie` | Launches away from t->partner in motion 0xC, falls to the floor, and finishes dying in motion 0xD |
| `TentacleTip_PickNearestPlayer` | Makes the nearest visible player in its room with status 2 its target and returns 1, or 0 when there is none |
| `TentacleTip_DropAndEnterRoom` | Restores full health, drops into the room in motion 0xF, lands in motion 0x10, clears its set's respawn byte, and enters a random idle step of action 1 |

### [shared_actions_port_f2.c](shared_actions_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `TentacleTip_LeapAtTarget` |  |
| `TentacleTip_ClingAndBite` |  |
| `TentacleTip_RecoilAndDie` |  |
| `TentacleTip_PickNearestPlayer` |  |
| `TentacleTip_DropAndEnterRoom` |  |
| `TentacleTip_PickAttachNode` | Choose the point on its target's body that the tentacle tip will cling to: the nearest free one of the ten in gTentacleAttachNodes |

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

### [tentacle_tip.c](tentacle_tip.c)

| Function | What it does |
|---|---|
| `dispatch_variant_f_primary_one` | Action 1: keeps track of the players, looks for a target in steps 3 to 6, makes sure it is visible at full size when a step starts, runs the function of its ... |
| `func_005B5380` | Stays in motion 0 until its wait runs out, then picks what to do about its target |
| `dispatch_variant_f_primary_two` | Action 2, the attack: makes sure it is visible at full size when a step starts and runs the function of its current step |
| `dispatch_variant_f_terminal_action_four` | Action 4, dying: as action 2, with byte 0x32 set to 0xFF |
| `dispatch_variant_f_persistent_hidden` | Action 5, hidden or coming back: as action 2, with byte 0x32 at 0xFF and flag 0x100 set, and without making itself visible |
| `variant_f_hidden_wait` | Stays hidden until its target is within 200, then starts action 5, step 7 and tells the others |
| `variant_f_hide_and_suppress_motion_terminal_action_candidate` | Hides it and sets the flags that take it out of play |
| `initialize_variant_f_turn_or_effect_nibble_phase_byte_candidate` | Picks act[3], the variant of the step: at random for action 1 step 2, or bytes 0xD0C and 0xD0D packed into one for action 2 step 1 |
| `func_005B7E40` | Sets how long the step it is starting waits: at random for actions 1 and 2, by the difficulty for action 5 step 8; then picks the step's variant |

### [tentacle_tip_2.c](tentacle_tip_2.c)

| Function | What it does |
|---|---|
| `variant_f_motion0_boundary_count` | Plays motion 0, counts waits at each animation loop, then picks a random state or reacts to a target |
| `variant_f_motion1_countdown` | Plays motion 1, counts down the actor's wait, then picks a random state or reacts to a target |
| `variant_f_motion_terminal_effect` | Starts motion 0xA with linked effects and a sound, then sends the actor to action 4 when the animation ends |
| `variant_f_motion_b_terminal_effect` | Starts motion 0xB with linked effects and a sound, then sends the actor to action 4 when the animation ends |
| `variant_f_hide_until_room_class_gate` | Hides the actor until its room's owner is this player and its record is active, then sends the actor to action 5 |
| `variant_f_hide` | Hides the actor until its room's owner is this player and its record is active, then sends the actor to action 5, substate 3 |
| `enter_variant_f_resource_seek` | While the actor is in an early substate, looks for the nearest pickup and, when one is found, sends the actor to fetch it |

### [tentacle_tip_3.c](tentacle_tip_3.c)

| Function | What it does |
|---|---|
| `select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390` | Starts motion from frame start, blending by 10 in action 1; the same motion just runs on |
| `choose_variant_f_target_action_or_turn_from_relationship_candidate` | Picks what to do about its target |
| `set_variant_f_action_state_and_initialize_counters_candidate` | Starts action act at step step, keeping the old pair in unkBE8, with that step's wait, and tells the others (unkC36 1) |
| `choose_variant_f_random_primary_one_state_zero_to_two_candidate` | Idles: starts action 1 at a random step, 0 to 2 |
| `initialize_variant_f_vertical_flight_count_from_height_candidate_005B85F0` | Starts a jump or fall: from its upward speed v (0xD04), the height h to fall and the gravity step, works out how many frames it takes (unkE) |
| `refresh_variant_f_contact_and_priority_target_returning_boolean_candidate` | Looks for a target: one it knows well enough (250), and then the nearest player in danger, who comes first |
| `reset_variant_f_base_motion_with_action4_special_case_candidate` | Starts motion 0xB from frame 50 (in action 4, dead), or motion 0 from its beginning |

### [tentacle_tip_4.c](tentacle_tip_4.c)

| Function | What it does |
|---|---|
| `tick_variant_f_turn` | Variant F walking (motion 1) towards its target; picks the next action when the timer ends or the target is within 100 |
| `tick_variant_f_turn_2` | As tick_variant_f_turn, with motion 2 and its speed |
| `tick_variant_f_turn_3` | Variant F turning on the spot (motion 3 or 4 by the side) until it nearly faces its target or the timer ends, then the action step kept in act[3] |

### [tentacle_tip_5_f1.c](tentacle_tip_5_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `hide_variant_f_actor_on_scenario1c_room21_phase6_candidate` | In scenario 0x1C, room 0x21, at stage 6 of the timer, hides the enemy (action 5 step 0xA) and tells the others |
| `variant_f_twenty_update_saved_transform_interpolation_candidate` | Glides an enemy to the pose another player sent over 20 frames, walking with motion 1 (2 when it is more than 200 away), then takes over the action and timers ... |

### [tentacle_tip_6.c](tentacle_tip_6.c)

| Function | What it does |
|---|---|
| `tick_variant_f_turn_wait` | A variant F actor turning on the spot: it starts the left or right turn motion (by act[3]) and turns 364 (2 degrees) per 60th of a second until its wait runs ... |

### [tentacle_tip_7.c](tentacle_tip_7.c)

| Function | What it does |
|---|---|
| `TentacleTip_WaitForItem` | Stays in motion 0, visible, until its enemy set may start (byte 0x2E) |
| `TentacleTip_HeadForItem` | Heads its route at the pickup of act[3] and stays in motion 0 (sound 9 at frame 14) until another pickup, or none, is the nearest one |
| `TentacleTip_Update` | The tentacle tip's frame: keeps its old position and angles, looks at its target, answers a hit, runs the function of its current action, moves it and tells ... |
| `TentacleTip_Respawn` | Hides it with full health and, after a wait, puts it at its respawn point (number 0xBB5), or 400 above the floor when the room has none, and starts action 5, ... |
| `TentacleTip_FadeOut` | Fades it out over a second, getting flatter as it goes, then starts action 5, step 8 |
| `TentacleTip_HandleHit` | Answers a hit: takes the damage it was dealt and, when that kills the tip, marks its enemy set as dead, starts the step of action 4 that suits how it was hit ... |

Made by `tools/signs.py`.
