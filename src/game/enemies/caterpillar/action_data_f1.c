/* FILE 1 ONLY | game > enemies > caterpillar > action_data_f1.c */
/* Caterpillar_PlayMotionChain advances through one row until it sees 0xFF. */
#include "caterpillar.h"

u8 D_006D74A0[3][4] = {
    { 3, 2, 0xFF, 0xFF },
    { 1, 2, 0xFF, 0xFF },
    { 1, 3, 2, 0xFF },
};

/* The low four bits of a random number select a movement step or an action. */
u8 D_006D74B0[16] = { 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3 };

typedef struct {
    u8 action;
    u8 step;
    u8 unk2;
    u8 unkCE6;  /* copied to CatView.unkCE6 */
} CatActionChoice;

/* The regular choice starts action 5 half the time. */
CatActionChoice D_006D74C0[16] = {
    { 5, 0, 0, 0 }, { 5, 0, 0, 0 }, { 5, 0, 0, 0 }, { 5, 0, 0, 0 },
    { 5, 0, 0, 0 }, { 5, 0, 0, 0 }, { 5, 0, 0, 0 }, { 5, 0, 0, 0 },
    { 1, 1, 0, 1 }, { 1, 1, 0, 1 }, { 1, 1, 0, 1 }, { 1, 1, 0, 1 },
    { 1, 1, 0, 1 }, { 1, 0, 0, 1 }, { 1, 0, 0, 1 }, { 1, 0, 0, 1 },
};

/* When the target is near, ten choices start action 2. */
CatActionChoice D_006D7500[16] = {
    { 2, 0, 0, 0 }, { 2, 0, 0, 0 }, { 2, 0, 0, 0 }, { 2, 0, 0, 0 },
    { 2, 0, 0, 0 }, { 2, 0, 0, 0 }, { 2, 0, 0, 0 }, { 2, 0, 0, 0 },
    { 2, 0, 0, 0 }, { 2, 0, 0, 0 }, { 1, 1, 0, 1 }, { 1, 1, 0, 1 },
    { 1, 1, 0, 1 }, { 1, 1, 0, 1 }, { 1, 0, 0, 1 }, { 1, 0, 0, 1 },
};

/* The two death motions and the hit side for each row. */
CatDeathRow D_006D7540[5] = {
    { 12, 13, 0 },
    { 10, 11, 1 },
    { 6, 7, 2 },
    { 8, 9, 3 },
    { 12, 13, 4 },
};
