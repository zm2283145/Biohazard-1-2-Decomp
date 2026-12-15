// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libcdvd > libcdvd.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/libcdvd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define data_001D5F88 sceCdPoffCbfunc
#define data_001D5F8C sceCdCbPoff_Gp
#define data_001D5F90 sceCdPoffCbdata
#include "sdk/libcdvd_3.h"

void *sceCdCallback(void (*func)(int));

int PowerOffCB(void);

// src: SOCOM2 src/lib/sdk/libcdvd.c sceCdPOffCallback
void *sceCdPOffCallback(void (*func)(void *), void *addr)  {
	void *old;
	int oldi;

	if (_icmd_bind < 0)
		PowerOffCB();
	oldi = DIntr();
	old = data_001D5F88;
	data_001D5F90 = addr;
	data_001D5F88 = func;
	__asm__ volatile ("sw $28, %0" : "=m" (data_001D5F8C));
	if (oldi)
		EIntr();
	return old;
}

// src: SOCOM2 src/lib/sdk/libcdvd.c _sceCd_Poff_Intr
void _sceCd_Poff_Intr(void *data)  {
	int old_gp;

	if (data_001D5F88 != 0 && Init_seq == 0) {
		__asm__ volatile ("move %0, $28\n\tlw $28, %1" : "=r" (old_gp) : "m" (data_001D5F8C));
		data_001D5F88(data_001D5F90);
		__asm__ volatile ("move $28, %0" : : "r" (old_gp));
	}
}

int PowerOffCB(void);

extern int c_cnt asm("c_cnt.60");
