# Command steps

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [other characters](..) > **command steps**

**This folder:** The steps a computer-run character goes through to carry out each command.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [command_steps.c](command_steps.c)

| Function | What it does |
|---|---|
| `initialize_command_state_one_without_activation_or_phase_reset_candidate` | Puts the NPC in action 0 and command state 1 and clears its script bytes |

### [command_steps_f1.c](command_steps_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `dispatch_6c45d0_eight_command_states_and_common_post_steps_candidate` | Runs the handler for the NPC's current command state, then its common updates |
| `initialize_room_route_reset` | Clears the NPC's way and step bytes, puts it in action 0 and state 1 and, unless flag 0x80000 is set, shows it |
| `set_command_state_two` | Sets the NPC's command state to 2 and shows it |
| `func_00692210` | Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments |
| `func_00692220` | Calls tick_actor_route_endpoint_and_room_transfer_sequence_candidate with its arguments |
| `func_00692230` | Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments |
| `func_00692240` | Runs the NPC's related record retry sequence |
| `func_00692250` | (empty) |
| `advance_demo_room_script_phase` | Moves a demo room script to its next phase and clears its sub-phase state |
| `start_motion_six_then_wait_fcc` | Starts mode 6 and a notification, then waits for a sound bank and moves the demo script on |
| `dispatch_6c52a0_eight_command_states_and_common_post_steps_candidate` | Runs the handler for the NPC's current command state, then its common updates |
| `enter_related_command_two_enable` | Sets the NPC's command state to 2, shows it and runs its related record retry sequence |
| `func_00692ED0` | Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments |
| `func_00692EE0` | Calls tick_actor_route_endpoint_and_room_transfer_sequence_candidate with its arguments |
| `func_00692EF0` | Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments |
| `func_00692F00` | Runs the NPC's related record retry sequence |
| `func_00692F10` | (empty) |
| `admit_actor_6c_command_sequence` | For a few scenarios, starts the actor's command phase |

### [command_steps_f2.c](command_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006A54C0` | Per-frame update of an NPC: the handler of its state, its common resources and pose, then the messages about it |
| `func_006A55F0` | Shows the actor, sets its state to 2 and steps its retry sequence |
| `func_006A5640` | Steps the actor's retry sequence |
| `func_006A5660` | State 2 of an NPC: runs its commands and its retry sequence while it lives; dying, it goes to state 3, dead, to state 4 with no health |
| `admit_actor_6c_command_sequence` | For a few scenarios, starts the actor's command phase |
| `request_command_phase_move` | Starts command request 0x64D: the NPC takes way 8 (restarting its action when it was not on it yet) unless it is in the state 0x8000000, and the request is ... |
| `Npc_HoldCommandPhaseMove` | Holds an NPC in its command's movement, asking for it again each time it ends, until the scenario lets it move on |

### [command_steps_2_f1.c](command_steps_2_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `classify_command_admission_or_tick_room8` | Runs the room 8 demo phases while the NPC lives; when it is hurt or dead, sets its state, zeroes its health and sends the change |
| `dispatch_room8_four_demo_phases` | Room 8 runs one of four demo phase steps by the phase word at 0x1150; room 11 runs its waypoint cycle step |
| `gate_actor_6c_command_adapter` | Runs the NPC's command sequence while it lives; when it is hurt or dead, sets its state, zeroes its health and sends the change |
| `initialize_actor_6c_command_phase` | Keeps an NPC at request 0x64D (way 8), asking again each time it ends, and moves to the next phase once scenario halfword 0 is not 1, the NPC's 0xBB4 is 0x79 ... |

### [command_steps_3_f1.c](command_steps_3_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `wait_global4_then_resolve_target_enqueue` | Keeps the actor hidden until a global flag is set, then places it at its saved position, queues a request and moves the demo script on |

### [command_steps_4_f2.c](command_steps_4_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006A5610` | State 5 of an NPC: steps its return to the saved place |
| `func_006A5620` | State 6 of an NPC: steps its walk to the end of its route and into the next room |
| `func_006A5630` | State 3 of an NPC (dying): looks for a change of its command |
| `func_006A5650` | Empty function |

### [npc_step_room11patrol_f1.c](npc_step_room11patrol_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Npc_StepRoom8DemoTalk` | Plays room 8 demo phase 2 gestures, timed SPK speech lines and notices, then advances the demo phase |
| `Npc_StepRoom8DemoExit` | Turns and walks the room 8 demo NPC out, sets event flag 3, and saves its record in room 11 |
| `Npc_StepRoom11Patrol` | Walks the room 11 NPC back and forth across three patrol points, pausing 90 frames at flagged stops |

Made by `tools/signs.py`.
