/* FILE 1 ONLY | game > enemies > common > draw_values_f1.c */
/* Each enemy type selects its drawing values here. The fallback list
   in MAIN points at D_006F4C70. */
#include "enemy_draw_values.h"

extern Vec4f D_006DE970;

Vec4f D_006F4C70 = { { 0.0f, 0.0f, 0.0f, 30.0f } };

u32 D_006DE9A4 = (u32)&D_006DE970;
