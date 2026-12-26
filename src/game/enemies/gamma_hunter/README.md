# Gamma hunter

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **gamma hunter**

**This folder:** The gamma hunter (enemy type 23): walking its route and going in and out of the water.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [actions.c](actions.c)

| Function | What it does |
|---|---|
| `GammaHunter_CheckWaterEdge` | When the gamma hunter touches a wall while following a route, probes the floor ahead and at its route goal and switches to step 6 (or step 7 at node 0xC in ... |
| `GammaHunter_AlignToFloor` | Pitches the gamma hunter to the floor under it while it is hurt or down (actions 3 and 4) out of the water: the floor height behind and in front gives the slope |
| `GammaHunter_ApplyRootMotion` | Scales and rotates rootMove into vel for the active action/step and advances pos |
| `GammaHunter_UpdateWaterFloor` | Probes floor and water surfaces below the hunter and updates its water posture and collision sphere |
| `GammaHunter_TryStartWaterJump` | Checks where the gamma hunter and its target stand relative to the water and starts its jump out of the water (action 2, step 0 or 1) or into/across the room ... |
| `GammaHunter_GrabSwallowFront` | Runs the 5-step standing grab-and-swallow sequence in motions 0x14..0x17 |
| `GammaHunter_GrabSwallowJump` | Runs the 5-step leaping grab-and-swallow sequence in motions 0x19..0x1C. File 2 also sets status bit 0x2000 |
| `GammaHunter_StepSwallowPull` | Action 2, step 2 |
| `GammaHunter_TakeHit` | Applies incoming hit damage, hit-quadrant flag, sound, target rebind, and recoil or knockback slot state to the gamma hunter |

### [actions_port_f2.c](actions_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GammaHunter_CheckWaterEdge` |  |
| `GammaHunter_UpdateWaterFloor` |  |
| `GammaHunter_AlignToFloor` | Tilts the gamma hunter's body to match the slope of the floor while it is hurt or down (actions 3 and 4) on land, so it lies along a slope instead of floating ... |
| `GammaHunter_GrabSwallowFront` |  |
| `GammaHunter_GrabSwallowJump` |  |
| `GammaHunter_StepSwallowPull` |  |
| `GammaHunter_TakeHit` |  |
| `GammaHunter_TakeHitF2` | File 2's gamma hunter takes a hit: as in File 1, with one way out for a knock and a reaction timer by where it was hit and how it lies |

### [gamma_hunter.c](gamma_hunter.c)

| Function | What it does |
|---|---|
| `GammaHunter_IdleStep` | Action 1, step 3: idles (with the treading-water motion when it is in water) and, when the motion ends, chooses its next action toward its target |
| `GammaHunter_Attack` | Action 2: runs the attack step the gamma hunter is in |
| `GammaHunter_BehindAttackStep` | While it has a target, turns to the target's back and attacks with one motion, reaching as far as the target is tall (at most 2.5 times); then goes back to ... |
| `GammaHunter_SwipeStep` | Action 2, step 7: swipes at the target with one attack motion and its hit sound, then goes back to action 1, step 3 |
| `GammaHunter_Hurt` | Action 3, being hurt: sets bit 0x10 of its enemy set's dead byte (meaning not known) and runs the hurt step it is in |
| `GammaHunter_Flinch` | Action 3, step 0: flinches with one of two motions (a different pair in water), then chooses its next action |
| `GammaHunter_Down` | Action 4, being down: runs the step the downed gamma hunter is in |
| `GammaHunter_LieDownStep` | Action 4, step 0: lies on the ground until its wait ends and then gets up (action 4, step 1) |
| `GammaHunter_FlinchBySide` | Action 3, step 1: flinches with one of four motions, chosen by whether it is in water and by the side the hit came from, then chooses its next action |
| `GammaHunter_RollVariant` | Picks at random which of its two motion variants a step will use (in action 1 steps 0, 2, 6 and 7, and action 3 step 0) |

### [gamma_hunter_f2.c](gamma_hunter_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GammaHunter_GetUpLastStep` | Action 4, step 7: gets up with the last of its three get-up motions, refilling its health if it had none; when the motion ends it chooses its next action |
| `GammaHunter_StartMoving` | Starts action 1, step 0 or 1 by chance (File 2 tests the action it has just set, so the test only looks at the step) |
| `GammaHunter_RollVariant` | Picks at random which of its two motion variants a step will use (action 1 steps 0, 2 and 6, and action 3 step 0) |

### [gamma_hunter_2.c](gamma_hunter_2.c)

| Function | What it does |
|---|---|
| `GammaHunter_TurnInPlaceStep` | Action 1, step 2: turns on the spot to one side, with the motion for that side and way of moving, until its wait ends (then it idles) or it finds a target |
| `GammaHunter_LeapStep` | Action 1, steps 6 and 7 (File 2: one of them): leaps |
| `GammaHunter_LungeFromWaterStep` | Action 2, step 1: lunges out of the water at its target |

### [gamma_hunter_choose_action.c](gamma_hunter_choose_action.c)

| Function | What it does |
|---|---|
| `GammaHunter_ChooseAction` | Picks the next action toward its target: idles when the target holds too little of its interest, otherwise walks on or attacks a target that is in reach, ... |
| `GammaHunter_StartAction` | Starts the given action at the given step and sets that step's timers |
| `GammaHunter_PlayMotion` | Starts a motion, blending into it for a time that depends on the action and on the motion before it; a motion that is already playing plays on |
| `GammaHunter_StartMoving` | Starts action 1: at step 0 (a pause), or, when it was already in step 0, at step 1 (walking) with a chance of 7 in 10 in water and 9 in 10 on land |

### [gamma_hunter_down_steps_f1.c](gamma_hunter_down_steps_f1.c)

**File 1 only.**

### [gamma_hunter_get_up_f1.c](gamma_hunter_get_up_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GammaHunter_GetUpTurnedStep` | Action 4, step 1: gets up with its first get-up motion, first turning round when it was lying in the motion 0x2C, refilling its health if it had none; when the ... |
| `GammaHunter_CollapseStep` | Action 4, step 2: collapses with one motion, health set to 0, then goes to action 4, step 0 to lie there |
| `GammaHunter_LieDownAgainStep` | Action 4, step 3: lies in a second lying motion until its wait is over (or, with no wait, until its enemy set's timer is off), then gets up in action 4, step 4 |
| `GammaHunter_GetUpStep` | Action 4, step 4: gets up with its second get-up motion, refilling its health if it had none; when the motion ends it chooses its next action |
| `GammaHunter_LieDownLastStep` | Action 4, step 6: lies in a third lying motion until its wait is over (or its enemy set's timer is off), then gets up in action 4, step 7 |
| `GammaHunter_GetUpLastStep` | Action 4, step 7: gets up with the last of its three get-up motions, refilling its health if it had none; when the motion ends it chooses its next action |

### [gamma_hunter_get_up_f2.c](gamma_hunter_get_up_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GammaHunter_GetUpStep` | Gets up with the get-up motion, refilling its health if it had none and telling the other players; when the motion ends it chooses its next action |
| `GammaHunter_GetUpTurnedStep` | Gets up as in the previous step, but first turns round when it was lying in the motion 0x2C, and uses the other get-up motion |
| `func_005817F0` | Action 4, step 3: lies on the ground (motion 0x2F) until its wait ends, then gets up through action 4, step 4; sub-step 5 starts the motion again |
| `func_00581BA0` | Action 4, step 6: lies face down (motion 0x32, turned round when it fell in motion 0x28) until its wait ends, then gets up through action 4, step 7; sub-step 5 ... |

### [gamma_hunter_move_f2.c](gamma_hunter_move_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GammaHunter_Move` | Action 1, moving about: updates how interested the gamma hunter is in each player, then runs the step it is in |
| `GammaHunter_TurnInPlaceStep` | Action 1, step 2: turns on the spot to one side with a matching motion until its wait ends (then it idles) or it finds a target |

### [gamma_hunter_resume_and_turn.c](gamma_hunter_resume_and_turn.c)

| Function | What it does |
|---|---|
| `GammaHunter_RestartMotion` | Starts again the motion the gamma hunter should be playing for its action and step (a lying-down motion in action 4, otherwise an idle one, the water one in ... |
| `GammaHunter_SideStepTurnStep` | Action 1, step 5: turns toward its target with a side-step motion (which one depends on water and on the side the target is on) until its wait ends or the ... |

### [gamma_hunter_start_and_grab_f2.c](gamma_hunter_start_and_grab_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GammaHunter_StartF2` | Sets up a gamma hunter: its shapes, its marks, and its first step, or its death when its set was dead |
| `GammaHunter_GrabSwallowFront` |  |
| `GammaHunter_GrabSwallowJump` |  |

### [gamma_hunter_steps_f1.c](gamma_hunter_steps_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GammaHunter_Move` | Action 1, moving about: updates how interested the gamma hunter is in each player, then runs the step it is in |
| `GammaHunter_DieStep` | Action 4, step 5: dies: sets its health to 0, plays the fall, then lies still (action 4, step 3) |
| `GammaHunter_DieInWaterStep` | Action 4, step 8: dies as in step 5 but with the other fall motion (the one used in water), then lies still (action 4, step 6) |

### [gamma_hunter_update_f2.c](gamma_hunter_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GammaHunter_UpdateF2` | Updates a gamma hunter for one frame: its target's distance and angle, hits, the water it is in, the step of its action, movement, knockbacks and the message ... |

### [gamma_hunter_water_checks_f2.c](gamma_hunter_water_checks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GammaHunter_TryStepByWater` | Starts an attack or a leap when its target is on the other side of the water's edge from it |

### [grab_attack_steps.c](grab_attack_steps.c)

| Function | What it does |
|---|---|
| `GammaHunter_GrabAttackStep` | Action 2, step 3: reaches for its target with one attack motion and its sound; when the motion ends it goes back to idling, and when the target answers the ... |
| `GammaHunter_GrabAttackOtherStep` | Action 2, step 5: the same grab as step 3 with another motion and sound; when the target answers it takes the target and goes to action 2, step 6 |

### [motion_data.c](motion_data.c)

### [motion_sounds.c](motion_sounds.c)

| Function | What it does |
|---|---|
| `GammaHunter_PlayMotionEvents` | Plays the sounds of the motion the Gamma Hunter is in as their frames pass |

### [route_walk.c](route_walk.c)

| Function | What it does |
|---|---|
| `GammaHunter_WalkRoute` | Walks or swims along the gamma hunter's route in motion 4 or 5 until its timer expires, a target comes in range, its water flag changes, or it touches a wall ... |

### [shared_actions.c](shared_actions.c)

| Function | What it does |
|---|---|
| `GammaHunter_IdleCycle` | Cycles between the gamma hunter's base idle motion and the alternate motion pair in D_006D62F0 until its loop count runs out or it picks a target |
| `GammaHunter_ChaseTarget` | Pursues the gamma hunter's target along route nodes in motion 6 (or 5 in water) until its timer expires, it closes within 120 units, or its water flag changes |
| `GammaHunter_FinishFall` | Chooses the knockdown motion by hit side and whether the hunter is in water |
| `GammaHunter_KnockbackFlyStep` | Action 3, step 3: launches the gamma hunter backward from its attacker along a ballistic arc until it reaches the floor or water bed, then plays its landing ... |
| `GammaHunter_GlideToSavedSpot` | Glides the gamma hunter over 20 frames to slideEnd/slideHeading while matching land or water motion |

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
