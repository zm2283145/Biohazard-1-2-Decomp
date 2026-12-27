// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxerrs.c */
/* CRI ADXERR: the error reports of the ADX libraries.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxerrs.c. */
#include "cri/string_2.h"
#include "cri/svm.h"
#include "cri/adxerrs.h"

void *adxerr_obj = 0;
char adxerr_msg[256] = {0};
extern char adxerr_digits[32];
extern char D_0021B8A8[];

AdxErrFunc adxerr_func = 0;

/* Clears the message and the error function. */
// src: DW4 src/cri/adxerrs.c ADXERR_Init
void ADXERR_Init(void) {
    memset(adxerr_msg, 0, 0x100);
    adxerr_func = 0;
    adxerr_obj = 0;
}

/* Clears the message and the error function. */
// src: DW4 src/cri/adxerrs.c ADXERR_Finish
void ADXERR_Finish(void) {
    memset(adxerr_msg, 0, 0x100);
    adxerr_func = 0;
    adxerr_obj = 0;
}

/* Registers the function errors go to, for the server manager (SVM) as well. */
// src: DW4 src/cri/adxerrs.c ADXERR_EntryErrFunc
void ADXERR_EntryErrFunc(AdxErrFunc func, void *obj) {
    adxerr_func = func;
    adxerr_obj = obj;
    SVM_SetCbErr(func, obj);
}

/* Reports an error: to the registered function and to the server manager. */
// src: DW4 src/cri/adxerrs.c ADXERR_CallErrFunc1
void ADXERR_CallErrFunc1(const char *msg) {
    strncpy(adxerr_msg, msg, 0xFF);
    if (adxerr_func != 0) {
        adxerr_func(adxerr_obj, adxerr_msg);
    }
    SVM_CallErr(adxerr_msg);
}

/* Reports an error made of two texts, one after the other. */
// src: DW4 src/cri/adxerrs.c ADXERR_CallErrFunc2
void ADXERR_CallErrFunc2(const char *code, const char *msg) {
    strncpy(adxerr_msg, code, 0xFF);
    strncat(adxerr_msg, msg, 0xFF);
    if (adxerr_func != 0) {
        adxerr_func(adxerr_obj, adxerr_msg);
    }
    SVM_CallErr(adxerr_msg);
}

/* Meant to write value in decimal to dst. */
// src: DW4 src/cri/adxerrs.c ADXERR_ItoA
void ADXERR_ItoA(int value, char *dst, int size) {
    int i;
    int len;

    /* @bug: the digits go into dst, as values 0 to 9, but the text is copied from adxerr_digits, which nothing fills:
       dst ends up empty. */
    for (i = 0; i < 32; i++) {
        dst[i] = value % 10;
        value /= 10;
        if (value == 0) {
            dst[i] = 0;
            break;
        }
    }
    len = strlen(adxerr_digits);
    if (len >= size - 1) {
        len = size - 1;
    }
    for (i = 0; i < len; i++) {
        dst[i] = adxerr_digits[len - 1 - i];
    }
    dst[i] = 0;
}

/* Meant to write two numbers with a space between them. */
// src: DW4 src/cri/adxerrs.c ADXERR_ItoA2
void ADXERR_ItoA2(int value, int extra, char *text, int size) {
    ADXERR_ItoA(value, text, size);
    strncat(text, D_0021B8A8 /* " " */, (size - strlen(text)) - 1);
    /* @bug: the room for the second number is counted from 4, not from size. */
    ADXERR_ItoA(extra, text + strlen(text), 4 - strlen(text));
}
