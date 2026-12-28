/* BOTH GAMES | game > enemies > thanatos > action_data.c */
/* The two motion lists select entries from different banks. The first
   indexes D_00707E90, the second the six-byte motions below. */
#include "enemy_motion.h"

/* Headings for navigation nodes 18 through 25. The lookup starts 18
   shorts before this array and uses the node number as the index. */
s16 D_00707C60[] = {
    0, 0, -0x8000, 0, -0x8000, -0x4000, 0, 0x4000,
};

/* The motion ID is the final short. D_00709540, D_0070956A and
   D_0070958E name that field in rows 10, 17 and 23. */
