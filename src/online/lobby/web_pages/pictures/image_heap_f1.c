/* FILE 1 ONLY | online > lobby > web pages > pictures > image_heap_f1.c */
/* NETWK.BIN: empties the heap pictures are unpacked in. File 1's own; those that both games share are in
   src/.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/image_decode.c. */

#include "capcom/common_9.h"

void Img_InitHeap(void);

/* Frees everything on the image heap (sets it up again).
   File 1 only. */
// src: MH2 0x007513E0
// src: MH1-SYM lobby 0x005ED940
void _png_free_all(void) {
    Img_InitHeap();
}
