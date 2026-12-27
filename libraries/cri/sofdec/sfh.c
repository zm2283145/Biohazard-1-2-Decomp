// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > sfh.c */
/* CRI Sofdec header (SFH): finds the header at the start of a movie and reads its version and streams.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfh.c. */
#include "cri/sfh.h"
#include "cri/string_2.h"

typedef struct SfhStr12 {
    char text[12];
} SfhStr12;

typedef struct SfhStr32 {
    char text[32];
} SfhStr32;

typedef struct SfhStr64 {
    char text[64];
} SfhStr64;

typedef struct SfhMagic {
    char text[24];
    unsigned char major;
    unsigned char minor;
} SfhMagic;

typedef struct SfhSysInf {
    int bitRate;
    unsigned char sysType;
    char pad5[3];
    short nStm;
    char pad10[2];
    int totalSize;
} SfhSysInf;

typedef struct SfhMuxInf {
    unsigned char kind[4];
    int muxRate;      /* bytes per second; from header version 1.10 */
    int nFrm;
    int totalTime;
    int timeUnit;
    int extFirst;     /* from header version 2.25 */
    int extSecond;
} SfhMuxInf;

typedef struct SfhStm {
    SfhStr12 name;
    SfhStr12 codecName;
    unsigned char id;
    char pad25[64 - 25];
} SfhStm;

typedef struct SfhAudioStm {
    SfhStr12 name;
    SfhStr12 codecName;
    unsigned char id;
    unsigned char codec;
    unsigned char layer;     /* MPEG audio layer; valid when codec is 1 */
    unsigned char chNum;     /* channel count */
    int smpHz;
    unsigned char avail;
} SfhAudioStm;

typedef struct SfhVideoStm {
    SfhStr12 name;
    SfhStr12 codecName;
    unsigned char id;
    unsigned char codec;
    unsigned short bitRate;  /* 0xFFFF: unknown */
    unsigned char size[3];   /* 12-bit width, 12-bit height */
    unsigned char frmRateCode;
    unsigned char avail;
    unsigned char picType;
    unsigned char profile;
    unsigned char flags;     /* bit 0, bit 4 */
    unsigned char chroma;
    unsigned char zFirst;    /* 64 and up: none */
    unsigned char zSecond;   /* 64 and up: none */
    unsigned char alpha;     /* from header version 2.10 */
} SfhVideoStm;

typedef struct SfhHdr {
    char pad0[32];
    SfhMagic magic;
    char pad58[6];
    SfhStr12 date;
    SfhStr12 time;
    char pad88[8];
    SfhStr32 creator;     /* "<tool> Ver.<major>.<minor>" */
    SfhSysInf sys;
    char pad144[32];
    SfhMuxInf mux;
    char pad204[20];
    SfhStr64 comment;
    char pad288[96];
    SfhStm stm[26];
} SfhHdr;

enum {
    SFH_STAT_FREE = 0,
    SFH_STAT_INVALID = -1,
    SFH_STAT_ANALYSED = 2
};

typedef struct SfhPool {
    int maxHn;
    int nHn;
    SfhHn *hns;
} SfhPool;

enum {
    SFH_STM_AUDIO = 0xC0,
    SFH_STM_VIDEO = 0xE0,
    SFH_STM_PRIVATE = 0xBD
};

extern char *sfh_verstr_ptr;
extern SfhPool sfh_pool;
extern int sfh_init_cnt;
void clearObjInf(SfhPool *pool);
void initObjInf(SfhPool *pool, int maxHn, SfhHn *hns);
void initSfhObj(SfhHn *hn);
void setHnCreate(SfhHn *hn, SfhHdr *hdr, unsigned int size);
void initLibWork(int count, SfhHn *hns);
int isFreeObj(SfhHn *hn);
int isEffectiveObj(SfhHn *hn);
SfhStm *searchStmId(SfhHdr *hdr, int id);
char *convAsciiToDigit(char *text, int *value);
void *getElemInfPtr(SfhHn *hn, int id);
int isEnableAudFtr(int id, SfhAudioStm *stm);
int isEnableVidFtr(int id, SfhVideoStm *stm);
int chkStmId(int id);

char SFH_sbver_str[56] = "\nCRI SFH/PS2EE Ver.1.15 Build:Jul 29 2003 15:13:47\n";

char D_00222A68[32] = "SofdecStream            ";

char D_00222A88[8] = "Ver.";

/* The library's version text. */
// src: DW4 src/cri/sfh.c SFH_GetSbverStr
char *SFH_GetSbverStr(void) {
    return SFH_sbver_str /* "\nCRI SFH/PS2EE Ver.1.15 Build:Jul 29 2003 15:13:47\n" */;
}

/* Whether a header's state is 2: analysed. */
// src: DW4 src/cri/sfh.c SFH_CheckStructSiz
int SFH_CheckStructSiz(int stat) {
    return stat == SFH_STAT_ANALYSED;
}

/* Sets up the library for maxHn handles once; later calls do nothing. */
// src: DW4 src/cri/sfh.c SFH_Init
void SFH_Init(int maxHn, SfhHn *hns) {
    char **verstr;

    if (sfh_init_cnt > 0) {
        return;
    }
    sfh_init_cnt++;
    /* match: the address is taken before the call. */
    verstr = &sfh_verstr_ptr;
    *verstr = SFH_GetSbverStr();
    initLibWork(maxHn, hns);
    initObjInf(&sfh_pool, maxHn, hns);
}

/* Closes the library when as many calls have asked for it as have set it up. */
// src: DW4 src/cri/sfh.c SFH_Finish
void SFH_Finish(void) {
    if (--sfh_init_cnt <= 0) {
        clearObjInf(&sfh_pool);
    }
}

/* Takes a free handle for the header at hdr, or 0 when all are taken. */
// src: DW4 src/cri/sfh.c SFH_Create
SfhHn *SFH_Create(void *hdr, unsigned int size) {
    SfhHn *hn = 0;
    int maxHn = sfh_pool.maxHn;
    int nHn = sfh_pool.nHn;
    SfhHn *hns = sfh_pool.hns;
    int i;

    if (nHn >= maxHn) {
        return 0;
    }
    for (i = 0; i < maxHn; i++) {
        hn = &hns[i];
        if (isFreeObj(hn)) {
            break;
        }
    }
    setHnCreate(hn, hdr, size);
    sfh_pool.nHn++;
    return hn;
}

/* Frees a handle. */
// src: DW4 src/cri/sfh.c SFH_Destroy
void SFH_Destroy(SfhHn *hn) {
    initSfhObj(hn);
    sfh_pool.nHn--;
}

/* Clears the pool of handles. */
// src: DW4 src/cri/sfh.c clearObjInf
void clearObjInf(SfhPool *pool) {
    pool->maxHn = 0;
    pool->nHn = 0;
    pool->hns = 0;
}

/* Sets up the pool of handles. */
// src: DW4 src/cri/sfh.c initObjInf
void initObjInf(SfhPool *pool, int maxHn, SfhHn *hns) {
    pool->hns = hns;
    pool->maxHn = maxHn;
    pool->nHn = 0;
}

/* Clears a handle. */
// src: DW4 src/cri/sfh.c initSfhObj
void initSfhObj(SfhHn *hn) {
    hn->stat = SFH_STAT_FREE;
    hn->hdr = 0;
    hn->size = 0;
    hn->version = 0;
}

/* Gives a handle its header, not yet analysed. */
// src: DW4 src/cri/sfh.c setHnCreate
void setHnCreate(SfhHn *hn, SfhHdr *hdr, unsigned int size) {
    hn->stat = 1;
    hn->hdr = hdr;
    hn->size = size;
}

/* Clears all handles. */
// src: DW4 src/cri/sfh.c initLibWork
void initLibWork(int count, SfhHn *hns) {
    int i;

    for (i = 0; i < count; i++) {
        initSfhObj(&hns[i]);
    }
}

/* Whether a handle is free. */
// src: DW4 src/cri/sfh.c isFreeObj
int isFreeObj(SfhHn *hn) {
    return hn->stat == SFH_STAT_FREE;
}

/* Analysed, and a header version this library reads (1.07, or 1.10 and later). */
// src: DW4 src/cri/sfh.c isEffectiveVer
int isEffectiveVer(SfhHn *hn) {
    int ok = isEffectiveObj(hn);

    if (ok != 0) {
        if (hn->version == 107 || hn->version >= 110) {
            ok = 1;
        } else {
            ok = 0;
        }
    }
    return ok;
}

/* Whether a handle's header has been analysed and is valid. */
// src: DW4 src/cri/sfh.c isEffectiveObj
int isEffectiveObj(SfhHn *hn) {
    switch (hn->stat) {
    case SFH_STAT_INVALID:
    case SFH_STAT_FREE:
    case 1:
        return 0;
    }
    return 1;
}

/* Analyses the header: *ok is 1 when it is a Sofdec header with a version. The result is 0 when it is not, or is
   shorter than 2048 bytes. */
// src: DW4 src/cri/sfh.c SFH_IsSfdHeader
int SFH_IsSfdHeader(SfhHn *hn, int *ok) {
    char *magic;
    int version[2];

    *ok = 0;
    magic = hn->hdr->magic.text;
    if (isFreeObj(hn) == 1) {
        return 0;
    }
    if (hn->size < 2048) {
        hn->stat = SFH_STAT_INVALID;
        return 0;
    }
    if (memcmp(magic, D_00222A68 /* "SofdecStream            " */, 24) != 0) {
        hn->stat = SFH_STAT_INVALID;
        return 0;
    }
    hn->stat = SFH_STAT_ANALYSED;
    if (SFH_AnlyHdrToolVer(hn, &version[0], &version[1]) == 0) {
        return 0;
    }
    hn->version = version[0] * 100 + version[1];
    *ok = 1;
    return 1;
}

/* Whether the header lists a stream with this id, in *exist; 0 when the header cannot be read. */
// src: DW4 src/cri/sfh.c SFH_IsExistStmId
int SFH_IsExistStmId(SfhHn *hn, unsigned char id, int *exist) {
    SfhHdr *hdr;

    *exist = 0;
    hdr = hn->hdr;
    if (isEffectiveVer(hn) == 0) {
        return 0;
    }
    if (searchStmId(hdr, id) != 0) {
        *exist = 1;
    } else {
        *exist = 0;
    }
    return 1;
}

/* Whether the header describes this audio or video stream's features, in *avail (from version 1.10 on). */
// src: DW4 src/cri/sfh.c SFH_IsEffFtrInf
int SFH_IsEffFtrInf(SfhHn *hn, unsigned char id, int *avail) {
    void *stm;

    if (hn->version < 110) {
        return 0;
    }
    switch (chkStmId(id)) {
    case SFH_STM_AUDIO:
        stm = getElemInfPtr(hn, id);
        if (stm == 0) {
            return 0;
        }
        *avail = isEnableAudFtr(id, stm);
        return 1;
    case SFH_STM_VIDEO:
        stm = getElemInfPtr(hn, id);
        if (stm == 0) {
            return 0;
        }
        *avail = isEnableVidFtr(id, stm);
        return 1;
    }
    return 0;
}

/* The header's entry for a stream id among its 26, or 0. */
// src: DW4 src/cri/sfh.c searchStmId
SfhStm *searchStmId(SfhHdr *hdr, int id) {
    SfhStm *found = 0;
    int i;

    for (i = 0; i < 26; i++) {
        SfhStm *stm = &hdr->stm[i];

        if (stm->id == id) {
            found = stm;
            break;
        }
    }
    return found;
}

/* Copies the first 12 bytes of the header's date field, as a text. */
// src: DW4 src/cri/sfh.c SFH_AnlySfdFname
int SFH_AnlySfdFname(SfhHn *hn, char *out) {
    SfhStr12 *date = &hn->hdr->date;

    if (isEffectiveVer(hn) == 0) {
        return 0;
    }
    memset(out, 0, sizeof(SfhStr12) + 1);
    *(SfhStr12 *)out = *date;
    return 1;
}

/* Finds "Ver." in a text and reads the two numbers of the version after it. */
// src: DW4 src/cri/sfh.c getToolVer
int getToolVer(char *text, int *major, int *minor) {
    char *found = strstr(text, D_00222A88 /* "Ver." */);

    if (found == 0) {
        return 0;
    }
    convAsciiToDigit(convAsciiToDigit(found + 4, major) + 1, minor);
    return 1;
}

/* Reads a run of decimal digits and returns the position after them. */
// src: DW4 src/cri/sfh.c convAsciiToDigit
char *convAsciiToDigit(char *text, int *value) {
    char c = *text;
    int number = 0;

    while (c != '.' && c != ' ' && c != '\0' && (unsigned int)(c - '0') < 10) {
        text++;
        number = number * 10 + c - '0';
        c = *text;
    }
    *value = number;
    return text;
}

/* The header's entry for a stream id, or 0 when the header cannot be read. */
// src: DW4 src/cri/sfh.c getElemInfPtr
void *getElemInfPtr(SfhHn *hn, int id) {
    SfhHdr *hdr = hn->hdr;

    if (isEffectiveVer(hn) == 0) {
        return 0;
    }
    return searchStmId(hdr, id);
}

/* Whether the entry is an audio stream's with its features given. */
// src: DW4 src/cri/sfh.c isEnableAudFtr
int isEnableAudFtr(int id, SfhAudioStm *stm) {
    unsigned char avail;

    if (chkStmId(id) != SFH_STM_AUDIO) {
        return 0;
    }
    avail = stm->avail;
    /* match: avail == 1, asked in two steps; the game compares twice. */
    return (avail < 2) ? (avail != 0) : 0;
}

/* Whether the entry is a video stream's with its features given. */
// src: DW4 src/cri/sfh.c isEnableVidFtr
int isEnableVidFtr(int id, SfhVideoStm *stm) {
    unsigned char avail;

    if (chkStmId(id) != SFH_STM_VIDEO) {
        return 0;
    }
    avail = stm->avail;
    /* match: avail == 1, asked in two steps; the game compares twice. */
    return (avail < 2) ? (avail != 0) : 0;
}

/* Audio streams 0xC0-0xDF, video streams 0xE0-0xEF, private streams 0xBD and 0xBF. */
// src: DW4 src/cri/sfh.c chkStmId
int chkStmId(int id) {
    if ((unsigned int)(id - 0xC0) < 32) {
        return SFH_STM_AUDIO;
    }
    if ((unsigned int)(id - 0xE0) < 16) {
        return SFH_STM_VIDEO;
    }
    if (id == 0xBD || id == 0xBF) {
        return SFH_STM_PRIVATE;
    }
    return 0;
}
