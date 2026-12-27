// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libgraph > gs_setdefloadimage.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/gs_setdefloadimage.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#include "sdk/libgraph_5.h"

char D_0021A440[48] = "sceGsSetDefLoadImage: too big size\r\n";

// src: SOCOM2 src/lib/sdk/gs_setdefloadimage.c sceGsSetDefLoadImage
int sceGsSetDefLoadImage(sceGsLoadImage *lp, short dbp, short dbw, short dpsm,
			 short x, short y, short w, short h) {
	int size = 0;

	switch (dpsm) {
	case SCE_GS_PSMCT32:
	case SCE_GS_PSMZ32:
		size = w * h >> 2;
		break;
	case SCE_GS_PSMCT24:
	case SCE_GS_PSMZ24:
		size = w * h * 3 >> 4;
		break;
	case SCE_GS_PSMCT16:
	case SCE_GS_PSMCT16S:
	case SCE_GS_PSMZ16:
	case SCE_GS_PSMZ16S:
		size = w * h >> 3;
		break;
	case SCE_GS_PSMT8:
	case SCE_GS_PSMT8H:
		size = w * h >> 4;
		break;
	case SCE_GS_PSMT4:
	case SCE_GS_PSMT4HL:
	case SCE_GS_PSMT4HH:
		size = w * h >> 5;
		break;
	}
	if (size > 32767) {
		scePrintf(D_0021A440 /* "sceGsSetDefLoadImage: too big size\r\n" */);
		return 0;
	}
	SCE_GIF_CLEAR_TAG(&lp->giftag0);
	lp->giftag0.NLOOP = 4;
	lp->giftag0.NREG = 1;
	lp->giftag0.REGS0 = SCE_GIF_PACKED_AD;
	lp->bitbltbuf = SCE_GS_SET_BITBLTBUF(0, 0, 0, dbp, dbw, dpsm);
	lp->bitbltbufaddr = SCE_GS_BITBLTBUF;
	lp->trxpos = SCE_GS_SET_TRXPOS(0, 0, x, y, 0);
	lp->trxposaddr = SCE_GS_TRXPOS;
	lp->trxreg = SCE_GS_SET_TRXREG(w, h);
	lp->trxregaddr = SCE_GS_TRXREG;
	lp->trxdir = SCE_GS_SET_TRXDIR(0);
	lp->trxdiraddr = SCE_GS_TRXDIR;
	SCE_GIF_CLEAR_TAG(&lp->giftag1);
	lp->giftag1.NLOOP = size;
	lp->giftag1.EOP = 1;
	lp->giftag1.FLG = SCE_GIF_IMAGE;
#if !Z_PORT	/* the port's GS takes the packet synchronously */
	__asm__ __volatile__("sync.l");
#endif
	return sizeof(sceGsLoadImage) >> 4;
}
