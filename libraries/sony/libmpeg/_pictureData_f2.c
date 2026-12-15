// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmpeg > _pictureData_f2.c */
/* Sony's MPEG library (libmpeg): decoding the slices of one picture.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, CC0; its author also gave permission):
   src/sony/libmpeg/mpc.c. */
#include "sdk/libmpeg.h"
#define D9_CHCR (*(volatile unsigned int *)0x1000d400)

extern char D_0021FAA0[];

void _doMC(_sceMpegDecoder *dec, int buffer);
int _waitBdec(_sceMpegDecoder *dec);
int _slice0(_sceMpegDecoder *dec, int MBAmax);

/* Decodes the picture's slices, waits for the decoder and the transfers, and moves the last macroblock into place. 1
   when the picture is complete, 4 when decoding was broken off, else 0. */
// src: DW4 src/sony/libmpeg/mpc.c _pictureData
int _pictureData(_sceMpegDecoder *dec) {
    int MBAmax;
    int ret;

    dec->mb_buffer = 0;
    MBAmax = dec->mb_width * dec->mb_height;
    dec->mb_count = 0;
    if (dec->picture_structure != MPEG_FRAME_PICTURE) {
        MBAmax >>= 1;
    }
    do {
        ret = _slice0(dec, MBAmax);
    } while (ret == 1 || ret == 3);
    _sceMpegWaitIpuIdle(dec);
    if (!_waitBdec(dec)) {
        if (dec->abort) {
            return 4;
        }
        ret = 2;
    }
    while ((D9_CHCR >> 8) & 1) {
    }
    if (ret == 0) {
        _doMC(dec, dec->mb_buffer == 0);
    }
    if (ret == 1 || ret == 2) {
        _sceMpegError(dec, D_0021FAA0 /* "= Skip to the next picture =" */);
    }
    return ret == 0;
}
