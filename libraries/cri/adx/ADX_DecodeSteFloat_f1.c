// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > ADX_DecodeSteFloat_f1.c */
/* CRI ADX decoder: stereo data.
   From a matched decomp.me scratch (decomp.me/scratch/F2byP). */

typedef signed char Sint8;
typedef signed short Sint16;
typedef signed int Sint32;

extern Sint32 adx_decode_output_mono_flag;

Sint32 ADX_DecodeSteFloatAsMono(Sint8 *ibuf, Sint32 nblk, Sint16 *obuf_l, Sint16 *dly_l, Sint16 *obuf_r,
                                Sint16 *dly_r, Sint16 k0, Sint16 k1);
Sint32 ADX_DecodeSteFloatAsSte(Sint8 *ibuf, Sint32 nblk, Sint16 *obuf_l, Sint16 *dly_l, Sint16 *obuf_r,
                               Sint16 *dly_r, Sint16 k0, Sint16 k1);

/* Decodes nblk blocks of stereo data, to stereo or, when the mono output flag is set, to mono. */
// src: DECOMPME F2byP.c ADX_DecodeSteFloat
Sint32 ADX_DecodeSteFloat(Sint8 *ibuf, Sint32 nblk, Sint16 *obuf_l, Sint16 *dly_l, Sint16 *obuf_r,
                          Sint16 *dly_r, Sint16 k0, Sint16 k1) {
    if (adx_decode_output_mono_flag == 0)
    {
        return ADX_DecodeSteFloatAsSte(ibuf, nblk, obuf_l, dly_l, obuf_r, dly_r, k0, k1);
    }

    return ADX_DecodeSteFloatAsMono(ibuf, nblk, obuf_l, dly_l, obuf_r, dly_r, k0, k1);
}
