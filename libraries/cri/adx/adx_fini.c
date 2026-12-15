// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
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

extern Char8* volatile adxf_build;
extern Sint32 adxf_init_cnt;
extern ADX_FS adxf_obj[ADXF_OBJ_MAX];
extern ADXF_PTINFO* adxf_ptinfo[ADXF_PART_MAX];
extern Sint32 adxf_ocbi_fg;
extern ADXF_CMD_HSTRY adxf_cmd_hstry[ADXF_CMD_HSTRY_MAX];
extern Sint16 adxf_cmd_ncall[ADXF_CMD_NUM_MAX];
extern Sint32 adxf_hstry_no;
extern Sint32 adxf_flno;
extern ADXF adxf_ldptnw_hn;
extern Sint32 adxf_ldptnw_ptid;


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
