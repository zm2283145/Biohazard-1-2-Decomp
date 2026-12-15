// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > adxenc_0_ADXKEY_EntryErrFunc_f1.c */
/* CRI ADX keys: registering the error function.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c. */
#define ADXKEY_EntryErrFunc register_adxb_diagnostic_callback_and_cookie_pair
#define adxkey_err_func D_001EDEC0
#define adxkey_err_obj D_001EDEC4

extern void (*adxkey_err_func)(void *obj, const char *msg);
extern void *adxkey_err_obj;

/* Registers the function that gets the error messages, and the object it is called with. */
// src: DW4 src/cri/adxenc.c ADXKEY_EntryErrFunc
int ADXKEY_EntryErrFunc(void (*func)(void *obj, const char *msg), void *obj) {
    adxkey_err_func = func;
    adxkey_err_obj = obj;
    return 0;
}
