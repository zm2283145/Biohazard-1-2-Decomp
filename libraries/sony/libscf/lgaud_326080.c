// cc: ee-gcc2.9-991111-01 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libscf > lgaud_326080.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/lgaud/lgaud_326080.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define D_004914A8 gRomName

int sceOpen(int *, int);

int sceClose(int);

int sceRead(int, signed char *, int);

extern signed char D_004914A8;

char D_002323A8[16] = "rom0:ROMVER";

unsigned int gConfig[8] = {
    0x0000021CU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

// src: SYPHON src/lib/lgaud/lgaud_326080.c GetRomName
signed char *GetRomName(void)  {
    int temp_v0;

    if (D_004914A8 == 0) {
        temp_v0 = sceOpen(((int*)D_002323A8 /* "rom0:ROMVER" */), 1);
        if (temp_v0 >= 0) {
            sceRead(temp_v0, &D_004914A8, 0xE);
            sceClose(temp_v0);
        }
    }
    return &D_004914A8;
}

#pragma mpwc_relax on
#if 0 /* merge_units */

int GetRomName();

#endif /* merge_units */
#define GetRomName() ((int)GetRomName()) /* merge_units */

int IsT10K(void);

#undef GetRomName /* merge_units */

extern void GetOsdConfigParam(void *);

extern int IsT10K(void);

extern unsigned char D_002176D4;

// src: SYPHON src/lib/lgaud/lgaud_326080.c sceScfGetLanguage
int sceScfGetLanguage(void)  {
    unsigned int c;
    int r;
    GetOsdConfigParam(&c);
    if (IsT10K()) {
        r = D_002176D4;
    } else {
        GetOsdConfigParam(&c);
        if (((c >> 13) & 7) == 0) r = (c >> 4) & 1;
        else r = (c >> 16) & 0x1F;
    }
    return r;
}
