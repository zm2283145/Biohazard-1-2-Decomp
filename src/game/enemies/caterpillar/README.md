# Caterpillar

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **caterpillar**

**This folder:** Giant caterpillar (type 10).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [caterpillar.c](caterpillar.c)

| Function | What it does |
|---|---|
| `IdF32` | Returns v |
| `select_targeted_category_nine_behavior` | Action 1: starts one of the moves it makes at a target when it finds one, else runs the step |
| `service_category_nine_idle_motion` | Action 1, step 0 |
| `service_category_nine_ce7_selected` | Action 1, step 1 |
| `func_005A2730` | Sets its timer to one of four lengths at random and starts the idle motion unless that is playing already |
| `func_005A27C0` | Action 2 |
| `func_005A28E0` | Action 5: runs the step (jtbl_23A8C8) |
| `func_005A2900` | A step of action 5 |
| `func_005A32B0` | Starts a step of action 1 picked at random from D_006D74B0, with a random timer; step 1 also gets one of two chains of motions |
| `func_005A3390` | Starts an action picked at random from D_006D74C0, with a random timer |
| `func_005A3470` | As func_005A3390, from the table for a target close by (D_006D7500) |
| `force_category_nine_idle_state_when_room_authority_is_denied` | Puts an enemy that another machine runs in action 1, step 0; returns 1 when it did |
| `rotate_local_cD8_displacement` | Moves the enemy by the displacement at 0xCD8, turned by its angles with the heading taken from 0xCE4 |
| `forward_actor_6f18a0_transition_code_in_session_mode_one_candidate_005A37B0` | Passes the enemy's event (0xC36) on to the others in an online session |
| `test_cached_primary_state_is_one_or_five_candidate` | Whether the action kept at 0xCC2 (the one last sent to the other players) is 1 or 5 |
| `enter_actor_primary_seven_cached_pose_interpolation_with_cleared_subphases_candidate` | Starts action 7 from its first step |
| `Caterpillar_WaitAndDropIn` | Action 6: hangs hidden until its set triggers, waits out timer0, drops to the floor and plays landing motion 15 |
| `Caterpillar_FlinchBack` | Action 3: flinches with motion 6 and slides backward along its hit direction for 6 game frames, then resumes idle |
| `Caterpillar_TakeHit` | Applies incoming hit damage when owned locally, records the hit quarter-turn side and enters action 4 |
| `Caterpillar_WaitCrawlAndRest` | Action 1, step 3: idles for a random timer, crawls along its route until close to the target, then rests again |

### [caterpillar_f1.c](caterpillar_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `update_category_nine_actor` | Runs the caterpillar for a frame: remembers where it was, measures the distance to its target, answers a hit, runs its action and moves it, and tells the other ... |
| `interpolate_cached_actor_position_and_yaw_over_twenty_calls_then_restore_state` | Action 7 |
| `Caterpillar_Init` | Action 0 |

### [caterpillar_f2.c](caterpillar_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00698920` | Action 0: runs the step |
| `func_00698D50` | Action 6: runs the step |
| `func_00698D70` | Waits until its set starts and then as many seconds as the set says, plays motion 0xA and then 0x10, and calls func_0069E9E0 when that ends or a player is ... |
| `func_006994A0` | Action 1: runs the step |
| `func_0069AE70` | Whether it should let go of its target: a player or NPC that is out of the game, poisoned (status 8), has status 0x400 or 0xA in byte 0x54B; with any other ... |
| `func_0069AF10` | The opposite of func_0069AE70 for a player or NPC: 1 while the target is in the game and none of that holds |
| `func_0069AFA0` | Action 1, steps 3 and 4 |
| `func_0069C590` | Starts action 1, step 4, facing the heading kept at 0xD78 |
| `func_0069C5C0` | Whether its points at 0xD30 and 0xC60 are the same |
| `func_0069C620` | Whether it faces within 0x2000 of the heading at 0xD78 and stands between z 1475 and 1505 |
| `func_0069CA00` | Action 2: runs the step |
| `func_0069CA20` | Action 2, steps 0 and 1 |
| `func_0069CBC0` | Action 2, steps 5 and 6 |
| `func_0069D7C0` | Action 2, step 4 |
| `func_0069DA20` | Action 3, step 0 |
| `func_0069DBC0` | Action 3, step 3 |
| `func_0069DFC0` | Action 4 |
| `func_0069E1F0` | Action 8 |
| `func_0069E2E0` | Starts action 7, the glide to the pose another machine sent |
| `func_0069E300` | Action 7 |
| `func_0069E4B0` | Whether it is in any action but 0 and 4 |
| `func_0069E7B0` | Looks for a player to catch: needs the timer at 0xD80 to be spent, the enemy to be ours to run and its target player within 200, whose place becomes its goal |
| `func_0069E920` | When its target is in view (within 0x71C of straight ahead), starts action 1, step 2 with motion 3 (from frame 16 when motion 0x6E was playing) and returns 1; ... |
| `func_0069ED00` | For an enemy that is ours to run, with the player within 200 and the halfword at 0xD7C set: 5 times in 16 starts action 2 step 7 when func_00611900 finds the ... |
| `func_0069EDF0` | Unless func_0069F590 is true, starts one of the sixteen moves of a pattern at random (D_0073C790: four action bytes, of which the third becomes 0xFF) with a ... |
| `func_0069EEE0` | Unless func_0069F590 is true, starts one of sixteen moves at random (D_0073C890: action, step and phase, where the phase then becomes 0xFF, and a flag for ... |
| `func_0069EFE0` | Starts one of sixteen moves at random like func_0069EEE0, from the table at D_0073C8D0; always returns 1 |
| `func_0069F3E0` | Whether the enemy can go for the player at 0xC43: not when it is hardly aware of them (below 250 in the table at 0xC00), and not while it is itself in action 0 ... |
| `func_0069F480` | Starts a motion (D_0073C524) with a start frame and a blend, after copying the layer bytes of set `set` (D_0073C928) to 0x1FF of each layer; when the actor ... |
| `func_0069F7A0` | Whether a player is within 400 units, once the actor's motion has reached `frame` |
| `func_0069F850` | A value for motions 0x78 and 0x79 by their frame: limits at 32, 54 and 122 pick it; 0 for any other motion |
| `func_0069F940` | A value for motion 0x6E by its frame, for kind 5 or 6: limits at 26, 54 and 126 pick it; 0 for any other motion or kind |
| `func_0069FA50` | While byte 0xD69 is 0, clears the first angles of both turns at 0xD44 and 0xD56 and the halfwords at 0xD4C and 0xD5E; otherwise turns model bone 0xD55 by the ... |
| `func_0069FA90` | Picks one of four table values at random for a wait record and starts its timer of 2 ticks over D_24B1D0; a value of 0xFF leaves the record off |

### [caterpillar_2_f1.c](caterpillar_2_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_animation_and_report_timer_expiry` | Ticks the actor's animation; returns whether it ended, or for motion 3 whether the actor's wait ran out |
| `prepare_pose_interpolation_delta` | Works out how far the actor is from the place its target was last seen and how far its heading is off the saved one; returns 0 when hasSaved is not 1 or 5 or ... |
| `Caterpillar_CrawlAlongRoute` | Action 1, step 2: picks the next route node and crawls toward it with motion 4 until within 30 units of its target |

### [caterpillar_3_f1.c](caterpillar_3_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_005A3160` | Starts motion from frame start, with a blend of that many frames |

### [caterpillar_4_f1.c](caterpillar_4_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_005A3200` | Picks what to do next (func_005A32B0) and resets the pointers at 0x1A8 and 0x1D8 and the four floats from D_006F4CA8 |

### [caterpillar_5_f2.c](caterpillar_5_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0069B9C0` | Action handler: step 0 starts motion 3 unless it already plays and sets a timer of 120 ticks (over D_24B1D0), step 1 counts it down and starts motion 4, and ... |
| `func_0069C870` | Idle action handler: steps 0xFF and 0 start motion 0 (from frame 58 when motion 0x64 or 0x65 already plays); 0xFF also sets a timer of 60 ticks, 58 longer when ... |
| `func_0069D9D0` | Flags the actor's slot, remembers its value at 0x11C and runs the handler for its current substate |
| `func_0069DA30` | Action handler: starts motion 0x1A in step 3 of the action and 0x16 otherwise, then plays it until the track's flag 0x40 is set |
| `func_0069F0D0` | Tells whether the line from the actor to the one in D_24B1F4 is blocked on grid 0 |
| `func_0069F590` | When the actor's check passes, puts it in action 5 with a random wait and returns 1 |
| `func_0069F620` | Whether this player owns the actor's room, where the session asks for an owner |

### [caterpillar_6_f2.c](caterpillar_6_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0069F630` | When node is positive and we have authority over the actor, looks up the group 2 route node nearest to it, keeps the node and its position as the actor's goal ... |
| `func_0069E210` | When the saved action is 1 or 5, measures how far the actor is from its saved place and heading; returns 1 within 500 units and notes whether it is more than ... |

Made by `tools/signs.py`.
