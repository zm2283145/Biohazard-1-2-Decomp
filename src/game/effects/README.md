# Effects

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **effects**

**This folder:** Smoke, sparks, blood and other effects.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [pool/](pool) | Smoke, sparks, blood and the like: making each effect, keeping it in the list, and moving it on each frame | 35 |

## Files here

### [actor_swell_by_keys_f2.c](actor_swell_by_keys_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Task_SwellActorByKeys` | Makes an enemy grow in all three directions by three tables of keys while its motion 0x104 runs, and turns it red as it grows |

### [contact_effects_and_flicker_f2.c](contact_effects_and_flicker_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_SetBlastSize` | Sets how big an effect is, and how it is drawn in room 7 of scenario 40 |
| `Effect_SpawnContactByKind` | Makes the effect of a contact of kind `kind` (1 to 14) at a spot; none for two weapons when rule bit 1 is set and we play together |
| `Effect_SpawnWithFloorMark` | Makes two effects at a spot and one that fades out on the floor before it, all as big as `size` says, with a sound |
| `Crow_SpawnFeatherBurst` |  |
| `Task_FlickerThenFadeLight` | Makes a light flicker, fades it out and frees it |

### [eff_sample_piece_channels.c](eff_sample_piece_channels.c)

| Function | What it does |
|---|---|
| `Eff_SamplePieceChannels` | Samples every type-11 channel of a piece's track list at the effect's frame as 1 - value / 16 into scale |
| `Eff_StepFacingParts` | Frees a facing effect when its lifetime ends, otherwise samples its parts and offsets their yaw by camera angle |

### [effect_drifting_fragment_and_fade_f1.c](effect_drifting_fragment_and_fade_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateDriftingFragment` | Moves a drifting spark or fragment one frame (turning, moving and speeding up); after its life it fades out, and it ends when it has faded or hits the scene |
| `Effect_AdjustPartFade` | Adds delta to every channel of an effect's parts and keeps each channel between 0 and 1 |
| `Effect_UpdateWithSound` | An effect that plays a sound: hidden until its delay ends, it plays its variant's sound once after the sound delay, samples each part's transform every frame, ... |

### [effect_falling_and_delayed_spawn_f2.c](effect_falling_and_delayed_spawn_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateFalling` | Moves a falling effect by its velocity and keeps its follow-up point; ends it (and its children) when its owner is hidden or the effect reaches the owner's ... |
| `func_0068FCB0` | Starts the effect callback task of a living player unless one is running (it records the low two bits of flags for the task); does nothing while either of two ... |
| `EffectJob_SpawnDelayedEffectsAtList` | Starts effect 4 at each position of the list chosen by the job's first value, giving each the job's second value, then ends the job |

### [effect_followers_f2.c](effect_followers_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Shot_LinkEffectUntilHit` | Hides a shot and links an effect turned to its owner; frees both once it is hit or 0x4B frames have passed |
| `Effect_PlaceAtWeaponMuzzle` |  |
| `Effect_SpawnAboveActor` | Spawns effect 0x83 lying flat, 150 above the actor |
| `Effect_FollowTargetBone` | Keeps one of two followers (unk4 0 or 1) on its bone of its target: the bone's place and matrix |

### [effect_on_character_joint_f1.c](effect_on_character_joint_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateOnCharacterJoint` | Runs effect e while the current room's flag is set and its character stands in a sound area of one of two kinds: puts it on one of three joints, lifted by a ... |

### [effect_on_floor_81_and_heights.c](effect_on_floor_81_and_heights.c)

| Function | What it does |
|---|---|
| `Effect_SpawnSurfaceEffectOnFloor` | Makes effect kind on the floor under pos when that floor is of kind 0x81; scale (when given) becomes its velocity, with flag 4 |
| `Effect_RecordHeight` | Keeps the height of a thing of kind 0 to 3 in the table of recorded heights |

### [effect_part_track_readers_f1.c](effect_part_track_readers_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Effect_SampleTrackPose` | Samples every channel of one part's tracks at the effect's frame into out: position and scale (the key's value over 16) and the three angles as 16-bit turns |

### [effect_part_track_readers_f2.c](effect_part_track_readers_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_SampleTrackPose` | Samples every channel of one part's tracks at the effect's frame into out: position and scale (the key's value over 16) and the three angles as 16-bit turns |

### [effect_parts_and_fragments_f2.c](effect_parts_and_fragments_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateTimedParts` | Updates an effect of parts that follows its target's matrix, two frames at a time; at its end it starts again or is freed |
| `Effect_UpdateFragmentShower` | Throws a fragment every 1 to 10 frames until 80 frames have gone |
| `Effect_UpdateFallingFlare` | Falls, turning, from one of five points of its source, then fades out |
| `Task_SoundWhenSwingPasses` | Makes one of two sounds when an effect that swings passes a point: up or down, in one of its two directions |

### [effect_place_part_by_track_f2.c](effect_place_part_by_track_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `sample_piece` | Reads a part's colours from their channels |
| `Effect_PlacePartByTrack` | Places a part of an effect by its motion for this frame: place, turn, size and picture |

### [effect_random_angle_and_follow_f2.c](effect_random_angle_and_follow_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateWithRandomPartAngle` | Render work that picks one of sixteen random angles on its first tick, counts down, samples each child's transform and sets the angle on the marked child |
| `Effect_UpdateDelayed` | Render work that stays hidden for its start delay, then counts down and samples each child's transform, shifting the child positions that were sampled by the ... |
| `Effect_FollowParentAndPlaySound` | Render work that on its first update picks its start mode and sound from the owner's class, then keeps its offset at the owner's follow point and runs the ... |

### [effect_random_yaw_and_spinner_f2.c](effect_random_yaw_and_spinner_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateSimple` | Starts an effect on its first frame (puts it at its offset, with a random yaw when its random-yaw flag is set), then samples all its parts each frame until its ... |
| `Effect_UpdateFallingSpinner` | A particle that waits a random delay, then spins and falls under gravity; an optional sideways flight runs for flightTime frames and re-rolls the fall speed ... |

### [effect_release_and_spawn_jobs_f2.c](effect_release_and_spawn_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_Release` | Releases an effect's matrix records and returns its slot to the pool |
| `EffectJob_StartListedEffects` | Starts an effect for each of the job's four values from the second that is not 0xFF, then ends the job |
| `EffectJob_SpawnEffectsAtList` | Starts effect 5 at each position of the list chosen by the job's first value, then ends the job |
| `EffectJob_SpawnTwoDelayedEffects` | Starts effect 7 at two positions, with the job's second value as their delay, then ends the job |

### [effect_room_lights_and_followers.c](effect_room_lights_and_followers.c)

| Function | What it does |
|---|---|
| `key_value` | A key's value |
| `Effect_SpawnInZone` | In scenario 0x18, inside a sound area whose id's high byte is 0x43 or 0x44, creates effect 0x22 at a point and starts its parts |
| `Effect_RunSparkStep` | Runs the step of a drifting spark: start, fly or end |
| `Effect_StepKeyedChannel` | Steps channel ch of light effect p along its n keys from k (Key_Interpolate reads the value at the channel's frame): scale, alpha, colour, turn, place and the ... |
| `Key_Interpolate` | The value at frame of n keys (each a value and the frame it is reached at), in a straight line between them |
| `Effect_RunOwnerEffectStep` | Runs the step of an effect that shows only in some rooms: start, run or end |
| `Effect_ShowIfRoomAllows` | Shows the effect in scenario 0x23 while the global flag 0x40000 is clear and the room has a listed height, hides it otherwise; returns that height |
| `Effect_SpawnSurfaceEffect` | Makes the effect that the surface effect table gives for the kind, on the owner's matrix when there is one; the owner owns it |
| `Effect_ResetScaleAndColour` | Sets a new effect's model and resets its three scale values, its colour and its two float parameters to 1 |
| `Effect_UpdateDelayed` | An effect that stays hidden for its delay, then each frame samples its parts' transforms and moves the changed ones toward the camera, until its lifetime runs ... |
| `Effect_FollowParentAndPlaySound` | Follows the follow point of the effect's parent actor; on its first run sets its start mode by the target's type, or releases the effect when it has no parent |
| `Effect_WaitThenStart` | Counts down an effect's delay and, when it ends, starts its random-yaw update |

### [effect_sample_part_channel11.c](effect_sample_part_channel11.c)

| Function | What it does |
|---|---|
| `Effect_InitSpinningParticle` | Sets up a spinning particle: random spin speeds, a delay of 5, and a random drift direction and push |
| `Effect_Release` | Releases an effect's matrix records and returns its slot to the pool |
| `Effect_ReleaseCopyB` | Releases an effect's matrix records and returns its slot to the pool |
| `Effect_ReleaseCopyC` | Releases an effect's matrix records and returns its slot to the pool |
| `Effect_SamplePartChannel11` | Samples each type-11 channel of a piece and stores one minus its value over 16, times scale |
| `Effect_StartOwnerEffect` | Starts effect 0x23 on an owner, unless global flag 0x40000 is set or the current room has no height for it |

### [effect_sampled_update_f2.c](effect_sampled_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateStandard` | A delayed effect that samples the transform of each of its parts every frame: waits out its delay, then runs until its timer ends, when it restarts, holds or ... |

### [effect_sampled_updates.c](effect_sampled_updates.c)

| Function | What it does |
|---|---|
| `Effect_UpdateStandard` | A delayed effect that samples the transform of each of its child parts every frame: waits out its delay, then runs until its timer ends, when it restarts, ... |
| `Effect_UpdateWithRandomPartRoll` | A delayed effect that gives its second part a random roll (its third angle, in sixteenths of a turn) while it samples the parts every frame; at the end of its ... |
| `Effect_UpdateWithRandomScale` | A delayed effect that scales all its parts by one random value and moves them 45 toward the camera while it samples them every frame; releases itself when its ... |
| `Effect_UpdateThenFadeOut` | A delayed effect that samples its child parts while it holds, then waits and fades the child scalars down before it releases itself |
| `Effect_UpdateTumblingFragment` | A delayed effect that starts spinning in a random direction once its delay is over and moves under its acceleration, until it has faded out or run for too long |
| `Effect_SpawnUnderOwnerPeriodically` | While its owner has status bit 2 set, drops a short-lived effect on the floor under the owner every 30 to 37 frames and plays a sound, if the owner is in the ... |
| `VER_LABEL` | Updates an effect bound to a held item: follows the item's matrix, muzzle offset, visibility, scale and alpha, pauses or restarts with the owning player's ... |

### [effect_scattered_fragment_and_owner_joint.c](effect_scattered_fragment_and_owner_joint.c)

| Function | What it does |
|---|---|
| `Effect_UpdateScatteredFragment` | One step of a scattering pose work: turns it by its spin, moves it by its speed (which accelerates), shrinks its scale once its time is up and ends it when the ... |
| `func_005BD7D0` |  |
| `Effect_PlaceOnOwnerJoint` |  |

### [effect_spark_start_f1.c](effect_spark_start_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Effect_InitSpark` | Starts a drifting spark: shows it at its start position with two random spins, an upward speed and a random sideways drift, for 5 frames before it fades |

### [effect_spawn_at_muzzle_f2.c](effect_spawn_at_muzzle_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_SpawnAtMuzzle` | Makes the effect of a weapon at its muzzle, by `kind`: smoke, fire, a held spray or a tinted flash |

### [effect_spawn_burst_around_f2.c](effect_spawn_burst_around_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_SpawnBurstAround` | Throws a handful of pieces about a spot |

### [effect_spawn_held_spray_f2.c](effect_spawn_held_spray_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_SpawnHeldSpray` | Makes the spray of a weapon that is held down |

### [effect_spawns_and_flash_f2.c](effect_spawns_and_flash_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_SpawnForEnemy` | Starts the effects of an enemy's death or arrival, by its type |
| `Effect_SpawnRolledFragment` | Starts a fragment, rolled from the eight of a set, that is thrown any way and falls |
| `Task_FlickerLightThenFade` | Flickers a light until its character's motion comes to one of three, then fades it out over a third of a second and ends |

### [effect_spawns_by_kind_f2.c](effect_spawns_by_kind_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_SpawnAtBoneByKind` | Starts the effect of number n for its owner, at its place from a bone; effects 10 and 14 are left out online under extern union { extern union { extern union { ... |
| `Effect_SpawnTintedGlintInTurn` | Starts one of three glints by chance at a place, tinted, and works out how long until the next of three turns |
| `Char_SetPulseLight` | Lights a character brighter and darker again over 14 frames, in the colour of its pulse |

### [effect_start_from_table_f2.c](effect_start_from_table_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_StartFromTable` | Makes the effect of a row: its parts with their models and motions, or, for a row with a delay, a task that starts it later |

### [effect_texture_offsets_and_spinners.c](effect_texture_offsets_and_spinners.c)

| Function | What it does |
|---|---|
| `Effect_SampleTextureOffsets` | The texture offsets of a scene effect: the u and v channels of a track group, each key value over 4096 reduced to its fractional part |
| `Effect_SpawnSurfaceEffectAtBone` | Puts surface effect `kind` (dust, a splash) where a model node, moved by the offset rot when given, stands over the floor: in mode 0 only on a kind 0x81 floor, ... |
| `Effect_UpdateFallingSpinner` | Update of a falling, spinning effect: it waits a random 0 to 4 frames, then turns by a fixed random step while moving along its velocity and gravity; when its ... |
| `Effect_UpdateTrailAfterParent` | Update of an effect that copies the matrix and position of the effect it follows while that one is alive and of kind 0xF, adding effect 0x10 at the followed ... |
| `Effect_UpdateSimple` | Updates an effect that samples its parts until its time is below 0 and then frees it; the first call places it at its offset and, with the random-yaw flag, ... |
| `Effect_UpdateThenFadeOnEventFlag` | Waits for an event flag, plays a sound, then fades the effect out at an accelerating rate and releases it |
| `Effect_UpdateParentBoundFadeAndEmit` | Samples a parent-bound effect's parts until its timer expires, holds, then fades out and frees it; when bound to a kind-0x1E parent it also spawns rising ... |

### [effect_update_thrown_casing_f2.c](effect_update_thrown_casing_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateThrownCasing` | Lets a casing fly out of a weapon, turn, and bounce off walls and the floor, with a sound each time |

### [effect_update_with_sound_f2.c](effect_update_with_sound_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateWithSound` | Child effect update: counts its delay down (hidden until it ends), then after the sound delay plays the variant's sound once, ends when its life counter drops ... |

### [effects.c](effects.c)

| Function | What it does |
|---|---|
| `build_render_work_matrix_from_short_angles_and_position_candidate` | t's matrix from its angles and position |
| `Effect_SetTint` | Gives effect p and its parts the colour (r, g, b) at full strength (flag 0x40) |
| `Effect_SetDefaultTint` | Gives effect e the default colour and size from the global colour table, then sets flag 0x100 |
| `Effect_SelectVariant` | Sets an effect's kind and its variant (-1: a random one of the kind's) |
| `Effect_FindDefinition` | The definition (and its parts) of effect n |
| `Effect_SpawnPlayerFollowers` | In scenario 0x18, makes three of effect 0x21 that follow a player, each a different joint |
| `func_005B99B0` | The splashes a character makes: for each of its bones in the table of splash bones (the effect's kind picks the set), one splash where the bone is in the ... |
| `Effect_ShowFromMask` | Shows effect p while its bit in the global effect mask is set, and hides it otherwise |
| `request_actor_bank_twelve_sound_at_explicit_position_when_actor_tags_present` | Plays sound a of the effects' sound bank at position b, for an owner that has a sound tag or variant set |
| `Vec3_RotateAroundY` | Turns the vector v round the y axis by ang, where 0x10000 is a full turn |
| `Effect_UpdateParts` | Updates an effect: samples every part's transform, advances its frame, ages it by 2 and goes to step 2 once its time has run out |
| `Effect_UpdateFogFlash` | Flashes the room's ambient colour offset and pushes the fog planes outward over 10 frames, then eases both back to the room's light settings over 90 frames and ... |

### [effects_f2.c](effects_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateOnJoint` | Updates an effect on a joint of its character for one frame: takes the joint's matrix (for kind 3 only its position), samples every part's transform and ages ... |
| `Effect_WaitThenFall` | Counts down an effect's timer; below zero, shows the effect and runs its last step (2) |
| `Effect_ReturnToPool` | Returns an effect to the pool |
| `Effect_UpdateDriftingFragment` | Moves a drifting spark or fragment one frame (turning, moving and speeding up); after its life it fades out, and it ends when it has faded or hits the scene |
| `func_00627AC0` | Sets a new effect's model and resets its three scale values, its colour, its two float parameters and the diagonal of its matrix to 1 |
| `Effect_AdjustPartFade` | Adds delta to every channel of an effect's parts and keeps each channel between 0 and 1 |
| `func_0055FC40` | Runs the effect's step from jtbl_007179C8: func_0055FC60, Effect_WaitThenFall, Effect_UpdateFalling |
| `func_0055FC60` | Step 0: goes to step 1 hidden; with a count in byte 5, shrinks its scale by a fifth for each and sets bit 0x100 of 0x23E |
| `func_00563720` | Runs the spark's step from jtbl_00717CE8: func_00563740, Effect_UpdateDriftingFragment, Effect_Release |
| `func_00563740` | Starts a drifting spark, as File 1's Effect_InitSpark: shown at its start with two random spins, for 5 frames before it fades |

### [effects_5.c](effects_5.c)

| Function | What it does |
|---|---|
| `Eff_SpawnWaterSplash` | Spawns scaled water-entry or wading surface effects at an actor's water height; match: built at -O3 |
| `Effect_GetSpawnPoint` | Places an effect at a character's position, or at one of its model's joints, plus the offset turned by the character's heading and raised by 3 |
| `Eff_UpdatePlayerWaterSplash` |  |

### [effects_of_hits_and_sprays_f2.c](effects_of_hits_and_sprays_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate` |  |
| `Effect_UpdateStepSplashes` | Splashes at five bones of an enemy whenever one goes into the water, or moves fast in it, but not more often than every half second |
| `Effect_UpdateHeldSpray` | Keeps a spray at the muzzle of what a character holds, in four turns, and ends when the character stops |

### [effects_weapon_hit_and_shock_f2.c](effects_weapon_hit_and_shock_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `NextRandom` | The next number of a row of random ones, by the one before |
| `Effect_SpawnWeaponHit` | Makes the effect of a hit where it lands, by the weapon that made it |
| `Effect_SpawnShockSparks` | Lets sparks fly round a body, or round a spot when there is no body: one big flash and up to eight small ones about it |

### [landing_effects_f2.c](landing_effects_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RustedRods_SpawnLandingEffect` | A landing effect's update: in step 1 it counts its timer down, then spawns a surface effect 120 units ahead of it and moves on to step 2 |

### [task_pin_part_to_target_head_f2.c](task_pin_part_to_target_head_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `part_of` | A bone of a model |
| `set_part_pos` | Puts a bone of a model at a place |
| `Task_PinPartToTargetHead` | Keeps a part of an enemy on the head of the one it holds, as long as motion 0x15F runs |

Made by `tools/signs.py`.
