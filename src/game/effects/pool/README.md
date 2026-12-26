# Pool

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [effects](..) > **pool**

**This folder:** Smoke, sparks, blood and the like: making each effect, keeping it in the list, and moving it on each frame.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [eff_queue_parts_f1.c](eff_queue_parts_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Eff_QueueParts` | Queues each active child part of a multi-part effect for camera-sorted drawing |
| `Eff_SampleChildTrack` | Samples a child part's tracks and applies the parent effect's offset, angle, scale, and camera-offset flags |

### [pool.c](pool.c)

| Function | What it does |
|---|---|
| `Effect_Alloc` | A free effect in list (where: 0 first, 1 last, 2 after at, 3 before at) |
| `Effect_LinkAtHead` | Puts p first in list |
| `Effect_LinkAtTail` | Puts p last in list |
| `Effect_LinkBefore` | Puts p before at in list |
| `Effect_LinkAfter` | Puts p after at in list |
| `Effect_AllocForId` | A new effect of model id (none when it isn't loaded) |
| `Effect_InitParts` | Starts effect p from its definition: makes a part for each one it lists, as long as parts are free; the parts its mask leaves out get flag 0x800 |
| `Effect_ReleaseParts` | Frees effect p's parts |
| `Effect_PushPartTowardCamera` | Moves part e of effect o by s toward the camera, and keeps the result as where the effect is drawn |
| `Effect_Spawn` | A new effect id (variant) with flags and update, at ofs (from m when given: the effect keeps a copy of it); mask says which of its parts show |
| `Effect_SpawnStandard` | Spawns an effect with the standard sampled update as its update function |
| `Effect_UpdateList` | Runs the update of every effect in list |
| `Effect_TakePart` | Takes a free effect part from the pool of 256; NULL when none is free |
| `Effect_SpawnWithOwner` | A new effect in list `list`, drawn by the standard effect drawer, with update, b and owner |

### [pool_f1.c](pool_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Effect_SamplePartPose` | Samples one child part's scale, translation and angles from the effect's scene track and places them in the part's transform; returns 1, or 0 when there is no ... |
| `Effect_BuildPartMatrix` | Builds the matrix of an effect's child part from its scale, angles and position, turned by its parent's matrix or the camera's, and moved by the parent's ... |

### [pool_f2.c](pool_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_QueueBothListsF2` | Queues the effects of both banks |
| `Effect_QueueParts` | Queues every child of a effect that is flagged, with its position moved by the position of the record the work follows |
| `Effect_QueueList0F2` | Goes through the list of effects: for each visible one whose owner (if any) is drawn, queues it by its flags: with 0x8000 and 0x2000 it queues its children, ... |
| `Effect_QueueList1` | Queues every visible effect of list bank one for drawing: by explicit order when its flag 0x10000 is set, otherwise by camera distance at its position (shifted ... |
| `Effect_PushPartTowardCamera` | Moves an effect's child s units along the line from the camera to it, and keeps the result as where the effect is drawn |

### [pool_create_child_f2.c](pool_create_child_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_Spawn` | Creates a effect for a child effect with its own offset and an optional parent matrix; a resource without a track header is dropped again |
| `Effect_SamplePartPose` | Samples one child part's scale, translation and angles from the effect's scene track and places them in the part's transform (File 2 turns the translation in ... |
| `Eff_SampleChildTrack` | Samples a child part's tracks and applies the parent effect's offset, scale, angle and camera-offset flags (File 2 scales the translation too, before turning ... |

### [pool_free_part_and_update.c](pool_free_part_and_update.c)

| Function | What it does |
|---|---|
| `Effect_FreePart` | Frees an effect part and counts the free ones; prints a warning when there are more than 256 |
| `Effect_UpdateAll` | Runs the updates of the effects in lists 0 and 1 |

### [pool_place_part_f2.c](pool_place_part_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_BuildPartMatrix` | Builds the matrix of an effect's part from its scale, angles and position, turned by the matrix the effect follows (or, with flag 0x800, to face the camera) ... |

### [pool_reset_free_and_queue.c](pool_reset_free_and_queue.c)

| Function | What it does |
|---|---|
| `Effect_ResetPool` | Empties the pool: links the 168 effects into the free list, clears both lists and frees the effect parts |
| `Effect_Free` | Takes an effect out of its list and puts it last in the free list; always returns 1 |
| `Effect_FreeAllInList` | Frees every effect of a list |
| `Effect_QueueList0` | Queues the visible effects of list 0 for drawing, by their distance from the camera; one with flag 0x2000 queues its parts instead, and one without flag 0x8000 ... |
| `Effect_QueueList1` | Queues the visible effects of list 1 for drawing: by their distance from the camera, or in a fixed order with flag 0x10000 |
| `Effect_QueueBothLists` | Queues both lists of effects for drawing |

Made by `tools/signs.py`.
