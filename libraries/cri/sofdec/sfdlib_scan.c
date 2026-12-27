// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > sfdlib_scan.c */
/* CRI Sofdec library: starting it.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdlib.c. */
#define sfd_InitModules sflib_InitSub
#define sfd_InitOther sflib_InitCs
#define sfd_hn_size sflib_sizeof_sfdhn
#include "cri/sfd_ob.h" /* Outbreak's layout */

#define SFD_HN_SIZE 11136 /* sizeof(SfdPly) in Outbreak */

extern char cri_sfd_version[];
extern char *volatile sfd_build_str;
extern int sfd_hn_size;

long sfd_InitLib(SfdInitPrm *prm);
void sfd_InitSj(int size);
void sfd_InitModules(void);
void sfd_InitOther(void);

int sflib_sizeof_sfdhn = 0;

/* Starts the library. */
/* match: the do while (0) keeps the size in the register the next call takes it in; without it there is one instruction
   more. */
// src: DW4 src/cri/sfdlib.c SFD_Init
long SFD_Init(SfdInitPrm *prm) {
    long ret;

    sfd_build_str = cri_sfd_version;
    sfd_hn_size = SFD_HN_SIZE;
    do {
    } while (0);
    sfd_InitSj(sfd_hn_size);
    ret = sfd_InitLib(prm);
    if (ret != 0) {
        return ret;
    }
    sfd_InitModules();
    sfd_InitOther();
    return 0;
}
