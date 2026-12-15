// cc: ee-gcc2.96 -O2 -G0 -g3
/* FILE 2 ONLY | libraries > cri > sofdec > func_0015F820_f2.c */
/* CRI Sofdec player: its ADXT sound handle.
   From a matched decomp.me scratch (decomp.me/scratch/QxXsS). */
#define MWSFD_GetAdxtHn func_0015FCA0
#define mwPlyGetAdxtHn func_0015F820
#define NULL ((void *)0)

typedef int Sint32;
typedef Sint32 Bool;
typedef void* ADXT;
typedef struct MW_PLY_OBJ *MWPLY;

extern char D_00227B88[];

Bool MWSFD_IsEnableHndl(MWPLY mwply);
void MWSFSVM_Error(const char *msg);
ADXT MWSFD_GetAdxtHn(MWPLY mwply);

/* The ADXT handle that plays the movie's sound. NULL, after an error report, when the player handle is not valid. */
// src: DECOMPME QxXsS.c mwPlyGetAdxtHn
ADXT mwPlyGetAdxtHn(MWPLY mwply) {
    if (!MWSFD_IsEnableHndl(mwply)) {
        MWSFSVM_Error(D_00227B88 /* "E1122639: mwPlyGetAdxtHn: handle is invalid." */);
        return NULL;
    }

    return MWSFD_GetAdxtHn(mwply);
}
