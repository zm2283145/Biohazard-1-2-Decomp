// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 2 ONLY | libraries > cri > not identified > stubDecode_f2.c */
/* main: Sony and C runtime library code (medius). */
#define D_0048C49C D_001FED4C
#define D_0048C4A0 D_001FED50
#define NetISetBufferSize func_0012D730
#define stubDecode func_0012D728

int D_001FED4C = 0;

/* An empty function of the ADX library, beside its key functions: returns 0. */
// src: SYPHON src/lib/medius/medius_7.c stubDecode
int stubDecode(void) {
    return 0;
}

extern int D_0048C49C;
extern int D_0048C4A0;

/* Sets the function that func_0012D748 calls and the object it passes to it; of the ADX library's key code. */
// src: SYPHON src/lib/medius/medius_7.c NetISetBufferSize
int NetISetBufferSize(int a0, int a1) {
    D_0048C49C = a0;
    D_0048C4A0 = a1;
    return 0;
}

char f2_D_00223620[56] = "\nADXENC/PS2EE Ver.1.08 Build:Jul 28 2003 17:49:56\n";
