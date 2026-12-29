// cc: ee-gcc2.96 -O2 -G0
/* US AND PAL ONLY | libraries > open source > newlib > signal_reg.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission):
   src/lib/libc/libc_128658.c and src/lib/libc/libc_13.c.
   Newlib signal and process helpers linked into the US and PAL File 2 main executables. */

#define D_00489738 _impure_ptr
#define D_0058805C errno
#define Libc_Kill kill
#define Libc_Getpid getpid

typedef void (*_sig_func_ptr)(int);

struct _reent_sig {
    int _errno;
    char p[0x1D0];
    _sig_func_ptr *_sig_func;
};

extern char D_00489738[];
extern int D_0058805C;
extern int Libc_Kill(int pid, int sig);
extern int Libc_Getpid(void);
extern void *_malloc_r(void *ptr, unsigned int size);

int _getpid_r(void);
int _kill_r(int a0, int a1, int a2);

/* Allocates and clears the 32-entry signal handler table in ptr. */
// src: SYPHON src/lib/libc/libc_128658.c Newlib_InitSignalR
int _init_signal_r(struct _reent_sig *ptr) {
    int i;

    if (ptr->_sig_func == 0) {
        ptr->_sig_func = (_sig_func_ptr *)_malloc_r(ptr, sizeof(_sig_func_ptr) * 32);
        if (ptr->_sig_func == 0) {
            return -1;
        }
        for (i = 0; i < 32; i++) {
            ptr->_sig_func[i] = (_sig_func_ptr)0;
        }
    }
    return 0;
}

/* Installs func as the handler for signal sig in ptr and returns the previous handler. */
// src: SYPHON src/lib/libc/libc_128658.c Newlib_SignalR
_sig_func_ptr _signal_r(struct _reent_sig *ptr, int sig, _sig_func_ptr func) {
    _sig_func_ptr old;

    if (sig < 0 || sig >= 32) {
        ptr->_errno = 0x16;
        return (_sig_func_ptr)-1;
    }
    if (ptr->_sig_func == 0 && _init_signal_r(ptr) != 0) {
        return (_sig_func_ptr)-1;
    }
    old = ptr->_sig_func[sig];
    ptr->_sig_func[sig] = func;
    return old;
}

/* Sends signal sig to the current process using ptr's signal table. */
// src: SYPHON src/lib/libc/libc_128658.c Newlib_RaiseR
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
        return _kill_r((int)ptr, _getpid_r(), sig);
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

/* Dispatches signal sig through ptr's signal table. */
// src: SYPHON src/lib/libc/libc_13.c Newlib_SigtrampR
int __sigtramp_r(struct _reent_sig *ptr, int sig) {
    _sig_func_ptr func;

    if (sig < 0 || sig >= 32) {
        return -1;
    }
    if (ptr->_sig_func == 0 && _init_signal_r(ptr) != 0) {
        return -1;
    }
    func = ptr->_sig_func[sig];
    if (func == (_sig_func_ptr)0) {
        return 1;
    } else if (func == (_sig_func_ptr)-1) {
        return 2;
    } else if (func == (_sig_func_ptr)1) {
        return 3;
    } else {
        ptr->_sig_func[sig] = (_sig_func_ptr)0;
        func(sig);
        return 0;
    }
}

/* Sends signal a0 using the global _impure_ptr state. */
// src: SYPHON src/lib/libc/libc_13.c Libc_Raise
int raise(int a0) {
    int tmp0 = *(int *)D_00489738;

    return _raise_r((struct _reent_sig *)tmp0, a0);
}

/* Installs handler a1 for signal a0 using the global _impure_ptr state. */
// src: SYPHON src/lib/libc/libc_13.c Libc_Signal
_sig_func_ptr signal(int a0, _sig_func_ptr a1) {
    int tmp0 = *(int *)D_00489738;

    return _signal_r((struct _reent_sig *)tmp0, a0, a1);
}

/* Allocates the signal handler table for the global _impure_ptr state. */
// src: SYPHON src/lib/libc/libc_13.c Newlib_InitSignal
int _init_signal(void) {
    int tmp0 = *(int *)D_00489738;

    return _init_signal_r((struct _reent_sig *)tmp0);
}

/* Dispatches signal a0 using the global _impure_ptr state. */
// src: SYPHON src/lib/libc/libc_13.c Newlib_Sigtramp
int __sigtramp(int a0) {
    int tmp0 = *(int *)D_00489738;

    return __sigtramp_r((struct _reent_sig *)tmp0, a0);
}

/* Calls kill(a1, a2) and records errno in a0 on failure. */
// src: SYPHON src/lib/libc/libc_13.c Newlib_KillR
int _kill_r(int a0, int a1, int a2) {
    int s0, s1, v0, v1;

    s0 = a0;
    s1 = (int)&D_0058805C;
    a0 = a1;
    a1 = a2;
    *(int *)(char *)s1 = 0;
    v0 = Libc_Kill(a0, a1);
    v1 = v0;
    a0 = -1;
    if (v1 != a0) {
        goto done;
    }
    v1 = *(int *)(char *)s1;
    if (v1 != 0) {
        *(int *)(char *)s0 = v1;
    }
done:
    return v0;
}

/* Returns the current process ID via getpid(). */
// src: SYPHON src/lib/libc/libc_13.c Newlib_GetpidR
int _getpid_r(void) {
    return Libc_Getpid();
}
