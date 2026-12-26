#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > model_curve_key.h */
#ifndef MODEL_CURVE_KEY_H
#define MODEL_CURVE_KEY_H

#include "common.h"

/* A key: which value at which frame. */
typedef struct {
    f32 value;
    s32 frame;
} ModelCurveKey;

#endif
#endif
