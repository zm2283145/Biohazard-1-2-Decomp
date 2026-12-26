# Sound

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **sound**

**This folder:** Sound effects.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [eff_play_sound_cross_height_f1.c](eff_play_sound_cross_height_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `emit_random_sound_below_height` | Follows an actor of the effect's kind and, every 30 frames while the actor is below height -199, plays one of two sounds at its position; ends when no such ... |
| `Eff_PlaySoundCrossHeight` | Tracks a target from D_0023BDDC and plays sound 0x2E or 0x2F when its y crosses down past D_007081F8[group] |

### [model_slot_turn_xby_curve.c](model_slot_turn_xby_curve.c)

| Function | What it does |
|---|---|
| `ModelSlot_TurnYByCurve` | Turns a bound room model slot around Y along keyframe curve D_0023AAF0[t->curve] while awake, then restores its matrix on step 2 |
| `ModelSlot_TurnXByCurve` | Turns a bound room model slot around X along keyframe curve D_0023AAF8[t->curve] while awake, clearing both signal halfwords when the curve finishes |
| `StaticProp_InitZoneAndQueue` | Sets up a static room prop on its first frame with a 100x100x100 type-0x86 trigger zone around its position, then queues the prop for frame work each tick |

### [sound.c](sound.c)

| Function | What it does |
|---|---|
| `Sound_PlayMotionCrossings` | Plays the sounds of six motions of a related actor as their listed frames pass |
| `animate_z_rotation_child_using_split_curve_and_time_tables_candidate` |  |
| `RoomPart_SlideZWithAcks` | Task_MoveFourRoomParts' child: slides room model `model` along Z by curve D_006DA5C0[curve] (twice a pass at half rate), tells the parent, waits `wait` frames, ... |
| `RoomPart_TurnXOnSignal` | A child task that turns room model `model` around X by curve D_006DA6E0[curve] once its parent sets curve below 3 (3 means idle) |
| `dispatch_actor_key_1f2_frame_crossing_sound_and_collision_schedules_candidate` | Requests the sounds and effects of the actor's motions as their listed frames pass |
| `dispatch_actor_61c3e0_secondary_motion_sound_crossings_candidate` | Plays the sounds of the 61c3e0 actor's secondary motions as their listed frames pass |
| `request_sound_crossings_for_fourteen_primary_clip_ids_candidate` | Plays the sounds of fourteen primary motions as their listed frames pass |
| `dispatch_thirty_seven_motion_audio_schedules_and_periodic_event11_candidate` | Plays the sounds of thirty-seven motions of the actor as their listed frames pass, and spatial sound 0x11 every 30 frames |
| `dispatch_motion66_audio_with_520_duplicate_marker_candidate` | Requests the sounds of motion 0x66: one when it starts and one at its frame 12 |
| `func_006999A0` | Plays the sounds of an actor motion list as their listed frames pass; motion 0x134 depends on its health |
| `dispatch_actor_6ce_motion_sound_surface_and_event_crossings_candidate` | Plays the sounds, surface effects and events of the 6ce actor's motions as their listed frames pass |
| `dispatch_actor_6d_motion_primary_track_sound_crossings_candidate` | Plays the sounds of the 6d actor's primary motions as their listed frames pass |

### [sound_f2.c](sound_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00557F30` | Motion events of things of kind 0xC: the sounds of each motion as its listed frames pass |
| `func_005E04D0` | Once the actor's motion crosses `frame`, runs Actor_PlayKindSound with the kind (2 for kind 4) and plays a sound of bank 12: entry 4 for kind 2, 2 or 3 for ... |
| `func_005E05A0` | Motion events of things of kind 0x16: the sounds and attacks of each motion as its listed frames pass |
| `dispatch_actor_61c3e0_secondary_motion_sound_crossings_candidate` | Motion events of things of kind 0x1E: the sounds of each motion as its listed frames pass |
| `func_00601050` | Motion events of things of kind 0x10: the sounds of each motion as its listed frames pass; none while byte 0xBBB is set |
| `request_sound_crossings_for_fourteen_primary_clip_ids_candidate` | Motion events of things of kind 5: the sounds of each motion as its listed frames pass |
| `func_00625620` | Motion events of things of kind 2: the sounds of each motion as its listed frames pass |
| `func_00625FE0` | Motion events of things of kind 0: the sounds of each motion as its listed frames pass |
| `func_006AC260` | Motion events of things of kind 6: the sounds of each motion as its listed frames pass; motion 0x12F is silent on a floor of kind 0x81 (looked for from 500 ... |
| `dispatch_actor_6d_motion_primary_track_sound_crossings_candidate` | Motion events of things of kind 7 (D_00718320): the sounds of each motion as its listed frames pass |
| `func_006F2810` | Motion events of things of kind 0x31: those of kind 5, but motion 0x130 has another sound on a floor of kind 0x81 (looked for from 200 above the thing) |
| `func_00714FC0` | Job: starts the drop task animate_y_translation_child_and_set_selector_scenario_flag_candidate with the entry args[2] names, and ends on the next frame |

### [sound_2_f1.c](sound_2_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_position_sounds` | Plays sound 0x73 while the flag is clear, then sound 0x74 once bit 1 of the event flags is set |

### [sound_3_f1.c](sound_3_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `crossing_gated_surface_audio_and_bank_one_variant_candidate` | A footstep on frame: its sound effect by kind (unless def 9), then step sound 9 (kind 4), 4 (kind 2) or 2-3 at random |

### [sound_4_f2.c](sound_4_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00713A40` | Once event flag 0x22F is up, plays sound 0x29, shows text 0x21 if it was not shown before, and ends the task with Task_Free |

### [sound_5_f1.c](sound_5_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `dispatch_actor_6edec0_motion_timed_sounds_and_collision_events_candidate` | For motions 0x64-0x66, 0x6F/0x72 and 0x70/0x73 requests the frame-crossing sounds and collision events with the given playback speed |

### [sound_6_f2.c](sound_6_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0057A850` | Plays the sounds of motions 0x15E, 0x15F and 0x161 at their frames |
| `func_005DAAA0` | Plays the sounds of motions 0x65, 0xF0 and 0x132 at their frames |
| `func_006F08A0` | Plays the sounds of motions 0x64 and 0x6E at their frames |

### [sound_7_f2.c](sound_7_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `dispatch_actor_6edec0_motion_timed_sounds_and_collision_events_candidate` | For motions 0x64-0x66, 0x6F/0x72 and 0x70/0x73 requests the frame-crossing sounds and collision events with the given playback speed |

### [sound_8.c](sound_8.c)

| Function | What it does |
|---|---|
| `repeat_npc_sound` | Finds the NPC whose model matches this effect's slot, then replays sound 5 on it every 120 frames until the NPC leaves or reaches state 7 or 4 |
| `animate_y_translation_child_and_set_selector_scenario_flag_candidate` |  |
| `animate_y_translation_child_second_copy` | File 2's second copy of the lift above (0x006E59F0): it sounds 0xD at the start and 0xE at the last key, and sets no flag |
| `request_60f710_clip_sounds` | Requests the sounds that go with the frames of the current clip of an actor of the 0x60F710 family, for the clips that have any |
| `request_6509a0_clip_sounds` | Requests the sounds that go with the frames of the current clip of an actor of the 0x6509A0 family, for the clips that have any |
| `request_651350_clip_sounds` | Requests the sounds that go with the frames of the current clip of an actor of the 0x651350 family, for the clips that have any, two of them only in some ... |

### [sound_at_effect_size_f2.c](sound_at_effect_size_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Task_SoundAtEffectSize` | Plays one of two sounds when an effect grows or shrinks past a size, in one of the three directions; Sound_StartEffectTasks starts it |
| `Task_SoundWhenSizePasses` | Makes one of two sounds each time one of four sizes of an effect passes an edge, on its way up or down |

### [sound_tables.c](sound_tables.c)

### [sound_with_effect_tasks_f2.c](sound_with_effect_tasks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Sound_StartEffectTasks` | Starts a task for each row of a table: a sound at a stage of an effect, or when it drops |

Made by `tools/signs.py`.
