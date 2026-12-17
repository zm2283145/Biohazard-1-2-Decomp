# Enemies

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **enemies**

**This folder:** One folder or file per enemy, and what they share.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [alpha_hunter/](alpha_hunter) | Alpha hunter, MA-124 (type 22) | 110 |
| [caterpillar/](caterpillar) | Giant caterpillar (type 10) | 70 |
| [cocoon/](cocoon) | Moth cocoon holding a victim (type 38) | 9 |
| [common/](common) | What enemies share: distances, picking a target, getting up again | 34 |
| [common_update/](common_update) | Turning, timers and which machine runs an enemy online | 111 |
| [crow/](crow) | Crow (type 5) | 40 |
| [crowd/](crowd) | Flat zombies that fill out crowds (type 17) | 3 |
| [dog/](dog) | Cerberus, the zombie dog (type 2) | 81 |
| [g_mutant/](g_mutant) | G-Mutant (type 29) | 66 |
| [gamma_hunter/](gamma_hunter) | Gamma hunter (type 23) | 45 |
| [giant_bee/](giant_bee) | Giant bee (type 6) | 102 |
| [giant_moth/](giant_moth) | Giant moth (type 9) | 35 |
| [giant_spider/](giant_spider) | Giant spider (type 7) | 81 |
| [leechman/](leechman) | Leechman (type 27) | 63 |
| [licker/](licker) | Licker (type 0) | 114 |
| [neptune_shark/](neptune_shark) | Mutant shark Neptune (type 26) | 21 |
| [placement/](placement) | Placing the room's enemies, and running them every frame | 19 |
| [queen_leech/](queen_leech) | Queen leech (type 19) | 41 |
| [regis_licker/](regis_licker) | Regis Licker (type 20) | 35 |
| [rusted_rods/](rusted_rods) | Cluster of rusted steel rods (type 56) | 13 |
| [scissortail/](scissortail) | Scissortail (type 36) | 76 |
| [severed_arms/](severed_arms) | Pair of severed arms (type 59) | 39 |
| [targeting/](targeting) | Angles, distances and choosing who to attack | 40 |
| [tentacle_tip/](tentacle_tip) | Severed tentacle tip (type 55) | 51 |
| [thanatos/](thanatos) | Thanatos Tyrant (type 43) | 51 |
| [type_30/](type_30) | Enemy type 30, not identified | 63 |
| [type_58/](type_58) | Enemy type 58, not identified | 17 |
| [type_60/](type_60) | Enemy type 60, not identified | 12 |
| [zombie/](zombie) | Zombie (type 1) | 602 |

## Files here

### [default_enemy_f1.c](default_enemy_f1.c)

**File 1 only.** Fallback for every type without its own code.

| Function | What it does |
|---|---|
| `initialize_model_work_bank_motion64_then_advance_unit_step_candidate` | Runs the enemy for a frame: the first time it appears in motion 0x64, after that the motion runs on |

### [enemies.c](enemies.c)

| Function | What it does |
|---|---|
| `func_0055F470` | When the current actor is a thing of kind 0x13, puts o at its bone 17, with that bone's matrix |

### [enemies_f2.c](enemies_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0057C900` | Runs the step of its own that an enemy of kind 0, 6, 7 or 0x24 has |
| `func_0057D430` | Hides the enemy and sets byte 0xC48 by its kind |
| `func_00679440` | Runs the D_00726A60 handler for the enemy's current step while its target stays in state 0xB0; when the target leaves that state during steps 2 to 5, gives up ... |
| `func_007140B0` | Tells whether byte 2 of an enemy set (the enemy type) is one of the eleven kinds listed |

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
| `func_006632D0` | Takes the next of the crowd's 32 records, clears it and puts an id in it |
| `generate_random_radius_heading_offset_with_uninitialized_local_y` | Sets out to a random distance, 0.3 to 0.99 of radius, in the direction heading |
| `LowZombie_UpdateCrowd` | Allocates and places the group's low-detail zombies on its first frame, then steps their curves and wandering |

Made by `tools/signs.py`.
