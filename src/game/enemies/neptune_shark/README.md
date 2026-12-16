# Neptune shark

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **neptune shark**

**This folder:** Mutant shark Neptune (type 26).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [neptune_shark.c](neptune_shark.c)

| Function | What it does |
|---|---|
| `tick_wait_for_gate` | Hides the actor until its counter at 0xCE4 has run out and func_0069A7B0 allows it, then puts it at its start position in action 2 |

### [neptune_shark_f1.c](neptune_shark_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_0069A200` | Runs a 6ce actor for one frame: clears its per-frame flags and speed, keeps its last position, picks its target, reacts to a hit, runs the handler for its ... |
| `func_0069A620` | Runs the handler for the actor's current substate |
| `func_0069AC90` | Sets two actor flags and runs the handler for its current substate |
| `func_0069ACD0` | Actor 6CE rise-and-drop sequence: act[2] steps the main motion (rise, hold, turn around, fall) while act[3] runs a second, shorter vertical step in parallel |
| `func_0069B3E0` | Copies the player's position into the actor and runs the handler for its substate |
| `func_0069B6D0` | Flags the actor's slot and runs the handler for its substate |
| `reset_actor_6ce_route_shape` | Resets the actor's shape and colour fields to the defaults of its variant and puts it in its first action |
| `Neptune_Init` | Sets up Neptune's target, collision spheres, shadow, water height (-1280) and turn speeds, or its floating corpse pose when already dead |
| `Neptune_LungeAndBite` | Action 2, steps 1 and 2: dives with motion 6, surfaces 400 units from its target to lunge with motion 7, and either bites the grabbed victim (motion 8) or ... |
| `Neptune_SwimAndSpotTarget` | Action 5, step 1: swims toward its goal, turning around when the goal is behind it, and switches to attack when it spots the target within 500 units |

### [neptune_shark_2_f1.c](neptune_shark_2_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `set_actor_6ce_descriptor_after_track_count_scan_candidate` | Starts a motion |

### [neptune_shark_3_f1.c](neptune_shark_3_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_0069A7B0` | Looks for a player that is not in action 21 to 24 and stands in the box x 1000 to 1200, z 5700 to 7800; binds the first one found as the actor's target and ... |
| `force_actor_6ce_height_minus_1280` | Sets the actor's height to minus 1280 when its mode byte is 99 |

### [neptune_shark_4_f1.c](neptune_shark_4_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_0069ABF0` | Finds the first of the four players that is in action state 0x21 and makes it the actor's target; returns 1 when found |

### [neptune_shark_5_f1.c](neptune_shark_5_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_0069B720` | Action 3, steps 0 to 2 |
| `select_actor_6ce_primary_one_variant` | Starts action 1 at step 0, or at step 1 when unk4 is not 0 |
| `select_actor_6ce_variant_primary_one` | Starts action 1 at step 0, or action 2 at step 1 when unk4 is not 0 |
| `func_0069BBE0` | Takes a hit: remembers the attacker and the side it came from (unkB1F, in quarter turns), takes the damage off and starts action 3 at the step for how hard it ... |
| `forward_actor_6f18a0_transition_one` | In an online session, tells the other players about the shark's new action |
| `Neptune_DieAndFloat` | Action 4: plays its death motion (14 then 15), counts a kill for the target and floats up 20 units after 50 frames |

Drafts that do not match the game yet: `set_start_position`.

Made by `tools/signs.py`.
