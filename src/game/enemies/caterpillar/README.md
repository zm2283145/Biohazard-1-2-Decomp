# Caterpillar

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **caterpillar**

**This folder:** The giant caterpillar (enemy type 10): its moves, and the tables it picks its next move from at random.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [action_data_f1.c](action_data_f1.c)

**File 1 only.**

### [action_data_f2.c](action_data_f2.c)

**File 2 only.**

### [caterpillar.c](caterpillar.c)

| Function | What it does |
|---|---|
| `IdF32` | Returns v |
| `Caterpillar_RunMoveAction` | Action 1: starts one of the moves it makes at a target when it finds one, else runs the step |
| `Caterpillar_IdleStep` | Action 1, step 0 |
| `Caterpillar_PlayMotionChain` | Action 1, step 1 |
| `Caterpillar_StartIdle` | Sets its timer to one of four lengths at random and starts the idle motion unless that is playing already |
| `Caterpillar_SpitShot` | Action 2 |
| `Caterpillar_RunCrawlAction` | Action 5: runs the current step |
| `Caterpillar_CrawlToTarget` | A step of action 5 |
| `Caterpillar_ChooseMoveStep` | Starts a step of action 1 picked at random from a table, with a random timer; step 1 also gets one of two chains of motions |
| `Caterpillar_ChooseAction` | Starts an action picked at random from a table, with a random timer |
| `Caterpillar_ChooseNearAction` | As Caterpillar_ChooseAction, from the table for a target close by |
| `Caterpillar_IdleIfNotRoomOwner` | Puts an enemy that another machine runs in action 1, step 0; returns 1 when it did |
| `Caterpillar_ApplyLocalDisplacement` | Moves the enemy by its stored displacement, turned by its angles with the heading taken from its stored heading |
| `Caterpillar_TellOthersOfAction` | Passes the enemy's event on to the others in an online session |
| `test_cached_primary_state_is_one_or_five_candidate` | Whether the action last sent to the other players is 1 or 5 |
| `Caterpillar_BeginGlide` | Starts action 7 from its first step |

### [caterpillar_f1.c](caterpillar_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Caterpillar_Update` | Runs the caterpillar for a frame: remembers where it was, measures the distance to its target, answers a hit, runs its action and moves it, and tells the other ... |
| `Caterpillar_GlideToSentPose` | Action 7 |

### [caterpillar_f2.c](caterpillar_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Caterpillar_Enter` | Action 0: runs the step |
| `Caterpillar_RunAction6` | Action 6: runs the step |
| `Caterpillar_WaitThenAppear` | Waits until its set starts and then as many seconds as the set says, plays motion 0xA and then 0x10, and picks the next move when that ends or a player is ... |
| `Caterpillar_RunMoveActionF2` | Action 1: runs the step |
| `Caterpillar_ShouldDropTarget` | Whether it should let go of its target: a player or NPC that is out of the game or in one of three listed states; with any other target, whether its own flag ... |
| `Caterpillar_CanKeepTarget` | The opposite of Caterpillar_ShouldDropTarget for a player or NPC: 1 while the target is in the game and none of that holds |
| `Caterpillar_ClimbAway` | Action 1, steps 3 and 4 |
| `Caterpillar_StartMoveStep4` | Starts action 1, step 4, facing its saved heading |
| `Caterpillar_IsGoalSavedPoint` | Whether its saved point and its goal are the same |
| `Caterpillar_IsInZBandAtHeading` | Whether it faces within 0x2000 of its saved heading and stands between z 1475 and 1505; it tests no saved position |
| `Caterpillar_Attack` | Action 2: runs the step |
| `Caterpillar_AttackSingle` | Action 2, steps 0 and 1 |
| `Caterpillar_AttackDouble` | Action 2, steps 5 and 6 |
| `Caterpillar_LungeAttack` | Action 2, step 4 |
| `Caterpillar_NoHurtStep` | Action 3, step 0 |
| `Caterpillar_KnockedDown` | Action 3, step 3 |
| `Caterpillar_Die` | Action 4 |
| `Caterpillar_Hide` | Action 8 |
| `Caterpillar_StartGlide` | Starts action 7, the glide to the pose another machine sent |
| `Caterpillar_GlideToSentPose` | Action 7 |
| `Caterpillar_IsInPlay` | Whether it is in any action but 0 and 4 |
| `Caterpillar_FindPlayerToCatch` | Looks for a player to catch: needs its wait timer to be spent, the enemy to be ours to run and its target player within 200, whose place becomes its goal |
| `Caterpillar_TryMoveAtTarget` | When its target is in view (within 0x71C of straight ahead), starts action 1, step 2 with motion 3 (from frame 16 when motion 0x6E was playing) and returns 1; ... |
| `Caterpillar_TryCloseAttack` | For an enemy that is ours to run, with the player within 200 and a timer of it set: 5 times in 16 starts action 2 step 7 when the player test finds the player ... |
| `Caterpillar_ChoosePatternMove` | Unless Caterpillar_WaitIfNotRoomOwner is true, starts one of the sixteen moves of a pattern at random from a table (four action bytes, of which the third ... |
| `Caterpillar_ChooseMove` | Unless Caterpillar_WaitIfNotRoomOwner is true, starts one of sixteen moves at random from a table (action, step and phase, where the phase then becomes 0xFF, ... |
| `Caterpillar_ChooseMoveFromTable2` | Starts one of sixteen moves at random like Caterpillar_ChooseMove, from the second table; always returns 1 |
| `Caterpillar_CanGoForPlayer` | Whether the enemy can go for the target player: not when it is hardly aware of them (interest below 250), and not while it is itself in action 0 or 3 or in ... |
| `Caterpillar_SetMotion` | Starts a motion with a start frame and a blend, after copying the layer settings of set `set` to each layer; when the actor already plays that motion it only ... |
| `Caterpillar_IsPlayerNearAfterFrame` | Whether a player is within 400 units, once the actor's motion has reached `frame` |
| `func_0069F850` | A value for motions 0x78 and 0x79 by their frame: limits at 32, 54 and 122 pick it; 0 for any other motion |
| `func_0069F940` | A value for motion 0x6E by its frame, for kind 5 or 6: limits at 26, 54 and 126 pick it; 0 for any other motion or kind |
| `Caterpillar_UpdateBodyTwist` | While its twist switch is 0, clears the angles of both turns; otherwise turns a bone of its model by the three angles of the first turn |
| `Caterpillar_PickWaitValue` | Picks one of four table values at random for a wait record and starts its timer of 2 ticks over gFrameStep; a value of 0xFF leaves the record off |

### [caterpillar_2_f1.c](caterpillar_2_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_animation_and_report_timer_expiry` | Ticks the actor's animation; returns whether it ended, or for motion 3 whether the actor's wait ran out |
| `prepare_pose_interpolation_delta` | Works out how far the actor is from the place its target was last seen and how far its heading is off the saved one; returns 0 when hasSaved is not 1 or 5 or ... |

### [caterpillar_3_f1.c](caterpillar_3_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Caterpillar_SetMotion` | Starts motion from frame start, with a blend of that many frames |

### [caterpillar_4_f1.c](caterpillar_4_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Caterpillar_ChooseNext` | Picks what to do next (Caterpillar_ChooseMoveStep) and resets two of its pointers and its four floats to their starting values |

### [caterpillar_chase_f2.c](caterpillar_chase_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `show_itself` |  |
| `start_crawl_motion` | Starts the motion it chases with, or goes on with it |
| `stop_crawling` | Comes to rest, out of reach of hits |
| `next_route_node` | Goes on to the next node of the route to its target |
| `measure_goal_distance` | How far it is from the next place of its route, on the floor |

### [caterpillar_choose_next_f2.c](caterpillar_choose_next_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Caterpillar_ChooseNextF2` | Gives it its shapes back and has it choose: going away when it lost much health, an attack to the side its target is on, or the next move of its pattern |

### [caterpillar_crawl_along_route_f1.c](caterpillar_crawl_along_route_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Caterpillar_CrawlAlongRoute` | Action 1, step 2: picks the next route node and crawls toward it with motion 4 until within 30 units of its target |

### [caterpillar_dives_f2.c](caterpillar_dives_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Caterpillar_TurnRound` | Turns round on the spot, to one side in step 7 and to the other in step 8 |
| `Caterpillar_DiveAndComeUp` | Dives into the floor where it stands, then comes up ahead, turning towards its goal on the way |
| `Caterpillar_WaitThenComeOut` | Hides until its set is let out and its wait is over, then comes out into the room |
| `Caterpillar_RiseAndLunge` | Rises before its target and throws itself at it |

### [caterpillar_flinch_back.c](caterpillar_flinch_back.c)

| Function | What it does |
|---|---|
| `Caterpillar_WaitAndDropIn` | Action 6: hangs hidden until its set triggers, waits out timer0, drops to the floor and plays landing motion 15 |
| `Caterpillar_FlinchBack` | Action 3: flinches with motion 6 and slides backward along its hit direction for 6 game frames, then resumes idle |
| `Caterpillar_DieAndShrink` | Action 4: dies |
| `Caterpillar_TakeHit` | Applies incoming hit damage when owned locally, records the hit quarter-turn side and enters action 4 |
| `Caterpillar_WaitCrawlAndRest` | Action 1, step 3: idles for a random timer, crawls along its route until close to the target, then rests again |

### [caterpillar_init_f1.c](caterpillar_init_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Caterpillar_Init` | Action 0 |

### [caterpillar_long_crawl_f2.c](caterpillar_long_crawl_f2.c)

**File 2 only.**

### [caterpillar_routes_f2.c](caterpillar_routes_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `keep_chasing` | Keeps it running after its target: starts the motion, with its cry, or lets it go on |
| `Caterpillar_CrawlAlongRoute` | Crawls to its goal from one nav node to the next and looks for a target on the way |
| `Caterpillar_CrawlAfterTarget` | Goes after its target, round what is in the way |
| `Caterpillar_RunToSpot` | Runs to a spot by the nav nodes |

### [caterpillar_saved_pose_f2.c](caterpillar_saved_pose_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Caterpillar_SetGoalToNearestNode` | When node is positive and we have authority over the actor, looks up the group 2 route node nearest to it, keeps the node and its position as the actor's goal ... |
| `Caterpillar_MeasureSavedPoseDistance` | When the saved action is 1 or 5, measures how far the actor is from its saved place and heading; returns 1 within 500 units and notes whether it is more than ... |

### [caterpillar_start_and_update_f2.c](caterpillar_start_and_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Caterpillar_InitF2` | Sets the caterpillar up: its first target, its nav nodes for the room, and the action it starts with |
| `Caterpillar_UpdateF2` | Runs the caterpillar for a frame: its target, a hit, its action, how it moves, bleeds, turns its head and tilts to the floor, and tells the others when its ... |
| `Caterpillar_TurnHitPart` | Lets the part of its body that was hit give way to the blow, then come back over some frames |

### [caterpillar_tilt_f2.c](caterpillar_tilt_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Caterpillar_TiltToFloor` | Tilts and bends the caterpillar's body to match the floor slope ahead and behind it |

### [caterpillar_wait_and_hurt_f2.c](caterpillar_wait_and_hurt_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Caterpillar_WaitThenRaise` | Action handler: step 0 starts motion 3 unless it already plays and sets a timer of 120 ticks (over gFrameStep), step 1 counts it down and starts motion 4, and ... |
| `Caterpillar_WaitBeforeNextMove` | Idle action handler: steps 0xFF and 0 start motion 0 (from frame 58 when motion 0x64 or 0x65 already plays); 0xFF also sets a timer of 60 ticks, 58 longer when ... |
| `Caterpillar_RunHurtAction` | Flags the actor's slot, remembers its value and runs the handler for its current substate |
| `Caterpillar_ReactToHit` | Action handler: starts motion 0x1A in step 3 of the action and 0x16 otherwise, then plays it until the track's flag 0x40 is set |
| `Caterpillar_IsPathBlocked` | Tells whether the line from the actor to its target is blocked on grid 0 |
| `Caterpillar_WaitIfNotRoomOwner` | If this machine does not run the enemy, puts it in action 5 for a random wait and returns 1; otherwise returns 0 |
| `Caterpillar_IsRoomOwner` | Whether this player owns the actor's room, where the session asks for an owner |

### [hit_shapes_f1.c](hit_shapes_f1.c)

**File 1 only.**

### [hit_shapes_f2.c](hit_shapes_f2.c)

**File 2 only.**

### [move_choices_f2.c](move_choices_f2.c)

**File 2 only.**

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
