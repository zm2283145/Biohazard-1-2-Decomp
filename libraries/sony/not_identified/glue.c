// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > not identified > glue.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/glue.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

extern int *__errno(void);

extern void *EndOfHeap(void);

#ifdef VERSION_F2
extern unsigned char D_008B9180[];
#else
extern unsigned char D_8B9180[];
#endif

#ifdef VERSION_F2
unsigned int D_001EC2B4 = (unsigned int)D_008B9180;
#else
unsigned int D_001EC2B4 = (unsigned int)D_8B9180;
#endif

// src: SOCOM2 src/lib/sdk/glue.c sbrk
void *sbrk(int incr)  {
	extern char *heap_ptr __asm__("D_001EC2B4");  /* the game's static (initialised to _end) */
	char *prev, *end;
	int eie, sr;

	asm volatile ("mfc0 %0, $12" : "=r" (eie));
	eie &= 0x10000;
	if (eie) {
again:
		asm volatile ("di");
		asm volatile ("sync.p");
		asm volatile ("mfc0 %0, $12" : "=r" (sr));
		if (sr & 0x10000)
			goto again;
	}
	end = heap_ptr + incr;
	if ((char *)EndOfHeap() < end) {
		*__errno() = 12;
		if (eie)
			asm volatile ("ei");
		return (void *)-1;
	}
	prev = heap_ptr;
	heap_ptr = end;
	if (eie)
		asm volatile ("ei");
	return prev;
}
