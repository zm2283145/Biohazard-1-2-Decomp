// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > lsc_ini.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/lsc_ini.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/common_11.h"
#include "cri/structs_2.h"
#include "cri/lsc_2.h"
#include "cri/lsc_crs.h"
#include "cri/lsc_err.h"
#include "cri/lsc_ini.h"
#include "cri/cri_xpts.h"
#include "cri/string_5.h"

extern Char8* volatile lsc_build[];


LSC_OBJ lsc_obj[LSC_MAX_OBJ] = {0};

void lsc_EntrySvrInt();

void lsc_DeleteSvrInt();

Sint32 lsc_init_cnt = 0;

#ifdef VERSION_F2
char D_00225CA8[48] = "\nLSC/PS2EE Ver.2.14 Build:Jul 28 2003 17:50:11\n";
#else
char D_0021F0A8[48] = "\nLSC/PS2EE Ver.2.14 Build:Jul 28 2003 17:50:11\n";
#endif

// src: SF3 src/anniversary/cri/libadxe/lsc_ini.c LSC_Init
void LSC_Init()  {
    Sint32 lock;

    lsc_build[0];
    LSC_LockCrs(&lock);

    if (lsc_init_cnt == 0) {
        memset(lsc_obj, 0, sizeof(lsc_obj));
        lsc_EntrySvrInt();
        LSC_EntryErrFunc(NULL, NULL);
    }

    lsc_init_cnt += 1;
    LSC_UnlockCrs(&lock);
}

// src: SF3 src/anniversary/cri/libadxe/lsc_ini.c LSC_Finish
void LSC_Finish()  {
    Sint32 temp_v0;
    Sint32 var_s1;
    LSC lsc;
    Sint32 i;

    if (--lsc_init_cnt == 0) {
        for (i = 0; i < LSC_MAX_OBJ; i++) {
            lsc = &lsc_obj[i];

            if (lsc->used == 1) {
                LSC_Destroy(lsc);
            }
        }

        memset(lsc_obj, 0, sizeof(lsc_obj));
        lsc_DeleteSvrInt();
        LSC_EntryErrFunc(NULL, NULL);
    }
}

#ifdef VERSION_F2
Char8 * volatile lsc_build[6] = {
    (Char8 *volatile)D_00225CA8, 0, (Char8 *volatile)0x4b52414d, (Char8 *volatile)0x63736c3a,
    (Char8 *volatile)0x6a626f5f, 0,
};
#else
Char8 * volatile lsc_build[6] = {
    (Char8 *volatile)D_0021F0A8, 0, (Char8 *volatile)0x4b52414d, (Char8 *volatile)0x63736c3a,
    (Char8 *volatile)0x6a626f5f, 0,
};
#endif
