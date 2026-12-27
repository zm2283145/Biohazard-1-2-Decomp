// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwsflsc_0_mwPlyGetSlFname.c */
/* CRI Sofdec player: a file name by its place in the list.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c. */
#include "cri/cri_mwsfd.h"

int mwPlyGetNumSlFiles(MwsfdPly *ply);
int MWSFLSC_GetStmId(MwsfdPly *ply, int no);
char *MWSFLSC_GetStmFname(MwsfdPly *ply, int id);

char D_00221FE0[48] = "E1122637: mwPlyGetSlFname: handle is invalid.";

char D_00222010[40] = "E10821B : Invalid value of stm_no : %d";

/* The name of the file at place no of the player's list; 0 when there is none. */
// src: DW4 src/cri/mwsflsc.c mwPlyGetSlFname
char *mwPlyGetSlFname(MwsfdPly *ply, int no) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221FE0 /* "E1122637: mwPlyGetSlFname: handle is invalid." */);
        return 0;
    }
    if (no < mwPlyGetNumSlFiles(ply)) {
        if (no < 0) {
            MWSFSVM_Error(D_00222010 /* "E10821B : Invalid value of stm_no : %d" */, no);
            return 0;
        }
        return MWSFLSC_GetStmFname(ply, MWSFLSC_GetStmId(ply, no));
    }
    return 0;
}
