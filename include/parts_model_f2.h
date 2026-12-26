/* FILE 2 ONLY | include > parts_model_f2.h */
#ifndef PARTS_MODEL_F2_H
#define PARTS_MODEL_F2_H

#include "common.h"

/* A model, as far as the matrices of its parts, by number; each is followed by the part's own one. */
typedef struct {
    u8 unk0[0x820];
    Mat44 *part[64];    /* 0x820 */
} PartsModel;

#endif
