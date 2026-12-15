// cc: ee-gcc2.96 -O2 -G0 -g2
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
