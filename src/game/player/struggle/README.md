# Struggle

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [player](..) > **struggle**

**This folder:** Breaking free of a grab (button mashing).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [struggle.c](struggle.c)

| Function | What it does |
|---|---|
| `Struggle_StepGrab1And2` | Runs grab steps 1 and 2 of action 5: loads the character's struggle count from D_006E7840 row 1 or 2, answers hits and button-mash exhaustion across sub-steps ... |
| `actor_action_five_primary_dispatch` | Runs a character's action 5 by its step, unless a motion change is pending |
| `actor_action_three_state64_resource_adapter` | In sub-step 0, turns the special item in hand into what it becomes; returns 0 |
| `service_action_five_metric_variant_71b990_and_recovery_state_seven` | Action 5 control: step 0 loads the button-mash count (0xCDD) from D_006E7840 and marks whether only 1 health was left; steps 2 to 4 lower it |
| `service_action_five_metric_71b9b8_and_recovery_state_eight` | The same with the counts in D_006E7868, ending from step 8 |
| `service_action_five_metric_71b9c0_and_recovery_state_seven` | The same with the counts in D_006E7870, ending from step 7 |
| `initialize_action_five_metric_from_71b9c8_and_latch_544_one_flag` | Action 5 control: step 0 loads the button-mash count (0xCDD) from D_006E7878 and marks (0xBA4 & 0x200) whether only 1 health was left; returns 0 |
| `initialize_action_five_metric_from_71b9d0_and_latch_544_one_flag` | The same with the counts in D_006E7880 |
| `service_action_five_metric_71b9f0_until_state_five_publication` | The same with the counts in D_006E78A0, without a step that ends the action here |
| `initialize_action_five_metric_from_71b9f8_and_latch_544_one_flag` | The same with the counts in D_006E78A8 |
| `service_action_five_metric_71ba00_until_state_five_publication` | The same with the counts in D_006E78B0 |
| `service_action_five_metric_71ba08_until_state_five_publication` | The same with the counts in D_006E78B8 |
| `service_action_five_metric_71ba18_and_recovery_state_six` | The same with the counts in D_006E78C8, ending from step 6 |
| `service_action_five_metric_71ba28_until_state_five_publication` | The same with the counts in D_006E78D8 |

### [struggle_f2.c](struggle_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00567830` | Returns 0 |
| `func_00568030` | Returns 0 |
| `func_00568080` | Steps the gauge unkCDD of a struggling actor: set from a table by character at step 0, counted down at steps 2 to 4 (at 4, with the gauge empty and health ... |
| `func_00568830` | Steps the gauge unkCDD of a struggling actor: set from a table by character at step 0, counted down at steps 2 to 4 (at 4, with the gauge empty and health ... |
| `func_005689B0` | Steps the gauge unkCDD of a struggling actor: set from a table by character at step 0, counted down at steps 2 to 4 (at 4, with the gauge empty and health ... |
| `func_00568B30` | The button mashing of a held character: step 0 sets the count unkCDD from D_00729008 by character and marks one with 1 health left (flag 0x200), steps 3 and 4 ... |
| `func_00568C40` | The button mashing of a held character: step 0 sets the count unkCDD from D_00729010 by character and marks one with 1 health left (flag 0x200), steps 3 and 4 ... |
| `func_00568D50` | Steps the gauge unkCDD of a struggling actor: set from a table by character at step 0, counted down at steps 2 to 4 (at 4, with the gauge empty and health ... |
| `func_00568E70` | At step 0 sets the actor's gauge unkCDD from a table by character and notes whether its health is 1 |
| `func_00568EF0` | Steps the gauge unkCDD of a struggling actor: set from a table by character at step 0, counted down at steps 2 to 4 (at 4, with the gauge empty and health ... |
| `func_00569010` | Steps the gauge unkCDD of a struggling actor: set from a table by character at step 0, counted down at steps 2 to 4 (at 4, with the gauge empty and health ... |
| `func_00569130` | Steps the gauge unkCDD of a struggling actor: set from a table by character at step 0, counted down at steps 2 to 4 (at 4, with the gauge empty and health ... |
| `func_00569450` | The button mashing of a held character: step 0 sets the count unkCDD from D_00729050 by character, steps 2 and 3 take its presses off and, at 0, go on to step ... |
| `func_00569530` | Steps the gauge unkCDD of a struggling actor: set from a table by character at step 0, counted down at steps 2 to 4 (at 4, with the gauge empty and health ... |

### [struggle_2.c](struggle_2.c)

| Function | What it does |
|---|---|
| `actor_action_three_state20_zero_stub` | Returns 0 |
| `service_action_five_metric_102_and_state_three_publish_ten` | Action 5 control: step 0 loads the button-mash count at 0xCDD for the character, steps 2 and 3 lower it |
| `service_action_five_flagged_metric_branch_and_recovery_states_six_ten` | Action 5 control: step 0 loads the button-mash count at 0xCDD and marks (0xBA4 & 0x200) whether only 1 health was left; steps 2 to 4 lower it |
| `service_action_five_high_bit_branch_five_seven_and_six_eight_recovery` | The same with steps 3 and 4, going on to step 7 or 5, and the action ending from steps 6 and 8 |
| `dispatch_action_five_metric_to_state_four_six_and_five_seven_recovery` | The same with steps 2 and 3, going on to step 6 or 4, and the action ending from steps 5 and 7 |
| `service_action_five_metric_to_state_three_five_and_four_six_recovery` | The same with step 2, going on to step 5 or 3, and the action ending from steps 4 and 6 |
| `func_00564DC0` | Returns 0 |
| `dispatch_action_five_twelve_states_with_ten_counter_clear_and_eleven_recovery` | The same with steps 2 to 6; used up in step 5 or 6 with more than 1 health left, step 10 follows, which takes the last health of a character marked at the start |
| `service_action_five_metric_high_bit_to_state_seven_and_six_recovery` | The same with steps 2 to 4, going on to step 7 or 5, and the action ending from step 6 |
| `service_action_five_metric_to_state_ten_and_eleven_recovery` | The same with only step 2: once the button-mash count at 0xCDD is used up, step 10 follows whatever the health |

### [struggle_3.c](struggle_3.c)

| Function | What it does |
|---|---|
| `actor_action_three_default_zero_stub` | (Does nothing.) |
| `actor_action_three_primary_dispatch` | Action 3: a motion change from outside sets flag 4 and ends it; otherwise, unless a zone takes the character, runs the handler of its step (act[1]) |
| `actor_action_three_substate_two_flag` | For a character in sub-step 2 whose unkCE2 has 0x80 and 0x40: sets 0x20, a count of 60 (120 at 60 fps) in unk31[1], and starts action 1; returns whether it did |

### [struggle_4_f2.c](struggle_4_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00567840` | Per-frame step of an action: takes a requested motion change, checks the zones, then runs the handler of the action's step |

Made by `tools/signs.py`.
