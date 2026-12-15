// cc: ee-gcc2.96 -O2 -G0 -g3
/* FILE 2 ONLY | libraries > cri > sofdec > func_0015D4E0_f2.c */
/* CRI Sofdec player: its frame sync setting.
   From a matched decomp.me scratch (decomp.me/scratch/QxXsS). */
#define mwPlyGetFrmSync func_0015D4E0

typedef int Sint32;
typedef Sint32 Bool;
typedef struct MW_PLY_OBJ *MWPLY;

extern char f2_D_002274A0[];

Bool MWSFD_IsEnableHndl(MWPLY mwply);
void MWSFSVM_Error(const char *msg);
Sint32 MWSFD_GetFrmSync(MWPLY mwply);

/* The frame sync setting of a player. 0, after an error report, when the handle is not valid. */
// src: DECOMPME QxXsS.c mwPlyGetAdxtHn
Sint32 mwPlyGetFrmSync(MWPLY mwply) {
    if (!MWSFD_IsEnableHndl(mwply)) {
        MWSFSVM_Error(f2_D_002274A0 /* "E2010801: mwPlyGetFrmSync: handle is invalid." */);
        return 0;
    }

    return MWSFD_GetFrmSync(mwply);
}
