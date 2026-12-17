// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > dnas > dnas2_api.c */
/* netdnas: the DNAS library's public calls: the requests, shut down, abort, status and proxy (File 2: netdnas too).
   The original compiled them apart from dnas2.c: with the state getters defined in the same file the branches after
   their calls come out differently. */

#include "dnas2.h"

#ifdef VERSION_F2
/* File 2's symbol lists name these routines D_<File 1 address>. */
#define func_006C9CE8 D_006C9CE8
#define func_0072A320 D_0072A320
#define func_0072B0C0 D_0072B0C0
#define func_0072B378 D_0072B378
#endif

DnasWork _sce_dnas2_symbol110 = {0};
extern DnasStatus D_00754830; /* _sce_dnas2_symbol110.unk10700 */

s32 _sce_dnas2_symbol20(void);
s32 _sce_dnas2_symbol19(void);
s32 _sce_dnas2_symbol22(void);
s32 _sce_dnas2_symbol12(void);
s32 sceNetGlueThreadTerminate(s32 id);
char *strncpy(char *dst, const char *src, u32 n);
s32 func_0072A320(void); /* match: the result is unused, but as void the first test uses another register */
s32 func_0072B0C0(void);
s32 func_0072B378(void);
s32 func_0072E218(void);
void func_006C9900(void);
void func_006C9CE8(s32 arg0);
u16 func_006C7B48(s32 arg0);

/* The checks every request starts with and the way it picks the connection mode. Both return from the caller.
   match: macros; as static inline functions the code differs.
   match: the requests write the context through `work` and read unk106B8 and unk106C8 from the context itself, which
   keeps its address in two registers as the original does. */
#define DNAS_CHECK_NET()                \
    ret = func_0072B0C0();              \
    if (ret > 0) {                      \
        ret = func_0072B378();          \
        if (ret < 0) {                  \
            return ret;                 \
        }                               \
        if (ret == 0) {                 \
            return -404;                \
        }                               \
    } else if (ret < 0) {               \
        return ret;                     \
    }

#define DNAS_SET_NET_MODE()                              \
    ret = func_0072B0C0();                               \
    if (ret > 0) {                                       \
        if (_sce_dnas2_symbol110.unk106B8 & 1) {         \
            work->unk10688_14 = 0;                       \
        } else {                                         \
            work->unk10688_14 = 2;                       \
        }                                                \
    } else if (ret == 0) {                               \
        work->unk10688_14 = 0;                           \
    } else {                                             \
        return ret;                                      \
    }

/* Asks the request thread for an install. */
s32 sceDNAS2AuthInstall(void) {
    DnasWork *work = &_sce_dnas2_symbol110;
    DnasStatus *status = &work->unk10700;
    s32 ret;

    if (D_0074412C == 0) {
        return -8;
    }
    DNAS_CHECK_NET();
    if (_sce_dnas2_symbol20() == 0) {
        return -3;
    }
    work->unk10688_11 = 2;
    work->unk10688_8 = 0;
    DNAS_SET_NET_MODE();
    work->unk106E0 = 1;
    WaitSema(_sce_dnas2_symbol110.unk106C8);
    status->unk0 = 3;
    status->unk8 = 1;
    SignalSema(_sce_dnas2_symbol110.unk106C8);
    _sce_dnas2_symbol22();
    return 0;
}

/* Asks for the download of the data the word at arg0 names (at most 0xFFFF). */
s32 sceDNAS2AuthDataDownload(u32 *arg0) {
    DnasWork *work = &_sce_dnas2_symbol110;
    DnasStatus *status = &work->unk10700;
    s32 ret;

    if (D_0074412C == 0) {
        return -8;
    }
    DNAS_CHECK_NET();
    if (_sce_dnas2_symbol20() == 0) {
        return -3;
    }
    if (*arg0 > 0xFFFF) {
        return -4;
    }
    work->unk10688_11 = 4;
    work->unk10690 = arg0;
    work->unk10688_8 = 2;
    DNAS_SET_NET_MODE();
    work->unk106E0 = 1;
    WaitSema(_sce_dnas2_symbol110.unk106C8);
    status->unk0 = 4;
    status->unk8 = 1;
    SignalSema(_sce_dnas2_symbol110.unk106C8);
    _sce_dnas2_symbol22();
    _sce_dnas2_symbol12();
    return 0;
}

/* The same, also taken while the thread waits in the middle of a request. */
s32 sceDNAS2AuthDataDownload2(u32 *arg0, s32 arg1) {
    DnasWork *work = &_sce_dnas2_symbol110;
    DnasStatus *status = &work->unk10700;
    s32 ret;

    if (D_0074412C == 0) {
        return -8;
    }
    DNAS_CHECK_NET();
    if (_sce_dnas2_symbol20() > 0) {
        if (*arg0 > 0xFFFF) {
            return -4;
        }
        work->unk10688_11 = 4;
        work->unk10690 = arg0;
        work->unk10688_8 = 2;
        DNAS_SET_NET_MODE();
        work->unk106E0 = arg1;
        WaitSema(_sce_dnas2_symbol110.unk106C8);
        status->unk0 = 4;
        status->unk8 = 1;
        SignalSema(_sce_dnas2_symbol110.unk106C8);
        _sce_dnas2_symbol22();
        _sce_dnas2_symbol12();
    } else if (_sce_dnas2_symbol19() > 0) {
        if (*arg0 > 0xFFFF) {
            return -4;
        }
        work->unk10688_8 = 2;
        work->unk10690 = arg0;
        work->unk106E0 = arg1;
        WaitSema(_sce_dnas2_symbol110.unk106C8);
        status->unk0 = 4;
        status->unk8 = 3;
        SignalSema(_sce_dnas2_symbol110.unk106C8);
        _sce_dnas2_symbol12();
    } else {
        return -3;
    }
    return 0;
}

/* Asks for request 9 on `arg0`. */
s32 func_006C1F38(s32 arg0) {
    DnasWork *work = &_sce_dnas2_symbol110;
    DnasStatus *status = &work->unk10700;
    s32 ret;

    if (D_0074412C == 0) {
        return -8;
    }
    DNAS_CHECK_NET();
    if (_sce_dnas2_symbol20() == 0) {
        return -3;
    }
    work->unk10688_11 = 1;
    work->unk10694 = arg0;
    work->unk10688_8 = 0;
    DNAS_SET_NET_MODE();
    work->unk106E0 = 1;
    WaitSema(_sce_dnas2_symbol110.unk106C8);
    status->unk0 = 9;
    status->unk8 = 1;
    SignalSema(_sce_dnas2_symbol110.unk106C8);
    _sce_dnas2_symbol22();
    _sce_dnas2_symbol12();
    return 0;
}

/* Ends the request thread, deletes the semaphores and overwrites the context with random bytes. */
s32 sceDNAS2Shutdown(void) {
    u8 *p;
    u32 i;
    s32 ret;

    func_0072A320();
    if (D_0074412C != 0) {
        if (_sce_dnas2_symbol110.unk106F0 <= 0) {
            WaitSema(_sce_dnas2_symbol110.unk106D4);
            SignalSema(_sce_dnas2_symbol110.unk106D4);
            if (_sce_dnas2_symbol20() == 0) {
                return -3;
            }
            _sce_dnas2_symbol110.unk106F0 = 1;
            if (_sce_dnas2_symbol20() > 0) {
                _sce_dnas2_symbol22();
            } else if (_sce_dnas2_symbol19() > 0) {
                _sce_dnas2_symbol12();
            }
            WaitSema(_sce_dnas2_symbol110.unk106CC);
            if (_sce_dnas2_symbol110.unk410 != 0) {
                TerminateThread(_sce_dnas2_symbol110.unk41C);
                sceNetGlueThreadTerminate(_sce_dnas2_symbol110.unk41C);
                DeleteThread(_sce_dnas2_symbol110.unk41C);
                if (_sce_dnas2_symbol110.unk106D8 > 0) {
                    DeleteSema(_sce_dnas2_symbol110.unk106D8);
                }
            }
            TerminateThread(_sce_dnas2_symbol110.unk418);
            DeleteThread(_sce_dnas2_symbol110.unk418);
            ret = DeleteSema(_sce_dnas2_symbol110.unk106BC);
            if (ret != _sce_dnas2_symbol110.unk106BC) {
                return ret;
            }
            ret = DeleteSema(_sce_dnas2_symbol110.unk106C0);
            if (ret != _sce_dnas2_symbol110.unk106C0) {
                return ret;
            }
            ret = DeleteSema(_sce_dnas2_symbol110.unk106C4);
            if (ret != _sce_dnas2_symbol110.unk106C4) {
                return ret;
            }
            ret = DeleteSema(_sce_dnas2_symbol110.unk106C8);
            if (ret != _sce_dnas2_symbol110.unk106C8) {
                return ret;
            }
            ret = DeleteSema(_sce_dnas2_symbol110.unk106CC);
            if (ret != _sce_dnas2_symbol110.unk106CC) {
                return ret;
            }
            ret = DeleteSema(_sce_dnas2_symbol110.unk106D0);
            if (ret != _sce_dnas2_symbol110.unk106D0) {
                return ret;
            }
            ret = DeleteSema(_sce_dnas2_symbol110.unk106D4);
            if (ret != _sce_dnas2_symbol110.unk106D4) {
                return ret;
            }
            if (_sce_dnas2_symbol110.unk420 != 0) {
                func_006C9CE8(_sce_dnas2_symbol110.unk420);
            }
            p = (u8 *)&_sce_dnas2_symbol110;
            for (i = 0; i < sizeof(DnasWork); i++) {
                p[i] = DNAS_RANDOM_BYTE();
            }
            func_006C9900();
            D_0074412C = 0;
        }
    }
    return 0;
}

/* Asks the running request to stop. */
s32 sceDNAS2Abort(void) {
    DnasThreadParam info;
    s32 ret;

    if (D_0074412C == 0) {
        return -8;
    }
    if (_sce_dnas2_symbol20() > 0 || _sce_dnas2_symbol19() > 0) {
        ret = ReferThreadStatus(_sce_dnas2_symbol110.unk418, &info);
        if (ret < 0) {
            return ret;
        }
        if (info.status != 2) {
            return -6;
        }
        WaitSema(_sce_dnas2_symbol110.unk106C8);
        _sce_dnas2_symbol110.unk106F4 = 1;
        SignalSema(_sce_dnas2_symbol110.unk106C8);
    } else {
        WaitSema(_sce_dnas2_symbol110.unk106C8);
        _sce_dnas2_symbol110.unk106F4 = 1;
        SignalSema(_sce_dnas2_symbol110.unk106C8);
        if (PollSema(_sce_dnas2_symbol110.unk106D0) >= 0) {
            if (_sce_dnas2_symbol110.unk10728() < 0) {
                return -6;
            }
        }
    }
    return 0;
}

/* Copies the status record out, leaving the caller's unkC alone. */
s32 sceDNAS2GetStatus(DnasStatus *status) {
    /* match: read in the declaration, and the source through a pointer set after the test */
    s32 unkC = status->unkC;
    u32 i;
    u8 *src;

    if (D_0074412C == 0) {
        return -8;
    }
    src = (u8 *)&D_00754830;
    for (i = 0; i < 0x10; i++) {
        ((u8 *)status)[i] = src[i];
    }
    status->unkC = unkC;
    return 0;
}

/* Sets or clears the proxy. */
s32 sceDNAS2SetProxy(s32 mode, const char *host, u16 port) {
    if (D_0074412C == 0) {
        return -8;
    }
    if (mode == 1) {
        strncpy(_sce_dnas2_symbol110.unk204, host, 0x200);
        _sce_dnas2_symbol110.unk408 = port;
        if (_sce_dnas2_symbol110.unk204[0x1FF] != 0) {
            return -5;
        }
        _sce_dnas2_symbol110.unk404 = mode;
    } else {
        _sce_dnas2_symbol110.unk404 = 0;
    }
    return 0;
}

/* Copies the proxy settings out. */
s32 sceDNAS2GetProxy(s32 *mode, char *host, u32 size, u16 *port) {
    if (D_0074412C == 0) {
        return -8;
    }
    if (_sce_dnas2_symbol110.unk404 != 0) {
        *mode = _sce_dnas2_symbol110.unk404;
        strncpy(host, _sce_dnas2_symbol110.unk204, size);
        *port = _sce_dnas2_symbol110.unk408;
    } else {
        *mode = 0;
    }
    return 0;
}

/* Asks for the check of recorded data. */
s32 sceDNAS2AuthRecordData(s32 arg0) {
    DnasWork *work = &_sce_dnas2_symbol110;
    DnasStatus *status = &work->unk10700;
    s32 ret;

    if (D_0074412C == 0) {
        return -8;
    }
    DNAS_CHECK_NET();
    if (_sce_dnas2_symbol20() == 0) {
        return -3;
    }
    work->unk1068C = arg0;
    work->unk10688_11 = 5;
    work->unk10688_8 = 0;
    DNAS_SET_NET_MODE();
    work->unk106E0 = 1;
    WaitSema(_sce_dnas2_symbol110.unk106C8);
    status->unk0 = 3;
    status->unk8 = 1;
    SignalSema(_sce_dnas2_symbol110.unk106C8);
    _sce_dnas2_symbol22();
    _sce_dnas2_symbol12();
    return 0;
}

/* Asks for the check made before going on line. */
s32 sceDNAS2AuthNetStart(void) {
    DnasWork *work = &_sce_dnas2_symbol110;
    DnasStatus *status = &work->unk10700;
    s32 ret;

    if (D_0074412C == 0) {
        return -8;
    }
    DNAS_CHECK_NET();
    if (_sce_dnas2_symbol20() == 0) {
        return -3;
    }
    work->unk10688_11 = 3;
    work->unk10688_8 = 0;
    DNAS_SET_NET_MODE();
    work->unk106E0 = 1;
    WaitSema(_sce_dnas2_symbol110.unk106C8);
    status->unk0 = 11;
    status->unk8 = 1;
    SignalSema(_sce_dnas2_symbol110.unk106C8);
    _sce_dnas2_symbol22();
    return 0;
}

/* Writes the two halves func_006C7B48 gives for 2 and 5; returns their size. */
s32 func_006C29C8(u16 *out) {
    out[0] = func_006C7B48(2);
    out[1] = func_006C7B48(5);
    return 4;
}
