/* BOTH GAMES | game > enemies > giant bee > surface_vectors.c */
/* Steering rotates the forward offset by the bee's yaw. The separate label
   D_006FC200 used by the glide and sting steps names the z component. */
#include "enemy_ai.h"

#ifndef VERSION_F2
extern Vec3 D_006FC1F8;
#endif

#ifdef VERSION_F2
Vec3 D_006FC1F8 __attribute__((aligned(8))) = { 0.0f, 0.0f, 20.0f };
#endif
