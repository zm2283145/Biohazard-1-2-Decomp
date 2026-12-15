// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > intr.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/intr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define _DisableIntc _DisableDmac

extern int _DisableIntc(int ch);

extern int _DisableDmac(int ch);

extern void DIntr(void);

extern void EIntr(void);

// src: SOCOM2 src/lib/sdk/intr.c DisableIntc
int DisableIntc(int ch) __asm__("DisableDmac");

int DisableIntc(int ch)  {
	int eie, ret;

	asm volatile ("mfc0 %0, $12" : "=r" (eie));
	eie &= 0x10000;
	if (eie)
		DIntr();
	ret = _DisableIntc(ch);
	asm volatile ("sync");
	if (eie)
		EIntr();
	return ret;
}

int DisableDmac(int ch);
