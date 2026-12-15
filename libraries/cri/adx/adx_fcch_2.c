// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adx_fcch_2.c */
/* CRI: SJERR_CallErr passes both arguments on to SVM. */

void SVM_CallErr1(void *a, int b);

void SJERR_CallErr(void *a, int b) {
    SVM_CallErr1(a, b);
}
