/* BOTH GAMES | game > enemies > scissortail > probes.c */
/* Each of the four wall checks runs from the near point to the far point on the same axis. */
#include "scissortail.h"

CardinalPts D_006DE730 = { {
    { 1000.0f, 0.0f, 0.0f },
    { -1000.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 1000.0f },
    { 0.0f, 0.0f, -1000.0f },
} };

CardinalPts D_006DE760 = { {
    { -100.0f, 0.0f, 0.0f },
    { 100.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, -100.0f },
    { 0.0f, 0.0f, 100.0f },
} };

Vec3 D_006DE790 = { 0.0f, 50.0f, 60.0f };
Vec3 D_006DE7B0 = { 0.0f, 0.0f, 150.0f };
Vec3 D_006DE7C0 = { 0.0f, 0.0f, 150.0f };
Vec3 D_006DE7E0 = { 0.0f, 1.0f, 0.0f };
