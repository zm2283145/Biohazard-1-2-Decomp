// cc: ee-gcc2.96 -O2 -G0 -fno-builtin
/* The signal functions of newlib, Red Hat's C library: signal/signal.c, with the two small functions it calls. The
   Japanese games do not have them. The US and PAL games do, because their network library ends the program with abort. */

typedef void (*SignalHandler)(int signal);

#define NULL 0
#define NSIG 32
#define EINVAL 22
#define SIGABRT 6
#define SIG_DFL ((SignalHandler)0)
#define SIG_IGN ((SignalHandler)1)
#define SIG_ERR ((SignalHandler)-1)

/* The part of newlib's record of a thread that these functions use. */
struct _reent {
    int _errno;
    int unused[116];
    SignalHandler *_sig_func;   /* +0x1D4 */
};

extern struct _reent *_impure_ptr;
extern int errno;

void *_malloc_r(struct _reent *ptr, unsigned int size);
int kill(int pid, int signal);
int getpid(void);
void _exit(int status) __attribute__((noreturn));
int _kill_r(struct _reent *ptr, int pid, int signal);
int _getpid_r(struct _reent *ptr);
int raise(int signal);

void abort(void) {
    while (1) {
        raise(SIGABRT);
        _exit(1);
    }
}

int _init_signal_r(struct _reent *ptr) {
    int i;

    if (ptr->_sig_func == NULL) {
        ptr->_sig_func = (SignalHandler *)_malloc_r(ptr, sizeof(SignalHandler) * NSIG);
        if (ptr->_sig_func == NULL) {
            return -1;
        }
        for (i = 0; i < NSIG; i++) {
            ptr->_sig_func[i] = SIG_DFL;
        }
    }
    return 0;
}

SignalHandler _signal_r(struct _reent *ptr, int signal, SignalHandler handler) {
    SignalHandler old;

    if (signal < 0 || signal >= NSIG) {
        ptr->_errno = EINVAL;
        return SIG_ERR;
    }
    if (ptr->_sig_func == NULL && _init_signal_r(ptr) != 0) {
        return SIG_ERR;
    }
    old = ptr->_sig_func[signal];
    ptr->_sig_func[signal] = handler;
    return old;
}

int _raise_r(struct _reent *ptr, int signal) {
    SignalHandler handler;

    if (signal < 0 || signal >= NSIG) {
        ptr->_errno = EINVAL;
        return -1;
    }
    if (ptr->_sig_func == NULL && _init_signal_r(ptr) != 0) {
        return -1;
    }
    handler = ptr->_sig_func[signal];
    if (handler == SIG_DFL) {
        return _kill_r(ptr, _getpid_r(ptr), signal);
    } else if (handler == SIG_IGN) {
        return 0;
    } else if (handler == SIG_ERR) {
        ptr->_errno = EINVAL;
        return 1;
    } else {
        ptr->_sig_func[signal] = SIG_DFL;
        handler(signal);
        return 0;
    }
}

int __sigtramp_r(struct _reent *ptr, int signal) {
    SignalHandler handler;

    if (signal < 0 || signal >= NSIG) {
        return -1;
    }
    if (ptr->_sig_func == NULL && _init_signal_r(ptr) != 0) {
        return -1;
    }
    handler = ptr->_sig_func[signal];
    if (handler == SIG_DFL) {
        return 1;
    } else if (handler == SIG_ERR) {
        return 2;
    } else if (handler == SIG_IGN) {
        return 3;
    } else {
        ptr->_sig_func[signal] = SIG_DFL;
        handler(signal);
        return 0;
    }
}

int raise(int signal) {
    return _raise_r(_impure_ptr, signal);
}

SignalHandler signal(int signal, SignalHandler handler) {
    return _signal_r(_impure_ptr, signal, handler);
}

int _init_signal(void) {
    return _init_signal_r(_impure_ptr);
}

int __sigtramp(int signal) {
    return __sigtramp_r(_impure_ptr, signal);
}

int _kill_r(struct _reent *ptr, int pid, int signal) {
    int result;

    errno = 0;
    if ((result = kill(pid, signal)) == -1 && errno != 0) {
        ptr->_errno = errno;
    }
    return result;
}

int _getpid_r(struct _reent *ptr) {
    return getpid();
}
