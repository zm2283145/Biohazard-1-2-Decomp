// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmpeg > _sceMpegError1_f2.c */
/* Sony's MPEG library (libmpeg): an error message with one number in it.
   From Dark Ages of the Rose's decomp (kira-502/dotr-decomp, CC0): src/sdk/libcdvd_1.c. */
#include "sdk/common_4.h"

void _sceMpegError(void *dec, char *msg);

/* Writes detail into the message and reports it to the decoder's error function. */
// src: DOTR src/sdk/libcdvd_1.c _Error1
void _sceMpegError1(void *dec, const char *fmt, s32 detail) {
    char msg[0x100];
    sprintf(msg, fmt, detail);
    _sceMpegError(dec, msg);
}
