# Giant spider

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **giant spider**

**This folder:** The giant spider (enemy type 7): it walks on floors, walls and ceilings, attacks, spits, leaps and drops down.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [giant_spider.c](giant_spider.c)

| Function | What it does |
|---|---|
| `GiantSpider_IdleStep` | Plays its idle motion and counts down its wait; when a target appears or the wait ends it picks its next action |
| `GiantSpider_TurnInPlaceStep` | Plays a turning motion and turns the spider on the spot, to the side its variant says, until the wait ends; then it chooses its next action |
| `GiantSpider_DropToFloor` | The spider falls from the surface it clings to to the floor and lands, then chooses what to do next, or goes to its death action when it has no health left |
| `restore_surface_action` | Gets the spider back to the action it was in before a turn onto another surface: restores the saved step and the motion for the new surface |
| `GiantSpider_TurnOntoSurface` | Plays the turn onto another surface, then goes back to what the spider was doing, now standing on the new surface |
| `GiantSpider_SlideBackStep` | Slides the spider back to the position and heading it saved, over 20 frames, while it plays its walking motion; then goes back to its saved action |
| `GiantSpider_Attack` | Action 2, attacking: runs the attack step the spider is in |
| `GiantSpider_SpitStep` | While it has a target, plays one motion and at frame 16 spits a shot at the target; then chooses its next action |
| `GiantSpider_LeapAtTargetStep` | Leaps at its target: plays the jump motion with a hit zone, falls under its own weight when high above the floor, and chooses its next move when it lands |
| `GiantSpider_SpitSlowStep` | While it has a target, plays one motion and at frame 30 spits a shot at the target; then chooses its next action |
| `prepare_drop` | Starts the fall of a drop from a surface: it is falling, so no floor holds it, and it turns to face along the surface it left |
| `tick_drop` | The fall of a drop: both start differently, then run the falling motion until the timer ends, then land |
| `finish_drop` | The end of a drop: when the landing motion ends it goes to action 4, step 1 alive, else step 2 |
| `GiantSpider_JumpOffSurfaceStep` | Jumps off the surface it clings to in an arc, hangs for a moment, then falls |
| `GiantSpider_Drop` | Drops from the surface the spider clings to and falls, faster every frame |
| `GiantSpider_StartRandomIdle` | Saves its state and starts action 1 at a random step (0 to 2; only 0 or 1 after step 2) |
| `GiantSpider_ChooseAction` | The giant spider picks its next move from the distance and angle of its target and the surface it clings to: chase, bite, lunge, or turn to face it first |
| `GiantSpider_RollTurnSide` | In action 1, step 2, picks at random which way it turns (0 or 1) |
| `GiantSpider_SetStepTimers` | Clears the spider's timers, arms the wait of the step it starts (a random time for some steps) and rolls its turn side |
| `turn_onto_surface` | Puts the spider on the surface it met: turns it to face along it (turned half way round when it hangs on a ceiling and the surface runs across its normal), ... |
| `GiantSpider_TurnOntoWall` | The giant spider looks a short way ahead along its path and turns onto a surface it can climb |
| `start_surface_turn` | Remembers what the spider was doing and starts action 1, step 7 (turning onto another surface) at the given sub-step |
| `GiantSpider_FollowSurfaceEdge` | The giant spider follows the surface it clings to round a corner, or goes back to the last place that held it |
| `GiantSpider_SteerOffSurface` | The giant spider looks ahead along its path and turns away from the floor or ceiling limit or a surface in its way, and returns 1 when it turned |
| `GiantSpider_GetYawToPoint` | Returns the heading from the spider to a point: in the world on the floor, otherwise in the frame turned to the surface it clings to |

### [giant_spider_f1.c](giant_spider_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GiantSpider_Init` | Action 0: sets the spider up: its matrix, shapes and flags; the ceiling height (500 in scenario 0, -1900 in room 0x25 of scenario 0x29, also kept in ... |
| `GiantSpider_Move` | Action 1, moving about: updates how interested the spider is in each player, looks for a target in steps 3 to 6, and runs the step it is in |
| `GiantSpider_WalkAboutStep` | Action 1, step 1: walks about, steering clear of walls, until its wait is over (then it picks a new step), it sees a target, or a wall close by makes it turn ... |
| `GiantSpider_Hurt` | Action 3, being hurt: sets bit 0x10 of its enemy set's dead byte (meaning not known) and runs the hurt step it is in |
| `GiantSpider_Flinch` | Action 3, step 0: flinches from a hit (motion 0xD) |
| `GiantSpider_Down` | Action 4, being down: lets go of what it held on to and runs the step it is in |
| `GiantSpider_FallDownStep` | Action 4, step 0: goes down with motion 0xF, then lies there (step 1) or is dead (step 2) |
| `GiantSpider_GetUpStep` | Action 4, step 1: gets up (with its health full again if it had none), then picks its next action |
| `GiantSpider_DieStep` | Action 4, step 2: dies: plays its fall, then stays down for good |
| `GiantSpider_GetUpOtherSideStep` | Action 4, step 4: gets up from the other side (with its health full again if it had none), then picks its next action |
| `GiantSpider_DieOtherSideStep` | Action 4, step 5: dies on the other side: plays its fall, then stays down for good |
| `GiantSpider_MoveByMotion` | Moves the giant spider by the movement its motion gives this frame, tilted to the wall or ceiling it holds on to |
| `GiantSpider_ApplyMovement` | The giant spider turns its matrix to the surface it clings to and moves by this frame's movement, its own and from outside |
| `GiantSpider_SnapToWall` | Keeps the spider on its wall: looks 100 units into the wall and moves it onto the point hit |
| `GiantSpider_IsBlockedByUnclimbableWall` | Scenario 0x29 only: tells whether a spider on the ceiling with no route point meets, within 130 units, a surface it cannot climb |
| `GiantSpider_SetRestingMotion` | Starts the motion of a spider that has just been set up, by its action and step |
| `GiantSpider_SetFallTimer` | Starts a jump or fall: keeps its speed and gravity and sets its timer to the number of frames it takes to come down the given height |

### [giant_spider_f2.c](giant_spider_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GiantSpider_Move` | Action 1, moving about: updates how interested the spider is in each player, looks for a target in steps 3 to 6, and runs the step it is in |
| `GiantSpider_StandStep` | Action 1, step 3: stands still (motion 0) until its wait is over, then picks its next action |
| `GiantSpider_TurnToTargetStep` | Action 1, step 5: turns on the spot toward its target until it nearly faces it or its wait ends |
| `GiantSpider_Hurt` | Action 3, being hurt: sets bit 0x10 of its enemy set's dead byte (meaning not known) and runs the hurt step it is in; without health it cannot be hit ... |
| `GiantSpider_Down` | Action 4, being down: lets go of what it held on to and runs the step it is in; without health it cannot be hit (noHitTimer 0xFF) |
| `GiantSpider_FallDownStep` | Action 4, step 0: goes down with motion 0xF, then lies there (step 1) or is dead (step 2) |
| `GiantSpider_GetUpStep` | Action 4, step 1: gets up with motion 0x11, then picks its next action |
| `GiantSpider_GetUpOtherSideStep` | Action 4, step 4: gets up with motion 0x10, then picks its next action |
| `GiantSpider_StartRandomIdle` | Starts action 1 at a random step (0 to 2; only 0 or 1 after step 2) |
| `GiantSpider_RollTurnSide` | In action 1, step 2, picks at random which way it turns (0 or 1) |
| `GiantSpider_ApplyMovement` | The giant spider turns its matrix to the surface it clings to and moves by this frame's movement, its own and from outside, except for one variant of the ... |
| `GiantSpider_SnapToWall` | Keeps the spider on its wall: looks 100 units into the wall and moves it onto the point hit (only while it is on a wall) |
| `GiantSpider_PlayMotion` | Starts a motion, blending into it over 5 frames in action 1 (except from some motions) |
| `GiantSpider_SetFallTimer` | Starts a jump or fall: keeps its speed and gravity and sets its timer to the number of frames it takes to come down the given height |
| `GiantSpider_ApplyTiltAndMove` | Builds its tilt from the surface it holds on to and moves it for this frame |
| `GiantSpider_SetRestingMotion` | Starts motion 0x14, 0x15 or 0 by its action |

### [giant_spider_actions.c](giant_spider_actions.c)

| Function | What it does |
|---|---|
| `GiantSpider_PlayMotion` | Starts a motion, blending into it over 5 frames in action 1 (except from some motions) |
| `GiantSpider_StartAction` | Starts the given action at the given step and sets that step's timers |
| `GiantSpider_StartDownAfterHit` | Starts what follows a hit that takes the spider down |
| `GiantSpider_PlayWalkOrStandMotion` | Starts its walking motion when the step is 1 or 4 (walking about or chasing), its standing motion for any other step |
| `GiantSpider_StartHitReaction` | Starts what follows a hit |

### [giant_spider_bite.c](giant_spider_bite.c)

| Function | What it does |
|---|---|
| `GiantSpider_StaggerStep` | Plays a stagger motion, then goes down (action 4, step 4 or 5, by its health) when it ends |
| `GiantSpider_BiteStep` | While it has a target, bites: plays the bite motion with a hit zone, then chooses its next action |

### [giant_spider_chase_f1.c](giant_spider_chase_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GiantSpider_StandStep` | Action 1, step 3: stands still until its wait is over, then picks its next action |
| `GiantSpider_ChaseStep` | Action 1, step 4: chases its target with its walking motion, turning at most a fixed angle a frame, until the wait ends or the target is near enough; a blocked ... |
| `GiantSpider_TurnToTargetStep` | Action 1, step 5: turns on the spot toward its target until it nearly faces it or its wait ends |

### [giant_spider_start_f2.c](giant_spider_start_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GiantSpider_StartF2` | Sets up a giant spider: its shapes, the wall it is on, and its first step, or its death when its set was dead |

### [giant_spider_update_f2.c](giant_spider_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GiantSpider_UpdateF2` | Runs it for a frame: its target, a hit, its action, how it moves and changes to another surface, and what it tells extern union { u8 _non_gp[16]; struct { u8 ... |

### [giant_spider_walk_and_die_f2.c](giant_spider_walk_and_die_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GiantSpider_WalkAboutStep` | Action 1, step 1: walks about along the room's route points, steering clear of walls, until its wait is over (then it picks a new step) or it sees a target |
| `GiantSpider_ChaseStep` | Action 1, step 4: chases its target, along the room's route points when there are any, steering clear of walls |
| `GiantSpider_Flinch` | Action 3, step 0: flinches from a hit (motion 0xD) |
| `GiantSpider_DieStep` | Action 4, step 2: dies: plays motion 0x13, then stays in motion 0x15 |
| `GiantSpider_DieOtherSideStep` | Action 4, step 5: dies: plays motion 0x12, then stays in motion 0x14 |
| `GiantSpider_ApplyMotionMovement` | Moves the spider by its motion's movement this frame, turned and scaled as the spider is, and tilted with the wall or ceiling it holds on to |

### [hit_shapes.c](hit_shapes.c)

### [saved_pose.c](saved_pose.c)

| Function | What it does |
|---|---|
| `GiantSpider_CheckSavedPose` | On the floor, save the distance vector and turn for slides in action 1 |

### [spider_take_hit.c](spider_take_hit.c)

| Function | What it does |
|---|---|
| `Spider_TakeHit` | Resolves hit damage on the giant spider, releases an active grab, plays sound 6, updates the enemy-set status, and picks the reaction or knockdown |

### [spider_tilt_to_floor_f1.c](spider_tilt_to_floor_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Spider_TiltToFloor` | Probes floor height at two points along the spider's heading while on the floor and sets its pitch from the slope |

### [spider_tilt_to_floor_port_f2.c](spider_tilt_to_floor_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Spider_TiltToFloor` | Tilts the spider to the slope of the floor under it, while it stands on the floor and is held by it (or attacks) |

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

### [surface.c](surface.c)

| Function | What it does |
|---|---|
| `Spider_TraceNearestWall` | Traces four horizontal axes around the spider for the nearest climbable wall (bits 0 and 20 of kind), writes the wall normal and hit point when requested, and ... |

### [surface_vectors.c](surface_vectors.c)

Made by `tools/signs.py`.
