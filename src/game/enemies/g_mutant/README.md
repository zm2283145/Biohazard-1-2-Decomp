# G mutant

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **g mutant**

**This folder:** The G mutant (enemy type 29): its moves, and how long it waits before the next one.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [action_timers.c](action_timers.c)

### [actions_f1.c](actions_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GMutant_DeathSequence` | Records the kill, sets scenario 0x23 flag 28, zeroes hit points, and plays the two-part death motion sequence from D_006E0680 or D_006E0688 |

### [g_mutant.c](g_mutant.c)

| Function | What it does |
|---|---|
| `GMutant_IsOneWaiting` | Tells whether one of the 50 enemies is of type 0x1E and in action 5 (waiting) |
| `GMutant_MoveWaitingOne` | Finds the first enemy of type 0x1E that waits in action 5 and gives it a hidden step, a position, a heading and a timer |
| `GMutant_IdleIfNotRoomOwner` | Puts the G-Mutant in action 1 when this machine does not run its room; returns 1 if it did |
| `GMutant_Move` | Action 1: looks for a target and starts pattern 0 at its last step for it, otherwise runs the step from the table |
| `GMutant_StandStep` | Frees every motion layer and plays motion 0, then picks the next step of its pattern when it ends |
| `GMutant_WalkStep` | The same with motion 1, at the speed in the shared speed value |
| `GMutant_WalkStepFlagSpeed` | The same as GMutant_WalkStep, but the animation runs at speed 1, or stands still while the shared speed value is below 1; the name is a guess, and the speed ... |
| `GMutant_GetStaggerBlendFrames` | Returns 10 when the current frame of its motion lies in an open window of the action, and 0 when it does not; the callers use it as the length of a blend |
| `GMutant_Attack` | Action 2, attacking: runs the step from the table |
| `GMutant_PlayMotion7Step` | Plays motion 7, then picks the next step of its pattern when the animation ends |
| `GMutant_PlayMotion6Step` | Plays motion 6, then hands over to the next action |
| `GMutant_Dead` | Action 4, dead: sets its flags, runs the step from the table and asks for event 0x59 when its counter runs out |
| `GMutant_NextStaggerMotion` | When a hit effect is pending and its motion is one of the two reaction motions, steps through an eight-entry motion table and starts the next motion for the ... |
| `GMutant_StepPatternCursor` | Picks one of four patterns at random when the step is 0xFF, then tries to step the pattern's cursor; the test is the wrong way round, so the cursor goes back ... |
| `GMutant_LookBehind` | Looks behind the G-Mutant, with its heading turned half a circle, for one of the four players; returns the first it notices and waits 180 frames before looking ... |
| `GMutant_GetKeepChanceFromHealth` | Returns, from its share of health left, the percent chance with which the pattern choice keeps step 5 or 6 (a roll of 100 at or above it skips the step) |
| `GMutant_IsInStaggerMotion` | Tells whether the G-Mutant's current motion is one of two reaction motions |

### [g_mutant_f1.c](g_mutant_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GMutant_MoveStep5` | Action 1, step 5: goes on moving until GMutant_GetStaggerBlendFrames says it may change motion, then plays motion 8, blended over the frames it gives |
| `GMutant_AttackStrike` | Action 2, step 1: plays motion 8, then picks the next action |
| `GMutant_Hurt` | Action 3, hurt: marks its set as hit, remembers the attacker and runs the step from the table |
| `GMutant_FollowStep2` | Action 5, step 2: goes on walking until GMutant_GetStaggerBlendFrames says it may change motion, then plays motion 8, blended over the frames it gives |
| `GMutant_MoveByMotionStep` | Moves the G-Mutant by what its motion moves it this frame, turned and scaled as it is |
| `GMutant_SendAction` | In an online session, tells the other players about the G-Mutant's new action |
| `GMutant_GlideTestReturnsZero` | Returns 0: the test that would let the G-Mutant glide to its stored pose never says yes |
| `GMutant_StartGlide` | Starts action 6, the glide to the stored pose |

### [g_mutant_f2.c](g_mutant_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GMutant_MoveStep5` | Action 1, step 5: goes on moving until GMutant_GetStaggerBlendFrames says it may change motion, then plays motion 8, blended over the frames it gives |
| `GMutant_AttackStrike` | Action 2, step 1: plays motion 8, then picks the next action |
| `GMutant_Hurt` | Action 3, hurt: marks its set as hit, remembers the attacker and runs the step from the table |
| `GMutant_Stagger` | Action 3, step 4: is held back by a hit: plays one of eight motions, taken in turn from the table for the side it was hit on, until the wait is over, then ... |
| `GMutant_FollowTarget` | Action 5, following: sets where it walks to and runs the step: straight at its target, or to the next route point toward it while the target is hidden (a new ... |
| `GMutant_FollowStep2` | Action 5, step 2: goes on walking until GMutant_GetStaggerBlendFrames says it may change motion, then plays motion 8, blended over the frames it gives |
| `GMutant_MoveByMotionStep` | Moves the G-Mutant by what its motion moves it this frame, turned and scaled as it is |
| `GMutant_SendAction` | In an online session, tells the other players about the G-Mutant's new action |
| `GMutant_CanGlideToSentPose` | Measures the vector from the G-Mutant to the stored point and the heading difference, and says whether it should glide there: yes when the point is less than ... |
| `GMutant_GlideTestReturnsZero` | Returns 0: the test that would let the G-Mutant glide to its stored pose never says yes |
| `GMutant_StartGlide` | Starts action 6, the glide to the stored pose |
| `func_00666F60` | For kinds 0x1F and 0x20, fires shot 9 from bone 21 once layer 0 of its motion passes the frame given |

### [g_mutant_choose_next.c](g_mutant_choose_next.c)

| Function | What it does |
|---|---|
| `GMutant_ChooseNext` | Picks the next action, with its shadow and drawing values back to normal: action 5 when its follow timer is set, else action 1 with nothing remembered about ... |
| `GMutant_SyncSecondLayer` | Brings the second motion layer over to the motion of the first |
| `GMutant_CanAct` | Tells whether it may act: no news for the other players waits to be sent and, online, this machine runs its room |

### [g_mutant_hit_effect_f2.c](g_mutant_hit_effect_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GMutant_RunHitEffect` | The G-Mutant, File 2: its own version of the function that runs the effect of the hit it took and resets the record the attacker keeps for the hit (File 1's ... |

### [g_mutant_hurt_and_glide_f1.c](g_mutant_hurt_and_glide_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GMutant_Flinch` | Action 3, step 0: flinches from a hit with one of eight motions, taken in turn from the table for the side it was hit on, then picks the next action |
| `GMutant_HurtHard` | Action 3, step 1: a harder hit: plays motion 0xF or 0x10, by the side it was hit on, then picks the next action |
| `GMutant_StartFollowPattern` | Starts action 5 at the next step of its pattern (a new random pattern after the 0xFF that ends one), with a random wait and the next route point in the ... |
| `GMutant_GlideToSentPose` | Action 6: glides over 20 frames to the pose that was stored for it (motion 3 from far away, else motion 2), then goes back to what it was doing |

### [g_mutant_hurt_and_glide_f2.c](g_mutant_hurt_and_glide_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GMutant_Flinch` | Action 3, step 0: flinches from a hit with one of eight motions, taken in turn from the table for the side it was hit on, then picks the next action |
| `GMutant_HurtHard` | Action 3, step 1: a harder hit: plays motion 0xF or 0x10, by the side it was hit on, then picks the next action |
| `GMutant_DieBySide` | Action 4, all steps but 1: dies |
| `GMutant_Die` | Action 4, step 1: dies as in GMutant_DieBySide, with motion 0x13 |
| `GMutant_StartFollowPattern` | Starts action 5 at the next step of its pattern (a new random pattern after the 0xFF that ends one), with a random wait and the next route point in the ... |
| `GMutant_GlideToSentPose` | Action 6: glides over 20 frames to the pose that was stored for it (motion 3 from far away, else motion 2), then goes back to what it was doing |

### [g_mutant_pattern_choice.c](g_mutant_pattern_choice.c)

| Function | What it does |
|---|---|
| `GMutant_SetMotion` | Starts a motion with the motion banks of one variation on its layers |
| `GMutant_StepBoneRecoil` | Steps up to two active bone-recoil slots on the G-mutant, tilting each bone away from the local hit direction and decaying the angles back to zero |
| `GMutant_RunHitEffect` | Runs the effect of the hit it took and resets the record the attacker keeps for the hit |
| `GMutant_StartNextPatternStep` | Starts the next pattern step with a random wait and a route node ahead |
| `GMutant_IsInDeathRouteStep` | Tells whether it is in step 2 at phase 2 or 3, or in step 4 at phase 0 or 1 |

### [g_mutant_set_motion_f2.c](g_mutant_set_motion_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GMutant_SetMotion` | Starts a motion with the motion banks of one variation on its layers, or only plays it on if it is playing already |

### [g_mutant_stagger_and_follow_f1.c](g_mutant_stagger_and_follow_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GMutant_Stagger` | Action 3, step 4: is held back by a hit: plays one of eight motions, taken in turn from the table for the side it was hit on, until the wait is over, then ... |
| `GMutant_Die` | Action 4, step 1: dies as in GMutant_DieBySide, with motion 0x13 |
| `GMutant_FollowTarget` | Action 5, following: sets where it walks to and runs the step: straight at its target, or to the next route point toward it while the target is hidden (a new ... |
| `GMutant_CanGlideToSentPose` | Measures the vector from the G-Mutant to the stored point and the heading difference, and says whether it should glide there: yes when the point is less than ... |

### [g_mutant_swell_joints.c](g_mutant_swell_joints.c)

| Function | What it does |
|---|---|
| `GMutant_SwellJoint` | Advances one G-Mutant joint's three-axis scale tracks by a frame and scales its bone |

### [g_mutant_update.c](g_mutant_update.c)

| Function | What it does |
|---|---|
| `GMutant_Update` | Runs the G-Mutant for a frame: refreshes its target distance and player interest, runs its current action and frame cues, swells its joints, spawns a waiting ... |

### [hit_shapes.c](hit_shapes.c)

### [joint_scale.c](joint_scale.c)

### [knockbacks.c](knockbacks.c)

### [motion_data.c](motion_data.c)

### [motion_data_f1.c](motion_data_f1.c)

**File 1 only.**

### [motion_data_f2.c](motion_data_f2.c)

**File 2 only.**

### [shared_actions.c](shared_actions.c)

| Function | What it does |
|---|---|
| `GMutant_WalkAlongRoute` | Walks along its route nodes, advancing to the next node within 40 units and turning toward its current waypoint until the pattern timer expires |
| `GMutant_StaggerSequence` | Steps through the stagger motion pairs in D_006E0670 until sentinel 0x7FFF, holding on step 2 for a difficulty-scaled timer before resuming |
| `GMutant_Init` | Initializes a G-Mutant instance: picks an active player target, builds its initial matrix and collision capsules, clears its work buffers, and starts action 4 ... |
| `GMutant_HeavyHitSequence` | Plays the heavy-hit motion sequence from D_006E0650 or D_006E065E (by hit side) until sentinel 0x7FFF, clearing accumulated stun on recovery |
| `GMutant_ChaseAlongRoute` | Follows its target along route waypoints, pivoting in place with motion 4 or 5 when the waypoint lies outside its forward cone and switching to action 2 when ... |
| `GMutant_TakeHit` | Applies an incoming hit: determines the hit side, doubles weak-point damage, updates enemy set health, and selects death (action 4), flinch/stagger (action 3), ... |
| `GMutant_RunPendingCues` | Services pending cue bits in cueMask: bit 0 spawns room-local pose work, bit 1 starts the next reaction motion from D_0023ACD8 or D_0023ACE0, and bit 2 ... |

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
