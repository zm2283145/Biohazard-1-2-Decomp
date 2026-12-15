// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdtrn_scan2.c */
/* CRI Sofdec elements (SFTRN): their places in a handle, and the prepared and ended marks.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdtrn.c. */
/* likely: SFTRN_SetTermFlg (high; DW4's code) */
#define SFTRN_SetTermFlg Sofdec_set_component_cached_status_word_four_candidate
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Connects one output of an element to a buffer. */
// src: DW4 src/cri/sfdtrn.c sftrn_ConnTrnBuf
void sftrn_ConnTrnBuf(SfdPly *hn, int from, int slot, int to) {
    SfdTrnSlot *trn = hn->trn;
    SfdBufEnt *buf = hn->buf;

    trn[from].bufOut[slot] = to;
    buf[to].inTr = from;
}

/* Connects a buffer to the input of an element. */
// src: DW4 src/cri/sfdtrn.c sftrn_ConnBufTrn
void sftrn_ConnBufTrn(SfdPly *hn, int from, int to) {
    SfdTrnSlot *trn = hn->trn;
    SfdBufEnt *buf = hn->buf;

    trn[to].bufIn = from;
    buf[from].outTr = to;
}

/* Marks whether an element is prepared. */
// src: DW4 src/cri/sfdtrn.c SFTRN_SetPrepFlg
void SFTRN_SetPrepFlg(void *sfd, int index, int value) {
    SfdPly *hn = sfd;
    SfdTrnSlot *slot = &hn->trn[index];

    slot->prepFlg = value;
}

/* Whether an element is marked as prepared. */
// src: DW4 src/cri/sfdtrn.c SFTRN_GetPrepFlg
int SFTRN_GetPrepFlg(void *sfd, int index) {
    SfdPly *hn = sfd;
    SfdTrnSlot *slot = &hn->trn[index];

    return slot->prepFlg;
}

/* Whether an element is marked as ended. */
// src: DW4 src/cri/sfdtrn.c SFTRN_GetTermFlg
int SFTRN_GetTermFlg(void *sfd, int index) {
    SfdPly *hn = sfd;
    SfdTrnSlot *slot = &hn->trn[index];

    return slot->termFlg;
}

/* Whether the handle has an element. */
// src: DW4 src/cri/sfdtrn.c SFTRN_IsSetup
int SFTRN_IsSetup(void *sfd, int index) {
    SfdPly *hn = sfd;
    SfdTrnSlot *slot = &hn->trn[index];

    return slot->fns != 0;
}

/* Marks whether an element has ended. */
void SFTRN_SetTermFlg(void *sfd, int index, int value) {
    SfdPly *hn = sfd;
    SfdTrnSlot *slot = &hn->trn[index];

    slot->termFlg = value;
}
