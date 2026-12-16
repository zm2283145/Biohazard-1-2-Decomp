# Pool

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [effects](..) > **pool**

**This folder:** Creating, linking and updating effects.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [pool.c](pool.c)

| Function | What it does |
|---|---|
| `func_00620280` | A free effect in list (where: 0 first, 1 last, 2 after at, 3 before at) |
| `append_render_work_to_bank_tail` | Puts p first in list |
| `prepend_render_work_to_bank_head` | Puts p last in list |
| `insert_render_work_after_anchor` | Puts p before at in list |
| `insert_render_work_before_anchor` | Puts p after at in list |
| `create_render_work_for_resolved_resource_candidate` | A new effect of model id (none when it isn't loaded) |
| `initialize_render_work_child_matrix_records_candidate` | Starts effect p from its definition: makes a part for each one it lists, as long as parts are free; the ones mask leaves out get flag 0x800 |
| `release_render_work_child_matrix_records_candidate` | Frees effect p's parts |
| `adjust_child_position_relative_to_camera_candidate` | Moves part e of effect o by s toward the camera, and keeps the result as where the effect is drawn (unk1E4) |
| `create_child_render_work_and_optional_parent_matrix_candidate` | A new effect id (variant) with flags and update, at ofs (from m when given: the effect keeps a copy of it); mask says which of its parts show |
| `create_child_render_work_with_default_callback_tail_adapter_candidate` | create_child_render_work_and_optional_parent_matrix_candidate with update_sampled_effect as the update |
| `func_006206F0` | Runs the update of every effect in list |
| `func_00620610` | Takes a free effect part (of the 0x100 at D_00306590.unk84); NULL when none is free |
| `create_render_work_with_callback_and_owner_candidate` | A new effect in list `list` drawn by D_00341EB0, with update, b and owner |

### [pool_f1.c](pool_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `sample_child_transform_into_matrix_work_candidate` | Samples one child part's scale, translation and angles from the effect's scene track and places them in the part's transform; returns 1, or 0 when there is no ... |
| `compose_child_matrix_from_parent_camera_flags_and_pose_candidate` | Builds the matrix of an effect's child part from its scale, angles and position, turned by its parent's matrix or the camera's, and moved by the parent's ... |
| `Eff_QueueParts` | Queues each active child part of a multi-part effect for camera-sorted drawing |
| `Eff_SampleChildTrack` | Samples a child part's tracks and applies the parent effect's offset, angle, scale, and camera-offset flags |

### [pool_f2.c](pool_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00626B80` | Queues the render works of both banks |
| `queue_render_children` | Queues every child of a render work that is flagged, with its position moved by the position of the record the work follows |
| `queue_render_works` | Goes through the list of render works: for each visible one whose owner (if any) is drawn, queues it by its flags: with 0x8000 and 0x2000 it queues its ... |
| `queue_render_works_bank_one` | Queues every visible render work of list bank one for drawing: by explicit order when its flag 0x10000 is set, otherwise by camera distance at its position ... |
| `adjust_child_position_relative_to_camera_candidate` | Moves an effect's child s units along the line from the camera to it, and keeps the result as where the effect is drawn |

### [pool_2.c](pool_2.c)

| Function | What it does |
|---|---|
| `func_006200C0` | Empties the pool: links the 168 effects into the free list, clears both lists and frees the effect parts |
| `func_00620530` | Takes an effect out of its list and puts it last in the free list; always returns 1 |
| `func_006201F0` | Frees every effect of a list |
| `enqueue_render_work_bank_zero` | Queues the visible effects of list 0 for drawing, by their distance from the camera; one with flag 0x2000 queues its parts instead, and one without flag 0x8000 ... |
| `queue_render_works_bank_one` | Queues the visible effects of list 1 for drawing: by their distance from the camera, or in a fixed order with flag 0x10000 |
| `enqueue_both_render_work_banks` | Queues both lists of effects for drawing |

### [pool_3.c](pool_3.c)

| Function | What it does |
|---|---|
| `func_00620670` | Frees an effect part and counts the free ones; prints a warning when there are more than 256 |
| `CpSnd_pause_on` | Runs the updates of the effects in lists 0 and 1 |

### [pool_4_f2.c](pool_4_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `create_child_render_work_and_optional_parent_matrix_candidate` | Creates a render work for a child effect with its own offset and an optional parent matrix; a resource without a track header is dropped again |

### [pool_5_f2.c](pool_5_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `compose_child_matrix_from_parent_camera_flags_and_pose_candidate` | Builds the matrix of an effect's part from its scale, angles and position, turned by the matrix the effect follows (or, with flag 0x800, to face the camera) ... |

Made by `tools/signs.py`.
