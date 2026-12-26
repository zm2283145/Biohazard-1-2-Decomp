# Neptune shark

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **neptune shark**

**This folder:** The mutant shark Neptune (enemy type 26): its shadow and the shapes a hit is tested against.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [hit_shapes_f1.c](hit_shapes_f1.c)

**File 1 only.**

### [neptune_shark.c](neptune_shark.c)

| Function | What it does |
|---|---|
| `Neptune_PickStartPosition` | Puts the shark at its start position: x 450 with the target's z, facing a quarter turn; two times in three it moves z to 5700 plus 100 times a roll of 0 to 19 |
| `Neptune_WaitForPlayerStep` | Action 1, step 0 |

### [neptune_shark_f1.c](neptune_shark_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Neptune_Init` | Sets up Neptune's target, collision spheres, shadow, water height (-1280) and turn speeds, or its floating corpse pose when already dead |
| `Neptune_LungeAndBite` | Action 2, steps 1 and 2: dives with motion 6, surfaces 400 units from its target to lunge with motion 7, and either bites the grabbed victim (motion 8) or ... |
| `Neptune_SwimAndSpotTarget` | Action 5, step 1: swims toward its goal, turning around when the goal is behind it, and switches to attack when it spots the target within 500 units |
| `Neptune_SwimRoute` | Action 1, steps 1 to 3: swims from route node to route node |

### [neptune_shark_2_f1.c](neptune_shark_2_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `set_actor_6ce_descriptor_after_track_count_scan_candidate` | Starts a motion |

### [neptune_shark_5_f1.c](neptune_shark_5_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Neptune_DieAndFloat` | Action 4: plays its death motion (14 then 15), counts a kill for the target and floats up 20 units after 50 frames |

### [neptune_shark_actions_f1.c](neptune_shark_actions_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Neptune_Update` | Runs the shark for one frame: clears its per-frame flags and speed, keeps its last position, picks its target, reacts to a hit, runs the handler for its action ... |
| `Neptune_Move` | Action 1 (waiting): runs the step in act[1] |
| `Neptune_Attack` | Action 2 (attacking): switches its floor handling off and runs the step in act[1] |
| `Neptune_LeapStep` | Action 2, step 0 |
| `Neptune_RunChaseAction` | Runs the step in act[1] of the shark's fourth action, after copying the target player's position into the shark |
| `Neptune_Hurt` | Action 3 (hurt): marks its enemy set as hurt and runs the step in act[1] |
| `Neptune_ResetForNextAttack` | Gets the shark ready for its next attack: forgets its targets, picks its first action and restores its shadow, hit shape and collision sphere |

### [neptune_shark_hit_f1.c](neptune_shark_hit_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Neptune_Flinch` | Action 3, steps 0 to 2 |
| `Neptune_StartIdleAction` | Starts action 1 at step 0, or at step 1 for the second kind of shark |
| `Neptune_StartIdleOrAttackAction` | Starts action 1 at step 0, or action 2 at step 1 for the second kind of shark |
| `Neptune_TakeHit` | Takes a hit: remembers the attacker and the side it came from (unkB1F, in quarter turns), takes the damage off and starts action 3 at the step for how hard it ... |
| `Neptune_SendActionOnline` | In an online session, tells the other players about the shark's new action |

Drafts that do not match the game yet: `Neptune_PickStartPosition`.

### [neptune_shark_pick_target_f1.c](neptune_shark_pick_target_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Neptune_TargetPlayerInAction21` | Makes the first of the four players that is in action 21 the shark's target; returns 1 when there is one |

### [neptune_shark_trigger_box_f1.c](neptune_shark_trigger_box_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Neptune_FindPlayerInTriggerBox` | Looks for a player in the shark's trigger box (not in action 21 to 24); the first one found becomes its target |
| `Neptune_ForceDepth` | Puts the shark at a fixed depth (-1280) when its floor handling is in the state Neptune_Update sets every frame |

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

Made by `tools/signs.py`.
