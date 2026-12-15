// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > obj_00189E30.gcc.c */
/* NETHTTP.BIN: SSL-C's sk_pop_free: empties a stack and frees it.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00189E30.gcc.c. */

void sk_clear();
void sk_free();

// src: DMC3 src/lib/cri/misc/obj_00189E30.gcc.c func_00189F48
void sk_pop_free(int stack) {
    sk_clear(); /* match: the stack passes through */
    sk_free(stack);
}
