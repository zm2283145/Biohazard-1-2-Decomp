// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdbuf_scan2.c */
/* CRI Sofdec buffers (SFBUF): frame buffers, and the prepared and ended marks.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdbuf.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sfbuf_InitBufData(SfdBufEnt *ent, int state, int flag);

/* Clears a frame buffer and the table of 16 frames. */
// src: DW4 src/cri/sfdbuf.c sfbuf_InitVfrmBuf
void sfbuf_InitVfrmBuf(SfdPly *h, SfdBufEnt *ents, char **areas, int *sizes, int index) {
    char **area = &areas[index];
    int *size = &sizes[index];
    SfdBufInf *inf = &ents[index].u.vfrm;
    int i;
    sfbuf_InitBufData(&ents[index], 1, *size != 0);
    inf->data = *area;
    inf->sj = (SfdSj *)*size;
    inf->buf = 0;
    inf->size = 0;
    inf->xsize = (int)h->vfrm;
    for (i = 15; i >= 0; i--) {
        h->vfrm[i].used = 0;
    }
}

/* The size of a ring buffer. */
// src: DW4 src/cri/sfdbuf.c SFBUF_GetRingBufSiz
int SFBUF_GetRingBufSiz(void *sfd, int index) {
    SfdPly *h = sfd;
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    return ent->u.ring.sup.size;
}

/* How many bytes were read from a ring buffer in all. */
// src: DW4 src/cri/sfdbuf.c SFBUF_GetRTot
int SFBUF_GetRTot(void *sfd, int index) {
    SfdPly *h = sfd;
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    return ent->u.ring.rtot;
}

/* Marks whether a buffer is prepared. */
/* Returns nothing, although the header says int. */
// src: DW4 src/cri/sfdbuf.c SFBUF_SetPrepFlg
int SFBUF_SetPrepFlg(void *sfd, int index, int value) {
    SfdPly *h = sfd;
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    ent->prepFlg = value;
}

/* Marks whether a buffer has ended. */
// src: DW4 src/cri/sfdbuf.c SFBUF_SetTermFlg
void SFBUF_SetTermFlg(void *sfd, int index, int value) {
    SfdPly *h = sfd;
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    ent->termFlg = value;
}

/* Whether a buffer is marked as ended. */
// src: DW4 src/cri/sfdbuf.c SFBUF_GetTermFlg
int SFBUF_GetTermFlg(void *sfd, int index) {
    SfdPly *h = sfd;
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    return ent->termFlg;
}
