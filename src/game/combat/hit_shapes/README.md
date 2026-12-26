# Hit shapes

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [combat](..) > **hit shapes**

**This folder:** The shapes used to test hits: whether two of them overlap, and pushing them apart.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [actor_pushing.c](actor_pushing.c)

| Function | What it does |
|---|---|
| `update_all_hit_shapes` | Runs once a frame, after every actor has registered itself: gives each registered actor its hit shape and shadow, pushes the actors that overlap apart, keeps ... |
| `resolve_body_overlap` |  |
| `push_actor_pair_apart` | Pushes registered actors ki and kj apart by `push` (the move that takes ki out of kj), and adds what they moved to gHitPushes |
| `get_actor_weight` | Gives how heavy an actor is: of two overlapping actors the lighter is pushed away |

### [actor_pushing_port_f2.c](actor_pushing_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `update_all_hit_shapes` |  |
| `push_actor_pair_apart` | Pushes registered actors ki and kj apart by `push` (the move that takes ki out of kj), and adds what they moved to gHitPushes |
| `get_actor_weight` |  |

Drafts that do not match the game yet: `resolve_body_overlap`.

### [hit_shape_building.c](hit_shape_building.c)

| Function | What it does |
|---|---|
| `get_shape_point` | Gives a point of actor o's shape in the room: `offset1` taken from bone `bone1`, `offset2` from bone `bone2`, or halfway between the two when both bones are ... |
| `build_hit_shape` | Builds actor o's hit shape from its shadow definition (a sphere, or a capsule between two points), moved by how far registered actor i was pushed this frame |
| `set_shadow_from_hit_shape` | Puts actor o's blob shadow under its hit shape: centred on the shape's middle, as long as the shape and turned the way it points (in the floor plane) |
| `set_shadow_from_shadow_def` | Puts actor o's blob shadow where its shadow definition says, without building the hit shape: under the point for a sphere (no length, no turn), or as ... |

### [hit_shapes.c](hit_shapes.c)

| Function | What it does |
|---|---|
| `Hit_RecordActorPair` | Records the attacker and target actor identities on a hit, increments the attacker's hit serial, and mirrors the log to a projectile's owner when present |

### [hit_shapes_2.c](hit_shapes_2.c)

| Function | What it does |
|---|---|
| `Hit_TestSegmentSphere` | Finds the entry contact point of segment (a, b) against the sphere at center of given radius; returns 1 on hit |

### [hit_shapes_margin.c](hit_shapes_margin.c)

| Function | What it does |
|---|---|
| `find_segment_sphere_boundary_point_with_additional_admission_margin_candidate` | Finds the boundary contact point of segment (a, b) against the sphere at center within radius + margin; returns 1 when within margin |

### [overlap_tests.c](overlap_tests.c)

| Function | What it does |
|---|---|
| `test_sphere_overlap` | Tests two spheres; when they overlap, writes in `push` the move that takes sphere A out of sphere B (nothing when the centres coincide) and returns 1 |
| `test_capsule_sphere_overlap` |  |
| `test_capsule_capsule_overlap` | Tests capsule A against capsule B (their radii added): returns 1 when they overlap, and writes in `push` the move that takes B out of A. It looks at where the ... |
| `scale_push_to_depth` | Makes `push` the vector `direction` (which is `distance` long) stretched to the depth of the overlap, `reach` - `distance`. Leaves `push` alone when `distance` ... |
| `find_closest_point_on_segment` | Gives the point of the segment from `start` to `end` (along `dir`, `length` long) that lies closest to `point` |
| `get_push_past_sphere` | get_push_past_sphere: collision, push out of sphere along |
| `resolve_directed_angular_volume_contact_point_candidate` | Tests a sphere against a cone (from `coneApex` along `coneAxis`, `coneLength` long and `coneHalfWidth` wide at its open end): returns 1 when they touch and ... |

### [push_walls.c](push_walls.c)

| Function | What it does |
|---|---|
| `set_push_wall` | Turns on a wall of the given kind where actor \*obj stands |
| `clear_push_wall` | Turns the wall off when it is of the given kind |
| `clear_push_walls` |  |
| `push_players_behind_wall` | Holds the players back from the wall at actor wall->obj: a player with y below -870 is moved to 200 units before the actor's z when it has got past that point |
| `run_push_wall` | Runs the wall once a frame: keeps the players behind it while it is on |

Made by `tools/signs.py`.
