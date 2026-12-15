// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > R_time_import.c */
/* NETHTTP.BIN: two of RCOM's time functions that call an installed hook, 0 without one.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvhook.c. */

/* R_time_import's hook, under the CRI name the symbol list gives it */
extern int (*mpvhook_fn_IsDecodable)(void *data, unsigned int len, int format, void *timeObj);
extern int (*time_func)(void);

/* Sets a time object from data in the given format. Name: open-bn's r_time.c has the same code between
   R_time_set_cmp_func and R_time_get_import_func, where it lies here, and R_time_from_int passes it these four
   arguments. */
// src: DW4 src/cri/mpvhook.c mpvhook_IsDecodable
int R_time_import(void *data, unsigned int len, int format, void *timeObj) {
    if (mpvhook_fn_IsDecodable != 0) {
        return mpvhook_fn_IsDecodable(data, len, format, timeObj);
    }
    return 0;
}

// src: DW4 src/cri/mpvhook.c mpvhook_Create
int R_time(void) {
    if (time_func != 0) {
        return time_func();
    }
    return 0;
}
