# Crow

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **crow**

**This folder:** Crow (type 5).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [actions_f1.c](actions_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Crow_IdlePeckOrLook` | Plays motion 5 or 0x1B once at random before picking the next idle step, or waits out its reaction timer when it notices a target |
| `Crow_DescendAndLand` | Levels the crow's roll and pitch while descending at 4.5 units a frame, switches to landing motion 8 near the floor, and enters action 1, step 0 once landed |
| `Crow_DropAndTakeOff` | Drops to its recorded floor height during motion 0x1A while accelerating upward, then switches to motion 7 and climbs into action 1, step 8 once its upward ... |
| `Crow_RecoilAndFlyOff` | Slides along glideYaw during the first half of hurt motion 0x12 and reverses direction for the second half, then starts motion 7 from frame 20 and enters ... |
| `Crow_WaitReleaseTakeOff` | Keeps the crow hidden until its enemy set is released and its start delay runs out, then sets its event flag, starts motion 7 from frame 20, picks a route ... |
| `Crow_DiveAndLand` | Dives from motion 0x19, lands on groundY in motions 0x14 and 0x16, and resumes step 8 |
| `Crow_TakeHit` | Applies incoming hit damage, spawns feathers, and routes the crow to hurt, knockdown, or death |
| `Crow_PeckGrabbedPlayer` | Latches onto a player in motionKind 0xB0 near bone 0x15, pecks up to three cycles with feather effects (motions 14 and 9), releases with grabAnswer 0x63 in ... |

### [crow.c](crow.c)

| Function | What it does |
|---|---|
| `dispatch_variant_e_primary_one_after_shared_target_work_candidate` | Action 1: looks for its target and runs the step |
| `variant_e_idle_motion0` | Action 1, step 0 |
| `variant_e_motion1_boundary` | Action 1, step 1 |
| `variant_e_motion2_boundary` | Action 1, step 2 |
| `variant_e_motion6` | Action 1, step 6 |
| `variant_e_motion7_frame20_pause` | Action 1, step 7 |
| `func_005B1600` | Action 1, step 10 |
| `func_005B1E70` | Action 1, step 13 |
| `func_005B2000` | Action 2: runs the step (jtbl_006D7FE8) |
| `resolve_variant_e_contact_actor` | Takes the player or NPC the thing's contact record names (its type and number at 0x117 and 0x118) as its target; returns 0 when there is none |
| `dispatch_variant_e_reaction_state_and_embedded_motion10_candidate` | Action 3: raises flag 0x10 of its set and runs the step (jtbl_006D8000) |
| `func_005B2FE0` | Action 3, step 0 |
| `tick_motion_chain` | Action 3, steps 1 and 2 |
| `func_005B3980` | Action 4: marks it as down (flags 0x201) and runs the step (jtbl_23A930) |
| `func_005B39C0` | Loops motion 0x15; step 5 starts it again |
| `func_005B3A60` | Action 5: runs the step (jtbl_006D8020) |
| `func_005B3A80` | Action 5, steps 0 and 1 |
| `hide_variant_e_actor` | Action 5, step 3 |
| `choose_variant_e_action` | Chooses what to do about its target |
| `variant_e_transition_field_reads_without_state_mutation` | Does nothing: it reads the sub-step of a moving enemy with a target and drops it |
| `initialize_variant_e_transition_counters_candidate` | Sets the timers a step starts with: action 1 lasts a random time at step 0 and 2 to 10 seconds at step 8 |
| `func_005B4530` | Starts action 3 for a hit of strength k (0 to 2): steps 0 to 2 on the ground, 3 to 5 in the air |
| `func_005B45C0` | Starts action 3 at step 6 on the ground, or 7 in the air |
| `set_variant_e_flags` | Shows one of the first two model parts and hides the other, by the motion and, for three motions, its frame |
| `apply_root_translation` | Moves the crow by its motion's step, turned by its heading and scaled |

### [crow_2.c](crow_2.c)

| Function | What it does |
|---|---|
| `variant_e_motion3_boundary` | Plays motion 3: picks the next state at the end of a loop, or waits and then goes for a target that has come within 0xFA |
| `variant_e_motion4_boundary` | The same as variant_e_motion3_boundary, with motion 4 |
| `query_variant_e_support_below_actor` | Returns the height of the floor under the actor when something blocks the line 3000 units straight down, else -1 |
| `SetVector` | Sets a vector's x, y and z |
| `build_variant_e_rotation_from_three_unsigned_turn_angles_candidate` | The rotation matrix for three angles (0x10000 a turn) |

### [crow_3.c](crow_3.c)

| Function | What it does |
|---|---|
| `rotate_variant_e_followup_state_using_category_cycle_candidate` | Goes on to another step of action 1: from steps 0 to 6 one or two on, at random, in the round of three that unkB9F picks; from 7 up, step 9 |
| `choose_variant_e_state7_or_rotate_followup_candidate` | With a target: takes off (action 1, step 7), or rests on when its count for the target (unkBF8) is under 250 and unk12 is clear |
| `set_variant_e_action_and_initialize_transition_candidate` | Starts action act at step, keeps the old pair in unkBE8 and tells the other players |

Drafts that do not match the game yet: `Mot_ActionBlend`, `func_005B4600`.

Made by `tools/signs.py`.
