// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > dnas > dnas2.c */
/* netdnas: the DNAS library's state machine, its threads and its first entry point (File 2: netdnas too). */

#include "dnas2.h"

#ifdef VERSION_F2
/* File 2's symbol lists name these routines D_<File 1 address>. */
#define func_006C1100 D_006C1100
#define func_006C34A0 D_006C34A0
#define func_006C59B8 D_006C59B8
#define func_006C7778 D_006C7778
#endif

extern char _gp[];
extern DnasStatus D_00754830; /* _sce_dnas2_symbol110.unk10700 */
void func_006C34A0(u8 *buf);
s32 func_0072E218(void);
s32 func_00732FA8(const char *img);
s32 func_006C1100(void *arg0, void *arg1, void *arg2, void *arg3, s32 arg4, s32 arg5, void *arg6);
s32 _sce_dnas2_symbol15(s32 state, s32 error, s32 data);
s32 _sce_dnas2_symbol20(void);
s32 _sce_dnas2_symbol19(void);
s32 _sce_dnas2_symbol22(void);
s32 _sce_dnas2_symbol12(void);
s32 sceNetGlueThreadInit(s32 id);
s32 sceDNAS2Abort(void);
s32 func_006C59B8(s32 arg0, s32 arg1, s32 arg2);
s32 func_006C7778(s32 arg0, s32 arg1, s32 arg2);
void func_006C0130(void);
s32 func_006C05A8(s32 arg0);
s32 func_006C0698(s32 arg0);
s32 func_006C0788(void);
s32 func_006C0798(void);

/* The sub code of status 5 and 8: the failed step over three bytes of the context. */
/* match: the three byte locals and the operand order give the original registers */
static inline u32 DnasErrSub(s32 step) {
    u8 a = _sce_dnas2_symbol110.unk10684;
    u8 b = _sce_dnas2_symbol110.unk10685;
    u8 c = _sce_dnas2_symbol110.unk10686;

    return (((b << 4) | (a << 8)) & 0x3F0) | ((step << 24) | (c << 2));
}

/* Runs the routine at 0x10720, clears 0x20 bytes at 0x10544 and moves the state machine to step 0. */
void func_006C0080(s32 arg0, s32 arg1) {
    u8 *p;
    u32 i;

    _sce_dnas2_symbol110.unk10720();
    /* match: through a pointer; indexing the member directly turns the loop into a moving pointer */
    p = _sce_dnas2_symbol110.unk10544;
    for (i = 0; i < 0x20; i++) {
        p[i] = 0;
    }
    WaitSema(_sce_dnas2_symbol110.unk106D4);
    _sce_dnas2_symbol15(0, arg1 ? -1 : _sce_dnas2_symbol110.unk106B4, arg0);
}

/* Ends an aborted request: back to step 0 with status 2, unk106C4 taken back if it was signalled, the abort flag
   cleared. */
void func_006C0130(void) {
    func_006C0080(0, 1);
    PollSema(_sce_dnas2_symbol110.unk106C4);
    WaitSema(_sce_dnas2_symbol110.unk106C8);
    _sce_dnas2_symbol110.unk106F4 = 0;
    SignalSema(_sce_dnas2_symbol110.unk106C8);
}

/* Moves the request thread to `state` if the current state allows it, and fills the status; -1 if it does not. */
s32 _sce_dnas2_symbol15(s32 state, s32 error, s32 data) {
    /* match: by the splitter's name for _sce_dnas2_symbol110.unk10700; build.py puts this function's jump table at the
       lowest data address its asm takes that the C doesn't name, which through the context member is this record */
    DnasStatus *status = &D_00754830;
    s32 ret = 0;
    s32 step;

    WaitSema(_sce_dnas2_symbol110.unk106C8);
    switch (state) {
    case 0:
        if (error < 0) {
            status->unk0 = 2;
            status->unk4 = 0;
        } else if (error == 10 || error == 11) {
            if (error == 10) {
                status->unk0 = 6;
            } else if (error == 11) {
                status->unk0 = 7;
            }
            status->unk4 = data;
        } else {
            switch (error) {
            case 4:
                status->unk0 = 5;
                step = 1;
                break;
            case 8:
                status->unk0 = 5;
                step = 2;
                break;
            case 7:
                status->unk0 = 5;
                step = 3;
                break;
            case 13:
                status->unk0 = 5;
                step = 4;
                break;
            default:
                ret = -1;
                goto end;
            }
            status->unk4 = DnasErrSub(step);
        }
        status->unk8 = 0;
        break;
    case 1:
        if (_sce_dnas2_symbol110.unk106B4 != 0) {
            ret = -1;
            goto end;
        }
        break;
    case 2:
        if (_sce_dnas2_symbol110.unk106B4 != 1) {
            ret = -1;
            goto end;
        }
        break;
    case 3:
        if (_sce_dnas2_symbol110.unk106B4 != 2) {
            ret = -1;
            goto end;
        }
        status->unk8 = _sce_dnas2_symbol110.unk106B4;
        break;
    case 4:
        if (_sce_dnas2_symbol110.unk106B4 != 3) {
            ret = -1;
            goto end;
        }
        break;
    case 5:
        switch (_sce_dnas2_symbol110.unk106B4) {
        case 4:
            status->unk8 = 3;
            break;
        case 7:
            status->unk0 = 8;
            status->unk8 = _sce_dnas2_symbol110.unk106B4;
            status->unk4 = DnasErrSub(3);
            break;
        default:
            ret = -1;
            goto end;
        }
        break;
    case 7:
        if (_sce_dnas2_symbol110.unk106B4 != 5) {
            ret = -1;
            goto end;
        }
        status->unk8 = _sce_dnas2_symbol110.unk106B4;
        break;
    case 12:
        if (_sce_dnas2_symbol110.unk106B4 != 4) {
            ret = -1;
            goto end;
        }
        status->unk8 = 3;
        break;
    case 13:
        if (_sce_dnas2_symbol110.unk106B4 != 12) {
            ret = -1;
            goto end;
        }
        status->unk8 = 8;
        break;
    case 6:
        if (_sce_dnas2_symbol110.unk106B4 != 4) {
            ret = -1;
            goto end;
        }
        status->unk8 = 3;
        break;
    case 8:
        if (_sce_dnas2_symbol110.unk106B4 != 6) {
            ret = -1;
            goto end;
        }
        status->unk8 = 4;
        break;
    }
    _sce_dnas2_symbol110.unk106B4 = state;
end:
    SignalSema(_sce_dnas2_symbol110.unk106C8);
    return ret;
}

/* Whether the request thread waits for a request. */
s32 _sce_dnas2_symbol20(void) {
    return _sce_dnas2_symbol110.unk106E4 > 0;
}

/* Whether the request thread waits in the middle of a request. */
s32 _sce_dnas2_symbol19(void) {
    return _sce_dnas2_symbol110.unk106E8 > 0;
}

/* Wakes the request thread for a new request. */
s32 _sce_dnas2_symbol22(void) {
    SignalSema(_sce_dnas2_symbol110.unk106C0);
    return 0;
}

/* Wakes the request thread in the middle of a request. */
s32 _sce_dnas2_symbol12(void) {
    SignalSema(_sce_dnas2_symbol110.unk106C4);
    return 0;
}

/* Whether bits 11-13 of the record func_006C34A0 fills equal arg0; its first two bytes are then overwritten with
   random ones. */
s32 func_006C05A8(s32 arg0) {
    u8 buf[0x10];
    u8 *p;
    s32 ret;
    u32 i;

    func_006C34A0(buf);
    /* match: through p; indexing buf directly doesn't keep its address in a saved register */
    p = buf;
    ret = ((*(u16 *)buf >> 11) & 7) == arg0;
    for (i = 0; i < 2; i++) {
        p[i] = DNAS_RANDOM_BYTE();
    }
    return ret;
}

/* The same for bits 8-10. */
s32 func_006C0698(s32 arg0) {
    u8 buf[0x10];
    u8 *p;
    s32 ret;
    u32 i;

    func_006C34A0(buf);
    /* match: through p; indexing buf directly doesn't keep its address in a saved register */
    p = buf;
    ret = ((*(u16 *)buf >> 8) & 7) == arg0;
    for (i = 0; i < 2; i++) {
        p[i] = DNAS_RANDOM_BYTE();
    }
    return ret;
}

/* Whether a shut down is asked. */
s32 func_006C0788(void) {
    return _sce_dnas2_symbol110.unk106F0 > 0;
}

/* Whether an abort is asked. */
s32 func_006C0798(void) {
    return _sce_dnas2_symbol110.unk106F4 > 0;
}

/* Waits for unk106D8, flags unk106F8 and aborts the running request, for ever. */
s32 func_006C07A8(void) {
    if (sceNetGlueThreadInit(GetThreadId()) < 0) {
        return 0;
    }
    for (;;) {
        WaitSema(_sce_dnas2_symbol110.unk106D8);
        WaitSema(_sce_dnas2_symbol110.unk106C8);
        _sce_dnas2_symbol110.unk106F8 = 1;
        SignalSema(_sce_dnas2_symbol110.unk106C8);
        sceDNAS2Abort();
    }
}

/* The request thread: runs the step named by unk106B4 until a shut down is asked. */
s32 func_006C0840(void) {
    s32 ret;
    s32 result = 0;

    ret = _sce_dnas2_symbol110.unk10710();
    if (ret < 0) {
        _sce_dnas2_symbol110.unk106DC = ret;
        SignalSema(_sce_dnas2_symbol110.unk106BC);
        return ret;
    }
    ret = _sce_dnas2_symbol110.unk1072C(&_sce_dnas2_symbol110, 443);
    if (ret < 0) {
        _sce_dnas2_symbol110.unk106DC = ret;
        SignalSema(_sce_dnas2_symbol110.unk106BC);
        return ret;
    }
    ret = _sce_dnas2_symbol110.unk10730(1);
    if (ret < 0) {
        _sce_dnas2_symbol110.unk106DC = ret;
        SignalSema(_sce_dnas2_symbol110.unk106BC);
        return ret;
    }
    _sce_dnas2_symbol110.unk200 = 1;
    for (;;) {
        switch (_sce_dnas2_symbol110.unk106B4) {
        case 0:
            WaitSema(_sce_dnas2_symbol110.unk106C8);
            _sce_dnas2_symbol110.unk106E4++;
            SignalSema(_sce_dnas2_symbol110.unk106C8);
            SignalSema(_sce_dnas2_symbol110.unk106D4);
            SignalSema(_sce_dnas2_symbol110.unk106BC);
            WaitSema(_sce_dnas2_symbol110.unk106C0);
            WaitSema(_sce_dnas2_symbol110.unk106C8);
            _sce_dnas2_symbol110.unk106E4--;
            SignalSema(_sce_dnas2_symbol110.unk106C8);
            if (func_006C0788() > 0) {
                goto shutdown;
            }
            if (func_006C0798() > 0) {
                func_006C0130();
                break;
            }
            if (_sce_dnas2_symbol15(1, 0, 0) < 0) {
                goto stateError;
            }
            break;
        case 1:
            if (_sce_dnas2_symbol110.unk10700.unk4 == -603) {
                WaitSema(_sce_dnas2_symbol110.unk106C8);
                _sce_dnas2_symbol110.unk10700.unk4 = 0;
                SignalSema(_sce_dnas2_symbol110.unk106C8);
            }
            result = func_006C59B8(0, 0, 0);
            if (func_006C0798() > 0) {
                result = -601;
                func_006C0130();
                break;
            }
            if (result < 0) {
                goto failed;
            }
            if (_sce_dnas2_symbol15(2, 0, 0) < 0) {
                goto stateError;
            }
            break;
        case 2:
            result = func_006C7778(5, 0, 0);
            if (func_006C0798() > 0) {
                result = -601;
                func_006C0130();
                break;
            }
            if (result == -110) {
                if (_sce_dnas2_symbol15(0, 4, 0) < 0) {
                    goto stateError;
                }
                /* DnasErrSub's three bytes and, for step 1, the sub code they make */
                _sce_dnas2_symbol110.unk10684 = _sce_dnas2_symbol110.unk10686 = 1;
                _sce_dnas2_symbol110.unk10685 = 2;
                _sce_dnas2_symbol110.unk10700.unk4 = 0x1000124;
            } else if (result == -109) {
                _sce_dnas2_symbol110.unk106B4 = 0;
                _sce_dnas2_symbol110.unk10688_14 = 0;
                if (_sce_dnas2_symbol15(1, 0, 0) < 0) {
                    goto stateError;
                }
            } else {
                if (result < 0) {
                    goto failed;
                }
                if (_sce_dnas2_symbol15(3, 0, 0) < 0) {
                    goto stateError;
                }
            }
            break;
        case 3:
            if (func_006C05A8(2) == 0 && func_006C05A8(3) == 0) {
                result = func_006C59B8(1, 0, 0);
                if (func_006C0798() > 0) {
                    result = -601;
                    func_006C0130();
                    break;
                }
                if (result < 0) {
                    goto failed;
                }
            } else {
                result = func_006C59B8(1, 0, _sce_dnas2_symbol110.unk106E0);
                if (func_006C0798() > 0) {
                    result = -601;
                    func_006C0130();
                    break;
                }
                if (result < 0) {
                    goto failed;
                }
            }
            if (_sce_dnas2_symbol15(4, 0, 0) < 0) {
                goto stateError;
            }
            break;
        case 4:
            if (func_006C05A8(2) == 0 && func_006C05A8(3) == 0) {
                result = func_006C7778(6, 0, 0);
                if (func_006C0798() > 0) {
                    result = -601;
                    func_006C0130();
                    break;
                }
                if (result < 0) {
                    goto failed;
                }
            } else {
                result = func_006C7778(6, 0, 1);
                if (func_006C0798() > 0) {
                    result = -601;
                    func_006C0130();
                    break;
                }
                if (result < 0) {
                    goto failed;
                }
            }
            /* match: a call in each arm; with the state in a variable and one call the first two branches differ */
            if (func_006C05A8(2) > 0 || func_006C05A8(3) > 0) {
                func_006C0080(0, 0);
            } else if (func_006C05A8(4) > 0) {
                if (_sce_dnas2_symbol15(5, 0, 0) < 0) {
                    goto stateError;
                }
            } else if (func_006C05A8(1) > 0) {
                if (_sce_dnas2_symbol15(12, 0, 0) < 0) {
                    goto stateError;
                }
            } else if (func_006C05A8(5) > 0) {
                if (_sce_dnas2_symbol15(6, 0, 0) < 0) {
                    goto stateError;
                }
            }
            break;
        case 5:
            WaitSema(_sce_dnas2_symbol110.unk106C8);
            _sce_dnas2_symbol110.unk106E8++;
            SignalSema(_sce_dnas2_symbol110.unk106C8);
            WaitSema(_sce_dnas2_symbol110.unk106C4);
            WaitSema(_sce_dnas2_symbol110.unk106C8);
            _sce_dnas2_symbol110.unk106E8--;
            SignalSema(_sce_dnas2_symbol110.unk106C8);
            if (func_006C0788() > 0) {
                goto shutdown;
            }
            if (func_006C0798() > 0) {
                func_006C0130();
                break;
            }
            if (func_006C0698(2) != 0) {
                result = func_006C59B8(3, (s32)_sce_dnas2_symbol110.unk10690, _sce_dnas2_symbol110.unk106E0);
                if (func_006C0798() > 0) {
                    result = -601;
                    func_006C0130();
                    break;
                }
                if (result < 0) {
                    goto failed;
                }
                if (_sce_dnas2_symbol15(7, 0, 0) < 0) {
                    goto stateError;
                }
            }
            break;
        case 7:
            result = func_006C7778(7, (s32)_sce_dnas2_symbol110.unk10690, _sce_dnas2_symbol110.unk106E0);
            if (func_006C0798() > 0) {
                result = -601;
                func_006C0130();
                break;
            }
            if (result < 0) {
                goto failed;
            }
            if (_sce_dnas2_symbol110.unk106E0 > 0) {
                func_006C0080(0, 0);
            } else if (_sce_dnas2_symbol15(5, 0, 0) < 0) {
                goto stateError;
            }
            break;
        case 12:
            result = func_006C59B8(8, _sce_dnas2_symbol110.unk10694, 1);
            if (func_006C0798() > 0) {
                result = -601;
                func_006C0130();
                break;
            }
            if (result < 0) {
                goto failed;
            }
            if (_sce_dnas2_symbol15(13, 0, 0) < 0) {
                goto stateError;
            }
            break;
        case 13:
            result = func_006C7778(13, _sce_dnas2_symbol110.unk10694, 1);
            if (func_006C0798() > 0) {
                result = -601;
                func_006C0130();
                break;
            }
            if (result < 0) {
                goto failed;
            }
            func_006C0080(0, 0);
            break;
        case 6:
            result = func_006C59B8(2, _sce_dnas2_symbol110.unk1068C, 1);
            if (func_006C0798() > 0) {
                result = -601;
                func_006C0130();
                break;
            }
            if (result < 0) {
                goto failed;
            }
            if (_sce_dnas2_symbol15(8, 0, 0) < 0) {
                goto stateError;
            }
            break;
        case 8:
            result = func_006C7778(12, _sce_dnas2_symbol110.unk1068C, 1);
            if (func_006C0798() > 0) {
                result = -601;
                func_006C0130();
                break;
            }
            if (result < 0) {
                goto failed;
            }
            func_006C0080(0, 0);
            break;
        case 10:
        case 11:
            func_006C0080(result, 0);
            break;
        case 9:
            break;
        }
        if (_sce_dnas2_symbol110.unk106F8 != 0) {
            WaitSema(_sce_dnas2_symbol110.unk106C8);
            _sce_dnas2_symbol110.unk10700.unk0 = 7;
            _sce_dnas2_symbol110.unk10700.unk4 = -603;
            _sce_dnas2_symbol110.unk106F8 = 0;
            SignalSema(_sce_dnas2_symbol110.unk106C8);
        }
        continue;
    stateError:
        result = -107;
    failed:
        if ((u32)(result + 699) < 100 || result >= -99) {
            _sce_dnas2_symbol15(11, 0, 0);
        } else {
            _sce_dnas2_symbol15(10, 0, 0);
        }
    }
shutdown:
    ret = _sce_dnas2_symbol110.unk10724();
    SignalSema(_sce_dnas2_symbol110.unk106CC);
    return ret;
}

/* Creates a thread and starts it with `arg`; returns its id, or the failing call's result. */
s32 func_006C1060(void *entry, void *stack, s32 stackSize, s32 priority, void *arg) {
    DnasThreadParam param;
    s32 id;
    s32 ret;

    param.entry = entry;
    param.stack = stack;
    param.stackSize = stackSize;
    param.initPriority = priority;
    param.gpReg = _gp;
    id = CreateThread(&param);
    if (id <= 0) {
        return id;
    }
    ret = StartThread(id, arg);
    if (ret < 0) {
        DeleteThread(id);
        return ret;
    }
    return id;
}

/* Reboots the IOP with the image img, through func_00732FA8. */
void func_006C10E8(const char *img) {
    func_00732FA8(img);
}

/* Initialises the library; the 1 and 0 it adds to func_006C1100's arguments stand for no hard disk. */
s32 sceDNAS2InitNoHDD(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4) {
    return func_006C1100(arg0, arg1, arg2, arg3, 1, 0, arg4);
}
