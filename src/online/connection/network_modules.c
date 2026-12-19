// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | online > connection > network_modules.c */
/* Loading and unloading IOP modules, retrying while the IOP refuses. */
#include "common.h"
#include "sce.h"

s32 sceSifStopModule(s32 id, s32 len, void *args, s32 *result);
s32 sceSifUnloadModule(s32 id);
s32 sceSifLoadModule(const char *path, s32 len, const char *args);
s32 sceSifLoadStartModule(const char *path, s32 len, const char *args, s32 *result);

extern char *gHighLoaderPath;    /* the high-memory loader module's path */

/* match: the original's retry loops are padded with seven nops, which only an asm block produces */
#define RETRY_DELAY() \
    asm {             \
        nop           \
        nop           \
        nop           \
        nop           \
        nop           \
        nop           \
        nop           \
    }

/* Stops and unloads an IOP module, retrying each step until it succeeds.
   Both games. */
s32 module_unload_00232D00(s32 id) {
    s32 r;
    s32 res;

    while ((r = sceSifStopModule(id, 0, 0, &res)) < 0) {
        RETRY_DELAY()
    }
    if (0 <= r) {
        while ((r = sceSifUnloadModule(id)) < 0) {
            RETRY_DELAY()
        }
    }
    return r;
}

/* Loads (and with `result` starts) a module: `tries` times at most, 0 for until it loads.
   match: with propagation on, the first test of the retry count reads the parameter, not its copy n
   Both games. */
#pragma push
#pragma opt_propagation off
s32 module_load_00232F60(const char *path, s32 len, const char *args, s32 *result, s32 tries) {
    s32 r;
    s32 i;
    s32 n = tries;

    if (result == NULL) {
        if (n == 0) {
            while ((r = sceSifLoadModule(path, len, args)) < 0) {
                RETRY_DELAY()
            }
        } else {
            for (i = 0; i < n; i++) {
                r = sceSifLoadModule(path, len, args);
                if (0 <= r) {
                    return r;
                }
                RETRY_DELAY()
            }
        }
    } else {
        if (n == 0) {
            while ((r = sceSifLoadStartModule(path, len, args, result)) < 0) {
                RETRY_DELAY()
            }
        } else {
            for (i = 0; i < n; i++) {
                r = sceSifLoadStartModule(path, len, args, result);
                if (0 <= r) {
                    return r;
                }
                RETRY_DELAY()
            }
        }
    }
    return r;
}
#pragma pop

/* Loads module `path` with `args` through the high-memory loader, up to `tries` times (0: forever),
   until its start code is no error; *id gets its module number.
   match: without these two off, one register holds both -4s of the error test
   Both games. */
#pragma push
#pragma opt_propagation off
#pragma opt_common_subs off
s32 module_loadhigh(const char *path, s32 len, const char *args, u32 *id, s32 tries) {
    char buf[251] = "";
    s32 res;
    s32 mod;
    s32 n;
    s32 m;
    s32 i;

    n = strlen(path);
    if (len + n + 1 >= sizeof(buf)) {
        return -1;
    }
    memset(buf, 0, sizeof(buf));
    memcpy(buf, path, n);
    m = n + 1;
    memcpy(buf + m, args, len);
    m += len;
    if (tries == 0) {
        tries = 0x7FFFFFFF;
    }
    for (i = 0; i < tries; i++) {
        while (sceSifLoadStartModule(gHighLoaderPath, m, buf, &res) < 0) {
            RETRY_DELAY()
        }
        mod = res;
        RETRY_DELAY()
        if ((mod & ~3) != ~3) {
            break;
        }
    }
    if (id != NULL) {
        *id = (u32)(mod & ~7) >> 3;
    }
    return 0;
}
#pragma pop
