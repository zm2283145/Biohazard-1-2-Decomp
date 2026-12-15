// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdusr.c */
/* CRI Sofdec audio output (SFAOAP): the entries of its module table.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdusr.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfaoap_OutputServer(SfdPly *h);
void sfaoap_ChkPrepFlg(SfdPly *h);
void sfaoap_ChkTermFlg(SfdPly *h);

/* Sets up the audio output module: nothing to do. */
// src: DW4 src/cri/sfdusr.c SFAOAP_Init
int SFAOAP_Init(void) {
    return 0;
}

/* Closes the audio output module: nothing to do. */
// src: DW4 src/cri/sfdusr.c SFAOAP_Finish
int SFAOAP_Finish(void) {
    return 0;
}

/* The audio output's share of one server call, when the movie has audio to play. */
// src: DW4 src/cri/sfdusr.c SFAOAP_ExecServer
void SFAOAP_ExecServer(SfdPly *h) {
    if (SFSET_GetCond(h, 6) != 0) {
        sfaoap_OutputServer(h);
    }
}

/* Brings the audio output's ready and ended flags up to date. */
// src: DW4 src/cri/sfdusr.c sfaoap_OutputServer
int sfaoap_OutputServer(SfdPly *h) {
    sfaoap_ChkPrepFlg(h);
    sfaoap_ChkTermFlg(h);
    return 0;
}

/* Clears the audio output's work: empty in this version. */
// src: DW4 src/cri/sfdusr.c sfaoap_InitInf
void sfaoap_InitInf(SfdAoap *iface) {
}

/* Passes the standby request on to the audio decoder (module 3), when the movie has audio to play. */
// src: DW4 src/cri/sfdusr.c SFAOAP_Standby
int SFAOAP_Standby(SfdPly *h) {
    int ret = SFSET_GetCond(h, 6);

    if (ret != 0) {
        ret = SFTRN_CallTrtTrif(h, 3, 5, 0, 0);
    }
    return ret;
}

/* Passes the start request on to the audio decoder. */
// src: DW4 src/cri/sfdusr.c SFAOAP_Start
int SFAOAP_Start(SfdPly *h) {
    int ret = SFSET_GetCond(h, 6);

    if (ret != 0) {
        ret = SFTRN_CallTrtTrif(h, 3, 6, 0, 0);
    }
    return ret;
}

/* Passes the stop request on to the audio decoder. */
// src: DW4 src/cri/sfdusr.c SFAOAP_Stop
int SFAOAP_Stop(SfdPly *h) {
    int ret = SFSET_GetCond(h, 6);

    if (ret != 0) {
        ret = SFTRN_CallTrtTrif(h, 3, 7, 0, 0);
    }
    return ret;
}

/* Passes the pause request on to the audio decoder: value is 1 to pause and 0 to go on. */
// src: DW4 src/cri/sfdusr.c SFAOAP_Pause
int SFAOAP_Pause(SfdPly *h, int value) {
    int ret = SFSET_GetCond(h, 6);

    if (ret != 0) {
        ret = SFTRN_CallTrtTrif(h, 3, 8, value, 0);
    }
    return ret;
}

/* Reports an error: nothing writes to the audio output through the module table. */
// src: DW4 src/cri/sfdusr.c SFAOAP_GetWrite
void SFAOAP_GetWrite(SfdPly *h) {
    sfd_ReportError(h, 0xFF000A01);
}

/* Reports the same error. */
// src: DW4 src/cri/sfdusr.c SFAOAP_AddWrite
void SFAOAP_AddWrite(SfdPly *h) {
    sfd_ReportError(h, 0xFF000A01);
}

/* Reports an error: nothing reads from the audio output. */
// src: DW4 src/cri/sfdusr.c SFAOAP_GetRead
void SFAOAP_GetRead(SfdPly *h) {
    sfd_ReportError(h, 0xFF000A01);
}

/* Reports the same error. */
// src: DW4 src/cri/sfdusr.c SFAOAP_AddRead
void SFAOAP_AddRead(SfdPly *h) {
    sfd_ReportError(h, 0xFF000A01);
}

/* Seeking needs nothing of the audio output. */
// src: DW4 src/cri/sfdusr.c SFAOAP_Seek
int SFAOAP_Seek(void) {
    return 0;
}
