// cc: ee-gcc2.9-991111-01+as210 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libgraph > gs_syncpath.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/gs_syncpath.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#include "sdk/libgraph_5.h"
#define	D1_CHCR		((volatile u_int *)0x10009000)
#define	D1_MADR		((volatile u_int *)0x10009010)
#define	D1_QWC		((volatile u_int *)0x10009020)
#define	D1_TADR		((volatile u_int *)0x10009030)
#define	D2_CHCR		((volatile u_int *)0x1000A000)
#define	D2_MADR		((volatile u_int *)0x1000A010)
#define	D2_QWC		((volatile u_int *)0x1000A020)
#define	D2_TADR		((volatile u_int *)0x1000A030)
#define	VIF1_STAT	((volatile u_int *)0x10003C00)
#define	GIF_STAT	((volatile u_int *)0x10003020)
#if Z_PORT
#define	VPU_STAT(s)	((s) = 0)	/* the port's VU1 runs each program to its end at MSCAL: idle here */
#else
#define	VPU_STAT(s)	__asm__ __volatile__("cfc2 %0, $vi29" : "=r"(s))
#endif

#define	TIMEOUT(msg) { \
		scePrintf(msg); \
		scePrintf("\t<D1_CHCR=%08x:", *D1_CHCR); \
		scePrintf("D1_TADR=%08x:", *D1_TADR); \
		scePrintf("D1_MADR=%08x:", *D1_MADR); \
		scePrintf("D1_QWC=%08x>\r\n", *D1_QWC); \
		scePrintf("\t<D2_CHCR=%08x:", *D2_CHCR); \
		scePrintf("D2_TADR=%08x:", *D2_TADR); \
		scePrintf("D2_MADR=%08x:", *D2_MADR); \
		scePrintf("D2_QWC=%08x>\r\n", *D2_QWC); \
		scePrintf("\t<VIF1_STAT=%08x:", *VIF1_STAT); \
		scePrintf("GIF_STAT=%08x>\r\n", *GIF_STAT); \
		return -1; \
	}

char D_0021A2B0[48] = "sceGsSyncPath: DMA Ch.1 does not terminate\r\n";

char D_0021A390[48] = "sceGsSyncPath: DMA Ch.2 does not terminate\r\n";

char D_0021A3C0[48] = "sceGsSyncPath: VIF1 does not terminate\r\n";

char D_0021A3F0[40] = "sceGsSyncPath: VU1 does not terminate\r\n";

char D_0021A418[40] = "sceGsSyncPath: GIF does not terminate\r\n";

// src: SOCOM2 src/lib/sdk/gs_syncpath.c sceGsSyncPath
int sceGsSyncPath(int mode, u_short timeout)  {
	u_int stat;
	u_int count = 0;
	int ret;

	if (mode == 0) {
		while (*D1_CHCR & 0x100)
			if (count++ > 0x1000000)
				TIMEOUT(D_0021A2B0 /* "sceGsSyncPath: DMA Ch.1 does not terminate\r\n" */)
		while (*D2_CHCR & 0x100)
			if (count++ > 0x1000000)
				TIMEOUT(D_0021A390 /* "sceGsSyncPath: DMA Ch.2 does not terminate\r\n" */)
		while (*VIF1_STAT & 0x1f000003)
			if (count++ > 0x1000000)
				TIMEOUT(D_0021A3C0 /* "sceGsSyncPath: VIF1 does not terminate\r\n" */)
		VPU_STAT(stat);
		while (stat & 0x100) {
			if (count++ > 0x1000000)
				TIMEOUT(D_0021A3F0 /* "sceGsSyncPath: VU1 does not terminate\r\n" */)
			VPU_STAT(stat);
		}
		while (*GIF_STAT & 0xc00)
			if (count++ > 0x1000000)
				TIMEOUT(D_0021A418 /* "sceGsSyncPath: GIF does not terminate\r\n" */)
		return 0;
	}
	ret = 0;
	if (*D1_CHCR & 0x100)
		ret |= 1;
	if (*D2_CHCR & 0x100)
		ret |= 2;
	if (*VIF1_STAT & 0x1f000003)
		ret |= 4;
	VPU_STAT(stat);
	if (stat & 0x100)
		ret |= 8;
	if (*GIF_STAT & 0xc00)
		ret |= 0x10;
	return ret;
}
