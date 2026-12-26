# Cocoon

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **cocoon**

**This folder:** The moth cocoon that holds a victim (enemy type 38): it hangs there, an event opens it, and it fades away.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [cocoon_f1.c](cocoon_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `dispatch_five_linked_actor_visibility_sequence_states` | Runs the actor's action from a table of five |
| `initialize_linked_sequence_actor_flags_timers_and_saved_completion_state` | Sets up an enemy that waits for a sequence, hidden and in action 4 when its enemy set says the sequence has already run |
| `dispatch_linked_sequence_or_timed_fallback_by_secondary_byte` | A linked sequence actor: follows its actor in step 0, else fades out by itself |
| `advance_fallback_sequence_and_enable_selected_parts_after_signed_timer` | Fades a linked sequence and, when its timer runs out, shows the parts a mask chooses |
| `tick_fade_linked_sequence` | Advances a linked sequence's animation and ends the actor's action when it finishes; after the frame threshold the colour fades out evenly and the actor hides ... |
| `fade_linked_sequence_rgba` | Lowers the object's colour by a fixed step each call and, once it is dark, hides the object and moves it on |
| `Cocoon_Hide` | Hides the actor |
| `select_linked_sequence_motion_with_signed_selector_and_zero_blend_arguments` | Starts a motion on all layers without a blend |
| `set_seven_sequence_part_visibility_bytes_from_mask_38` | Shows parts 3 to 5 of the model and hides 0, 1, 2 and 6 |

Made by `tools/signs.py`.
