/* BOTH GAMES | game > enemies > targeting > timer_choices.c */
/* Each row holds eight choices. Repeated values come up more often. */
#include "common.h"

/* The weapon that hit the enemy selects one percentage. Most leave the wait unchanged. */
#define NORMAL_EIGHT 100, 100, 100, 100, 100, 100, 100, 100
#define NORMAL_SIXTEEN NORMAL_EIGHT, NORMAL_EIGHT

u8 D_006F79E0[256] = {
    /* 0x00 */ 100, 110, 100, 100, 100, 100, 100, 100, NORMAL_EIGHT,
#ifdef VERSION_F2
    /* 0x10 */ NORMAL_EIGHT, 100, 100, 100, 100, 100, 100, 132, 100,
#else
    /* 0x10 */ NORMAL_SIXTEEN,
#endif
    /* 0x20 */ NORMAL_SIXTEEN,
#ifdef VERSION_F2
    /* 0x30 */ 100, 100, 244, 100, 100, 100, 100, 100, NORMAL_EIGHT,
#else
    /* 0x30 */ NORMAL_SIXTEEN,
#endif
    /* 0x40 */ NORMAL_SIXTEEN,
    /* 0x50 */ NORMAL_SIXTEEN,
    /* 0x60 */ NORMAL_SIXTEEN,
#ifdef VERSION_F2
    /* 0x70 */ 100, 100, 100, 100, 100, 132, 100, 100, NORMAL_EIGHT,
#else
    /* 0x70 */ 100, 100, 100, 100, 100, 44, 100, 100, NORMAL_EIGHT,
#endif
    /* 0x80 */ NORMAL_SIXTEEN,
    /* 0x90 */ NORMAL_SIXTEEN,
    /* 0xA0 */ NORMAL_SIXTEEN,
    /* 0xB0 */ NORMAL_SIXTEEN,
    /* 0xC0 */ NORMAL_SIXTEEN,
    /* 0xD0 */ NORMAL_SIXTEEN,
    /* 0xE0 */ NORMAL_SIXTEEN,
    /* 0xF0 */ NORMAL_SIXTEEN,
};
