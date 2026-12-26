# Giant bee

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **giant bee**

**This folder:** The giant bee (enemy type 6): it flies, lands on walls and ceilings, swoops past its target and dives to sting.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [flight.c](flight.c)

| Function | What it does |
|---|---|
| `GiantBee_SwoopAndBob` | Action 1, step 11 |
| `GiantBee_GlideStopAndGo` | Action 1, step 15 |
| `GiantBee_StingDive` | Action 2, step 1 |

### [giant_bee.c](giant_bee.c)

| Function | What it does |
|---|---|
| `GiantBee_IdleStep` | Action 1, step 0: idles for a number of cycles |
| `GiantBee_WalkAboutStep` | Action 1, step 1: walks about, steering clear of floors, ceilings and walls, until its wait ends (then it picks another idle action) or a target comes into ... |
| `GiantBee_TakeOffStep` | Action 1, step 2: takes off: plays the take-off motion and, from its frame 48, starts flying (action 1, step 4) |
| `GiantBee_TakeOffFromWallStep` | Action 1, step 3: takes off from a wall, plays its turn motion, then turns half way round and starts flying (action 1, step 4) when the motion ends |
| `adjust_pursuit_height` | Raises or lowers the bee toward its target: below the ceiling when it flies (unkBA7), else clear of the floor and of the target |
| `GiantBee_ChaseTarget` | Action 1, step 4: flies after its target, turning toward it and bobbing up and down, until it loses the target or its time runs out |
| `descend_to_floor` | Lowers the bee 5 units, not below the floor of the room |
| `GiantBee_Descend` | Action 1, step 6: moves forward while sinking, plays its landing motion near the floor, or turns onto a wall it meets on the way |
| `GiantBee_EmergeOntoWallStep` | Plays motion 5, then puts the bee on a wall (clinging to it) and starts action 1, step 0 |
| `GiantBee_TurnInPlaceStep` | Action 1, step 8: walks on the spot while turning to one side (which side is set by its timer) until its wait ends, then picks another idle action |
| `GiantBee_WaitUnhittableStep` | Holds its pose where it hangs, unhittable, until its wait ends and a target is in reach; then waits ten frames for each unit of its set's wait setting and ... |
| `GiantBee_StandStep` | Plays its standing motion and counts down its wait; once the wait is over and a target is in reach, picks how to go for it |
| `GiantBee_FlyToPointHeightStep` | Action 1, step 13: flies up or down, 8 units a frame, to 150 units above the height of the point the bees of type 1 hover near, then plays one more motion and ... |
| `GiantBee_HoverNearPointStep` | Action 1, step 14: hovers near the point this type of bee stays by: turns toward it, keeps 200 to 250 units above its height, and when the wait runs out ... |
| `GiantBee_Attack` | Action 2, attacking: runs the attack step the bee is in |
| `GiantBee_Hurt` | Action 3, being hurt: sets bit 0x10 of its enemy set's dead byte (meaning not known) and runs the hurt step it is in |
| `GiantBee_FallAndLandStep` | Plays its fall motion and then its landing motion, then goes to action 3, step 6 |
| `GiantBee_FallAndLandStepCopy` | An exact second copy of the fall-and-land step, reached from another entry of the original's step tables |
| `GiantBee_FlinchInAirStep` | Flinches in the air without sinking below the floor of the room, then flies on (action 1, step 4) |
| `GiantBee_StaggerStep` | Staggers with one motion, then flies on (action 1, step 4) |
| `GiantBee_Down` | Action 4, being down: makes the bee unhittable and runs the step it is in |
| `GiantBee_FadeAwayStep` | Fades the bee out: holds one motion for 20 frames, then darkens it by 8 a frame until it is gone and hides it |
| `GiantBee_Respawn` | Fades the bee out, waits hidden until the room's respawn record can place it again, then brings it back at full health at the place and in the step that record ... |
| `GiantBee_WaitToAppearStep` | Action 5, step 2: hides the bee until its enemy set's `released` flag is set, then moves it to action 1, step 9 with the set's seconds to wait |
| `GiantBee_Respawned` | Action 10 (set by the respawn step): runs the step the bee is in |
| `GiantBee_ReturnFromAboveStep` | Shows the bee in white, 400 units above the height of the point the bees of type 1 hover near, and puts it in action 1, step 13 |
| `GiantBee_ChooseIdle` | Remembers the action it was in and chooses its next idle action, the way its type does |
| `GiantBee_PickNextMove` | Chooses its next idle step (from walls and ceilings always step 0; otherwise at random step 0, 1 or 8), starts action 1 there and sets its timers |
| `GiantBee_StartHover` | Starts action 1, step 14 (hovering near its point) and sets its timers |
| `GiantBee_PlayMotionNoBlend` | Starts a motion without blending when it is not playing yet, then runs the animation for the frame |
| `GiantBee_SteerOffSurface` | Turns the bee aside when its path would leave the range between floor and ceiling or meet a wall |
| `save_surface_turn` | Remembers what the bee was doing and starts action 1, step 7 (turning onto another surface) |
| `start_surface_turn` | As save_surface_turn, at the given sub-step |
| `GiantBee_FollowSurfaceEdge` | Follows the surface the bee clings to round a corner, or goes back to the last place that held it |
| `turn_onto_wall` | Puts the bee on the wall it touched: turns it to face along it (turned half way round when it hangs on a ceiling and the wall runs across its normal), stands ... |
| `GiantBee_TurnOntoWall` | Looks a short way ahead along its path and turns the bee onto a wall it meets there |
| `GiantBee_FindWall` | Looks for a wall around the bee with four sideways probes and returns the turn toward the nearest one, with the wall's normal and the point where the probe hit ... |
| `surface_rotation` | Turns the matrix m by the bee's yaw and then by its alignment to the surface it holds on to |
| `apply_root_motion` | Moves the bee by the root motion of its animation, turned by m and scaled as the bee is |
| `GiantBee_MoveByMotion` | Moves the bee by the movement its motion gives this frame, tilted to the wall or ceiling it clings to |
| `GiantBee_GetYawToPoint` | Returns the heading from the bee to a point: in the world when the bee is on the floor, otherwise in the frame turned to the surface it clings to |

### [giant_bee_f1.c](giant_bee_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GiantBee_Move` | Action 1, moving about: updates how interested the bee is in each player, then runs the step it is in |
| `GiantBee_DescendAndWatchStep` | Action 1, step 12: lets itself down, 10 a frame, until its wait is over and it sees a target |
| `GiantBee_SinkToFloor` | The giant bee sinks to the floor and lands, or waits briefly when there is no floor below it |
| `GiantBee_FallFromWallStep` | Action 3, step 7: is hit on a wall: lets go of it (motion 0x11), drops to the floor and lands (motion 0x13), then goes to action 4: step 1 alive, else step 0, ... |
| `GiantBee_FallFromCeilingStep` | Action 3, step 8: is hit on the ceiling: lets go (motion 4), turns over, drops to the floor and lands (motion 0x13), then goes to action 4 as after step 7 |
| `GiantBee_DieOnFloorStep` | Action 3, step 9: dies on the floor: plays motions 0x12, 0x13 and 0x16, then goes to action 4, step 0, or step 2 when unk43[1] of its enemy set is 1 (meaning ... |
| `GiantBee_GetUpStep` | Action 4, step 1: gets up with one motion, then picks an idle action |
| `GiantBee_Hidden` | Action 5, hidden until its set releases it: runs the step it is in, then sets bit 0x100 of its enemy flags (meaning not known) |
| `GiantBee_StayHidden` | Action 5, steps 0 and 1 |
| `GiantBee_AppearOnWallNowStep` | Action 5, step 3: stays hidden until its set releases it, then appears on the nearest wall and goes to action 1, step 10; with no wall near, to action 1, step 0 |
| `GiantBee_AppearOnWallStep` | Action 5, step 4: stays hidden until its set releases it and the set's wait is over, then appears on the nearest wall and goes to action 1, step 12; with no ... |
| `GiantBee_StartApproach` | Starts the way to its target: action 1, step 3 from a wall, otherwise step 2; idles instead when the target holds too little of its interest |
| `GiantBee_PickAttackOrMove` | Chooses what to do once its target is in reach: keep moving, or attack in one of two ways; keeps moving when the target holds too little of its interest |
| `GiantBee_StartHitReaction` | Starts action 3 at the step for a hit it survives, by what the bee clings to and, on the floor or in the air, by how hard the hit was |

### [giant_bee_f2.c](giant_bee_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GiantBee_DescendAndWatchStep` | Action 1, step 12: lets itself down, 10 a frame, until its wait is over and it sees a target |
| `GiantBee_SinkToFloor` | The giant bee sinks to the floor and lands, or waits briefly when there is no floor below it; File 2 also notes the floor it lands on, for the landing sound |
| `GiantBee_NoteWaterBelow` | Remembers the height of the water below a falling bee, and whether there is any, for the landing sound |
| `GiantBee_PlaySplashSound` | Plays a sound once when the falling bee reaches the water level found by GiantBee_NoteWaterBelow |
| `GiantBee_DieOnFloorStep` | Action 3, step 9: dies on the floor: plays motions 0x12, 0x13 and 0x16, then goes to action 4, step 0, or step 2 when unk43[1] of its enemy set is 1 (meaning ... |
| `GiantBee_GetUpStep` | Action 4, step 1: gets up with motion 0x15, then picks an idle action |
| `GiantBee_Hidden` | Action 5, hidden until its set releases it: runs the step it is in, then sets bit 0x100 of its enemy flags (meaning not known) |
| `GiantBee_StayHidden` | Action 5, steps 0 and 1 |
| `GiantBee_AppearOnWallStep` | Action 5, step 4: hidden until its set may start and the set's wait is over |
| `GiantBee_StartApproach` | Starts the way to its target: action 1, step 3 from a wall, otherwise step 2; idles instead when the target holds too little of its interest |
| `GiantBee_PickAttackOrMove` | Chooses what to do once its target is in reach: keep moving, or attack in one of two ways; File 2 judges the target by its flags alone |
| `GiantBee_ApplyTiltAndMove` | Builds its tilt from the surface it holds on to and moves it for this frame |

### [giant_bee_actions.c](giant_bee_actions.c)

| Function | What it does |
|---|---|
| `GiantBee_PlayMotion` | Starts a motion, blending into it over 10 frames (no blend in action 0, and none in action 1 after some motions or into one motion); a motion that is already ... |
| `GiantBee_ReadStepOnly` | Does nothing: all that is left of it is a read of the bee's step |
| `GiantBee_SetStepTimers` | Sets the wait (timer1) and the heading to keep that each step of action 1 starts with |
| `GiantBee_StartAction` | Starts the given action at the given step and sets that step's timers |
| `GiantBee_TurnTowardTarget` | Turns the bee toward the point its type stays near (type 1) or toward its target |
| `GiantBee_TurnBy` | Turns the bee by the given angle, at most 18 degrees at a time; an angle of 5 degrees or less is left alone |
| `GiantBee_ChooseHitStep` | Starts action 3 at the step that fits what the bee clings to: step 9 on the floor, 7 on a wall, 10 in the air, and (an original bug) 10 on the ceiling instead ... |
| `GiantBee_ChooseAttack` | Picks its next action toward its target, the way its type does |
| `GiantBee_FlyOn` | Flies on: hovers near its point when its type is 1, otherwise chases (action 1, step 4) |
| `GiantBee_PickAttackNearPoint` | Chooses the next action of the bee type that stays near one point: attacks a target in reach in one of two ways (not a player in a state it leaves alone), ... |

### [giant_bee_dart_and_swoop_f1.c](giant_bee_dart_and_swoop_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GiantBee_ApplyTiltAndMove` | Builds the bee's tilt from the surface it clings to and moves it for this frame; while it changes surface (action 1, step 7) its matrix takes its new place ... |
| `GiantBee_MoveInSwoop` | Moves the bee along its heading in a swoop: the offset swings up and down every 12 frames and speeds up to 40 units a frame, but never goes through the floor |
| `GiantBee_DartAttackStep` | Action 2 |

### [giant_bee_dart_and_swoop_f2.c](giant_bee_dart_and_swoop_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GiantBee_DartAttackStep` | Action 2 |
| `GiantBee_MoveInSwoop` | Moves the bee along its heading in a swoop: the offset swings up and down every 12 frames and speeds up to 40 units a frame, but never goes through the floor |

### [giant_bee_move_f2.c](giant_bee_move_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GiantBee_Move` | Action 1, moving about: updates how interested the bee is in each player, then runs the step it is in |
| `GiantBee_ChangeSurfaceStep` | Action 1, step 7: changes to another surface: starts the turn motion, waits for it to end, then goes back to the step it was in with the motion it had, now ... |
| `GiantBee_CommitMovement` | Builds the bee's matrix from its heading and the surface it clings to, moves it by its own and by the outside movement stored for this frame, and clears both |
| `GiantBee_FindWallAhead` | Looks for a wall within the given distance ahead at the given angle to its heading; returns 1 with the wall's normal and the point hit when there is one |

Drafts that do not match the game yet: `GiantBee_SetStepTimers`.

### [giant_bee_port2_f2.c](giant_bee_port2_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GiantBee_DescendAndWatchStep` |  |
| `GiantBee_SinkToFloor` |  |
| `GiantBee_NoteWaterBelow` |  |
| `GiantBee_PlaySplashSound` |  |
| `GiantBee_DieOnFloorStep` |  |
| `GiantBee_GetUpStep` |  |
| `GiantBee_Hidden` |  |
| `GiantBee_StayHidden` |  |
| `GiantBee_AppearOnWallStep` |  |
| `GiantBee_StartApproach` |  |
| `GiantBee_PickAttackOrMove` |  |
| `GiantBee_ReadStepOnly` | Does nothing in the game |
| `GiantBee_ApplyTiltAndMove` |  |
| `GiantBee_SetStepTimers` | Sets the two timers of the bee's step: how long it lasts, by its step and the frame rate, and for a flight the way it goes, which it keeps when it comes from a ... |

### [giant_bee_steering_f1.c](giant_bee_steering_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `F32Val` | Returns v; only there for the order in which the caller loads it |
| `GiantBee_CommitMovement` | Builds the bee's matrix from its heading and the surface it clings to, moves it by its own and by the outside movement stored for this frame, and clears both |
| `GiantBee_FindWallAhead` | Looks for a wall within the given distance ahead at the given angle to its heading; returns 1 with the wall's normal and the point hit when there is one |
| `GiantBee_SteerTowardPoint` | Flies on level in its flight heading and turns that heading toward the given point, unless the point is near or almost straight ahead |
| `GiantBee_Bob` | Bobs up and down: mode 0 starts it from the given row of its bob tables, any other mode moves it one frame on; it never sinks through the floor and reverses ... |

### [giant_bee_steering_f2.c](giant_bee_steering_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `F32Val` | Returns v; only there for the order in which the caller loads it |
| `GiantBee_SteerTowardPoint` | Flies on level in its flight heading and turns that heading toward the given point, unless the point is near or almost straight ahead |
| `GiantBee_Bob` | Bobs up and down: mode 0 starts it from the given row of its bob tables, any other mode moves it one frame on; it never sinks through the floor and reverses ... |

### [giant_bee_update_port_f2.c](giant_bee_update_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GiantBee_Update` | Runs one frame of the giant bee |

### [giant_bee_wall_falls_f2.c](giant_bee_wall_falls_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GiantBee_FallFromWallStep` | Action 3, step 7: is hit on a wall: lets go of it (motion 0x11), drops to the floor and lands (motion 0x13), then goes to action 4: step 1 alive, else step 0, ... |
| `GiantBee_FallFromCeilingStep` | Action 3, step 8: is hit on the ceiling: lets go (motion 4), turns over, drops to the floor and lands (motion 0x13), then goes to action 4 as after step 7 |
| `GiantBee_AppearOnWallNowStep` | Action 5, step 3: stays hidden until its set releases it, then appears on the nearest wall and goes to action 1, step 10; with no wall near, to action 1, step 0 |
| `GiantBee_StartHitReaction` | Starts action 3 at the step for a hit it survives, by what the bee clings to and, on the floor or in the air, by how hard the hit was |

### [hit_shapes.c](hit_shapes.c)

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

### [surface_vectors.c](surface_vectors.c)

### [turn_surface.c](turn_surface.c)

| Function | What it does |
|---|---|
| `GiantBee_ChangeSurfaceStep` |  |

### [update.c](update.c)

| Function | What it does |
|---|---|
| `GiantBee_Update` | Runs one frame of the giant bee: updates target tracking, answers pending hits, dispatches the current action, clamps wall and ceiling height limits, commits ... |
| `GiantBee_Init` | Places the giant bee in the room: sets its collision sphere, floor and ceiling bounds, posture alignment on walls or ceilings, or dead/hidden state from its ... |

### [wander_in_air.c](wander_in_air.c)

| Function | What it does |
|---|---|
| `GiantBee_WanderInAir` | Action 1, step 9 |
| `GiantBee_DieInAir` | Action 3, step 10 |
| `GiantBee_TakeHit` | Answers a hit, starts the hurt or death reaction, and marks its enemy set dead when killed |

### [wander_in_air_port_f2.c](wander_in_air_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GiantBee_WanderInAir` |  |
| `GiantBee_DieInAir` | Action 3, step 10: a bee killed in the air falls (motion 0x10), lands on the floor (motion 0x13), plays its death motion (0x16) and goes to action 4: step 2 ... |
| `GiantBee_TakeHit` |  |

Made by `tools/signs.py`.
