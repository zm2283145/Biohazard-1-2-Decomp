// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adx_fini.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_fini.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "cri/common_11.h"
#include "cri/adx_fini.h"

#include "cri/cri_adxf_2.h"
#include "cri/cri_xpts.h"

#include "cri/string_5.h"

Sint32 adxf_init_cnt = 0;
ADX_FS adxf_obj[ADXF_OBJ_MAX] = {0};
ADXF_PTINFO* adxf_ptinfo[ADXF_PART_MAX] = {0};
Sint32 adxf_ocbi_fg = 0;
ADXF_CMD_HSTRY adxf_cmd_hstry[ADXF_CMD_HSTRY_MAX] = {0};
Sint16 adxf_cmd_ncall[ADXF_CMD_NUM_MAX] = {0};
Sint32 adxf_hstry_no = 0;
Sint32 adxf_flno = 0;
ADXF adxf_ldptnw_hn = 0;
Sint32 adxf_ldptnw_ptid = 0;

#ifdef VERSION_F2
char D_002224B0[56] = "\nADXF/PS2EE Ver.7.10 Build:Jul 28 2003 17:49:52\n";

Char8 * volatile adxf_build = (Char8 *volatile)D_002224B0;
#else
char D_0021B8B0[56] = "\nADXF/PS2EE Ver.7.10 Build:Jul 28 2003 17:49:52\n";

Char8 * volatile adxf_build = (Char8 *volatile)D_0021B8B0;
#endif

// src: SF3 src/anniversary/cri/libadxe/adx_fini.c ADXF_Init
void ADXF_Init() {
    adxf_build;

    if (adxf_init_cnt == 0) {
        memset(adxf_obj, 0, sizeof(adxf_obj));
        memset(adxf_ptinfo, 0, sizeof(adxf_ptinfo));
        memset(adxf_cmd_hstry, 0xFF, sizeof(adxf_cmd_hstry));
        memset(adxf_cmd_ncall, 0, sizeof(adxf_cmd_ncall));
        adxf_hstry_no = 0;
        adxf_ocbi_fg = 0;
        adxf_flno = 0;
        adxf_ldptnw_hn = NULL;
        adxf_ldptnw_ptid = -1;
    }

    adxf_init_cnt += 1;
}


// src: SF3 src/anniversary/cri/libadxe/adx_fini.c ADXF_Finish
void ADXF_Finish() {
    if (--adxf_init_cnt == 0) {
        ADXF_CloseAll();
        adxf_ldptnw_ptid = -1;
        adxf_ldptnw_hn = NULL;
        adxf_flno = 0;
        adxf_ocbi_fg = 0;
        adxf_hstry_no = 0;
        memset(adxf_cmd_ncall, 0, sizeof(adxf_cmd_ncall));
        memset(adxf_cmd_hstry, 0xFF, sizeof(adxf_cmd_hstry));
        memset(adxf_ptinfo, 0, sizeof(adxf_ptinfo));
        memset(adxf_obj, 0, sizeof(adxf_obj));
    }
}
