# Maths

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **maths**

**This folder:** Angles, vectors and matrices.

Built into the main executable, SUBMAIN.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [engine_math.c](engine_math.c)

| Function | What it does |
|---|---|
| `flPS2SinCosFast` | File 2's symbol list starts a second piece at L_poly; the routine runs on into it |
| `flPS2SinCosFastTail` | The second half of flPS2SinCosFast in File 2 (the sine polynomial); not called on its own |
| `flSinCos` | Gives the sine and cosine of an angle through the fast VU0 routine |
| `flmatInit` | m = the identity matrix |
| `flmatInit33` | The 3x3 part of m becomes the identity; the translation stays |
| `flmatMakeScale` | m = a matrix that scales by x, y and z |
| `flmatMakeScale33` | The 3x3 part of m becomes a scale by x, y and z; the translation stays |
| `flmatMakeTrans` | m = a matrix that moves by x, y and z |
| `RotateX` | The 3x3 part of m = m \* (rotation by angle about x); the rotation's rows are (1, 0, 0), (0, c, s), (0, -s, c) |
| `RotateY` | The 3x3 part of m = m \* (rotation by angle about y); the rotation's rows are (c, 0, -s), (0, 1, 0), (s, 0, c) |
| `RotateZ` | The 3x3 part of m = m \* (rotation by angle about z); the rotation's rows are (c, s, 0), (-s, c, 0), (0, 0, 1) |
| `flmatRotX33` | The 3x3 part of m = m \* (rotation by angle about x) |
| `flmatRotY33` | The 3x3 part of m = m \* (rotation by angle about y) |
| `flmatRotZ33` | The 3x3 part of m = m \* (rotation by angle about z) |
| `flmatSetXYZ33` | The rotation part of m becomes rotations about x, then y, then z |
| `flmatSetXZY33` | The rotation part of m becomes rotations about x, then z, then y |
| `flmatSetYXZ33` | The rotation part of m becomes rotations about y, then x, then z |
| `flmatSetZYX33` | The rotation part of m becomes rotations about z, then y, then x |
| `flmatRotXYZ33` | m rotated about x, then y, then z |
| `flmatRotXZY33` | m rotated about x, then z, then y |
| `flmatRotZYX33` | m rotated about z, then y, then x |
| `flmatRotZXY33` | m rotated about z, then x, then y |
| `flmatMakeLookAt` | m = the view matrix of a camera at eye looking at target, with up as the up direction |
| `flmatTranspose33` | Transposes the 3x3 part of m |
| `flmatMul` | dst = lhs \* rhs |
| `flmatMul2` | m = m \* other |
| `flmatMul33` | The 3x3 part of dst = lhs \* rhs (3x3); the rest of dst stays |
| `flmatMul33_2` | The 3x3 part of m = m \* other (3x3) |
| `flmatInvert` | dst = the inverse of src, a rotation with scale and translation: the 3x3 part transposed and divided by each row's squared length, the translation turned back ... |
| `flmatCopy` | dst = src, a whole matrix in four 128-bit moves |
| `flmatBlend` | dst = first \* weightFirst + second \* weightSecond, its rotation made orthonormal again (rows 0 and 1 normalised, row 2 and then row 1 rebuilt from cross ... |
| `flvecApplyMat33` | out = vec \* (the 3x3 part of m): vec turned by m's rotation |
| `flvecApplyMat33_2` | vec = vec \* (the 3x3 part of m) |
| `flvecApplyMatTrans` | out (4 floats) = (vec, 1) \* m, with x, y and z divided by w and out[3] keeping w: a point through a projection |
| `flvecRotX` | vec turned by angle about the x axis |
| `flvecRotY` | vec turned by angle about the y axis |
| `flvecRotZ` | vec turned by angle about the z axis |
| `flvecCalcLength` | The length of vec |
| `flvecCalcDistance` | The distance between from and to |
| `flvecNormalize` | vec = vec / its length |
| `flvecInnerProduct` | The dot product of lhs and rhs (three components) |
| `flvecOuterProduct` | out = the cross product lhs x rhs |
| `flSqrt` | The square root of x, on VU0 |
| `flQuatCnv` | m = the rotation matrix of quaternion quat (x, y, z, w); quat need not be unit length (a zero quat gives the identity matrix) |
| `flQuatMul` | out = a \* b, quaternions (x, y, z, w): the turn b followed by a |

### [engine_util.c](engine_util.c)

| Function | What it does |
|---|---|
| `plBMPGetPixelAddressFromImage` | The pixels of the BMP file bmp (its header's offBits on from its start), or NULL with a debug message when bmp does not start with BMP_SIGNATURE |
| `plmatMakeLookDir` | m = a rotation matrix whose row 0 is dir, row 1 the up direction made square to it, and row 2 the side direction (dir x up), all of unit length; the w column ... |
| `plvecCalcLength` | The length of a 3-vector, in plain C |
| `plvecNormalize` | Scales the 3-vector vec to unit length; a zero vector stays zero |
| `plvecOuterProduct` | dst = the cross product lhs x rhs |

### [geom.c](geom.c)

| Function | What it does |
|---|---|
| `func_00346C50` |  |
| `sin_byte_angle` | sin of a 0x100-a-turn angle |
| `func_00346DE0` | The angles from one character to another |
| `func_00346E40` | The angles from one character's bone to another's (their positions while they have no bones) |
| `get_shorter_turn_direction` | Which way is shorter from heading a to heading b: 1 or -1 |
| `func_00346BB0` | Turns \*cur by step towards to: 1 once it is there |
| `func_00340140` | The heading from a to b the other way round: atan2(dx, dz) |
| `get_pitch_between_points` | The pitch from a to b: atan2(dy, the flat distance) |
| `func_003426E0` | Which loaded effect model id is (-1: none) |
| `func_00342450` | Which of the room's object models is id (-1: none) |
| `func_003419F0` | Asks for effect movie id (0x80 instead in room 0's variant 1) and lets go of the one playing; it starts on the next frame |
| `func_00341A70` | Starts the movie asked for, once |
| `draw_message_screen` | The per-frame work while a message is up (installed by func_00341B20/func_00341B50) |
| `func_00341B20` | Starts the message screen: clears the effects and installs draw_message_screen as its per-frame render callback |
| `func_00341B50` | The same, when a message comes up (compiles to the same code as func_00341B20) |
| `func_00340FC0` | out = p + s \* the direction of dir |
| `func_003400C0` | The sine of a game angle (0x10000 a turn) |
| `func_00340100` | The cosine of a 16-bit angle |
| `func_00341140` | The point on the line through a and b nearest p |
| `find_nearest_point_on_line` | The point on the line through a and b nearest p (x, z pairs) |
| `func_00341050` | Whether the segment a-b passes within r of p |
| `pull_point_into_positive_xz` | Moves b towards a until neither its x nor its z is below 0 (then clamps them) |
| `func_00341460` | A matrix whose y axis is up and z axis points from to towards from (x = z across y) |
| `func_00341550` | Eases from a to b: y at t along the curve (0, 0) (1 - h, h) (1, 1), h = (1 + k) / 2 |
| `func_003415E0` | The point at t on the quadratic Bezier curve a b c (out) |
| `bezier_point_xz` | The same in two dimensions |
| `PointToPoint` | out = a - b |
| `sub_xz` | out = a - b (x, z) |
| `func_003404F0` | out = a + b |
| `func_00340560` | out = a - b |
| `func_003405D0` | out = v \* s |
| `get_triangle_area_x2` | Twice the signed area of the triangle a, b, c |
| `NormalClipCheckF3` | Whether p is in the triangle a, b, c: 1 when it is and the triangle turns clockwise, 2 when it is and it turns the other way, 0 when not (or it is flat) |
| `func_00340C50` | Whether p is inside the n-sided polygon poly: fans it into triangles from the first point and counts the ones p is in, by their winding against the polygon's |
| `get_turn_side` | The cross product of b - a and c - a: > 0 when c is to the left of a to b |
| `test_point_in_triangle` | Whether p is in the triangle a b c: 1 inside a clockwise one, 2 an anticlockwise one, 0 not (or a degenerate one) |
| `func_00340940` | Whether p is in the polygon of n points pts (x, z pairs): fans it into triangles from the first point and counts the ones p is in, by their winding against the ... |
| `func_00340DB0` | Whether p is in the 4-point polygon pts or within r of one of its edges |
| `func_00346F20` | The per-frame turn from heading from to heading to over n frames (the short way round) |
| `UnitNormalVectorCCW` | The unit normal of triangle b a p (p - b across a - b) into out; 0 when it is flat |
| `get_triangle_normal` | The unit normal of triangle a b c ((b - c) across (a - c)) into out; 0 when it is flat |
| `truncate_float` | x with its fraction dropped (towards 0) |
| `get_matrix_yaw` | The angle between the x axis and where the matrix m turns it |
| `func_003419E0` | Passes on to func_001CF5A0, which sets render state 4 from D_00320A34 |
| `func_00346F60` |  |

Drafts that do not match the game yet: `func_00346CD0`.

### [geom_f2.c](geom_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00344C80` | Opens the message screen: clears the effect work, then starts its drawing and the interface's |
| `func_00345610` | Copies object id's set of blocks from the room object model into w; the set (-1: no such object) |
| `func_00345710` | As SUBMAIN's func_00342450: which of the room's object models is id (-1: none) |
| `HasBones` |  |
| `func_0034A0E0` | As SUBMAIN's func_00346E40 (the angles from one character's bone to another's, their positions while they have no bones), for two active characters only |
| `func_00344340` | Where the line from p along d crosses the one from q along e, on the ground plane: 1 with it in out (z 0), 0 when either direction is zero or they are parallel |

### [mathf.c](mathf.c)

| Function | What it does |
|---|---|
| `flmatScaleVector33` | m = m \* (a scale by the vector scale's x, y and z), in the 3x3 part only |
| `flvecCopy` | Copies a three-float vector |
| `flConvertStoR` | A 16-bit angle (0x10000 to a full turn) in radians, from -pi to pi |
| `flAbs` | The absolute value of x |
| `flAbsSqrt` | The square root of the absolute value of x |
| `flArcCos` | The arc cosine of x |
| `flArcSin` | The arc sine of x, worked out from the arc tangent of x / sqrt(1 - x^2) |
| `flArcTan` | The arc tangent of x |
| `flArcTan2` | The arc tangent of y / x, in the right quarter of the circle |
| `func_00191B60` | The sine of x, on VU0 |
| `flCos` | The cosine of x, on VU0 |
| `flFloor` | x rounded down |
| `flFraction` | The part of x after the decimal point |

Made by `tools/signs.py`.
