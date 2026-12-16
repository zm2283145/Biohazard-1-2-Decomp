# Placement

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **placement**

**This folder:** Placing the room's enemies, and running them every frame.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [actor_alloc_f1.c](actor_alloc_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Enemy_AllocModelNode` | Allocates an enemy node for a cutscene or scripted prop, loads its textures and model, shows all of its parts, and starts the phase-fraction task for kind 0x1B |

### [cutscene_actor.c](cutscene_actor.c)

| Function | What it does |
|---|---|
| `tick_cutscene_owned_actor_script_motion_and_action_23_callbacks_candidate` | Runs an actor owned by a cutscene: shows it on step 1, switches to action 0x23 when flagged, steps its scripted translation and yaw over moveFrames, and ... |

### [placement.c](placement.c)

| Function | What it does |
|---|---|
| `Thing_Alloc` | A free thing, put first in the list (last with back) |
| `load_descriptor_selected_actor_texture_model_and_sound_resources_candidate` | Gives a thing's model slot the model, textures and motions of its type's entry n |
| `test_current_session_mode_equals_one_candidate` | Whether the session mode is 0 (is_idle) |
| `initialize_actor_four_priority_selectors_from_emd_policy_candidate` | Copies the thing's four numbers for unkBB6 from D_006FB4E0 |
| `Thing_SetUpFromSet` | Sets a thing up from its enemy set: health, place and direction, size, target, and the numbers that say how it behaves |

Drafts that do not match the game yet: `instantiate_current_room_and_admitted_remote_emd_actor_nodes_and_sound_set_candidate`, `func_006897A0`.

### [placement_f2.c](placement_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00687E90` | Empties the pool of things: all 50 are free |
| `func_006965E0` | Runs func_00696610, then lists the active enemies again |
| `func_006975E0` | Sets a bit in the byte at 0x491192 (its number at 0x5E of the set) for each enemy set whose scene flag is up and whose enemy has no health left or is down (bit ... |
| `func_00697B70` | Bit n of a mask: 1 for n = 0 |

### [placement_2.c](placement_2.c)

| Function | What it does |
|---|---|
| `apply_eight_text_bank_auxiliary_bit_commands_except_selector_two_candidate` | Goes through row n of the table the room's messages start with: 8 script flags, each switched on (with bit 15) or off, or 0xFFFF for none |
| `set_or_clear_auxiliary_spk_bit` | Switches script flag n on or off |

### [placement_3.c](placement_3.c)

| Function | What it does |
|---|---|
| `resolve_emd_route_selector` | Stores the position of the enemy's room in its route list, or -1 when it has no route |

Drafts that do not match the game yet: `load_scenario_emd_records_and_expand_selected_spawn_group_candidate`.

### [placement_4.c](placement_4.c)

| Function | What it does |
|---|---|
| `func_00687E90` | Empties the pool: clears the 50 things, lists them all as free and leaves none in use |

### [placement_5_f1.c](placement_5_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `walk_actor_list_tail_to_head` | Draws each visible enemy within its draw distance and marks the others as not drawn |

### [placement_6.c](placement_6.c)

| Function | What it does |
|---|---|
| `Enemy_SaveRoomToSets` | Leaving a room (not as a guest online): each enemy's place, health and target go back into its set entry, for when the room is entered again |

### [placement_7_f2.c](placement_7_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006958A0` | Takes a task record from the free list, clears it and links it at the front or back of the list |

### [placement_8_f2.c](placement_8_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00695990` | Draws the room's things: runs the draw function of each active, visible one that func_00596B10 does not leave out, unless the byte at 0x490102 is set, and ... |

Made by `tools/signs.py`.
