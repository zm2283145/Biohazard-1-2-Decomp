// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > ADX_DecodeSteFloat_f2.c */
/* From a matched decomp.me scratch (decomp.me/scratch/F2byP): F2byP.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

typedef signed char Sint8;
typedef short Sint16;
typedef int Sint32;

Sint32 ADX_DecodeSteFloatAsMono(Sint8 *ibuf, Sint32 nblk, Sint16 *obuf_l, Sint16 *dly_l, Sint16 *obuf_r, Sint16 *dly_r,
                                Sint16 k0, Sint16 k1);
Sint32 ADX_DecodeSteFloatAsSte(Sint8 *ibuf, Sint32 nblk, Sint16 *obuf_l, Sint16 *dly_l, Sint16 *obuf_r, Sint16 *dly_r,
                               Sint16 k0, Sint16 k1);

extern Sint32 adx_decode_output_mono_flag;

/* Decodes blocks of stereo ADX, mixed down to mono when the mono switch is on. */
// src: DECOMPME F2byP.c ADX_DecodeSteFloat
Sint32 ADX_DecodeSteFloat(Sint8 *ibuf, Sint32 nblk, Sint16 *obuf_l, Sint16 *dly_l, Sint16 *obuf_r, Sint16 *dly_r,
                          Sint16 k0, Sint16 k1)  {
    if (adx_decode_output_mono_flag == 0) {
        return ADX_DecodeSteFloatAsSte(ibuf, nblk, obuf_l, dly_l, obuf_r, dly_r, k0, k1);
    }
    return ADX_DecodeSteFloatAsMono(ibuf, nblk, obuf_l, dly_l, obuf_r, dly_r, k0, k1);
}
