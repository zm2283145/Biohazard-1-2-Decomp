// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_iirflt_put_sig.c */
/* CRI ADX encoder: a step of the decoding filter.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c. */

typedef struct IirFilt {
    signed char used;   /* 0x00 */
    char rsv1;          /* 0x01 */
    short rsv2;         /* 0x02 */
    short k0;           /* 0x04 */
    short k1;           /* 0x06 */
    short d0;           /* 0x08 */
    short d1;           /* 0x0a */
} IirFilt;

/* Decodes one sample: adds the prediction from the last two to input, limits it to 16 bits and keeps it as the
   newest. Without a filter, gives input back. */
// src: DW4 src/cri/adxenc.c iirflt_put_sig
short iirflt_put_sig(IirFilt *state, short input) {
    int value;
    short output;

    if (state != 0) {
        value = ((state->k0 * state->d0 + state->k1 * state->d1) >> 12) + input;
        if (value < 32767) {
            output = value < -32768 ? -32768 : value;
        } else {
            output = 32767;
        }
        state->d1 = state->d0;
        state->d0 = output;
        return output;
    }
    return input;
}
