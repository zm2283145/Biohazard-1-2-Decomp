// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > not identified > func_00BC0358_f2.c */
/* CRI M2V movie decoder hooks: the version text. */

extern char *(*mpvhook_fn_GetVersionStr)(void);

/* The version text of the M2V decoder; 0 when it is not installed. */
// src: PES6 src/overlays/https/func_00BC0358.c func_00BC0358
char *func_0014FF00(void) {
    if (mpvhook_fn_GetVersionStr) {
        return mpvhook_fn_GetVersionStr();
    }
    return 0;
}
