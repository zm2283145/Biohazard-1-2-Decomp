# Lights

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [rooms](..) > **lights**

**This folder:** The room's lighting and fog.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [directions.c](directions.c)

### [light_set_from_keys_f2.c](light_set_from_keys_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Light_SetFromKeys` | Sets a light for this frame: between two keys its place follows a bent way, and its colours, reach and strength extern union { u8 _non_gp[16]; struct { u8 ... |

### [lights.c](lights.c)

| Function | What it does |
|---|---|
| `func_0067ED70` | Resets the scene's lighting, fog, and room light tables to their default values |
| `clamp_color` | Adds a value to a colour component and clamps the result to 0 to 255 |
| `publish_primary_scene_light_directions` | Mode 0: three lights from angles (the third may follow the camera), ambient and fog |
| `publish_scene_primary_color_adjustment` | Sends the scene's primary colour, clamped with its offsets, to the render state, and its second colour when enabled |
| `publish_scene_secondary_color_adjusted` | Mode 2: ambient and the second set of lights, the first moved by unk304 |
| `select_cached_render_pipeline_mode` | Sets the lighting mode (0-2) unless it is already set |
| `queue_ground_projected_effect` | A blob shadow under o, on the floor below its shadow point when that is close under it |
| `choose_actor_auxiliary_geometry` | Draws o's shadow as the scene says for its kind: the model's own (queue_drop_shadow, needing its character data) or a blob (queue_ground_projected_effect) |
| `publish_selected_auxiliary_light_payload` | Makes room light i (out of range or off: none) the characters' light |
| `scan_sixty_four_auxiliary_lights` | The brightest room light at p (of the group, or of any with 0) becomes the characters' |
| `func_00680C30` | A free light of the second set (marked on), or NULL |
| `func_00680CA0` | Frees a light of the second set; 1 when it was on |
| `allocate_lighting_primary_record` | Adds a light of the second set from def (0x34 bytes: color on), of the group and kind |
| `score_light_payload` | How bright light l (from its colour) is at p: its brightest channel, falling off with the distance; -1 without either |
| `evaluate_cosine_radial_light_weight` | How bright light l (from its colour) is at p: falling off to 0 at l[12] by a quarter cosine, times its brightest channel; -1 without either |
| `select_top_two_eligible_lights` |  |
| `add_rgb_vectors` | Adds two colour vectors and limits each component to 0 to 1 |
| `publish_global_light_parameter_blocks` | Hands the renderer the enabled lights: command 0x5A gets mode 2's first light moved by unk304, 0x5B and 0x5C get mode 0's second and third as they are; then no ... |
| `publish_base_lighting_block` | Restores the renderer's first light (mode 2's, moved by unk304) |
| `route_global_light_publication` | Publishes the global light settings, or picks the best of sixty-four auxiliary lights when the caller does not own the lights |
| `allocate_lighting_auxiliary_record` | A new entry from func_00680880 with src's 0x34 bytes (when given) copied in at 4 and b at 1 |
| `create_orange_light_task` | Builds an orange light placed at pos, binds it to the actor's surface group and starts the task that holds it |

### [lights_f1.c](lights_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `construct_positioned_dual_pool_transient` | Builds a light from the preset at D_006EC0F0 placed at pos and creates the callback task holding its primary and auxiliary records for the actor's surface ... |
| `construct_dual_pool_white_transient_light_from_point_surface_query_candidate` | Same as the blue variant with the preset at D_006EC130 |
| `construct_actor_surface_tagged_orange` | Builds a light from the preset at D_006EC1B0 placed at pos, binds it to the actor's surface group (byte 0x175) and creates the callback task that holds the ... |
| `construct_dual_pool_blue_tinted_transient_light_from_surface_query_candidate` | Builds a light from the preset at D_006EC1F0 placed at pos, looks up the surface class under pos and creates the callback task holding its primary and ... |
| `func_006808F0` | Clears one 0x38-byte record and counts it off, when it exists and is in use |
| `bind_cutscene_light_key_record_and_initialize_normalized_color_core_candidate` | Binds a light's key record in list 0 (or just remembers it for list 1): the colours as 0 to 1 values, the position, the floor class under it and a kind chosen ... |
| `Task_FadeOutRoomLights` | The task the transient lights above make: it fades its two lights (primary at 0x28, auxiliary at 0x24) over three frames along a curve (bezier_point_xz through ... |
| `Task_FlickerThenFadeLight` | The task of a flickering light (the one func_005A7D30 and func_005A7D70 pass on to): for 44 frames (22 at half rate) its red and green swing with a sine of the ... |

### [lights_f2.c](lights_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0068D570` | Resets the queued slot tables and counters: zeroes the work tables, sets the four slot bytes at 0x3134E4 to -1 and their four flag bytes to 0 |
| `func_0068D6B0` | Loads a block of item lists into gRoomLightSets: clears the table, copies each list's id, count and 0x34 byte entries when the block's type is 4, then resets ... |
| `func_0068DCC0` | Starts a light task at the given position: unless feature 0xAE is off, with the preset D_0072D980 and a primary and an auxiliary light for the actor's group |
| `func_0068DF60` | Starts a light task at the given position: unless feature 0xAE is off, with the preset D_0072DA40 and a primary light for the actor's group, and links it to ... |
| `func_0068E020` | Starts a light at a position, unless feature 0xAE is switched off: a callback task with a primary and an auxiliary light record for the floor group there |
| `func_0068E100` | Starts a light at a position for an actor in action 2 step 0x12, or for none: a callback task that keeps the actor and has a primary light record for the ... |
| `func_0068E550` | Clears one 0x38-byte record and counts it off, when it exists and is in use |

### [lights_2.c](lights_2.c)

| Function | What it does |
|---|---|
| `RoomLight_SetCurrent` | Makes light set n the room's (unless it already is) |
| `RoomLight_Load` | Copies the room's light sets from f (version 2), takes the fog colour that follows them, and sets the first |
| `func_00680880` | Claims the first free record of the 64 at D_007131A0; returns NULL when all are in use |
| `instantiate_default_lighting_handles` | Switches on the room's default lights and allocates 32 lighting records and one auxiliary record |
| `clear_thirty_two_cutscene_light_start_end_record_pairs` | Clears the 32 start and end light records of the cutscene |
| `sample_position_sector` | Looks up the floor class at a position and picks the two strongest lights there |

### [lights_3.c](lights_3.c)

| Function | What it does |
|---|---|
| `RoomLightSet_Reset` | Resets the tables that go with them |
| `RoomLightSet_Load` | Copies the records in f (version 4 only) |
| `RoomLightSet_Select` | Picks record n (when it's there) |
| `RoomLightSet_LightOn` | Makes entry i of the picked record a light (the second set, kind 1) |
| `RoomLightSet_LightOff` | Takes entry i's light away again |

### [lights_4_f2.c](lights_4_f2.c)

**File 2 only.**

### [lights_5_f1.c](lights_5_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `interpolate_cutscene_light_position_colors_radius_and_mirror_kind_two_candidate` | Moves a cutscene light's work on by one frame: between its key and the next one (position by a curve, colours, radius and the last value in even steps), or ... |

### [lights_6_f2.c](lights_6_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RoomLightSet_LightOn` | Lights light i of the selected room light set again, when it has a range |

### [lights_7_f2.c](lights_7_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `construct_dual_pool_white_transient_light_from_point_surface_query_candidate` | Creates the white transient light at pos from the preset at D_0072D9C0, unless feature 0xAE is switched off |

### [weapon_select_motion_set.c](weapon_select_motion_set.c)

| Function | What it does |
|---|---|
| `Weapon_SelectMotionSet` | Selects the held weapon's motion channel table from the player's bank and resets its frame and flags |

Made by `tools/signs.py`.
