# Giant moth

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **giant moth**

**This folder:** Giant moth (type 9).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [hit_shapes_f1.c](hit_shapes_f1.c)

**File 1 only.**

### [moth_f1.c](moth_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Moth_Update` | Runs the moth for one frame |
| `Moth_Init` | Action 0 |
| `Moth_Move` | Action 1 |
| `Moth_Idle` | Action 1, step 0 |
| `Moth_LeaveWall` | Action 1, step 1 |
| `Moth_GlideToSentPose` | Action 1, step 4 |
| `Moth_Attack` | Action 2 |
| `Moth_Hurt` | Action 3 |
| `Moth_HurtOnWall` | Action 3, step 0 |
| `Moth_KnockedOffWall` | Action 3, step 1 |
| `Moth_KnockedOffWallFast` | Action 3, step 2 |
| `Moth_HurtInAir` | Action 3, step 3 |
| `Moth_HurtInAir2` | Action 3, step 4 |
| `Moth_HurtInAir3` | Action 3, step 5 |
| `Moth_DieOnWall` | Action 3, step 7 |
| `Moth_Gone` | Action 4 |
| `Moth_Hide` | Action 4, step 0 |
| `Moth_ChangeAction` | Remembers the action and starts action 1: leaving the wall if it was idle, else idling |
| `Moth_FinishIdle` | Moth_ChangeAction, once it has seen a target |
| `Moth_ChooseAction` | Chooses what a flying moth does next: attacks a target in reach, else flies on (step 2 or 3, at random) |
| `Moth_SetAction` | Starts an action at a step |
| `Moth_StartTimers` | Sets the timers for the action it is starting: idling and leaving the wall take a random time |
| `Moth_ChooseHurtStep` | Chooses the step of action 3 for a hit it survives, by how hard it was (parts2[0], 0 to 2) |
| `Moth_ChooseDeathStep` | Chooses the step of action 3 for a hit that kills it: in the air or on the wall |
| `Moth_SetMotion` | Starts a motion unless it is playing already, blending into it when moving or gone |
| `Moth_KeepMotion` | Starts a motion without blending, or plays it on when it is playing already |
| `Moth_HurtMotion` | The motion for a hit in the air: by how hard it was, where it landed and which side the attacker is on |
| `Moth_SideStep` | Drops off the wall to whichever side has more room (other motions when it is falling already) |
| `Moth_ProbeWall` | Looks for a wall within reach, at an angle to its heading |
| `Moth_EmitEffectAndShot` | Every 60 frames while idle and every 15 otherwise, spawns an effect, fires a shot from bone 3 and requests a sound |

Drafts that do not match the game yet: `Moth_StayOutsideWalls`.

### [moth_die_in_air_f1.c](moth_die_in_air_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Moth_FlyAndPerch` | Action 1, step 2 |
| `Moth_SwoopAcrossPit` | Action 1, step 3 |
| `Moth_DiveAttack` | Action 2, step 0 |
| `Moth_DieInAir` | Action 3, step 6 |
| `Moth_TakeHit` | Answers a hit, starts the hurt or death step (or knockback slots), and raises event flag 0x4F on death |

### [pit_f1.c](pit_f1.c)

**File 1 only.**

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

Made by `tools/signs.py`.
