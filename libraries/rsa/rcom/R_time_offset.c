// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > rcom > R_time_offset.c */
/* NETHTTP.BIN: RCOM's R_time_offset: calls the installed hook, 0 without one.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvhook.c. */

extern int (*D_007186B8)(void);

int (*D_007186B8)(void) = 0;

// src: DW4 src/cri/mpvhook.c mpvhook_Create
int R_time_offset(void) {
    if (D_007186B8 != 0) {
        return D_007186B8();
    }
    return 0;
}
