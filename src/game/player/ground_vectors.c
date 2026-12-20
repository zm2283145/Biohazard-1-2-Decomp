/* BOTH GAMES | game > player > ground_vectors.c */
/* Char_BounceHeadingOffWall uses the forward and up directions. */
#include "common.h"

Vec3 D_006D6210 = { 0.0f, 0.0f, 1.0f };
Vec3 D_006D6220 = { 0.0f, 1.0f, 0.0f };

/* Char_TiltToGround samples ahead, left and right and compares the slope to up. */
Vec3 D_006DEC28 __attribute__((aligned(8))) = { 0.0f, 0.0f, -40.0f };
Vec3 D_006DEC38 __attribute__((aligned(8))) = { 0.0f, 0.0f, 40.0f };
Vec3 D_006DEC48 __attribute__((aligned(8))) = { 0.0f, 0.0f, 40.0f };
Vec3 D_006DEC58 __attribute__((aligned(8))) = { 0.0f, 1.0f, 0.0f };

/* Straight ahead: Char_GuardBlockFrontHit turns it to the hitter's heading. */
Vec3 gGuardAheadDir __attribute__((aligned(8))) = { 0.0f, 0.0f, 1.0f };
