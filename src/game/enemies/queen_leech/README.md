# Queen leech

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **queen leech**

**This folder:** Queen leech (type 19).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [actions.c](actions.c)

| Function | What it does |
|---|---|
| `func_0068C860` | Steps 0 and 1 of jtbl_006FB890 start the waiting motion |
| `func_0068E200` | After checking the target and motion, try a player-specific action |
| `func_0068C5D0` | Pick the first active target and set up the enemy's pose and colours, 20 units above the floor |
| `tick_primary_one_motion_two_three_and_retarget_tuple_five_candidate` | Step 4 continues motion 2 or 3 if it is already playing |
| `tick_primary_one_motion_seven_entry_and_priority_action_reselection_candidate` | Step 5 enters motion 7, finishing motion 2 first if necessary |
| `func_0068D260` | Step 0 of jtbl_006FB8B0 plays motion 12 before the idle motion selected by the current step |
| `func_0068D5F0` | Step 2 of jtbl_006FB8B0 uses the same offset from bone 17 for all four effects |
| `func_0068E760` | Resolve a hit, write the new health back to the room set and select the reaction |
| `func_0068DA60` | Action 4 plays the two death motions |
| `func_0068C2A0` | Advance the current action and its sound delay, then pose the eight pairs of joints |

### [queen_leech.c](queen_leech.c)

| Function | What it does |
|---|---|
| `func_0068C840` | Runs the handler for the actor's current substate |
| `func_0068CA30` | Idle state of an enemy that looks for a target: plays motions 2 and 3, then hands over once it has a target the room lets it go for |
| `func_0068CBE0` | Waiting state of an enemy that watches its target: arms the wait, starts motion 6 and hands over once a target is picked and the room allows it |
| `dispatch_primary_two_and_tick_motion_c` | Runs the handler for the actor's current substate |
| `func_0068D430` | Idle step of an enemy: starts the motion its substate selects (or keeps ticking it when already playing), arms its wait and a random byte, then ticks until the ... |
| `func_0068D7F0` | Sets bit 4 of byte 0x45 of the actor's enemy set, saves its word at 0x11C and runs the handler for its current substate |
| `func_0068E370` | Looks for one of the four players the actor can pick that is in the game and close enough, and enters the action chosen by func_0068E490 with that player as ... |
| `func_0068E490` | Rates how far the target stands from the actor: returns the action step to take (1, 2 or 3), 0 when none or 0xFF when the target is too far (or the room does ... |
| `enter_idle_action_with_random_timer_when_global_640640_disallows_candidate` | Puts the actor in its idle action with a random wait when its room authority check fails; returns 1 if it did |
| `clear_reaction_selector140` | Clears how the actor was hit (byte 0x140) when byte 0x148 is not 2 and it plays motion 0x66, 0xC8, 0xC9 or 0xD3 |
| `test_saved_primary_cc2_equals_one` | Tells whether the actor's byte 0xCC2 (its saved action, or that it saved a target) is 1 |

### [queen_leech_f1.c](queen_leech_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `clear_actor_selector32` | Sets byte 0x32 to 0xFF, then runs its motion step |
| `func_0068E0F0` | @bug: the status 8 test looks at the closest player so far, not at the one being tested; until one is found it reads player 0xFF, far past the four players |
| `func_0068E5C0` | The number (from 1) of the first player closer than limit, of those in the game, without status 8 and not (as character 2) in motion 0x41; 0 when there is ... |
| `forward_actor_6f18a0_transition_code_one` | Online, tells the others about this frame's event (unkC36) |
| `enter_primary_five_saved_state` | Starts action 5, step 0 |

### [queen_leech_f2.c](queen_leech_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006A1BA0` | Sets unk32 to 0xFF and steps its primary motion sequence |
| `func_0068DF20` | Starts the motion on the actor unless it is already playing it, in which case it only advances it |
| `func_006A2A30` | Returns the number (0 to 3) of the in-game player nearest to the given actor, leaving out character 2 while the byte at 0x54B is 0x41; 0xFF when there is none |
| `func_006A33C0` | In an online session, sends the actor's action with its message number (0xC54) |
| `func_006A3800` | Puts the actor in action 5, step 0 |

### [queen_leech_2.c](queen_leech_2.c)

| Function | What it does |
|---|---|
| `func_0068DF90` | Sets the queen leech up: player unkC26 becomes its target (set to 0 when the closest player is player 0 or there is none, left as it was for players 1 to 3), ... |
| `func_0068E6C0` | Starts one of D_006FB920's 16 actions at random (sub-step 0xFF, byte 0xCF5 set), unless it has just been made to wait because it is not ours to run |
| `init_joint_oscillators` | Sets the 16 joint oscillators to their starting angle and frame-rate-scaled speed, with paired start delays |
| `QueenLeech_StepJointSwing` | Steps one joint oscillator through its initial delay, outward swing, deceleration, reversal, and return |

### [queen_leech_3.c](queen_leech_3.c)

| Function | What it does |
|---|---|
| `func_0068D900` | Reacts to a hit with motion 0xD, followed by motion 2 when its value at 0xC2E has reached 1000 |
| `interpolate_twenty_actor_steps` | Slides the actor to its saved position and heading in 20 frames while it plays motion 5 or 6 (by byte 0xCCA), then goes back to its saved action |

### [queen_leech_4.c](queen_leech_4.c)

| Function | What it does |
|---|---|
| `func_0068D840` | Reacts to a hit: plays motion 0xC at its profile's speed, then hands over to the next action |

### [queen_leech_5_f1.c](queen_leech_5_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `prepare_saved_state_displacement` | Works out the distance and turn to the actor's saved target and which of two ranges it is in; returns 0 when it is 500 or more away |

### [queen_leech_6_f2.c](queen_leech_6_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0068E5C0` | The number (from 1) of the first player closer than limit, of those in the game, without status 8 and not (as character 2) in motion 0x41; 0 when there is ... |
| `func_006A3750` | When the saved action is 1, works out the way and the turn to the saved place, and whether it is more than 200 away |

Made by `tools/signs.py`.
