// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_adxf_wait_1ms.c */
/* CRI ADXF: a short wait.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c. */

/* Counts to 50,000, for a wait of 1 ms going by its name. */
// src: DW4 src/cri/adxf.c adxf_wait_1ms
void adxf_wait_1ms(void) {
    int i;
    for (i = 0; i < 50000; i++) {
    }
}
