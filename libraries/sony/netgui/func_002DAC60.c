// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > netgui > func_002DAC60.c */
/* The netcnfif library's settings record at its defaults: field offsets and names from the library's own debug print
   (PES6's func_002DACD8, same library). Everything unset is zero, the "not given" values are -1 and 0xFF. */
#include "http/types_5.h"

/* Old-style, returning int: the original's code treats bzero's result as an int (as an implicit declaration would),
   though bzero itself returns nothing. Declared void, -1 and 0xFF swap registers (16 words differ). */
int bzero();

void sceNetcnfifDataInit(s8 *o) {
    bzero(o, 0x1340);
    *(s32 *)(o + 0x1300) = -1;
    *(s32 *)(o + 0x1304) = -1;
    *(s32 *)(o + 0x1308) = -1;
    *(s32 *)(o + 0x130C) = -1;
    *(s32 *)(o + 0x1310) = -1;
    *(s32 *)(o + 0x1314) = -1;
    *(s32 *)(o + 0x1318) = -1;
    *(u8 *)(o + 0x1320) = 0xFF;
    *(u8 *)(o + 0x1321) = 0xFF;
    *(u8 *)(o + 0x1322) = 0xFF;
    *(u8 *)(o + 0x1323) = 0;
    *(u8 *)(o + 0x1324) = 4;
    *(u8 *)(o + 0x1325) = 0xFF;
    *(u8 *)(o + 0x1326) = 0xFF;
    *(u8 *)(o + 0x1327) = 0xFF;
    *(u8 *)(o + 0x1328) = 0xFF;
}
