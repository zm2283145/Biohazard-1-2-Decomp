// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > obj_0017D290.gcc.c */
/* CRI Sofdec buffers (SFBUF): the data that can be read from a ring.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_0017D290.gcc.c. */
#define SFX_GetMaxAlpha SFBUF_RingGetRead
#define SFXSUD_Init sfbuf_RingGetSub

struct SfdBufStat;

int SFXSUD_Init(void *sfd, int index, struct SfdBufStat *stat, int line);

/* Where the data waiting in ring buffer index stands, as up to two pieces. */
// src: DMC3 src/lib/cri/misc/obj_0017D290.gcc.c SFX_GetMaxAlpha
int SFX_GetMaxAlpha(void *sfd, int index, struct SfdBufStat *stat) {
    return SFXSUD_Init(sfd, index, stat, 1);
}
