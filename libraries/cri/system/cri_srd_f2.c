// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -DDEBUG
/* FILE 2 ONLY | libraries > cri > system > cri_srd_f2.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/cri_srd.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a
   declaration here. */

#include "cri/common_11.h"
#include "cri/svm_2.h"
#include "cri/eekernel_7.h"
#include "cri/libcdvd_2.h"

typedef struct {
    /* 0x00 */ Sint8 unk0;
    /* 0x01 */ Sint8 unk1;
    /* 0x02 */ Sint8 stat;
    /* 0x03 */ Sint8 unk3;
    /* 0x04 */ Sint32 unk4;
    /* 0x08 */ Sint32 unk8;
    /* 0x0C */ Sint32 unkC;
    /* 0x10 */ void* unk10;
    /* 0x14 */ sceCdRMode unk14;
    /* 0x18 */ void* unk18;
    /* 0x1C */ Sint32 unk1C;
    /* 0x20 */ Sint32 unk20;
    /* 0x24 */ Sint32 unk24;
    /* 0x28 */ Sint64 unk28;
    /* 0x30 */ Sint32 fd;
    /* 0x34 */ Sint32 unk34;
} SRD_OBJ;

typedef SRD_OBJ* SRD;

void SRD_SetHistory(Sint32 arg0);

Sint32 SRD_SceIoctl(Sint32 fd, Sint32 req, void* arg2);

void srd_wait();

extern char D_00224D48[];

/* Waits until the read request on the host's file has ended; gives up with a message after 0x9000 rounds, and sets
   the status to 9 on an error. */
// src: SF3 src/anniversary/cri/libadxe/cri_srd.c srd_wait_hst
void srd_wait_hst(SRD srd)  {
    Sint32 sp = 1;
    Sint32 stat;
    Sint32 i;

    i = 0;

    while (1) {
        if (sp != 1) {
            break;
        }

        SRD_SetHistory(0x1100);
        stat = SRD_SceIoctl(srd->fd, 1, &sp);
        SRD_SetHistory(0x1101);

        if (stat < 0) {
            srd->stat = 9;
            srd->unk34 = stat;
            return;
        }

        srd_wait();
        i++;

        if (i > 0x9000) {
            scePrintf(D_00224D48 /* "SRD: srd_wait_hst timeout.\r\n" */);
            break;
        }
    }
}
