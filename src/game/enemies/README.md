# Enemies

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **enemies**

**This folder:** One folder or file per enemy, and what they share.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [alpha_hunter/](alpha_hunter) | Alpha hunter, MA-124 (type 22) | 119 |
| [caterpillar/](caterpillar) | Giant caterpillar (type 10) | 78 |
| [cocoon/](cocoon) | Moth cocoon holding a victim (type 38) | 9 |
| [common/](common) | What enemies share: distances, picking a target, getting up again | 50 |
| [common_update/](common_update) | Turning, timers and which machine runs an enemy online | 146 |
| [crow/](crow) | Crow (type 5) | 52 |
| [crowd/](crowd) | Flat zombies that fill out crowds (type 17) | 4 |
| [dog/](dog) | Cerberus, the zombie dog (type 2) | 93 |
| [g_mutant/](g_mutant) | G-Mutant (type 29) | 71 |
| [gamma_hunter/](gamma_hunter) | Gamma hunter (type 23) | 55 |
| [giant_bee/](giant_bee) | Giant bee (type 6) | 107 |
| [giant_moth/](giant_moth) | Giant moth (type 9) | 35 |
| [giant_spider/](giant_spider) | Giant spider (type 7) | 78 |
| [leechman/](leechman) | Leechman (type 27) | 63 |
| [licker/](licker) | Licker (type 0) | 128 |
| [neptune_shark/](neptune_shark) | Mutant shark Neptune (type 26) | 22 |
| [placement/](placement) | Placing the room's enemies, and running them every frame | 25 |
| [queen_leech/](queen_leech) | Queen leech (type 19) | 41 |
| [regis_licker/](regis_licker) | Regis Licker (type 20) | 35 |
| [rusted_rods/](rusted_rods) | Cluster of rusted steel rods (type 56) | 14 |
| [scissortail/](scissortail) | Scissortail (type 36) | 88 |
| [severed_arms/](severed_arms) | Pair of severed arms (type 59) | 39 |
| [targeting/](targeting) | Angles, distances and choosing who to attack | 46 |
| [tentacle_tip/](tentacle_tip) | Severed tentacle tip (type 55) | 51 |
| [thanatos/](thanatos) | Thanatos Tyrant (type 43) | 65 |
| [type_30/](type_30) | Enemy type 30, not identified | 64 |
| [type_58/](type_58) | Enemy type 58, not identified | 17 |
| [type_60/](type_60) | Enemy type 60, not identified | 12 |
| [zombie/](zombie) | Zombie (type 1) | 633 |

## Files here

### [default_enemy_f1.c](default_enemy_f1.c)

**File 1 only.** Fallback for every type without its own code.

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

### [knockback_pairs.c](knockback_pairs.c)

### [knockback_pairs_f1.c](knockback_pairs_f1.c)

**File 1 only.**

### [knockback_pairs_f2.c](knockback_pairs_f2.c)

**File 2 only.**

### [low_detail_zombie.c](low_detail_zombie.c)

Low-detail zombie (type 37).

| Function | What it does |
|---|---|
| `CrowdProp_DrawSwayGroup` | Draws the swaying props belonging to t's crowd slice under a fixed directional light |
| `LowZombie_DrawCrowd` | Evaluates the six bone rotation and translation curves for each low-detail zombie in t's slice and draws it |

### [low_detail_zombie_f1.c](low_detail_zombie_f1.c)

**File 1 only.** Low-detail zombie (type 37).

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

Made by `tools/signs.py`.
