// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adx_xpnd_f2.c */
/* CRI ADX expander (ADXPD): starting the library.
   From fzero-gx-decomp (CC0): src/dol/adx/adx_xpnd.c. */
#define ADXPD_Init initialize_sixteen_ADX_predictor_context_pool_candidate

typedef struct AdxXpndParams {
    int channel_count;
    const signed char *input;
    int num_blocks;
    short *output_left;
    short *output_right;
} AdxXpndParams;

typedef struct AdxXpnd {
    int used;
    int index;
    int mode;
    int status;
    int num_decoded_blocks;
    AdxXpndParams params;
    short delay[2][2];
    short coefficients[2];
    short random_state;
    short random_multiplier;
    short random_increment;
    short reserved;
} AdxXpnd;

extern AdxXpnd adxpd_obj[16];

extern void *memset(void *destination, int value, unsigned long size);

/* Starts the expander: clears its 16 handles. */
// src: FZERO src/dol/adx/adx_xpnd.c fn_8004E4AC
void ADXPD_Init(void) {
    memset(adxpd_obj, 0, sizeof(adxpd_obj));
}
