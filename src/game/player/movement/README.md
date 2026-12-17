# Movement

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [player](..) > **movement**

**This folder:** Standing, walking, running, turning and aiming from the controls.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [movement.c](movement.c)

| Function | What it does |
|---|---|
| `Char_CheckWalk` | Walking forward (up) |
| `Char_CheckRun` | Running (up with run held) |
| `actor_primary_transition_disabled_zero_stub_dcf0` | One of the action checks: never starts anything |
| `Char_CheckBackAway` | Backing away (down) |
| `Char_CheckAim` | Aiming (0x400 at the nearest target, 0x40 at nothing): action 2 |
| `Char_CheckQuickTurn` | The quick turn (run pressed while backing away) |
| `Char_CheckUseHandItem` | Using the item in hand (0x800) |
| `enter_substate_b7_from_flag80_and_f78_bit20` | (Busy, 0xBA0 & 0x80) 0x20 pressed: step 0xB7 |
| `Char_CheckStickFlick` | The right stick flicked (0xF00000): up for step 0x11, down for 0x3C |
| `actor_primary_transition_disabled_zero_stub_e950` | One of the action checks: never starts anything |
| `gate_control_request_consumption_by_local_input_candidate` | 0x20 pressed (or a partner): Char_CheckActionButton's, unless ours with 0x8000 and no map request |
| `actor_primary_transition_disabled_zero_stub_f680` | One of the action checks: never starts anything |
| `actor_primary_transition_disabled_zero_stub_fb70` | One of the action checks: never starts anything |
| `actor_primary_transition_disabled_zero_stub_fb80` | One of the action checks: never starts anything |
| `enter_action_two_state15_for_selected_character_one_candidate` | (Character 1, ours) 0x10 with 0x440 held: action 2/0x15/10 |
| `Char_CheckObstacle` | File 2 still differs |
| `Char_CheckZonesAndIdle` | (Also with the map up) the item and pick-up checks (Char_DoZoneAction), held 0xAB8 (in motion 0x16: step 0xDD), and standing idle (0xBBD frames; 20/40 in ... |
| `Char_CheckTurn` | Turning (left 8, right 4 in 0xF80): standing turns at once; walking and the other motions turn their way, pressed (0xF78) for a quick turn, held (act[2] 1) to ... |
| `Char_CheckStandActions` | Action 1's standing step: the first of the player's possible actions that starts (each func_0061Cxxx-func_0061Exxx checks its buttons and starts it); 1 when ... |
| `Char_CheckConditionChange` | Whether o's condition changed since its motion started (then action 1/0x62 plays the change; not while bleeding) |
| `consume_actor_cooperation_request_kind2_candidate` | likely: Char_StartPendingEvent (medium; starts the reaction the pending event 0xC64 asks for) |
| `actor_action_one_primary_states_01_02_priorities` | Another chain of the action checks (cf |
| `actor_action_one_primary_state03_priorities` | Another chain of the action checks (cf |
| `actor_action_one_primary_states_04_05_priorities` | Another chain of the action checks (cf |
| `actor_action_one_primary_state06_priorities` | A shorter chain of the action checks (cf |
| `actor_action_one_primary_states_07_08_priorities` | Another chain of the action checks (cf |
| `Char_CheckWalkTurn` | Walking: turning (0x8 left, 0x4 right: action 1's step from the floor's step set) unless 0xBA0 & 0x2000 (then Char_CheckTurn for players); else carrying on ... |
| `Char_CheckResumeWalk` | With 0x1 held: walking (action 1, step 3) |
| `Char_CheckResumeRun` | With 0x1 held: running (action 1, step 6) |
| `Char_CheckStopTurn` | Turning on the spot from the controls (0x8 left, 0x4 right: action 1's step from the floor's step set); with 0x1 held, backing (step 3) unless 0x10 |
| `transition_directional_substate_from_f78_edge_bits_candidate` | Starts action 1 step s[1] / s[2] of set when its button (8 / 4) is pressed |
| `set_actor_phase_ff_when_f80_turn_bits_released` | With neither button (4, 8) held: the action's sub-step to 0xFF, and 1 |
| `actor_action_one_primary_state16_control_transition_adapter` | Whether a player (not an NPC) is in Char_CheckZonesAndIdle's state |
| `actor_action_one_primary_state15_motion200b_priorities` | In motion 0x200B from frame 6 on: the action checks (cf |
| `Char_CheckActionButton` | The action button's requests (unkC78, unkC74) when o may act: a reaction pending, online select_nearby_eligible_related_actor_and_record_request_candidate's, ... |

Drafts that do not match the game yet: `Char_DoZoneAction`.

### [movement_f1.c](movement_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `leave_walk_state` | Ends a walking state: while the held buttons do not include bit 1, picks a step set by the actor's kind and, when button 8 or 4 is held, switches to that set's ... |

Drafts that do not match the game yet: `consume_sequenced_action_latch_or_expire_to_primary_idle_candidate`.

### [movement_f2.c](movement_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_CheckWalk` | Puts the actor in its walk action when the forward control is held; returns 1 if it did |
| `Char_CheckRun` | Puts the actor in its run action when run and forward are held; returns 1 if it did |
| `Char_CheckBackAway` | Puts the actor in its back-away action when the back control is held; returns 1 if it did |
| `transition_directional_substate_from_f78_edge_bits_candidate` | Puts the actor in the substate for a newly pressed left or right control; returns 1 if it did |
| `transition_directional_substate_phase_one_for_flag2000` | Puts the actor in the substate for a held left or right control, when its flag is set; returns 1 if it did |
| `Char_CheckStopTurn` | The controls of a character that turns on the spot: 8 turns left and 4 right (action 1's step from the floor's step set), neither ends it; with forward held ... |
| `Char_CheckWalkTurn` | The controls of a character that walks, once forward is let go: turns on the spot left (8) or right (4) unless the stick is out (status 0x800000; a player then ... |
| `Char_CheckZonesAndIdle` | What a character does where it stands: starts a pending reaction or zone (unkAB8), the item and pick-up checks (Char_DoZoneAction) or, after 20 or 40 frames of ... |

### [movement_2.c](movement_2.c)

| Function | What it does |
|---|---|
| `actor_action_one_primary_state09` | Step 9 (backing away): the 0xB7 step, a change of condition (for everyone), obstacles, zones, aiming, the quick turn, turning, letting go |
| `actor_action_one_primary_states_0a_0b` | Steps 0xA and 0xB (turning while backing away): as step 9, with letting go before turning, then back to it while its button is held |
| `actor_action_one_primary_state0c` | Step 0xC (running): the 0xB7 step, a change of condition (for everyone), obstacles, zones, letting go of run, turning |
| `actor_action_one_primary_states_0d_0e` | Steps 0xD and 0xE (turning while running): as step 0xC, then back to it while up is held |
| `actor_action_one_primary_state19` | Returns 1 for a type-0 actor whose primary transition is disabled |
| `actor_action_one_primary_state39_control_transition_adapter` | A player's zone and idle checks; returns 1 when they started an action |
| `turn_actor_yaw_from_f80_and_snap` | Turns the actor's yaw by the left and right controls, snapping it to its saved yaw when it comes close to it |
| `preempt_state_2c` | In sub-step 1, when the motion has covered the distance left and a control bit is held, starts action 1 and runs it at once |
| `actor_action_one_primary_state32` | Step 0x32 (stopping): obstacles, the action button, zones, aiming, the quick turn, running, walking, backing away, turning |
| `actor_action_one_primary_states_0f_10_34_priorities` | The checks of steps 0xF, 0x10 and 0x34, for players only: the action button, zones and idling, then the step's own; returns 1 when one started an action |
| `publish_action_cancel_marker` | When the cancel button is pressed, marks the actor's action as cancelled, publishes it and returns 1 |
| `prioritize_actor_controls` | Obstacles, the action button, zones; the aim buttons start step 0x59; running, walking, backing away, pressing left or right; letting go of both starts step ... |
| `prioritize_actor_controls_then_idle` | Obstacles, the action button, zones; the aim buttons start step 0x59; running, backing away, turning; letting go of up starts a turning step or step 0x4A |
| `prioritize_actor_controls_then_hold` | Obstacles, the action button, zones; the aim buttons start step 0x59; running, backing away; letting go of up starts a turning step or step 0x4A; turning; with ... |
| `prioritize_actor_controls_then_enter` | Obstacles, the action button, zones; the aim buttons start step 0x59; backing away, turning; letting go of up starts a turning step or step 0x4A, letting go of ... |
| `prioritize_actor_controls_then_escalate` | Obstacles, the action button, zones; the aim buttons start step 0x59; backing away; letting go of up starts a turning step or step 0x4A, letting go of button ... |
| `prioritize_short_control_chain` | Obstacles, zones; the aim buttons (0x440) start step 0x59, button 0x10 with down held step 0x5A; turning; letting go of down step 0x4A |
| `prioritize_short_control_chain_then_hold` | Obstacles, zones; the aim buttons start step 0x59, letting go of down step 0x4A; turning; with down held step 0x53 goes on at sub-step 1 |
| `synthesize_f78_bit20_for_action_b2_and_probe_contact_transition_candidate` | In sub-step 2, acts as if button 0x20 were pressed and lets a player go at an obstacle; returns 1 when that started an action |
| `refresh_and_consume_interaction_request` | Updates the actor's zones and, when a zone action runs, publishes the change and returns 1 |
| `resume_substate09_phase_one_from_f80_bit2` | With down held, goes on with action 1, step 9 at sub-step 1; returns 1 when it did |
| `resume_substate0c_phase_one_from_f80_bit1` | With up held, goes on with action 1, step 0xC at sub-step 1; returns 1 when it did |
| `Char_StepClip101CRelease` | Evaluates movement, interaction, and release transitions once clip 0x101C reaches frame 6 |
| `Char_PrioritizeControls` | Evaluates prioritized player control checks while excluding the character matching D_0048BF7E[0] |

### [movement_3.c](movement_3.c)

| Function | What it does |
|---|---|
| `process_sequenced_item_action_confirmation_and_retry_timeout_candidate` | Player action: put away the item in hand once the pickup took it, ask the server for the new one, and keep asking until it answers |
| `transition_directional_substate_phase_one_for_flag2000` | With status 0x2000, a held left or right starts the turning step of set dir at sub-step 1; returns 1 when it did |
| `leave_motion2004_family_by_input_and_surface_candidate` | Ends running when a button is let go: without up, step 0xFF in danger or on a kind 1 floor, else action 1, step 0x32, as without button 0x10 |

### [movement_4_f2.c](movement_4_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00620E30` | Runs the checks that can end a character's walk, most of them for players only; returns 1 when one took over |
| `func_006212A0` | For a player (type 0), runs the zone and idle checks; returns 1 when they start an action |
| `func_006213F0` | For a player (type 0), runs the zone and idle checks; returns 1 when they start an action |
| `f2_func_006214C0` | When the actor's fourth action byte is 1, the value at 0xC58 has not passed the one at 0x4EC and one of the buttons 0xF3F is held, sets flag 0x20 at 0xCEA, ... |

### [movement_5_f2.c](movement_5_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006222E0` | Control chain for a standing state: zone and obstacle checks first, then the button flags choose action 1 step 0x59 (flags 0x440), 0x5A (flag 0x10 with 2 of ... |
| `func_00622430` | The same control chain with a different order: step 0x4A before the turn check and step 0x53 (phase 1) when flag 2 of the second word is set |
| `func_00621630` | Takes the pending answer at 0xB4C (1 or 2) into the fourth action byte and drops it when byte 0xB4D is not the request number at 0xDAB. In phases 1 and 2, ... |
| `leave_walk_state` | Ends a walking state once direction flag 2 is let go: flag 8 or 4 switches to the turning step for the actor's byte 0x54B (D_0071EB32 for flag 8, D_0071EB34 ... |

Made by `tools/signs.py`.
