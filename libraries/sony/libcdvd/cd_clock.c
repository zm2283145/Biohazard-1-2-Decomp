// cc: ee-gcc2.9-991111-01+as210 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libcdvd > cd_clock.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/cd_clock.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#include "sdk/libcdvd_3.h"

char D_002192F8[32] = "Libcdvd call Clock read 1\n";

char D_00219318[40] = "Libcdvd call Clock read 2\n";

// src: SOCOM2 src/lib/sdk/cd_clock.c sceCdReadClock
int sceCdReadClock(sceCdCLOCK *rtc) {
	int ret;

	if (_sceCd_scmd_prechk(15) == 0)
		return 0;
	if (SCE_CD_debug > 0)
		scePrintf(D_002192F8 /* "Libcdvd call Clock read 1\n" */);
	if (sceSifCallRpc(&_sceCd_cd_scmd, 1, 0, 0, 0, _sceCd_scmdrdata, 16, 0, 0) < 0) {
		SignalSema(_sceCd_scmd_semid);
		return 0;
	}
	*rtc = *(sceCdCLOCK *)((u_int)(_sceCd_scmdrdata + 4) | 0x20000000);
	if (SCE_CD_debug > 0)
		scePrintf(D_00219318 /* "Libcdvd call Clock read 2\n" */);
	ret = *(int *)((u_int)_sceCd_scmdrdata | 0x20000000);
	SignalSema(_sceCd_scmd_semid);
	return ret;
}

#ifdef VERSION_F2
unsigned int __tbl__sceCd_ncmd_semid_f2_0[2] __asm__("_sceCd_ncmd_semid") __attribute__((section(".data._sceCd_ncmd_semid"))) = {
    0xFFFFFFFFU, 0xFFFFFFFFU,
};
#else
unsigned int __tbl__sceCd_ncmd_semid_f1_0[2] __asm__("_sceCd_ncmd_semid") __attribute__((section(".data._sceCd_ncmd_semid"))) = {
    0xFFFFFFFFU, 0xFFFFFFFFU,
};
#endif
