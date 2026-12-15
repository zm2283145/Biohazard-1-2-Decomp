// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmpeg > _slice0_f2.c */
/* Sony's MPEG library (libmpeg): decoding one slice.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, CC0; its author also gave permission):
   src/sony/libmpeg/mpc.c. */
#include "sdk/libmpeg.h"

extern char D_0021FB08[];

void _doMC(_sceMpegDecoder *dec, int buffer);
int _waitBdec(_sceMpegDecoder *dec);
int _motionCompensation(_sceMpegDecoder *dec, int MBA, int MBAinc, int macroblock_type, int motion_type,
                        int PMV[2][2][2], int mv_field_sel[2][2], int dmvector[2]);
int _getMacroblockAddressIncrement(_sceMpegDecoder *dec);
int _sliceA0(_sceMpegDecoder *dec, int MBAmax, int *MBA, int *MBAinc, int PMV[2][2][2]);
int _skipMB0(_sceMpegDecoder *dec, int PMV[2][2][2], int *motion_type, int mv_field_sel[2][2], int *macroblock_type);
int _decMB0(_sceMpegDecoder *dec, int *pmacroblock_type, int *pmotion_type, int *pdct_type, int PMV[2][2][2],
            int motion_vertical_field_select[2][2], int *dmvector);

/* Decodes macroblocks until the slice or the picture ends. 0 when the picture is done, 1 after an error to resume
   from, 2 when the rest of the picture is skipped, 3 at the next start code, 4 when decoding was broken off. */
// src: DW4 src/sony/libmpeg/mpc.c _slice0
int _slice0(_sceMpegDecoder *dec, int MBAmax) {
    int PMV[2][2][2];
    int motion_vertical_field_select[2][2];
    int dmvector[4];
    int MBA, MBAinc, macroblock_type, motion_type, dct_type;
    int ret;

    MBA = 0;
    MBAinc = 0;

    if ((ret = _sliceA0(dec, MBAmax, &MBA, &MBAinc, PMV)) != 0) {
        return ret;
    }
    dec->error = 0;

    for (;;) {
        if (MBA >= MBAmax) {
            return 0;
        }

        dec->spr[dec->mb_buffer].empty = 0;
        if (!_waitBdec(dec)) {
            return dec->abort == 0 ? 2 : 4;
        }

        if (MBAinc == 0) {
            if (!_ipuShowBits(dec, 23) || dec->error) {
                dec->error = 0;
                return 3;
            } else {
                MBAinc = _getMacroblockAddressIncrement(dec);
                if (dec->error) {
                    dec->error = 0;
                    return 1;
                }
            }
        }

        if (MBA >= MBAmax) {
            _sceMpegError(dec, D_0021FB08 /* "Too many macroblocks in picture" */);
            return 2;
        }

        if (MBAinc == 1) {
            if (!_decMB0(dec, &macroblock_type, &motion_type, &dct_type, PMV, motion_vertical_field_select,
                         dmvector)) {
                dec->error = 0;
                return 1;
            }
        } else {
            if (!_skipMB0(dec, PMV, &motion_type, motion_vertical_field_select, &macroblock_type)) {
                dec->error = 0;
                return 2;
            }
        }

        if (!_motionCompensation(dec, MBA, MBAinc, macroblock_type, motion_type, PMV, motion_vertical_field_select,
                                 dmvector)) {
            dec->error = 0;
            return 2;
        }

        if (MBA) {
            _doMC(dec, dec->mb_buffer ^ 1);
        }
        MBA++;
        dec->mb_buffer ^= 1;
        MBAinc--;
    }
}
