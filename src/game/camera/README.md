# Camera

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **camera**

**This folder:** The camera: the room's fixed cameras, rails and paths, which one is in use, and the cut-scene camera.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [camera_shake_by_keys_f2.c](camera_shake_by_keys_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Task_ShakeCameraByKeys` | Moves the camera and what it looks at up and down by a table of keys, for so many frames or until the table's end |

### [room_camera_data.c](room_camera_data.c)

### [room_cameras.c](room_cameras.c)

| Function | What it does |
|---|---|
| `RoomCam_SetUp` | Sets the room's cameras up from f |
| `RoomCam_CalcEnd` | Works out end which of c: its four corners (on the ground), and from them the edges |
| `RoomCam_Choose` | Picks the room camera for our player's place (highest rank, keeping the current one on a tie or for 8 frames when it ranks below the old one), then gets its ... |
| `UnitNormalVectorCCW` | The unit normal of triangle b a p (as SUBMAIN's func_00340630) |
| `Plane_IsInFront` |  |
| `VER_LABEL` | Whether our player (+10 along y) lies on the inside of all six faces of camera c's zone |
| `RoomCam_SetFixed` | Sets the camera for a fixed room camera c (type 1): its eye at the second pair's first point, its angles, roll and field of view, and what it looks at: ... |
| `RoomCam_PlayerRatio` | How far our player is from camera c's end which (0 or 1) toward the other side: 0-1 |
| `RoomCam_PointRatio` | For point (x, z): its distance in from end which's first edge over the sum of that and its distance in from the second (each along its edge direction) |
| `RoomCam_BlendPoint` | The point at t:u between camera c's points pair (out) |
| `RoomCam_SetRail` | Sets the camera for room camera c (types 2-9): its eye along its first pair of points (or fixed), its roll and field of view blended the same way, and what it ... |
| `RoomCam_PathStep` | Camera c's path (cameras chained by next) n steps on |
| `RoomCam_SetPath` | Sets the camera for a path camera c (type 8): our player's place along the path (eased by a sixth a frame while the path stays the same) picks the camera along ... |
| `MsgCam_UpdateKeys` | Each frame of a message: the camera between its keys |
| `MsgCam_UpdateCut` | Each frame of a message: the cut's channels at their time, then the camera from them |

Made by `tools/signs.py`.
