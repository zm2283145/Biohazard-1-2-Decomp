/* FILE 1 ONLY | game > enemies > leechman > room_points_f1.c */
/* Spawn points in The Hive. The room number selects a count and the start of an XYZ list. */
#include "common.h"

Vec3 D_006FBDE8[] = { { 5870.0f, 0.0f, 3080.0f } };
Vec3 D_006FBE00[] = {
    { 6177.0f, 0.0f, 2361.0f },
    { 6896.0f, 0.0f, 2907.0f },
};
Vec3 D_006FBE18[] = { { 6716.0f, 0.0f, 2257.0f } };
Vec3 D_006FBE28[] = { { 6199.0f, 0.0f, 1682.0f } };
Vec3 D_006FBE38[] = { { 6950.0f, 0.0f, 3668.0f } };
Vec3 D_006FBE48[] = { { 6439.0f, 800.0f, 2306.0f } };
Vec3 D_006FBE60[] = {
    { 7044.0f, 800.0f, 2084.0f },
    { 6447.0f, 800.0f, 2760.0f },
    { 6192.0f, 800.0f, 2088.0f },
};
Vec3 D_006FBE88[] = { { 6750.0f, 800.0f, 2989.0f } };
Vec3 D_006FBEA0[] = {
    { 5800.0f, 800.0f, 1750.0f },
    { 5699.0f, 800.0f, 2595.0f },
};
Vec3 D_006FBEC0[] = {
    { 6850.0f, 0.0f, 4250.0f },
    { 6130.0f, 0.0f, 3940.0f },
};
Vec3 D_006FBEE0[] = {
    { 5900.0f, 0.0f, 3500.0f },
    { 6470.0f, 0.0f, 3200.0f },
};
Vec3 D_006FBEF8[] = { { 5800.0f, 400.0f, 1750.0f } };
Vec3 D_006FBF10[] = {
    { 7044.0f, 400.0f, 2084.0f },
    { 6447.0f, 400.0f, 2760.0f },
    { 6192.0f, 400.0f, 2088.0f },
};
Vec3 D_006FBF38[] = { { 6750.0f, 400.0f, 2990.0f } };
Vec3 D_006FBF50[] = {
    { 6200.0f, -400.0f, 1600.0f },
    { 6200.0f, -400.0f, 2900.0f },
};
Vec3 D_006FBF70[] = {
    { 7050.0f, -400.0f, 2250.0f },
    { 6750.0f, -400.0f, 1950.0f },
};
Vec3 D_006FBF88[] = { { 5950.0f, -400.0f, 1510.0f } };
Vec3 D_006FBFA0[] = {
    { 6850.0f, -400.0f, 4150.0f },
    { 7200.0f, -400.0f, 4700.0f },
    { 6200.0f, -400.0f, 3200.0f },
};
Vec3 D_006FBFD0[] = {
    { 6200.0f, -800.0f, 1600.0f },
    { 6200.0f, -800.0f, 2900.0f },
};
Vec3 D_006FBFE8[] = { { 5700.0f, -800.0f, 1550.0f } };
Vec3 D_006FBFF8[] = { { 5750.0f, -800.0f, 2300.1f } };

/* Leechman_Init clears both entries for room 27 when offline.
   D_006FC02B and D_006FC0AC are the count and pointer at that index. */
s8 gRoomLeechmanPointCounts[33] = {
    0, 0, 1, 0, 2, 1, 1, 1,
    1, 3, 1, 2, 2, 0, 2, 0,
    1, 0, 0, 0, 0, 0, 3, 0,
    1, 2, 2, 1, 3, 0, 2, 1,
    1,
};

f32 *D_006FC040[33] = {
    NULL, NULL, &D_006FBDE8[0].x, NULL,
    &D_006FBE00[0].x, &D_006FBE18[0].x, &D_006FBE28[0].x, &D_006FBE38[0].x,
    &D_006FBE48[0].x, &D_006FBE60[0].x, &D_006FBE88[0].x, &D_006FBEA0[0].x,
    &D_006FBEC0[0].x, NULL, &D_006FBEE0[0].x, NULL,
    &D_006FBEF8[0].x, NULL, NULL, NULL,
    NULL, NULL, &D_006FBF10[0].x, NULL,
    &D_006FBF38[0].x, &D_006FBF50[0].x, &D_006FBF70[0].x, &D_006FBF88[0].x,
    &D_006FBFA0[0].x, NULL, &D_006FBFD0[0].x, &D_006FBFE8[0].x,
    &D_006FBFF8[0].x,
};
