// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > files > func_00139390_f2.c */
/* CRI DVCI disc files: the step of an open file.
   From a matched decomp.me scratch (decomp.me/scratch/w9xhE). */
#define SRD_GetStat srd_get_request_state_signed_byte
#define dvCiExecHndl dvci_update_handle_from_request_state
#define NULL 0

typedef char s8;
typedef int s32;
typedef signed int Sint32;
typedef void* SRD;

typedef struct {
    /* 0x00 */ s8 used;
    /* 0x01 */ char pad1[1];
    /* 0x02 */ s8 unk2;
    /* 0x03 */ char pad3[9];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ char pad18[4];
    /* 0x1C */ SRD srd;
    /* 0x20 */ char pad20[0x28];
} DVG_CI_OBJ;

typedef DVG_CI_OBJ *DVG_CI;

void SRD_Destroy(SRD srd);
Sint32 SRD_GetStat(SRD srd);
void SVM_LockVar();
void SVM_UnlockVar();

/* Follows the file's read: when it has ended (3) counts its sectors as read, and frees the read request when it has
   ended, failed (9) or stopped (0). */
// src: DECOMPME w9xhE.c dvCiExecHndl
void dvCiExecHndl(DVG_CI dvg_ci) {
    if (dvg_ci->srd == NULL) {
        return;
    }

    SVM_LockVar();

    switch (SRD_GetStat(dvg_ci->srd)) {
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        break;

    case 9:
        dvg_ci->unk2 = 3;
        SRD_Destroy(dvg_ci->srd);
        dvg_ci->srd = NULL;
        break;

    case 3:
        dvg_ci->unk14 = dvg_ci->unk10;
        dvg_ci->unk2 = 1;
        dvg_ci->unkC += dvg_ci->unk10;
        SRD_Destroy(dvg_ci->srd);
        dvg_ci->srd = NULL;
        break;

    case 0:
        dvg_ci->unk2 = 0;
        SRD_Destroy(dvg_ci->srd);
        dvg_ci->srd = NULL;
        break;
    }

    SVM_UnlockVar();
}
