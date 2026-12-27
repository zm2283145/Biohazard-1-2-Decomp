// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -g -fdata-sections
/* FILE 2 ONLY | libraries > cri > files > func_0016C098_f2.c */
/* CRI CVFS file system: removing a volume. */
#include "http/types_5.h"

typedef struct {
    u8 pad[0x60];
    s32 (*optFn)(void *arg, s32 command, s32 a2, s32 a3);    /* 0x60 */
} CvFsDev;


void cvFsError(const char *msg);
CvFsDev *getDevice(const char *devname);
void *memset(void *dst, s32 value, u32 size);

char f2_D_00224AE0[40] = "cvFsDelVolume #1:illegal device name";

char D_00224B08[40] = "cvFsDelVolume #2:illegal volume name";

char D_00224B30[40] = "cvFsDelVolume #3:device not found";

/* Removes a volume from a device: the device's function gets its name with command 3. Returns that function's
   result, or -1. */
// src: PES6 src/middleware/cri/cri_cvfs/func_0016C098.c func_0016C098
s32 cvFsDelVolume(const char *devname, const char *volname) {
    s32 arg[5];
    CvFsDev *dev;

    if (devname == 0) {
        cvFsError(f2_D_00224AE0 /* "cvFsDelVolume #1:illegal device name" */);
        return -1;
    }
    if (volname == 0) {
        cvFsError(D_00224B08 /* "cvFsDelVolume #2:illegal volume name" */);
        return -1;
    }
    dev = getDevice(devname);
    if (dev == 0) {
        cvFsError(D_00224B30 /* "cvFsDelVolume #3:device not found" */);
        return -1;
    }
    memset(arg, 0, sizeof(arg));
    arg[1] = (s32)volname;
    if (dev->optFn != 0) {
        return dev->optFn(arg, 3, 0, 0);
    }
    return -1;
}
