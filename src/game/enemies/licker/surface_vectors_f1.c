/* FILE 1 ONLY | game > enemies > licker > surface_vectors_f1.c */
/* The three targets of Licker_ReachForGoalStep correspond to pickup IDs 0x85 through 0x87. */
#include "enemy_ai.h"

Vec3 D_006DBCB0[3] = {
    { 10716.0f, 514.0f, 8501.0f },
    { 10634.0f, 514.0f, 9298.0f },
    { 9584.0f, 514.0f, 9298.0f },
};

Vec3 D_006DBCD8 __attribute__((aligned(8))) = { 0.0f, 0.0f, -38.0f };

/* Licker_ProbeSurfaces checks the X axis in both directions and then the Z axis. */
WallProbes D_006DBCF0 = { {
    { 1000.0f, 0.0f, 0.0f },
    { -1000.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 1000.0f },
    { 0.0f, 0.0f, -1000.0f },
} };

WallProbes D_006DBD20 = { {
    { -100.0f, 0.0f, 0.0f },
    { 100.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, -100.0f },
    { 0.0f, 0.0f, 100.0f },
} };

Vec3 D_006DBD50 = { 0.0f, 50.0f, 45.0f };
Vec3 D_006DBD80 = { 0.0f, 1.0f, 0.0f };
Vec3 D_006DBD90 = { 0.0f, -1.0f, 0.0f };
