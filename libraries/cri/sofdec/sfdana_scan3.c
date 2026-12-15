// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdana_scan3.c */
/* CRI Sofdec stream analysis: the call for a caller's data.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdana.c. */
#include "cri/sfd_ob.h" /* Outbreak's layout */

extern char sfmpv_handler[];

void sfcre_AnalyCreInf(unsigned char *buf, int size, SfdAnaInf *inf);
void SFLIB_LockCs(int *cs);
void SFLIB_UnlockCs(int *cs);

/* Describes a stream from its start: what it holds and whether it can be played. A video of 1621 macroblocks or more
   counts as none, as it is too large for the decoder. */
// src: DW4 src/cri/sfdana.c SFD_AnalyCreInf
void SFD_AnalyCreInf(unsigned char *buf, int size, SfdAnaInf *inf) {
    int cs[4];

    SFLIB_LockCs(cs);
    sfcre_AnalyCreInf(buf, size, inf);
    if (inf->video != 0 || inf->audio != 0 || inf->packSize == -1) {
        inf->found = 1;
    }
    if (inf->video == sfmpv_handler && ((inf->width + 15) / 16) * ((inf->height + 15) / 16) >= 0x655) {
        inf->video = 0;
    }
    if (inf->video != 0 || inf->audio != 0) {
        inf->isAv = 1;
    }
    SFLIB_UnlockCs(cs);
}
