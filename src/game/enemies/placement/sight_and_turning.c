/* BOTH GAMES | game > enemies > placement > sight_and_turning.c */
/* The enemy set chooses the angles, ranges and turn speeds to give the enemy when it appears. */
#include "common.h"

s32 gEnemySightAngles[7] = { 16380, 21840, 24570, 27300, 29120, 32768, 40950 };
s32 gEnemySecondaryAngles[7] = { 5460, 8190, 10920, 16380, 29120, 32768, 40950 };

f32 gEnemySightRanges[21] = {
    0.0f, 100.0f, 200.0f, 300.0f, 400.0f, 500.0f, 600.0f, 700.0f, 800.0f, 900.0f,
    1000.0f, 1100.0f, 1200.0f, 1300.0f, 1400.0f, 1500.0f, 1600.0f, 1700.0f, 1800.0f, 1900.0f,
    99999904.0f,
};

/* Each speed gets a separate random column. All eight choices on a row give the same speed. */
#define TURN_ROW(n) { n, n, n, n, n, n, n, n }

s16 gEnemyTurnSpeeds[8][8] = {
    TURN_ROW(728), TURN_ROW(637), TURN_ROW(546), TURN_ROW(455),
    TURN_ROW(364), TURN_ROW(273), TURN_ROW(182), TURN_ROW(91),
};

s16 gEnemyRouteTurnSpeeds[8][8] = {
    TURN_ROW(728), TURN_ROW(637), TURN_ROW(546), TURN_ROW(455),
    TURN_ROW(364), TURN_ROW(273), TURN_ROW(182), TURN_ROW(91),
};
