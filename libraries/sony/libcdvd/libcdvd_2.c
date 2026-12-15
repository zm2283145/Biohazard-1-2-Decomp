// cc: ee-gcc2.9-991111-01 -O2 -G0 -DINCLUDE_ASM_USE_MACRO_INC=0
/* BOTH GAMES | libraries > sony > libcdvd > libcdvd_2.c */
/* From Final Fantasy X's decomp (khasinski/final-fantasy-x-decomp, used with the owner's permission): src/sdk/libcdvd/libcdvd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define D_005663E8 _sceCd_ncmd_semid
#define D_005663F0 _sceCd_c_cb_sem
#define D_00566414 sceCdCbfunc_num
#define D_00567590 _sceCd_cd_ncmd
#define func_002E0790 _sceCd_cd_callback
#define func_002E0F98 _sceCd_ncmd_prechk
#define func_002E1108 sceCdNcmdDiskReady
#define func_002E1C70 sceCdStandby
#define func_002F8400 SignalSema
#define func_002FB4C8 sceSifCallRpc
#include "sdk/libcdvd/common_5.h"
#include "sdk/libcdvd/r7.h"
#include "sdk/libcdvd/q7.h"
#include "sdk/libcdvd/u5.h"

void func_002E0790(volatile int *p);

extern s32 _m2c_func_002E0B00_D_005663D4 __asm__("D_005663D4");

extern s32 _m2c_func_002E0B00_D_005663E0 __asm__("D_005663E0");

extern s32 _m2c_func_002E0B00_D_005663E8 __asm__("_sceCd_ncmd_semid");

extern s32 _m2c_func_002E0B00_D_005663EC __asm__("D_005663EC");

extern s32 _m2c_func_002E0B00_D_00566414 __asm__("sceCdCbfunc_num");

int func_002E0F98(int cmd);

int func_002E1108(void);

// src: FFX src/sdk/libcdvd/libcdvd.c func_002E1C70
s32 func_002E1C70(void)  {
    if (func_002E1108() != 6) {
        if (func_002E0F98(0xA) != 0) {
            register s32 *p414 __asm__("$3");
            D_00566414 = 5;
            __asm__ volatile("" : "=r"(p414) : "0"(&D_00566414) : "$2");
            D_005663F0 = 1;
            if (func_002FB4C8(D_00567590, 6, 1, 0, 0, 0, 0, func_002E0790, p414) >= 0) {
                goto ret1;
            }
            {
                register s32 r2 __asm__("$2");
                __asm__ volatile("" : : "r"(r2) : "$3");
            }
            D_00566414 = 0;
            __asm__ volatile("" : : : "$2");
            __asm__ volatile("" : : : "$3");
            D_005663F0 = 0;
            func_002F8400(D_005663E8);
            goto block_6;
        }
block_6:
        return 0;
    }
    return 0;
ret1:
    return 1;
}
