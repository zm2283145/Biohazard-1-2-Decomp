/* BOTH GAMES | include > curve_matrix.h */
#ifndef CURVE_MATRIX_H
#define CURVE_MATRIX_H

/* A matrix made from curves of keys: how an item moves in the hand. */

#include "common.h"
#include "game_player_types.h"

u8 evaluate_curve_matrix(CurveMatrixOwner *owner, CurveRef *curves, f32 time);

#endif
