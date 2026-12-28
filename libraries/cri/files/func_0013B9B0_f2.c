// cc: ee-gcc2.96 -O2 -G0 -g2 -fdata-sections
/* FILE 2 ONLY | libraries > cri > files > func_0013B9B0_f2.c */
/* CRI HTCI host files: the extra requests.
   From a matched decomp.me scratch (decomp.me/scratch/W1ey5). */

typedef signed int Sint32;
typedef struct HTS_CI_OBJ *HTS_CI;

Sint32 htci_filesize_lower(HTS_CI handl);
Sint32 htci_filesize_upper(HTS_CI handl);
Sint32 htci_getnumtr_lower(HTS_CI handl);
Sint32 htci_getnumtr_upper(HTS_CI handl);

/* Answers a request about an open file: the upper or lower half of the 64-bit count of bytes transferred (0xC8, 0xC9)
   or of the file size (0xCA to 0xCD), or 1 when asked whether the device has 64-bit sizes (0x12B). 0 for anything
   else. */
// src: DECOMPME W1ey5.c dvCiOptFn1
Sint32 htCiOptFn1(HTS_CI handl, Sint32 arg1) {
    Sint32 result = 0;

    if (!handl) {
        return 0;
    }

    switch (arg1) {
    case 0xC8:
        result = htci_getnumtr_upper(handl);
        break;
    case 0xC9:
        result = htci_getnumtr_lower(handl);
        break;
    case 0xCA:
        result = htci_filesize_upper(handl);
        break;
    case 0xCB:
        result = htci_filesize_lower(handl);
        break;
    case 0xCC:
        result = htci_filesize_upper(handl);
        break;
    case 0xCD:
        result = htci_filesize_lower(handl);
        break;
    case 0x12B:
        result = 1;
        break;
    }

    return result;
}

void htCiExecServer();
void htCiEntryErrFunc();
void htCiGetFileSize();
void htCiOpen();
void htCiClose();
void htCiSeek();
void htCiTell();
void htCiReqRd();
void htCiStopTr();
void htCiGetStat();
void htCiGetSctLen();
void htCiGetNumTr();
void htCiIsExistFileOnHost();
unsigned int htci_vtbl[26] = {
    (unsigned int)htCiExecServer, (unsigned int)htCiEntryErrFunc, (unsigned int)htCiGetFileSize,
    0x00000000U, (unsigned int)htCiOpen, (unsigned int)htCiClose, (unsigned int)htCiSeek,
    (unsigned int)htCiTell, (unsigned int)htCiReqRd, 0x00000000U, (unsigned int)htCiStopTr,
    (unsigned int)htCiGetStat, (unsigned int)htCiGetSctLen, 0x00000000U, (unsigned int)htCiGetNumTr,
    0x00000000U, (unsigned int)htCiIsExistFileOnHost, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, (unsigned int)htCiOptFn1, 0x00000000U,
};
