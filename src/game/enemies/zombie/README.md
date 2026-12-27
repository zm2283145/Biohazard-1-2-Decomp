# Zombie

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **zombie**

**This folder:** The zombie (enemy type 1): how it walks about, goes for a player, grabs and bites, falls when hit and gets up again.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [actions.c](actions.c)

| Function | What it does |
|---|---|
| `Zombie_ApproachDetourGoal` | Steps along its detour goal until facing a close target, timing out, arriving within 50 units, losing target lock, or switching to a slope step (7 or 8) |
| `Zombie_HoldSetOffset` | Holds the zombie at its enemy set's rotated D_006E5548 offset with periodic groans, and enters action 2, step 8 when grabAnswer 1 claims a candidate target |
| `Zombie_StandUp` | Plays recovery motion 0x25 (unkBA3 == 2) or 0x26, adjusts slope posture past frame 100, and routes to the matching step of action 4 by health and enemy-set ... |
| `Zombie_SwitchIdleByIncline` | Counts down t->timer1 before entering action 1, step 1, switching between flat (8), uphill (0xC), and downhill (0xE) idle motions as t->unkD45 changes |
| `Zombie_RunScriptOp` | Executes one decoded op (0..7) from the zombie's scripted command stream |
| `Zombie_HoldDoorAndStepToSpot` | Holds motion 0x58 until the door opens or triggers, stepping toward spotPos |
| `Zombie_WaitSlopeAndCrossDoor` | Plays slope-matched wait motions until timer1 expires and crosses the linked door |
| `Zombie_ChooseBaseAction` | Selects category-0 idle, wall-probe, or pursuit step from target distance and probes |
| `Zombie_TickScriptWait` | Evaluates the active scripted command's completion condition (countdown, event flag, goal proximity, or door latch) and advances the zombie's script cursor ... |
| `Zombie_WaitInitialIncline` | Waits out the enemy set's initial D_006E5650 start delay while matching flat (8), uphill (0xC), or downhill (0xE) idle posture, then enters the zombie's ... |

### [chase_and_grab_data.c](chase_and_grab_data.c)

### [script_patterns_f1.c](script_patterns_f1.c)

**File 1 only.**

### [script_zones_f1.c](script_zones_f1.c)

**File 1 only.**

### [step_offsets.c](step_offsets.c)

### [step_offsets_f1.c](step_offsets_f1.c)

**File 1 only.**

### [step_offsets_f2.c](step_offsets_f2.c)

**File 2 only.**

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

### [substeps_f1.c](substeps_f1.c)

**File 1 only.**

### [substeps_f2.c](substeps_f2.c)

**File 2 only.**

### [type_45_attack_and_doors_f2.c](type_45_attack_and_doors_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Angle_FromRadians` | An angle in radians as one of 65,536 parts of a turn |
| `Enemy45_TryAttack` | Picks an attack by how far its target is, how it stands and how hurt it is, and starts it when it notices the target |
| `Enemy45_StepAtDoor` | Is at a door: looks what the door ahead asks for and in which state its switch is, and goes to the step that fits; without one it moves on to its spot |
| `Enemy45_StepWalkToDoor` | Walks to the next door of its route, by a nav point when something is in the way, and opens it when it is there |
| `Zombie_EaseHeadLook` | Eases the head round to the angles in `ang`, a quarter of the way at a time and never past 67 degrees, and turns its bone |

### [type_45_come_through_door_f2.c](type_45_come_through_door_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy45_ComeThroughDoor` | Comes into the room through its door, or at the place the room has for it |

### [type_45_door_data_f2.c](type_45_door_data_f2.c)

**File 2 only.**

### [type_45_go_through_door_f2.c](type_45_go_through_door_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy45_GoThroughDoor` | Turns to the door, opens it and leaves the room by it |

### [type_45_hit_shapes_f2.c](type_45_hit_shapes_f2.c)

**File 2 only.**

### [type_45_motion_events_f2.c](type_45_motion_events_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy45_PlayMotionEvents` | Plays the steps and sounds of motions 0x64 to 0x73 on their frames; what it calls out in motion 0x69 goes by what it is doing |

### [type_45_steps_f2.c](type_45_steps_f2.c)

**File 2 only.**

### [type_45_update_and_choice_f2.c](type_45_update_and_choice_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy45_Update` | Updates an enemy of type 45 for one frame: hits, the step of its action, movement, knockbacks and the message of the frame; when its set belongs in another ... |
| `Enemy45_StepAttackFromAhead` | Goes to the point 50 units ahead of its target and turns round to it while its attack plays |
| `Enemy45_StepLieAtSpot` | Walks to its spot, turns as it wants and lies down there; then its set's flag says whether it is gone |

### [type_45_walk_to_door_f2.c](type_45_walk_to_door_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy45_StepWalkUpToDoor` | Turns to the door, walks up to it, and goes on to the step that opens it, or gives up |

### [type_45_walk_to_spot_f2.c](type_45_walk_to_spot_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy45_StepWalkToSpot` | Walks to the door or the spot of its room, round what is in the way, and starts the step that belongs to it |

### [zombie.c](zombie.c)

| Function | What it does |
|---|---|
| `sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate` | Puts pos on point c of the link out of room `to`'s route record for neighbour b (coming from a, or any when a is -1), moved up to 70 units in a random ... |
| `Enemy_PickRoutePoint` | Picks a point on its route between two route nodes, with no next node asked for |
| `Route_FindNearestLinkPoint` | Of the points on the link out of room `to`'s record for neighbour `a` (coming from b, or any when to == b), the index of the one nearest pos; -1 when there is ... |
| `Zombie_Update` | The zombie's frame: it keeps its old position and angles, looks at its target, answers a hit, runs the function of its current action, moves, applies pushes ... |
| `Zombie_SendEventOnce` | Tells the other players about the zombie once, with a message number that depends on its kind and the room |
| `Zombie_Init` | Sets the zombie up when it appears: its gravity, shadow and collision sphere by its variant, then its first action |
| `Zombie_RunMoveStep` | Action 1 (calm), kinds 6 and others in File 2: runs the function of its current step |
| `Zombie_MoveStepOffFloor` | Action 1 (calm), kind 7 (kinds 3 and 4 in File 2): runs the function of its current step and marks the zombie as not standing on a floor |
| `Zombie_IdleLoop` | Action 1, step 0, sub-step 1 (File 2: also steps 0x15 and 0x16): plays its idle motion and goes back to idling when its wait, counted in loops of the motion, ... |
| `Zombie_WaitThenReact` | Action 1, step 0, sub-step 2 (File 2: also steps 0x15 and 0x16): waits a little; then it goes for its target when it still has one, else back to sub-step 1 |
| `Zombie_WalkRoute` | Action 1, step 1 (walking its route): runs the function of its current sub-step |
| `Zombie_WalkRouteStart` | Action 1, step 1, sub-step 0: starts walking to the next point of its route and, when its wait is longer than 600 frames, works out when this motion ends |
| `Zombie_WalkRouteLoop` | Action 1, step 1, sub-step 3: walks along its route, turning to the next point, until this motion ends; then the next walking motion starts and it goes back to ... |
| `Zombie_Rush` | Action 1, step 5 (a short fast dash): runs the function of its current sub-step |
| `Zombie_RushStart` | Action 1, step 5, sub-step 0: starts the walk motion at triple speed, three times over |
| `Zombie_Pause` | Action 1, step 6 (a short pause): runs the function of its current sub-step |
| `Zombie_ReachForTarget` | Action 1, step 9 (reaching for its target): runs the function of its current sub-step |
| `Zombie_ReachForTargetStart` | Action 1, step 9, sub-step 0: starts the reaching motion and sets its posture to 1 |
| `Zombie_HoldPose` | Action 1, step 0xB (holding a pose for a while): runs the function of its current sub-step |
| `Zombie_HoldPoseRecheck` | Action 1, step 0xB, sub-step 2: waits a little; then it goes for its target when it has one, else back to sub- step 1 |
| `Zombie_LieStill` | Action 1, step 0xC (lying still): makes the zombie unhittable while it lies in its motion, and runs the function of its current sub-step |
| `Zombie_LieStillThenGetUp` | Action 1, step 0xC, sub-step 1: lies there until its wait runs out, then gets up (action 4, step 4); when it has a target it goes on to the next sub-step with ... |
| `Zombie_LieStillRecheck` | Action 1, step 0xC, sub-step 2: after a short wait it gets up (action 4, step 4) when it still has a target, else goes back to sub-step 1 |
| `Zombie_ChaseAround` | Action 1, step 0xD (chasing its target, around a wall if needed): runs the function of its current sub-step |
| `Zombie_ChaseRushStart` | Action 1, step 0xD, sub-step 3: starts the walk motion at triple speed, three times over |
| `Zombie_GoToPoint` | Action 1, step 0xE (going to a point): runs the function of its current sub-step |
| `Zombie_GoAroundObstacle` | Action 1, step 0x11 (going to its destination around an obstacle): runs the function of its current sub-step |
| `Zombie_ApproachObstacle` | Action 1, step 0x12 (walking up to something solid ahead): runs the function of its current sub-step |
| `Zombie_ApproachObstacleTurn` | Action 1, step 0x12, sub-step 1: turns to the heading it has stored, then starts its approach motion |
| `Zombie_ApproachObstacleNext` | Action 1, step 0x12, sub-step 2: when its approach motion ends, clears one of its part flags and starts the next motion |
| `Zombie_ReturnHome` | Action 1, step 0x14 (going back to where it started): runs the function of its current sub-step |
| `Zombie_FollowRoute` | Action 1, step 0x17 (following its route without stopping): runs the function of its current sub-step |
| `Zombie_FollowRouteStart` | Action 1, step 0x17, sub-step 0: heads for the next point of its route and starts walking |
| `Zombie_StandAtPlacement` | Action 1, step 0x18 (standing where its enemy set placed it): makes the zombie unhittable and runs the function of its current sub-step |
| `Zombie_LieWait` | Action 1, step 0x19 (lying and waiting): runs the function of its current sub-step |
| `Zombie_SlowRouteWalk` | Action 1, step 0x1A (walking its route slowly): runs the function of its current sub-step |
| `Zombie_ReachChase` | Action 1, step 0x1B (chasing its target with arms out): runs the function of its current sub-step |
| `Zombie_ReachChaseStart` | Action 1, step 0x1B, sub-step 0: starts the reaching walk after its target |
| `Zombie_ReachChaseLoop` | Action 1, step 0x1B, sub-step 1: goes after its target, turning to it; picks what to do next when it faces the target within 100 units, and starts step 0x19 ... |
| `Zombie_GoToTargetNode` | Action 1, step 0x1D (going to the route node nearest its target): sets its movement flags and runs the function of its current sub-step |
| `Zombie_LieInWait` | Action 1, step 0x1E (lying in wait for a target): makes the zombie unhittable and runs the function of its current sub-step |
| `Zombie_LieInWaitStart` | Action 1, step 0x1E, sub-step 0: starts the lying-in-wait motion and sets its posture to 1 |
| `Zombie_LieInWaitForTarget` | Action 1, step 0x1E, sub-step 1: stays still until a target is within 150 units straight ahead, then grabs at it (action 2, step 5) |
| `Zombie_WalkAfterTarget` | Action 1, step 0x1F (walking after its target): runs the function of its current sub-step |
| `Zombie_WalkAfterTargetStart` | Action 1, step 0x1F, sub-step 0: starts walking after its target |
| `Zombie_TurnGrab` | Action 2 (grab), step 3 (turning toward its target): runs the function of its current sub-step |
| `Zombie_ReachGrab` | Action 2 (grab), step 5 (reaching for its target): runs the function of its current sub-step |
| `Zombie_ReachGrabStart` | Action 2, step 5, sub-step 0: starts the reaching motion, ready to grab whoever it touches |
| `Zombie_HalfTurnGrab` | Action 2 (grab), step 6 (turning half round to its target): runs the function of its current sub-step |
| `Zombie_Drop` | Action 2, step 0xA (dropping to the floor): sets its movement flags, marks it as off the floor, makes it unhittable and runs the function of its current ... |
| `Zombie_Swipe` | Action 2, step 0xB (a swipe): sets its movement flags, makes it unhittable and runs the function of its current sub-step |
| `Zombie_SwipeStart` | Action 2, step 0xB, sub-step 0: starts the swipe motion without blending and clears one of its part flags |
| `Zombie_RunSpecialStep` | Action 5 (special: waiting out of play): runs the function of its current step, then sets one flag |
| `Zombie_WaitForSetThenStand` | Action 5, step 6: stays still in its waiting motion until its enemy set may start, then, after that set's delay in seconds, starts action 4, step 5 |
| `Zombie_WaitLyingThenRise` | Action 5, step 9: hidden until its enemy set may start; then it lies in its lying motion, from a random frame, for that set's delay and gets up (action 4, step ... |
| `Zombie_HideInPlace` | Action 5, step 0x11: stays hidden and out of play |
| `EvFlag_IsSet` |  |
| `Zombie_WaitForEventThenLeave` | Action 5, step 0x18: stands in its waiting motion, from a random frame and at its own speed, until the event flag of its enemy set is set; then it walks off ... |
| `Zombie_UseDoor` | Action 7 (door): runs the function of its current step |
| `Zombie_DoorDelay` | Action 7, step 2 (waiting by a door): makes the zombie unhittable and runs the function of its current sub-step |
| `Zombie_DoorDelayStart` | Action 7, step 2, sub-step 0: starts its idle motion and a wait of two seconds |
| `Zombie_HasAltBody` | Tells whether this zombie's definition marks it as the alternative body type (the one with other bones and hit shape) |
| `Zombie_ApplyPushes` | Applies the zombie's two pushes (body rotations); they last only one frame unless it is on a slope |
| `Zombie_AlignPoseToSlope` | Samples the floor height under two body bones of the zombie (preserving its own floor fields) and steps its two slope push angles toward the incline between ... |
| `Zombie_WalkRouteTurnTimer` | Turns the zombie toward its route goal while it walks; when its wait ends it picks what to do next and may start another motion |

### [zombie_f2.c](zombie_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy45_Move` | Action 1, moving: keeps track of the players and runs the function of its current step |
| `Enemy45_Idle` | Action 1, step 0: idles in motion 0 until its wait, counted in loops of the motion, runs out |
| `Enemy45_StandAndWatch` | Action 1, step 2: stands in motion 0, looking at its target, until its wait runs out; after 30 frames func_005E9800 may end it sooner |
| `Enemy45_WalkAfterTarget` | Action 1, step 3: goes after its target in motion 1, looking at it |
| `Enemy45_HurryAfterTarget` | Action 1, step 4: goes after its target in motion 2, looking at it |
| `Enemy45_WalkAfterTargetBriefly` | Action 1, step 7: goes after its target in motion 1, looking at it, for 60 frames, and then picks what to do about it |
| `glide_actor_to_stored_point` | Action 1, step 8: slides to a saved place over 20 frames (position and heading in equal parts), in motion 1, or 2 when it is far, then goes back to the saved ... |
| `dispatch_step_5E5ED0` | Action 2, attacking: shows it and runs the function of its current step |
| `turn_to_target_then_play_motion` | Action 2, step 0: attacks in motion 0xF, or 6 by its random variant (0xC), turning to its target between frames 6 and 16; then starts action 1, step 7 |
| `dispatch_step_5E6640` | Action 3, hurt: sets flag 0x10 of its enemy set and runs the function of its current step |
| `bind_target_and_play_motion` | Action 3, step 0: turns to whoever hit it and plays motion 0xA; then it dies (action 4, step 0) when it has no health left, goes for a target it can reach, or ... |
| `Enemy45_HurtSecondSlot` | Action 3, step 2: the same as step 1 |
| `dispatch_step_5E68A0` | Action 4, dying or down: runs the function of its current step |
| `func_005E6CB0` | Action 4, step 1, sub-step 4: plays its motion until its wait runs out, then starts step 4 when byte 0x44 of its enemy set is 1, else step 5 |
| `Enemy45_StayDownHidden` | Action 4, step 5: stays hidden |
| `Enemy45_StayHidden` | Action 5, steps 0 and 1: stays hidden and out of play |
| `update_item_wait_state` | Action 5, step 2: hidden in motion 0, having taken its enemy set's byte 0x43 as the door to come out of (byte 0x24), until the set may start (byte 0x2E); then ... |
| `update_item_wait_state_b` | Action 5, step 3: hidden until its enemy set may start (byte 0x2E) and that set's seconds (byte 0x41) are over; then it shows itself in motion 0xD, setting ... |
| `dispatch_step_5E7790` | Action 7, at a door: runs the function of its current step |
| `dispatch_step_5E77B0` | Action 7, step 0: runs the function of its current sub-step |
| `advance_substep_and_start_tracks` | Sub-step 0 of action 4 step 1 and of action 7 step 0: shows it and starts motion 1 |
| `Enemy45_WalkToDoor` | Sub-step 0xC of action 4 step 1 and of action 7 step 0: walks to the standing place for the door (0xABC), and goes on to sub-step 9 when its motion ends |
| `Enemy45_ComeOutOfDoor` | Action 7, step 3: comes out of a door (its enemy set's byte 0x24): stands where the door puts it and walks in motion 1 for 40 frames, then idles |
| `dispatch_step_5E8AB0` | Action 10, coming back into the room: runs the function of its current step |
| `enter_route_node_state_from_slot` | Action 10, step 0: hidden in motion 0, takes its enemy set's byte 0x43 as the door to come out of (byte 0x24), heads its route for the nearest node, tells the ... |
| `Enemy45_GoIdle` | Idles: keeps the old action and step and starts action 1 at random step 0 or 1, or sometimes 5 with byte 0xBB2 set |
| `Enemy45_SetStepTimers` | Sets how long the step it is starting waits: at random 60 to 150 frames for action 1 step 1 and 30 or 60 for step 2; step 6 takes the heading to turn to ... |
| `Enemy45_StartHurt` | Starts action 3 after a hit: step 0 for a hit of kind 0 (byte 0x140), step 1 for kinds 1 and 2 |
| `Enemy45_MoveThroughDoor` | Sends it through door x into another room: moves its set on along its route, takes the point of route node `node` there, stores where it comes out, with one of ... |
| `func_005E9AC0` | Whether it is dead and byte 0x44 of its enemy set is 1 |
| `func_005E9B10` | When the saved action is 1, at step 0 to 5, works out the way and the turn to the saved place, and whether it is more than 200 away |
| `Enemy45_StartSlideToSavedPlace` | Starts action 1, step 8: sliding to the saved place |
| `aim_actor_turn_at_target` | With track set, keeps its head turned to its target while that is within 2000 and less than 0x6000 to either side; otherwise turns it back to the front |
| `try_probe_turn_to_target` | When its target has status 0x800 and is within 150, looks for a door between them; one in state 2 makes it turn to the door (action 1, step 6, its heading in ... |
| `func_005EA0B0` | Clears the countdown at 0xD58 |
| `func_005EA0C0` | Counts the countdown at 0xD58 down to 0 |
| `Zombie_MoveKind7` | Action 1 of kind 7: runs the function of its current step and sets byte 0xBA5 |
| `func_006762D0` | Action 1, step 7: does nothing in File 2 |
| `func_006762E0` | Action 1, step 8: does nothing in File 2 |
| `Zombie_Patrol` | Action 1, step 0xA: runs the function of its current sub-step |
| `func_00677170` | Action 1, step 0xF: does nothing in File 2 |
| `func_00677180` | Action 1, step 0x10: does nothing in File 2 |
| `Zombie_ChaseNearHome` | Action 1, step 0x13: runs the function of its current sub-step |
| `Zombie_SecondGrab` | Action 2, step 1: holds its target: runs the function of its current sub-step, or picks another action when the target leaves motion 0xB0, being held, during ... |
| `Zombie_ShowBiteEffect` | Shows contact effect 0 ten units in front of the bone others look at (0x15, or 0xE for the second form), facing back at the zombie |
| `Zombie_ThirdGrab` | Action 2, step 2: runs the function of its current sub-step, or starts action 1, step 0x1C when the target leaves motion 0xB0, being held, during sub-steps 2 ... |
| `Zombie_NoLungeStep` | Action 2, step 4: does nothing in File 2 |
| `func_0067B130` | Action 2, step 7: sets its flags to 0xD, clears flag 0x2000 and runs the function of its current sub-step |
| `Zombie_TurnAttack` | Action 2, step 9: runs the function of its current sub-step |
| `Zombie_Downed` | Action 4, down or getting up: runs the function of its current step |
| `Zombie_EndActionStep` | For steps File 2 does not use: picks what to do next |
| `func_0067FE80` | Action 5, step 0xF: does nothing in File 2 |
| `func_0067FE90` | Action 5, step 0x10: does nothing in File 2 |
| `Zombie_OpenDoor` | Action 7, step 1: sets its flags to 8 and runs the function of its current sub-step |
| `Zombie_ComeInByDoor` | Action 7, step 4: takes it out of play (flags, byte 0x32 at 0xFF) and runs the function of its current sub-step |
| `Zombie_WalkOutOfDoor` | Action 7, step 5: takes it out of play (flags, byte 0x32 at 0xFF) and runs the function of its current sub-step |
| `Zombie_ReturnToRoom` | Action 10, coming back into the room: runs the function of its current step |
| `Enemy45_WalkRoute` | Action 1, the walk: walks its route at its speed until its timer runs out (then idles); once it notices a target it waits a random time and goes to watch it, ... |

Drafts that do not match the game yet: `Enemy45_AttackFirst`, `Enemy45_AttackSecond`, `Enemy45_IsStrongerHit`.

### [zombie_11_f2.c](zombie_11_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `IdS32` |  |
| `func_005E6180` | Plays motion 3, turns the actor half a turn and plays motion 4, then moves it to action 1, substate 2 |
| `func_005E6280` | Plays motion 7 with bit 0 of the byte at 0x115 cleared, then sets it again and moves the actor to action 1, substate 2 |
| `Enemy45_Hurt` | Shows the actor and binds its cached target, plays one of two motions, then routes the actor by its health when the animation ends |
| `func_005E6C50` | Runs the handler for the actor's current phase, then sets its flags (unk54A to 0xF, 0x200 in unkC94) and its byte 0x32 to 0xFF |
| `Enemy45_TurnToDoor` | Turns the actor to its door heading (next phase when done) and moves it toward the door's standing place |
| `Enemy45_DoorWaitStart` | Sets the actor's flags (unk54A to 0xF, 0x201 in unkC94) and its byte 0x32 to 0xFF, moves to the next phase and starts motion 0 |
| `func_005E7CA0` | Sets the actor's flags, ticks its animation and moves it to its next step by the state of its door (0xAD0) |
| `func_005E7DB0` | Sets the actor's flags, steps the animation and, when a countdown ends, jumps to phase 3 |
| `func_005E7E20` | Sets the actor's flags (unk54A to 0xF, 0x201 in unkC94) and its byte 0x32 to 0xFF, moves to the next phase and starts motion 0 |
| `Enemy45_DoorRecheck` | Sets the actor's flags, ticks its animation and moves it to its next step by the state of its door (0xAD0) |
| `Enemy45_ReturnWalking` | Shows the actor, starts motion 1 and a 40-frame wait and sends its route from the nearest node, then moves it on when the wait ends |
| `func_005E8CB0` | Shows the actor, plays motion 0xD and sends its route from the nearest node, then moves it on when the motion ends |
| `Enemy45_GoWatchTarget` | Saves the actor's action and moves it to action 1, substate 0 or 3, by whether its room owner is this player |
| `Enemy45_SetStep` | Saves the actor's action and substate, enters a new action and substate and sets its control value (0x20 in action 10, 1 otherwise) |
| `Enemy45_ApplyPushes` | Applies t's two pushes; they last only one frame unless 0xD3D is set |
| `Zombie_ChaseAroundStart` | Starts the actor's approach: heads for the target, or for a route point when something blocks the line to it, and plays motion 2 for a turn of a quarter or ... |
| `func_006776A0` | When the actor's animation reaches its end, hands the actor on to its next action |
| `Zombie_SecondGrabStart` | Moves the actor to its next sub-step and sets its timer at 0x10 to a second |
| `func_0067A200` | When the animation reaches its end, moves to the next phase and starts motion 0x29 with a count of 4 |
| `Zombie_ThirdGrabStart` | Moves the actor to its next sub-step and sets its timer at 0x10 to a second |
| `func_0067A8F0` | When the animation reaches its end, moves to the next phase and starts motion 0x25 with a count of 4 |
| `Zombie_TurnGrabHalfTurn` | When the animation reaches its end, moves to the next phase, turns the actor half a turn and starts motion 0x41 |
| `Zombie_PlacedGrabStart` | Moves the actor to its next sub-step and sets its timer at 0x10 to a second |
| `Zombie_TurnAttackStart` | Starts one of two turning motions by whether the target lies behind the actor |
| `Zombie_TurnAttackHalfTurn` | When the animation reaches its end, moves to the next phase, turns the actor half a turn and starts motion 0x41 |
| `func_0067C150` | When the animation (run at 1.5 speed) reaches its end, sets the actor's stop bit and restores its start state |
| `func_0067C260` | When the animation reaches its end, moves to the next phase, turns the actor half a turn and starts motion 0x41 |
| `f2_func_0067C2D0` | Steps the animation and, from frame 12 on, moves to the next phase and starts motion 0x1B |
| `func_0067CD10` | Starts motion 0x3F, then routes the actor to its authority handler when the animation ends |
| `Zombie_WaitToAppear` | Runs the actor's handler for its current substate and marks it with flag 0x100 |
| `Zombie_StayHidden` | Hides the actor: its flags at 0x546 become 0x1F, its bytes 0x32 and 0xBBD 0xFF and 1, and bits 0, 3 and 9 of 0xCB0 are set |
| `Zombie_WaitHiddenThenLieStill` | Hidden wait: after the row's seconds it shows the actor on motion 0x2F at a random frame (0 to 69); when its timer ends it enters state 1/0xC |
| `Zombie_LieThenStart` | Shows the actor in motion 0x13 until its enemy set is triggered, then counts down the set's wait and moves it to action 1, substate 0x22 |
| `Zombie_LieThenStartOtherPose` | Shows the actor in motion 0x12 until its enemy set is triggered, then counts down the set's wait and moves it to action 1, substate 0x23 |
| `func_006829C0` | Plays motion 0 and switches func_00688440's per-frame work on and off with pad button 0x100; switching it off runs func_00688410 and starts motion 2, then 0 |
| `Zombie_WalkToDoorSpot` | Turns the actor to the heading at 0xAC8 (next phase when done) and moves it toward the point at 0xD60 |
| `Zombie_DoorWaitStart` | Sets the actor's control value to 14, moves to the next phase and starts motion 0 |
| `func_00682F30` | Ticks the actor's animation and moves it to its next step by the state of its door (0xAD0) |
| `func_00683030` | Sets the actor's flags, steps the animation and, when a countdown ends, jumps to phase 3 |
| `func_006830A0` | Moves to the next phase and starts motion 0x32 |
| `Zombie_DoorStandStart` | Moves to the next phase and starts motion 0 |
| `Zombie_EntryDoorCheck` | Moves the enemy to its next step by the state of the door its enemy set names (D_0071A054) |
| `func_00683DB0` | Moves to the next phase, sets a 30-frame countdown, selects the scene matrix program and starts motion 0 |
| `func_00683E10` | Steps the animation and, when a countdown runs out, jumps to phase 11 |
| `func_00683E60` | Moves to the next phase and starts motion 0x32 |
| `Zombie_AppearAtDoorWait` | Steps the animation and, when a countdown ends, enters state 1 |
| `Zombie_ChooseFollowRoute` | Puts the actor in action 1, step 0x17 |
| `Zombie_ChooseChase` | Saves the actor's previous state and enters state 1 with parameter 4 |
| `Zombie_PickStagger` | Picks the actor's next substate at random from one of two lists and plays a sound |
| `Zombie_IsInHitStep` | Whether the actor is in action 3 at step 2, 3, 4, 5, 7 or 9 (File 2 numbers its steps one higher from step 5 on) |
| `f2_func_00688010` | Tells whether the actor is out of health and its enemy set's byte 0x44 is 1 |
| `reset_actor_four_target_selection_bytes_to_ff_candidate_00688060` | Sets the actor's four bytes at 0xCE4 to 0xFF |
| `Zombie_IsNotInHitOrDownStep` | Whether the actor is neither in one of those action 3 steps nor in action 4 at step 0, 2 or 7 to 11 |
| `func_006883F0` | Puts the actor in action 1, step 0x25 |
| `f2_func_0067C1A0` | Runs the step from jtbl_00726BE0: func_0067C1C0, func_0067C260, f2_func_0067C2D0, Zombie_TurnToSavedFacingFast and Zombie_FinishMotionFast |
| `func_0067C1C0` | Zombie_TurnAttackStart with motion 0x1B for the near turn: saves the heading to turn to, then starts motion 0x40 (far turn, next step) or 0x1B (three steps on) |

### [zombie_13_f2.c](zombie_13_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zombie_ChaseStart` | First step of a chase: sets the motion speed from D_00239DFC and picks the motion from D_006E5230 |
| `Zombie_ChaseSetOff` | Chase step: plays its motion at the chase speed, keeps its goal and turns toward it |
| `Zombie_ChaseLoop` | Chase step after Zombie_ChaseSetOff: the same, but when flag 0x800 is gone it goes to state 1 step 5, or step 0 when the stored motion is 2, and it also picks ... |
| `Zombie_PatrolStart` | First step of a walk: picks its motion from D_007268C0 by the timer at 0xC and byte 0xBC5, or keeps the stored one after state 1 step 0xA. Motion 2 starts at ... |
| `Zombie_ChaseAroundTurn` | Action handler: turns the actor toward the heading at 0x10, three times as fast and with a faster animation once the mark at 0xC55 is set; when the turn is ... |
| `Zombie_ChaseAroundWalk` | Chase step: plays its motion at the chase speed and counts the timer at each end of it, starting the stored motion after motion 3 |
| `Zombie_ChaseAroundSlowDown` | Action handler: slows the animation by D_249310 a frame down to 1.0; hands over to the category control handler when the animation has ended often enough ... |
| `Zombie_WalkToBarrierOrPoint` | Walks the enemy toward its goal at 0xC60: goes to action 1 step 0x12 when the door ahead (probed 100 units out at height 110) is in lock state 1, and picks the ... |
| `func_006775C0` | Step at a door: while the door ahead (probed 150 units out at height 110) is in lock state 1 it keeps the enemy within 40 of the point at 0xC60 and lets ... |
| `Zombie_ChaseDirectStart` | First step of a straight chase: like Zombie_ChaseStart at speed 1.5, except that after state 1 step 0x13 it goes on with step 2 and takes the target's own ... |
| `func_00679B60` | Step of an enemy shaken off: from the frame at 0x10 on it loses 500 health once (down to 1 at the least) with a visual effect |
| `Zombie_SecondGrabConnect` | The same grab step as Zombie_FirstGrabConnect with its own place beside the target |
| `Zombie_SecondGrabPullIn` | The same step as Zombie_FirstGrabPullIn, after Zombie_SecondGrabConnect |
| `Zombie_SecondGrabHold` | Grab step: keeps the enemy at its place beside the target and follows the target's answer (byte 0xB36): 5 enters state 3 step 5, 3 starts motion 0x28 turned ... |
| `func_0067A270` | The same holding step as Zombie_GrabHold, for the grab that Zombie_SecondGrabConnect starts |
| `Zombie_SecondGrabRelease` | The same step as func_00679B60, for the grab that Zombie_SecondGrabConnect starts |
| `Zombie_ThirdGrabConnect` | Grab step: waits for the target to reach state 0xB0 (byte 0x54B), then starts motion 0x24 beside the target and answers it with 0x62 |
| `Zombie_TurnGrabReach` | Attack step: answer 1 (byte 0xB36) that func_0057E600 accepts starts the grab, with a sound and state 2 step 0 or 1 by the side the target is on (0xB37) |
| `Zombie_TurnGrabFinish` | The same attack step at the speed from gEnemySpeedsColumn2, without the turn; it picks the next action when the motion ends |
| `Zombie_PlacedGrabWait` | Waits for the target to reach state 0xB0 (byte 0x54B), then starts motion 0x3B at an offset from the place of its enemy set and answers the target with 0x62 |
| `func_0067BBD0` | Moves the enemy by a fixed offset turned to its heading while its motion plays; when the motion ends, raises flag 1 of its set and enters state 4 step 8 |
| `func_0067C5D0` | Action handler of a fall: clears flag 8 of the enemy's set |
| `func_0067C710` | The same steps as func_0067C5D0, with motion 0x11 from its first frame |
| `Zombie_RespawnAtRandomSpot` | Action handler: steps 0 and 1 start motion 0x12 or 0x13 and go to step 5; step 5 shrinks the actor's height scale and, once it reaches the limit, hides the ... |
| `func_0067FEE0` | Action handler of an enemy that appears later: step 0 keeps it hidden until its set's byte 0x2E is raised, then sets a timer of as many seconds as the set's ... |
| `Zombie_WaitThenAppear` | Action handler of an enemy that appears later: step 0 keeps it hidden until its set's byte 0x2E is raised, then sets a timer of as many seconds as the set's ... |
| `Zombie_OpenDoorWait` | Step of an enemy that looks for a door: probes a 50 unit sphere 70 units ahead |
| `Zombie_OpenDoorLeave` | Step of leaving through a door: waits out the timer, then looks up the other side of the door at 0xAD0 and goes there through Zombie_MoveThroughDoor |
| `func_00684150` | Entrance step: sets the timer from D_00726CF0 by the halfword at 0x3E of its set, starts motion 0x1B from frame 22, attaches contact descriptor 0x93 and picks ... |
| `Zombie_AppearAtDoorStart` | Entrance step of an enemy coming out of a door: shows it with the attached effect (and the growing model when its set has flag 8), puts it at the place and ... |
| `func_00684680` | Entrance action handler: step 0 shows the enemy with the attached effect and motion 3, sets its set's halfword at 0x3E to the set's byte 0x41 modulo 8 and ... |
| `func_006847D0` | Entrance action handler: step 0 shows the enemy with the attached effect and starts motion 0x14; motions 3 and 0x37 follow, and after them it goes to state 4 ... |
| `Zombie_ReturnSlowWalk` | Entrance action handler: step 0 shows the enemy with the attached effect and motion 6; step 1 goes to state 4 step 0xC after four passes of the motion |
| `Zombie_ChooseIdleOrPatrol` | Action handler: probes the point (0, 110, 120) from the actor's heading; when it hits something the actor enters action 1 step 0x12, otherwise step 0 or 10 at ... |
| `func_00684F40` | Action handler: probes the point (0, 110, 120) from the actor's heading; when it hits something the actor enters action 1 step 0x12, otherwise step 0 or 10 at ... |
| `Zombie_ChooseIdleStep` | Picks the next idle step: state 1 step 0x12 when the door ahead (probed 120 units out at height 110) is in lock state 1; otherwise step 0 or 1 at random, or 0 ... |
| `Zombie_ChooseReactStep` | Picks the next action when there is a target: state 2 step 0xC if Zombie_CanAttackTarget allows it and the enemy notices the target within 150; otherwise state ... |
| `Zombie_ChooseReachStep` | Picks the next action toward the target |
| `Zombie_PickFlinchMotion` | Action handler: picks a random id from one of two lists (by the byte at 0xB37), turns it into a variant (0x12D, 0x12E, 0x136, 0x137: 0 to 3) and starts step 0 ... |

### [zombie_14.c](zombie_14.c)

| Function | What it does |
|---|---|
| `Zombie_ChooseHomeAction` | Chooses lunge, return-to-home, or distance-based pursuit after a reset |

### [zombie_14_f2.c](zombie_14_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zombie_GoAroundObstacleStart` |  |
| `func_00679C40` | Snaps the actor to a spot beside its target while its animation plays, then starts motion 0x2E |
| `func_0067A520` | Snaps the actor to a spot beside its target while its animation plays, then starts motion 0x2E |
| `Zombie_TurnGrabSettle` | Steps the animation and, from frame 12 on, moves to the next phase and starts motion 0x1C |
| `Zombie_TurnAttackSettle` | Steps the animation and, from frame 12 on, moves to the next phase and starts motion 0x1A |
| `Zombie_TurnAttackFace` | Steps the animation and turns the actor toward its saved facing, moving on when the turn is done |
| `Zombie_TurnAttackEnd` | When the animation reaches its end, sets the actor's stop bit and picks its next action for the session mode |
| `func_0067C340` | Steps the animation at 1.5 speed and turns the actor toward its saved facing, moving on when the turn is done |
| `func_0067C3A0` | When the animation (run at 1.5 speed) reaches its end, sets the actor's stop bit and picks its next action for the session mode |
| `f2_func_0067D8B0` | Starts motion 0x14 and clears the actor's owner mark, then returns it to action 1 when the animation ends |
| `Zombie_RespawnAtRoomPoint` | Flags the actor as relocating and hides it; when its roster row has no owner (0xFF) it looks up the room relocation record, restores position, heading and ... |
| `func_0067E430` | Starts motion 0x14 and clears the actor's owner mark, then returns it to action 1 when the animation ends |
| `Zombie_WaitInDoorway` | Holds the interaction pose, republishes the record every 60 frames and moves on when the interaction ends |

### [zombie_16_f2.c](zombie_16_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlagIsSet` |  |
| `Zombie_ThrownOff` | Action handler for a hit reaction: step 0 starts motion 0x2C (when the timer at 0xE is set) or 0x21; step 1 runs the animation and, when it ends, enters action ... |
| `func_0067F170` | Action handler: step 0 starts motion 0x18, step 1 waits for the flag of the actor's enemy set and takes its delay from the set, step 2 counts the delay down, ... |
| `func_0067F330` | Action handler: step 0 hides the actor and starts motion 0x2F at a random frame below 70; step 1 waits for the flag of the actor's enemy set, then shows the ... |
| `func_0067F4E0` | Action handler: step 0 starts motion 0x42 and puts the actor at z 9410; step 1 waits for the flag of the actor's enemy set and takes its delay from the set; ... |
| `Zombie_WaitThenWalkIn` | Action handler: step 0 hides the actor and starts motion 1; step 1 waits for the flag of the actor's enemy set, then shows the actor, starts the attached ... |
| `Zombie_WaitStandingThenWalkIn` | Action handler: like Zombie_WaitThenWalkIn with the hiding step starting motion 0 and the effect started at the end of the delay; step 3 saves the actor's ... |
| `Zombie_WaitThenSlowWalkIn` | Action handler: step 0 hides the actor and, once the flag of its enemy set is raised, takes the delay from the set and publishes the action record; step 1 ... |
| `Zombie_HideThenWalkAndGetUp` | Action handler: step 0 hides the actor and, once the flag of its enemy set is raised, takes the delay from the set and publishes the action record; step 1 ... |
| `Zombie_StandThenRaiseFlag` | Action handler: step 0 shows the actor, jumps to step 3 when its event flag is already set, otherwise starts motion 0x33 at a random frame; step 1 waits for ... |
| `Zombie_ReturnWalking` | Action handler: step 0 shows the actor, starts the attached effect and publishes the action record, then either skips ahead to step 2 (in room 1, variant 1 ... |
| `Zombie_StartHurtStep` | Sets the actor's action 3: step 7 for kind 6 (rank 2), step 9 for kind 9 (rank 1), otherwise a step by the byte at 0x140 (rank 1 or 2); the rank is stored at ... |

Drafts that do not match the game yet: `func_00683140`.

### [zombie_18_f2.c](zombie_18_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005E9C10` |  |
| `func_00676100` | Slows the actor's motion by D_249310 a frame down to normal speed; when the timer at 0xE has counted enough passes of it, saves the state and starts the next ... |
| `Zombie_PauseTick` | Counts two timers down |
| `Zombie_PlacedGrab` | The same as SeveredArms_HoldStep for another enemy kind, which enters state 2 step 7 instead of running the handler |
| `func_0067BB30` | Plays the motion out, then answers the target with 2 (byte 0xB36), enters state 5 step 0x11, sets byte 0xC48 to match and sends the action record |
| `Zombie_DoorRecheck` | Plays the motion and picks the next step by the state of the door at 0xAD0: 3 for states 1 and 6, 6 for states 2 to 4 |
| `Zombie_OpenDoorStart` | Moves the enemy to its next step, starts motion 0 and sets unkC37 |
| `Zombie_MoveThroughDoor` | Takes the first route point of a node for the actor, advances its set's route, stores the arrival with a random one of eight offsets and enters state 7 step 2 |
| `func_00688410` |  |

### [zombie_20_f2.c](zombie_20_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy45_OpenDoorStart` | Sets the actor's flags and a 90-frame wait, starts its motion and picks its scene program |
| `Enemy45_LeaveByDoor` | Waits unkE frames at a door (0xAD0), then sends the enemy on by what is behind it: another action when the door leads nowhere, its usual choice for bank 0, ... |
| `func_005E7D40` | Sets the actor's flags and a 30-frame wait, starts its scene program and motion |
| `Enemy45_WalkToDoorStart` | Starts motion 5 and moves the enemy toward the point at 0xABC by the offset D_0071CD50, unless it is within 5 units of it |
| `Zombie_GoToPointWalk` | Ticks the actor's animation and, unless f2_func_00687AD0 takes over, turns it toward the point at 0xC60 and routes it to its handler once it is within 50 units ... |
| `Zombie_LeaveByDoor` | Waits unkE frames at a door (0xAD0), then sends the enemy on by what is behind it: another action when the door leads nowhere, its usual choice for bank 0, ... |
| `Zombie_ChooseIdleOrWalk` | Picks a random variant, puts the actor in action 1 with its saved substate and publishes the change |
| `Enemy_PickIdleMotion` | Picks a random id from a fixed list for the actor; a pick is returned 100 lower, 0 means none |

### [zombie_22_f2.c](zombie_22_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zombie_PatrolSetOff` | Step of a walk: steers the actor toward its route goal (0xC60) and starts the motion stored at 0xD7A when the current one ends |
| `Zombie_PatrolLoop` | Step of a walk: steers toward the route goal (0xC60) and counts the timer at 0xE down |
| `Zombie_PatrolFinish` | The same walk step for a motion that closes the walk: when it ends, flag 0x800 at 0xCB0 starts the alternate control route, otherwise it goes back to step 2 |
| `Zombie_ReachGrabTry` | Plays the action out and picks the next one when the motion ends |
| `Zombie_OpenDoorWalkStart` | Starts motion 3 with a timer of 120 ticks (over gFrameStep) and picks the scene program for the door at 0xAD0 |
| `Zombie_DoorWalkStart` | Starts motion 3 with a timer from D_00726CF0, chosen by the halfword at 0x3E of its set |
| `Zombie_ReturnToRoomStart` | Action handler of a hidden enemy: step 0 copies its set's byte 0x43 to 0x24 and byte 0x41 (modulo 8) to the halfword at 0x3E and starts a 10 frame wait, step 1 ... |
| `Zombie_IsStrongerHit` | 1 when the actor is in action 3 and the count at 0x140 is above the action's step (0 or 1 only), otherwise 0 |

### [zombie_24_f2.c](zombie_24_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_IsSet` | Tells whether event flag id is set |
| `Zombie_ApproachObstacleStart` | Probes ahead of the actor; on a hit it records the target point and turns toward it, otherwise it routes to the category's default state |
| `Zombie_Reappear` | Reappearance tick (act[2] 0, 1, 5): parks the actor at its row's stored position, then, when the room owner allows and the slot is free, refills hp, shows it ... |
| `Zombie_FadeOutBody` | Fade-out tick (act[2] 0 to 3 and 5): starts motion 0x13, counts 20 frames, then lowers the colour bytes by 8 per frame until zero and hides the actor |
| `Zombie_RunWaitStepA` | The zombie waits out of play for a new place in its first waiting step, running the part of the wait it is in |
| `Zombie_LieDownA` | The zombie forgets everyone and lies down for 20 frames in its first lying motion |
| `Zombie_RunWaitStepB` | The zombie waits out of play for a new place in its second waiting step, the same as the first with its second lying motion |
| `Zombie_LieDownB` | The zombie forgets everyone and lies down for 20 frames in its second lying motion |
| `Zombie_WaitThenEnterByDoor` | Hidden-actor wait (act[2] 0 to 2): copies the record's row values, keeps the actor hidden until its row is set, waits the row's seconds, then saves the state ... |
| `Zombie_WaitForRelease` | The zombie waits hidden at its set's place until the set releases it, then plays the motion of the door it stands at, or starts its first action |
| `Zombie_SetFlagAndLeave` | The zombie plays its two leaving motions, waits for its set to release it, sets the event flag its parameters name and goes on to its next action |
| `Zombie_HideThenGetUp` | Hides the actor until its record row is set and the row's seconds pass, then plays motion 0x14 and motion 0x37 and enters state 4/0xC |
| `Zombie_RunMotionChain` | The zombie waits hidden for its set's delay, plays four motions in turn, sets the event flag its parameters name and goes on to its next action |
| `Zombie_WalkToRoutePoint` | The zombie waits hidden until its set releases it, then walks to the route point its parameters name with one of four motions and hides again; a flag already ... |
| `Zombie_DropOnFlag` | The zombie waits hidden until its set releases it, then appears and waits for an event flag, which starts its fall; a flag already set skips all of it |
| `Zombie_FadeOutAfterMotions` | The zombie waits hidden for a scene flag, plays three motions with a visual effect, then fades out and hides |
| `Zombie_DropToFloor` | The zombie waits hidden for an event flag and a delay, then drops to the floor and plays its landing motions; a flag already set skips all of it |
| `Zombie_WaitThenAttackIn` | Wait step (act[2] 0 to 2): keeps the actor hidden until its record row is set, waits the row's number of seconds, then enters state 2/0xB |

### [zombie_25_f2.c](zombie_25_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `f2_func_00682FC0` | Sets the actor's flags and a 30-frame wait, starts its scene program and motion 0 |
| `Zombie_ThirdGrabRelease` | Plays the motion out with flag 0x20 of unk54A off, then sends the enemy to action 1, substate 0x24 |

### [zombie_by_kind.c](zombie_by_kind.c)

| Function | What it does |
|---|---|
| `Zombie_Move` | Action 1, moving: keeps track of the players, looks for a target and runs the function for its kind |
| `Zombie_MoveKind0` | Action 1 of kind 0: runs the function of its current step |
| `Zombie_MoveScripted` | Action 1 of kind 1 (scripted zombies): runs the function of its script's current stage, then that of its current step |
| `Zombie_StartScript` | Kind 1 (scripted zombies): goes on to the next stage of its script for this room (the one for playing offline or online), skips as many of the script's ... |
| `Zombie_MoveKind2` | Action 1 of kind 2: notes which of its zones it is in and whether that zone's event flag has been set, then runs the function of its current step |
| `Zombie_MoveKind3` | Action 1 of kind 3: runs the function of its current step and marks the zombie as not standing on a floor |
| `Zombie_MoveKind4` | Action 1 of kind 4: runs the function of its current step and marks the zombie as not standing on a floor |
| `Zombie_MoveKind5` | Action 1 of kind 5: notes whether it is in its zone, then runs the function of its current step |
| `Zombie_MoveKind8` | Action 1 of kind 8: runs the function of its current step |
| `Zombie_MoveKind9` | Action 1 of kind 9: runs the function of its current step |
| `Zombie_MoveKind10` | Action 1 of kind 10: runs the function of its current step |
| `Zombie_Idle` | Action 1, step 0 (idling): runs the function of its current sub-step |
| `Zombie_IdleStart` | Action 1, step 0, sub-step 0: starts an idling motion, a new one unless it comes from step 0 or 6 |
| `Zombie_WalkRouteRecheck` | Action 1, step 1, sub-step 2: walks on for a short wait, then goes for its target when it still has one, else back to sub-step 1 |
| `Zombie_WalkSlopePlus` | Action 1, step 2 (walking on a slope): sets its movement flags and runs the function of its current sub-step |
| `Zombie_WalkSlopePlusStart` | Action 1, step 2, sub-step 0: starts its slope walking motion |
| `Zombie_WalkSlopePlusRecheck` | Action 1, step 2, sub-step 2: goes on for a short wait, then goes for its target when it still has one, else back to sub-step 1 |
| `Zombie_WalkSlopeMinus` | Action 1, step 3 (walking on a slope the other way): sets its movement flags and runs the function of its current sub-step |
| `Zombie_WalkSlopeMinusStart` | Action 1, step 3, sub-step 0: starts its other slope walking motion |
| `Zombie_WalkSlopeMinusRecheck` | Action 1, step 3, sub-step 2: goes on for a short wait, then goes for its target when it still has one, else back to sub-step 1 |
| `Zombie_Chase` | Action 1, step 4 (the chase): runs the function of its current sub-step |
| `Zombie_ChaseStart` | Action 1, step 4, sub-step 0: starts the chase with a motion picked from a table, or at once at speed 1.5 when it was chasing already |
| `Zombie_RushLoop` | Action 1, step 5, sub-step 1: dashes, slowing to normal speed, and goes back to idling when its wait runs out or it comes onto a slope |
| `Zombie_PauseLoop` | Action 1, step 6, sub-step 1: waits; picks what to do next when the wait runs out, or attacks its target sooner, at the end of a loop of its motion, when it can |
| `Zombie_ChaseSlopePlus` | Action 1, step 7 (chasing on a slope): sets its movement flags and runs the function of its current sub-step |
| `Zombie_ChaseSlopeMinus` | Action 1, step 8 (chasing on a slope the other way): sets its movement flags and runs the function of its current sub-step |
| `Zombie_Patrol` | Action 1, step 0xA (patrol): runs the function of its current sub-step |
| `Zombie_ChaseAroundTurn` | Action 1, step 0xD, sub-step 1: turns to the heading it has stored, three times as fast when it moves fast, then starts a slope step when on a slope or goes on ... |
| `Zombie_GoSlopePlus` | Action 1, step 0xF (going to its destination on a slope): sets its movement flags and runs the function of its current sub-step |
| `Zombie_GoSlopeMinus` | Action 1, step 0x10 (going to its destination on a slope the other way): sets its movement flags and runs the function of its current sub-step |
| `Zombie_ChaseDirect` | Action 1, step 0x13 (chasing its target's position directly): runs the function of its current sub-step |
| `Zombie_ChaseDirectStart` | Action 1, step 0x13, sub-step 0: starts the chase with a motion picked from a table, or straight at its target at speed 1.5 when it was chasing already |
| `Zombie_WalkToMark` | Action 1, step 0x15 (walking to its mark): runs the function of its current sub-step |
| `Zombie_ActAtMark` | Action 1, step 0x16 (acting at its mark): makes the zombie unhittable and runs the function of its current sub- step |
| `Zombie_ActAtMarkStart` | Action 1, step 0x16, sub-step 0: takes the heading to turn to and the wait for the stage it is in and starts walking; without a stage it picks what to do next |
| `Zombie_LieAfterGrab` | Action 1, step 0x1C (lying after a grab): runs the function of its current sub-step |
| `Zombie_LieAfterGrabWait` | Action 1, step 0x1C, sub-step 1: waits; picks what to do next when the wait runs out, or attacks its target sooner, at the end of a loop of its motion, when it ... |
| `Zombie_GoToTargetNodeTurn` | Action 1, step 0x1D, sub-step 1: steps to its route point and turns to the heading it has stored, then starts its next motion; picks what to do next when its ... |
| `Zombie_LieForAWhile` | Action 1, step 0x24 (lying for a while): runs the function of its current sub-step |
| `Zombie_Lunge` | Action 2, step 4 (a lunge at its target): runs the function of its current sub-step |
| `Zombie_HopToSetPlace` | Action 2, step 7 (hopping to the place of its enemy set before it attacks): sets its movement flags and runs the function of its current sub-step |
| `Zombie_TurnAttack` | Action 2, step 9 (turning round to attack): runs the function of its current sub-step |
| `Zombie_TurnAttackStart` | Action 2, step 9, sub-step 0: notes the heading to its target and turns to it: in its half-turn motion when the target is well behind it, else in its attack ... |
| `Zombie_TurnSwipe` | Action 2, step 0xC (turning round to swipe): runs the function of its current sub-step |
| `Zombie_TurnSwipeStart` | Action 2, step 0xC, sub-step 0: notes the heading to its target and turns to it: in its half-turn motion when the target is well behind it, else in its swipe ... |
| `Zombie_Downed` | Action 4, down or getting up: runs the function of its current step |
| `Zombie_Relocate` | Action 4, step 0xA: waits out of play for a new place, marking its enemy set as not dying: runs the function of its current sub-step |
| `Zombie_RelocateStart` | Action 4, step 0xA, sub-steps 0 and 4: forgets everyone and lies in its lying motion for 20 frames |
| `Zombie_RelocateOtherPose` | Action 4, step 0xB: as step 0xA, with its other lying motion: runs the function of its current sub-step |
| `Zombie_RelocateStartOtherPose` | Action 4, step 0xB, sub-steps 0 and 4: forgets everyone and lies in its other lying motion for 20 frames |
| `Zombie_WaitThenSlowWalkIn` | Action 5, step 0x1D: hidden until its enemy set may start and that set's seconds are over; then it shows itself walking for the seconds its parameters name and ... |
| `Zombie_OpenDoor` | Action 7 (door), step 1 (opening the door): sets its movement flags and runs the function of its current sub-step |
| `Zombie_OpenDoorStart` | Action 7, step 1, sub-step 0: starts its door-opening motion |
| `Zombie_ClearDoorway` | Action 7 (door), step 3 (clearing the doorway): runs the function of its current sub-step |
| `Zombie_ComeInDoor` | Action 7 (door), step 4 (coming in by a door): makes the zombie unhittable and runs the function of its current sub-step |
| `Zombie_WalkOutOfDoor` | Action 7 (door), step 5 (walking out of a door): makes the zombie unhittable and runs the function of its current sub-step |
| `Zombie_ComeInLinkedDoor` | Action 7 (door), step 6 (coming in by a linked door): makes the zombie unhittable and runs the function of its current sub-step |
| `Zombie_ReenterRoom` | Action 10, coming back into the room: runs the function of its current step |
| `Zombie_ChooseStartStep` | Picks how to idle: approach what is ahead (step 0x12) when there is a door in the first state ahead; otherwise at random idling (step 0, or 0x20 in some rooms) ... |
| `Zombie_EnterHitReactionByKind` | Starts the hit reaction (action 3) after a hit, at the step that suits its kind and how hard it was hit; returns 1 for a hit on a kind 2 zombie, which also ... |

### [zombie_chase_and_grab_hold_f1.c](zombie_chase_and_grab_hold_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Zombie_ChaseEntryLoop` | Chases its target while its first motion plays; leaves the chase when the target is near and ahead, when it has no target or when it comes to a slope; ... |
| `Zombie_ChaseLoopTimeout` | Chases, looping its motion: steers to its goal; when near the goal and facing it, or when its state changes, it picks what to do next; otherwise it picks the ... |
| `Zombie_GoToPointLoop` | Action 1, step 0xE: walks to its destination, turning to it; within 50 units it picks what to do next, otherwise on a slope it starts the slope step (0xF or ... |
| `Zombie_WalkToBarrierOrPoint` | Like Zombie_GoToPointLoop, but probes ahead first and starts the approach step (action 1, step 0x12) when the probe finds something |
| `Zombie_WalkToMarkLoop` | The same walk as Zombie_GoToPointLoop, run while its motion is not in its second state or the tests for acting on its target fail |
| `Zombie_ActAtMarkTurn` | Action 1, step 0x16: turns to the heading of its region and starts its next motion when the turn is done, then moves five units a frame toward its destination ... |
| `Zombie_GoToTargetNodeProbe` | Action 1, step 0x1D: while its linked partner keeps its flag set it probes ahead and walks toward its goal; otherwise it starts its next motion |
| `Zombie_GrabAWaitForHold` | Action 2, step 0, sub-step 1: waits for its target to be held, then starts its grab motion at a spot beside it; gives up after its wait |
| `Zombie_GrabASnapToTarget` | Action 2, step 0: moves a fifth of the way to its place beside its target each frame, for five frames, while its motion plays, then starts the next motion |
| `Zombie_GrabAHoldClose` | Action 2, step 0: keeps beside its target at the close hold place and plays the motions that go with how the target is held |
| `Zombie_GrabAHoldFar` | Action 2, step 0: keeps beside its target at the far hold place and plays the motions that go with how the target is held |
| `Zombie_GrabBWaitForHold` | Action 2, step 1, sub-step 1: waits for its target to be held, then starts its grab motion at a spot beside it; gives up after its wait |
| `Zombie_GrabBSnapToTarget` | Action 2, step 1: moves a fifth of the way to its place beside its target each frame, for five frames, while its motion plays, then starts the next motion |
| `Zombie_GrabBHoldClose` | Action 2, step 1: keeps beside its target at the close hold place and plays the motions that go with how the target is held |
| `Zombie_GrabBHoldFar` | Action 2, step 1: keeps beside its target at the far hold place and plays the motions that go with how the target is held |
| `Zombie_ShowBiteEffect` | Shows the bite effect at the zombie's mouth: 10 units in front of it, facing back at it |
| `Zombie_GrabCWaitForHold` | Action 2, step 2, sub-step 1: waits for its target to be held, then starts its grab motion and moves to a spot beside it; gives up after its wait |
| `Zombie_PlacedGrabWait` | Action 2, step 8, sub-step 1: waits for its target to be held, then starts its grab motion at a spot beside it; gives up after its wait and goes to step 7 |
| `Zombie_StepBackAndDie` | Moves the zombie four units back along its facing while its motion plays; when it ends the zombie dies: its enemy set is marked dead and it goes to the down ... |
| `Zombie_LieThenGetUp` | Action 4 (down): lies in its waiting motion; when its enemy set's timer runs out it gets up (action 4, step 3) |
| `Zombie_WalkToDoorSpot` | Action 7 (door): turns toward the stored heading and moves five units a frame toward the stored point until it is within five units, then steps its motion |
| `Zombie_WaitInDoorway` | Action 7 (door): holds its pose, tells the other players where it is every 60 frames and moves on when the door interaction ends |
| `Zombie_AppearSequence` | Shows the zombie and plays three motions in turn (get up, walk, and the last one), then goes to action 4, step 0xC |
| `Zombie_AppearTimedOrSkip` | Shows the zombie walking for about three seconds and then puts it back in its start state; when the first three scenario values are all 1 it plays the whole ... |
| `Zombie_ChooseStepByMode` | Picks the zombie's next action by its mode (unkD60): mostly chasing its target when it can (else action 1 step 6, 0xE or 0x11); mode 1 also steps 0xD toward a ... |
| `Zombie_ChooseMarkStep` | Picks the next step of action 1 for a zombie on a marked route: head for its route point (step 0x15), or step 0x16 within 50 units of it; off the route, by how ... |
| `Zombie_ChooseActionKind4` | Picks the next action for kind 4 zombies: a grab (action 2, step 0xC) when it can act on its target and notices it within 150 units, otherwise a step of action ... |
| `Zombie_ChooseActionKind5` | Picks the next action for kind 5 zombies: a step of action 1 by how interested it is in its target and how far away that is, unless the tests for acting on its ... |
| `Zombie_ChooseChaseStepByDistance` | Picks a step of action 1: lie and wait (0x19) when its interest in its target is low, otherwise the reaching chase (0x1B) or step 0x1C by whether the target is ... |
| `Enemy_SetScenarioEventFlag` | Sets the scenario event flag that belongs to this zombie's enemy set, for this player |

### [zombie_chase_in_home_circle.c](zombie_chase_in_home_circle.c)

| Function | What it does |
|---|---|
| `Zombie_ChaseInHomeCircle` | Chases the target while enforcing the variant's D_006E5380 home-circle radius |
| `Zombie_ChooseStateByHomeDistance` | Picks its next step by how far it is from home (D_006E5380): idling (step 0) inside its home circle, or returning home (step 0x14) outside it |

### [zombie_enter_down.c](zombie_enter_down.c)

| Function | What it does |
|---|---|
| `Zombie_EnterDown` | Puts the zombie into its down action (action 4) at the step its kind and whether it has health left decide |

### [zombie_fade_out.c](zombie_fade_out.c)

| Function | What it does |
|---|---|
| `Zombie_FadeOut` | Fades the zombie out: lowers its colour by 8 a frame while its motion stands still; at zero it hides the zombie, puts its colour back to opaque white and goes ... |

### [zombie_fade_wait.c](zombie_fade_wait.c)

| Function | What it does |
|---|---|
| `Zombie_FadeWait` | Holds its motion still while the zombie's timer runs, then goes on to the next sub-step |

### [zombie_fall_on_back_or_front_f2.c](zombie_fall_on_back_or_front_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zombie_LieAfterFall` | After the fall it lies on that side, or is dead there |
| `Zombie_FallBySide` | Falls on its back or its front (motions 0xD and 0xE) with dust as each part of it lands, then goes to the step of action 4 in which it lies, or lies dead |

### [zombie_go_to_target_f2.c](zombie_go_to_target_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zombie_GoToTargetWalkAndTurn` | Step 1: walks to within 10 units of the route point while turning to the heading in unk9A, and starts motion 0x32 once it faces that way |
| `Zombie_GoToTargetPlayTurn` | Step 2: plays motion 0x32 out and then starts motion 0x33 (keeping only bit 0 of contactFlags, which step 3 sets again), keeping within 10 units of the route ... |
| `Zombie_GoToTargetProbeAhead` | Step 3: probes 120 units straight ahead at height 110 (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate in collision.c) |

### [zombie_grab_steps_f2.c](zombie_grab_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zombie_FirstGrabConnect` | Grab step: waits for the player to reach state 0xB0, then starts motion 0x1D, works out the move to its place beside the player (spread over five frames) and ... |
| `Zombie_FirstGrabPullIn` | Grab step: makes the move that Zombie_FirstGrabConnect worked out, a fifth of it a frame, and starts motion 0x1F when motion 0x1D ends; it then sets timer1 to ... |
| `Zombie_GrabHold` | Holding step: keeps the zombie at its place beside the player |

### [zombie_hidden_waits_f1.c](zombie_hidden_waits_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `EvFlag_IsSet` | Tells whether event flag id is set |
| `Zombie_StepTowardPoint` | Moves the zombie five units toward a point on the ground plane, unless it is already close enough |
| `Zombie_ChaseGoalThenChooseStep` | Chases its goal, turning toward it, then picks the next step of action 1 from whether it has a target and which way the slope runs; when its wait ends it picks ... |
| `Zombie_WalkRouteToNextDoor` | Walks to the next door of its route: finds the door's pose (none, back to walking), then every 60 frames heads straight for it when nothing blocks the way or ... |
| `Zombie_ShrinkAndRelocate` | The zombie shrinks out of sight, reappears at one of four places at full health and starts its first action |
| `Zombie_Reappear` | Action 5, reappearing: waits at the stored place of its enemy set; when the room's owner allows it and its slot is free, it refills its health, shows itself ... |
| `Zombie_FadeOutBody` | Action 5, fading out: starts its lying motion, counts 20 frames, then lowers its colour by 8 a frame until it is gone and hides it |
| `Zombie_WaitThenEnterByDoor` | Action 5, hidden wait: copies the values of its enemy set, stays hidden until the set is ready, waits the set's seconds, then saves its state and starts action ... |
| `Zombie_WaitForRelease` | The zombie waits hidden at its set's place until the set releases it, then plays the motion of the door it stands at, or starts its first action |
| `Zombie_HoldUntilReleased` | The zombie holds the first frame of its motion until its enemy set is released, then plays it out and turns round |
| `Zombie_WaitThenFallIn` | Action 5, hidden wait: waits for its enemy set and the set's seconds, then plays two motions in view of the players and goes to action 4, step 0xC |
| `Zombie_SetFlagAndLeave` | The zombie plays its two leaving motions, waits for its set to release it, sets the event flag its parameters name and goes on to its next action |
| `Zombie_HideThenChooseStep` | Action 5, hidden wait: stays hidden until its enemy set is ready and the set's seconds pass, then shows itself and picks its next step for its kind |
| `replay_roster_interaction_class_into_motion_wait_or_three_clip_chain` | Comes out of a door: shows itself, sends its door (mode 1, the set's door) and stands at the door's place and heading; then by the door's action it climbs out ... |
| `Zombie_HideThenReturnToStandSpot` | Waits 300 frames, then hides, sends its door (mode 2, the set's door less 0x10) and moves to its standing place and heading; shows itself there and walks ... |
| `Zombie_HideThenWalkIn` | Action 5, hidden wait: stays hidden until its enemy set is ready and the set's seconds pass, then plays its walking motion four cycles and goes to action 4, ... |
| `Zombie_HideThenShowAndChoose` | Action 5, hidden wait: keeps it hidden until its enemy set is ready and the set's seconds pass, then shows it and picks its first step for its kind |
| `Zombie_HideThenGetUp` | Action 5, hidden wait: stays hidden until its enemy set is ready and the set's seconds pass, then plays its get- up motion and the one after it and goes to ... |
| `Zombie_RunMotionChain` | The zombie waits hidden for its set's delay, plays four motions in turn, sets the event flag its parameters name and goes on to its next action |
| `Zombie_HideThenWalkForAWhile` | Action 5, hidden wait: stays hidden until its enemy set is ready, waits the set's seconds, shows it walking for a number of tenths of a second its parameters ... |
| `Zombie_WalkToRoutePoint` | The zombie waits hidden until its set releases it, then walks to the route point its parameters name with one of four motions and hides again; a flag already ... |
| `Zombie_DropOnFlag` | The zombie waits hidden until its set releases it, then appears and waits for an event flag, which starts its fall; a flag already set skips all of it |
| `Zombie_DropToFloor` | The zombie waits hidden for an event flag and a delay, then drops to the floor and plays its landing motions; a flag already set skips all of it |
| `Zombie_WaitThenAttackIn` | Action 5, hidden wait: stays hidden until its enemy set is ready, waits the set's seconds, then starts its swipe (action 2, step 0xB) |

### [zombie_hide_then_burst_up_f2.c](zombie_hide_then_burst_up_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `near_target` | Whether the target is near, by two distances that are kept apart |
| `Zombie_StepHideThenBurstUp` | Hides under the floor with a glint now and then, and bursts up when a target is near |

### [zombie_hit_and_wait.c](zombie_hit_and_wait.c)

| Function | What it does |
|---|---|
| `Zombie_ReactToHit` | Reacts to a hit on an enemy that is in a hit-reaction action: reports the hit, takes its damage and picks its next reaction from its action and step |

### [zombie_hit_and_wait_f1.c](zombie_hit_and_wait_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Zombie_SetWait` | Sets an enemy's wait before its next move from its action and step: a fixed, random or difficulty-scaled number of frames (-1 when a downed fighter should not ... |

### [zombie_lie_and_walk_waits.c](zombie_lie_and_walk_waits.c)

| Function | What it does |
|---|---|
| `Zombie_LieForTenUpdates` | Plays its lying motion for ten updates, then picks what to do next |
| `Zombie_WalkRouteGoalUntilWait` | Walks the zombie toward its route goal until its wait ends, then picks what to do next; when it has a target it goes on to the next sub-step |

### [zombie_lie_downed_port_f2.c](zombie_lie_downed_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zombie_LieDowned` | Action 4, step 0: a File 1 zombie lies on the floor after it was put down |

### [zombie_lie_then_get_up_port_f2.c](zombie_lie_then_get_up_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zombie_LieThenGetUp` | Action 4 (down): lies in its waiting motion; when its own wait (timer1) runs out it gets up (action 4 step 3, Zombie_GetUpNoBlend) |

### [zombie_motion_events_f1.c](zombie_motion_events_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Zombie_PlayMotionEvents` | The zombie's frame events: sounds (steps and the like) on frames of its motions; standing in water picks the other set |

### [zombie_motion_events_f2.c](zombie_motion_events_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zombie_PlayMotionEvents` | Plays the zombie's sounds (steps and the like) on the frames of its motions, and starts its shots there; standing in water picks the other set |

### [zombie_patrol_and_hit_f1.c](zombie_patrol_and_hit_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Zombie_PatrolLoop` | Action 1, step 0xA (patrol): turns toward its route goal while it walks and picks what to do next when its wait ends or it comes to a slope |
| `Zombie_PatrolRecheck` | Action 1, step 0xA (patrol): turns toward its route goal while its patrol motion plays, then picks what to do next when it ends |
| `Zombie_GoToPointFinish` | Action 1, step 0xE: when its motion ends, picks what to do next |
| `Zombie_GoSlopePlusStart` | Action 1, step 0xF, sub-step 0: checks whether the way to its goal is blocked, picks its next point and starts one of two walking motions |
| `Zombie_GoSlopeMinusStart` | Action 1, step 0x10, sub-step 0: checks whether the way to its goal is blocked, picks its next point and starts one of two other walking motions |
| `Zombie_ApproachObstacleProbe` | Action 1, step 0x12: plays its approach motion and probes ahead: with nothing there it starts the next motion, with something there it walks five units a frame ... |
| `Zombie_ApproachObstacleFinish` | Action 1, step 0x12: when its motion ends, picks what to do next |
| `Zombie_ReturnHomeLoop` | Action 1, step 0x14: sets its home as its goal, steps its motion and turns toward it, and ends when it is there |
| `Zombie_ActAtMarkDone` | Action 1, step 0x16: when its get-up motion ends, picks what to do next |
| `Zombie_LieUntilTargetNear` | Plays its lying motion and waits for a target to come near; then, after a wait, it gets up (action 4) |
| `Zombie_LieUntilTargetNearOtherPose` | Plays its other lying motion and waits for a target to come near; then, after a wait, it gets up (action 4) |
| `Zombie_GrabAStart` | Action 2, step 0, sub-step 0: sets a wait of one second and goes on to sub-step 1 |
| `Zombie_HalfTurnGrabFace` | Action 2, step 6, sub-step 3: turns to its heading; when it touches a target it grabs it with its grab sound and starts the first or second kind of hold, and ... |
| `Zombie_TurnAttackFinish` | Action 2, step 9, sub-step 4: when its motion ends, sets one of its part flags and picks what to do next for the kind of game being played |
| `Zombie_TurnSwipeEnd` | Action 2, step 0xC, sub-step 4: when its motion ends (it plays at 1.5 times speed), sets one of its part flags and goes back to its start state |
| `Zombie_SwipeFinish` | Action 2, step 0xB, sub-step 1: when its motion ends, sets one of its part flags and picks what to do next for the kind of game being played |
| `Zombie_RecoverFromHit` | Action 3 (hit reaction): plays its recovery motion, then sends it to action 4 (down) by its health when the motion ends |
| `Zombie_ReactByHitSide` | Action 3 (hit reaction): plays the stagger motion for the side it was hit on, then the recovery motion, and sends it to action 4 (down) by its health |
| `Zombie_EndActionStep` | A step that only ends the current action (see the end-action function in zombie_state.c) |
| `Zombie_LieThenStart` | Plays its lying motion, waits for its enemy set to become active and then for its timer, then starts walking (action 1, step 0x22) |
| `Zombie_LieThenStartOtherPose` | Plays its other lying motion, waits for its enemy set to become active and then for its timer, then starts walking (action 1, step 0x23) |
| `Zombie_WaitAtDoorByStatus` | Action 7 (door): steps its motion and, by the state of its door, starts waiting or the motion for what happened |
| `Zombie_EnterDoorStepByStatus` | Action 7 (door): moves to a waiting step or a result step by the state of its door |
| `Zombie_WaitThenWalkOn` | Action 7: steps its motion and counts a wait down; when it ends, goes to step 1 and starts its walking motion |
| `Zombie_NextPhaseWhenDone` | Action 7: when its motion ends, goes on to the next sub-step and starts its idle motion |
| `Zombie_ComeInFourCycles` | Plays its walking motion four times in view of the players, then gets up (action 4, step 0xC) |
| `Zombie_ChooseWalkStepBySlope` | Picks its next step of action 1: walks up to something solid it finds 120 units ahead (step 0x12); otherwise at random idles (step 0) or walks, on a slope the ... |
| `Zombie_EnterFollowRoute` | Starts following its route without stopping (action 1, step 0x17) |
| `Zombie_ChooseStepRandomly` | Picks its first step of action 1 at random (or by its slope) and tells the other players |
| `Zombie_ChoosePatrolStepBySlope` | Picks its next step of action 1: walks up to something solid it finds 120 units ahead (step 0x12); otherwise at random idles (step 0) or walks, on a slope the ... |
| `Zombie_EnterGoToTarget` | Starts going for its target (action 1, step 4) |
| `Zombie_IsTargetInZone` | Tells whether the thing stands inside the zone rectangle the zombie selected from the room's list; a zombie with none selected accepts everything |
| `Zombie_FinishRouteToDoor` | Advances its route (marking its enemy set for kind 1), picks the first route point for the node, tells the other players a random door transition and goes to ... |

### [zombie_pick_idle_motion.c](zombie_pick_idle_motion.c)

| Function | What it does |
|---|---|
| `Enemy_PickIdleMotion` | Picks one of the idle motions at random from a short list (those that suit this zombie), or none |

### [zombie_placed_grab.c](zombie_placed_grab.c)

| Function | What it does |
|---|---|
| `FlagTest` | Returns bit n of a flag array |
| `Zombie_ChaseDirectLoop` | Action 1, step 0x13, sub-step 1: steps its motion and turns toward its target; picks what to do next when it faces the target close by or has lost its target |
| `Zombie_HopToSetPlaceLoop` | Action 2, step 7, sub-step 1: moves along its offset while its motion plays and, at frame 18, starts the next motion at its saved place |
| `Zombie_PlacedGrabHold` | Action 2, step 8: keeps the zombie at a fixed offset, turned to its heading, from its enemy set's place while its entry motion plays, then starts its next ... |
| `Zombie_HoldAtPlace` | The zombie stays at its enemy set's place plus a fixed offset until its target has answered, then tells it it is done |
| `Zombie_IdleUntilSetReleased` | Plays a motion picked at random until its enemy set may start, waits the set's seconds, then picks what to do next |
| `Zombie_SetSideSpeedFromFacing` | Sets the zombie's speed sideways, 40 units, turned by the direction it faces |
| `Zombie_TurnToDoorFacing` | Turns the zombie to the facing of its door and, when it is there, puts it on the door's spot and goes on to the next sub-step |
| `Zombie_ChooseActionKind6` | Picks the next action for kind 6 zombies: it saves its action and goes to action 1, step 0x18 or action 2, step 7, by its event flag |

### [zombie_port_f2.c](zombie_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy45_Move` |  |
| `Enemy45_Idle` |  |
| `Enemy45_WalkRoute` |  |
| `Enemy45_StandAndWatch` |  |
| `Enemy45_WalkAfterTarget` |  |
| `Enemy45_HurryAfterTarget` |  |
| `Enemy45_WalkAfterTargetBriefly` |  |
| `glide_actor_to_stored_point` |  |
| `dispatch_step_5E5ED0` |  |
| `turn_to_target_then_play_motion` |  |
| `Enemy45_AttackFirst` | Action 2, step 1 of a type 45 enemy: an attack in motion 5, contact on, turning toward its target between frames 6 and 16 (at most 0xA00, about 14 degrees, a ... |
| `Enemy45_AttackSecond` | Action 2, step 4 of a type 45 enemy: an attack in motion 8, contact on, turning toward its target between frames 6 and 16 (at most 0xA00, about 14 degrees, a ... |
| `dispatch_step_5E6640` |  |
| `bind_target_and_play_motion` |  |
| `Enemy45_HurtSecondSlot` |  |
| `dispatch_step_5E68A0` |  |
| `Zombie_DownedWait` |  |
| `Enemy45_StayDownHidden` |  |
| `Enemy45_StayHidden` |  |
| `update_item_wait_state` |  |
| `update_item_wait_state_b` |  |
| `dispatch_step_5E7790` |  |
| `dispatch_step_5E77B0` |  |
| `advance_substep_and_start_tracks` |  |
| `Enemy45_WalkToDoor` |  |
| `Enemy45_ComeOutOfDoor` |  |
| `dispatch_step_5E8AB0` |  |
| `enter_route_node_state_from_slot` |  |
| `Enemy45_GoIdle` |  |
| `Enemy45_SetStepTimers` |  |
| `Enemy45_StartHurt` |  |
| `Enemy45_MoveThroughDoor` |  |
| `Zombie_IsDeadToRespawnF2` |  |
| `Zombie_CanApproachSavedSpot` |  |
| `Enemy45_StartSlideToSavedPlace` |  |
| `aim_actor_turn_at_target` |  |
| `try_probe_turn_to_target` |  |
| `func_005EA0B0` |  |
| `func_005EA0C0` |  |
| `Zombie_MoveKind7` |  |
| `func_006762D0` |  |
| `func_006762E0` |  |
| `Zombie_Patrol` |  |
| `func_00677170` |  |
| `func_00677180` |  |
| `Zombie_ChaseNearHome` |  |
| `Zombie_SecondGrab` |  |
| `Zombie_ShowBiteEffect` |  |
| `Zombie_ThirdGrab` |  |
| `Zombie_NoLungeStep` |  |
| `func_0067B130` |  |
| `Zombie_TurnAttack` |  |
| `Zombie_Downed` |  |
| `Zombie_EndActionStep` |  |
| `func_0067FE80` |  |
| `func_0067FE90` |  |
| `Zombie_OpenDoor` |  |
| `Zombie_ComeInByDoor` |  |
| `Zombie_WalkOutOfDoor` |  |
| `Zombie_ReturnToRoom` |  |

Drafts that do not match the game yet: `Enemy45_IsStrongerHit`.

### [zombie_port2_f2.c](zombie_port2_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy45_Move` |  |
| `Enemy45_Idle` |  |
| `Enemy45_WalkRoute` |  |
| `Enemy45_StandAndWatch` |  |
| `Enemy45_WalkAfterTarget` |  |
| `Enemy45_HurryAfterTarget` |  |
| `Enemy45_WalkAfterTargetBriefly` |  |
| `glide_actor_to_stored_point` |  |
| `dispatch_step_5E5ED0` |  |
| `turn_to_target_then_play_motion` |  |
| `Enemy45_AttackFirst` |  |
| `Enemy45_AttackSecond` |  |
| `dispatch_step_5E6640` |  |
| `Zombie_TurnAndRecoil` |  |
| `Enemy45_HurtSecondSlot` |  |
| `dispatch_step_5E68A0` |  |
| `Zombie_DownedWait` |  |
| `Enemy45_StayDownHidden` |  |
| `Enemy45_StayHidden` |  |
| `Zombie_WaitToComeOutOfDoor` |  |
| `Zombie_WaitThenAppearB` |  |
| `dispatch_step_5E7790` |  |
| `dispatch_step_5E77B0` |  |
| `advance_substep_and_start_tracks` |  |
| `Enemy45_WalkToDoor` |  |
| `Enemy45_ComeOutOfDoor` |  |
| `dispatch_step_5E8AB0` |  |
| `Zombie_ReturnThroughDoor` |  |
| `Enemy45_GoIdle` |  |
| `Enemy45_SetStepTimers` |  |
| `Enemy45_StartHurt` |  |
| `Enemy45_MoveThroughDoor` |  |
| `Enemy45_IsStrongerHit` | 1 when a type 45 enemy is in its light-hit reaction (action 3, step 0) and the new hit is harder than light (hitStrength 1 or 2); else 0 |
| `Zombie_IsDeadToRespawnF2` |  |
| `Zombie_CanApproachSavedSpot` |  |
| `Enemy45_StartSlideToSavedPlace` |  |
| `Zombie_UpdateHeadLook` |  |
| `try_probe_turn_to_target` |  |
| `func_005EA0B0` |  |
| `func_005EA0C0` |  |
| `Zombie_MoveKind7` |  |
| `func_006762D0` |  |
| `func_006762E0` |  |
| `Zombie_Patrol` |  |
| `func_00677170` |  |
| `func_00677180` |  |
| `Zombie_ChaseNearHome` |  |
| `Zombie_SecondGrab` |  |
| `Zombie_ShowBiteEffect` |  |
| `Zombie_ThirdGrab` |  |
| `Zombie_NoLungeStep` |  |
| `func_0067B130` |  |
| `Zombie_TurnAttack` |  |
| `Zombie_Downed` |  |
| `Zombie_EndActionStep` |  |
| `func_0067FE80` |  |
| `func_0067FE90` |  |
| `Zombie_OpenDoor` |  |
| `Zombie_ComeInByDoor` |  |
| `Zombie_WalkOutOfDoor` |  |
| `Zombie_ReturnToRoom` |  |

### [zombie_probe_ahead_f2.c](zombie_probe_ahead_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zombie_ProbeAhead` | Walks on and looks for a door before it |

### [zombie_route_door_and_head_f2.c](zombie_route_door_and_head_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Angle_FromRadians` | An angle in radians as one of 65,536 parts of a turn |
| `Zombie_TurnHeadBy` | Turns the head by the angles in `turn`, no more than 67 degrees and sideways by 5.6 degrees a frame, on top of its motion |

### [zombie_route_starts_f1.c](zombie_route_starts_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Zombie_PatrolStart` | Action 1, step 0xA, sub-step 0: picks its next motion from a table and starts it |
| `Zombie_ApproachObstacleStart` | Action 1, step 0x12, sub-step 0: probes ahead; when it finds something solid it records that spot as its goal and turns toward it, otherwise it picks what to ... |
| `Zombie_WalkToMarkStart` | Takes the next point of the zombie's route table as its goal, checks the path and starts the walking motion |
| `Zombie_WaitAtDoor` | Action 7, waiting at a door: runs its motion and, by what the door is doing, starts the matching reaction |
| `Zombie_WalkOutOfDoorStart` | Action 7: shows the zombie at its saved place and starts the walking motion for its slope |
| `Zombie_ReturnToRoomStart` | Hides the zombie, puts its colour back to opaque white, and after 10 frames starts action 7, step 6 |

### [zombie_set_wait_f2.c](zombie_set_wait_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zombie_SetWait` | Sets how long the zombie stays in its step, by its action |

### [zombie_slope_and_door_f1.c](zombie_slope_and_door_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Zombie_GoSlopePlusLoop` | Action 1, step 0xF: steps its motion and turns toward its destination until it faces it |
| `Zombie_GoSlopeMinusLoop` | Action 1, step 0x10: steps its motion and turns toward its destination the other way until it faces it |
| `Zombie_GoAroundObstacleStart` | Action 1, step 0x11, sub-step 0: checks whether the straight way to its destination is blocked; if it is, it picks the next point on the way round, then starts ... |
| `Zombie_LieDowned` | Action 4, lying down: starts the motion, counts its timers down (starting action 4 again once the room's owner allows it) and, at step 3, refills its health ... |
| `Zombie_ComeInDoorStart` | Action 7: places the zombie at its saved place (plus a random sideways offset), then picks its step from the door request waiting for it |
| `Zombie_ChooseDoorStep` | Action 7 (door): tests the zone 70 units ahead of it and picks its next step from the door request found there (or from the door's state when none is), then ... |
| `Zombie_ComeInLinkedDoorStart` | Action 7: like Zombie_ComeInDoorStart for a linked door: first resolves where the door leads and, for the first kind of link, tests a zone 60 units ahead of ... |

### [zombie_start_at_door_f2.c](zombie_start_at_door_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zombie_StartAtDoor` | Lets a zombie come in by the door of its set, and picks the step that opens it, breaks it or walks through |

### [zombie_state.c](zombie_state.c)

| Function | What it does |
|---|---|
| `Enemy_EnterState` | Enters action `act`, step `step`: keeps the old action as the previous one, clears its sub-steps and tells the other players |
| `Zombie_StartWander` | Starts wandering: when the zombie is not run by this console it goes to its idle step for its kind and sets its wait; otherwise it runs the start function of ... |
| `Enemy_EndAction` | Ends the current action: when the zombie is not run by this console it waits (a grab pose for kind 6, lying and waiting for kind 9, else idling); otherwise it ... |
| `Enemy_TurnYawLimited` | Turns the zombie toward a heading by at most one step; returns 1 when it has reached the heading, else 0 |
| `Zombie_RunScriptCommand` | Kind 1 (scripted zombies): runs the next command of its script, trying again until one is accepted and counting the tries |
| `Zombie_SetMotionBlend` | Starts a motion, blending into it by the mode chosen; the same motion just runs on |
| `Enemy_ClearAndSendEvent` |  |
| `Zombie_HasFinishedActionFourMotion` | Tells whether the zombie is in its down action (action 4) and has played its motion past frame 90 |
| `Enemy_HasNoHealthAndSetFlagged` | Tells whether the zombie is out of health and its enemy set's status is 1: used to tell a zombie that dies lying down from one that gets up |
| `Enemy_ResetColour` | Puts the enemy's colour back to opaque white (all four colour bytes 255) |
| `Enemy_SaveStateAndEndAction` | Like the function above that ends an action, but keeps the zombie's old action first so it can come back to it |
| `Zombie_ChooseActionByTargetHeight` | The zombie starts the action that suits where its target is (higher, level or lower) when the target is in range, and returns 1 when it started one |
| `Zombie_CanChaseTarget` | Tells whether the zombie can go for its target: it has been interested for long enough, it is not idle or attacking, the target is not more than 100 units ... |
| `Enemy_TurnTowardPoint` | Turns the zombie toward a point by at most one step; returns 1 when it faces it |
| `Enemy_SetEventCode` | Sets the code that tells the other players which event just happened to this zombie (0 only for ours, by kind), unless events are switched off |
| `IdS32` |  |
| `Zombie_CanAttackTarget` | Returns 1 when the actor has a target no more than a hundred units above it, without any of the flags 0x8DC8 and with a score (0xC00) of at least 4000, and is ... |
| `f2_func_00687AD0` | Returns 1 when the zombie may attack its target and has started the action that suits where the target is; otherwise 0 |
| `Zombie_SetMotionFromFrame` | Starts a motion at a chosen frame, or lets it run on if it is already playing |
| `Zombie_SetMotion` | Starts a motion without blending into it, from a set frame for some of them; ticks the one it is in |
| `Zombie_EnterHitReaction` | Starts the hit reaction (action 3) at the step that suits its kind: step 6 for kind 6, 8 for kind 9, otherwise by how hard it was hit |
| `Zombie_ChooseAfterGetUp` | Picks what a zombie does after getting up: ends its action when the target test says so, otherwise it idles (lying and waiting for kind 9) |
| `Zombie_DecayPushes` | Brings both of the zombie's pushes back toward zero, 200 a frame, in the direction the slope sets |
| `Zombie_IsInHitStep` | Tells whether the zombie is in a hit reaction step (action 3, step 2, 3, 4, 6 or 8) |
| `Zombie_IsNotInHitOrDownStep` | Tells whether the zombie is in none of the hit reaction steps (action 3, step 2, 3, 4, 6, 8) and none of the down steps (action 4, step 0, 2, 7 to 11) |

### [zombie_steps.c](zombie_steps.c)

| Function | What it does |
|---|---|
| `Zombie_PauseStart` | Action 1, step 6, sub-step 0: starts a motion (picking it again unless its last step was 6) and a one-second wait |
| `Zombie_ReachForTargetLoop` | Action 1, step 9, sub-step 1: turns toward its target and, when the target is close, grabs at it (action 2, step 5) |
| `Zombie_HoldPoseStart` | Action 1, step 0xB, sub-step 0: goes on to the next sub-step, sets its wait to its enemy set's seconds and plays the motion its action argument names |
| `Zombie_HoldPoseLoop` | Action 1, step 0xB, sub-step 1: steps its motion and counts its wait down, then picks what to do next; goes on to sub-step 2 when a target is within 300 units |
| `Zombie_LieStillStart` | Action 1, step 0xC, sub-step 0: goes on to the next sub-step, sets a wait of 30 frames for each unit of its parameter and starts its lying motion at a random ... |
| `Zombie_GoToPointStart` | Action 1, step 0xE, sub-step 0: checks whether the way to its goal is blocked, picks its next point and starts walking |
| `Zombie_ReturnHomeStart` | Action 1, step 0x14, sub-step 0: takes the home point of its enemy set as its goal and starts walking |
| `Zombie_FollowRouteLoop` | Action 1, step 0x17, sub-step 1: heads for the current point of its route, turning toward it |
| `Zombie_StandAtPlacementStart` | Action 1, step 0x18, sub-step 0: shows the zombie where its enemy set places it and starts its idle motion |
| `Zombie_StandAtPlacementWait` | Action 1, step 0x18, sub-step 1: steps its motion and counts its wait down; at zero it goes on to its attack (action 2, step 7) when a target is within 230 ... |
| `Zombie_LieWaitStart` | Action 1, step 0x19, sub-step 0: goes on to the next sub-step and starts its lying motion |
| `Zombie_LieWaitLoop` | Action 1, step 0x19, sub-step 1: steps its motion and counts its wait down at each loop of it, then goes on when the wait runs out |
| `Zombie_LieWaitRecheck` | Action 1, step 0x19, sub-step 2: counts its wait down and, when it ends, picks what to do next or goes back to the previous sub-step |
| `Zombie_SlowRouteWalkStart` | Action 1, step 0x1A, sub-step 0: goes on to the next sub-step, starts walking and heads for the current point of its route |
| `Zombie_SlowRouteWalkLoop` | Action 1, step 0x1A, sub-step 1: steps its motion while turning slowly toward its route goal, then picks what to do next when its wait ends |
| `Zombie_GoToTargetNodeStart` | Action 1, step 0x1D, sub-step 0: makes the route node nearest its target its goal and starts its motion, or picks what to do next when it has no target |
| `Zombie_GoToTargetNodeFinish` | Action 1, step 0x1D: when its motion ends, picks what to do next |
| `Zombie_IdleThenHalfTurnGrab` | Starts its idle motion, then starts the half-turn grab (action 2, step 6) once its flag is set |
| `Zombie_LieForAWhileCountdown` | Action 1, step 0x24, sub-step 1: steps its motion and counts its wait down, then goes on |
| `Zombie_WaitWhileHolding` | Action 2 (grab): waits while it holds its target; when the target breaks free the zombie loses 10 health (but never its last), and when its wait runs out it ... |
| `Zombie_TurnGrabStart` | Action 2, step 3, sub-step 0: goes on to the next sub-step, starts its turning motion and remembers its facing |
| `Zombie_TurnGrabTurn` | Action 2, step 3: turns toward the heading it noted in fixed steps and, when it is there, goes on to the next sub-step |
| `Zombie_TurnGrabEnd` | Action 2, step 3: steps its motion at a speed that depends on the zombie and, when it ends, picks what to do next |
| `Zombie_HalfTurnGrabStart` | Action 2, step 6, sub-step 0: starts one of two turning motions, by whether its target is behind it |
| `Zombie_HopToSetPlaceStart` | Action 2, step 7, sub-step 0: starts its approach to the place of its enemy set: arms a six second timer, raises its event flag if it is still down and sets ... |
| `Zombie_DropStart` | Action 2, step 0xA, sub-step 0: starts a fall: goes on to the next sub-step with a downward speed of 12, plays its motion from frame 50 and shows the landing ... |
| `Zombie_FallToFloor` | Action 2, step 0xA, sub-step 1: falls with its motion held, gaining 4.5 of speed each frame up to 300; when it reaches the floor it goes on to the next sub-step |
| `Zombie_LandThenGetUp` | Action 2, step 0xA, sub-step 2: stops falling and steps its motion; when it ends it gets up (action 4, step 3) |
| `Zombie_MarkSetAndRunStep` | Marks its enemy set as in trouble (one status bit) and runs the function of its current sub-step |
| `Zombie_Flinch` | Action 3 (hit reaction), step 0: binds the zombie's cached target and plays the motion its action argument names, then picks what to do next when the motion ... |
| `Zombie_PlayFallBySide` | Action 3 (hit reaction): binds the zombie's cached target and plays the fall motion for the side it was hit on, then picks what to do next |
| `Zombie_StartDownMotion` | Action 3: sets its recovery flags, plays its first falling motion, then goes down (action 4, step 8) |
| `Zombie_StartDownMotionLate` | Action 3: plays its second falling motion from frame 46, then goes down (action 4, step 9) |
| `Zombie_GetUpPoseA` | Action 4, step 0xD: gets up from its first lying pose: plays the motion, marks its enemy set ready to respawn and goes back to idling when the motion ends |
| `Zombie_GetUpPoseB` | Action 4: gets up from its second lying pose: plays the motion, marks its enemy set ready to respawn and goes back to idling when the motion ends |
| `Zombie_GetUpPoseC` | Action 4: gets up from its third lying pose: plays the motion, marks its enemy set ready to respawn and goes back to idling when the motion ends |
| `Zombie_GetUpPoseD` | Action 4: gets up from the pose its parameter names: plays the motion, marks its enemy set ready to respawn and goes back to idling when the motion ends |
| `Zombie_HideAndPlayWaitMotion` | Hides the zombie, moves it to sub-step 2 and starts its waiting motion |
| `Zombie_WaitForSetThenGetUp` | Waits in its lying motion until its enemy set may start, then, after the set's seconds, gets up (action 4, step 0xC) |
| `Zombie_WaitForSetThenDown` | Waits in its other lying motion until its enemy set may start, then, after the set's seconds, starts action 4, step 1 |
| `Zombie_WaitForSetThenDownVariant` | Waits in one of two lying motions (its parameter picks) until its enemy set may start, then, after the set's seconds, starts action 4, step 6 |
| `Zombie_WaitForSetThenWalk` | Waits in its other lying motion until its enemy set may start, then, after the set's seconds, goes to action 1, step 9; it also tells the other players |
| `Zombie_WaitForSetThenReach` | Starts its lying motion and goes straight to lying in wait (action 1, step 0x1E); its later sub-steps wait for its enemy set and the set's seconds, then start ... |
| `Zombie_EnterHoldPose` | Starts holding a pose (action 1, step 0xB): sets its movement flags and tells the other players |
| `Zombie_ShowAndWalk` | Shows the zombie, starts its walking motion and then holds it |
| `Zombie_WaitThenDropIn` | Action 5, waiting step of a zombie that drops in: stays hidden until its enemy set may start, waits the set's seconds, then shows it dropping (action 2, step ... |
| `Zombie_StandThenStart` | Action 5, waiting step of a zombie that stands in view: plays its idle motion until its enemy set may start, waits the set's seconds, then starts action 1, ... |
| `Zombie_GoThroughDoor` | Runs the function of its current sub-step while the zombie goes through a door |
| `Zombie_GoThroughDoorStart` | Sub-step 0 of going through a door: goes on to the next sub-step, sets a flag, starts a motion and clears a state byte |
| `Zombie_StartSidestepWhenDone` | Action 7: when its motion ends, starts its next motion and sets its sideways speed |
| `Zombie_IdleWhenDone` | Action 7: steps its motion and, when it ends, goes on to the next sub-step and starts its idle motion |
| `Zombie_HideWhenTimerEnds` | Steps its motion and hides the zombie when its countdown runs out |
| `Zombie_WaitThenFollowRoute` | Steps its motion and, when a countdown ends, starts walking its route (action 1, step 1) |
| `Zombie_StartTimedMotion` | Action 7: goes on to the next sub-step, clears its stop flag and starts a motion with a wait |
| `Zombie_ChooseLieOrSlowWalk` | Picks at random between lying and waiting (action 1, step 0x19) and walking its route slowly (step 0x1A), and tells the other players |
| `Zombie_RandomiseChaseWait` | Action 1, step 0xD, sub-step 0: gives a zombie that has a target a random wait of 0 to 7 |
| `Zombie_PickRandomMotion` | Picks one motion at random from a short list, or none |
| `Zombie_IsHitStrongerThanStage` | Tells whether the zombie is answering a hit (action 3, step 0 or 1) that is stronger than the number given |
| `Zombie_IsInDownedStep` | Tells whether the zombie is in a down step (action 4, step 0, 2, 0xA or 0xB) |

### [zombie_tilt_body_to_floor_f2.c](zombie_tilt_body_to_floor_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `part_floor` | The place of a bone, on the floor under it |
| `Zombie_TiltBodyToFloor` | Tilts the upper and the lower half of a lying zombie to the floor under them, at once or a step at a time |

### [zombie_timed_entrances_f1.c](zombie_timed_entrances_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Zombie_HideThenWalkAndGetUp` | Action 5, timed entrance: it stays hidden until its enemy set is ready and takes that set's delay; then it shows itself and walks for a time its parameters ... |
| `EvFlagIsSet` |  |
| `Zombie_StandThenRaiseFlag` | Action 5, entrance with an event flag: the zombie stands in view (or skips ahead when its event flag is already set), waits for its enemy set, counts the set's ... |

### [zombie_walk_and_grab_f1.c](zombie_walk_and_grab_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Zombie_ReadScriptCommand` | Kind 1 (scripted zombies): reads the next command of its script and the command's one to four values |
| `Zombie_WalkSlopePlusLoop` | Action 1, step 2, sub-step 1: walks on a slope and goes back to idling when its wait, counted in loops of the motion, runs out or it leaves the slope; when it ... |
| `Zombie_WalkSlopeMinusLoop` | Action 1, step 3, sub-step 1: walks on a slope the other way and goes back to idling when its wait, counted in loops of the motion, runs out or it leaves the ... |
| `Zombie_ChaseSlopePlusStart` | Action 1, step 7, sub-step 0: starts chasing on a slope with the fast walking motion when it moves fast, else the normal one |
| `Zombie_ChaseSlopePlusLoop` | Action 1, step 7, sub-step 1: turns towards its target as it goes, half as fast unless it moves fast, until its wait runs out or it is no longer on the slope; ... |
| `Zombie_ChaseSlopeMinusStart` | Action 1, step 8, sub-step 0: starts chasing on a slope the other way, in the fast walking motion when it moves fast, else the normal one |
| `Zombie_ChaseSlopeMinusLoop` | Action 1, step 8, sub-step 1: turns towards its target as it goes, half as fast unless it moves fast, until its wait runs out or it is no longer on the slope; ... |
| `Zombie_PatrolEntry` | Action 1, step 0xA, sub-step 1: turns to the next point of its route while its first motion plays, then starts the motion picked for it; on a slope it starts ... |
| `Zombie_ChaseAroundStart` | Action 1, step 0xD, sub-step 0: starts the chase: for its target, or for a route point when a wall blocks the way |
| `Zombie_ChaseAroundLoop` | Action 1, step 0xD, sub-step 4: chases, slowing to normal speed, and attacks its target when it can; picks what to do next when its wait runs out or it comes ... |
| `Zombie_ActAtMarkNext` | Action 1, step 0x16, sub-step 2: when its motion ends, starts the next one |
| `Zombie_ActAtMarkCycles` | Action 1, step 0x16, sub-step 3: plays its motion as many times as it has to, then starts the get-up motion |
| `Zombie_LieAfterGrabStart` | Action 1, step 0x1C, sub-step 0: starts lying in its waiting motion |
| `Zombie_GoToTargetNodeLoop` | Action 1, step 0x1D, sub-step 2: steps to its route point and starts the next motion when this one ends; picks what to do next when its target is gone |
| `Zombie_LieForAWhileStart` | Action 1, step 0x24, sub-step 0: starts lying in its waiting motion |
| `Zombie_SlideBackToSavedPlace` | Action 1, step 0x25: slides back to the place it was saved at over 20 frames (position and heading in equal parts), in the walk motion, or the turning one when ... |
| `Zombie_RunGrab` | Action 2 (grab): runs the function of its current step, which needs a target except for step 11 |
| `Zombie_GrabA` | Action 2, step 0 (first kind of hold): runs the function of its current sub-step, or picks another action when its target gets free during sub-steps 2 to 5 |
| `Zombie_GrabAStartBites` | Action 2, step 0, sub-step 4: when its motion ends, starts the biting motion, four times over |
| `Zombie_GrabABite` | Action 2, step 0, sub-step 6: plays its biting motion to the end; at its mark the zombie itself loses 500 health (never its last; why a bite costs the zombie ... |
| `Zombie_GrabAFollowTarget` | Action 2, step 0, sub-step 7: stays at a fixed place beside its target and, when its motion ends, goes on to sub- step 6 |
| `Zombie_GrabB` | Action 2, step 1 (second kind of hold): runs the function of its current sub-step, or picks another action when its target gets free during sub-steps 2 to 5 |
| `Zombie_GrabBStart` | Action 2, step 1, sub-step 0: sets a wait of one second |
| `Zombie_GrabBStartBites` | Action 2, step 1, sub-step 4: when its motion ends, starts the biting motion, four times over |
| `Zombie_GrabBBite` | Action 2, step 1, sub-step 6: plays its biting motion to the end; at its mark the zombie itself loses 500 health (never its last; why a bite costs the zombie ... |
| `Zombie_GrabBFollowTarget` | Action 2, step 1, sub-step 7: stays at a fixed place beside its target and, when its motion ends, goes on to sub- step 6 |
| `Zombie_GrabC` | Action 2, step 2 (third kind of hold): runs the function of its current sub-step, or goes to action 1, step 0x1C when its target gets free during sub-steps 2 ... |
| `Zombie_GrabCStart` | Action 2, step 2, sub-step 0: sets a wait of one second |
| `Zombie_GrabCStartBites` | Action 2, step 2, sub-step 2: when its motion ends, starts its biting motion, four times over |
| `Zombie_GrabCFinish` | Action 2, step 2, sub-steps 4 and 5: lets go of its movement flag and, when its motion ends, goes on to idling in action 1, step 0x24 |
| `Zombie_LungeStart` | Action 2, step 4, sub-step 0: starts the lunge motion, ready to grab whoever it touches |
| `Zombie_LungeGrab` | Action 2, step 4, sub-step 1: grabs whoever it touches (first or second kind of hold) with its grab sound, or picks another action when its motion ends |
| `Zombie_ReachGrabCatch` | Action 2, step 5, sub-step 1: grabs whoever it touches (third kind of hold) with its grab sound, or picks what to do next when its motion ends |
| `Zombie_HalfTurnGrabTurn` | Action 2, step 6, sub-step 1: when its motion ends, turns it half round and starts the next motion |
| `Zombie_HalfTurnGrabLunge` | Action 2, step 6, sub-step 2: from frame 12 of its turning motion, starts the lunge motion |
| `Zombie_HalfTurnGrabCatch` | Action 2, step 6, sub-step 4: grabs whoever it touches (first or second kind of hold) with its grab sound, or picks another action when its motion ends |
| `Zombie_PlacedGrab` | Action 2, step 8 (grab by a zombie placed beside its target): runs the function of its current sub-step, or goes to step 7 when its target gets free during ... |
| `Zombie_PlacedGrabStart` | Action 2, step 8, sub-step 0: sets a wait of one second |
| `Zombie_PlacedGrabEnd` | Action 2, step 8, sub-step 4: when its motion ends, lets its target go with its answer set to 2 and hides (action 5, step 0x11), telling the others |
| `Zombie_TurnAttackTurn` | Action 2, step 9, sub-step 1: when its motion ends, turns it half round and starts the next motion |
| `Zombie_TurnAttackStrike` | Action 2, step 9, sub-step 2: from frame 12 of its turning motion, starts its attack motion |
| `Zombie_TurnAttackFace` | Action 2, step 9, sub-step 3: turns to the heading it noted while its attack motion plays |
| `Zombie_TurnSwipeTurn` | Action 2, step 0xC, sub-step 1: when its motion ends, turns it half round and starts the next motion |
| `Zombie_TurnSwipeStrike` | Action 2, step 0xC, sub-step 2: from frame 12 of its turning motion, starts its swipe motion |
| `Zombie_TurnSwipeFace` | Action 2, step 0xC, sub-step 3: turns to the heading it noted while its swipe motion plays at 1.5 times its speed |
| `Zombie_PlayHitMotion` | Action 3 (hit reaction), step 5: plays its hit motion, then picks what to do next |
| `Zombie_GetUpNoBlend` | Action 4 (down), step 3: gets up in its get-up motion, without blending, and goes back to idling (action 1, step 0); on a slope the pushes on it fade from ... |
| `Zombie_RespawnAtRoomPoint` | Action 4, steps 0xA and 0xB, sub-step 3: stays hidden until its enemy set is ready to respawn; then, if the room has a respawn point for it, it goes there with ... |
| `Zombie_GetUpBlend` | Action 4, step 0xC: gets up in its get-up motion, blending into it, and goes back to idling (action 1, step 0); on a slope the pushes on it fade from frame 50 |
| `Zombie_WaitHiddenThenLieStill` | Action 5, step 0x1A: hidden until its enemy set may start; then it lies in its lying motion, from a random frame, for that set's delay and goes on lying ... |
| `Zombie_LeaveByDoor` | Action 7 (door), step 0, sub-step 3: after a wait, goes through the door into the next room; with no door switch it starts step 2, and a switch of kind 0 makes ... |
| `Zombie_OpenDoorAfterWait` | Action 7, step 0, sub-step 5: after a wait, starts its walking motion and sets the door going |
| `Zombie_ProbeZoneAhead` | Action 7, step 1, sub-step 2: looks 60 units ahead for a zone of kind 1: for one of type 7 it starts a walking motion chosen by the slope, for two seconds; for ... |
| `Zombie_ClearDoorwayStart` | Action 7, step 3, sub-step 0: starts its idle motion |
| `Zombie_ProbeBlockedZoneAhead` | Action 7, step 3, sub-step 1: looks 60 units ahead for a zone of kind 4: one of type 1 to 7 makes it start step 0; with none it picks what to do next |
| `Zombie_WaitForDoorSwitch` | Action 7, steps 4 and 6, sub-step 7: waits for the switch of its enemy set: in state 1 or 6 it shows its shadow and goes back to sub-step 1 with a wait from a ... |
| `Zombie_ChooseIdleStep` | Kind 5 zombies: picks how to idle: walk its route (step 1) when it is in its zone, else patrol (step 0xA) |
| `Zombie_ChooseGoToTargetStep` | Picks the step of action 1 for going to its target: a slope step on a slope, else the plain walk (step 4) |
| `Zombie_PickFlinchMotion` | Action 3, step 0: picks one of the hit motions at random, from one of two lists by where the hit landed |
| `Zombie_PickStagger` | Picks one of the motions for a hit that knocks it down, at random from one of two lists by where the hit landed: action 3 step 4, or action 1 step 0 when none ... |

Made by `tools/signs.py`.
