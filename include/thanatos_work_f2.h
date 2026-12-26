/* FILE 2 ONLY | include > thanatos_work_f2.h */
#ifndef THANATOS_WORK_F2_H
#define THANATOS_WORK_F2_H

#include "common.h"

/* Thanatos, as far as how he leaps and a spot he goes to. */
typedef struct {
    u8 unk0[0xCC];
    Vec3 pull;          /* 0xCC: how his leap changes a frame */
    u8 unkD8[0x4EC - 0xD8];
    f32 bodyY;          /* 0x4EC: how high his body is above him */
    u8 unk4F0[0xD2C - 0x4F0];
    Vec3 spot;          /* 0xD2C: where he goes back to */
    u8 unkD38[0xD49 - 0xD38];
    u8 unkD49;
    u8 unkD4A[0xD5B - 0xD4A];
    u8 unkD5B;
    u8 unkD5C[0xD62 - 0xD5C];
    s16 unkD62;
    u8 unkD64[0xD6A - 0xD64];
    s16 unkD6A;
    s16 stuck;          /* 0xD6C: the frames he has not got on */
    u8 unkD6E[0xD74 - 0xD6E];
    Vec3 leap;          /* 0xD74: how far his leap takes him a frame */
} ThanatosWork;

#endif
