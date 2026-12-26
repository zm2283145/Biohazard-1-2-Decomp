# Queen leech

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **queen leech**

**This folder:** The Queen Leech (enemy type 19), a boss: its moves, the tables it picks them from, and the bursts of its death.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [action_data.c](action_data.c)

### [queen_leech.c](queen_leech.c)

| Function | What it does |
|---|---|
| `QueenLeech_Update` | Runs the queen leech for one frame: its current action, the delay before its next sound and the swaying of its eight pairs of joints |
| `QueenLeech_Init` | Sets the queen leech up: it picks its first target and starts in its pose and colours, 20 units above the floor |
| `QueenLeech_RunMovingAction` | Action 1 (waiting and watching): runs the step in act[1] |
| `QueenLeech_WaitIdleStep` | Action 1, steps 0 and 1 |
| `QueenLeech_AlertStep` | Action 1, step 2 |
| `QueenLeech_WatchTargetStep` | Action 1, step 3 |
| `QueenLeech_WatchPlayersStep` | Action 1, steps 4 and 6 |
| `QueenLeech_EnterAttackStep` | Action 1, step 5 |
| `QueenLeech_RunAttackAction` | Action 2 (attacking): runs the step in act[1] |
| `QueenLeech_AttackWithWindupStep` | Action 2, step 0 |
| `QueenLeech_AttackStep` | Action 2, steps 1 and 3 |
| `QueenLeech_SpitStep` | Action 2, step 2 |
| `QueenLeech_RunHurtAction` | Action 3 (hurt): marks its enemy set as hurt, remembers who hurt it and runs the step in act[1] |
| `QueenLeech_PlayDeath` | The queen leech plays its two death motions, moving to its final place in the second and setting off pairs of effects around it |
| `QueenLeech_ChooseStep` | The queen leech picks its next step from its target and the motion it is playing, trying an attack on a nearby player first |
| `QueenLeech_TryAttack` | Looks for one of the four players the actor can pick that is in the game and close enough, and enters the action chosen by QueenLeech_PickAttackByDistance with ... |
| `QueenLeech_PickAttackByDistance` | Rates how far the target stands from the actor: returns the action step to take (1, 2 or 3), 0 when none or 0xFF when the target is too far (or the room does ... |
| `QueenLeech_AnswerHit` | Works out how the queen leech answers a hit, writes its new health back to the room and picks how it reacts |
| `QueenLeech_YieldToRoomOwner` | When this console does not run the queen leech (another player's does), puts it in its waiting action with a random wait and returns 1; else returns 0 |
| `QueenLeech_ClearHitKind` | Clears how it was hit when it is in one of its four watching motions |
| `QueenLeech_HasSavedPlace` | Tells whether the queen leech has a saved place to glide back to |

### [queen_leech_2.c](queen_leech_2.c)

| Function | What it does |
|---|---|
| `QueenLeech_InitTailSwing` | Sets the 16 joint oscillators to their starting angle and frame-rate-scaled speed, with paired start delays |
| `QueenLeech_StepJointSwing` | Steps one joint oscillator through its initial delay, outward swing, deceleration, reversal, and return |

### [queen_leech_choose.c](queen_leech_choose.c)

| Function | What it does |
|---|---|
| `QueenLeech_ChooseNext` | Picks the nearest player as its target and its next step (QueenLeech_ChooseStep), and sets its shadow and collision sphere |
| `QueenLeech_PickRandomAction` | Starts one of 16 actions at random from the table, unless it is not ours to run |

### [queen_leech_flinch.c](queen_leech_flinch.c)

| Function | What it does |
|---|---|
| `QueenLeech_Flinch` | Action 3, steps 0, 1 and 3 to 6 |

### [queen_leech_helpers_f1.c](queen_leech_helpers_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `QueenLeech_WatchPlayersInvulnerable` | Action 1, step 6 |
| `QueenLeech_FindNearestPlayer` | @bug: the status 8 test looks at the closest player so far, not at the one being tested; until one is found it reads player 0xFF, far past the four players |
| `QueenLeech_FindPlayerWithin` | The number (from 1) of the first player closer than limit, of those in the game, without status 8 and not (as character 2) in motion 0x41; 0 when there is ... |
| `QueenLeech_SendActionOnline` | In an online session, tells the other players about the queen leech's new action |
| `QueenLeech_StartGlide` | Starts action 5 (gliding back to its saved place) at step 0 |

### [queen_leech_helpers_f2.c](queen_leech_helpers_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `QueenLeech_WatchPlayersInvulnerable` | Action 1, step 6 |
| `QueenLeech_StartMotion` | Starts a motion with a blend of the given length from a frame (a motion that is playing already plays on) and turns its tracks on |
| `QueenLeech_FindNearestPlayer` | Returns the number (0 to 3) of the in-game player nearest to the given actor, leaving out character 2 while the byte at 0x54B is 0x41; 0xFF when there is none |
| `QueenLeech_SendActionOnline` | In an online session, tells the other players about the queen leech's new action |
| `QueenLeech_StartGlide` | Starts action 5 (gliding back to its saved place) at step 0 |

### [queen_leech_players_and_glide_f2.c](queen_leech_players_and_glide_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `QueenLeech_FindPlayerWithin` | The number (from 1) of the first player closer than limit, of those in the game, without status 8 and not (as character 2) in motion 0x41; 0 when there is ... |
| `QueenLeech_CanGlideToSavedPlace` | When the saved action is 1, works out the way and the turn to the saved place, and whether it is more than 200 away |

### [queen_leech_saved_place_f1.c](queen_leech_saved_place_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `QueenLeech_CanGlideToSavedPlace` | When the saved action is 1, works out the way and the turn to the saved place and whether it is far |

### [queen_leech_stagger_and_glide.c](queen_leech_stagger_and_glide.c)

| Function | What it does |
|---|---|
| `QueenLeech_StaggerStep` | Action 3, step 2 |
| `QueenLeech_GlideToSavedSpotStep` | Action 5 |

### [step_tables.c](step_tables.c)

Made by `tools/signs.py`.
