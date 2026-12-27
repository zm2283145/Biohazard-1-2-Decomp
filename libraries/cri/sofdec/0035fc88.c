// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > 0035fc88.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/0035fc88.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_0045A050 D_002230B8
#define D_0045A058 D_002230C0

#include "cri/sfxlib.h"
typedef struct {
    char pad0[0x14];
    SjTagRec rec; /* 0x14 */
    char pad20[4];
    SfxZmvTagState *sfxz;       /* 0x24 */
} TagHn;
extern Sint8 D_0045A050[];
extern Sint8 D_0045A058[];

Sint8 D_002230B8[8] = {
    83, 70, 88, 90, 0, 0, 0, 0,
};

Sint8 D_002230C0[16] = {
    83, 70, 88, 73, 78, 70, 69, 0, 90, 77, 72, 68, 82, 0, 0, 0,
};

// src: GODHAND src/cod/0035fc88.c SFX_SetTagInf
void SFX_SetTagInf(TagHn *hn, Sint8 *data, Sint32 len) {
    SjTagRec *rec = &hn->rec;
    SjChunk ck;
    SjChunk tag;
    SfxZmvTagState *sfxz;

    rec->ck.data = data;
    rec->ck.len = len;
    sfxz = hn->sfxz;
    ck.data = data;
    ck.len = len;
    if (SJ_SearchTag(&ck, D_0045A050, D_0045A058, &tag) == 0)
        SFXZ_SetTagInf(sfxz, 0, 0);
    else
        SFXZ_SetTagInf(sfxz, tag.data, tag.len);
    rec->set = SJ_TAG_SET;
}
