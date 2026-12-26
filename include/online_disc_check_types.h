/* BOTH GAMES | include > online_disc_check_types.h */
#ifndef ONLINE_DISC_CHECK_TYPES_H
#define ONLINE_DISC_CHECK_TYPES_H

#include "common.h"

typedef struct DnasInitArg {
    s32 unk0;
    void *unk4;
    s32 unk8;
    void *unkC;
    s32 unk10;
} DnasInitArg;

typedef struct NetInfo {
    u8 unk0[8];
    s32 unk8;
} NetInfo;

#endif
