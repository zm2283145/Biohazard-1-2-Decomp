# Hit shapes

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [combat](..) > **hit shapes**

**This folder:** Hit shapes: overlaps and pushing apart.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [hit_shapes.c](hit_shapes.c)

| Function | What it does |
|---|---|
| `sample_collision_center_from_zero_one` | A point of o's: the offset va from bone a, vb from bone b, or halfway between them (moved by o's last step); o's position with neither (0xFF) |
| `build_world_sphere_or_capsule_work_with_accumulated_horizontal_push_candidate` | o's hit shape (hit entry i): its shadow def's point(s), moved by the entry's push |
| `scale_contact_delta` | push = v scaled to stretch from len out to r (len 0: left alone) |
| `project_point_to_clamped_segment` | The point of segment a..b (direction dir, length len) closest to p |
| `apply_actor_pair_horizontal_separation` | Pushes hit entries ki and kj apart by push: the lighter one (0x199) all the way, else the one that moved, else both half; online, each pair only so often ... |
| `cache_actor_horizontal_collision_midpoint_half_length_and_heading_candidate` | o's shadow from its hit shape: under the middle, as long and turned as the shape |
| `tick_active_numeric_kind_zero_auxiliary_collision_boundary_candidate` | Keeps the players behind the registered wall while it is on |
| `rebuild_actor_horizontal_collision` | Moves o's shadow under it straight from its shadow def, without building its hit shape |
| `unregister_matching_auxiliary_collision` | Turns the registered wall off when it is of the given kind |
| `Hit_RecordActorPair` | Records the attacker and target actor identities on a hit, increments the attacker's hit serial, and mirrors the log to a projectile's owner when present |

Drafts that do not match the game yet: `func_006BD1F0`, `select_deepest_admitted_actor_overlap_resolve_shape_pair_and_apply_candidate`, `clamp_admitted_actor_z_behind_registered`.

### [hit_shapes_f1.c](hit_shapes_f1.c)

**File 1 only.**

Drafts that do not match the game yet: `resolve_capsule_against_sphere_center_using_segment_projection_candidate`.

### [hit_shapes_f2.c](hit_shapes_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `resolve_sphere_overlap` | Tests two spheres: when they overlap, writes the vector that pushes sphere A out of sphere B (zero when the centres coincide) and returns 1 |
| `clear_auxiliary_collision_boundary_work` | Clears the 0x40-byte collision boundary work area |

### [hit_shapes_2.c](hit_shapes_2.c)

| Function | What it does |
|---|---|
| `tick_registered_actor_collision_shapes_and_auxiliary_boundary_candidate` | The hit shapes' work for a frame: gives every held character with a shadow def of some size its hit shape and shadow, pushes the ones that overlap apart, keeps ... |
| `resolve_sphere_overlap` | Tests two spheres (radii `ra` and `rb`, centres `ca` and `cb`) for overlap; when they overlap, `push` gets the vector that moves the first out of the second ... |
| `register_auxiliary_collision_boundary` | Turns on a wall of the given kind where \*obj stands |
| `Hit_TestSegmentSphere` | Finds the entry contact point of segment (a, b) against the sphere at center of given radius; returns 1 on hit |

### [hit_shapes_3.c](hit_shapes_3.c)

| Function | What it does |
|---|---|
| `select_actor_collision_numeric_mask_by_category_and_session_mode_candidate` | The value obj keeps at 0x199: of two characters that overlap, the one with the lower value is pushed away |

### [hit_shapes_4.c](hit_shapes_4.c)

| Function | What it does |
|---|---|
| `Coll_PushOutOfSphereAlong` | How far p lies inside a sphere of radius r about c along the direction dir: when it is (or is behind it), out is the push along dir (dot + r) and 1 |

### [hit_shapes_5_f1.c](hit_shapes_5_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `clear_auxiliary_collision_boundary_bytes` | Clears the auxiliary collision boundary record |

### [hit_shapes_6_f2.c](hit_shapes_6_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `resolve_capsule_against_sphere_center_using_segment_projection_candidate` | Tests a capsule against a sphere (its radius and centre); when they overlap, out gets the vector that moves the capsule out of the sphere: sideways along the ... |

Made by `tools/signs.py`.
