// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > cft_f2.c */
/* CRI CFT picture conversion: the largest alpha value.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cft.c. */
#define cft_max_alpha cftlibwork

extern int cft_max_alpha;

/* The address of the library's work, whose first word is the largest alpha value. */
// src: DW4 src/cri/cft.c CFT_GetVersionStr
int *CFT_GetVersionStr(void) {
    return &cft_max_alpha;
}

/* The largest alpha value. */
// src: DW4 src/cri/cft.c CFT_GetMaxAlpha
int CFT_GetMaxAlpha(void) {
    return *CFT_GetVersionStr();
}
