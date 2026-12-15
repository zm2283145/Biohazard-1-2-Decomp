// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libgraph > gs_setdefdrawenv.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/gs_setdefdrawenv.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#include "sdk/libgraph_5.h"

// src: SOCOM2 src/lib/sdk/gs_setdefdrawenv.c sceGsSetDefDrawEnv
int sceGsSetDefDrawEnv(sceGsDrawEnv1 *dp, short psm, short w, short h, short ztest, short zpsm) {
	dp->frame1addr = SCE_GS_FRAME_1;
	dp->frame1 = SCE_GS_SET_FRAME(0, ((w + 63) >> 6) & 0x3f, psm & 0xf, 0);
	dp->zbuf1addr = SCE_GS_ZBUF_1;
	if (ztest == 0)
		dp->zbuf1 = SCE_GS_SET_ZBUF(sceGszbufaddr(psm, w, h), zpsm & 0xf, 1);
	else
		dp->zbuf1 = SCE_GS_SET_ZBUF(sceGszbufaddr(psm, w, h), zpsm & 0xf, 0);
	dp->xyoffset1addr = SCE_GS_XYOFFSET_1;
	dp->xyoffset1 = SCE_GS_SET_XYOFFSET((2048 - (u_long)(w >> 1)) << 4, (2048 - (u_long)(h >> 1)) << 4);
	dp->scissor1addr = SCE_GS_SCISSOR_1;
	dp->scissor1 = SCE_GS_SET_SCISSOR(0, w - 1, 0, h - 1);
	dp->prmodecontaddr = SCE_GS_PRMODECONT;
	dp->prmodecont.AC = 1;
	dp->colclampaddr = SCE_GS_COLCLAMP;
	dp->colclamp.CLAMP = 1;
	dp->dtheaddr = SCE_GS_DTHE;
	if (psm & 2)
		dp->dthe.DTHE = 1;
	else
		dp->dthe.DTHE = 0;
	dp->test1addr = SCE_GS_TEST_1;
	if (ztest)
		dp->test1 = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, ztest & 3);
	else
		dp->test1 = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1);
#if !Z_PORT	/* the port's GS takes the packet synchronously */
	__asm__ __volatile__("sync.l");
#endif
	return 8;
}
