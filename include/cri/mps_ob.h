#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* The CRI MPS (MPEG program stream demultiplexer) library: its handles and work area
 * (src/cri/mpsutl.c, mpsdmx.c, mps.c). */
#ifndef DW4_CRI_MPS_H
#define DW4_CRI_MPS_H
/* Outbreak's layout of the MPEG system stream parser's handle (from dw4/cri/mps.h, offsets from Outbreak's
 * code: mpslib_InitHn, MPS_GetPackHd, MPS_Finish): a 12-byte pack header with no MPEG-1 flag and a 192-byte
 * handle. Its members after the system headers aren't laid out from Outbreak's code yet. It uses mps.h's
 * include guard: a file includes it first, and mps.h then adds nothing. */

#define MPS_HN_FREE 1
#define MPS_HN_USED 2

/* The start-code classes MPS_GetStartCodeKind returns; MPS_DecodeChunk ORs them into its caller's word. A type of
   its own: the compiler keeps that word apart from the int length beside it. */
typedef enum MpsScKind {
    MPS_SC_PACK = 0x10000,     /* pack header, 00 00 01 BA */
    MPS_SC_SYSHDR = 0x20000,   /* system header, 00 00 01 BB */
    MPS_SC_PES = 0x40000,      /* PES packet, stream id 0xBC and up */
    MPS_SC_END = 0x80000       /* program end, 00 00 01 B9 */
} MpsScKind;

typedef int (*MpsErrFn)(void *obj);

/* an error callback and the last error code reported to it */
typedef struct MpsErr {
    MpsErrFn fn;
    void *obj;
    int code;
} MpsErr;

/* the fields of the last pack header */
typedef struct MpsPackHd {
    int scr[2];       /* 0: copied as one unaligned doubleword */
    int muxRate;      /* 8: in 50-byte units */
} MpsPackHd;

/* a system header: the fields of the last one parsed, one word each */
typedef struct MpsSysHd {
    int headerLength;
    int rateBound;       /* in 50-byte units */
    int audioBound;
    int videoBound;
    int fixedFlag;
    int cspsFlag;
    int audioLockFlag;   /* system_audio_lock_flag */
    int videoLockFlag;   /* system_video_lock_flag */
} MpsSysHd;

/* one stream entry of a system header: the P-STD buffer bound of a stream */
typedef struct MpsSysHdStream {
    unsigned char streamId;
    unsigned char bufferBoundScale;
    unsigned short bufferSizeBound;
} MpsSysHdStream;

#define MPS_SYSHD_MAX_STREAMS 48

/* what the system-header callback is given: the header fields, narrowed, and its stream entries */
typedef struct MpsSysHdInf {
    int rateBound;
    unsigned char audioBound;
    unsigned char fixedFlag;
    unsigned char cspsFlag;
    unsigned char audioLockFlag;
    unsigned char videoLockFlag;
    unsigned char videoBound;
    unsigned char packetRateRestrictionFlag;
    unsigned char reserved;
    int streamCount;
    MpsSysHdStream stream[MPS_SYSHD_MAX_STREAMS];
} MpsSysHdInf;

/* stream classes of a PES packet */
#define MPS_PES_AUDIO 0
#define MPS_PES_VIDEO 1
#define MPS_PES_PRIVATE 2
#define MPS_PES_PADDING 3
#define MPS_PES_OTHER 4

/* the fields of the last PES packet header (32 bytes in Outbreak: the time stamps are cut to 32 bits) */
typedef struct MpsPesInf {
    int streamId;
    int streamKind;      /* MPS_PES_* */
    int streamNo;        /* the number of the stream within its kind */
    int packetLength;
    int stdBufferSize;   /* P-STD buffer size, in bytes */
    int pts;             /* the presentation time stamp, bits 32 to 2 */
    int dts;             /* the decoding time stamp, same cut */
    int dataSize;        /* the packet's bytes after the header */
} MpsPesInf;

typedef struct MpsHn MpsHn;
typedef int (*MpsDecodeFn)(MpsHn *mps, unsigned char *pos, int n, int *len, int *flags);
typedef void (*MpsCbFn)(void *obj, int arg);
typedef void (*MpsSysHdFn)(void *obj, MpsSysHdInf *inf);

/* one 192-byte handle in Outbreak */
struct MpsHn {
    int stat;                 /* 0: MPS_HN_FREE or MPS_HN_USED */
    MpsErr err;               /* 4 */
    int pesSw;                /* 16: handed to the PES parser */
    MpsPackHd pack;           /* 20 */
    MpsSysHd sysHd;           /* 32: the last system header */
    MpsSysHd sysHdKind[3];    /* 64: the last system header of each kind */
    MpsPesInf pes;            /* 160: the last PES packet header */
};

/* the work area MPS_Init is given: the library's own error callback and the handles */
typedef struct MpsWork {
    MpsErr err;
    int nhn;
    MpsHn hn[1];
} MpsWork;

void UTY_MemcpyByte(void *dst, void *src, unsigned int n);
void UTY_MemcpyDword(void *dst, void *src, unsigned int n);
void UTY_MemsetByte(void *dst, char value, unsigned int count);
void UTY_MemsetDword(void *dst, int value, unsigned int count);
void mpsutl_Init(void);
void mpsutl_Finish(void);

void mpsdmx_Init(void);
void mpsdmx_Finish(void);
int mpsdmx_Decode(MpsHn *mps, unsigned char *pos, int n, int *len, int *flags);
int MPS_GetStartCodeKind(unsigned char *p);

int MPS_SetPesSw(MpsHn *mps, int sw);
void MPS_SetSysHdFn(MpsHn *mps, MpsSysHdFn fn, void *obj);
void MPS_SetAuxFn(MpsHn *mps, MpsCbFn fn, void *obj);
void MPS_SetPesFn(MpsHn *mps, MpsCbFn fn, void *obj);
int MPS_DecodeChunk(MpsHn *mps, unsigned char *pos, int n, int *len, MpsScKind *flags);
int MPS_IsMpeg1(unsigned char *buf, int size);

int MPS_GetPackHd(MpsHn *mps, MpsPackHd *out);
int MPS_GetSysHdOfKind(MpsHn *mps, MpsSysHd *out, int kind);
int MPS_GetSysHd(MpsHn *mps, MpsSysHd *out);
int MPS_GetPesInf(MpsHn *mps, MpsPesInf *out);
char *MPS_GetVersionStr(void);
int MPS_Init(int nhn, MpsWork *work);
int mpslib_InitLibWork(int nhn, MpsWork *work);
void MPS_Finish(void);
int MPS_SetErrFn(MpsHn *mps, MpsErrFn fn, void *obj);
int MPS_GetErrInf(MpsHn *mps, MpsErr *out);
MpsHn *MPS_Create(void);
int MPS_Destroy(MpsHn *mps);
int MPSLIB_CheckHn(MpsHn *mps);
int MPSLIB_SetErr(MpsHn *mps, int code);

#endif

#else
/* The CRI MPS (MPEG program stream demultiplexer) library: its handles and work area
 * (src/cri/mpsutl.c, mpsdmx.c, mps.c). */
#ifndef DW4_CRI_MPS_H
#define DW4_CRI_MPS_H
/* Outbreak's layout of the MPEG system stream parser's handle (from dw4/cri/mps.h, offsets from Outbreak's
 * code: mpslib_InitHn, MPS_GetPackHd, MPS_Finish): a 12-byte pack header with no MPEG-1 flag and a 192-byte
 * handle. Its members after the system headers aren't laid out from Outbreak's code yet. It uses mps.h's
 * include guard: a file includes it first, and mps.h then adds nothing. */

#define MPS_HN_FREE 1
#define MPS_HN_USED 2

/* start-code classes MPS_GetStartCodeKind returns */
typedef enum MpsScKind {
    MPS_SC_PACK = 0x10000,
    MPS_SC_SYSHDR = 0x20000,
    MPS_SC_PES = 0x40000,
    MPS_SC_END = 0x80000
} MpsScKind;

typedef int (*MpsErrFn)(void *obj);

/* an error callback and the last error code reported to it */
typedef struct MpsErr {
    MpsErrFn fn;
    void *obj;
    int code;
} MpsErr;

/* the fields of the last pack header */
typedef struct MpsPackHd {
    int scr[2];       /* 0: copied as one unaligned doubleword */
    int muxRate;      /* 8: in 50-byte units */
} MpsPackHd;

/* a system header: the fields of the last one parsed, one word each */
typedef struct MpsSysHd {
    int headerLength;
    int rateBound;       /* in 50-byte units */
    int audioBound;
    int videoBound;
    int fixedFlag;
    int cspsFlag;
    int audioLockFlag;   /* system_audio_lock_flag */
    int videoLockFlag;   /* system_video_lock_flag */
} MpsSysHd;

/* one stream entry of a system header: the P-STD buffer bound of a stream */
typedef struct MpsSysHdStream {
    unsigned char streamId;
    unsigned char bufferBoundScale;
    unsigned short bufferSizeBound;
} MpsSysHdStream;

#define MPS_SYSHD_MAX_STREAMS 48

/* what the system-header callback is given: the header fields, narrowed, and its stream entries */
typedef struct MpsSysHdInf {
    int rateBound;
    unsigned char audioBound;
    unsigned char fixedFlag;
    unsigned char cspsFlag;
    unsigned char audioLockFlag;
    unsigned char videoLockFlag;
    unsigned char videoBound;
    unsigned char packetRateRestrictionFlag;
    unsigned char reserved;
    int streamCount;
    MpsSysHdStream stream[MPS_SYSHD_MAX_STREAMS];
} MpsSysHdInf;

/* stream classes of a PES packet */
#define MPS_PES_AUDIO 0
#define MPS_PES_VIDEO 1
#define MPS_PES_PRIVATE 2
#define MPS_PES_PADDING 3
#define MPS_PES_OTHER 4

/* the fields of the last PES packet header (32 bytes in Outbreak: the time stamps are cut to 32 bits) */
typedef struct MpsPesInf {
    int streamId;
    int streamKind;      /* MPS_PES_* */
    int streamNo;        /* the number of the stream within its kind */
    int packetLength;
    int stdBufferSize;   /* P-STD buffer size, in bytes */
    int pts;             /* the presentation time stamp, bits 32 to 2 */
    int dts;             /* the decoding time stamp, same cut */
    int dataSize;        /* the packet's bytes after the header */
} MpsPesInf;

typedef struct MpsHn MpsHn;
typedef int (*MpsDecodeFn)(MpsHn *mps, unsigned char *pos, int n, int *len, int *flags);
typedef void (*MpsCbFn)(void *obj, int arg);
typedef void (*MpsSysHdFn)(void *obj, MpsSysHdInf *inf);

/* one 192-byte handle in Outbreak */
struct MpsHn {
    int stat;                 /* 0: MPS_HN_FREE or MPS_HN_USED */
    MpsErr err;               /* 4 */
    int pesSw;                /* 16: handed to the PES parser */
    MpsPackHd pack;           /* 20 */
    MpsSysHd sysHd;           /* 32: the last system header */
    MpsSysHd sysHdKind[3];    /* 64: the last system header of each kind */
    MpsPesInf pes;            /* 160: the last PES packet header */
};

/* the work area MPS_Init is given: the library's own error callback and the handles */
typedef struct MpsWork {
    MpsErr err;
    int nhn;
    MpsHn hn[1];
} MpsWork;

void UTY_MemcpyByte(void *dst, void *src, unsigned int n);
void UTY_MemcpyDword(void *dst, void *src, unsigned int n);
void UTY_MemsetByte(void *dst, char value, unsigned int count);
void UTY_MemsetDword(void *dst, int value, unsigned int count);
void mpsutl_Init(void);
void mpsutl_Finish(void);

void mpsdmx_Init(void);
void mpsdmx_Finish(void);
int mpsdmx_Decode(MpsHn *mps, unsigned char *pos, int n, int *len, int *flags);
int MPS_GetStartCodeKind(unsigned char *p);

int MPS_SetPesSw(MpsHn *mps, int sw);
void MPS_SetSysHdFn(MpsHn *mps, MpsSysHdFn fn, void *obj);
void MPS_SetAuxFn(MpsHn *mps, MpsCbFn fn, void *obj);
void MPS_SetPesFn(MpsHn *mps, MpsCbFn fn, void *obj);
int MPS_DecodeChunk(MpsHn *mps, unsigned char *pos, int n, int *len, MpsScKind *flags);
int MPS_IsMpeg1(unsigned char *buf, int size);

int MPS_GetPackHd(MpsHn *mps, MpsPackHd *out);
int MPS_GetSysHdOfKind(MpsHn *mps, MpsSysHd *out, int kind);
int MPS_GetSysHd(MpsHn *mps, MpsSysHd *out);
int MPS_GetPesInf(MpsHn *mps, MpsPesInf *out);
char *MPS_GetVersionStr(void);
int MPS_Init(int nhn, MpsWork *work);
int mpslib_InitLibWork(int nhn, MpsWork *work);
void MPS_Finish(void);
int MPS_SetErrFn(MpsHn *mps, MpsErrFn fn, void *obj);
int MPS_GetErrInf(MpsHn *mps, MpsErr *out);
MpsHn *MPS_Create(void);
int MPS_Destroy(MpsHn *mps);
int MPSLIB_CheckHn(MpsHn *mps);
int MPSLIB_SetErr(MpsHn *mps, int code);

#endif

#endif
