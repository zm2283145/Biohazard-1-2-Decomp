/* FILE 2 ONLY | game > enemies > licker > surface_vectors_f2.c */
/* The hold offset, surface probes and directions used to get the Licker's heading. */
#include "common.h"

Vec3 D_0071D948 __attribute__((aligned(8))) = { 0.0f, 0.0f, -38.0f };

/* Licker_ProbeSurfaces copies the four starts and ends one float at a time. */
f32 D_0071D960[12] = {
    1000.0f, 0.0f, 0.0f,
    -1000.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 1000.0f,
    0.0f, 0.0f, -1000.0f,
};

f32 D_0071D990[12] = {
    -100.0f, 0.0f, 0.0f,
    100.0f, 0.0f, 0.0f,
    0.0f, 0.0f, -100.0f,
    0.0f, 0.0f, 100.0f,
};

Vec3 D_0071D9C0 = { 0.0f, 50.0f, 45.0f };
Vec3 D_0071D9F0 = { 0.0f, 1.0f, 0.0f };
Vec3 D_0071DA00 = { 0.0f, -1.0f, 0.0f };
