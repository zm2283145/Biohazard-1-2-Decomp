// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 1 ONLY | libraries > cri > adx > adxenc_0_ADXKEY_CallErrFunc_f1.c */
/* CRI ADX keys: calling the error function.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c. */
#define ADXKEY_CallErrFunc invoke_registered_adxb_diagnostic_callback_with_cookie_and_input
#define adxkey_err_func D_001EDEC0
#define adxkey_err_obj D_001EDEC4

extern void (*adxkey_err_func)(void *obj, const char *msg);
extern void *adxkey_err_obj;

/* Passes msg to the registered error function, when there is one. */
// src: DW4 src/cri/adxenc.c ADXKEY_CallErrFunc
int ADXKEY_CallErrFunc(const char *msg) {
    if (adxkey_err_func != 0) {
        adxkey_err_func(adxkey_err_obj, msg);
    }
    return 0;
}

unsigned int __tbl_D_001EDEC0_f1_0[2] __asm__("D_001EDEC0") __attribute__((section(".data.D_001EDEC0"))) = {
    0x00000000U, 0x00000000U,
};
