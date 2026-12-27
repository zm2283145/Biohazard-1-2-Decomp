// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > files > 00335248.c */
/* CRI file system device names. */
#define D_003DA4A0 htci_prefix
#define D_00454BB0 D_0021EF80
#define func_003A57C4 strcpy

#include "cri/criFs.h"

extern void *memcpy(void *dst, const void *src, unsigned int n);

const char D_0021EF80[144] =
    "host:\0\0\0"
    "E0001: Illigal parameter=sj (LSC_Create)\n\0\0\0\0\0\0\0"
    "E0002: Not enough instance (LSC_Create)\n\0\0\0\0\0\0\0\0"
    "E0003: Illigal parameter lsc=NULL\n";

/* Set the device name prefix; a null name restores the default "host:". */
// src: GODHAND src/cod/00335248.c setDevName
void htCiSetAccessName(const char *dev) {
    if (dev == 0) {
        memcpy(D_003DA4A0, D_00454BB0, 6);
        return;
    }
    func_003A57C4(D_003DA4A0, dev);
}
