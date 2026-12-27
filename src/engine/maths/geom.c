// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | engine > maths > geom.c */
#include "common.h"
#include "object.h"
#include "model.h"
#include "vu0.h"

/* Headings between points. */

f32 flArcTan2(f32 y, f32 x);
extern f32 kTinyX;      /* (a tiny x, so the heading of straight up/down is defined) */

/* The heading (0x10000 a turn) from a to b, in the x-z plane.
   Both games. */
s16 func_00346C50(const f32 *a, const f32 *b);
s16 func_00346C50(const f32 *a, const f32 *b) {
    f32 d[3];
    u8 k = 2;

    d[0] = b[0] - a[0];
    d[1] = b[1] - a[1];
    d[2] = b[2] - a[2];
    if (d[0] == 0.0f) {
        d[0] = kTinyX;
    }
    /* match: reading d[2] through a u8 keeps d in memory, as the original does (reloaded after the stores) */
    return flConvertRtoS(flArcTan2(d[0], d[k]));
}

f32 flSin(f32 x);   /* sin */
extern f32 D_00239CEC;      /* pi / 4: one unit is an eighth of a turn */

#ifndef VERSION_F2
/* sin of an angle in eighths of a turn (a * pi / 4 radians).
   File 1 only. */
f32 Angle_SinEighthTurns(u8 a) {
    return flSin(D_00239CEC * (f32)(u32)a);
}
#endif

f32 Math_SafeSqrt(f32 x);

/* Three 16-bit angles (w is left as it is). */
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Ang;

/* The pitch (x) and heading (y) from a point to another, z 0.
   Both games. */
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to) {
    Vec3 d;
    Ang a;
    f32 h;

    d.x = to[0] - from[0];
    d.y = to[1] - from[1];
    d.z = to[2] - from[2];
    if (d.x == 0.0f) {
        d.x = kTinyX;
    }
    h = Math_SafeSqrt(((f32 *)&d)[0] * ((f32 *)&d)[0] + ((f32 *)&d)[2] * ((f32 *)&d)[2]);
    if (h == 0.0f) {
        h = kTinyX;
    }
    a.y = flConvertRtoS(flArcTan2(((f32 *)&d)[0], ((f32 *)&d)[2]));
    a.x = flConvertRtoS(flArcTan2(((f32 *)&d)[1], h));
    a.z = 0;
    *(Ang *)ang = a;
}

/* The angles from one character to another.
   File 1 only. */
void func_00346DE0(DrawObjFull *o, DrawObjFull *p, s16 *ang) {
    Ang a;

    Geom_PitchAndHeadingTo((s16 *)&a, o->pos, p->pos);
    *(Ang *)ang = a;
}

#ifndef VERSION_F2
/* The angles from one character's bone to another's (their positions while they have no bones).
   File 1 only. */
void get_angles_between_bones(DrawObjFull *o, u16 bone, DrawObjFull *p, u16 pbone, s16 *ang) {
    Ang a;
    const f32 *from;
    const f32 *to;

    if (*(FlBone **)&o->model->unk0[0x820] != NULL) {
        from = ((FlBone **)&o->model->unk0[0x820])[bone]->world[3];
    } else {
        from = o->pos;
    }
    if (*(FlBone **)&p->model->unk0[0x820] != NULL) {
        to = ((FlBone **)&p->model->unk0[0x820])[pbone]->world[3];
    } else {
        to = p->pos;
    }
    Geom_PitchAndHeadingTo((s16 *)&a, from, to);
    *(Ang *)ang = a;
}
#endif

/* Which way is shorter from heading a to heading b: 1 or -1.
   Both games. */
s16 get_shorter_turn_direction(s16 a, s16 b) {
    return ((b - a) & 0x8000) ? -1 : 1;
}

/* Turns *cur by step towards to: 1 once it is there.
   Both games. */
s32 Angle_TurnToward(s16 *cur, s16 to, s16 step) {
    s16 d = to - *cur;

    if ((u16)d > 0x8000) {
        *cur -= step;
        if (d + step >= 0) {
            *cur = to;
            return 1;
        }
    } else {
        *cur += step;
        if (d - step <= 0) {
            *cur = to;
            return 1;
        }
    }
    return 0;
}

/* The heading from a to b, atan2(dx, dz), as func_00346C50 gives it. Only the guard differs: this one swaps a zero dz
   for kTinyX (0.0001), that one a zero dx. The difference shows only when that coordinate is exactly zero, and then by
   about 0.0001 radians (one unit of the 65,536 to a turn), so it is not a bug.
   Both games. */
u16 get_yaw_between_points(const f32 *a, const f32 *b) {
    f32 x = b[0] - a[0];
    f32 z = b[2] - a[2];

    if (z == 0.0f) {
        z = kTinyX;
    }
    return flConvertRtoS(flArcTan2(x, z));
}

f32 sqrt_abs(f32 x);

/* The pitch from a to b: atan2(dy, the flat distance).
   Both games. */
u16 get_pitch_between_points(const f32 *a, const f32 *b) {
    f32 d[3];
    f32 h;

    d[0] = b[0] - a[0];
    d[1] = b[1] - a[1];
    d[2] = b[2] - a[2];
    h = sqrt_abs(d[0] * d[0] + d[2] * d[2]);
    if (h == 0.0f) {
        h = kTinyX;
    }
    return flConvertRtoS(flArcTan2(d[1], h));
}

/* The effect models loaded. */
typedef struct {
    u8 unk0[0x820];
    s16 count;          /* 0x820 */
    s16 unk822;
    s16 ids[1];         /* 0x824 */
} EffectModels;

extern EffectModels D_00389750;

/* Which loaded effect model id is (-1: none).
   Both games. */
s16 Effect_FindModelIndex(s16 id) {
    s32 i;

    for (i = 0; i < D_00389750.count; i++) {
        if (id == D_00389750.ids[i]) {
            return i;
        }
    }
    return -1;
}

#include "model.h"

extern RoomObjModel D_0039A3D0;

/* Which of the room's object models is id (-1: none).
   File 1 only. */
s16 func_00342450(s16 id) {
    s32 i;

    for (i = 0; i < D_0039A3D0.nroots; i++) {
        if (id == (s16)D_0039A3D0.rootId[i]) {
            return i;
        }
    }
    return -1;
}

/* The effect movie asked for (id in D_00320A44), to start on the next frame (D_00320A42: 1 asked, 2 started). */
extern u8 D_00320A42[];
extern u16 D_00320A44[];
void load_effect_movie(s32 id);

#include "options.h"

extern u8 gMovieWork[0x98];
void release_effect_movie(void);

/* Asks for effect movie id (0x80 instead in scenario 0, room 1) and lets go of the one playing; it starts on the next frame.
   Both games. */
void EffectMovie_Request(s32 id) {
    release_effect_movie();
    if (gOptions.scenario == 0 && gOptions.room == 1) {
        id = 0x80;
    }
    memset(gMovieWork, 0, sizeof(gMovieWork));
    D_00320A44[0] = id;
    D_00320A42[0] = 1;
}

/* Starts the movie asked for, once.
   Both games. */
void EffectMovie_StartRequested(void) {
    if (D_00320A42[0] == 1) {
        load_effect_movie(D_00320A44[0]);
        D_00320A42[0] = 2;
    }
}

void clear_frame_callbacks(void);
void register_unique_render_callback_up(void (*fn)(void));
void start_message_queue(void);
void draw_message_screen(void);

void begin_render_pass_once(void);
void DrawCb_RunFrame(void);
void Backdrop_DrawBarsAndFade(void);

/* The per-frame work while a message is up (installed by func_00341B20/func_00341B50).
   Both games. */
void draw_message_screen(void) {
    begin_render_pass_once();
    DrawCb_RunFrame();
    Backdrop_DrawBarsAndFade();
}

/* Starts the message screen: clears the effects and installs draw_message_screen as its per-frame render callback.
   File 1 only. */
void func_00341B20(void) {
    clear_frame_callbacks();
    register_unique_render_callback_up(draw_message_screen);
    start_message_queue();
}

/* The same, when a message comes up (compiles to the same code as func_00341B20).
   File 1 only. */
void func_00341B50(void) {
    clear_frame_callbacks();
    register_unique_render_callback_up(draw_message_screen);
    start_message_queue();
}

/* out = p + s * the direction of dir.
   Both games. */
void Vec3_AddScaledDirection(f32 s, const f32 *dir, const f32 *p, f32 *out) {
    f32 d[4];

    flvecCopy(d, dir);
    flvecNormalize(d);
    out[0] = p[0] + d[0] * s;
    out[1] = p[1] + d[1] * s;
    out[2] = p[2] + d[2] * s;
}

f32 flCos(f32 x);
extern f32 D_00239CD4;          /* 2 pi / 65536 */

f32 flSin(f32 x);

/* The sine of a game angle (0x10000 a turn).
   File 1 only. */
f32 func_003400C0(u16 a) {
    return flSin(D_00239CD4 * (u32)a);
}

/* The cosine of a 16-bit angle.
   File 1 only. */
f32 func_00340100(u16 a) {
    return flCos(D_00239CD4 * (u32)a);
}

/* The point on the line through a and b nearest p.
   Both games. */
void find_nearest_point_on_line_3d(const f32 *a, const f32 *b, const f32 *p, f32 *out) {
    f32 dx = b[0] - a[0];
    f32 dy = b[1] - a[1];
    f32 dz = b[2] - a[2];
    f32 t;

    t = (a[2] * dz + (a[1] * dy + (a[0] * dx - dx * p[0]) - dy * p[1]) - dz * p[2]) /
        (-(dx * dx) - dy * dy - dz * dz);
    out[0] = a[0] + dx * t;
    out[1] = a[1] + dy * t;
    out[2] = a[2] + dz * t;
}

/* The point on the line through a and b nearest p (x, z pairs).
   Both games. */
void find_nearest_point_on_line(const f32 *a, const f32 *b, const f32 *p, f32 *out) {
    f32 dx = b[0] - a[0];
    f32 dz = b[1] - a[1];
    f32 t;

    t = (a[1] * dz + (a[0] * dx - dx * p[0]) - dz * p[1]) / (-(dx * dx) - dz * dz);
    out[0] = a[0] + dx * t;
    out[1] = a[1] + dz * t;
}

void PointToPoint(f32 *out, const f32 *a, const f32 *b);

/* Whether the segment a-b passes within r of p.
   Both games. */
s32 Segment_IsNearPoint(f32 r, const f32 *a, const f32 *b, const f32 *p) {
    f32 u[4];
    f32 w[4];
    f32 q[4];

    find_nearest_point_on_line_3d(a, b, p, q);
    if (flvecCalcDistance(q, p) > r) {
        return 0;
    }
    PointToPoint(u, a, q);
    PointToPoint(w, b, q);
    if (flvecInnerProduct(u, w) < 0.0f) {
        return 1;
    }
    if (flvecCalcDistance(a, p) < r) {
        return 1;
    }
    return flvecCalcDistance(b, p) < r;
}

/* Moves b towards a until neither its x nor its z is below 0 (then clamps them).
   Both games. */
void pull_point_into_positive_xz(const f32 *a, f32 *b) {
    f32 t;
    f32 d;
    f32 u;

    if (b[0] < 0.0f || b[2] < 0.0f) {
        t = 0.0f;
        if (b[0] < t) {
            d = a[0] - b[0];
            if (d != 0.0f) {
                t = flAbs(b[0] / d);
            }
        }
        if (b[2] < 0.0f) {
            d = a[2] - b[2];
            if (d != 0.0f) {
                u = flAbs(b[2] / d);
                if (t < u) {
                    t = u;
                }
            }
        }
        b[0] = b[0] + t * (a[0] - b[0]);
        b[1] = b[1] + t * (a[1] - b[1]);
        b[2] = b[2] + t * (a[2] - b[2]);
        if (b[0] < 0.0f) {
            b[0] = 0.0f;
        }
        if (b[2] < 0.0f) {
            b[2] = 0.0f;
        }
    }
}

/* A matrix whose y axis is up and z axis points from to towards from (x = z across y).
   Both games. */
void Mtx_MakeFacing(const f32 *up, const f32 *from, const f32 *to, f32 *m) {
    f32 z[4];
    f32 x[4];

    m[3] = 0.0f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    m[12] = 0.0f;
    m[13] = 0.0f;
    m[14] = 0.0f;
    m[15] = 0.0f;
    z[0] = from[0] - to[0];
    z[1] = from[1] - to[1];
    z[2] = from[2] - to[2];
    flvecNormalize(z);
    m[4] = up[0];
    m[5] = up[1];
    m[6] = up[2];
    m[8] = z[0];
    m[9] = z[1];
    m[10] = z[2];
    flvecOuterProduct(x, z, up);
    m[0] = x[0];
    m[1] = x[1];
    m[2] = x[2];
}

void bezier_point_xz(f32 t, const f32 *a, const f32 *b, const f32 *c, f32 *out);
void sub_xz(f32 *out, const f32 *a, const f32 *b);

/* Eases from a to b: y at t along the curve (0, 0) (1 - h, h) (1, 1), h = (1 + k) / 2.
   Both games. */
f32 Math_EaseBetween(f32 a, f32 b, f32 t, f32 k) {
    f32 p0[2];
    f32 p1[2];
    f32 p2[2];
    f32 out[2];

    k = (1.0f + k) / 2.0f;
    p0[0] = p0[1] = 0.0f;
    p1[0] = 1.0f - k;
    p1[1] = k;
    p2[0] = p2[1] = 1.0f;
    bezier_point_xz(t, p0, p1, p2, out);
    return a + out[1] * (b - a);
}

/* The point at t on the quadratic Bezier curve a b c (out).
   Both games. */
void bezier_point_xyz(f32 t, const f32 *a, const f32 *b, const f32 *c, f32 *out) {
    f32 d[4];
    f32 p[4];
    f32 q[4];

    PointToPoint(d, b, a);
    p[0] = a[0] + d[0] * t;
    p[1] = a[1] + d[1] * t;
    p[2] = a[2] + d[2] * t;
    PointToPoint(d, c, b);
    q[0] = b[0] + d[0] * t;
    q[1] = b[1] + d[1] * t;
    q[2] = b[2] + d[2] * t;
    PointToPoint(d, q, p);
    out[0] = p[0] + d[0] * t;
    out[1] = p[1] + d[1] * t;
    out[2] = p[2] + d[2] * t;
}

/* The same in two dimensions.
   Both games. */
void bezier_point_xz(f32 t, const f32 *a, const f32 *b, const f32 *c, f32 *out) {
    f32 d[2];
    f32 p[2];
    f32 q[2];

    sub_xz(d, b, a);
    p[0] = a[0] + d[0] * t;
    p[1] = a[1] + d[1] * t;
    sub_xz(d, c, b);
    q[0] = b[0] + d[0] * t;
    q[1] = b[1] + d[1] * t;
    sub_xz(d, q, p);
    out[0] = p[0] + d[0] * t;
    out[1] = p[1] + d[1] * t;
}

/* out = a - b (all three parts)
   Both games. */
/* match: VU0 (coprocessor 2) vector instructions, which the compiler does not emit from C, so inline asm. */
void PointToPoint(f32 *out, const f32 *a, const f32 *b) {
    f32 vb[4];
    f32 va[4];
    f32 *pb = vb;
    f32 *pa = va;

    *(Vec3 *)pb = *(Vec3 *)b;
    *(Vec3 *)pa = *(Vec3 *)a;
    asm volatile {
        lqc2 vf4, 0(pb)
        lqc2 vf5, 0(pa)
        vsub.xyz vf6, vf5, vf4
        sqc2 vf6, 0(pb)
    }
    *(Vec3 *)out = *(Vec3 *)vb;
}

void sub_xz(f32 *out, const f32 *a, const f32 *b);
/* out = a - b (x, z).
   Both games. */
/* match: VU0 (coprocessor 2) vector instructions, which the compiler does not emit from C, so inline asm. */
void sub_xz(f32 *out, const f32 *a, const f32 *b) {
    f32 vb[4];
    f32 va[4];
    f32 *pb = vb;
    f32 *pa = va;

    *(Vec3 *)pb = *(Vec3 *)b;
    *(Vec3 *)pa = *(Vec3 *)a;
    asm {
        lqc2 vf4, 0(pb)
        lqc2 vf5, 0(pa)
        vsub.xy vf6, vf5, vf4
        sqc2 vf6, 0(pb)
    }
    out[0] = vb[0];
    out[1] = vb[1];
}

/* out = a + b
   Both games. */
/* match: VU0 (coprocessor 2) vector instructions, which the compiler does not emit from C, so inline asm. */
void func_003404F0(f32 *out, const f32 *a, const f32 *b) {
    f32 va[4];
    f32 vb[4];
    f32 *pa = va;
    f32 *pb = vb;

    *(Vec3 *)pa = *(Vec3 *)a;
    *(Vec3 *)pb = *(Vec3 *)b;
    asm volatile {
        lqc2 vf4, 0(pa)
        lqc2 vf5, 0(pb)
        vadd.xyz vf6, vf4, vf5
        sqc2 vf6, 0(pa)
    }
    *(Vec3 *)out = *(Vec3 *)va;
}

/* out = a - b
   Both games. */
/* match: VU0 (coprocessor 2) vector instructions, which the compiler does not emit from C, so inline asm. */
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b) {
    f32 va[4];
    f32 vb[4];
    f32 *pa = va;
    f32 *pb = vb;

    *(Vec3 *)pa = *(Vec3 *)a;
    *(Vec3 *)pb = *(Vec3 *)b;
    asm volatile {
        lqc2 vf4, 0(pa)
        lqc2 vf5, 0(pb)
        vsub.xyz vf6, vf4, vf5
        sqc2 vf6, 0(pa)
    }
    *(Vec3 *)out = *(Vec3 *)va;
}

/* out = v * s
   Both games. */
/* match: VU0 (coprocessor 2) vector instructions, which the compiler does not emit from C, so inline asm. */
void Vec3_Scale(f32 *out, const f32 *v, f32 s) {
    f32 vv[4];
    f32 *pv = vv;

    *(Vec3 *)pv = *(Vec3 *)v;
    asm volatile {
        mfc1 t0, s
        qmtc2.ni t0, vf4
        lqc2 vf5, 0(pv)
        vmulx.xyz vf6, vf5, vf4x
        sqc2 vf6, 0(pv)
    }
    *(Vec3 *)out = *(Vec3 *)vv;
}

/* Point-in-polygon tests in the x-z plane (points are (x, z) pairs). */

/* Twice the signed area of the triangle a, b, c.
   Both games. */
f32 get_triangle_area_x2(const f32 *a, const f32 *b, const f32 *c) {
    return (b[0] - a[0]) * (c[1] - a[1]) - (c[0] - a[0]) * (b[1] - a[1]);
}

/* Whether p is in the triangle a, b, c: 1 when it is and the triangle turns clockwise, 2 when
   it is and it turns the other way, 0 when not (or it is flat).
   Both games. */
// src: MH1 0x00120A00
u8 NormalClipCheckF3(const f32 *a, const f32 *b, const f32 *c, const f32 *p) {
    f32 t = get_triangle_area_x2(a, b, c);

    if (t == 0.0f) {
        return 0;
    }
    if (t < 0.0f) {
        if (get_triangle_area_x2(a, b, p) > 0.0f) {
            return 0;
        }
        if (get_triangle_area_x2(b, c, p) > 0.0f) {
            return 0;
        }
        return get_triangle_area_x2(c, a, p) > 0.0f ? 0 : 1;
    }
    if (get_triangle_area_x2(a, b, p) < 0.0f) {
        return 0;
    }
    if (get_triangle_area_x2(b, c, p) < 0.0f) {
        return 0;
    }
    if (get_triangle_area_x2(c, a, p) < 0.0f) {
        return 0;
    }
    return 2;
}

/* Whether p is inside the n-sided polygon poly: fans it into triangles from the first point and counts the ones p is in,
   by their winding against the polygon's.
   Both games. */
s32 Polygon_ContainsPoint(const f32 (*poly)[2], const f32 *p, s32 n) {
    s32 area = 0;
    s32 i;
    s8 score;
    s32 clockwise;
    s32 j;
    u8 side;

    for (i = 0; i < n - 2; i++) {
        area += (s32)get_triangle_area_x2(poly[i], poly[i + 1], poly[i + 2]);
    }
    clockwise = area <= 0;
    score = 0;
    for (i = 0, j = 1; i < n - 2; i++, j++) {
        side = NormalClipCheckF3(poly[0], poly[j], poly[j + 1], p);
        if (side != 0) {
            if (clockwise) {
                if (side == 1) {
                    score++;
                } else {
                    score--;
                }
            } else {
                if (side == 2) {
                    score++;
                } else {
                    score--;
                }
            }
        }
    }
    return score > 0;
}

/* Point-in-polygon tests on x-z integer points (a zone's corners). */

/* The cross product of b - a and c - a: > 0 when c is to the left of a to b.
   Both games. */
s32 get_turn_side(const s32 *a, const s32 *b, const s32 *c) {
    s32 az = a[1];
    s32 ax = a[0];
    s32 bz = b[1];
    s32 bx = b[0];
    s32 cx = c[0];
    s32 cz = c[1];

    return (bx - ax) * (cz - az) - (cx - ax) * (bz - az);
}

/* Whether p is in the triangle a b c: 1 inside a clockwise one, 2 an anticlockwise one, 0 not
   (or a degenerate one).
   Both games. */
s32 test_point_in_triangle(const s32 *a, const s32 *b, const s32 *c, const s32 *p) {
    s32 s = get_turn_side(a, b, c);

    if (s == 0) {
        return 0;
    }
    if (s < 0) {
        if (get_turn_side(a, b, p) > 0) {
            return 0;
        }
        if (get_turn_side(b, c, p) > 0) {
            return 0;
        }
        if (get_turn_side(c, a, p) > 0) {
            return 0;
        }
        return 1;
    }
    if (get_turn_side(a, b, p) < 0) {
        return 0;
    }
    if (get_turn_side(b, c, p) < 0) {
        return 0;
    }
    if (get_turn_side(c, a, p) < 0) {
        return 0;
    }
    return 2;
}

/* Whether p is in the polygon of n points pts (x, z pairs): fans it into triangles from the
   first point and counts the ones p is in, by their winding against the polygon's.
   Both games. */
s32 Polygon_ContainsPointInt(s32 (*pts)[2], const s32 *p, s32 n) {
    s32 j = 0;
    s32 i;
    s8 score;
    s32 clockwise;
    s32 side;

    for (i = 0; i < n - 2; i++) {
        j += get_turn_side(pts[i], pts[i + 1], pts[i + 2]);
    }
    clockwise = j <= 0;
    score = 0;
    for (i = 0, j = 1; i < n - 2; i++, j++) {
        side = (u8)test_point_in_triangle(pts[0], pts[j], pts[j + 1], p);
        if (side) {
            if (clockwise) {
                if (side == 1) {
                    score++;
                } else {
                    score--;
                }
            } else if (side == 2) {
                score++;
            } else {
                score--;
            }
        }
    }
    return score > 0;
}

s32 Polygon_IsPointInsideOrNear(s32 (*pts)[2], const s32 *p, s32 n, f32 r);
/* match: p[i] - v as a helper: it fixes the order the original loads the two operands in.
   Both games. */
static inline f32 coord_minus(f32 *p, s32 i, f32 v) {
    return p[i] - v;
}

/* Whether p is in the 4-point polygon pts or within r of one of its edges.
   Both games. */
s32 Polygon_IsPointInsideOrNear(s32 (*pts)[2], const s32 *p, s32 n, f32 r) {
    f32 pf[2];
    f32 a[2];
    f32 b[2];
    f32 c[2];
    f32 u[2];
    f32 w[2];
    s32 i;
#ifdef VERSION_F2_PAL     /* match: pz and az after i, and dz before dx, set the registers. */
    f32 *pz;
    f32 *az;
    f32 dx;
    f32 dz;
#endif

    if (Polygon_ContainsPointInt(pts, p, n) == 1) {
        return 1;
    }
    r = r * r;
    pf[0] = p[0];
#ifdef VERSION_F2_PAL
    pz = &pf[1];
    *pz = p[1];
#else
    pf[1] = p[1];
#endif
    for (i = 0; i < 4; i++) {
#ifdef VERSION_F2_PAL
        az = &a[1];
        a[0] = pts[i][0];
        *az = pts[i][1];
#else
        a[0] = pts[i][0];
        a[1] = pts[i][1];
#endif
        b[0] = pts[(i + 1) & 3][0];
        b[1] = pts[(i + 1) & 3][1];
        find_nearest_point_on_line(a, b, pf, c);
#ifdef VERSION_F2_PAL
        dz = c[1] - *pz;
        dx = c[0] - pf[0];
        if (dx * dx + dz * dz <= r) {
#else
        if (coord_minus(c, 0, pf[0]) * coord_minus(c, 0, pf[0]) + coord_minus(c, 1, pf[1]) * coord_minus(c, 1, pf[1]) <= r) {
#endif
            sub_xz(u, a, c);
            sub_xz(w, b, c);
            if (u[0] * w[0] + u[1] * w[1] < 0.0f) {
                return 1;
            }
#ifdef VERSION_F2_PAL
            dz = *pz - *az;
            dx = pf[0] - a[0];
            if (dx * dx + dz * dz < r) {
#else
            if (coord_minus(pf, 0, a[0]) * coord_minus(pf, 0, a[0]) + coord_minus(pf, 1, a[1]) * coord_minus(pf, 1, a[1]) < r) {
#endif
                return 1;
            }
#ifdef VERSION_F2_PAL
            dz = *pz - b[1];
            dx = pf[0] - b[0];
            if (dx * dx + dz * dz < r) {
#else
            if (coord_minus(pf, 0, b[0]) * coord_minus(pf, 0, b[0]) + coord_minus(pf, 1, b[1]) * coord_minus(pf, 1, b[1]) < r) {
#endif
                return 1;
            }
        }
    }
    return 0;
}

/* The per-frame turn from heading from to heading to over n frames (the short way round).
   Both games. */
s16 Angle_GetTurnStep(u16 from, u16 to, s16 n) {
    return (s16)(to - from) / n;
}

void PointToPoint(f32 *out, const f32 *a, const f32 *b);

/* The unit normal of triangle b a p (p - b across a - b) into out; 0 when it is flat.
   Both games. */
// src: MH1-SYM 0x001208D0
s32 UnitNormalVectorCCW(const f32 *a, const f32 *b, const f32 *p, f32 *out) {
    f32 u[4];
    f32 w[4];

    PointToPoint(u, a, b);
    PointToPoint(w, p, b);
    flvecOuterProduct(out, w, u);
    flvecNormalize(out);
    return flvecCalcLength(out) != 0.0f;
}

/* The unit normal of triangle a b c ((b - c) across (a - c)) into out; 0 when it is flat.
   File 1 only. */
s32 get_triangle_normal(const f32 *a, const f32 *b, const f32 *c, f32 *out) {
    f32 u[4];
    f32 w[4];

    PointToPoint(u, a, c);
    PointToPoint(w, b, c);
    flvecOuterProduct(out, w, u);
    flvecNormalize(out);
    return flvecCalcLength(out) != 0.0f;
}

/* x with its fraction dropped (towards 0).
   Both games. */
f32 truncate_float(f32 x) {
    return (s32)x;
}

void func_001CF5A0(void);

/* The angle between the x axis and where the matrix m turns it.
   Both games. */
u16 get_matrix_yaw(const f32 *m) {
    f32 out[3];
    f32 axis[3];
    f32 c;
    f32 one;

    axis[0] = 1.0f;
    axis[1] = 0.0f;
    axis[2] = 0.0f;
    flvecApplyMat33(out, axis, m);
    flvecNormalize(out);
    flvecNormalize(axis);
    one = 1.0f;
    c = one * flvecInnerProduct(out, axis);
    return flConvertRtoS(flArcTan2(sqrt_abs(one - c * c), c));
}

/* Passes on to func_001CF5A0, which sets render state 4 from D_00320A34.
   Both games. */
void func_003419E0(void) {
    func_001CF5A0();
}
void flSetRenderState(s32 cmd, u32 arg);

s32 Camera_IsPointOnScreen(const f32 *pos);
#pragma push
#pragma opt_propagation off
/* match: without constant propagation at level 4 each failed test fills its branch with a move of 0; plain
   -O3 leaves those delay slots empty. */
#pragma optimization_level 4
/* Whether pos is on the screen (640 x 448, depth 0-1).
   Both games. */
s32 Camera_IsPointOnScreen(const f32 *pos) {
    Mat44 m;
    f32 v[4];

    flmatInit(&m);
    flSetRenderState(0x1A, (u32)&m);
    flvecrRotTransPers(v, pos);
    if (v[0] < 0.0f || v[0] > 640.0f) {
        return 0;
    }
    if (v[1] < 0.0f || v[1] > 448.0f) {
        return 0;
    }
    if (v[2] < 0.0f || v[2] > 1.0f) {
        return 0;
    }
    return 1;
}
#pragma pop
