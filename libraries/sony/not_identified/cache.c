// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > not identified > cache.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/cache.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

typedef unsigned int u_int;

// src: SOCOM2 src/lib/sdk/cache.c _sceSDC
void _sceSDC(u_int start, u_int end)  {
	int i;
	u_int tag;

	for (i = 0; i < 4096; i += 64) {
		asm volatile ("sync\n\tcache 0x10, 0(%0)\n\tsync" : : "r" (i));
		asm volatile ("mfc0 %0, $28" : "=r" (tag));
		tag = (tag & 0xfffff000) + i;
		if (!(tag < start) && !(end < tag))
			asm volatile ("sync\n\tcache 0x14, 0(%0)\n\tsync" : : "r" (i));
		asm volatile ("sync\n\tcache 0x10, 1(%0)\n\tsync" : : "r" (i));
		asm volatile ("mfc0 %0, $28" : "=r" (tag));
		tag = (tag & 0xfffff000) + i;
		if (!(tag < start) && !(end < tag))
			asm volatile ("sync\n\tcache 0x14, 1(%0)\n\tsync" : : "r" (i));
		asm volatile ("sync");
	}
}

// src: SOCOM2 src/lib/sdk/cache.c _sceIDC
void _sceIDC(u_int start, u_int end)  {
	int i;
	u_int tag;

	for (i = 0; i < 4096; i += 64) {
		asm volatile ("sync\n\tcache 0x10, 0(%0)\n\tsync" : : "r" (i));
		asm volatile ("mfc0 %0, $28" : "=r" (tag));
		tag = (tag & 0xfffff000) + i;
		if (!(tag < start) && !(end < tag))
			asm volatile ("sync\n\tcache 0x16, 0(%0)\n\tsync" : : "r" (i));
		asm volatile ("sync\n\tcache 0x10, 1(%0)\n\tsync" : : "r" (i));
		asm volatile ("mfc0 %0, $28" : "=r" (tag));
		tag = (tag & 0xfffff000) + i;
		if (!(tag < start) && !(end < tag))
			asm volatile ("sync\n\tcache 0x16, 1(%0)\n\tsync" : : "r" (i));
		asm volatile ("sync");
	}
}
