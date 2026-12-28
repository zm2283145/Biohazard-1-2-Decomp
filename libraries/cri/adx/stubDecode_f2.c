// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 2 ONLY | libraries > cri > adx > stubDecode_f2.c */
/* main: Sony and C runtime library code (medius). */
#define D_0048C49C D_001F1F40
#define D_0048C4A0 D_001F1F44
#define NetISetBufferSize func_00124188
#define stubDecode func_00124180

/* ADXKEY_NopFunc in Outbreak, of the ADX library: does nothing and returns 0. */
// src: SYPHON src/lib/medius/medius_7.c stubDecode
int stubDecode(void) {
    return 0;
}

extern int D_0048C49C;
extern int D_0048C4A0;

/* Sets the function that func_001241A0 calls and the object it passes to it; of the ADX library's key code. */
// src: SYPHON src/lib/medius/medius_7.c NetISetBufferSize
int NetISetBufferSize(int a0, int a1) {
    D_0048C49C = a0;
    D_0048C4A0 = a1;
    return 0;
}

unsigned int __tbl_D_001F1F40_f2_0[2] __asm__("D_001F1F40") __attribute__((section(".data.D_001F1F40"))) = {
    0x00000000U, 0x00000000U,
};
