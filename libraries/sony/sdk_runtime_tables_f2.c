// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > sony > sdk_runtime_tables_f2.c */
/* Sony PS2 SDK, newlib, and CRI ADX/Sofdec runtime globals and tables. */
// src: BEHAVIOUR Sony PS2 SDK, newlib, and CRI runtime globals

extern unsigned int D_001ED970[];

unsigned int D_001EDF60[8] = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U,
};

unsigned int D_001EF008[46] = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_001ED970[4] = {
    0xFFFFFFFFU, 0x00000001U, 0x00000000U, 0x00000000U,
};

/* The first variable of CRI's dtx.c. The file also holds the buffer for calls from the IOP (dtx_svrbuf), which needs
   16 bytes, so its data starts on 16. */
extern char f2_D_002251A0[];
unsigned int D_00202A10[1] __attribute__((aligned(16))) = {
    (unsigned int)f2_D_002251A0,
};

char D_00211F50[16] = "PsIIlibpad2 2800";
