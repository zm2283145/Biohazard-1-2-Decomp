// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libipu > ipu_init.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/ipu_init.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define setD4_CHCR write_ipu_to_dma_control_for_initialization_with_interrupt_guard_candidate
#include "sdk/eetypes_2.h"	/* u_char ... u_long, and the one 128-bit type */
#define IPU_CMD		((volatile u_int *)0x10002000)
#define IPU_CTRL	((volatile u_int *)0x10002010)
#define IPU_in_FIFO	((volatile u_long128 *)0x10007010)
#define FIFO_PUT(p)	(*IPU_in_FIFO = *(volatile u_long128 *)(p))

extern u_char iqval[80];

extern u_short vqval[16];

void setD4_CHCR(u_int val);

// src: SOCOM2 src/lib/sdk/ipu_init.c sceIpuInit
void sceIpuInit(void)  {
	setD4_CHCR(1);
	*IPU_CTRL = 0x40000000;
	while ((int)*IPU_CTRL < 0)
		;
	*IPU_CMD = 0;
	while ((int)*IPU_CTRL < 0)
		;
	FIFO_PUT(&iqval[0]);
	FIFO_PUT(&iqval[16]);
	FIFO_PUT(&iqval[32]);
	FIFO_PUT(&iqval[48]);
	FIFO_PUT(&iqval[64]);
	FIFO_PUT(&iqval[64]);
	FIFO_PUT(&iqval[64]);
	FIFO_PUT(&iqval[64]);
	*IPU_CMD = 0x50000000;
	while ((int)*IPU_CTRL < 0)
		;
	*IPU_CMD = 0x58000000;
	while ((int)*IPU_CTRL < 0)
		;
	FIFO_PUT(&vqval[0]);
	FIFO_PUT(&vqval[8]);
	*IPU_CMD = 0x60000000;
	while ((int)*IPU_CTRL < 0)
		;
	*IPU_CMD = 0x90000000;
	while ((int)*IPU_CTRL < 0)
		;
	*IPU_CTRL = 0x40000000;
	while ((int)*IPU_CTRL < 0)
		;
	*IPU_CMD = 0;
	while ((int)*IPU_CTRL < 0)
		;
}
