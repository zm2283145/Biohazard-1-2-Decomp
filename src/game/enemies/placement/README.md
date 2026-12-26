# Placement

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **placement**

**This folder:** Placing the room's enemies, and running them every frame.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [actor_alloc_f1.c](actor_alloc_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Enemy_AllocModelNode` | Allocates an enemy node for a cutscene or scripted prop, loads its textures and model, shows all of its parts, and starts the phase-fraction task for kind ... |

### [actor_alloc_f2.c](actor_alloc_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_AllocModelNode` | As File 1's (actor_alloc_f1.c): allocates an enemy node for a cutscene or scripted prop, loads its textures and model and shows all of its parts |

### [cutscene_actor.c](cutscene_actor.c)

| Function | What it does |
|---|---|
| `ScriptedEnemy_Update` |  |

### [enemy_set_route_walk_f2.c](enemy_set_route_walk_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EnemySet_WalkFixedRoute` | Once in a while: takes a set to the next point of its room, or to the next room of the route when there is none left |

### [placement.c](placement.c)

| Function | What it does |
|---|---|
| `Enemy_Alloc` | Takes a free enemy from the pool, clears it and links it first in the list (last with back) |
| `Enemy_LoadAssets` | Loads the textures, model and motions of an enemy's type for its model slot |
| `test_current_session_mode_equals_one_candidate` | Tells whether this is an offline game (a one-line wrapper of is_session_offline) |
| `Placement_CreateRoomEnemies` |  |
| `Enemy_LoadTargetPriorities` | Copies the four numbers that say which players an enemy prefers to target from the table, by its enemy set's row and its choice |
| `Enemy_SetUpFromSet` | Sets an enemy up from its enemy set: health, place and direction, size, target and the numbers that say how it behaves |
| `func_006897A0` |  |
| `EnemySet_ApplyToEnemy` | Loads an enemy set entry's state into its enemy when the entry is in the current room (health, posture and the action its type starts in); otherwise hides the ... |

### [placement_5_f1.c](placement_5_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `walk_actor_list_tail_to_head` | Draws each visible enemy within its draw distance and marks the others as not drawn |

### [placement_alloc_f2.c](placement_alloc_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_Alloc` | Takes a free enemy from the pool, clears it and links it first in the list (last with back) |

### [placement_create_f2.c](placement_create_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `is_set_wanted` |  |
| `Placement_CreateRoomEnemies` | Creates the enemies of the room the players have entered from its enemy sets, loading their assets and sounds, and the enemies of the types that go from room ... |

### [placement_draw_f2.c](placement_draw_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemies_DrawAll` | Draws the room's enemies: runs the draw function of each active, visible one that is not off screen, and notes which were drawn |

### [placement_enemy_list.c](placement_enemy_list.c)

| Function | What it does |
|---|---|
| `load_scenario_emd_records_and_expand_selected_spawn_group_candidate` | Loads the scenario's list of enemies from the disc (e%03d.emd, or sgl_e%03d.emd offline) and copies the enemies of this difficulty and game variant into the ... |
| `Enemy_FindRouteIndex` | Stores the position of the enemy's room in its route list, or -1 when it has no route |

### [placement_frame_f2.c](placement_frame_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006965E0` | Runs the room's enemies for one frame: updates them, then lists the active ones |
| `Enemy_MarkBeatenSets` | Marks each enemy set whose scene flag is up and whose enemy has no health left or is down as beaten, in a table of bits |
| `Enemy_GetBitMask` | Returns the mask with bit n set |

### [placement_load_enemy_list_f2.c](placement_load_enemy_list_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Placement_LoadEnemyList` | Loads the scenario's list of enemies and sets up those that belong to the difficulty and to the chance of this game: place, health and way |

### [placement_pool.c](placement_pool.c)

| Function | What it does |
|---|---|
| `func_00687E90` | Empties the enemy pool: clears the 50 enemies, lists them all as free and leaves none in use |

### [placement_save_room.c](placement_save_room.c)

| Function | What it does |
|---|---|
| `Enemy_SaveRoomToSets` | Leaving a room (not as a guest online): each enemy's place, health and target go back into its enemy set, for when the room is entered again |

### [placement_script_flags.c](placement_script_flags.c)

| Function | What it does |
|---|---|
| `apply_eight_text_bank_auxiliary_bit_commands_except_selector_two_candidate` | Goes through row n of the table the room's messages start with: eight script flags, each switched on (bit 15 set), off, or left (0xFFFF) |
| `set_or_clear_auxiliary_spk_bit` | Switches script flag n on or off |

### [sight_and_turning.c](sight_and_turning.c)

### [update_slots_f1.c](update_slots_f1.c)

**File 1 only.**

### [update_slots_f2.c](update_slots_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
