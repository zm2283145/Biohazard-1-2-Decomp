// cc: ee-gcc2.96 -O2 -G0 -g2 -fdata-sections
/* FILE 2 ONLY | libraries > cri > system > srd_check_dvd_error_f2.c */
/* CRI SRD sector reads: the drive's error.
   From a matched decomp.me scratch (decomp.me/scratch/y8to5). */

typedef int s32;
typedef char Sint8;
typedef signed int Sint32;

typedef struct {
    Sint8 unk0;
    Sint8 unk1;
    Sint8 unk2;
    char pad3[0x2D];
    Sint32 fd;
    Sint32 unk34;
} SRD_OBJ;

typedef SRD_OBJ* SRD;

extern s32 volatile srd_debug_geterror;
extern s32 volatile srd_geterror_call;
extern s32 volatile srd_geterror_locked;

void scePrintf(const char *fmt, ...);
void SRD_SetHistory(Sint32 arg0);
s32 sceCdGetError();

char D_0021E1A0[48] = {
    "\123\122\104\072\040\104\162\151\166\145\040\105\162\162\157\162\040\050\163\143"
    "\145\103\144\107\145\164\105\162\162\157\162\040\075\040\060\170\045\170\051\015"
    "\012"
};

/* While a disc read runs, asks the drive for its error, under the resource lock when that is switched on. 1 when
   there is one, which is kept in unk34. */
// src: DECOMPME y8to5.c srd_check_dvd_error
s32 srd_check_dvd_error(SRD srd) {
    s32 cd_err;

    if (srd_geterror_call == 0) {
        return 0;
    }
    if (srd->unk2 != 2) {
        return 0;
    }

    srd_debug_geterror = 1;

    if (srd_geterror_locked == 1) {
        SVM_LockRsc();
        SRD_SetHistory(0x1400);
        cd_err = sceCdGetError();
        SRD_SetHistory(0x1401);
        SVM_UnlockRsc();
    } else {
        SRD_SetHistory(0x1500);
        cd_err = sceCdGetError();
        SRD_SetHistory(0x1501);
    }

    srd_debug_geterror = 0;

    if ((cd_err + 1) >= 2U) {
        srd->unk34 = cd_err;
        scePrintf(D_0021E1A0 /* "SRD: Drive Error (sceCdGetError = 0x%x)\r\n" */, cd_err);
        return 1;
    }

    return 0;
}
