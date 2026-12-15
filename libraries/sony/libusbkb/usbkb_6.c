// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libusbkb > usbkb_6.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/usbkb/usbkb_6.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define D_004F5818 D_00322818
#define D_004F58C0 RDATA

typedef struct { int n; int b; unsigned char data[1]; } KB223478;

extern unsigned char D_004F58C0[];

extern KB223478* D_004F5818;

// src: SYPHON src/lib/usbkb/usbkb_6.c SetResult_GetInfo
int SetResult_GetInfo(void)  {
    int i;
    KB223478* p = D_004F5818;
    unsigned char* s = D_004F58C0;
    p->n = s[0];
    p->b = s[1];
    for (i = 0; i < p->n; i++) {
        p->data[i] = s[i + 2];
    }
    return 0;
}

extern int clear_repbuf(int i);

#if 0 /* merge_units */

extern unsigned char* D_004F5818;

#endif /* merge_units */
#define D_004F5818 (*(unsigned char **)&D_004F5818) /* merge_units */
#undef D_004F5818 /* merge_units */
#include "libgcc/types_7.h"

extern char D_00322881[];

extern char D_003228C1[];

// src: SYPHON src/lib/usbkb/usbkb_6.c SetResult_SetLEDStatus
int SetResult_SetLEDStatus(void)  {
    /* match: goto-shaped loop, kept as matched; no natural loop form has been shown to match. */
    int a0, v0, v1;

    v1 = *(unsigned char*)(char*)D_003228C1;
    a0 = *(unsigned char*)(char*)D_00322881;
    v0 = 0 + -1;
    v1 = v1 ^ a0;
    if (v1 == 0) v0 = 0;
    goto ret;
ret:
    return v0;
}

// src: SYPHON src/lib/usbkb/usbkb_6.c SetResult_SetLEDMode
int SetResult_SetLEDMode(void)  {
    /* match: goto-shaped loop, kept as matched; no natural loop form has been shown to match. */
    int a0, v0, v1;

    v1 = *(unsigned char*)(char*)D_003228C1;
    a0 = *(unsigned char*)(char*)D_00322881;
    v0 = 0 + -1;
    v1 = v1 ^ a0;
    if (v1 == 0) v0 = 0;
    goto ret;
ret:
    return v0;
}

#if 0 /* merge_units */
#endif /* merge_units */
#undef D_004F5780 /* merge_units */

typedef struct { int f0; int f4; char pad[0x14]; int f1c; int f20; int f24; } Q223B60;

typedef struct { char pad[0x10]; Q223B60 q; } E223B60;

extern E223B60* D_00322784;

// src: SYPHON src/lib/usbkb/usbkb_6.c clear_repbuf
int clear_repbuf(int i)  {
    Q223B60* q = &D_00322784[i].q;
    q->f24 = 0;
    q->f1c = 0;
    q->f20 = 0;
    q->f4 = 0;
    return 0;
}
