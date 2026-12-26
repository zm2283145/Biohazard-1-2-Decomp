# Type 58

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **type 58**

**This folder:** Enemy type 58; which thing it is, is not known yet. It is an object in the room that the right weapon destroys.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [enemy58_break_with_light_f2.c](enemy58_break_with_light_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_IsSet` | Whether event flag n is set |
| `Enemy58_BreakWithLightB` | Breaks with a flash: the burst and the light, the shots that go off, its event flag, and a wait before it is gone |

### [hit_shapes_f1.c](hit_shapes_f1.c)

**File 1 only.**

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [type_58_f1.c](type_58_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `update_actor_6d75d0_response_state` | Its frame: runs the function of its current action and queues it for this frame's later work, unless it has no shadow or no health left |
| `initialize_actor_6d75d0_variant_zero` | Sets variant 0 up: visible, without a shadow, and back 60, 60, 90 or 120 seconds after it is destroyed, by the difficulty |
| `initialize_actor_6d75d0_variant_one` | Sets variant 1 up: hidden, with event flag 0x2D and its two room objects not looked up yet |
| `initialize_actor_6d75d0_variant_two_flag` | Sets variant 2 up: visible, without a shadow, with event flag 0x2C |
| `tick_actor_6d75d0_active_variant` | Action 1, whole: runs its variant's function, and the one for a hit when it was hit; without health left it starts action 2 |
| `tick_actor_6d75d0_active_resource_pair_visibility_candidate` | Variant 1, whole: looks up the room's object models 0 and 1 once, then keeps the first at 1 and the second at 0 in D_00470930 |
| `admit_actor_6d75d0_resource_flag10` | Answers a hit: a weapon (0x142) with flag 0x10 that does any damage (0x138) destroys it, and the others are told |
| `dispatch_actor_6d75d0_response` | Action 2, being destroyed: runs its variant's function |
| `Enemy58_DestroyStep` | Variant 0, being destroyed: an effect and the sound of byte 0xBAD, then action 3 once the sound's time is over (half as many frames when gOptionsHalfRate is ... |
| `dispatch_actor_6d75d0_recovery` | Action 3, destroyed: runs its variant's function |
| `Enemy58_RestoreStep` | Variant 0, destroyed: gets its health back after the seconds of byte 0xBAC, tells the others and goes back to action 1; with 0 seconds it stays destroyed |
| `tick_actor_6d75d0_variant_one_terminal_resource_pair_candidate` | Variant 1, destroyed: hidden without health; keeps the room's object model 0 at 0 and model 1 at 1 in D_00470930 |
| `tick_actor_6d75d0_variant_two_terminal` | Variant 2, destroyed: hidden without health |
| `actor_6d75d0_variant_callback_original` | For the variants that have nothing to do in an action |

### [type_58_2_f1.c](type_58_2_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Enemy58_Init` | Action 0, setting up: its matrix, flags and timers, then its variant's own part, its shadow and collision sphere by two bytes of its set; it starts destroyed ... |
| `tick_variant_one_response` | Variant 1, being destroyed: an effect, a light, the sound of byte 0xBAD and its event flag, then action 3 once the sound's time is over (half as many frames ... |

### [type_58_3_f1.c](type_58_3_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_variant_two_response` | Variant two of the 0x6D75D0 actor: on entry spawns its death effect and light, arms the timer of its contact descriptor and sets the event flag; then counts ... |

### [type_58_run_actions_f2.c](type_58_run_actions_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy58_RunBreakAction` | Breaks: runs the function of its variant, and cannot be hit any more |
| `Enemy58_RunBrokenAction` | Is broken: runs the function of its variant, and cannot be hit |
| `Enemy58_HideOnceBroken` | Once: hides it and takes its health |

Made by `tools/signs.py`.
