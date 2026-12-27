// cc: ee-gcc2.9-991111-01+as210 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libgraph > gs_resetpath.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/gs_resetpath.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#include "sdk/eetypes_2.h"	/* u_char ... u_long, and the one 128-bit type */

#define VIF1_FBRST	((volatile u_int *)0x10003C10)
#define VIF1_ERR	((volatile u_int *)0x10003C20)
#define VIF1_FIFO	((volatile u_long128 *)0x10005000)
#define GIF_CTRL	((volatile u_int *)0x10003000)

/* libgraph reads this as 128-bit words (gs_resetpath.c), so it has to start on 16 bytes. */
unsigned int D_001EC200[12] __attribute__((aligned(16))) = {
    0x01000404U, 0x20000000U, 0x00000000U, 0x05000000U, 0x06000000U, 0x03000000U, 0x02000000U, 0x04000000U,
    0x49497350U, 0x6962696CU, 0x20207570U, 0x30303832U,
};

// src: SOCOM2 src/lib/sdk/gs_resetpath.c sceGsResetPath
void sceGsResetPath(void) {
	/* the game's static table: 0x01000404, 0x20000000, 0, 0x05000000, 0x06000000, 0x03000000, 0x02000000, 0x04000000 */
	extern u_int init_vif_regs[8] __asm__("D_001EC200");

	*VIF1_FBRST = 1;
	*VIF1_ERR = 2;
#if Z_PORT
	z_ee_vu1_reset();	/* FBRST's bit 9 through vi28: the platform's VU1 */
#else
	__asm__ __volatile__(
		"sync\n"
		"cfc2 %0, $vi28\n"
		"ori %0, %0, 0x200\n"
		"ctc2 %0, $vi28\n"
		"sync.p"
		: : "r" (0));
#endif
	*VIF1_FIFO = *(u_long128 *)&init_vif_regs[0];
	*VIF1_FIFO = *(u_long128 *)&init_vif_regs[4];
	*GIF_CTRL = 1;
}
