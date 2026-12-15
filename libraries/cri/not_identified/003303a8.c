// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > 003303a8.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/003303a8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00755E80 cvfs_devices
#include "cri/criStm.h"

void * func_003A5148__as_memcpy(void *dst, const void *src, unsigned int n) __asm__("memcpy");
extern void toUpperStr(char *s);
extern char *getDevice(char *name);
extern int strlen(const char *s);

extern struct DEVENT { void *dev; char name[12]; };
extern struct DEVENT D_00755E80[32];


// src: GODHAND src/cod/003303a8.c addDevice
void *addDevice(char *name, void *(*openfn)(void)) {
    void *d;
    char *dst;
    int i;

    toUpperStr(name);
    d = openfn();
    i = 0;
    if (getDevice(name) != 0) return d;
    for (; i < 32; i++) {
        if (D_00755E80[i].name[0] == 0) break;
    }
    if (i == 32) return 0;
    D_00755E80[i].dev = d;
    dst = D_00755E80[i].name;
    func_003A5148__as_memcpy(dst, name, strlen(name) + 1);
    return d;
}
