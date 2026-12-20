/* BOTH GAMES | game > enemies > gamma hunter > motion_data.c */
/* The two idle choices on land and in water, the grab offsets and the root-motion scales. */
#include "gamma_hunter_actions.h"

GammaMotionPair D_006D62F0 = { { { 1, 2 }, { 3, 3 } } };

Vec3 D_006D6300 = { 0.0f, 100.0f, 78.0f };
Vec3 D_006D6310 = { 0.0f, 0.0f, -75.0f };
Vec3 D_006D6320 = { 0.0f, 0.0f, -75.0f };
Vec3 D_006D6330 = { 0.0f, 0.0f, -117.6f };
Vec3 D_006D6340 = { 0.0f, 0.0f, -117.6f };
Vec3 D_006D6350 = { 0.0f, 0.0f, -75.0f };

/* Y and Z scales selected by the movement variant. */
GammaScaleTable D_006D6360 = { {
    { 1.0f, 1.0f },
    { 0.75f, 5.0f / 3.0f },
    { 1.8f, 1.0f },
    { 1.55f, 5.0f / 3.0f },
    { 2.5f, 1.0f },
    { 2.5f, 5.0f / 3.0f },
} };

Vec3 D_006D6390 = { 0.0f, 20.0f, -50.0f };
Vec3 D_006D63A0 = { 0.0f, 20.0f, 50.0f };
Vec3 D_006D63B0 = { 0.0f, 500.0f, 200.0f };
