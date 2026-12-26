#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > licker_leap.h */
#ifndef LICKER_LEAP_H
#define LICKER_LEAP_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "vu0.h"

typedef struct {
    f32 frame;          /* 0x00 */
    f32 pad4;           /* 0x04 */
    void *seq;          /* 0x08 */
    u8 active;          /* 0x0C */
    s8 event;           /* 0x0D */
    u16 motion;         /* 0x0E */
    s32 blendStep;      /* 0x10 */
    f32 weight;         /* 0x14 */
    s16 blendKind;      /* 0x18 */
    u8 pad1A[6];
} LickerLeapTrackView;      /* 0x20 */

typedef struct {
    union {
        Thing e;
        struct {
            u8 pad0[0x1E4];
            LickerLeapTrackView tracks[12]; /* 0x1E4 */
            u8 pad364[0x4FC - 0x364];
            Vec3 savedRootMove;         /* 0x4FC */
        };
        struct {
            u8 padC40[ENM_VER(0xC40, 0xC5C)];
            f32 leapScale;              /* 0xC40 / 0xC5C */
            u8 padC44[ENM_VER(0xD00, 0xD18) - ENM_VER(0xC44, 0xC60)];
            f32 normal[3];              /* 0xD00 / 0xD18 */
            Vec3 wallHit;               /* 0xD0C / 0xD24 */
            u8 padD18[ENM_VER(0xD30, 0xD48) - ENM_VER(0xD18, 0xD30)];
            s16 savedMotion;            /* 0xD30 / 0xD48 */
        };
    };
} LickerLeapView;

extern Vec3 D_006DBD60;
extern Vec3 D_006DBD70;
extern f32 D_00239E84;

void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);
void PointToPoint(f32 *out, f32 *a, f32 *b);
void build_direction_pair_quaternion_from_normalized_sum_candidate(f32 *a, f32 *b, f32 *out);
void blend_actor_primary_and_secondary_channel_nodes_candidate(DrawObjFull *o, u16 a, f32 w0, f32 w1);
/* match: empty parameter list lets callers pass DrawObjFull * or Thing * while definition takes LickerLeapView *. */
void Licker_StartPitchBlendedLeap();
void Licker_StepOntoWallAhead(LickerLeapView *t);

#endif

#else
#ifndef LICKER_LEAP_H
#define LICKER_LEAP_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "vu0.h"

typedef struct {
    f32 frame;          /* 0x00 */
    f32 pad4;           /* 0x04 */
    void *seq;          /* 0x08 */
    u8 active;          /* 0x0C */
    s8 event;           /* 0x0D */
    u16 motion;         /* 0x0E */
    s32 blendStep;      /* 0x10 */
    f32 weight;         /* 0x14 */
    s16 blendKind;      /* 0x18 */
    u8 pad1A[6];
} LickerLeapTrackView;      /* 0x20 */

typedef struct {
    union {
        Thing e;
        struct {
            u8 pad0[0x1E4];
            LickerLeapTrackView tracks[12]; /* 0x1E4 */
            u8 pad364[0x4FC - 0x364];
            Vec3 savedRootMove;         /* 0x4FC */
        };
        struct {
            u8 padC40[ENM_VER(0xC40, 0xC5C)];
            f32 leapScale;              /* 0xC40 / 0xC5C */
            u8 padC44[ENM_VER(0xD00, 0xD18) - ENM_VER(0xC44, 0xC60)];
            f32 normal[3];              /* 0xD00 / 0xD18 */
            Vec3 wallHit;               /* 0xD0C / 0xD24 */
            u8 padD18[ENM_VER(0xD30, 0xD48) - ENM_VER(0xD18, 0xD30)];
            s16 savedMotion;            /* 0xD30 / 0xD48 */
        };
    };
} LickerLeapView;

extern Vec3 D_006DBD60;
extern Vec3 D_006DBD70;
extern f32 D_00239E84;

void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);
void PointToPoint(f32 *out, f32 *a, f32 *b);
void build_direction_pair_quaternion_from_normalized_sum_candidate(f32 *a, f32 *b, f32 *out);
void initialize_animation_channel(f32 start, DrawObjFull *o, s32 motion, s32 track, s32 d);
void blend_actor_primary_and_secondary_channel_nodes_candidate(DrawObjFull *o, u16 a, f32 w0, f32 w1);
/* match: empty parameter list lets callers pass DrawObjFull * or Thing * while definition takes LickerLeapView *. */
void Licker_StartPitchBlendedLeap();
void Licker_StepOntoWallAhead(LickerLeapView *t);

#endif

#endif
