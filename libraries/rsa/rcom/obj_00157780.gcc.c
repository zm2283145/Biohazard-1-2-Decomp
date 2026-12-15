// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > obj_00157780.gcc.c */
/* NETHTTP.BIN: RCOM's time hooks: sets the clock function, and frees a time object.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_00157780.gcc.c. */

extern int (*time_func)();

void R_free();

// src: DMC3 src/lib/cri/cvfs/obj_00157780.gcc.c func_001578F8
void R_time_set_func(int (*cb)()) {
    time_func = cb;
}

// src: DMC3 src/lib/cri/cvfs/obj_00157780.gcc.c func_00157A18
void R_time_free() {
    R_free(); /* match: the object passes through */
}
