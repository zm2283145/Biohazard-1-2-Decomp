/* BOTH GAMES | game > enemies > placement > sight_and_turning.c */
/* The enemy set chooses the angles, ranges and turn speeds to give the enemy when it appears. */
#include "common.h"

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
