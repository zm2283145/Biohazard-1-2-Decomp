// cc: ee-gcc2.96 -O2 -G0 -fno-optimize-sibling-calls
/* FILE 2 ONLY | libraries > sony > dnas > donor_netdnas_f2.c */
/* netdnas, File 2 only: two wrappers that nothing in the overlay's code calls directly. Each passes its arguments to one DNAS step and returns that step's result. */

int func_006B3250(int a0);
int func_006B3338(int a0, int a1);

int func_006B4CB8(int a0) {
    return func_006B3250(a0);
}

int func_006B4CD8(int a0, int a1) {
    return func_006B3338(a0, a1);
}
