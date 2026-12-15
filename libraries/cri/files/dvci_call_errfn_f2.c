// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > files > dvci_call_errfn_f2.c */
/* CRI DVCI disc files: reporting an error.
   From a matched decomp.me scratch (decomp.me/scratch/zbeIC). */
#define NULL 0

typedef char Char8;

extern void (*dvg_ci_err_func)(void*, const Char8*, void*);
extern void* dvg_ci_err_obj;

/* Passes an error message and the file it is about to the registered error function, when there is one. */
// src: DECOMPME zbeIC.c dvci_call_errfn
void dvci_call_errfn(void* obj, const Char8* msg) {
    if (dvg_ci_err_func != NULL) {
        dvg_ci_err_func(dvg_ci_err_obj, msg, obj);
    }
}
