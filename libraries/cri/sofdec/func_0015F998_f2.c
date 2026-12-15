// cc: ee-gcc2.96 -O2
/* FILE 2 ONLY | libraries > cri > sofdec > func_0015F998_f2.c */
/* CRI Sofdec player: the sound channel.
   From a matched decomp.me scratch (decomp.me/scratch/84ZQM). */
#define mwPlySetAudioCh func_0015F998
#define OK		(0)

typedef int Sint32;
typedef Sint32 Bool;

typedef struct {
    /* 0x00 */ struct MwsfdIf *vtbl;
    /* 0x04 */ char _pad[0x3C];
    /* 0x40 */ void* sfply;
} MW_PLY_OBJ;

typedef MW_PLY_OBJ *MWPLY;

extern char D_00227C50[];
extern char f2_D_00227C80[];

Bool MWSFD_IsEnableHndl(MWPLY mwply);
void MWSFSVM_Error(const char *msg);
Sint32 SFD_SetAudioCh(void* sfply, Sint32 channel);

/* Picks which sound channel of the movie plays. Reports an error when the player handle or the channel is not valid. */
// src: DECOMPME 84ZQM.c mwPlySetVideoCh
void mwPlySetAudioCh(MWPLY mwply, Sint32 channel) {
    if (!MWSFD_IsEnableHndl(mwply)) {
        MWSFSVM_Error(D_00227C50 /* "E1122616 mwPlySetAudioCh: handle is invalid." */);
        return;
    }

    if (SFD_SetAudioCh(mwply->sfply, channel) != OK) {
        MWSFSVM_Error(f2_D_00227C80 /* "E10911A mwPlySetAudioCh: Invalid ch no." */);
        return;
    }
}
