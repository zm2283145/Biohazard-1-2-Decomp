// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libscf > sceScfGetGMTfromRTC.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with
   the author's permission): src/main/func_00326720.c. */

extern void AdjustTime(int, int);

/* The real-time clock reading as Greenwich time: AdjustTime moves it back by Japan's 540 minutes. */
// src: SYPHON src/main/func_00326720.c sceScfGetGMTfromRTC
void sceScfGetGMTfromRTC(int a0) {
    AdjustTime(a0, -540);
}
