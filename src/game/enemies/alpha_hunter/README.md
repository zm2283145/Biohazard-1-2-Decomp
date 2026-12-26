# Alpha hunter

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **alpha hunter**

**This folder:** The alpha hunter, MA-124 (enemy type 22): turning to aim at a player, its attacks, and the wait before it appears.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [action_data_f2.c](action_data_f2.c)

**File 2 only.**

### [aim_joints.c](aim_joints.c)

| Function | What it does |
|---|---|
| `AlphaHunter_StepAimJoints` | Clamps target aim angles to +-0x2FFF, steps D_0023BEC0's joint angles over framesLeft ticks, adds joint 22's animated Euler angles, and multiplies by the ... |

### [alpha_hunter.c](alpha_hunter.c)

| Function | What it does |
|---|---|
| `AlphaHunter_IdleWatchForTarget` | Idles until its wait ends; when a target comes into range it waits a random reaction time and then goes for it if it is still there |
| `AlphaHunter_BackAwayStep` | Walks backward five units a frame while turning to face the target |
| `AlphaHunter_TurnInPlaceStep` | Stands for 30 frames, turns half round with motion 0x1C and starts over |
| `AlphaHunter_RunTurnAction` | Action 2 (turn): runs the current step |
| `AlphaHunter_TurnAroundStep0` | Turns toward the target: a large turn plays motion 0x1C first, then the hunter turns at most 0x800 a frame, plays motion 0x12 and moves to action 1, step 2 |
| `AlphaHunter_RunHurtAction` | Action 3 (hurt): marks its enemy set as hit and runs the current step |
| `AlphaHunter_Flinch` | Plays motion 9, or one of motions 6 to 8 at random, then goes for a target in range or goes back to idling or roaming |
| `AlphaHunter_FallAfterHit` | Plays reaction motion 0xC or 0xD, then moves the actor to action 4 with a step picked by its health and posture |
| `AlphaHunter_FallAfterStrongHit` | Plays reaction motion 0x1E or 0x1D, then moves the actor to action 4 with a step picked by its set record and posture |
| `AlphaHunter_RunDownAction` | Action 4 (down): runs the current step |
| `AlphaHunter_LieDownPosture2` | Holds the first frame of motion 0xF until the actor's gEnemySetTimer entry is 0xFF, then restores its health from its set record and moves it to action 4, ... |
| `AlphaHunter_LieDownPosture1` | Holds the first frame of motion 0xE until the actor's gEnemySetTimer entry is 0xFF, then restores its health from its set record and moves it to action 4, ... |
| `AlphaHunter_RunHiddenAction` | Action 5 (hidden): runs the current step |
| `AlphaHunter_Hide` | Hides the alpha hunter: invisible, off the floor, and unhittable |
| `AlphaHunter_RunEntranceAction` | Action 7 (entrance): runs the current step |
| `AlphaHunter_RunResetAction` | Action 10 (reset): runs the current step |
| `AlphaHunter_StepDoor` | Action 7, step 0: places the alpha hunter at its room door, plays the door-opening or waiting motion for that door kind, and enters idle or roam once inside |

### [alpha_hunter_f2.c](alpha_hunter_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_Roam` | Roaming step handler: step 0 starts motion 1 and picks a route goal |
| `AlphaHunter_StandAndAimF2` | File 2's copy of AlphaHunter_StandAndAim: stands and aims at its target, and picks its next action when its timer runs out |
| `AlphaHunter_GlideToSentPose` | Glides the actor to a stored point over 20 steps with a motion, then restores the action bytes saved in the actor |
| `AlphaHunter_RunTurnActionF2` | Action 2 (turn), File 2: sets the unknown state byte to 1 (unknowns.tsv) and runs the current step |
| `AlphaHunter_TurnAroundStep0F2` | Turn-and-play action: step 0 picks the heading to the target and starts motion 0x12, step 1 turns toward it between frames 6 and 15, step 2 waits for the ... |
| `AlphaHunter_TurnAroundStep1` | Step handler that turns during motion 0x13: step 0 picks the heading (measured to the target when a mode byte of it is 2, otherwise from the stored bearing) ... |
| `AlphaHunter_TurnAroundStep2F2` | The same turning handler with motion 0x14, turning between frames 154 and 172 |
| `AlphaHunter_TurnAroundStep3` | The same turning handler with motion 0x15, turning between frames 28 and 68; at the end it starts motion 0, turns the actor by another 0x5000 and picks its ... |
| `AlphaHunter_TurnAroundStep5` | The same turning handler with motion 0x1F, turning between frames 20 and 36 |
| `AlphaHunter_RunHurtActionF2` | Marks its enemy set as hit, clears the state byte and runs the current step |
| `AlphaHunter_FlinchF2` | Plays motion 9 when a flag is set, else one of motions 6 to 8 at random; when it ends, picks the next action, or idles or roams when it has no target |
| `AlphaHunter_KnockedDownF2` | Step handler: step 0 starts motion 0x1D; step 1 does a per-frame check after frame 100 while its aiming is on and starts motion 0x22 when the animation ends; ... |
| `AlphaHunter_GetUpPosture2F2` | Step handler: step 0 sets its posture to 2, switches off its set's timer in gEnemySetTimer and starts motion 0xF, then 0x10 over it; step 1 returns to action 1 ... |
| `AlphaHunter_LieDownPosture1F2` | Lying step with posture 1: step 0 plays motion 0xE; step 1 holds it until the enemy set's timer reads 0xFF, then refills its health from the set's maximum and ... |
| `AlphaHunter_GetUpPosture1F2` | The same step handler with posture 1 and motions 0xE and 0x11 |
| `AlphaHunter_RunHiddenActionF2` | Clears the state byte and runs the current step |
| `AlphaHunter_HideF2` | Hides the actor and sets its flags |
| `AlphaHunter_WaitForSetThenIdle` | Waiting action with four steps: starts motion 0x20, waits for the flag of its enemy set, counts down the set's delay in seconds, then plays out the animation ... |
| `AlphaHunter_RunResetActionF2` | Action 10 (reset): clears the actor's state byte (what it records is unknown, see unknowns.tsv) and runs the current step |
| `AlphaHunter_ResetStep` | One-shot entry state: hides the actor, copies three bytes of its enemy set into its own fields, restarts its motion, looks up its route node and switches to ... |
| `AlphaHunter_SetMotion` | Starts motion `motion` with a 10 frame blend (none when going from action 5 step 5 to motion 4) unless it is already the actor's motion, in which case it only ... |
| `AlphaHunter_InitF2` | Sets the alpha hunter up in File 2: as File 1's AlphaHunter_Init, but it starts off the floor and settles on it only when it starts idling, sets two more bytes ... |
| `AlphaHunter_LieDownPosture2F2` | Lying step with posture 2: step 0 plays motion 0xF; step 1 holds it until the enemy set's timer reads 0xFF, then refills its health from the set's maximum and ... |

### [alpha_hunter_2.c](alpha_hunter_2.c)

| Function | What it does |
|---|---|
| `BitSet` | Whether flag `bit` of a word is set |
| `AlphaHunter_Roam` | Action 1, step 1 |
| `AlphaHunter_ChaseTarget` | Action 1, step 3 |
| `AlphaHunter_HopForward` | Action 1, step 6 |
| `AlphaHunter_TurnAroundStep1` | Action 2, step 1 |
| `AlphaHunter_TurnAroundStep3` | Action 2, step 3 |
| `AlphaHunter_TurnAroundStep5` | Action 2, step 5 |
| `AlphaHunter_RecoverFromHit` | Action 3, step 2 |
| `AlphaHunter_HopFromHit` | Step 3 of the hurt action: turns to face whoever hit it (partner), or away from them when the hit landed behind (hitWhere), and hops away from them at 5 units ... |
| `AlphaHunter_HopFromHitThenKnockDown` | Step 7 of the hurt action: the same hop, kept from being hit again (enemyFlags bit 0), ending in step 5 of the hurt action (AlphaHunter_KnockedDown) |
| `AlphaHunter_FadeOutAndRelocate` | Action 4, step 4 |
| `AlphaHunter_WaitForEventFlag` | Action 10, step 3 |

### [alpha_hunter_approach.c](alpha_hunter_approach.c)

| Function | What it does |
|---|---|
| `AlphaHunter_ApproachTarget` | Action 1, step 4 |
| `AlphaHunter_AppearAfterDelay` | Action 10, step 2 |

### [alpha_hunter_choose_action_f2.c](alpha_hunter_choose_action_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_ChooseNextAction` | Picks the next action when the character has a target: an idle or roaming step while its score for the target is below 250, else a new target step |

### [alpha_hunter_choose_and_aim.c](alpha_hunter_choose_and_aim.c)

| Function | What it does |
|---|---|
| `AlphaHunter_StartIdleOrRoam` | Starts action 1 at step 1 (roam) or, one time in four, step 0 (idle), and tells the other players |
| `AlphaHunter_ChooseNextAction` | With a target: idles or roams when its interest in the target is under 250; else, unless something else starts first, goes for it (action 1, step 3) |
| `AlphaHunter_ChangeMotion` | Starts motion: blend 10 (0 when idle, 5 for action 1) per game frame; the same motion just runs on |
| `AlphaHunter_ChangeAction` | Starts action act at step, keeps the old pair and tells the other players (event 0x20 for action 10, else 1) |
| `AlphaHunter_ChangeMotionNoBlend` | Starts motion with no blend; the same motion just runs on |
| `AlphaHunter_ClearAim` | Clears the work block: not running, and all its angles 0 |
| `AlphaHunter_AimBodyAtTarget` | Aims t's work block at its target when it has one near (under 2000) and ahead (within 0x6000), else straight; starts the aiming (state 8) when it is not running |
| `AlphaHunter_TurnTowardPoint` | Turns t toward the point `to` by at most step |
| `AlphaHunter_StartChase` | Goes for its target: action 1, step 3 |
| `AlphaHunter_StartStrongHurt` | Starts action 3 for a strong hit: step 7 in the air, else step 5, 6 or 2 by the kind of hit |
| `AlphaHunter_IsInStrongHurt` | Whether t is in action 3 at step 2, 4, 5, 6 or 7 |
| `AlphaHunter_IsDead` | Whether t is in action 4 at step 0 or 2, the steps it takes when it has no health left |
| `AlphaHunter_IsGettingUpLate` | Whether t, in action 4, is past frame 56 of motion 0x10 (step 1) or frame 50 of motion 0x11 (step 3) |

### [alpha_hunter_door_f2.c](alpha_hunter_door_f2.c)

**File 2 only.**

### [alpha_hunter_door_and_stagger.c](alpha_hunter_door_and_stagger.c)

| Function | What it does |
|---|---|
| `AlphaHunter_AppearAtStoredPlace` | Appears at its stored place and heading, plays motion 1 for 30 frames, then idles or roams |
| `AlphaHunter_StaggerFromHit` | Staggers back or forward from a hit (motion 0xB or 0xA), noting whether a wall is within 150 that way, then picks the next action |

### [alpha_hunter_door_port_f2.c](alpha_hunter_door_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_ComeThroughDoor` |  |
| `AlphaHunter_ComeThroughDoorB` | As AlphaHunter_ComeThroughDoor, for a door that is always one of this room |
| `AlphaHunter_RunEntryAction` | The action in which it comes into the room: runs the step, without a glide |

### [alpha_hunter_event_flag_wait_f2.c](alpha_hunter_event_flag_wait_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `BitSet` | Whether flag `bit` of a word is set |
| `AlphaHunter_WaitForEventFlag` | Action 10, step 3 |

### [alpha_hunter_hop_forward_port_f2.c](alpha_hunter_hop_forward_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_HopForward` | Action 1, step 6 |

### [alpha_hunter_knock_back_step_f2.c](alpha_hunter_knock_back_step_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_KnockBackStepF2` | Is thrown on its back or its front, with dust where it comes down, leans with the floor, and then gets up or lies dead |

### [alpha_hunter_lean_f2.c](alpha_hunter_lean_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_LeanWithFloor` | Leans two parts of it with the floor under them, some way each frame, or at once with `snap`; `from` tells which way it lies |

### [alpha_hunter_motion_f2.c](alpha_hunter_motion_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_ChangeMotionNoBlendF2` | Starts the motion without blending, or steps the animation when the actor is already in it |

### [alpha_hunter_motion_port_f2.c](alpha_hunter_motion_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_ChangeMotionNoBlendF2` |  |
| `AlphaHunter_TryStartAttackF2` | Starts an attack on its target when it may: by how far that one is, how much health it has left and which attack still has to wait; a leap from its run when it ... |

### [alpha_hunter_move_action.c](alpha_hunter_move_action.c)

| Function | What it does |
|---|---|
| `AlphaHunter_RunMoveAction` | Action 1: looks for its target and runs the step |
| `AlphaHunter_StandAndAim` | Action 1, step 2 |
| `AlphaHunter_ResumeChase` | Action 3, step 9 |
| `AlphaHunter_EntranceStep2` | Action 7, step 2 |
| `AlphaHunter_SetStepTimers` | Sets the timers a step starts with: steps 0 to 4 of action 1 last a while, and the last three also wait a second |
| `AlphaHunter_ProbeForWall` | Looks for a wall within reach of o, yawOffset to the side of its heading |
| `AlphaHunter_CountDownCooldowns` | Counts down the alpha hunter's two cooldowns |
| `AlphaHunter_UnusedAction` | Actions 6, 8 and 9 |
| `AlphaHunter_StepLinkedDoor` | Action 7, step 3: resolves the linked door or trigger-zone endpoint for the hunter's set, steps through the door sequence while reporting periodic updates, and ... |

### [alpha_hunter_steps.c](alpha_hunter_steps.c)

| Function | What it does |
|---|---|
| `AlphaHunter_WaitAndWatch` | Step 10 of action 1: starts motion 0x18, then runs the actor's idle animation, its delayed reaction to a target and its effect timer |
| `AlphaHunter_RunAfterTarget` | Starts motion 2 while keeping the actor's chase goal on its target, and keeps it up each frame |
| `AlphaHunter_PlayMotion6ThenChoose` | Step 9 of action 1: plays motion 6, then chooses its next action when the motion ends |
| `AlphaHunter_TurnAroundStep2` | Starts motion 0x14, turns the actor toward its target for the first 128 frames of it, then chooses its next move when the animation ends |
| `AlphaHunter_RecoilThenRecoverOrDie` | Action 3 (hurt), the step after the stagger: plays the recoil motion 0xA or 0xB that AlphaHunter_StaggerFromHit picked, then goes to action 4 if dead and back ... |
| `AlphaHunter_GetUpPosture2` | Plays motions 0xF and 0x10 (the second replaces the first at once) with the counters cleared, then returns the actor to action 1, step 0 |
| `AlphaHunter_GetUpPosture1` | The same with motions 0xE and 0x11, with posture 1 instead of 2 |
| `AlphaHunter_KnockedDown` | Starts motion 0x1D, then goes to action 4: step 4 when a flag byte of its enemy set is 1, else step 2 |
| `AlphaHunter_StartHurt` | Puts the actor in action 3: step 3 when it is in the air, else the kind of hit |
| `AlphaHunter_StartDown` | Puts the actor in action 4 and picks its substate from its health and its saved state |
| `AlphaHunter_Idle` | Sets a wait and starts one of two idle motions at random |

### [alpha_hunter_steps_f2.c](alpha_hunter_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_RunMoveActionF2` | Action 1: looks for its target and runs the step |
| `AlphaHunter_IdleF2` | Action 1, step 0 |
| `AlphaHunter_RunAfterTargetF2` | Action 1, step 5 |
| `AlphaHunter_GetTurnToTarget` | How far a must turn to face target (0 without one) |
| `AlphaHunter_RecoilThenRecoverOrDie` | A step of action 3 |
| `AlphaHunter_ResumeChaseF2` | Goes back to its target: action 1, step 3 |
| `AlphaHunter_RunDownActionF2` | Action 4 (down): clears its state byte and runs the step |
| `AlphaHunter_EntranceStep2F2` | Empty function |
| `AlphaHunter_AppearStep` | Shows the enemy and lets it walk on the spot for a time picked by its set from a table, then chooses to idle or roam |
| `AlphaHunter_StartHurtF2` | Starts action 3: by the kind of hit step 0, 1 or 2, or in the air step 3 or 7 |
| `AlphaHunter_IsStrongerHit` | Whether a new hit is stronger than the one it is answering: the kind of hit against its step, 0 or 1, of action 3 |
| `AlphaHunter_StartChase` | Goes for its target: action 1, step 3 |
| `AlphaHunter_ChangeMotionF2` | Starts motion: blend 10 (0 when idle, 5 for action 1) per game frame; the same motion just runs on |
| `AlphaHunter_ProbeForWall` | Looks for a wall within reach of a, yawOffset to the side of its heading |
| `AlphaHunter_UnusedActionF2` | Actions 6, 8 and 9 |
| `AlphaHunter_SendHiddenState` | Clears the hidden step the enemy and its set keep and tells the other players: event 0x32, or with flag its nearest route point and event 0x1E |
| `AlphaHunter_ApplyAimTurns` | Turns the model nodes of the work block's two turns, and clears both unless the floor is of kind 1 |
| `AlphaHunter_EaseAimBack` | Brings the first angle of both turns back toward 0, by 0x200 a frame |

### [alpha_hunter_thrown_f2.c](alpha_hunter_thrown_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_StepThrown` | Is thrown to the front or the back by a hit, lands, and gets up or stays down |

### [glide.c](glide.c)

| Function | What it does |
|---|---|
| `AlphaHunter_GlideToSentPose` |  |

### [hops.c](hops.c)

| Function | What it does |
|---|---|
| `AlphaHunter_TakeHit` | Answers a hit on the alpha hunter: notes the attacker and the side the hit came from (turning round first when it was in motion 0x1C and high enough), plays ... |
| `AlphaHunter_Update` | Runs the alpha hunter for one frame: points D_0023BEC0 at its work block, remembers where it was, answers a hit, sets its collision sphere, runs its action ... |
| `AlphaHunter_BackHop` | Hops backward (action 1, step 7) at frame 18 with speed 20 opposite its facing direction and 32 upward, falls to the floor, plays landing motion 5, and chooses ... |
| `AlphaHunter_TurnAndPounce` | Turns toward its target during motion 0x16, leaps forward at frame 18, lands once the jump arc and motion finish, plays recovery motion 0x17, and picks its ... |
| `AlphaHunter_RiseAndDropIn` | Waits for its enemy set to trigger and its start delay to expire, rises upward while playing motion 4, leaps forward along its facing direction, and lands with ... |

### [hops_port_f2.c](hops_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_Update` |  |
| `AlphaHunter_Init` |  |
| `AlphaHunter_BackHop` | Action 1, step 7: the hunter hops backward |
| `AlphaHunter_TurnAndPounce` | Action 2, step 4: the pounce |
| `AlphaHunter_RiseAndDropIn` |  |

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

### [target_attack_f1.c](target_attack_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_TryStartAttack` | Checks whether the hunter owns the room and can attack its target, choosing a close slash (fatal when the target is at a quarter health or below), a mid-range ... |

Made by `tools/signs.py`.
