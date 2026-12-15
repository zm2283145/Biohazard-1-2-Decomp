// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > system > svm_2_SVM_ItoA.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/svm.c.
   The function below compiles to the same bytes as Outbreak's. */

#define svm_itoa_work D_00246D00

#include "cri/string_2.h"
#include "cri/svm.h"
#include "libc/newlib_stdio.h"

#define SVM_ITOA_DIGITS 32
extern char svm_itoa_work[SVM_ITOA_DIGITS];

// src: DW4 src/cri/svm.c SVM_ItoA
/* Writes value in decimal, at most size - 1 characters. The digit loop stores the digit values into buf
 * itself, and the text copied out reversed is whatever svm_itoa_work holds. */
void SVM_ItoA(long value, char *buf, long size)
{
    long i;
    long len;

    for (i = 0; i < SVM_ITOA_DIGITS; i++) {
        buf[i] = value % 10;
        value /= 10;
        if (value == 0) {
            buf[i] = 0;
            break;
        }
    }
    len = strlen(svm_itoa_work);
    if (len >= size - 1) {
        len = size - 1;
    }
    for (i = 0; i < len; i++) {
        buf[i] = svm_itoa_work[len - 1 - i];
    }
    buf[i] = 0;
}
