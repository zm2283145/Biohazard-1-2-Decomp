// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > sud.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sud.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#ifdef VERSION_F2   /* File 2's names for these */
#define D_002231B0 f2_D_00229DB0
#endif
#include "cri/stdio_2.h"
#include "cri/stdlib_2.h"
#include "cri/string_2.h"
#include "cri/uty.h"
#include "cri/sud.h"
#include "cri/cricfg.h"

typedef struct SudStats {
    long long sum;
    long long min;
    long long max;
    int count;
} SudStats;


extern long long utytmr_unit[];

extern char *volatile sud_version_ptr;

char *sud_GetVersionStr(void);

void utytmr_SetUnit(long long rate);

int sud_init_cnt __attribute__((aligned(8))) = 0;

#ifdef VERSION_F2
char f2_D_00229DB0[] = "D";
#else
char D_002231B0[] = "D";

unsigned int D_002231D8[2] = {
    0x00000050U, 0x00000000U,
};
#endif

char D_002231E0[] = "I";

#ifdef VERSION_F2
unsigned int D_002231D8[2] = {
    0x00000050U, 0x00000000U,
};
#endif

char D_002231F0[16] = {
    48, 48, 0, 0, 0, 0, 0, 0, 60, 0, 0, 0, 0, 0, 0, 0,
};

unsigned char D_002231A8[8] = {
    0x41, 0, 0, 0, 0, 0, 0, 0,
};

// src: DW4 src/cri/sud.c SUD_Init
void SUD_Init(void)  {
    if (sud_init_cnt <= 0) {
        sud_version_ptr = sud_GetVersionStr();
        sud_init_cnt++;
    }
}

extern char sud_ver_str[];

// src: DW4 src/cri/sud.c sud_GetVersionStr
char *sud_GetVersionStr(void)  {
    return sud_ver_str /* "\nCRI SUD/PS2EE Ver.0.05 Build:Oct  6 2004 11:36:33\n" */;
}

// src: DW4 src/cri/sud.c SUD_Finish
void SUD_Finish(void)  {
    if (sud_init_cnt > 0) {
        sud_init_cnt--;
    }
}

extern char D_002231B0[];

// src: DW4 src/cri/sud.c SUD_AnalyTypeDivField
int SUD_AnalyTypeDivField(char *header, int size)  {
    if (header == 0 || size < 0) {
        return 0;
    }
    return strncmp(header + 18, D_002231B0 /* "D" */, 1) == 0;
}

extern char D_002231C8[];

// src: DW4 src/cri/sud.c SUD_AnalyTypeCcs
int SUD_AnalyTypeCcs(char *header, int size)  {
    if (header == 0 || size < 0) {
        return 0;
    }
    return strncmp(header + 19, D_002231C8 /* "C" */, 1) == 0;
}

extern char D_002231E0[];
extern char D_002231F0[];

/* The two version bytes at offset 16 of a SUD header. */
typedef struct SudVersion {
    char c[2];
} SudVersion;

/* Whether the header's interlace tag (offset 20) reads as set. A header whose version bytes equal D_002231F0 has no
   tag, which gives 0. The version is copied as a pair, as the original does (a struct copy, not two byte moves). */
// src: DW4 src/cri/sud.c SUD_AnalyTypeInterlace
int SUD_AnalyTypeInterlace(char *header, int size) {
    SudVersion ver;

    if (header == 0 || size < 0) {
        return 0;
    }
    ver = *(SudVersion *)(header + 16);
    if (strncmp(ver.c, D_002231F0, 2) == 0) {
        return 0;
    }
    return strncmp(header + 20, D_002231E0, 1) == 0;
}

int sud_GetSudDatSize(char *header);

extern char D_00223180[];

extern char D_002231F8[];

// src: DW4 src/cri/sud.c SUD_SearchSudDat
void SUD_SearchSudDat(char *text, int length, char **found, int *value)  {
    int i;
    *value = 0;
    *found = 0;
    if (text == 0 || length <= 0) {
        return;
    }
    for (i = 0; i < length; i++, text++) {
        if (memcmp(text, D_002231F8 /* "<" */, 1) == 0 && memcmp(text, D_00223180 /* "<SUDPS_>" */, 8) == 0) {
            *found = text;
            *value = sud_GetSudDatSize(text);
        }
    }
}

int sud_GetSudDatSize(char *header);

// src: DW4 src/cri/sud.c UTY_GetTmrUnit
long long UTY_GetTmrUnit(void)  {
    return utytmr_unit[0];
}

// src: DW4 src/cri/sud.c utytmr_SetUnit
void utytmr_SetUnit(long long rate)  {
    utytmr_unit[0] = rate;
}

// src: DW4 src/cri/sud.c UTY_InitTsum
void UTY_InitTsum(SudStats *stats)  {
    stats->sum = 0;
    stats->min = 0x7FFFFFFFFFFFFFFFLL;
    stats->max = 0;
    stats->count = 0;
}

// src: DW4 src/cri/sud.c UTY_AddTsum
void UTY_AddTsum(SudStats *stats, long long value)  {
    stats->sum += value;
    stats->min = value < stats->min ? value : stats->min;
    stats->max = stats->max < value ? value : stats->max;
    stats->count++;
}

typedef struct SudFlagChars {
    char *s[2];
} SudFlagChars;

extern SudFlagChars D_002231B8;     /* {"A", "D"} */
extern SudFlagChars D_002231D0;     /* {"N", "C"} */
extern SudFlagChars D_002231E8;     /* {"P", "I"} */

// src: DW4 src/cri/sud.c SUD_SetFmtTypeToBuf
void SUD_SetFmtTypeToBuf(char *dst, int *flags) {
    SudFlagChars a = D_002231B8;
    SudFlagChars b = D_002231D0;
    SudFlagChars c = D_002231E8;

    strncpy(dst + 2, a.s[flags[0]], 1);
    strncpy(dst + 3, b.s[flags[1]], 1);
    strncpy(dst + 4, c.s[flags[2]], 1);
}

extern unsigned char D_002231A8[];
extern unsigned int D_002231D8[];

#ifdef VERSION_F2
SudFlagChars D_002231B8 = {
    { (char *)D_002231A8, f2_D_00229DB0 },
};
#else
SudFlagChars D_002231B8 = {
    { (char *)D_002231A8, D_002231B0 },
};
#endif

unsigned int D_002231C0[4] = {
    0x0000004EU, 0x00000000U, 0x00000043U, 0x00000000U,
};

SudFlagChars D_002231D0 = {
    { (char *)D_002231C0, D_002231C8 },
};

SudFlagChars D_002231E8 = {
    { (char *)D_002231D8, D_002231E0 },
};

long long utytmr_unit[4] = {
    0, 0, 0x7662696C49497350, 0x3030383220203075,
};
