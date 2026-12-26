# Collision

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [rooms](..) > **collision**

**This folder:** Floor heights, walls and triangles of the room.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [collision.c](collision.c)

| Function | What it does |
|---|---|
| `Coll_IsOverGrid1` | Whether p is over grid 1 (in x/z) |
| `Coll_GetGrid0Triangles` | The triangle list of grid 0's cell under p |
| `Coll_GetGrid1Triangles` | The triangle list of grid 1's cell under p |
| `Coll_IsPointInTriangle` | Whether p (on the triangle's plane) is inside it: the angles it sees the edges under add up to a full turn |
| `filter_collision_record_by_type_masks` | Whether triangle t counts: its kind (low byte) is one of the bits of want's low half, its flags (high half) meet want's, it isn't one of skip's kinds or flags ... |
| `convert_collision_header_to_type_bit` | A triangle's flags with its kind as a bit (kinds 0-15) |
| `Coll_FindFloor` | The floor under p (the highest facing up below p + 100, of kind want or, with 0xFF, any without bit 0x80): its height (p's own when none), normal, info, and ... |
| `Coll_GetFloorHeight` | The height of the floor under p (want: a kind, 0xFF any); kind gets the floor's |
| `query_floor_height_and_return_class_with_local_scratch_candidate` | The same, wanting the floor's sub-kind |
| `Coll_AddObjectTriangle` | A new object triangle a, b, c with normal n (kind 0, flags 0x27), listed in D_0070E6D0; 0 when all 31 are taken |
| `query_actor_rotated_probe_and_dynamic_two_bit_state_candidate` | Probes from o's position (at off's height) to off turned by ang; on a hit of a door-like triangle (0x4000) returns its lock state (D_00470928, 2 bits by the ... |
| `classify_segment_plane_crossing` | Where sweep s crosses the plane through p with normal n (out): 1 when it starts behind it and ends in front, 2 the other way round; 0 when it doesn't cross (or ... |
| `NormalClipFace` | Whether p (on its plane) is inside triangle v (normal n) |
| `Coll_SphereVsTriangle` | Whether sweep s touches triangle t (from its front): noted in D_0070EE50 on (the plane at the sphere, or where the move crosses it; then the nearest point of ... |
| `Coll_PushOutVector` | The push off wall touch i for sweep s, into out (1; 0 when there is none): a face's out along its normal from the touch, an edge's away from the edge point; ... |
| `Coll_GrowPushBox` | Grows the push box acc (the most each way: [0..2] up, [3..5] down) to take in v |
| `Coll_ResolveHits` | Turns this frame's wall touches (D_0070EE50 on) into one push for sweep s, added to push (no longer than D_00239E70 of the move): faces each push; edges only ... |
| `Coll_PutOnFloor` | Puts out's position (0x30) on the floor under p: p's x and z, the floor's height; out's start becomes the matrix tilting to the floor |

### [collision_f2.c](collision_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005F3370` | The lock state (2 bits) of the door a contact's flags name in bits 24 to 27, when flag 0x4000 marks it as a door and the current room has one with that number; ... |

### [collision_2.c](collision_2.c)

| Function | What it does |
|---|---|
| `Char_FindFloor` | The floor under p for character o (its height, normal, kind, sub-kind and id) |

### [collision_3_f1.c](collision_3_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `get_collision_header_dynamic_two_bit_state_candidate` | The 2-bit state (D_00470928) of the lock a collision header names (flag 0x4000, its number in bits 24 to 27) while the room's counter for it is above 0; else 0 |

Made by `tools/signs.py`.
