/* BOTH GAMES | game > enemies > common update > paired_offsets.c */
/* Local offsets used to position a pair of actors during an action. */
#include "common.h"

/* The two branches each rotate their own forward offset about Y. */
Vec3 D_006DD8A8 = { 0.0f, 0.0f, 35.0f };
Vec3 D_006DD8B8 = { 0.0f, 0.0f, 35.0f };

/* Each step transforms one of two joint offsets into world space. */
Vec3 D_006DD8C8 = { -1.7f, 13.0f, 1.5f };
Vec3 D_006DD8D8 = { -1.7f, 13.0f, 1.5f };
Vec3 D_006DD8E8 = { -1.7f, 13.0f, 1.5f };
Vec3 D_006DD8F8 = { -1.7f, 13.0f, 1.5f };

Vec3 D_006DD910[2] = {
    { 20.0f, 0.0f, 75.0f },
    { 50.0f, 0.0f, 70.0f },
};
