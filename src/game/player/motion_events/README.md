# Motion events

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [player](..) > **motion events**

**This folder:** Sounds, attacks and effects that go with each character motion.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [motion_events.c](motion_events.c)

| Function | What it does |
|---|---|
| `dispatch_actor_ce_effect` | A character's own step for its current motion's set (another character's: dispatch_extended_actor_ce_effect_sparse_types_to_fifteen_handlers) |
| `dispatch_extended_actor_ce_effect_sparse_types_to_fifteen_handlers` | Runs the motion event handler of the motion set a character uses (unkCE1) |
| `create_class_two_actor_callback` | For class 2 actors, starts a callback task when an animation event crosses the given frame |
| `emit_model_node_audio_selected_by_kind_and_surface_table_candidate` | Plays the sound for what a door does (kind 0 or 1) and its model, at its bone 15 |
| `Char_PlayMotionSet0Events` | Requests the sounds, effects and footsteps of the player character's motions as their listed frames pass: first by the motion of layer 0 (unk1F2), then by the ... |
| `Char_PlayMotionSet1Events` | Player motions' timed events (sounds and effects at frames), by the second motion (unk1F2) and the motion (unk212); then ... |
| `dispatch_additional_bank_one_motion_audio_and_effect_schedules_candidate` | Runs the footsteps, sounds, attack and effect events of the second layer's other motions as their listed frames pass |
| `dispatch_three_paired_motion_node` | For three pairs of motions, plays the attack, effect and sound events that go with each |
| `motion_event_callback_59fca0_no_op` | Empty function |
| `motion1_4_node_effect_profile1_schedules` | For motions 1 and 4 (and their paired motions), schedules an effect on a node |
| `dispatch_five_paired_motion_node15` | For five pairs of motions, starts the effects that go with each: on node 0x15 for three, kind 1 for the other two |
| `dispatch_long_paired_motion_node_audio_and_effect41_schedules_candidate` | Runs the footsteps and node effects of two long paired motions (1 and 2, or 0x33 and 0x34) as their listed frames pass |
| `motion1_2_kind2_audio_at_variant_frame` | For motions 1 and 2 (and their paired motions), plays a footstep sound |
| `dispatch_six_paired_motion_node_audio` | For six pairs of motions, plays the sound, attack and effect events that go with each |
| `motion1_2_paired_kind2_audio` | For motions 1 and 2 and their paired motions, plays a footstep sound and starts a node effect |
| `motion_event_callback_5a04e0_no_op` | Empty function |
| `dispatch_four_paired_motion_node14` | For four pairs of motions, starts the effect (on node 0x14 for two of them) or sound that goes with each |
| `dispatch_four_paired_motion_kind2_audio` | For four pairs of motions, plays the footstep sounds that go with each |
| `motion_event_callback_5a0920_no_op` | Empty function |
| `scenario_one_motion640_position_audio34` | While motion 0x640 plays, plays sound 0x34 (0x103 in File 2) at the actor's position when the animation crosses frame 60 |
| `motion_event_callback_5a0990_no_op` | Empty function |
| `motion_event_callback_5a09a0_no_op` | Empty function |
| `motion_event_callback_5a09b0_no_op` | Empty function |
| `motion_event_callback_5a09c0_no_op` | Empty function |
| `motion_event_callback_5a09d0_no_op` | Empty function |
| `motion_event_callback_5a09e0_no_op` | Empty function |
| `motion_event_callback_5a09f0_no_op` | Empty function |
| `motion_event_callback_5a0a00_no_op` | Empty function |
| `motion_event_callback_5a0a10_no_op` | Empty function |
| `motion_event_callback_5a0a20_no_op` | Empty function |
| `Char_PlayMotion64A64BFootsteps` | In scenario 0x1C, plays the footstep sounds of motions 0x64A and 0x64B |
| `motion_event_callback_5a0b30_no_op` | Empty function |
| `motion_event_callback_5a0b40_no_op` | Empty function |
| `motion_event_callback_5a0b50_no_op` | Empty function |
| `motion_event_callback_5a0b60_no_op` | Empty function |
| `motion_event_callback_5a0b70_no_op` | Empty function |
| `motion_event_callback_5a0b80_no_op` | Empty function |
| `motion_event_callback_5a0b90_no_op` | Empty function |

### [motion_events_f1.c](motion_events_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `dispatch_eighteen_paired_motion_audio_node_effect_schedules_candidate` | Runs the sound and effect events of eighteen paired motions as their listed frames pass |

### [motion_events_f2.c](motion_events_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `MotionEvents_005755B0` | Plays the footsteps, sounds, attacks and effects of the largest group of motions (0xA9 to 0x39E) |
| `MotionEvents_005764C0` | Plays the footsteps, sounds, attacks and effects of the motions 4 to 0x20 and their second set, 0x32 higher |
| `MotionEvents_00576BA0` | Plays the footsteps, sounds and effects of the motions 2 to 6 and their second set, 0x32 higher |
| `MotionEvents_00576FC0` | Plays the footsteps and effects of the motions 1 and 2 and their second set, 0x32 higher |
| `MotionEvents_005775B0` | Plays the footsteps, sounds and effects of the motions 1 to 6 and their second set, 0x32 higher; motion 3 also drops an effect at the character's position |
| `MotionEvents_005777D0` | Plays the footsteps and effects of the motions 1 and 2 and their second set, 0x32 higher |
| `MotionEvents_00577C20` | Plays the footsteps and effects of the motions 1 to 3 and their second set, 0x32 higher |
| `MotionEvents_00578280` | Plays the footstep schedule of the four paired motions 1/0x33, 2/0x34, 3/0x35 and 4/0x36 |
| `MotionEvents_005783B0` | Plays the footsteps, sounds and effects of the motions 1, 7, 9 and 0xA and their second set, 0x32 higher |
| `MotionEvents_00578530` | Plays the footsteps and effects of the motions 1 and 2 and their second set, 0x32 higher |
| `motion_event_callback_5a09d0_no_op` | Motion 0x65B: does the held item's work at frame 174 |
| `motion_event_callback_5a0a20_no_op` | Motion 0x660, at frame 0x1A: a player character plays sound 0xA or 0xB, any other character sound 3 of bank 13 |

### [motion_events_2.c](motion_events_2.c)

| Function | What it does |
|---|---|
| `MotEvent_Footstep` | A footstep: sound se, then one of 12/13 |
| `MotEvent_Footstep0` | MotEvent_Footstep on layer 0 |
| `MotEvent_Sound` | Sound base (or one of the n from it) |
| `emit_alternate_actor_audio_range_on_frame_crossing_candidate` | MotEvent_Sound through request_class1_actor_sound_bank13 |
| `emit_actor_1b8c70_event_on_frame_crossing_candidate` | Motion event: request_actor_sound_or_class1_remap's sound se |
| `create_actor_effect_callback_after_resource_frame_crossing_candidate` | The weapon in hand's effect (Task_KeepItemInHand's) gets its timer set |
| `emit_model_node_audio_selector_on_frame_crossing_candidate` | Motion event: emit_model_node_audio_selected_by_kind_and_surface_table_candidate(o, a) |
| `emit_position_audio_event_on_frame_crossing_candidate` | Motion event: request_bank2_sound_remapped's sound a at o |
| `MotEvent_Attack` | The hit of an attack (what: 0 by b, 1 the weapon's, 2 a thrust, 3 flag only) |
| `MotEvent_Effect` | A hit or effect at a frame of the players' motion events |
| `dispatch_actor_6b4420_control_on_frame_crossing_candidate` | Motion event: Weapon_SelectMotionSet with 1-3 for what 2-4; what 5 runs it with 0 once, for flag 0x100000 |
| `spawn_node41_effect_on_bank_one_animation_crossing_candidate` | Makes effect 0x41 at the actor's height when its motion passes a frame |
| `motion3_35_node14_effect_profile1_at_frame1a_candidate` | At frame 0x1A of motion 3 (and 0x35), an effect on node 0x14 |
| `motion12_44_node14_effect_profile1_at_frame12_candidate` | At frame 0x12 of motion 0x12 (and 0x44), an effect on node 0x14 |
| `alternate_motion3_35_node14_effect_profile1_at_frame1a_candidate` | At frame 0x1A of motion 3 (and 0x35), an effect on node 0x14 |

### [motion_events_3_f2.c](motion_events_3_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `dispatch_extended_actor_ce_effect_sparse_types_to_fifteen_handlers` | Motion events of a character on another character's motion set: runs the handler of that set (byte 0xCE9) |
| `func_0056AD50` | Plays sound `base`, or one of the n from it, when the motion crosses `frame` |
| `func_00576B10` | Empty function |
| `MotionEvents_00570310` | Motion events of the current room: runs its callback, which is empty for most rooms |

### [motion_events_4_f2.c](motion_events_4_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Actor_SoundAtFrame` | Plays a footstep when the animation event at `frame` is crossed: runs the model's step effect, then asks for one of two step sounds (12 or 13) of the actor's ... |
| `func_0056AC10` | Actor_SoundAtFrame for layer 0's animation |
| `func_0056B5B0` | When the animation event at `frame` is crossed, starts the effect at a copy of pos for the owner, with the given scale |

### [motion_events_5_f2.c](motion_events_5_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005774F0` | Plays the footstep and the node effect of motions 1 and 2 (frame 0x16) and 0x33 and 0x34 (frame 0x18) |
| `func_00578840` | Plays the footstep and the node effect of motions 1 and 2 (frame 0x16) and 0x33 and 0x34 (frame 0x18) |
| `func_00578900` | Plays the footstep and the node effect of motions 1 and 2 (frame 0x16) and 0x33 and 0x34 (frame 0x18) |

### [motion_events_8_f1.c](motion_events_8_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `MotionEvents_00570310` | Runs the motion event callback of the current room (most rooms have an empty one); every callback takes the actor and its frame speed |

### [motion_events_9_f2.c](motion_events_9_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00576470` | In motions 3 and 0x35, starts effect 0x14 when the motion crosses frame 0x1A |
| `func_00576B20` | Plays sound 0x19 at frames 0x32 and 0x5A of motion 3 or 0x35 |
| `func_00576F70` | In motions 3 and 0x35, starts effect 0x14 when the motion crosses frame 0x1A |
| `func_005772D0` | Plays a footstep in motion 1 or 0x33 at frame 0x24, and in motion 2 or 0x34 at frame 0x28 |
| `func_00577AE0` | Plays a sound at frame 0x3C of motion 2 or 0x34 |

### [motion_events_set2.c](motion_events_set2.c)

| Function | What it does |
|---|---|
| `MotionEvents_Set2` | Plays the footsteps, sounds, attacks and effects of the motions in layer 1 (unk212) and then layer 0 (unk1F2) of one character at their frames |

### [motion_events_set2_f2.c](motion_events_set2_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `MotionEvents_Set7` | Plays the footsteps, sounds and effects of the motions 0x65 to 0x68 and 0x12C at their frames |

### [motion_set2_events_f2.c](motion_set2_events_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `MotionEvents_Set2` | Motion events of the characters' motion set 2: the footsteps, sounds, attacks and effects of layer 1's motion, then what func_0056AC10 plays for layer 0's ... |

### [motion_set7_events_f1.c](motion_set7_events_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `MotionEvents_Set7` | Requests the footsteps, sounds and effects of the actor's motions as their listed frames pass |

### [motion_set_events_f2.c](motion_set_events_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_PlayMotionSet0Events` | Motion events of the characters' motion set 0: the footsteps, sounds, attacks and effects of layer 0's motion, then of layer 1's, then the events sets 0 and 1 ... |
| `Char_PlayMotionSet1Events` | Motion events of the characters' motion set 1: the footsteps, sounds, attacks and effects of layer 0's motion, then of layer 1's, then the events sets 0 and 1 ... |

### [muzzles.c](muzzles.c)

### [scenario_footsteps_f2.c](scenario_footsteps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_PlayMotion64A64BFootsteps` | Footstep schedule of the two motions 0x64A and 0x64B |

Made by `tools/signs.py`.
