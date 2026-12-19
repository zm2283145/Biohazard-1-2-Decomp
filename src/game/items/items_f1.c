/* FILE 1 ONLY | game > items > items_f1.c */
/* GAME.BIN (File 1 only): actor motion ticks that walk toward a stored destination, and a float key table evaluator (run 11) */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    f32 v;
    s32 t;
} KeyPair;

/* Linear interpolation over n (value, time) pairs at time t; past the last pair it returns the last value and sets *end.
   File 1 only. */
f32 evaluate_float_time_pairs_linear_and_mark_end_candidate(KeyPair *k, s32 t, s32 n, s32 *end) {
    s32 i;
    s32 j;
    KeyPair *p;
    KeyPair *q;
    f32 r;

    for (i = 0; i < n; i++) {
        if (k[i].t > t) {
            break;
        }
    }
    if (i == n) {
        *end = 1;
        return k[i - 1].v;
    }
    if (i == 0) {
        return k[0].v;
    }
    j = i - 1;
    q = &k[j];
    p = &k[i];
    r = (f32)(t - q->t) / (f32)(p->t - q->t);
    return q->v + r * (p->v - q->v);
}
