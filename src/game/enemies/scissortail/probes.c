/* BOTH GAMES | game > enemies > scissortail > probes.c */
/* Each of the four wall checks runs from the near point to the far point on the same axis. */
#include "scissortail.h"

/* Local offsets for the movement and knockback steps. */
Vec3 D_006DE6F0 __attribute__((aligned(8))) = { 0.0f, -100.0f, 0.0f };
Vec3 D_006DE700 __attribute__((aligned(8))) = { 0.0f, 86.5f, -7.3f };
Vec3 D_006DE710 __attribute__((aligned(8))) = { 0.0f, 60.0f, -12.0f };
Vec3 D_006DE720 __attribute__((aligned(8))) = { 0.0f, -100.0f, 0.0f };
