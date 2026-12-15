// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libkernl > eeloadfile_f2.c */
/* Sony's kernel library (libkernl): modules on the sound processor and loading programs.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission):
   src/sony/libkernl/eeloadfile.c. */
#define __ps2_klibinfo__ D_001F0320
#define _lfwildcard D_001F0404
#include "sdk/sif.h"
#include "sdk/libkernl.h"
#include "cri/string_2.h"
#define LF_UNLOAD_MODULE 8
#define LF_SEARCH_MODULE_BY_NAME 9
#define LF_SEARCH_MODULE_BY_ADDRESS 10
#define LF_LOAD_ELF 1
#define LF_PATH_MAX 252
#define LF_ARG_MAX 252
#define LF_ERR_BIND 0xFFFF0000
#define LF_ERR_RPC 0xFFFEFFFF
#define LF_ERR_LOAD 0xFFFEFFFD
#define LF_ERR_VERSION 0xFFFEFFFC

typedef struct {
    int result;
    int modres;
    char path[LF_PATH_MAX];
    char args[LF_ARG_MAX];
} LfModuleRequest;

typedef struct {
    char text[4];
} LfVersion;

typedef union {
    unsigned char b;
    unsigned short h;
    unsigned int w;
} LfWord;

typedef struct {
    LfWord addr;
    int type;
    LfWord value;
    int pad[5];
} LfAddrRequest;

typedef union {
    LfModuleRequest module;
    LfAddrRequest addr;
} LfSendData;

typedef struct {
    int epc;
    int gp;
} LfElfData;

extern char *_lfwildcard;
extern LfSendData _lf_senddata;
extern sceSifClientData _lf_cd;
extern LfVersion _lfversion;
extern char D_00221418[];

int _lf_bind(void);

/* Nonzero when loadfile's version differs from libkernl's and neither is the wildcard. */
// src: DW4 src/sony/libkernl/eeloadfile.c _lf_version
int _lf_version(void) {
    char *expected = &__ps2_klibinfo__[12];
    char *version = _lfversion.text;
    int result = 0;
    if (memcmp(version, expected, 4) != 0 && memcmp(version, _lfwildcard, 4) != 0) {
        result = memcmp(expected, _lfwildcard, 4) != 0;
    }
    return result;
}

/* Removes a module from the sound processor. Returns LF_ERR_BIND, LF_ERR_VERSION or LF_ERR_RPC when the server
   cannot be reached or does not fit. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifUnloadModule
int sceSifUnloadModule(int modid) {
    if (_lf_bind() < 0) {
        return LF_ERR_BIND;
    }
    if (_lf_version() != 0) {
        return LF_ERR_VERSION;
    }
    _lf_senddata.module.result = modid;
    if (sceSifCallRpc(&_lf_cd, LF_UNLOAD_MODULE, 0, &_lf_senddata, 4, &_lf_senddata, 4, 0, 0) < 0) {
        return LF_ERR_RPC;
    }
    return _lf_senddata.module.result;
}

/* A module's number by its name. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifSearchModuleByName
int sceSifSearchModuleByName(const char *name) {
    if (_lf_bind() < 0) {
        return LF_ERR_BIND;
    }
    if (_lf_version() != 0) {
        return LF_ERR_VERSION;
    }
    strncpy(_lf_senddata.module.path, name, LF_PATH_MAX);
    _lf_senddata.module.path[LF_PATH_MAX - 1] = 0;
    if (sceSifCallRpc(&_lf_cd, LF_SEARCH_MODULE_BY_NAME, 0, &_lf_senddata, sizeof(LfModuleRequest), &_lf_senddata,
                      4, 0, 0) < 0) {
        return LF_ERR_RPC;
    }
    return _lf_senddata.module.result;
}

/* The number of the module at an address of the sound processor. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifSearchModuleByAddress
int sceSifSearchModuleByAddress(const void *addr) {
    if (_lf_bind() < 0) {
        return LF_ERR_BIND;
    }
    if (_lf_version() != 0) {
        return LF_ERR_VERSION;
    }
    _lf_senddata.module.result = (int)addr;
    if (sceSifCallRpc(&_lf_cd, LF_SEARCH_MODULE_BY_ADDRESS, 0, &_lf_senddata, 4, &_lf_senddata, 4, 0, 0) < 0) {
        return LF_ERR_RPC;
    }
    return _lf_senddata.module.result;
}

/* Loads one section of a program from a file, with the given command, and gives its entry point and global pointer.
   LF_ERR_LOAD when nothing was loaded. */
// src: DW4 src/sony/libkernl/eeloadfile.c _sceSifLoadElfPart
int _sceSifLoadElfPart(const char *path, const char *section, LfElfData *data, int cmd) {
    if (_lf_bind() < 0) {
        return LF_ERR_BIND;
    }
    if (_lf_version() != 0) {
        return LF_ERR_VERSION;
    }
    strncpy(_lf_senddata.module.path, path, LF_PATH_MAX);
    _lf_senddata.module.path[LF_PATH_MAX - 1] = 0;
    strncpy(_lf_senddata.module.args, section, LF_ARG_MAX);
    _lf_senddata.module.args[LF_ARG_MAX - 1] = 0;
    if (sceSifCallRpc(&_lf_cd, cmd, 0, &_lf_senddata, sizeof(LfModuleRequest), &_lf_senddata, 16, 0, 0) < 0) {
        return LF_ERR_RPC;
    }
    if (_lf_senddata.module.result == 0) {
        return LF_ERR_LOAD;
    }
    data->epc = _lf_senddata.module.result;
    data->gp = _lf_senddata.module.modres;
    return 0;
}

/* Loads one section of a program. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifLoadElfPart
int sceSifLoadElfPart(const char *path, const char *section, LfElfData *data) {
    return _sceSifLoadElfPart(path, section, data, LF_LOAD_ELF);
}

/* Loads a whole program. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifLoadElf
int sceSifLoadElf(const char *path, LfElfData *data) {
    return _sceSifLoadElfPart(path, D_00221418 /* "all" */, data, LF_LOAD_ELF);
}
