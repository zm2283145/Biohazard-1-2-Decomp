// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libcdvd > libcdvd_1_f2.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/libcdvd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define data_001D5FA0 my_th_info
#define scmd_sema_keep_cmd D_001EDF18
#include "sdk/libcdvd_3.h"

void cmd_sem_init(void);

extern char D_0021FE20[];

extern char D_0021FDF8[];

/* Gets ready to send an S command (a disc drive command that does not read): takes the command semaphore and, the
   first time, binds the drive's RPC server. Returns 1, or 0 when another command still runs. */
// src: SOCOM2 src/lib/sdk/libcdvd.c _sceCd_scmd_prechk
int _sceCd_scmd_prechk(int cmd)  {
	int i;

	cmd_sem_init();
	if (_sceCd_scmd_semid != PollSema(_sceCd_scmd_semid)) {
		if (SCE_CD_debug > 0)
			scePrintf(D_0021FDF8 /* "Scmd fail sema cur_cmd:%d keep_cmd:%d\n" */, cmd, scmd_sema_keep_cmd);
		return 0;
	}
	scmd_sema_keep_cmd = cmd;
	ReferThreadStatus(my_thid, &data_001D5FA0);
	if (sceCdSyncS(1)) {
		SignalSema(_sceCd_scmd_semid);
		return 0;
	}
	sceSifInitRpc(0);
	if (_scmd_bind >= 0)
		return 1;
	while (1) {
		if (sceSifBindRpc(&_sceCd_cd_scmd, 0x80000593, 0) < 0) {
			if (SCE_CD_debug > 0)
				scePrintf(D_0021FE20 /* "Libcdvd bind err S cmd\n" */);
			i = 0x100000;
			while (i--)
				;
			continue;
		}
		if (_sceCd_cd_scmd.serve != 0)
			break;
		i = 0x100000;
		while (i--)
			;
	}
	_scmd_bind = 0;
	return 1;
}
