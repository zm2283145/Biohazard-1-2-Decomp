// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfx_cnv_f2.c */
/* CRI Sofdec effects: turning a movie frame into Z values.
   From fzero-gx-decomp (CC0): src/rel/movie_module/sfx_cnv.c. */

typedef struct SfxHn SfxHn;
typedef struct SfxFrame SfxFrame;

void sfxcnv_CnvFrmZcmn(SfxHn *sfx, SfxFrame *frame, int bits, void *out);

/* Writes a movie frame as 32-bit Z values. */
// src: FZERO src/rel/movie_module/sfx_cnv.c fn_12_D38
void SFX_CnvFrmZ32(SfxHn *sfx, SfxFrame *frame, void *out) {
    sfxcnv_CnvFrmZcmn(sfx, frame, 32, out);
}

/* Writes a movie frame as 16-bit Z values. */
// src: FZERO src/rel/movie_module/sfx_cnv.c fn_12_D60
void SFX_CnvFrmZ16(SfxHn *sfx, SfxFrame *frame, void *out) {
    sfxcnv_CnvFrmZcmn(sfx, frame, 16, out);
}
