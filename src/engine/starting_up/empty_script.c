/* BOTH GAMES | engine > starting up > empty_script.c */
/* The empty room script used by Script_StartIdleThreads and by rooms
   without a script. Both commands occupy one word. Opcode 0x0A yields. */
#include "common.h"

u32 D_0023AD18[2] = { 1, 0x0A };
