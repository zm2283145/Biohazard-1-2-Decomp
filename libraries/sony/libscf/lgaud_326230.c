// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libscf > lgaud_326230.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/lgaud/lgaud_326230.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_004914A0 gConfig

extern void GetOsdConfigParam(void *);
extern int IsT10K(void);
extern short D_004914A0;

// src: SYPHON src/lib/lgaud/lgaud_326230.c sceScfGetTimeZone
int sceScfGetTimeZone(void) {
    int c;
    int r;
    if (IsT10K()) {
        r = D_004914A0;
    } else {
        GetOsdConfigParam(&c);
        r = c >> 21; if (!(((unsigned int)c >> 13) & 7)) r = 0x21C;
    }
    return r;
}

extern int GetOsdConfigParam2(void *, int, int);
typedef struct { unsigned char lo:4; unsigned char b4:1; unsigned char b5:1; unsigned char top:2; } Cfg6280;
extern unsigned char D_002176D3;

// src: SYPHON src/lib/lgaud/lgaud_326230.c sceScfGetDateNotation
int sceScfGetDateNotation(void) {
    struct { unsigned int c; unsigned char b[4]; } s;
    int r;
    if (IsT10K()) {
        r = D_002176D3;
    } else {
        GetOsdConfigParam(&s.c);
        if (((s.c >> 13) & 7) == 0) r = 0;
        else {
            GetOsdConfigParam2(s.b, 1, 1);
            r = ((Cfg6280 *)s.b)->top;
        }
    }
    return r;
}

extern unsigned char D_002176D6;

// src: SYPHON src/lib/lgaud/lgaud_326230.c sceScfGetSummerTime
int sceScfGetSummerTime(void) {
    struct { unsigned int c; unsigned char b[4]; } s;
    int r;
    if (IsT10K()) {
        r = D_002176D6;
    } else {
        GetOsdConfigParam(&s.c);
        if (((s.c >> 13) & 7) == 0) r = 0;
        else {
            GetOsdConfigParam2(s.b, 1, 1);
            r = ((Cfg6280 *)s.b)->b4;
        }
    }
    return r;
}

extern unsigned char D_002176D7;

// src: SYPHON src/lib/lgaud/lgaud_326230.c sceScfGetTimeNotation
int sceScfGetTimeNotation(void) {
    struct { unsigned int c; unsigned char b[4]; } s;
    int r;
    if (IsT10K()) {
        r = D_002176D7;
    } else {
        GetOsdConfigParam(&s.c);
        if (((s.c >> 13) & 7) == 0) r = 0;
        else {
            GetOsdConfigParam2(s.b, 1, 1);
            r = ((Cfg6280 *)s.b)->b5;
        }
    }
    return r;
}

