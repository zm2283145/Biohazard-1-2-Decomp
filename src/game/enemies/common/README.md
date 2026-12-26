# Common

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **common**

**This folder:** What enemies share: distances, picking a target, getting up again.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [action_dispatch_f1.c](action_dispatch_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `SlidingModel_Run` | Keeps the sliding model's last position and runs the handler for its action |
| `SlidingModel_Init` | First set up the actor at home |

### [actor_motion_by_layout_f2.c](actor_motion_by_layout_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Motion_IsLayoutCompatible` | Whether motion n is made for the smaller skeleton of a character's or an npc's model (or there is none) |
| `Motion_StepWithLayout` |  |
| `find_motion` | The id of a motion in a set; bit 0x8000 asks for the first track of a set of whole motions |
| `Motion_StartWithLayout` |  |

### [animation_speeds.c](animation_speeds.c)

### [common.c](common.c)

| Function | What it does |
|---|---|
| `Thing_GetPlayerDistance` | How far player p is from t |
| `Thing_MeasurePlayerDistance` | How far player p is from t: measured afresh when t's flag 0x40 is set and the player is not at t's height, else from the relation table |
| `Enemy_GetBearingToPlayer` | Which way player p lies from t, as a world direction (the table's angle turned half a circle) |
| `Thing_GetPlayerAngleFromFacing` | Which way player p is from t, relative to its heading |
| `Enemy_GetRawPlayerAngle` | The raw angle in the relation table for player p and t: it points from player p to t, the opposite of Enemy_GetBearingToPlayer |
| `Thing_IsPlayerHidden` | Whether player p is hidden from t |
| `Thing_GetNpcDistance` | How far NPC n is from t |
| `Thing_MeasureNpcDistance` | The same for NPC n |
| `Thing_GetNpcAngleFromFacing` | Which way NPC n is from t, relative to its heading |
| `Enemy_GetAngleToPlayerOrOverride` | Returns the direction of player k from the thing, relative to its heading and turned half a circle, from the table of directions; its own target direction ... |
| `Thing_UpdateTargetRelation` | Updates t's distance (keeping last frame's) and direction to target |
| `Enemy_MeasureTargetDistance` | t's distance to target, measured (Thing_MeasurePlayerDistance / Thing_MeasureNpcDistance); keeps last frame's |
| `Thing_GetTargetAngle` | target's direction relative to t's heading |
| `Thing_TakeCandidateTarget` | Takes t's candidate target when it is a player or an NPC; otherwise clears its answer |
| `test_actor_and_related_flag176_bit_zero_candidate` | Whether t and its target both stand on floors whose id has bit 0 clear; File 2 also wants the target's status bit 0x2000 clear |

### [common_f2.c](common_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_RunMotionEvents` | Runs the callback for a visible object's kind, if the kind has one |
| `Enemy_PlayLoopingMotion` | Starts motion 0x64 on all tracks in its first phase and steps the animation in its second |

### [common_2.c](common_2.c)

| Function | What it does |
|---|---|
| `Enemy_SpawnFloorEffectAtFrame` | Makes a splash or another floor effect under part of the enemy's model, by kind, when the motion passes frame |

### [draw_values_f1.c](draw_values_f1.c)

**File 1 only.**

### [draw_values_f2.c](draw_values_f2.c)

**File 2 only.**

### [enemy_action_steps_f2.c](enemy_action_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_GoToNearestItem` | Sends an enemy of variant 0 after the nearest item lying on the floor: to action 1 step 7 when the item is more than 200 units away, step 8 when more than 50, ... |
| `Enemy_RunAction` | The enemy's main step each frame: marks it unhittable (noHitTimer 0xFF) and without a floor, and runs the handler for its step (act[1]) from D_007201D0 |
| `Enemy_PickActionByTarget` | Picks the enemy's next action |
| `Enemy_WakeHiddenEnemy` | Called for an enemy of variant 2: finds the first live enemy of kind 0x12 that has unkBD2 equal to 1 and waits in action state 4 while its enemy set's timer is ... |

### [gamma_hunter_init_f1.c](gamma_hunter_init_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GammaHunter_Update` | Runs a gamma hunter (type 23) for one frame: refreshes target distance and angle, reacts to hits, steps its action, applies root movement, queues it for ... |
| `GammaHunter_Init` | Sets up a gamma hunter's collision spheres, shadow, turn speeds and initial or dead pose |

### [motion_events.c](motion_events.c)

| Function | What it does |
|---|---|
| `Enemy_RunMotionEvents` | Does what the enemy's type has for the frames its motion passes in this step of speed; nothing while it is hidden |
| `Enemy_PlaySoundAtFrame` | Plays sound, or one of the range sounds from it on at random, when the motion passes frame |
| `Enemy_PlayVariedSoundAtFrame` | Plays sound or a variation of it when the motion passes frame: vary 1 takes turns between two by the frame count, more picks one of vary at random |
| `Enemy_PlayEitherSoundAtFrame` | Plays one of two sounds when the motion passes frame: sound2 when test_actor_sound_selector_not_one says so, else sound |
| `Enemy_FireShotAtFrame` | Fires a shot (Shot_Create) at a fixed point of the enemy's own space when the motion passes frame |
| `crossing_gated_collision_flag_and_descriptor_update_candidate` | When the motion passes frame: mode 2 sets its contact flag; mode 0 clears it, attaches contact descriptor `sound` to the enemy and returns 1 |
| `Enemy_SelectDoorModelAtFrame` | Passes the enemy's door model number to the scene function when the motion passes frame |
| `crossing_gated_descriptor_update_excluding_actions3_and4_candidate` | Attaches contact descriptor `sound` to the enemy when the motion passes frame, unless it is hurt or down (action 3 or 4) |
| `Enemy_PlaySoundAtPointAtFrame` | Plays sound at pos, or one of the range sounds from it on at random, when the motion passes frame |

### [motion_events_f2.c](motion_events_f2.c)

**File 2 only.**

### [motion_events_unidentified_enemy_f2.c](motion_events_unidentified_enemy_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy32_PlayMotionEvents` | Plays the sounds, attacks and camera shakes of enemy type 32's motions as the listed frames of each pass |

### [player_bearings.c](player_bearings.c)

| Function | What it does |
|---|---|
| `Enemy_GetPlayerAngleOrOverride` | The direction from thing o to player k relative to its heading, or to its own target angle when its override flag is set |
| `Enemy_IsHiddenFromPlayer` | Whether thing o is hidden from player k; 0 for no thing or one with flag 0x10 |
| `Enemy_PlayLoopingMotion` | Starts motion 0x64 and keeps it running |

### [saved_pose_checks.c](saved_pose_checks.c)

| Function | What it does |
|---|---|
| `Crow_CheckSavedPose` | Crow, table slot 5: whether the saved pose is less than 500 units away and the saved step is 8, 9, 12 or 13 |
| `GammaHunter_CheckSavedPose` | Gamma hunter (ENEMY_GAMMA_HUNTER), table slot 23: whether the saved action is 1 with one of steps 0 to 6 and the saved pose is between 10 and 500 units away |
| `Enemy16_CheckSavedPose` | Enemy type 16 (not named yet), table slot 16: the same check as GammaHunter_CheckSavedPose |
| `Enemy32_CheckSavedPose` | Enemy type 32 (not named yet), table slot 32: like GammaHunter_CheckSavedPose, but for steps 0 to 7, 9, 11 to 14 and 17, and it does not note whether the place ... |
| `Dog_CheckSavedPose` | The dog (ENEMY_DOG, table slot 2; slot 65 uses it too): like GammaHunter_CheckSavedPose, for steps 0 to 7 |
| `Enemy30_CheckSavedPose` | Enemy type 30 (src/game/enemies/type_30), table slot 30: the same check as Dog_CheckSavedPose |
| `GammaHunter_EnterStep8` | Gamma hunter, table slot 23 of gEnemySlideStarts: enters action 1, step 8 |
| `Crow_EnterStepD` | Crow, table slot 5 of gEnemySlideStarts: enters action 1, step 0xD |
| `TentacleTip_CheckSavedPose` | Tentacle tip (ENEMY_TENTACLE_TIP), table slot 55: like GammaHunter_CheckSavedPose, for steps 0 to 8 |
| `TentacleTip_EnterStep9` | Tentacle tip, table slot 55 of gEnemySlideStarts: enters action 1, step 9 |

### [set_route_start.c](set_route_start.c)

| Function | What it does |
|---|---|
| `Enemy_RunActionByParity` | Saves the actor's previous position and facing, runs the handler for its action (by parity), and builds its displacement |

Made by `tools/signs.py`.
