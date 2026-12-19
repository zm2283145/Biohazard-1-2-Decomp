# Commands

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [other characters](..) > **commands**

**This folder:** Command states of computer-run characters.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [commands.c](commands.c)

| Function | What it does |
|---|---|
| `advance_room_route_script_phase_and_clear_local_subphase_state_candidate` | Clears o's unkFD0, unkFD2 and unkFD3 and counts unk1150 up |
| `initialize_idle_and_immediately_advance_scenario29_phase_candidate` | Phase 0 of the scenario 29 actor: when unkBA0 does not say otherwise, drops what it held (its action, unkFB7 and unkFB8) and shows it; then, as phase 1, ... |

### [commands_f1.c](commands_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `dispatch_6c20b0_eight_command_states_and_common_post_steps_candidate` | Runs the handler for the NPC's current command state, then its common updates |
| `initialize_room_route_command_state_one` | Clears the NPC's way and step bytes, puts it in action 0 and state 1 and, unless flag 0x80000 is set, shows it |
| `enter_room_route_command_two_enable` | Sets the NPC's command state to 2, shows it and runs its related record retry sequence |
| `func_0068FD00` | Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments |
| `func_0068FD10` | Calls tick_actor_route_endpoint_and_room_transfer_sequence_candidate with its arguments |
| `func_0068FD20` | Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments |
| `func_0068FD30` | Runs the NPC's related record retry sequence |
| `func_0068FD40` | (empty) |
| `dispatch_room_one_two_script` | Runs the room 1 or room 2 script routine selected by the actor's id (0x1E2) and phase (0x1150) |
| `wait_global400_then_advance` | Waits for a global flag and then moves the room script on; resets the actor while its flag is clear |
| `dispatch_6c2bb0_eight_command_states_and_common_post_steps_candidate` | Runs the handler for the NPC's current command state, then its common updates |
| `initialize_room_route_command_reset` | Clears the NPC's way and step bytes, puts it in action 0 and state 1 and, unless flag 0x80000 is set, shows it |
| `enter_scenario29_command_two_enable` | Sets the NPC's command state to 2, shows it and runs its related record retry sequence |
| `func_00690800` | Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments |
| `func_00690810` | Calls tick_actor_route_endpoint_and_room_transfer_sequence_candidate with its arguments |
| `func_00690820` | Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments |
| `func_00690830` | Runs the NPC's related record retry sequence |
| `func_00690840` | (empty) |
| `tick_room_script_only_when_scenario_3243da_equals29` | Runs the NPC's room script when the scenario is 0x29 |
| `dispatch_scenario29_room50_phases_or_room4c_fcc_motion_eight_candidate` | Scenario 0x29: in room 0x50 runs the handler for the NPC's script phase (0x1150); in room 0x4C keeps it at request 0x64D (way 8), asking again each time it ends |

### [commands_f2.c](commands_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006A44C0` | Per-frame update of an NPC: the handler of its state, its common resources and pose, then the messages about it |
| `func_006A45B0` | Clears the NPC's counters and command bytes, puts it in action 0 and shows it |
| `func_006A4630` | Shows the actor, sets its state to 2 and steps its retry sequence |
| `func_006A46A0` | State 2 of an NPC: runs its commands and its retry sequence while it lives; dying, it goes to state 3, dead, to state 4 with no health |
| `func_006A4820` | Walks the NPC to a fixed goal and, once it is within 20 units, moves the room script on |
| `func_006A4A10` | Per-frame update of an NPC: the handler of its state, its common resources and pose, then the messages about it |
| `func_006A4B00` | Clears the NPC's counters and command bytes, puts it in action 0 and shows it |
| `func_006A4B80` | Shows the actor, sets its state to 2 and steps its retry sequence |
| `func_006A4BD0` | Steps the actor's retry sequence |
| `func_006A4BF0` | State 2 of an NPC: runs its commands and its retry sequence while it lives; dying, it goes to state 3, dead, to state 4 with no health |
| `func_006A4D80` | Walks the NPC to a fixed goal and, once it is within 20 units, moves the room script on |
| `func_006A4E50` | In step 0 hides the NPC, marks its record as not placed (bit 0 of byte 7) and moves to the next step |

### [commands_2_f1.c](commands_2_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `classify_command_admission_or_tick_room` | Runs the room's script while the NPC lives; when it is hurt or dead, sets its state, zeroes its health and sends the change |
| `idle_until_global_4b9c04_bit_one_then_advance_room_route_phase_candidate` | Phase 0 clears the actor's held action bytes (when held) and makes it visible, then both phases wait for bit 0 of D_0048AD94 and advance the room route script ... |
| `save_actor_6d6de0_transform` | Saves the actor's position, facing, room and phase into its slot of the saved record table |
| `classify_command_admission_or_tick` | Runs the room script while the NPC lives; when it is hurt or dead, sets its state, zeroes its health and sends the change |

### [commands_3_f1.c](commands_3_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `approach_fixed_exit_then_deactivate` | Walks the NPC to a fixed exit and, once it is within 50 units, hides it, moves it away and moves the room script on |
| `place_room_two_actor_then_approach_wait_point_or_skip_on_global400_candidate` | Puts the NPC at its entry point and walks it to the wait point, moving the script on to state 1 once it is within 50 units; global flag 0x400 skips straight to ... |
| `rotate_then_relocate_actor` | Scripted relocation: phase 0 holds the actor (action bytes cleared) and starts its turn, phase 1 waits for the 0xFCC flag to drop and hides it, phase 2 moves ... |

### [commands_4_f1.c](commands_4_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `approach_scenario29_fixed_position` | Walks the NPC to a fixed position and, once it is within 50 units, moves the room script on |

### [commands_5_f2.c](commands_5_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006A4650` | State 5 of an NPC: steps its return to the saved place |
| `func_006A4660` | State 6 of an NPC: steps its walk to the end of its route and into the next room |
| `func_006A4670` | State 3 of an NPC (dying): looks for a change of its command |
| `f2_func_006A4680` | Steps the actor's retry sequence |
| `func_006A4690` | Empty function |
| `func_006A4720` | Runs the handler for the NPC's current phase (three phases) |
| `func_006A4BA0` | State 5 of an NPC: steps its return to the saved place |
| `func_006A4BB0` | State 6 of an NPC: steps its walk to the end of its route and into the next room |
| `func_006A4BC0` | State 3 of an NPC (dying): looks for a change of its command |
| `func_006A4BE0` | Empty function |
| `f2_func_006A4C70` | Runs the handler for the NPC's current phase (three phases) |
| `func_006A4CE0` | Step 0 enters state 0 and moves on to step 1 when the button bit 0x4000 is set; step 1 advances the route script phase |

### [npc_model_0x67_phase.c](npc_model_0x67_phase.c)

| Function | What it does |
|---|---|
| `Npc67_AdvancePhase` | Clears the NPC's scripted-action bytes 0, 2 and 3 and goes on to the next phase of its room script (n->phase) |

### [npc_model_0x67_walk_f1.c](npc_model_0x67_walk_f1.c)

**File 1 only.**

Drafts that do not match the game yet: `Npc67_WalkToSpot`.

### [npc_model_0x67_walk_f2.c](npc_model_0x67_walk_f2.c)

**File 2 only.**

Drafts that do not match the game yet: `set_resting_mode`, `Npc67_WalkToSpot`.

### [npc_models_0x65_0x67.c](npc_models_0x65_0x67.c)

| Function | What it does |
|---|---|
| `Npc67_Init` | State 0 of Npc67: flags the NPC's record, clears its script bytes, puts it in action 0, goes to state 1 and, unless its status says otherwise, shows it |
| `Npc65_Init` | State 0 of Npc65: flags the NPC's record, clears its script bytes, puts it in action 0 and goes to state 1 |
| `Npc67_FinishRoomScript` | Phase 2 of Npc67's room script: when its scripted action has ended (scriptKind is 0) it sets event flag 0x7A, goes on to the next phase and saves where it ... |
| `Npc67_SaveToRecord` | Saves the NPC's position, heading, room and phase in its record |

### [npc_models_0x65_0x67_f1.c](npc_models_0x65_0x67_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Npc67_Update` | Update function of NPC model 0x67: runs the handler of its state (n->state), then the common updates (resources and pose, queued control publication, ... |
| `Npc67_Start` | State 1 of Npc67: sets state 2, shows the NPC and runs its retry sequence |
| `Npc67_UpdateNormal` | State 2 of Npc67: while the NPC lives, runs its room script and its retry sequence; when it is hurt it goes to state 3, when dead to state 4 with no health, ... |
| `Npc67_Hurt` | State 3 of Npc67, the hurt state (UpdateNormal moves the NPC here when it is hurt): looks for a change of the NPC's command |
| `Npc67_RestoreSavedPose` | State 5 of Npc67: runs the sequence that puts the NPC back at its saved pose |
| `Npc67_EndRoute` | State 6 of Npc67: runs the sequence that takes the NPC to the end of its route and into the next room |
| `Npc67_RetrySequence` | State 7 of Npc67: runs the NPC's retry sequence |
| `Npc67_Dead` | State 4 of Npc67: does nothing |
| `Npc67_RunRoomScript` | In room 0x16 runs the step of Npc67's room script that n->phase selects (0 wait for the event flag, 1 walk to a spot, 2 finish, 3 stand); in any other room it ... |
| `Npc67_WaitForEventFlag` | Phase 0 of Npc67's room script (File 1): shows the NPC; both phases wait for event flag 0x79 (bit 25 of the event words) and then go on to the next phase |
| `Npc65_Update` | Update function of NPC model 0x65: runs the handler of its state (n->state), then the common updates (resources and pose, queued control publication, ... |
| `Npc65_Start` | State 1 of Npc65: sets state 2, shows the NPC and runs its retry sequence |
| `Npc65_UpdateNormal` | State 2 of Npc65: while the NPC lives, runs its scenario script and its retry sequence; when it is hurt it goes to state 3, when dead to state 4 with no ... |
| `Npc65_Hurt` | State 3 of Npc65, the hurt state (UpdateNormal moves the NPC here when it is hurt): looks for a change of the NPC's command |
| `Npc65_RestoreSavedPose` | State 5 of Npc65: runs the sequence that puts the NPC back at its saved pose |
| `Npc65_EndRoute` | State 6 of Npc65: runs the sequence that takes the NPC to the end of its route and into the next room |
| `Npc65_RetrySequence` | State 7 of Npc65: runs the NPC's retry sequence |
| `Npc65_Dead` | State 4 of Npc65: does nothing |
| `Npc65_RunScenarioScript` | Runs Npc65's scripted sequence in scenario 28 (SCENARIO_THE_HIVE) only |
| `Npc65_RepeatRequest` | Npc65's sequence in scenario 28: keeps asking for request 0x64D (motion 8), asking again whenever it ends, and goes on to the next phase once bit 0x80 of the ... |

### [npc_models_0x65_0x67_f2.c](npc_models_0x65_0x67_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Npc67_Update` | Update function of NPC model 0x67: runs the handler of its state (n->state), then the common updates (resources and pose, queued control publication, ... |
| `Npc67_Start` | State 1 of Npc67: sets state 2, shows the NPC and runs its retry sequence |
| `Npc67_UpdateNormal` | State 2 of Npc67: while the NPC lives, runs its room script and its retry sequence; when it is hurt it goes to state 3, when dead to state 4 with no health, ... |
| `Npc67_Hurt` | State 3 of Npc67, the hurt state (UpdateNormal moves the NPC here when it is hurt): looks for a change of the NPC's command |
| `Npc67_RestoreSavedPose` | State 5 of Npc67: runs the sequence that puts the NPC back at its saved pose |
| `Npc67_EndRoute` | State 6 of Npc67: runs the sequence that takes the NPC to the end of its route and into the next room |
| `Npc67_RetrySequence` | State 7 of Npc67: runs the NPC's retry sequence |
| `Npc67_Dead` | State 4 of Npc67: does nothing |
| `Npc67_RunRoomScript` | In room 0x16 runs the step of Npc67's room script that the actor's phase count selects (0 wait for the event flag, 1 walk to a spot, 2 finish, 3 stand); in any ... |
| `Npc67_WaitForEventFlag` | Phase 0 of Npc67's room script (File 2): puts the actor into state 0; both phases wait for event flag 0x79 (bit 25 of the event words) and then go on to the ... |
| `Npc65_Update` | Update function of NPC model 0x65: runs the handler of its state (n->state), then the common updates (resources and pose, queued control publication, ... |
| `Npc65_Start` | State 1 of Npc65: sets state 2, shows the NPC and runs its retry sequence |
| `Npc65_UpdateNormal` | State 2 of Npc65: while the NPC lives, runs its scenario script and its retry sequence; when it is hurt it goes to state 3, when dead to state 4 with no ... |
| `Npc65_Hurt` | State 3 of Npc65, the hurt state (UpdateNormal moves the NPC here when it is hurt): looks for a change of the NPC's command |
| `Npc65_RestoreSavedPose` | State 5 of Npc65: runs the sequence that puts the NPC back at its saved pose |
| `Npc65_EndRoute` | State 6 of Npc65: runs the sequence that takes the NPC to the end of its route and into the next room |
| `Npc65_RetrySequence` | State 7 of Npc65: runs the NPC's retry sequence |
| `Npc65_Dead` | State 4 of Npc65: does nothing |
| `Npc65_RunScenarioScript` | Runs Npc65's scripted sequence (func_006CA7A0, not decompiled) in scenario 26 (SCENARIO_FLASHBACK) only |

### [npc_step_room2route_f1.c](npc_step_room2route_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Npc_StepRoom2Route` | Runs a six-stage route: it appears at the start, walks to each of two waypoints (the next stage begins within 50 units of the point), then turns, ends the walk ... |

Made by `tools/signs.py`.
