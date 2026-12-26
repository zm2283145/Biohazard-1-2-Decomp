# Enemies

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **enemies**

**This folder:** One folder or file per enemy, and what they share.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [alpha_hunter/](alpha_hunter) | The alpha hunter, MA-124 (enemy type 22): turning to aim at a player, its attacks, and the wait before it appears | 133 |
| [caterpillar/](caterpillar) | The giant caterpillar (enemy type 10): its moves, and the tables it picks its next move from at random | 90 |
| [cocoon/](cocoon) | The moth cocoon that holds a victim (enemy type 38): it hangs there, an event opens it, and it fades away | 9 |
| [common/](common) | What enemies share: distances, picking a target, getting up again | 54 |
| [common_update/](common_update) | What runs for every enemy: turning, timers, and which player's console runs an enemy online | 187 |
| [crow/](crow) | The crow (enemy type 5): crows stand about or fly, and take off and attack when someone stays near them | 76 |
| [crowd/](crowd) | The crowds of far-off zombies: flat pictures of zombies (enemy type 17) that fill out a crowd cheaply | 4 |
| [dog/](dog) | Cerberus, the zombie dog (enemy type 2): how it runs at a player, leaps, bites and bounces off | 108 |
| [g_mutant/](g_mutant) | The G mutant (enemy type 29): its moves, and how long it waits before the next one | 71 |
| [gamma_hunter/](gamma_hunter) | The gamma hunter (enemy type 23): walking its route and going in and out of the water | 68 |
| [giant_bee/](giant_bee) | The giant bee (enemy type 6): it flies, lands on walls and ceilings, swoops past its target and dives to sting | 125 |
| [giant_moth/](giant_moth) | The giant moth (enemy type 9): how it flies, clings to walls and where it can be hit | 35 |
| [giant_spider/](giant_spider) | The giant spider (enemy type 7): it walks on floors, walls and ceilings, attacks, spits, leaps and drops down | 81 |
| [leechman/](leechman) | The Leech Man (enemy type 27): choosing what to do next, and where it stands against its victim | 63 |
| [licker/](licker) | The licker (enemy type 0): how it clings to floors, walls and ceilings, moves between them and attacks | 133 |
| [neptune_shark/](neptune_shark) | The mutant shark Neptune (enemy type 26): its shadow and the shapes a hit is tested against | 23 |
| [placement/](placement) | Placing the room's enemies, and running them every frame | 27 |
| [queen_leech/](queen_leech) | The Queen Leech (enemy type 19), a boss: its moves, the tables it picks them from, and the bursts of its death | 41 |
| [regis_licker/](regis_licker) | The Regis Licker (enemy type 20): what a hit does to it, and its tongue slash aimed up or down at its target | 35 |
| [rusted_rods/](rusted_rods) | The rusted steel rods of the Queen Leech fight (enemy type 56): some follow the Queen Leech, others fall and can hit a player | 14 |
| [scissortail/](scissortail) | The scissortail (enemy type 36): walking its route, turning away, closing in, and dropping from the ceiling | 98 |
| [severed_arms/](severed_arms) | The pair of severed arms (enemy type 59): how they grab a player, let go, and where a hit on them lands | 39 |
| [targeting/](targeting) | Angles, distances and choosing who to attack | 58 |
| [tentacle_tip/](tentacle_tip) | The severed tentacle tip (enemy type 55): it drops in, crawls, clings to a player and falls dead | 58 |
| [thanatos/](thanatos) | The Thanatos Tyrant (enemy type 43): it chases its target, strikes, and follows players from room to room | 91 |
| [type_30/](type_30) | Enemy type 30, probably the small creatures the G mutant lets loose: their moves, attacks, being hurt and dying | 64 |
| [type_58/](type_58) | Enemy type 58; which thing it is, is not known yet. It is an object in the room that the right weapon destroys | 22 |
| [type_60/](type_60) | Enemy type 60; which creature it is, is not known yet. It stays unseen, then appears with a light, a burst and a sound | 12 |
| [zombie/](zombie) | The zombie (enemy type 1): how it walks about, goes for a player, grabs and bites, falls when hit and gets up again | 781 |

## Files here

### [default_enemy_f1.c](default_enemy_f1.c)

**File 1 only.** What the game runs for an enemy type that has no code of its own.

| Function | What it does |
|---|---|
| `initialize_model_work_bank_motion64_then_advance_unit_step_candidate` | Runs the enemy for a frame: the first time it appears in motion 0x64, after that the motion runs on |

### [enemies.c](enemies.c)

| Function | What it does |
|---|---|
| `QueenLeech_AttachAtBone` | When the current actor is a thing of kind 0x13, puts o at its bone 17, with that bone's matrix |

### [enemies_f2.c](enemies_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_ApplyTiltAndMoveByType` | Runs the step of its own that an enemy of kind 0, 6, 7 or 0x24 has |
| `Enemy_HideByType` | Hides the enemy and sets one of its unnamed state bytes by its kind (unknowns.tsv) |
| `Enemy_RunStepWhileTargetInMotionB0` | Runs the handler of the enemy's current step while its target stays in state 0xB0; when the target leaves that state during steps 2 to 5, gives up and goes on ... |
| `Enemy_IsInListedTypes` | Tells whether byte 2 of an enemy set (the enemy type) is one of the eleven kinds listed |

### [enemies_take_hits_f2.c](enemies_take_hits_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Dog_TakeHit` | Applies incoming hit damage, sound, and enemy-set death state to a dog; goes to its death or a hurt step, or is only pushed |
| `Enemy45_TakeHit` | Takes a hit: who did it, from which side, its effect and the damage; is hurt, only pushed, or dies |
| `Caterpillar_TakeHitF2` | Takes a hit unless it is busy with a player in another's room; goes to its death or a hurt step, at once or, in two of its motions, once those are over |

### [enemy_attack_steps_f2.c](enemy_attack_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_PickRow` | The row of attack chances: 0 within 150 units, else 1 |
| `Enemy16_StepHoldTarget` | Holds its target while it is in motion kind 0xB0, with sound 9 at times; lets go 2.5 seconds after it got free |
| `Enemy18_PickStepByDistance` | Chooses the next step of type 18: an attack by chance when it may reach its target, else by how far the target is, to the side and up or down |
| `Enemy32_StepWindUpAttack` | Plays motion 2 twice, then attacks with motion 0xD and its sounds |
| `Enemy32_SteerAlongNav` | Turns towards a goal along the room's nav points and tells the others of each new point |
| `Enemy41_PickCloseAttack` | Chooses an attack by chance for a target within 200 units, another row of chances within 150 |
| `Enemy45_StepGoToTargetNode` | Goes to the nav point nearest its target while the target is held, turns to its old heading and plays motion 5 |
| `Dog_StepLeap` | The dog leaps (motion 0x25) and turns to its target in the air; when it touches someone it falls with motion 0x26 |
| `Zombie_ChooseHomeAction` |  |

### [enemy_brain_steps_f2.c](enemy_brain_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_NoticeBrainTargetA` | Whether the enemy notices its target within range: what gate_related_actor_admission_by_room_owner_authority_candidate gives, 0 if not |
| `Enemy_NoticeBrainTargetB` | Enemy_NoticeBrainTargetA for the second brain, with its own target and its chance at 0xC54 |
| `Enemy_ChaseOrPickStepA` | With a player in sight it goes for that player, one of two ways by chance; else it takes one of 16 steps from a table and how long to go on with it |
| `Enemy_ChaseOrPickStepB` | Enemy_ChaseOrPickStepA for the second brain, with its own table |
| `Thanatos_PickAttackSecondCopy` |  |
| `Enemy_ResetShapesAndDecide` | Gives the enemy the shadow, hit shape and body sphere of its shape again and has it choose: action 7 when func_00708890 says so, else Enemy_ChaseOrPickStepB |
| `Enemy_RecoverFromHit` | Gives the enemy its shadow, hit shape and body sphere again after a hit, then has it choose |
| `Enemy_IsWayToPointBlockedA` | Whether something stands between the enemy and its saved point (0xD20): tested from `side` and from 40 to the other side of it, 100 up |
| `Enemy_IsWayToPointBlockedB` | A second copy of Enemy_IsWayToPointBlockedA, which the player code calls for another enemy |
| `Enemy_WalkToSavedPoint` | Walks an enemy to its saved point (0xD20) along the room's route, taking the next node when it is within 40 of this one or its time is up, and turns it that way |

### [enemy_death_and_door_steps_f2.c](enemy_death_and_door_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GammaHunter_StepDieForward` | Dies with motion 0x30, lies there with 0x2F, and starts step 4 once its set's time is up |
| `GammaHunter_StepDieBackward` | Dies with motion 0x33, turned round after motion 0x28, lies there with 0x32, and starts step 7 once its set's time is up |
| `Scissortail_StepDie` | Dies with motion 0x26 and lies there with 0x27, or fades at once when its set is not to come back; starts step 1 once its set's time is up |
| `Scissortail_StepComeBack` | Hidden until its set's time is up; then it stands at the room's respawn point and comes in as the point's kind says |
| `Scissortail_SetStepTimersF2` | Sets how long the scissortail goes on with its step, by chance, and by difficulty for its waits when hurt |
| `Enemy_StepHurtMotion` | Plays the motion of a hit; when its time is up and the motion ended, the enemy goes on |
| `Enemy_StepGoThroughDoor` | Opens a door with motions 0x13 and 0x11, then goes through it into the next room, or on when nothing is behind it |
| `Enemy_StepWalkNavToDoor` | Walks to the door it saved along the room's nav points; there it goes on to its next step |

### [enemy_dives_and_shapes_f2.c](enemy_dives_and_shapes_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Crow_StartDiveAtTarget` | Once its motion has ended: the crow dives at its target's chest, 20 units a frame, facing it, and cries (sound 0x10, or 0x11 for the dive that grabs) |
| `Enemy_StartDiveAtTarget` | Crow_StartDiveAtTarget for another flying enemy, with sounds 0xCE and 0xCF |
| `Enemy_StayAtTargetHead` | Moves the enemy to its place at its target's head, 5 units a frame until it is there |
| `Enemy_ChangeShape` | Changes the enemy's shape: its shadow, hit shape, sphere, rates and shown parts, in its set too |
| `Enemy_StepGoBackToSpot` | Goes back to a set spot for 15 seconds, turning to it as it walks (motions 2 and 3); there, or when the time is up, it goes on as func_0070D990 decides |
| `Enemy16_SetStepTimer` | Sets how long an enemy of type 16 goes on with its step of action 1, by chance: 5 to 10 seconds in steps 1 and 4, 1 to 2 in step 2, in step 3 by its posture |
| `Enemy45_GoOnWithMotion` | Goes on with the motion of an enemy of type 45, or starts another one, blended over 10 frames; at once in the steps that must not blend |
| `Enemy45_StepComeBack` | An enemy of type 45 that died: hidden until its set's time is up, then it stands at the room's respawn point with full health and starts action 10 |
| `Enemy_SpawnStepDustAtFrame` | Starts effect 0x92 at the enemy's foot when its motion passes the frame |
| `Actor_IsPlayerInClearLine` | Whether player n is in this room with nothing between them and the actor (10 up) |

### [enemy_door_and_target_steps_f2.c](enemy_door_and_target_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zombie_SubstepTryDoor` | Reaches for the door ahead: goes on when it can be opened, else pounds or waits by the state of its lock |
| `Scissortail_StepComeOut` | Comes out below its spot with two effects and tells the others; then it chooses again |
| `func_006C3940` |  |
| `Caterpillar_StepWatchForPrey` | Attacks who comes near: a player in reach from the side they are on, one behind it when nothing is in the way; else it goes on with its step |
| `Enemy18_PlaceOnTarget` | Puts the enemy on a bone of its target, along that bone in its second step, facing the target |
| `Enemy41_GlideToDoor` | Glides in 40 frames to the point of a door while it turns to the door's heading; its place in the end is exactly that |
| `Enemy41_GlideToDoorB` | Enemy41_GlideToDoor for the other enemy that leaves by a door |

### [enemy_dying_steps_f2.c](enemy_dying_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GammaHunter_StepFallAndLie` | Falls and lies: turned round first when it was on its other side; where the room is run it gets up again once its set's timer is off |
| `Licker_StepFallAndLie` | Falls and lies: a dead one fades out, another gets up again once its set's timer is off |
| `Licker_StepFallAndLieOtherSide` | Licker_StepFallAndLie on its other side |
| `AlphaHunter_StepFallAndLie` | Falls forward or back, by the side it was hit from, and lies: dead, or until it gets up from that side |
| `TentacleTip_StepShrinkAway` | Darkens and shrinks for a second, then hides; whether for good is told to the others |

### [enemy_fall_and_land_f2.c](enemy_fall_and_land_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_FallAndLand` | Falls once its motion reaches the end of the jump, going on the way it moved, and stops at the floor |

### [enemy_head_spot_and_entry_f2.c](enemy_head_spot_and_entry_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Caterpillar_TurnHeadToTarget` | Turns the head to the target, some way each frame; straight ahead when it goes for nobody, in some motions, and when the target is behind it |
| `Enemy32_StepGoToOpenSpot` | Goes to the one of two spots whose event flag is set, the nearer one when both are, and starts the next step there |

### [enemy_hit_answers_f2.c](enemy_hit_answers_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy13_TakeHit` | Takes the hit of an enemy of type 13 |
| `Enemy35_TakeHit` | Takes the hit of an enemy of type 35, which lets go of who it holds |
| `Enemy18_TakeHit` | Takes the hit of an enemy of type 18, doubled |
| `Enemy18_TakeHitVariantB` | Enemy18_TakeHit for its second variant, which is thrown further by a deadly hit |
| `GiantSpider_TakeHit` | Takes a hit: who did it, from which side, its effect, sound and damage |

### [enemy_hits_and_checks_f2.c](enemy_hits_and_checks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_TakeHitAndMarkDead` | Takes the damage waiting on an enemy of kind 0x33: sound, hit effect, damage; marks its set dead when it dies |
| `Enemy_StartDeathWithSounds` | Starts an enemy's death at sub-step 0: health to -1 (its set's too), no more hits, three sounds and flag 0x800 of the room; sub-step 0xFF, already dead when ... |
| `Enemy_ReactToHitAndRelease` | Reacts to a hit on an enemy of kind 0xC: whoever hit it is remembered, a grab on it is let go, the hit effect and sound play, a character it holds is released, ... |
| `Enemy_ChooseTurnSide` | Picks the side (act[3], 0 ahead or 1 behind) for the turn an enemy is about to make: from its turn so far in step 4, from the way to the nearest item in step 7 |
| `Zombie_ChooseStepByDoorStatus` | Goes on with the zombie's motion, and picks its next sub-step from the state of the switch of its door: 11 when that is 1 or 6, 7 when it is 2, 3 or 4 |
| `Caterpillar_SpawnEffectWhenWeak` | Once a second, while a caterpillar has a quarter of its health or less, spawns an effect on the floor below its bone 0x14 |
| `Actor_DieFromFlaggedWeapon` | On the machine that runs the room: an actor hit by a weapon with flag 0x10 (or by no weapon, 0xFA and 0xFB) loses all its health at once; weapons 0x41 to 0x44 ... |
| `Enemy_UpdateTouchSounds` | Plays an enemy's sounds as it is touched: sound 0xB when a character touches it, then, two seconds later, one of two by chance |
| `Enemy_RunWithTarget` | Runs an enemy that goes for a target; with no target it does what func_00701FE0 does instead |
| `Enemy_TestViewAndHeadingA` | Returns 1 when the enemy sees its saved point (within 0x6AA4 of straight ahead), 2 when it faces within a quarter turn of the heading it is to stand at, else 0 |
| `Enemy_TestViewAndHeadingB` | The same test again, for another enemy |

### [enemy_hits_and_throws_f2.c](enemy_hits_and_throws_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy16_TakeHit` | Takes a hit: who did it, from which side, its effect and sound, and the damage |
| `Thanatos_TakeHitB` | Takes a hit: who did it, from which of eight sides, and the damage, a fifth of it but for a hit of kind 4 |
| `Dog_StepBallisticRecoilF2` |  |
| `Enemy41_StepDropInB` | Waits, unseen, until its set is let out, then drops from above, lands with a shake and dust, and begins |
| `Enemy41_StepComeThroughDoor` | Comes in through the door its set names, or through one it breaks first, then goes on |
| `Enemy13_Start` | Sets up enemy type 13: its shapes and marks, and its first step, or its death when its set was already dead |

### [enemy_hits_grabs_and_waits_f2.c](enemy_hits_grabs_and_waits_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EnemySet_SetStepAndTell` | Sets how the enemy's set stands, here and for the others |
| `Angle_FromRadians` | An angle in radians as one of 65,536 parts of a turn |
| `Crow_TakeHitF2` | Takes a hit: who did it, its effect and the damage; goes to its death or a hurt step, or is only pushed when it is hurt already |
| `Enemy49_TakeHit` | Crow_TakeHitF2 of enemy type 49 |
| `Scissortail_LeanWithFloor` | Leans its body with the floor in one scenario: by the angle to the floor a little ahead of it |
| `Enemy35_StepGrab` | Holds its target: bites it four times and lets go, or stops when the target gets free or is held no more |
| `Enemy32_StepWaitHidden` | Waits out of sight; once its set is let out it comes out four seconds later, at the point nearest to it or at a random one |
| `Enemy_WaitForCharacterInView` | Waits until a player or a partner is in view, then goes to action 2; a player with item 13 hears it, more often the nearer it is |
| `Enemy_GetSideInView` | On which side of it a character is, as seen from one of its bones: 0 when that one is out of the game, too far, out of the angle or hidden |

### [enemy_lunge_and_come_back_f2.c](enemy_lunge_and_come_back_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_StartLurking` | Sets up an enemy that waits for a player to come near: its marks, how far it hears, which of three places it is at in two rooms, and its waiting motion |
| `Enemy_StepLungeOut` | Lunges out from where it waits, with sounds and, in two rooms, a splash where it comes out; goes back to waiting when its motion ends |
| `Crow_StepFadeAndReturn` | Is dead: fades out, waits until its set's time is up, and comes back at a point of the room with full health |
| `Enemy49_StepFadeAndReturn` | Crow_StepFadeAndReturn of enemy type 49 |
| `Scissortail_StepFlyBack` | Comes back: flies in for one motion with full health, lands, and goes for its target |
| `Dog_StartF2` | Sets up a dog or a hyena: its shapes, wider in two rooms, its marks, and its first step, or its death when its set was dead |

### [enemy_shoot_at_player_f2.c](enemy_shoot_at_player_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_StepShootAtPlayer` | Shoots three times close by the player it aims at, each shot a little off, and then hits |

### [enemy_shots_from_above_f2.c](enemy_shots_from_above_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_FireAtShotSpots` | Every 10 frames fires at the next of its three spots; when a player was picked the last two go to where the player stood |
| `Task_HoldPartsAtChest` | Keeps the ends of an enemy's arm at its target's chest while it holds on, then lets go and ends |

### [enemy_starts_and_deaths_f2.c](enemy_starts_and_deaths_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy45_Start` | Sets up enemy type 45: its shapes, its marks, and its first step by the room, by whether its set was dead, and by its kind |
| `Enemy60_Start` | Sets up enemy type 60: whom it goes for, its shapes and its health marks |
| `Enemy44_Start` | Sets up enemy type 44: its shapes, its first step or its death, and its two parts that move by themselves |
| `Enemy13_StepDie` | Dies: goes through its last motion turning dark, lies there, and fades out |
| `Enemy35_StepDie` | Enemy13_StepDie of enemy type 35 |

### [enemy_starts_and_first_steps_f2.c](enemy_starts_and_first_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy12_Start` | Starts an enemy of type 12: 400 units over the floor, with the hit shape of its type, every fifth one waiting |
| `Enemy12_StepWatchForTarget` | Plays its motions, and in between goes for a target it can reach: two times of three by the second way |
| `Enemy16_Start` | Starts an enemy of type 16, dead when its set is |
| `Enemy16_StepChase` | Runs after its target along the nav points; a target it has nearly caught up with is attacked |
| `Enemy48_Start` | Starts an enemy of type 48, dead when its set is; in one room of scenario 40 by the scenario's flag and its place |
| `Enemy58_Start` | Starts an enemy of type 58 with the shapes of its variant |
| `Enemy18_StepGetUp` | Turns round when it lies the other way and gets up; then it hands itself over to its target, moves on, or dies |
| `Enemy41_StepDropIn` | Hidden until its set is let go; then it falls to the floor, shakes the screen with a cloud of dust, and goes on |
| `Enemy60_StepSpark` | Gives off a spark and a flash with one of two sounds by the scenario, then hums, and is ready again after 1.5 seconds |

### [enemy_steps_and_timers_f2.c](enemy_steps_and_timers_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy12_ReachForHead` | Reaches for its target's head between two frames of its motion: step 0 works out the way, the others turn its spine to it and slide there |
| `Enemy32_StepComeOutOfHiding` | Comes out of a spot to hide in with a motion and an effect, tells the others, and goes for its next step |
| `Scissortail_StepCallOut` | Tells the others and makes an effect before it, then attacks when its motion ends |
| `Caterpillar_StepStunned` | Is stunned after a hit: rears up, lies for a time the difficulty sets, gets up and goes on |
| `Thanatos_StepStand` | Stands in the motion of its step until its time is up, then roars, dodges or attacks |
| `Licker_SetStepTimers` | Sets how long the licker's step lasts, from a random number and, when it lies, from the difficulty, and picks its variant |
| `Enemy12_StepHoldAndBite` | Holds its target and bites it until it is pushed off or the target is dead |

### [enemy_steps_and_timers_port2_f2.c](enemy_steps_and_timers_port2_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy12_ReachForHead` |  |
| `Enemy32_StepComeOutOfHiding` |  |
| `Scissortail_StepCallOut` |  |
| `Caterpillar_StepStunned` |  |
| `Thanatos_StepStand` |  |
| `Licker_SetStepTimers` |  |
| `Enemy12_StepHoldAndBite` |  |
| `Enemy12_StepStretchToTarget` | Stretches its neck to its target's head and back, as far as the target stands away; bites when it got hold of it |

### [enemy_stretch_on_target_f2.c](enemy_stretch_on_target_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy44_StepShrinkAndGrow` | Grows thin, waits with splashes over its target, and comes back to its own size |

### [enemy_type_13_actions_f2.c](enemy_type_13_actions_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy13_RunIdleAction` | Action 1: at its start the enemy is shown in full colour, then the step runs |
| `Enemy13_Idle` | Stands in one of motions 0x64 to 0x66 after another, by chance, until its timer runs out, and then goes to action 2 |
| `Enemy13_RunHurtAction` | Action 3: at its start the enemy is shown in full colour, then the step runs |
| `Enemy13_PlayHurtMotion` | Plays the hurt motion for its sub-step, then goes back to action 1, or to its death when it has no health left |

### [enemy_type_16_and_18_steps_f2.c](enemy_type_16_and_18_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Geom_FlatDistance` | How far apart two places are, without the height |
| `Enemy16_StepBiteHeldTarget` | Holds its target and bites it until that one gets free or dies, then goes back into the water |
| `Enemy18_StepGoToItem` | Goes to the nearest item in the room, by the nav points on the way, to eat it |

### [enemy_type_16_choose_f2.c](enemy_type_16_choose_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy16_StepTurnRound` | Turns until it faces its target or its time is up, ends the turn with a motion, waits, and goes to the next step |
| `Enemy16_ChooseStep` | Chooses the next step by where its target is and what that one does; without a target it goes back to idling |

### [enemy_type_18_cling_to_wall_f2.c](enemy_type_18_cling_to_wall_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Identity_F32` | Its value as it is: the original adds two of the three sums in the other order |
| `Enemy18_ClingToWall` | Looks for a wall ahead of it and hangs on it: turned to the wall, leaning as the wall does, moved by what pushes it |

### [enemy_type_18_hit_and_come_back_f2.c](enemy_type_18_hit_and_come_back_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy18_TakeHitSecondKind` | The second kind takes a hit: the effect and sound, the damage, and the hurt step or death that follows |
| `Enemy18_StepJumpToNearItem` | Jumps toward the nearest item, to one of four sides, and picks it as its goal when it lands |
| `Enemy18_StepFallOutInTurn` | Falls out of its place or flies across the room, one after another, by the step of its action |
| `Enemy18_StepComeBackIn` | Waits out of the room, then jumps in again at one of its spots |
| `Enemy18_StepClingToTarget` | Clings to its target and hurts it until it is shaken off or lets go |

### [enemy_type_18_jump_f2.c](enemy_type_18_jump_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy18_FallAndLand` | Falls once its motion reaches the end of the jump, and stops at the floor |

### [enemy_type_18_jumps_f2.c](enemy_type_18_jumps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy18_StepJump` | Jumps ahead: its step is as long as its motion needs to cover `timer1` units, then it lands and picks its next action |
| `Enemy18_StepJumpAtTarget` | Enemy18_StepJump at a character: with a sound, and it grabs whom it touches on the way |
| `Enemy18_StepJumpDown` | Jumps down to the floor below, towards the character it goes for, and goes on with its step 4 there |
| `Enemy18_StepJumpToSide` | Enemy18_StepJump to one of four sides, that turns on the way for a while, then lands and goes on with its target |

### [enemy_type_18_moves_f2.c](enemy_type_18_moves_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Identity_F32` | Its value as it is: the original adds two of the three sums in the other order |
| `Enemy18_MoveByMotion` | Moves it by its motion, turned as it stands: how high the motion lifts it depends on its step and its size, and a lean is taken in while it holds on |

### [enemy_type_18_start_and_update_f2.c](enemy_type_18_start_and_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_IsSet` | Whether event flag n is set |
| `Enemy18_Init` | Sets it up: its motions, health and first action, by its set and the scenario |
| `Enemy18_Update` | Runs it for a frame: its target, a hit, its action, how it moves and lies on the floor, and what it tells the others |

### [enemy_type_18_tilt_f2.c](enemy_type_18_tilt_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy18_TiltToFloor` | Enemy type 18: tilts it to the floor under its front and its back, whose distance goes by its span; level while it does action 5 or has no floor, and as it is ... |

### [enemy_type_32_steps_f2.c](enemy_type_32_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy32_StepChase` | Runs after its target along the nav points until the step's time is up or it is within 600 units |
| `Enemy32_StepTurnToRoute` | Turns to the first point of its route, or to its target (variants 3 and 5), then goes on |
| `Enemy32_ChooseNearStep` | Chooses its next step by where the target is: over the edge, behind it or near; a flag of the scenario sends it away |
| `Enemy32_StepWalkToSpot` | Walks to its spot for at most 10 seconds and tells the others; a target in reach on the way is gone for |
| `Enemy32_UpdateChaseGoal` | Where it goes in its chase: straight to its target while nothing is in between, else to the next nav point |
| `Enemy32_ChooseAttack` | Chooses its attack on a target within reach, by how near that one is, on which side, and how much health it has left |
| `Enemy32_ChooseNextAction` | Chooses what it does next: goes on with an attack, steps to an edge, attacks, or a step by where it is; without a target it idles |
| `Enemy32_StepAlongEdge` | Steps sideways along the edge until it is level with its target |
| `Enemy32_TakeHit` | Takes a hit: twice the damage at the open moments of its attacks, a third of it where it is hard |
| `EvFlag_IsSet` | Whether event flag n is set |
| `Enemy32_StepWalkToPerch` | Walks to its perch and turns there until a target comes near |
| `Enemy32_Init` | Sets it up: its health and motions, where it stands and its first action, by the room and the event flags |

### [enemy_type_32_update_f2.c](enemy_type_32_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy32_Update` | Runs one frame: a hit it takes, the action, its movement, the event flags that go with the room, and what the others are told |

### [enemy_type_32_wait_and_appear_f2.c](enemy_type_32_wait_and_appear_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_IsSet` | Whether event flag n is set |
| `Enemy32_StepLeaveAtSpot` | Turns to face the way of the nearest spot, goes through its motion there, fades out within two seconds and goes on with action 5, step 6 |
| `Enemy32_StepLieInWait` | Lies in wait for eight seconds where nobody can touch it, with a sound; it comes out sooner when it is touched or when somebody is within 450 units |
| `Enemy32_StepLieInWaitForFlag` | Enemy32_StepLieInWait for 15 seconds, facing one of two spots: it comes out when that spot's event flag is set or when somebody is within 350 units |
| `Enemy32_StepShowItself` | Shows itself at one of four spots: fades in unless it was seen there already, goes through its motion, and fades out again |
| `Enemy32_StepAppearAtSpot` | Appears at one of its spots, fading in only the first time, and fades out again, to appear elsewhere; when our player was the one who touched it, it goes to ... |

### [enemy_type_35_idle_f2.c](enemy_type_35_idle_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy35_StepIdle` | Waits with a second motion that comes and goes over the first, with a sound now and then, and grabs a target that comes near on its left |

### [enemy_type_41_attack_and_chase_f2.c](enemy_type_41_attack_and_chase_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy41_Update` | Runs one frame: its target and how far it is, a hit it takes, the action, its movement and its head, and what the others are told |
| `Enemy41_StepChase` | Chases its target, by the nav points when something is between them, until it is close enough for an attack or has lost it |
| `Enemy41_StepChaseB` | As Enemy41_StepChase, for the other one |
| `Enemy41_StepAttack` | Plays an attack, turning to its target from a set frame on; one of them is a leap, one ends turned round |
| `Enemy41_StepAttackB` | As Enemy41_StepAttack, for the other one, without the leap |

### [enemy_type_41_die_f2.c](enemy_type_41_die_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Scenario_IsOneOfLast` | Whether this is one of scenarios 21 to 23 |
| `Enemy41_StepDie` | Falls down dead with a splash, throws those near it back as it lands, and splashes once more when an event flag asks for it |
| `Enemy41_StepDieB` | As Enemy41_StepDie, for the other one, without throwing anyone back |

### [enemy_type_41_doors_f2.c](enemy_type_41_doors_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_CopyScale` | Makes an effect as big as the enemy, when that is not of the usual size |
| `Effect_SpawnSpill` | Spawns an effect of what spills from something: one at a spot, three that follow each other, or one on the floor, as big as the thing is |
| `Enemy41_StepGoToSpot` | Goes to the saved point and turns to the heading it is to have there, on the way when that is near; then goes on with step 3 |
| `Enemy41_StepGoToDoorSpot` | Enemy41_StepGoToSpot at a door: it goes on with step 6 |
| `Enemy41_StepGoToSpotB` | Enemy41_StepGoToSpot for the second kind |
| `Enemy41_StepGoToDoorSpotB` | Enemy41_StepGoToDoorSpot for the second kind |
| `Enemy41_StepOpenDoorB` | Opens the door it stands at and goes through it, or on in this room when the door leads nowhere; it waits while someone else uses the door |
| `Enemy41_StepComeThroughDoorB` | Comes in through the door that its set names, and waits when that one is in use; a number from 16 on is a zone it appears at |

### [enemy_type_41_slope_f2.c](enemy_type_41_slope_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy41_TiltToFloor` | Works out how its front and its rear are to lean from the floor `ahead` of it and `behind` it; `back` when it goes backwards |

### [enemy_type_41_take_hit_f2.c](enemy_type_41_take_hit_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy41_TakeHit` | Takes a hit: who did it, from which of eight sides, its effect and the damage |
| `Enemy41_TakeHitB` | Enemy41_TakeHit of the other copy, which sets one of two event flags when it dies, by its kind |

### [enemy_type_41_update_and_start_f2.c](enemy_type_41_update_and_start_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `last_scenarios` | Whether this is one of the last three scenarios |
| `Enemy41_UpdateB` | Updates the second kind once a frame: its target and how far it is, a hit, its action, then how it moves and turns its head |
| `Enemy41_Start` | Starts the first kind as its set says: standing, hidden, waiting to come in, or dead where it died |
| `Enemy41_StartB` | Enemy41_Start for the second kind; two of its variants begin without a target |

### [enemy_type_41_wander_and_stalk_f2.c](enemy_type_41_wander_and_stalk_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy41_StepWander` | Walks from nav point to nav point until its time is up; a target it notices is attacked when it is near |
| `Enemy41_StepWanderB` | Enemy41_StepWander for the second kind |
| `Enemy41_StepStalk` | Walks to its target, along the nav points while something is between them, and attacks in reach |
| `Enemy41_StepStalkB` | Enemy41_StepStalk for the second kind, which only counts the frames far from its target |

### [enemy_type_44_answer_and_glow_f2.c](enemy_type_44_answer_and_glow_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy44_AnswerNearestPlayer` | Turns to the nearest player it can go for and starts the step that fits how far it has to turn |
| `Enemy44_StepSendParts` | Watches a player, wakes the three actors that wait for it, then sends its six parts one by one |
| `Enemy44_AdvanceMotions` | Runs the motions of its body and its mouth; while it stands or walks the next motion follows by itself |
| `Enemy44_RunUntouchableAction` | Runs a step of an action in which nothing touches its body |
| `Enemy44_StepAppear` | Plays the motion with which it appears, then begins to watch |
| `Enemy44_StartGlowChange` | Has it change to the glow it is to have, in as many frames as that is far |
| `Enemy44_UpdateGlow` | Changes its glow a step, tells the others when it has gone, and sizes and lights its body by it; dead, it goes dark |

### [enemy_type_44_choose_next_step_f2.c](enemy_type_44_choose_next_step_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy44_ChooseNextStep` | Chooses what to do next unless it was hit: answers a player who is near, or walks or stands, seven times in eight the second |

### [enemy_type_44_hold_and_hurt_f2.c](enemy_type_44_hold_and_hurt_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy44_StepHoldTarget` | Holds its target until that one gets free, is let go, or the time is up |
| `Enemy44_RunHurtAction` | The action of being hurt: at its start it gets its own shape back, then the step runs |
| `Enemy44_StepHurt` | Is hurt: plays the motion, loses a part when it was hit hard, tells the others, and goes on after a while |
| `Enemy44_ChooseStep` | Chooses the next step by where its target is; without one it goes back or looks for another |
| `Enemy44_StepDie` | Dies: falls, sets its flag, and lies there |

### [enemy_type_44_hurt_with_body_f2.c](enemy_type_44_hurt_with_body_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy44_HurtWithBody` | Hurts the first part by a tenth of the body's health while it is not yet all aglow, with its glow, motion and sound |

### [enemy_type_44_spot_and_turn_f2.c](enemy_type_44_spot_and_turn_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy44_StepWalkToSpot` | Walks to its spot for at most 30 seconds, until it is within 200 units or out of health, then plays its last motion there and ends the step |
| `Enemy44_StepTurnToPlayer` | Watches the player its message names: more than 135 degrees off, it starts to turn round, and while it turns it follows the player |
| `Enemy44_StartTrackMotion` | Starts a motion on one of its tracks, with a blend that fits what it does now, or lets the track run on when it plays that motion already |
| `Enemy44_GetTurnTo` | How far o has to turn to look at another: the turn it has noted when there is no other |

### [enemy_type_44_steps_f2.c](enemy_type_44_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy44_StepRouteWalk` | Follows its route: near enough to a target it looks for its next step, or goes for the target; a joined part that was hurt makes it go for the target at once |
| `Enemy44_StepChase` | Runs after its target along the nav points until the step's time is up or it is within 400 units |
| `Enemy44_PickMotion` | Starts a motion on both of its first tracks, on the foot it stands on: how 0 to 3 is to start, to change foot, to grab or to turn |
| `Enemy44_StartMotions` | Starts the motions of all six tracks: standing, or lying (two ways) when it is dying |
| `Enemy44_SetStepTimer` | Sets how long the step of its action lasts, from a random number and, when it lies, from the difficulty |
| `Enemy44_SendPart` | Sends one of its six parts (type 62) to the player it watches, or to a point 700 units ahead of it when it watches none; a player behind it is gone to ... |

### [enemy_type_44_swing_and_hit_f2.c](enemy_type_44_swing_and_hit_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy44_SwingSideArms` | Runs the motions of its two arms, and swings one at the nearest player within 300 units at that side, then not again for 240 frames |
| `Enemy44_TakeHit` | Takes the hit that waits: one part only makes it glow, another hurts it, and the rest hurts what holds a player |

### [enemy_type_44_thrown_part_f2.c](enemy_type_44_thrown_part_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Angle_FromRadians` | An angle in radians as the game keeps it, 0x10000 for a whole turn |
| `Enemy44_AimThrow` | How fast something has to go up (`out`) to rise `height` units, in whole frames, which it returns |
| `Enemy44_StepThrownPart` | A part that is thrown at a target: it flies there, turned the way it goes, splashes on the floor and fades out |

### [enemy_type_48_flight_steps_f2.c](enemy_type_48_flight_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `FlyAhead` | Moves it a step ahead, the way it faces; `step` is that step |
| `TurnWider` | Turns it more each frame; at 45 degrees it turns only as far as its next point, and chooses its next step |
| `Enemy48_StepFlyToSpot` | Flies to a spot of the room, along the nav points while something is in between, and turns wider and wider at each |
| `Enemy48_StepFlyRoute` | Flies from nav point to nav point, and turns wider and wider at each |

### [enemy_type_updates_f2.c](enemy_type_updates_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Vec3_AddTo` | Adds b to a vector |
| `Enemy12_Update` | An enemy of type 12, each frame: how far and which way its target is, a hit on it, the handler of its action, and its pushes |
| `Enemy35_Update` | An enemy of type 35, each frame: how far and which way its target is, a hit on it, the handler of its action, and its pushes |
| `Enemy48_Update` | An enemy of type 48, each frame: keeps where it was, looks at its target, takes a hit, and runs the handler of its action |
| `Enemy35_StepLieDown` | Lying down after a hit: motion 0x12C and sound 7, then it lies still until its time is up and starts action 4, step 1 |
| `Enemy16_StepWaitForGrab` | Reaches out for a second: with a character caught it starts action 2, step 2; with none it goes back to action 1, step 6 |
| `Enemy16_StayAtWaterSurface` | Keeps the enemy at the surface of the water it is in, 158 or 108 below it, and sets how far it reaches: 600 when its target is out of the water |
| `Enemy_PlaceFourOfKind63` | Puts up to four hidden enemies of kind 0x3F side by side at the end of the room, each with the side and row that the tables give, and starts them |
| `Enemy_LinkToKind44` | Starts an enemy that belongs to one of kind 0x2C: takes it as its target with its set and look |
| `Enemy_RunStepAndCountDown` | Runs the handler of the enemy's step; in the first four it takes note of the players, in steps 2 and 3 it picks a target, and at sub-step 0 it gets its body ... |
| `Enemy_StepGetUpAgain` | Gets up again: motion 0x1A, and what is missing of the byte at 0xBBB falls by a tenth, to 25 at least |
| `Thanatos_StepDie` | Dies: takes no more hits, its set is marked dead and motion 0x13 starts; the player who hit it gets the hit |
| `Enemy_StepDropToFloor` | Lets go and falls: motion 0x1C moves it down until it is at the floor, then motion 0x1D ends the fall and its target is told (hand_actor_over_to_target) |
| `Crow_CheckDiveEnd` | A diving crow, each frame: ends the dive when it touches a character, catches one it can hold, is lower than its target's head, or has a wall or the floor in ... |
| `Enemy_CheckDiveEnd` | Crow_CheckDiveEnd for another flying enemy: it stops lower than bone 0xB of its target |
| `TentacleTip_MoveByRoot` | Moves it by its motion's root, turned by its heading and stretched by its scale; in action 2, step 0 by its reach |
| `Zombie_StepLunge` | A lunge: until frame 74 it goes forward by the table's length for its strength; from frame 76 on it can be hit again |
| `Zombie_PickHeadTurn` | Where a zombie turns its head: to its target when track is set and the target is seen within 2000 and not behind, else straight on |

### [enemy_updates_and_starts_f2.c](enemy_updates_and_starts_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Crow_UpdateF2` | Updates a crow for one frame: hits, the step of its action, movement, knockbacks and the message of the frame |
| `Enemy49_Update` | Updates an enemy of type 49 for one frame, as Crow_UpdateF2 does a crow |
| `Enemy48_TakeHit` | Takes the hit of an enemy of type 48: it lets go, loses health and starts action 3; the set is marked dead when it died of it |
| `Enemy_StartHidden` | Starts an enemy that stays hidden until its step shows it; one of a dead set has no health, and tells the script so |
| `Enemy35_Start` | Starts an enemy of type 35: standing, or dead or dying as its set says |
| `Hit_RollDamage` | The damage of a hit: a chance row by weapon and difficulty, twice as much under rule 8, times the attacker's D_0023B790 |
| `Enemy_StartOnType44` | Starts an enemy of type 15 or 42: looks for the enemy of type 44 it belongs to, and goes dead when there is none |
| `Enemy_StepGrowOnType44` | Stays at one of three places at the head of its type 44, growing to its full size; hides once that enemy does something else |
| `Enemy_AdvanceTracksAndLoop` | Goes on with every motion track; a track that ended starts motion 2 (or 0 after motion 3), blended over 8 frames |

### [enemy_updates_and_steps_f2.c](enemy_updates_and_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_IsSet` | Whether event flag n is set |
| `Enemy11_Update` | Updates enemies of types 11 and 14, which cannot be hurt: one motion runs on, a random one of eight is mixed in and out |
| `Thanatos_Update` | Updates Thanatos: his target, hits, step and parts, how he moves, and his breath every half second |
| `Enemy48_StepSpinAndDrift` | Enemy type 48 comes to between 50 and 100 units above the floor and drifts ahead, spinning at one speed and then at another, until its flag is set |
| `Enemy16_StepLungeToBank` | Lunges at the nearer one of two spots, faces its target there as far as the place allows, and grabs whom it touches on the way |
| `Enemy18_SetStepTimer` | Sets how long the step that has just begun takes, by chance within limits of its own for each, and chooses which way to turn |
| `AlphaHunter_StepJumpIn` | Waits out of sight until its set is let out, then jumps in the way it faces, lands and goes on |
| `Caterpillar_StepRise` | Rises towards its target and turns to it, comes down again, and strikes when a player is near |

### [enemy_with_joined_parts_f2.c](enemy_with_joined_parts_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy44_Update` | Updates an enemy of type 44 for one frame: hits, the step of its action, movement, knockbacks and the message of the frame |
| `Enemy44_CheckScriptedDeath` | Once its event flag is set, the enemy lets go of who it holds, kills the two joined to it and starts to die |
| `Enemy44_HurtFirstPart` | Takes n off the health of the first enemy joined to it (n below 0: in percent), and tells the others |
| `Enemy44_HurtSecondPart` | Takes n off the health of the second enemy joined to it, or, when refill is not 0, gives it n percent (at least 25) of its set's health |
| `Enemy44_StepGrabMotion` | Starts its grab with a sound; at its end it goes on as it likes, and a target it has caught is held |

### [knockback_pairs.c](knockback_pairs.c)

### [knockback_pairs_f1.c](knockback_pairs_f1.c)

**File 1 only.**

### [knockback_pairs_f2.c](knockback_pairs_f2.c)

**File 2 only.**

### [low_detail_zombie.c](low_detail_zombie.c)

Far-off zombies drawn as simple walking models (enemy type 37), so a crowd costs little to draw.

| Function | What it does |
|---|---|
| `CrowdProp_DrawSwayGroup` | Draws the swaying props belonging to t's crowd slice under a fixed directional light |
| `LowZombie_DrawCrowd` | Evaluates the six bone rotation and translation curves for each low-detail zombie in t's slice and draws it |

### [low_detail_zombie_f1.c](low_detail_zombie_f1.c)

**File 1 only.** Far-off zombies drawn as simple walking models (enemy type 37), so a crowd costs little to draw.

| Function | What it does |
|---|---|
| `Crowd_TakeRecord` | Takes the next of the crowd's 32 records, clears it and puts an id in it |
| `Crowd_PickRandomPointAhead` | Sets out to a random distance, 0.3 to 0.99 of radius, in the direction heading |

Drafts that do not match the game yet: `func_00663560`.

### [low_zombie_update_crowd_f1.c](low_zombie_update_crowd_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `LowZombie_UpdateCrowd` | Allocates and places the group's low-detail zombies on its first frame, then steps their curves and wandering |
| `tick_six_node_curve_phases_and_random_heading_wander` | The crowd's frame step: advances each of its low-detail zombies' six node curves (twice a frame at half rate, wrapping where a curve ends), and wanders them: ... |

### [scissortail_step_leap_f2.c](scissortail_step_leap_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Scissortail_StepLeap` | Leaps at its target: takes off, flies in an arc, and lands or falls off a wall |

### [surface_steering_f2.c](surface_steering_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `F32_Times` | The product, the first one first |
| `Scissortail_SteerOffSurface` | Turns away from a wall, or from the lower end of the one it is on, along it |
| `Licker_SteerOffSurface` | Turns away from a wall, or from an end of the one it is on |

Made by `tools/signs.py`.
