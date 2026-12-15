// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdainf.c */
/* CRI Sofdec user output element: up to three outputs for a movie's user data.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdainf.c. */
/* likely: SFUO_Create (high; DW4's code) */
#define SFUO_Create Sofdec_bind_component_eight_child_workspace_and_three_descriptors_candidate
#include "cri/sfdply_ob.h" /* Outbreak's layout */

#define SFAINF_NOUT 3

void sfuo_SetUoch(SfainfOut *out, int kind, void *sj, void *buf, int size);
void sfuo_InitUoch(SfainfOut *out);

/* Whether the user output is prepared: always 1. */
// src: DW4 src/cri/sfdainf.c sfuo_IsPrepEnd
int sfuo_IsPrepEnd(SfdPly *hn) {
    return 1;
}

/* The user output's server step: nothing to do. */
// src: DW4 src/cri/sfdainf.c sfuo_OutputServer
int sfuo_OutputServer(SfdPly *hn) {
    return 0;
}

/* Clears the user outputs and connects them to the buffer they come from. */
// src: DW4 src/cri/sfdainf.c sfuo_InitInf
void sfuo_InitInf(SfdPly *hn, SfainfList *list, int from) {
    int i;

    list->nout = 0;
    for (i = 0; i < SFAINF_NOUT; i++) {
        sfuo_InitUoch(&list->out[i]);
        SFBUF_SetUoch(hn, from, i, &list->out[i]);
    }
}

/* Clears one user output. */
// src: DW4 src/cri/sfdainf.c sfuo_InitUoch
void sfuo_InitUoch(SfainfOut *out) {
    sfuo_SetUoch(out, 0, 0, 0, 0);
}

/* Sets one user output. The buffer reads the four words as SfdUoch: a stream joint, a function called with the handle
   after each put, and another with its own argument. */
// src: DW4 src/cri/sfdainf.c sfuo_SetUoch
void sfuo_SetUoch(SfainfOut *out, int kind, void *sj, void *buf, int size) {
    out->kind = kind;
    out->sj = sj;
    out->buf = buf;
    out->size = size;
}

/* User output element: nothing to free. */
// src: DW4 src/cri/sfdainf.c SFUO_Destroy
int SFUO_Destroy(void) {
    return 0;
}

/* User output element: nothing to do on standby. */
// src: DW4 src/cri/sfdainf.c SFUO_Standby
int SFUO_Standby(void) {
    return 0;
}

/* User output element: nothing to start. */
// src: DW4 src/cri/sfdainf.c SFUO_Start
int SFUO_Start(void) {
    return 0;
}

/* User output element: nothing to stop. */
// src: DW4 src/cri/sfdainf.c SFUO_Stop
int SFUO_Stop(void) {
    return 0;
}

/* User output element: sets up its three outputs. */
int SFUO_Create(SfdPly *hn) {
    SfdTrnSlot *trn = &hn->trn[8];

    trn->hn.uo = &hn->uo;
    sfuo_InitInf(hn, trn->hn.uo, trn->bufIn);
    return 0;
}
