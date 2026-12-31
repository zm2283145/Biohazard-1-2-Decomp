// cc: ee-gcc2.96 -O2 -G0
/* US AND PAL ONLY | regional > library > newlib_raise_reg.c */
/* Newlib's _raise_r and raise as linked into the US and PAL main executables (where _getpid_r takes the reentrancy
   record in $a0). From Red Hat newlib signal/signal.c and Syphon Filter's decomp (syphon-filter-decomp, used with
   the author's permission): src/lib/libc/libc_128658.c and src/lib/libc/libc_13.c. */

typedef void (*_sig_func_ptr)(int);

struct _reent_sig {
    int _errno;
    char p[0x1D0];
    _sig_func_ptr *_sig_func;
};

extern char _impure_ptr[];
extern int _init_signal_r(struct _reent_sig *ptr);
extern int _getpid_r(struct _reent_sig *ptr);
extern int _kill_r(struct _reent_sig *ptr, int pid, int sig);

/* Sends signal sig to the current process using ptr's signal table. */
int _raise_r(struct _reent_sig *ptr, int sig) {
    _sig_func_ptr func;

    if (sig < 0 || sig >= 32) {
        ptr->_errno = 0x16;
        return -1;
    }
    if (ptr->_sig_func == 0 && _init_signal_r(ptr) != 0) {
        return -1;
    }
    func = ptr->_sig_func[sig];
    if (func == (_sig_func_ptr)0) {
        return _kill_r(ptr, _getpid_r(ptr), sig);
    } else if (func == (_sig_func_ptr)1) {
        return 0;
    } else if (func == (_sig_func_ptr)-1) {
        ptr->_errno = 0x16;
        return 1;
    } else {
        ptr->_sig_func[sig] = (_sig_func_ptr)0;
        func(sig);
        return 0;
    }
}

/* Sends signal sig using the global _impure_ptr state. */
int raise(int sig) {
    int tmp0 = *(int *)_impure_ptr;

    return _raise_r((struct _reent_sig *)tmp0, sig);
}
