# Objects

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [rooms](..) > **objects**

**This folder:** Objects in the room, the grid they stand on, and pushing them.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [grid_areas_and_push_f2.c](grid_areas_and_push_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Grid_RefreshAreas` | Makes the areas of a placed thing again where it stands now: its own, its two sides' and the one on top |
| `Grid_MayPushFromSide` | Online: whether a player may push a placed thing from the side he faces, once enough players are at the same side, and notes him there |

### [grid_blocked_and_collision_f2.c](grid_blocked_and_collision_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Grid_BuildBlockedGrid` | Once a frame: updates who stands on the objects when that is due, and notes which object is at each of eight cells |
| `Grid_AddCollision` | Makes the collision of an object: a box as big as the object, wider by 90 units at a side that has a wall next to it and by one unit less at each |
| `Grid_ClampToOccupant` | Copies place `from` to `out`, moved so that it is no nearer than 20 units to the edge of the object under `to`; as it is when there is no object |

### [grid_constrain_move_f1.c](grid_constrain_move_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `constrain_xz_movement_by_room_grid_footprint_and_bounded_slide_candidate` | Holds a character's move from one place to another against the objects of the room, and gives where it ends |

### [grid_get_pos_f2.c](grid_get_pos_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Grid_SetClimbStart` | Sets where a character has to stand to climb onto an object: before its side, not too near a corner |

### [grid_rebuild_occupancy_f2.c](grid_rebuild_occupancy_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Grid_RebuildOccupancyF2` | Marks afresh the cells of the grid that players, NPCs and enemies stand on, by floor |

### [grid_room_triangles_f2.c](grid_room_triangles_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Grid_AddRoomTriangle` | Adds a triangle to the list of the room's things, its corners in the order of its normal |

### [objects.c](objects.c)

| Function | What it does |
|---|---|
| `RoomObj_GetAreaCorners` | The four corner points of slot s's own area: its size (w x h cells) turned by its heading, 10 units larger |
| `RoomObj_LoadGrid` | With D_0023BF54: when a slot is for this room, takes d (and sets gRoomObjectsActive) |
| `resolve_room_grid_object_rotated` | The cells (x0, y0, x1, y1) slot s takes for its turn |
| `RoomObj_GetPos` |  |
| `RoomObj_UpdatePos` | Puts slot s (and its thing) where it stands |
| `RoomObj_MakeAreas` | (Re)makes slot s's areas: its own, its sides and its top, by its kind |
| `RoomObj_AddCollision` | Slot s's box (its cells, at least 300 units high unless it has side areas) as collision walls; a side with something within 90 units in front of it is pushed ... |
| `RoomObj_BuildBlockedGrid` | Once a frame: the grid the room's solid objects block, per floor |
| `RoomObj_BuildGrid` | The room grid: the room's own cells (from the room data) plus what is placed |
| `RoomObj_AtCell` | The slot that takes cell (x, y) of the room grid, or -1 |
| `RoomObj_GetCell` | The room grid's cell (50 units each from its origin) under p, into cell when given: whether it is inside the grid |
| `RoomObj_IsAtPushSide` | Whether o, at the point it reaches (0x1AC through its matrix), is at a side of slot item's thing it faces from (by its heading, the slot's sides) and not on a ... |
| `RoomObj_UpdateThing` | A placed object's item update: shown unless flag 8; one with an area of its own, once pushed as long as its type asks, moves a cell the way it is pushed and ... |
| `RoomObj_AddAllCollision` | RoomObj_AddCollision for every slot in use with flag 1 that belongs to the current room, after func_005E8600 |
| `RoomObj_FindById` | The slot whose unk2 is id; NULL when there is none (or id is negative) |
| `test_room_grid_object_positive_x_leading` | Tells whether the grid cells just beyond a room object's positive x edge are inside the grid and free |
| `test_room_grid_object_negative_x_leading` | Tells whether the grid cells just beyond a room object's negative x edge are inside the grid and free |
| `test_room_grid_object_positive_z_leading` | Tells whether the grid cells just beyond a room object's positive z edge are inside the grid and free |
| `test_room_grid_object_negative_z_leading` | Tells whether the grid cells just beyond a room object's negative z edge are inside the grid and free |
| `test_room_grid_object_allowed_occupancy` | Whether a push towards dir (a way bit) is allowed: the leading edge of the object's footprint is clear |
| `classify_actor_room_grid_object_direction_interaction_candidate` | Returns 0 to 4 for how a room object can be pushed by an actor, from the object's flags and the actor's facing |

### [objects_f1.c](objects_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `build_grid_object_quad` | Builds the four corners of a grid object's footprint, turned by its heading, as map coordinates |
| `disable_grid_object` | Switches a grid object off, frees its model and sounds, and rebuilds the room's collision |
| `derive_room_grid_object_entry_half_height_and_conditionally_count_candidate` | Returns half the difference between a grid object's base height and the actor's height above D_00395EA4, in units of 50, and offline counts the object's use; 0 ... |
| `derive_room_grid_object_exit_half_height_and_conditionally_uncount_candidate` | Returns half the actor's height above D_00395EA4, in units of 50, and offline takes back one use of the grid object under it; 0 when the actor is not above ... |

Drafts that do not match the game yet: `rebuild_room_grid_combined_object_and_actor_occupancy_candidate`.

### [objects_f2.c](objects_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00688890` | Claims the first free record of the room object table (slot 0 is never used) for the given room; returns it, or NULL when 15 are already in use |
| `func_00688950` | Updates a room object record: gets its position (RoomObj_GetPos), copies it into the record and into the record's slot, queries the floor under it and ... |
| `func_00688AE0` | Puts the room objects of the current room in place: clears the links and counters of every record in use, makes the object and collision of those that belong ... |
| `func_00688EF0` | Takes a free item object and sets it up with the given item id and model, the update function for its kind, no turn, scale 1 and position 0; NULL when none is ... |
| `func_006899A0` | Rebuilds the table of blocked grid cells: copies the base table, then sets the cells under every room object of the current room that has flag 1 |
| `func_0068AA40` | Sets one of the low four bits of unk19 in a room object that is in use |
| `func_0068AA90` | Clears one of the low four bits of unk19 in a room object that is in use |
| `func_0068AAE0` | Whether a player can step on the room object: it is in use, not flagged 2 or 0x40, has 0 at 0x1C and 0x28 and holds no more players than its limit (0x24) |
| `func_0068AE00` | Returns half of the room object's value at 0x1E when it is in use, not flagged 2 or 0x40 and can take the player too (limit at 0x24), otherwise 0 |
| `func_0068AF40` | Moves a character's bit in the room objects' masks (0x19): sets it on the object it enters and clears it on the one it leaves, when they differ and are in use |
| `func_0068B270` | Returns 50 units times a room object's value, or 0 when the object is not in use or has flag 4 |
| `func_0068B420` | Returns 1 when the grid column after the room object is inside the grid and free in every row it covers, otherwise 0 |
| `f2_func_0068B4E0` | Returns 1 when the grid column before the room object is inside the grid and free in every row it covers, otherwise 0 |
| `func_0068B590` | Returns 1 when the grid row after the room object is inside the grid and free in every column it covers, otherwise 0 |
| `func_0068B650` | Returns 1 when the grid row before the room object is inside the grid and free in every column it covers, otherwise 0 |
| `func_0068B880` | Clears a bit of unk28 in a room object that is in use, and its unk1C once no bit is left |
| `func_0068BA70` | Records the direction an actor faces toward the room object with the given id: keeps the facing quarter, if the object allows it, as its push direction (0x1B) ... |
| `func_0068BC10` | Whether the right number of players push the room object (its mask at 0x27): at least unk25, with character 1 counting as two, and at most unk26 heads |

Drafts that do not match the game yet: `func_0068B920`.

### [objects_2.c](objects_2.c)

| Function | What it does |
|---|---|
| `RoomObj_TurnedCells` | The cells object o takes for its turn: resolve_room_grid_object_rotated by another view of the record, for the drafts here |
| `RoomObj_ClearAll` | Clears the room objects, their types and the grid |
| `RoomObj_Place` | Makes the room object of placement s: its cell, heading, size (the type's, or with flag 4 its own, as type 0x1F) and flags |
| `RoomObj_SetUpRoom` | The room's objects when the room starts |
| `func_0067B2C0` | Resets the room's objects, loads their types for the current room and loads their placements |
| `RoomObj_LoadPlacements` | Loads the room's placements (r%03d.sto: {2, n, n spots of 0x10}) |
| `RoomObj_LoadTypes` | Types: {?, n, offset of n types, offset of n s16} |
| `RoomObj_NewThing` | A new thing for a room object of type |
| `RoomObj_MakeThing` | Makes room object o's thing, turned and set up |
| `build_room_grid_object_pair_of_offset_quads_candidate` |  |
| `RoomObj_MoveChar` | A character moved from object prev onto now (-1: none): counts it off the one and onto the other (up to the type's limit) |
| `RoomObj_FindUnder` | The object (area) under pos, when pos is on top of one |
| `RoomObj_GetLift` | How high the object (area) i lifts who stands on it |
| `RoomObj_ProbeGrid` |  |
| `RoomObj_ProbeGridFor` | RoomObj_ProbeGrid, where a cell (1) taken by an object other than skip that is full (as many characters on it as its type allows) counts as 2 |

### [objects_2_f2.c](objects_2_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `CellBit` | The bit of cell z in its word of the grid |
| `Rooms_ClearOccupants` | Empties the occupant mask of every room object record in use |
| `enable_room_grid_object_by_id_and_rebuild_collision_candidate` | Marks the grid object with the given id as placed and, when it belongs to the current room and has no thing yet, makes its thing; then rebuilds the collision |
| `Grid_CanStartPush` | A character may start a push if the slot accepts another person and the cell is clear |
| `func_0068AED0` | Half of byte 0x1E of the room object record at 0xCC0, when the record is in use and its byte 0x19 is set; otherwise 0 |
| `Grid_FindOccupant` | Returns the number of the room object record of the current room that covers the grid cell (x, y), or -1 when there is none or the cell lies outside the grid |
| `func_0068BB30` | Clears one player's bit in a room object record, then releases the object when flag 2 is set or no bits are left |
| `func_0068C420` | Returns byte 5 of a room object's record, 0 when it is not in use |
| `func_0068C460` | Puts a room object in use back at rest: clears flags 0x82 and its counters, hands it to func_00688950 when it is in the room we see, and builds the collision ... |
| `func_0068C4F0` | Rebuilds the room objects' mask of which actors stand in them: clears it on every used record, then sets one bit per flagged actor in the record named by the ... |
| `func_0068C5B0` | Clears flags 0x82 and the counters of every room object whose room no player is in |
| `Grid_CanPushFromCell` | Checks the next grid cell against the padded wall mask, then against the things in the room |

Drafts that do not match the game yet: `build_room_grid_object_pair_of_offset_quads_candidate`.

### [objects_3.c](objects_3.c)

| Function | What it does |
|---|---|
| `func_0067B520` | Clears a table of records and resets its two counters |

### [objects_4.c](objects_4.c)

| Function | What it does |
|---|---|
| `publish_room_grid_object_center` | Updates a room grid object's position record |

### [objects_5_f1.c](objects_5_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `clear_room_grid_object_secondary` | Clears an active room grid slot's secondary direction claim |

### [objects_6_f1.c](objects_6_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `reset_room_grid_object_request_state` | Clears a room grid object's request and direction, updates its position when it is in the current room and rebuilds the collision |

### [objects_7_f2.c](objects_7_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0068B2E0` | Tests the grid edge next to a room object in the direction the mask picks (1, 2, 4 or 8, of the sides the object allows): 1 when the object can go there, 0 ... |

### [objects_8_f2.c](objects_8_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `world_position_to_grid_cell` | Turns a world position into a cell of the grid (50 units wide, from the origin gRoomGrid, D_00397218), stores the cell in out when given, and returns 1 when ... |

### [objects_9_f1.c](objects_9_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `enable_room_grid_object_by_id_and_rebuild_collision_candidate` | Marks the grid object with the given id as placed and, when it belongs to the current room and has no thing yet, makes its thing; then rebuilds the collision |
| `rebuild_room_grid_combined_object_and_actor_occupancy_candidate` | Each frame, starts the combined room grid from the room's own cells and adds the cells every player, NPC and thing stands on |
| `claim_room_grid_object_secondary_direction_when_input_gate_allows_candidate` | Claims the object's secondary direction for the heading angle when the session mode allows it and the object is free (neither flag 0x10 nor 0x20): returns 1 ... |
| `accumulate_room_grid_object_primary_direction_request_candidate` | Counts one more frame of a push on the object's primary direction for the heading angle (quarter turns, rounded), latching the direction on the first frame |
| `decay_room_grid_object_request_and_clear_transition_direction_candidate` | Lets the object's push count run down by one frame; when it reaches zero (or flag 2 is set) clears flag 2 and the latched direction |

### [objects_10_f1.c](objects_10_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `increment_room_grid_object_capacity` | Adds one to a room grid object's count while it is below its type's capacity |
| `decrement_room_grid_object_capacity` | Takes one off a room grid object's count while it is above zero |
| `test_room_grid_object_counter_below_capacity_and_not_transitioning_candidate` | Tells whether a room grid object is active, not changing and below its type's capacity |
| `test_room_grid_object_direction_against_padded_static_mask_and_cell_owners_candidate` | Whether the grid object in slot id can move one cell towards dir (1 +y, 2 +x, 4 -y, 8 -x): the strip of mask cells it would enter is free and no other object ... |

Drafts that do not match the game yet: `RoomObj_AddCollision`.

### [objects_11_f2.c](objects_11_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00688840` | Clears the room object records, the room's grid data (gRoomGrid) and the five counters that go with them |
| `RoomObj_LoadPlacementsF2` | Loads the room's placements (r%03d.sto, format 3: {3, n, n spots of 0x14 bytes}) and makes a room object of each, up to the 15 the table holds |
| `RoomObj_MakeThing` | Makes room object r's thing, turned and set up |
| `func_0068BCE0` | Whether the players pushing the room object (its mask at 0x27 plus the given player), character 1 counting as two, are at least as many as it needs (0x25) |
| `func_0068BD80` | Whether the room object has room for the players pushing it (its mask at 0x27 plus the given player, at most 0x26) |
| `func_0068BDF0` | Counts the players on the room object (its mask at 0x19 plus the given player) |

### [objects_12_f1.c](objects_12_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `get_room_grid_object_type_primary_request_threshold_candidate` | Returns the request threshold of a room grid object's type |
| `get_room_grid_object_type_signed_parameter4_candidate` | Returns the fourth parameter of a room grid object's type |
| `get_room_grid_object_type_param5` | Returns the fifth parameter of a room grid object's type |
| `set_actor_room_grid_object_approach_coordinate_and_facing_candidate` | Sets where an actor stands, and the heading it takes, to go through a room grid object, by the side it faces |

### [objects_13_f2.c](objects_13_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `build_grid_object_quad` | Builds the four corners of a grid object's footprint, turned by its heading, as map coordinates |
| `disable_grid_object` | Switches a grid object off, frees its model and sounds, and rebuilds the room's collision |
| `func_0068B8E0` | Clears two counters of every active room object |
| `func_0068BBD0` | Sets flag 0x80 on an active room slot |

### [objects_14_f2.c](objects_14_f2.c)

**File 2 only.**

### [objects_15_f2.c](objects_15_f2.c)

**File 2 only.**

### [objects_port_f2.c](objects_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Grid_Alloc` |  |
| `func_00688950` |  |
| `func_00688AE0` |  |
| `Grid_CreateActor` |  |
| `RoomGrid_Rebuild` |  |
| `Grid_AddStander` |  |
| `func_0068AA90` |  |
| `Grid_CanStepOn` |  |
| `Grid_GetHalfValue` |  |
| `func_0068AF40` |  |
| `func_0068B270` |  |
| `Grid_IsRightFree` |  |
| `f2_func_0068B4E0` |  |
| `Grid_IsFrontFree` |  |
| `Grid_IsBackFree` |  |
| `Grid_ReleaseMover` |  |
| `Grid_GetPushStatus` | May player a push room object id from the side it faces? Out: 0 yes; 1 not (not in use, mark 0x10, or the side is not free: Grid_IsSideFree, as File 1's copy ... |
| `Grid_StartPush` |  |
| `Grid_PushWeightOk` |  |

### [place_shapes_f1.c](place_shapes_f1.c)

**File 1 only.**

### [room_model_keys_f2.c](room_model_keys_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `animate_y_translation_child_and_set_selector_scenario_flag_candidate` |  |
| `ModelTask_TurnByKeys` | Turns a model of the room by a table of keys, with a sound as it starts |

### [room_model_push_and_sway_f2.c](room_model_push_and_sway_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RoomModel_UpdatePushed` | Updates the model of a thing: starts it moving when a push begins, with its place in the grid and the message for the others, and keeps the thing where the ... |
| `RoomModel_StepPushed` | Moves a thing by 50 units the way it is pushed: faster for a strong character, and faster still for two |
| `animate_y_translation_child_second_copy` |  |

### [room_model_start_f2.c](room_model_start_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Flags_HasBit` | Whether a bit of a half-word is set |
| `RoomModel_StartDoorProgram` | Starts the movement of a door's model that goes with what the character does at it |

### [room_object_push_f2.c](room_object_push_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Turn` | Turns a direction round, or makes it longer |
| `GridRecord_GetPosition` | Works out where a room object stands: the grid's corner plus 50 game units a square and 25 a half square |
| `func_0063E440` | How far a room object's item (the thing it carries) must move to stand 51 game units from the object's place, on the ground only |
| `Dir_ToBits` | Returns a bit for the side a direction points to on each axis: 1 +z, 2 +x, 4 -z, 8 -x |
| `func_0063E600` | Returns which of the sides a direction points to, of those the object allows (a set of side marks it keeps, sides, with the bits of Dir_ToBits) |
| `func_0063E650` | How far a character must move to stand clear of a room object: off the nearest side that the object allows, 11 game units beyond its edge |

Made by `tools/signs.py`.
