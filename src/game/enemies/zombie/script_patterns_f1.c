/* FILE 1 ONLY | game > enemies > zombie > script_patterns_f1.c */
/* File 1 scripted zombies choose a command stream by scenario and session mode. */
#include "zombie_script_f1.h"

/* Each line is one command, including its arguments. The wait command
   takes a countdown, sub-action, event flag and delay after the flag. */
enum {
    ZOMBIE_WAIT = 1,
    ZOMBIE_GOAL = 2,
    ZOMBIE_SPOT = 3,
    ZOMBIE_SPOT_BANK2 = 4,
    ZOMBIE_FIXED_GOAL = 6,
    ZOMBIE_SET_STATE = 7,
    ZOMBIE_END = 8
};

s16 D_006E5070[] = {
    ZOMBIE_WAIT, 600, 0, 46, 30,
    ZOMBIE_GOAL, 0,
    ZOMBIE_WAIT, -1, 8, 46, 30,
    ZOMBIE_SPOT, 0,
    ZOMBIE_END,
};

/* Pattern 2 waits 900 ticks online and 600 offline. */
s16 D_006E5090[] = {
    ZOMBIE_GOAL, 2,
    ZOMBIE_WAIT, 900, 1, 47, 30,
    ZOMBIE_FIXED_GOAL, 0, 4,
    ZOMBIE_GOAL, 3,
    ZOMBIE_WAIT, -1, 2, 47, 30,
    ZOMBIE_SPOT, 3,
    ZOMBIE_SPOT, 5,
    ZOMBIE_END,
};

s16 D_006E50C0[] = {
    ZOMBIE_GOAL, 2,
    ZOMBIE_WAIT, 600, 1, 47, 30,
    ZOMBIE_FIXED_GOAL, 0, 4,
    ZOMBIE_GOAL, 3,
    ZOMBIE_WAIT, -1, 2, 47, 30,
    ZOMBIE_SPOT, 3,
    ZOMBIE_SPOT, 5,
    ZOMBIE_END,
};

s16 D_006E50F0[] = {
    ZOMBIE_GOAL, 5,
    ZOMBIE_WAIT, 300, 3, -1, 0,
    ZOMBIE_GOAL, 6,
    ZOMBIE_WAIT, -1, 4, 48, 30,
    ZOMBIE_FIXED_GOAL, 1, 13,
    ZOMBIE_SPOT_BANK2, 0,
    ZOMBIE_END,
};

s16 D_006E5120[] = {
    ZOMBIE_GOAL, 7,
    ZOMBIE_WAIT, -1, 5, 54, 30,
    ZOMBIE_SPOT, 0,
    ZOMBIE_END,
};

s16 D_006E5140[] = {
    ZOMBIE_GOAL, 8,
    ZOMBIE_WAIT, 600, 6, -1, 0,
    ZOMBIE_SET_STATE, 0,
    ZOMBIE_END,
};

/* Pattern 1 lives in MAIN along with the scenario and mark pointers. */
s16 *D_006E5160[6] = {
    D_006E5070, D_0023AD50, D_006E5090, D_006E50F0, D_006E5120, D_006E5140,
};

s16 *D_006E5180[6] = {
    D_006E5070, D_0023AD50, D_006E50C0, D_006E50F0, D_006E5120, D_006E5140,
};

u8 D_006E51A0[] = { 0, 0, 1, 0, 0, 2, 0, 0, 0, 0, 0, 3, 0, 4, 5 };

ZombieMark D_006E51B0[2] = {
    { 7607, 0, 13918, 0x3600, 6 },
    { 7548, 0, 14029, 0x3700, 6 },
};

ZombieMark D_006E51D0[2] = {
    { 9745, 0, 13997, 0x4000, 7 },
    { 9705, 0, 14087, 0x4000, 7 },
};
