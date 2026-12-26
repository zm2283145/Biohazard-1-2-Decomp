# Licker

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **licker**

**This folder:** The licker (enemy type 0): how it clings to floors, walls and ceilings, moves between them and attacks.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [goal_vectors.c](goal_vectors.c)

### [licker.c](licker.c)

| Function | What it does |
|---|---|
| `Licker_RunMovingAction` | Action 1 (moving): looks for players and enemies (all round when it is on the ceiling), picks a target in steps 4 to 14, shows the licker on a step's first ... |
| `Licker_BackAwayStep` | Action 1, step 11 |
| `Licker_WalkOntoCeilingStep` | Action 1, step 17 (File 2: step 14) |
| `Licker_RecoilStep` | Action 3, step 1 |
| `Licker_RecoilFallStep` | Action 3, step 2 |
| `Licker_LieStep` | Action 4, step 3 |
| `Licker_LieDownStep` | Action 4, step 4 |
| `Licker_LieOtherSideStep` | Action 4, step 7 |
| `Licker_HideStep` | Action 5, step 5 |
| `Licker_ChooseLieStepByHealth` | Goes on from falling down (action 4, step 0 or 4): to step 2 or 6 when it has no health left, else to step 3 or 7 |
| `Licker_SetStepTimers` | Sets the timers a step starts with, then picks its variant |
| `Licker_SnapToSurface` | Keeps the licker on its surface: looks 50 units out from it and 100 into it and moves the licker onto the point hit, when that is a floor, wall or ceiling that ... |
| `Licker_StartFall` | Starts a fall: stores the fall speed and the gravity for one frame, and sets timer1 to the number of frames the fall of the given height takes |
| `Licker_TickBlendedMotion` | Plays one frame of the licker's motion with two layers: both advance, layer 0 is mixed in by its blend position, and the model's root movement is used up |
| `Licker_StartFirstMotion` | Starts the motion of a licker that has just been set up: lying down in action 4 (0x2C in step 3, else 0x30), else motion 0 |

### [licker_5_f1.c](licker_5_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_actor_61c3e0_primary_four_motion2a` | Starts motion 0x2A and clears the actor's counters, then picks its next action when the animation ends |
| `tick_actor_61c3e0_primary_four_motion2e` | Starts motion 0x2E and clears the actor's counters, then picks its next action when the animation ends |
| `tick_actor_61c3e0_primary_four_motion2b` | Starts motion 0x2B, then moves the actor to action 4, substate 8 or 3 by a saved flag when the animation ends |
| `tick_actor_61c3e0_primary_four_motion2f` | Starts motion 0x2F, then moves the actor to action 4, substate 8 or 7 by a saved flag when the animation ends |
| `tick_actor_61c3e0_primary_one_secondary` | Starts motion 6 and chases the target while its wait runs, steering away from walls, then chooses its next action |
| `tick_actor_61c3e0_primary_one_motion7` | Starts motion 7 and chases the target while its wait runs, steering away from walls, then chooses its next action |

### [licker_6_f1.c](licker_6_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_actor_61c3e0_primary_one_secondary_twenty_one_twenty_step_snapshot_restore_candidate` | Glides an enemy to the pose another player sent over 20 frames, walking with motion 6 (7 when it is more than 200 away), then takes over the action and timers ... |
| `start_room23_mask_action` | In scenario 2, room 0x23, event flag 0x85, 0x86 or 0x87 puts an actor in action 1, substate 0x12 with the flag's number in act[3], unless it is busy (act[1] ... |

### [licker_choose_and_start.c](licker_choose_and_start.c)

| Function | What it does |
|---|---|
| `Licker_ChooseNextAction` | Picks the next action toward its target when a step has finished, unless scenario 2 wants it elsewhere |
| `transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0` | Starts an action at a step: remembers the old action, clears act[2] and act[3], sets the step's timers and tells the others |
| `request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810` | Starts a motion from a frame, blending -6 into motions 0x15 to 0x17 and 10 frames in action 1 (not from a few motions); a motion that is playing already plays ... |
| `Licker_StartPitchBlendedLeap` | Scales the licker's leap distance toward goal and starts motion 0x1A, motion 0x1B, or a pitch-weighted blend of the two across its active motion tracks |
| `Licker_LeaveRestingPoseStep` | Stages 10 to 13 of act[2] that several steps share: motion 0x15 leaves the resting crouch, and motion 0x16 (0x17 on the ceiling) takes it up again, then the ... |
| `Licker_PickIdleStep` | Starts an idle step of action 1: from the plain idle it picks at random one of four idle steps (0 to 3), leaving its resting crouch first, then sets the step's ... |
| `Licker_ClearLookHistory` | Clears the numbers the look-around step keeps between frames |
| `Licker_AfterHitStep` | Goes on after a hit |

### [licker_choose_close_attack.c](licker_choose_close_attack.c)

| Function | What it does |
|---|---|
| `Licker_PitchToSlope` | Pitches rot[0] to match the floor slope ahead while walking on the ground |
| `Licker_ChooseCloseAttack` | Selects the licker's attack or reposition step from its posture (floor, wall, ceiling), bearing, and vertical gap |

### [licker_crouch_wait.c](licker_crouch_wait.c)

| Function | What it does |
|---|---|
| `Licker_CrouchWaitStep` | Action 1, step 13 (File 2: step 10) |

### [licker_dispatch_and_idle_steps.c](licker_dispatch_and_idle_steps.c)

| Function | What it does |
|---|---|
| `Licker_RunAttackAction` | Action 2 (attacking): shows the licker at full colour on its first frame and runs the step in act[1] |
| `Licker_RunDownAction` | Action 4 (down or dead): on its first frame shows it at full colour and sets it to hold on to the floor, then runs the step in act[1] |
| `Licker_RunHurtAction` | Action 3 (hurt): marks its enemy set as hurt, on the first frame shows it at full colour, then runs the step in act[1] |
| `Licker_RunHiddenAction` | Action 5 (hidden): makes it unhittable, switches its floor handling off, on the first frame restores full colour, then runs the step in act[1] |
| `Licker_MeleeAttackStep` | Action 2, step 0 |
| `Licker_FallDownStep` | Action 4, step 0 |
| `Licker_WaitToComeOutStep` | Waits in its idle motion until its set record is released (gEnemySetsReleased), then, on the console that owns the room, tells the others and starts idling |
| `Licker_Flinch` | Action 3, step 0 |
| `Licker_IdleThenChooseStep` | Action 1, step 8 |
| `Licker_SideStepOppositeStep` | Action 1, step 9 |
| `Licker_IdleStep` | Action 1, step 0 |
| `Licker_SideStepTurnStep` | Action 1, step 7 |
| `Licker_TurnToFaceTargetStep` | Action 1, step 4 |

### [licker_fall_from_surface.c](licker_fall_from_surface.c)

| Function | What it does |
|---|---|
| `Licker_FallFromSurfaceStep` | Action 3, step 4 |

### [licker_follow_surface_f2.c](licker_follow_surface_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `start_surface_turn` | Remembers what the licker was doing and starts turning onto another surface, at the given sub-step |
| `face_along` | Turns the licker along the line between two points; when it crawls sideways, a quarter turn off it |

### [licker_goal_and_heading_f1.c](licker_goal_and_heading_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Licker_ReachForGoalStep` | Action 1, step 20 |
| `Licker_ApplyMotionMovement` | Moves the licker by its motion's movement this frame, turned and scaled as the licker is, and tilted with the wall or ceiling it holds on to |
| `Licker_GetFacingAngle` | Returns which way it faces: its yaw, or on the ceiling a fixed direction turned by its yaw and its tilt |
| `Licker_SteerOffSurface` | Turns the licker aside when its path ahead (twice 101 times its scale) would take it, on the floor, out of the height range at 0xD28 to 0xD2C, or into a wall ... |

### [licker_hidden_and_react_f2.c](licker_hidden_and_react_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Licker_HiddenSignalStep` | Action 5, step 4 |
| `Licker_PickIdleStep` | Starts an idle step of action 1: from the plain idle it picks at random one of four idle steps (0 to 3), then sets the step's timers and tells the others |
| `Licker_ReactToTarget` | The licker picks its next action toward its target, idling when the target interests it too little and turning to face it first when it is well to the side |

### [licker_jump_down.c](licker_jump_down.c)

| Function | What it does |
|---|---|
| `Licker_JumpDownStep` | Action 1, step 14 (File 2: step 11) |

### [licker_look_around.c](licker_look_around.c)

| Function | What it does |
|---|---|
| `Licker_LookAroundStep` | Action 1, step 2 |

### [licker_motion_and_heading_f2.c](licker_motion_and_heading_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40` | Starts a motion from a frame, blending -6 into motions 0x15 to 0x17 and 10 frames in action 1 (not from a few motions); a motion that is playing already plays ... |
| `Licker_GetHeadingToPoint` | Returns the heading from the actor to a point, by what it stands on (byte 0xBBB): the ordinary heading for 0, or for 1 and 2 the heading in a frame turned by ... |

### [licker_move_and_heading_f2.c](licker_move_and_heading_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `FlagTest` | Is event flag n set? (The word is read into a local first: that is the original's operand order.) |
| `Licker_RunMovingAction` | Action 1 (moving): looks for players and enemies (all round when it is on the ceiling), picks a target in steps 4 to 11, shows the licker on a step's first ... |
| `Licker_ChaseWalkStep` | Action 1, step 5 |
| `Licker_ChaseRunStep` | Action 1, step 6 |
| `Licker_RecoilStep` | Action 3, step 1 |
| `Licker_ApplyMotionMovement` | Moves the licker by its motion's movement this frame, turned and scaled as the licker is, and tilted with the wall or ceiling it holds on to |
| `Licker_SnapToSurface` | Keeps the licker on its surface: looks 50 units out from it and 100 into it and moves the licker onto the point hit, when that is a floor, wall or ceiling that ... |
| `Licker_HideInFlaggedRooms` | Hides the licker in scenarios 0x15 to 0x17 while the event flag with the number of the room we see is set |
| `Licker_GetFacingAngle` | Returns which way it faces: its yaw, or on the ceiling a fixed direction turned by its yaw and its tilt |

### [licker_pounce.c](licker_pounce.c)

| Function | What it does |
|---|---|
| `Licker_PounceStep` | Action 2, step 2 |

### [licker_reach_for_target.c](licker_reach_for_target.c)

| Function | What it does |
|---|---|
| `Licker_ReachForTargetStep` | Action 2, step 1 |

### [licker_revive_and_surfaces_f2.c](licker_revive_and_surfaces_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Licker_ReviveStep` | Action 4, step 1 |
| `Licker_ReviveOtherSideStep` | Action 4, step 5 |
| `transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950` | Starts an action at a step: remembers the old action, clears act[2] and act[3], sets the step's timers and tells the others |
| `Licker_ApplyTiltAndMove` | Builds its tilt from the surface it holds on to and moves it for this frame |

### [licker_start_and_recoil_f2.c](licker_start_and_recoil_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Licker_WalkOntoCeilingStep` | Action 1, step 14 |
| `Licker_RecoilFallStep` | Action 3, step 2 |
| `Licker_LieDownStep` | Action 4, step 4 |
| `Licker_StartFirstMotion` | Starts the motion of a licker that has just been set up: lying down in action 4 (0x2C in step 3, else 0x30), else motion 0 |
| `Licker_RestoreStepMotion` | Goes back to the motion of the given step after the licker has changed to another surface (File 2's step numbers: File 1's 11 and 17 are 14 here, and 12 is ... |

### [licker_start_and_update_f2.c](licker_start_and_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Licker_InitF2` | Sets it up: the surface it hangs on, its health, and its first action by its set |
| `Licker_UpdateF2` | Runs it for a frame: its target, a hit, its action, how it moves and changes to another surface, and what it tells the others |

### [licker_steps_f2.c](licker_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Licker_SideStepTurnStep` | Action 1, step 7 |
| `Licker_SideStepTurnRepeatStep` | Action 1, step 9 |
| `Licker_GlideToSavedPointStep` | Action 1, step 15 |
| `Licker_RunAttackAction` | Action 2 (attacking): on the first frame shows the licker at full colour, then runs the step in act[1] |
| `Licker_MeleeAttackStep` | Action 2, step 0 |
| `Licker_RunHurtAction` | Action 3 (hurt): marks the licker unhittable when it has no health, marks its enemy set as hurt, on the first frame shows it at full colour, then runs the step ... |
| `Licker_Flinch` | Action 3, step 0 |
| `Licker_RunDownAction` | Action 4 (down or dead): marks it unhittable when it has no health, on the first frame shows it at full colour and sets it to hold on to the floor, then runs ... |
| `Licker_FallDownStep` | Action 4, step 0 |
| `Licker_LieStep` | Action 4, step 3 |
| `Licker_LieOtherSideStep` | Action 4, step 7 |
| `Licker_FadeOutStep` | Action 4, step 8 |
| `Licker_RunHiddenAction` | Action 5 (hidden): makes it unhittable, switches its floor handling off, on the first frame restores full colour, then runs the step in act[1] |
| `Licker_HiddenStepEmpty` | Action 5, step 0 (File 2): does nothing |
| `Licker_HiddenStepEmptyOne` | Action 5, step 1 (File 2): does nothing |
| `Licker_HiddenStepEmptyTwo` | Action 5, step 2 (File 2): does nothing |
| `Licker_HiddenStepEmptyThree` | Action 5, step 3 (File 2): does nothing |
| `Licker_HideStep` | Action 5, step 5 |
| `Licker_BuildMatrixAndMove` | Builds the licker's matrix from its rotation (and the tilt of the wall or ceiling it holds), moves it by its own movement and the outside push stored for this ... |
| `func_0062ECA0` | The same function again: the original program keeps two copies of it |

### [licker_steps_2.c](licker_steps_2.c)

| Function | What it does |
|---|---|
| `Licker_ChangeSurfaceStep` | Action 1, step 15 (File 2: step 12) |
| `Licker_WalkToGoalStep` | Action 1, step 18 |
| `Licker_RestWhileFlagStep` | Action 1, step 19 |
| `Licker_HoldTargetStep` | Action 2, step 3 |
| `Licker_KnockedOffSurfaceStep` | Action 3, step 3 |
| `Licker_ReturnFromHidingStep` | Action 5, step 1 |
| `Licker_DropInStep` | Action 5, step 2 |
| `Licker_PickResponseAction` | The licker picks how to answer its target (keep its distance, go for it, or attack when close), seeing 300 units all round from the ceiling and 600 units ... |
| `Licker_ReactToTarget` | The licker picks its next action toward its target unless scenario 2 sends it elsewhere first, idling when the target interests it too little and turning to ... |
| `Licker_BuildMatrixAndMove` | Builds the licker's matrix from its rotation (and the tilt of the wall or ceiling it holds), moves it by its own movement and the outside push stored for this ... |
| `Licker_StepOntoWallAhead` | Probes ahead along the licker's velocity vector; when a climbable wall blocks the segment, aligns its heading and position to the wall normal and enters ... |
| `Licker_RestoreStepMotion` | Goes back to the motion of the given step after the licker has changed to another surface |
| `Licker_GetHeadingToPoint` | Returns the heading from the licker to a point, as seen on the surface it holds on to |
| `Licker_TakeHit` | Takes a hit, as Dog_TakeHit: frees a player it holds, applies the damage and marks its set dead, then picks the reaction |
| `Licker_FollowSurfaceEdge` | Probes the floor and ceiling height bounds and three segment steps ahead of a clinging licker, wrapping onto the adjoining surface at step 15 or snapping back ... |

### [licker_take_hit_f2.c](licker_take_hit_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Licker_TakeHitF2` | Takes a hit: the damage, and which step it goes to by its surface and how strong the hit was |

### [licker_turn_and_hidden_steps.c](licker_turn_and_hidden_steps.c)

| Function | What it does |
|---|---|
| `Licker_WalkInStep` | Action 5, step 3 |
| `Licker_SideStepTurnRepeatStep` | Action 1, step 12 |
| `Licker_TurnAwayStep` | Action 1, step 10 |
| `tick_spin_in_place` | Action 1, step 3 |
| `Licker_FadeOutStep` | Action 4, step 8 |
| `Licker_HiddenSignalStep` | Action 5, step 4 |

### [licker_turn_onto_surface_f2.c](licker_turn_onto_surface_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `face_along` | Turns it to look from one place to another |
| `Licker_TurnOntoSurface` | Goes over to the wall, floor or ceiling that is right before it |

### [licker_walk_route.c](licker_walk_route.c)

| Function | What it does |
|---|---|
| `Licker_WalkRouteStep` | Action 1, step 1 |

### [probe_surfaces.c](probe_surfaces.c)

| Function | What it does |
|---|---|
| `Licker_ProbeSurfaces` | Looks for a wall to hold on to: casts four lines out from the licker, one on each side along x and z, keeps the nearest wall hit, writes its normal and point ... |

### [reactions.c](reactions.c)

| Function | What it does |
|---|---|
| `Licker_TurnToSurface` | Turns toward the nearest cardinal wall or the saved reference vector before advancing to wall climb |
| `Licker_RecoilAndFall` | Pushes the licker horizontally away from its attacker in motion 0x28 and drops it to the floor |
| `Licker_StepHeadTrack` | Interpolates clamped head-track angles toward target and updates bone 15 and 21 transforms |
| `Licker_StepRandomHeadTrack` | Steps the licker's random two-axis head-look cycle (cmd 1 starts a look, cmd 2 returns to neutral, cmd 0 holds) |

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

### [surface_vectors_f1.c](surface_vectors_f1.c)

**File 1 only.**

### [surface_vectors_f2.c](surface_vectors_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
