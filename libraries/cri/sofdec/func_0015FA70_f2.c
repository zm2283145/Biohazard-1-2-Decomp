// cc: ee-gcc2.96 -O2
/* FILE 2 ONLY | libraries > cri > sofdec > func_0015FA70_f2.c */
/* CRI Sofdec player: the video channel.
   From a matched decomp.me scratch (decomp.me/scratch/84ZQM). */
#define mwPlySetVideoCh func_0015FA70
#define OK		(0)

typedef int Sint32;
typedef Sint32 Bool;

typedef struct {
    /* 0x00 */ struct MwsfdIf *vtbl;
    /* 0x04 */ char _pad[0x3C];
    /* 0x40 */ void* sfply;
} MW_PLY_OBJ;

typedef MW_PLY_OBJ *MWPLY;

extern char D_00227CD8[];
extern char D_00227D08[];

Bool MWSFD_IsEnableHndl(MWPLY mwply);
void MWSFSVM_Error(const char *msg);
Sint32 SFD_SetVideoCh(void* sfply, Sint32 channel);

/* Picks which video channel of the movie plays. Reports an error when the player handle or the channel is not valid. */
// src: DECOMPME 84ZQM.c mwPlySetVideoCh
void mwPlySetVideoCh(MWPLY mwply, Sint32 channel) {
    if (!MWSFD_IsEnableHndl(mwply)) {
        MWSFSVM_Error(D_00227CD8 /* "E2080601 mwPlySetVideoCh: handle is invalid." */);
        return;
    }

    if (SFD_SetVideoCh(mwply->sfply, channel) != OK) {
        MWSFSVM_Error(D_00227D08 /* "E2080602 mwPlySetVideoCh: Invalid ch no." */);
        return;
    }
}
