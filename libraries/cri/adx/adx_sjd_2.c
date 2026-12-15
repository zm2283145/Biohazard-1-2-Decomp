// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > adx_sjd_2.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_sjd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/common_11.h"
#include "cri/adx_bahx.h"
#include "cri/adx_bsc.h"
#include "cri/adx_crs.h"
#include "cri/adx_dcd.h"
#include "cri/adx_errs.h"
#include "cri/adx_sjd.h"
#include "cri/sj_rbf.h"
#include "cri/cri_xpts.h"
#include "cri/sj_3.h"
#include "cri/string_5.h"

// src: SF3 src/anniversary/cri/libadxe/adx_sjd.c adxsjd_clear
void adxsjd_clear(ADXSJD sjd)  {
    sjd->trap_num_samples = -1;
    sjd->unk38 = SJCK_LEN_MAX;
    sjd->unk98 = 0;
    sjd->unk2C = 0;
    sjd->unk30 = 0;
    sjd->unk34 = 0;
    sjd->trap_count = 0;
    sjd->trap_dt_len = 0;
    sjd->unk3 = 0;
}

void adxsjd_decode_prep(ADXSJD sjd);

#if defined(TARGET_PS2)
#else

void adxsjd_decexec_start(ADXSJD sjd);

#endif

void adxsjd_decexec_end(ADXSJD sjd);

#if defined(TARGET_PS2)
#else

void adxsjd_decexec_extra(ADXSJD sjd);

#endif

// src: SF3 src/anniversary/cri/libadxe/adx_sjd.c adxsjd_decode_exec
void adxsjd_decode_exec(ADXSJD sjd)  {
    ADXB adxb = sjd->adxb;
    Sint16 format;

    if (ADXB_GetStat(adxb) == 0) {
        adxsjd_decexec_start(sjd);
    }

    ADXB_ExecHndl(adxb);

    if (ADXB_GetStat(adxb) == 3) {
        adxsjd_decexec_end(sjd);
    }

    format = adxb->format;

    if ((format == 0xA) || (format == 0x14) || (format == 0xB) || (format == 0xF)) {
        adxsjd_decexec_extra(sjd);
    }
}

// src: SF3 src/anniversary/cri/libadxe/adx_sjd.c ADXSJD_ExecHndl
void ADXSJD_ExecHndl(ADXSJD sjd)  {
    Sint8 state = sjd->state;

    if (state == 2) {
        adxsjd_decode_exec(sjd);
    } else if (state == 1) {
        adxsjd_decode_prep(sjd);
    }
}

#if defined(TARGET_PS2)
#else
#endif
#if defined(TARGET_PS2)
#else
#endif
#if defined(TARGET_PS2)
#else
#endif
#if defined(TARGET_PS2)
#else
#endif
