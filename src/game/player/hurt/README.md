# Hurt

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [player](..) > **hurt**

**This folder:** Falling, getting up, being shoved and dying.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [char_step_terminal_motion.c](char_step_terminal_motion.c)

| Function | What it does |
|---|---|
| `Char_StepTerminalMotion` | Starts terminal death motion 0x1043 or 0x1044 from torso orientation (or sub-step 1..2) and ticks its tracks |

### [hurt.c](hurt.c)

| Function | What it does |
|---|---|
| `enter_secondary_three_forced_zero_health` | Sets up an actor forced to zero health: flags it, drops its held items and moves it to action 4 |
| `Char_RestoreBaseMotion` | Clears the character's status (Char_Recover 3) and puts it back in action 1, step 0 with motion 0x2050 |
| `Char_StepGetUp` | Plays the get-up motion after a fall, cut short when in danger, and returns to the idle state |
| `Char_StepFallAndKnockDown` | Jumps up (8 a frame, falling by 3 a frame each frame; both halved at the full frame rate), drops to 40 above the floor, plays the landing motion 0x1042 with ... |
| `Char_StepDoorHit` | Walks to the door spot, plays the door motion and applies the knock and damage on its hit frame |
| `Char_StepSideDrop` | Turns with or against the actor in contact, plays the drop motions for its front or back and ends in substate 0x4A |
| `Char_StepShoved` | Turns to face the actor in contact, plays the shove reaction for its side, then knocks the character down |
| `tick_related_actor_facing_motion_then_inverse_quarter_turn_response_candidate` | File 2 sets move flag 0x10 too, keeps its fields 0x18 later (two fewer at 0x544) and knocks down with its own routine |
| `Char_StepDeathFall` | Plays the fall of a character without health, then its lying motion; our own also plays a sound |
| `delegate_terminal_actor_motion_to_directional_response_with_reverse_yaw_vector_candidate` | A player dying as if hit from behind: leaves its room, plays our own player's sound 0, sets the hit's direction to half a turn off its heading and leaves the ... |
| `Char_StepZeroHpCrawl` | Steps action 4 step 0 at zero health: plays the fall-to-crawl motion (0x1024..0x1026), transitions into front or back crawling (0x1043/0x1044) with crawlTimer ... |

### [hurt_f1.c](hurt_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_secondary_three_surface_selected_fall_land_or_model_sink_sequence_candidate` | Runs a character's drop onto a surface: it looks at the floor under it to choose a fall, a landing or a sinking motion, plays it, and ends with the character ... |

### [hurt_2.c](hurt_2.c)

| Function | What it does |
|---|---|
| `enter_zero_health_stop_then_tick_animation_with_root_delta_cleared_candidate` | Sets up an actor whose health is gone, then ticks its animation with its root movement cleared |
| `tick_secondary_three_motion_30C` | Cries out, plays motion D_006D5818 and goes on to step 0x81 |
| `tick_related_actor_148_149_reverse` | Hit by the character 0x148 and 0x149 name: turns its back to it and plays the reaction of its motion set, then goes on to step 0x4A. Without such a character ... |
| `tick_related_actor_14A_14B_facing` | As tick_related_actor_facing_motion for the character 0x14A and 0x14B name, with other motions, and o stands up again |
| `tick_related_actor_facing_alternate` | As tick_related_actor_facing_motion, with the motions of D_006D6EB0 |

### [hurt_3_f1.c](hurt_3_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `secondary_three_response_alias_to_directional_ballistic_handler_candidate` | Only passes on to Char_StepStruck |
| `secondary_three_second_response_alias_to_directional_ballistic_handler_candidate` | Only passes on to Char_StepStruck |
| `hide_zero_health_actor_and_publish_authority_event_zero_for_action_four_variant_candidate` | Takes a dead character out of the game: hidden, health 0, its status set and its movement stopped |
| `hide_zero_health_actor_and_publish_authority_event_zero_second_entry_candidate` | The same again |
| `hide_zero_health_actor_and_publish_authority_event_zero_third_entry_candidate` | The same again |

### [hurt_4_f1.c](hurt_4_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `hide_zero_health_actor_without_authority_event_zero_publication_candidate` | Takes a dead character out of the game: hidden, health 0, its status set and its movement stopped; a player also leaves the room |
| `enter_zero_health_terminal_actor_and_request_authority_sound_zero_variant_candidate` | Sets up an actor whose health is gone: flags it, stops its motion, requests its room owner and plays its death sound |
| `enter_zero_health_terminal_actor_and_request_authority_sound_zero_second_variant_candidate` | The same as enter_zero_health_terminal_actor_and_request_authority_sound_zero_variant_candidate |

### [hurt_5.c](hurt_5.c)

| Function | What it does |
|---|---|
| `enter_zero_health_action_four_and_publish_authority_event_zero_once_candidate` | A player dying without a motion: health 0, leaves the room, and our own player makes sound 0 |
| `actor_action_three_secondary_dispatch` | Runs a character's action 3 (hurt or knocked about) by its step; at its first frame our own player stops keeping its old walking direction |
| `actor_action_four_secondary_dispatch` | Runs a character's action 4 (dying) by its step: puts the item in hand away and drops what it carries first |

### [hurt_blown_away.c](hurt_blown_away.c)

| Function | What it does |
|---|---|
| `Char_StepStruck` | A character is hit: it turns to or from the hit and staggers, or for a hard hit (strength 2) falls and slides, or crawls when there is no room behind it |
| `Char_StepBlownAway` | A character is knocked off its feet: it turns to or from the hit, flies by D_006D6DB0 (its rows 2 and 3), lands and slides until it lies there |

### [shove_copies_f2.c](shove_copies_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_StepShoved2` | The shove step again (0x005A19E0) |
| `Char_StepShoved3` | The shove step again (0x005A2130) |
| `Char_StepShoved4` | The shove step once more (0x0059FBD0): after the turn it also stores the angle at 0x114 of bone 0x824 |
| `func_005A1EA0` | Char_StepShoved with the side picked at random and its own table of motions (D_007190E0) |

### [struck_f2.c](struck_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0059D490` | A character is hit |

Made by `tools/signs.py`.
