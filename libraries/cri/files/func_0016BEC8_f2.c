// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -g -fdata-sections
/* FILE 2 ONLY | libraries > cri > files > func_0016BEC8_f2.c */
/* CRI CVFS file system: choosing a device's volume. */
#include "http/types_5.h"

typedef struct {
    u8 pad[0x60];
    s32 (*optFn)(void *arg, s32 command, s32 a2, s32 a3);    /* 0x60 */
} CvFsDev;


void cvFsError(const char *msg);
CvFsDev *getDevice(const char *devname);
void *memset(void *dst, s32 value, u32 size);

char f2_D_002249C0[40] = "cvFsSetCurVolume #1:illegal device name";

char D_002249E8[48] = "cvFsSetCurVolume #2:illegal image handle";

char D_00224A18[40] = "cvFsSetCurVolume #3:device not found";

/* Makes a volume the current one of a device: the device's function gets its image handle with command 1. Returns that
   function's result, or -1. */
// src: PES6 src/middleware/cri/cri_cvfs/func_0016BEC8.c func_0016BEC8
s32 cvFsSetCurVolume(const char *devname, void *image) {
    s32 arg[5];
    CvFsDev *dev;

    if (devname == 0) {
        cvFsError(f2_D_002249C0 /* "cvFsSetCurVolume #1:illegal device name" */);
        return -1;
    }
    if (image == 0) {
        cvFsError(D_002249E8 /* "cvFsSetCurVolume #2:illegal image handle" */);
        return -1;
    }
    dev = getDevice(devname);
    if (dev == 0) {
        cvFsError(D_00224A18 /* "cvFsSetCurVolume #3:device not found" */);
        return -1;
    }
    memset(arg, 0, sizeof(arg));
    arg[0] = (s32)image;
    if (dev->optFn != 0) {
        return dev->optFn(arg, 1, 0, 0);
    }
    return -1;
}
