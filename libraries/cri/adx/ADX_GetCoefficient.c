// cc: ee-gcc2.96 -O2 -G0 -g2
/* BOTH GAMES | libraries > cri > adx > ADX_GetCoefficient.c */
/* CRI ADX: the prediction coefficients of the decoder.
   From a matched decomp.me scratch (decomp.me/scratch/80FgB). */

/* sqrtf stays gcc's built-in here: sqrt.s, then a call of the library's sqrtf when that gives a NaN. */
float sqrtf(float arg);
float cosf(float arg);

#define PI 3.14159265f
#define PI_2 (PI * 2)

/* Works out the two prediction coefficients, as 4.12 fixed point, from the high-pass frequency and the sample rate. */
// src: DECOMPME 80FgB.c ADX_GetCoefficient
void ADX_GetCoefficient(int highpass_frequency, int sample_rate, short *coef1_ptr, short *coef2_ptr) {
    float f21, f20;
    float r;

    f21 = sqrtf(2) - cosf((PI_2 * highpass_frequency) / sample_rate);
    f20 = sqrtf(2) - 1.0f;

    r = (f21 - sqrtf((f21 + f20) * (f21 - f20))) / f20;

    *coef1_ptr = 2 * r * 4096; /* Q12(2r) */
    *coef2_ptr = -r * r * 4096; /* Q12(-r^2) */
}
