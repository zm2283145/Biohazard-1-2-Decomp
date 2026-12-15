// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mps_get.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/mps_get.c. */
#define fn_12_6C78 MPSLIB_CheckHn
#define fn_12_6D5C MPSLIB_SetErr
#include "cri/types_3.h"

typedef struct fn_12_68D4_MovieValues {
    u32 value_00;
    u32 value_04;
    u32 value_08;
    u32 value_0c;
    u32 value_10;
    u32 value_14;
    u32 value_18;
    u32 value_1c;
} fn_12_68D4_MovieValues;

typedef struct fn_12_68D4_MovieModule {
    u8 _pad00[0x20];
    fn_12_68D4_MovieValues values;
} fn_12_68D4_MovieModule;

typedef struct fn_12_696C_MovieValues {
    u32 value_00;
    u32 value_04;
    u32 value_08;
    u32 value_0c;
    u32 value_10;
    u32 value_14;
    u32 value_18;
    u32 value_1c;
} fn_12_696C_MovieValues;

typedef struct fn_12_696C_MovieModule {
    u8 _pad00[0x40];
    fn_12_696C_MovieValues values[1];
} fn_12_696C_MovieModule;

extern s32 fn_12_6C78(u32 arg0);
extern int fn_12_6D5C(int arg0, int arg1);

typedef struct {
    u32 value[8];
} MpsPketHd;

typedef struct {
    u8 _pad00[0xA0];
    MpsPketHd pket;
} MpsPketModule;

// src: FZERO src/rel/movie_module/mps_get.c fn_12_68D4
int MPS_GetLastSysHd(fn_12_68D4_MovieModule *module, fn_12_68D4_MovieValues *result) {
    if (fn_12_6C78( (u32)(fn_12_68D4_MovieModule *)(module))) {
        return fn_12_6D5C(0, 0xff020202);
    }
    *result = module->values;
    return 0;
}

// src: FZERO src/rel/movie_module/mps_get.c fn_12_696C
int MPS_GetSysHd(fn_12_696C_MovieModule *module, fn_12_696C_MovieValues *result, int index) {
    if (fn_12_6C78( (u32)(fn_12_696C_MovieModule *)(module))) {
        return fn_12_6D5C(0, 0xff020202);
    }
    *result = module->values[index];
    return 0;
}

/* The last packet header read (MPS_GetLastSysHd's shape at 0xA0). */
int MPS_GetPketHd(MpsPketModule *module, MpsPketHd *result) {
    if (fn_12_6C78((u32)module)) {
        return fn_12_6D5C(0, 0xff020203);
    }
    *result = module->pket;
    return 0;
}
