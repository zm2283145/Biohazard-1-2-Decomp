# Severed arms

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **severed arms**

**This folder:** The pair of severed arms (enemy type 59): how they grab a player, let go, and where a hit on them lands.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [hit_shapes.c](hit_shapes.c)

### [severed_arms.c](severed_arms.c)

| Function | What it does |
|---|---|
| `tick_actor_6edec0_primary_one_secondary` | Hides the actor, sets its flags and byte 0x32 to 0xFF, then runs the handler for its current phase |
| `SeveredArms_StartIdlePhase` | Moves to the next phase, sets a 30-frame wait and starts a random motion from 0 to 2 |
| `tick_actor_6edec0_idle_timer_sound` | Plays a random sound on a timer and starts the actor's reaction when a target comes within 500 units |
| `tick_actor_6edec0_primary_one_states` | Hides the actor, sets its flags and byte 0x32 to 0xFF, then runs the handler for its current phase |
| `SeveredArms_StartWaitPhase` | Moves to the next phase |
| `tick_actor_6edec0_delayed_near_link` | Counts down the actor's wait and, once it is over and a target is within 500 units, puts the actor in action 2 |
| `dispatch_actor_6edec0_primary_two_only` | Runs the handler for the actor's current substate when it has a target |
| `SeveredArms_ReachOutStep` | Runs the handler for the actor's current phase |
| `SeveredArms_AppearPhase` | Moves to the next phase, shows the actor and starts its response |
| `SeveredArms_SettlePhase` | When the animation ends, moves to the next phase, clears the actor's link and stop bit and starts a random motion from 0 to 2 |
| `begin_actor_6edec0_interaction_wait` | Moves to the next phase, sets a one-second wait and sets the actor's stop bit |
| `tick_actor_6edec0_interaction_entry` | Plays the actor's entry motion to its end and starts the next one; an actor whose 0xB1E is 6 goes straight to step 5 |
| `tick_actor_6edec0_interaction_repeat` | Starts the actor's motion by its link state and moves it on when its animation and wait end |
| `SeveredArms_Hurt` | Sets bit 4 of byte 0x45 of the actor's enemy set and runs the handler for its current substate |
| `SeveredArms_HurtStep` | Starts motion 0xA and a flag, then moves the actor to action 4 or action 1 by a flag in its record when the animation ends |
| `func_006BBAA0` | Runs the handler for the actor's current substate |
| `SeveredArms_HideStep` | Hides the actor and puts 0xFF in its byte 0x32 |
| `SeveredArms_Reset` | Runs the handler for the actor's current substate |
| `SeveredArms_ResetStep` | Hides the actor and starts motion 0, then puts it in action 1 |
| `tick_actor_6edec0_primary_one_tracking` | Action 1: keeps track of its target and runs the function of its current step |
| `tick_actor_6edec0_link_response` | Plays its motion until it touches someone, whom it then grabs (action 2, step 1) |

### [severed_arms_f1.c](severed_arms_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_actor_6edec0_link_interaction` | Action 2, the grab: runs the function of its current sub-step, and gives up (action 3) when its target leaves motion 0xB0, being held, during sub-steps 2 to 4 |
| `wait_actor_6edec0_link_state_b0` | Waits for its target to start motion 0xB0, being held, then starts its own motion 4 or 7 by the side it grabbed from |
| `func_006BBBD0` | Sets how long the step it is starting waits: at random for action 1 step 0, 90 frames for step 1 |

### [severed_arms_f2.c](severed_arms_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `SeveredArms_HoldStep` | Runs the handler for the current phase of the action |
| `SeveredArms_WaitForHoldStep` | When the actor's target is in state 0xB0, moves the actor two action steps on with a 3 frame wait and starts its animation banks; otherwise counts down and, at ... |
| `SeveredArms_UnusedStepRead` | Does nothing for this kind except read the target and action bytes |
| `func_006CBA10` | Same counter set-up as func_006F1D20, ending in SeveredArms_UnusedStepRead |
| `enter_actor_6edec0_primary_three_and_classify_byte140_candidate` | Puts the actor in action 3 and returns 1 |

### [severed_arms_2.c](severed_arms_2.c)

| Function | What it does |
|---|---|
| `func_006BBB60` | Starts action act at step step, keeping the old pair in unkBE8, with that step's wait, and tells the others (unkC36 1) |
| `enter_actor_6edec0_primary_four_clear_secondary_and_phase_candidate` | Starts action 4, step 0 |
| `enter_actor_6edec0_primary_three_and_classify_byte140_candidate` | Starts action 3 after a hit, at step 0 when the hit was of kind 0 to 2 (byte 0x140); then it returns 1 |

### [severed_arms_2_f2.c](severed_arms_2_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `SeveredArms_LetGoStep` | Sets the actor's byte 0x32 to 0xFF and, when the animation ends, puts it in action 3 and clears flag 0x2000 |
| `func_006BBB60` | Saves the actor's action and moves it to the given action and substate with fresh counters |

### [severed_arms_3.c](severed_arms_3.c)

| Function | What it does |
|---|---|
| `SeveredArms_Update` | Runs the severed arms for one frame: they answer a hit, run their action, move by their motion and tell the other players when their action changed |
| `SeveredArms_Init` | Sets up an enemy when its room is entered: rebuilds its matrix, clears its fields and enters the state its record and the room's scenario select |

### [severed_arms_4.c](severed_arms_4.c)

| Function | What it does |
|---|---|
| `SeveredArms_SetMotion` | Starts the given motion (with a blend unless the actor is in action 0) or ticks it when it is already playing |

### [severed_arms_5_f1.c](severed_arms_5_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `finish_actor_6edec0_interaction` | Steps the interaction animation and, when it ends, puts the actor in action 3 |

### [severed_arms_take_hit.c](severed_arms_take_hit.c)

| Function | What it does |
|---|---|
| `SeveredArms_TakeHit` | Resolves hit damage on the severed arms, interrupts any active grab, plays a hit sound, and starts the reaction or knockdown |

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
