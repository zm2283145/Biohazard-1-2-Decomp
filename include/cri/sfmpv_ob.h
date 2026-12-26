#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef SFMPV_H
#define SFMPV_H
/* Outbreak's layout of the video driver's types (from dw4/cri/sfmpv.h, offsets from Outbreak's code:
 * sfmpv_InitFrmObj, sfmpv_SetFrmInf, SFMPVF_HoldFrm, SFMPVP_Create, SFMPV_Create). Its frames carry no time
 * record and no PTS (128 bytes, the 84-byte picture attributes of m2v_ob.h at 44), no first, second or
 * pending frame, and 88-byte frame information. It uses sfmpv.h's include guard: a file includes it
 * first, and sfmpv.h then adds nothing. */

#include "cri/m2v_ob.h"
#include "cri/sfd_ob.h"
#include "sdk/libmpeg.h"

typedef struct SfdPlanes {
    char *luma;
    char *chroma;
    char *base;
    short chromaStride;
    short lumaStride;
} SfdPlanes;

/* what one picture decode writes and predicts from (SDK SFMPV_MPVFRM) */
typedef struct SfdFrmPara {
    SfdPlanes ref[2];
    char *dst;
    M2vPicAtr *pic;
    int errcnt;              /* data errors in the picture (the frame's errcnt) */
    int rcvcnt;              /* errors recovered from */
} SfdFrmPara;

/* The user data of a sequence header. */
typedef struct SfdUserData {
    char data[512];
    int size;
} SfdUserData;

/* The video stream's analysis in the seek record: whether it is done, the time of its first picture, the
 * time state then and the first sequence header's user data (sfmpv_SetMpvHd), replayed after a seek. */
typedef struct SfdRecVideo {
    int valid;
    int time;
    int unit;
    SfdTimeRec stamp;
    SfdUserData user;
} SfdRecVideo;

/* A decoded frame of the video driver (RE4's SFMPV_FRM): its state, its locks, its buffer, its display
 * time and the counts handed out with it (MwsfdFrmObj's errcnt, rcvcnt, concat_cnt, time_per_file and
 * time), its picture user data and attributes, and its PTS. */
typedef struct SfdSlot {
    int state;               /* 0 */
    int refs;                /* 4 */
    void *buf;               /* 8: the frame's picture buffer */
    int ftime;               /* 12: the display time the frame is synchronised on */
    int tunit;               /* 16 */
    int errcnt;              /* 20 */
    int rcvcnt;              /* 24 */
    int concat_cnt;          /* 28 */
    int time_per_file;       /* 32 */
    int cat_time;            /* 36: the time with the files played before it */
    SfdSjChunk *blob;        /* 40 */
    M2vPicAtr info;          /* 44 */
} SfdSlot;

typedef struct SfdBufPool {
    char *base;
    int count;
    int size;
    SfdSjChunk slot[18];
} SfdBufPool;

/* The video decoder's parameters (SFD_SetMpvPara, SFD_SetMpvParaTbl; RE4's SFMPV_PARA): the reference
 * frame size and area, the largest picture, the frame buffer size, count and area. The areas are aligned to
 * 64 bytes when set. */
typedef struct SfdMpvCond {
    int rfb_width;
    int rfb_height;
    int max_width;
    int max_height;
    char *rfb_adr;
    int frm_width;
    int frm_height;
    int count;
    char *ta_adr;
} SfdMpvCond;

typedef struct SfdMpvWorkBufs {
    int w[2];
} SfdMpvWorkBufs;

typedef struct SfdMpvFrameBufs {
    int w[16];
} SfdMpvFrameBufs;

/* One time stamp of the IPU input ring (Sony's TimeStamp): cleared by viBufReset, read nowhere in SFD. */
typedef struct SfdIpuEntry {
    long long pts;       /* 0: TS_NONE (-1) when empty */
    long long dts;       /* 8 */
    int pos;             /* 16 */
    int len;             /* 20 */
} SfdIpuEntry;

/* One DMA tag quadword of the IPU input chain. */
typedef struct SfdDmaTag {
    long long tag;
    long long pad;
} SfdDmaTag;

/* The IPU input ring (Sony's vibuf.c, kept in sfmpvps2.c): the sector buffer and its DMA tags, the sectors
 * queued from headSct on, the bytes put and not yet queued, the saved DMA registers and the time stamps.
 * The saved-register names (d4Madr to ipuCtrl) are Sony's register names, worked out from the addresses
 * viBufStopDMA reads. */
typedef struct SfdIpuStream {
    void *base;
    SfdDmaTag *uncached;
    int sectors;
    int headSct;
    int queuedSct;
    int restBytes;
    int bytes;
    unsigned int d4Madr;  /* saved fast-copy channel 4's address (D4_MADR) */
    unsigned int d4Tadr;  /* its next copy order (D4_TADR) */
    unsigned int d4Qwc;   /* its count, 16-byte units (D4_QWC) */
    unsigned int d4Chcr;  /* its control value (D4_CHCR) */
    unsigned int d3Madr;  /* channel 3's address (D3_MADR) */
    unsigned int d3Qwc;   /* its count (D3_QWC) */
    unsigned int d3Chcr;  /* its control value (D3_CHCR) */
    unsigned int ipuBp;   /* the movie chip's bit position (IPU_BP) */
    unsigned int ipuCtrl; /* the chip's control register (IPU_CTRL) */
    int sema;
    int active;          /* 68: the DMA may be restarted */
    long long totalBytes; /* 72 */
    SfdIpuEntry *entries;
    int entryCount;
    int tsCount;         /* 88: time stamps held (Sony's count_ts) */
    int tsWrite;         /* 92: the next time stamp written (wt_ts) */
} SfdIpuStream;

/* The sceMpeg/IPU decoder's work (SDK sfd_mpvp.c), inside the video work. */
typedef struct SfdIpuCtl {
    int enabled;
    int pscNext;         /* 4: picture start codes found by the put before the last */
    int pscFound;        /* 8: found by the last put */
    int pscCount;        /* 12: picture start codes waiting in the ring */
    char tail0;          /* 16: the last three bytes put, for a start code across two puts */
    char tail1;
    char tail2;
    char f19;
    int endRequest; /* 20 */
    int endSent;    /* 24 */
    int stopped;
    int endMarked;            /* 1: an end mark closed the data (SFMPVP_Flush); name worked out from that */
    int pad36;
    sceMpeg mpeg;        /* 40 */
    SfdIpuStream stream; /* 112 */
    sceMpegCbDataError error; /* 208: the last error the decoder reported */
} SfdIpuCtl;


/* The PTS complement state (RE4's pts_tmpref, pts_ofst, pts_max and ptsent): the temporal reference of
 * the picture that carried the last PTS, the frames of the GOPs since, the furthest picture seen in this
 * GOP, and that PTS queue entry. */
typedef struct SfdPtsComp {  /* 24 bytes in Outbreak: no pad before the 12-byte queue entry */
    int tmpref;
    int ofst;
    int max;
    SfdItem ptsent;          /* 12 */
} SfdPtsComp;

/* The video driver's work (trn[2].hn, handle +9120; RE4's SFMPV_WORK). */
typedef struct SfdMpv {
    void *handle;
    SfdMpvCond cond;
    SfdMpvWorkBufs work;
    SfdMpvFrameBufs bufs;
    SfdSlot *current;
    unsigned int picstat;    /* 116: the decode state (2, 3, 5) */
    int dlmmask;             /* 120: the start codes the decoder accepts */
    int termflg;             /* 124 */
    int gopstat;             /* 128: SFMPVF_SetGopStat */
    int nskip;               /* 132: frames skipped in a row */
    int nconcat;             /* 136: files concatenated */
    M2vPicAtr pic;           /* 140 */
    int last_ngop;           /* 224: the GOP count of the last picture */
    int newgop;              /* 228: the picture starts a new GOP */
    int limit;               /* 232 */
    SfdPtsComp ptscomp;      /* 236 */
    int refidx_fwd;          /* 260: the forward and backward reference planes */
    int refidx_bwd;          /* 264 */
    SfdPlanes planes[2];     /* 268 */
    SfdSlot *first;          /* 300: the two reference frames of the frame-buffer mode (the picture set-up below pendfrm uses); */
    SfdSlot *second;         /* 304: Outbreak's work has no skipret or dlmwait after pendfrm as DW4's has */
    SfdSlot *pendfrm;        /* 308: the frame whose second field has not come yet (sfmpv_DecodeFrm sets it, sfmpv_IsSkip tests it) */
    int slotCount;           /* 312 */
    SfdSlot slots[16];       /* 316 */
    SfdBufPool pool;         /* 2364 */
    SfdIpuCtl ipu;           /* 2520 */
} SfdMpv;                    /* 2736 bytes in Outbreak */

/* The MPEG picture type of a frame handed out (MWSFD converts it with mwl_convPtypeFromSFD). */
typedef enum SfdPicType {
    SFD_PICTYPE_I = 1,
    SFD_PICTYPE_P = 2,
    SFD_PICTYPE_B = 3
} SfdPicType;

/* The siting of the chroma samples against the luma, horizontally and vertically: the M2V decoder
 * reports 0 horizontally and 1 vertically (MPEG-2 4:2:0), the MPEG-1 decoder 1 and 1. An enum of
 * its own in CRI's header. */
typedef enum SfdChromaPos {
    SFD_CHROMAPOS_COSITED = 0,
    SFD_CHROMAPOS_CENTRE = 1
} SfdChromaPos;

typedef struct SfdFrameDetail {
    int strmType;                       /* 72: 1 MPEG-1, 2 MPEG-2 (from the chroma siting) */
    char pad76[4];
    long long pts;                      /* 80 */
    int picture_structure;              /* 88 */
    int chroma_format;                  /* 92 */
    int bit_rate;                       /* 96 */
    int vbv_buffer_size;                /* 100 */
    unsigned short display_horizontal_size; /* 104 */
    unsigned short display_vertical_size;   /* 106 */
    signed char progressive_frame;      /* 108 */
    signed char top_field_first;        /* 109 */
    signed char repeat_first_field;     /* 110 */
    unsigned char aspect_ratio_information; /* 111 */
    unsigned char constrained_parameters_flag; /* 112 */
    unsigned char frame_rate_extension_n; /* 113 */
    unsigned char frame_rate_extension_d; /* 114 */
    unsigned char profile_and_level_indication; /* 115 */
    unsigned char progressive_sequence; /* 116 */
    unsigned char low_delay;            /* 117 */
    unsigned char video_format;         /* 118 */
    unsigned char colour_description;   /* 119 */
    unsigned char colour_primaries;     /* 120 */
    unsigned char transfer_characteristics; /* 121 */
    unsigned char matrix_coefficients;  /* 122 */
    char pad123[5];
} SfdFrameDetail;

/* The frame information handed to the application. Its fields are enums, pointers and a union as
 * in CRI's header: the details from 72 on are also the seven words MWSFD hands on unchanged, and
 * a store through the union conflicts with every load. The counts at 36..52 become MwsfdFrmObj's
 * errcnt, rcvcnt, concat_cnt, time_per_file and time. */
typedef struct SfdFrameInfo {
    int width;               /* 0 */
    int height;              /* 4 */
    int x_mb;                /* 8 */
    int y_mb;                /* 12 */
    SfdPicType picType;      /* 16 */
    int time;                /* 20: the frame's time */
    int unit;                /* 24 */
    SfdBufFmt bufFmt;        /* 28 */
    void *buf;               /* 32 */
    int errcnt;              /* 36 */
    int rcvcnt;              /* 40 */
    int concat_cnt;          /* 44 */
    int time_per_file;       /* 48 */
    int cat_time;            /* 52 */
    SfdSjChunk *picUsr;      /* 56 */
    M2vPicStruct picture_structure;  /* 60: the picture attributes from picture_structure on */
    M2vChromaFormat chroma_format;   /* 64 */
    int progressive_frame;   /* 68 */
    int top_field_first;     /* 72 */
    int repeat_first_field;  /* 76 */
    SfdChromaPos rsv[2];     /* 80: the chroma sample positions, across and down (MwsfdPicInf takes them) */
} SfdFrameInfo;

/* A frame of the handle's frame buffer: whether it is handed out, and the information handed out with it. */
typedef struct SfdVfrm {
    int used;                /* 0 */
    SfdFrameInfo inf;        /* 4 */
} SfdVfrm;                   /* 92 bytes in Outbreak */

#endif

#else
#ifndef SFMPV_H
#define SFMPV_H
/* Outbreak's layout of the video driver's types (from dw4/cri/sfmpv.h, offsets from Outbreak's code:
 * sfmpv_InitFrmObj, sfmpv_SetFrmInf, SFMPVF_HoldFrm, SFMPVP_Create, SFMPV_Create). Its frames carry no time
 * record and no PTS (128 bytes, the 84-byte picture attributes of m2v_ob.h at 44), no first, second or
 * pending frame, and 88-byte frame information. It uses sfmpv.h's include guard: a file includes it
 * first, and sfmpv.h then adds nothing. */

#include "cri/m2v_ob.h"
#include "cri/sfd_ob.h"
#include "sdk/libmpeg.h"

typedef struct SfdPlanes {
    char *luma;
    char *chroma;
    char *base;
    short chromaStride;
    short lumaStride;
} SfdPlanes;

/* what one picture decode writes and predicts from (SDK SFMPV_MPVFRM) */
typedef struct SfdFrmPara {
    SfdPlanes ref[2];
    char *dst;
    M2vPicAtr *pic;
    int errcnt;              /* data errors in the picture (the frame's errcnt) */
    int rcvcnt;              /* errors recovered from */
} SfdFrmPara;

/* The user data of a sequence header. */
typedef struct SfdUserData {
    char data[512];
    int size;
} SfdUserData;

/* The video stream's analysis in the seek record: whether it is done, the time of its first picture, the
 * time state then and the first sequence header's user data (sfmpv_SetMpvHd), replayed after a seek. */
typedef struct SfdRecVideo {
    int valid;
    int time;
    int unit;
    SfdTimeRec stamp;
    SfdUserData user;
} SfdRecVideo;

/* A decoded frame of the video driver (RE4's SFMPV_FRM): its state, its locks, its buffer, its display
 * time and the counts handed out with it (MwsfdFrmObj's errcnt, rcvcnt, concat_cnt, time_per_file and
 * time), its picture user data and attributes, and its PTS. */
typedef struct SfdSlot {
    int state;               /* 0 */
    int refs;                /* 4 */
    void *buf;               /* 8: the frame's picture buffer */
    int ftime;               /* 12: the display time the frame is synchronised on */
    int tunit;               /* 16 */
    int errcnt;              /* 20 */
    int rcvcnt;              /* 24 */
    int concat_cnt;          /* 28 */
    int time_per_file;       /* 32 */
    int cat_time;            /* 36: the time with the files played before it */
    SfdSjChunk *blob;        /* 40 */
    M2vPicAtr info;          /* 44 */
} SfdSlot;

typedef struct SfdBufPool {
    char *base;
    int count;
    int size;
    SfdSjChunk slot[18];
} SfdBufPool;

/* The video decoder's parameters (SFD_SetMpvPara, SFD_SetMpvParaTbl; RE4's SFMPV_PARA): the reference
 * frame size and area, the largest picture, the frame buffer size, count and area. The areas are aligned to
 * 64 bytes when set. */
typedef struct SfdMpvCond {
    int rfb_width;
    int rfb_height;
    int max_width;
    int max_height;
    char *rfb_adr;
    int frm_width;
    int frm_height;
    int count;
    char *ta_adr;
} SfdMpvCond;

typedef struct SfdMpvWorkBufs {
    int w[2];
} SfdMpvWorkBufs;

typedef struct SfdMpvFrameBufs {
    int w[16];
} SfdMpvFrameBufs;

/* One time stamp of the IPU input ring (Sony's TimeStamp): cleared by viBufReset, read nowhere in SFD. */
typedef struct SfdIpuEntry {
    long long pts;       /* 0: TS_NONE (-1) when empty */
    long long dts;       /* 8 */
    int pos;             /* 16 */
    int len;             /* 20 */
} SfdIpuEntry;

/* One DMA tag quadword of the IPU input chain. */
typedef struct SfdDmaTag {
    long long tag;
    long long pad;
} SfdDmaTag;

/* The IPU input ring (Sony's vibuf.c, kept in sfmpvps2.c): the sector buffer and its DMA tags, the sectors
 * queued from headSct on, the bytes put and not yet queued, the saved DMA registers and the time stamps. */
typedef struct SfdIpuStream {
    void *base;
    SfdDmaTag *uncached;
    int sectors;
    int headSct;
    int queuedSct;
    int restBytes;
    int bytes;
    unsigned int r28;
    unsigned int r32;
    unsigned int r36;
    unsigned int r40;
    unsigned int r44;
    unsigned int r48;
    unsigned int r52;
    unsigned int r56;
    unsigned int r60;
    int sema;
    int active;          /* 68: the DMA may be restarted */
    long long totalBytes; /* 72 */
    SfdIpuEntry *entries;
    int entryCount;
    int tsCount;         /* 88: time stamps held (Sony's count_ts) */
    int tsWrite;         /* 92: the next time stamp written (wt_ts) */
} SfdIpuStream;

/* The sceMpeg/IPU decoder's work (SDK sfd_mpvp.c), inside the video work. */
typedef struct SfdIpuCtl {
    int enabled;
    int pscNext;         /* 4: picture start codes found by the put before the last */
    int pscFound;        /* 8: found by the last put */
    int pscCount;        /* 12: picture start codes waiting in the ring */
    char tail0;          /* 16: the last three bytes put, for a start code across two puts */
    char tail1;
    char tail2;
    char f19;
    int endRequest; /* 20 */
    int endSent;    /* 24 */
    int stopped;
    int value;
    int pad36;
    sceMpeg mpeg;        /* 40 */
    SfdIpuStream stream; /* 112 */
    sceMpegCbDataError error; /* 208: the last error the decoder reported */
} SfdIpuCtl;


/* The PTS complement state (RE4's pts_tmpref, pts_ofst, pts_max and ptsent): the temporal reference of
 * the picture that carried the last PTS, the frames of the GOPs since, the furthest picture seen in this
 * GOP, and that PTS queue entry. */
typedef struct SfdPtsComp {  /* 24 bytes in Outbreak: no pad before the 12-byte queue entry */
    int tmpref;
    int ofst;
    int max;
    SfdItem ptsent;          /* 12 */
} SfdPtsComp;

/* The video driver's work (trn[2].hn, handle +9120; RE4's SFMPV_WORK). */
typedef struct SfdMpv {
    void *handle;
    SfdMpvCond cond;
    SfdMpvWorkBufs work;
    SfdMpvFrameBufs bufs;
    SfdSlot *current;
    unsigned int picstat;    /* 116: the decode state (2, 3, 5) */
    int dlmmask;             /* 120: the start codes the decoder accepts */
    int termflg;             /* 124 */
    int gopstat;             /* 128: SFMPVF_SetGopStat */
    int nskip;               /* 132: frames skipped in a row */
    int nconcat;             /* 136: files concatenated */
    M2vPicAtr pic;           /* 140 */
    int last_ngop;           /* 224: the GOP count of the last picture */
    int newgop;              /* 228: the picture starts a new GOP */
    int limit;               /* 232 */
    SfdPtsComp ptscomp;      /* 236 */
    int refidx_fwd;          /* 260: the forward and backward reference planes */
    int refidx_bwd;          /* 264 */
    SfdPlanes planes[2];     /* 268 */
    SfdSlot *first;          /* 300: the two reference frames of the frame-buffer mode (the picture set-up below pendfrm uses); */
    SfdSlot *second;         /* 304: Outbreak's work has no skipret or dlmwait after pendfrm as DW4's has */
    SfdSlot *pendfrm;        /* 308: the frame whose second field has not come yet (sfmpv_DecodeFrm sets it, sfmpv_IsSkip tests it) */
    int slotCount;           /* 312 */
    SfdSlot slots[16];       /* 316 */
    SfdBufPool pool;         /* 2364 */
    SfdIpuCtl ipu;           /* 2520 */
} SfdMpv;                    /* 2736 bytes in Outbreak */

/* The MPEG picture type of a frame handed out (MWSFD converts it with mwl_convPtypeFromSFD). */
typedef enum SfdPicType {
    SFD_PICTYPE_I = 1,
    SFD_PICTYPE_P = 2,
    SFD_PICTYPE_B = 3
} SfdPicType;

/* The siting of the chroma samples against the luma, horizontally and vertically: the M2V decoder
 * reports 0 horizontally and 1 vertically (MPEG-2 4:2:0), the MPEG-1 decoder 1 and 1. An enum of
 * its own in CRI's header. */
typedef enum SfdChromaPos {
    SFD_CHROMAPOS_COSITED = 0,
    SFD_CHROMAPOS_CENTRE = 1
} SfdChromaPos;

typedef struct SfdFrameDetail {
    int strmType;                       /* 72: 1 MPEG-1, 2 MPEG-2 (from the chroma siting) */
    char pad76[4];
    long long pts;                      /* 80 */
    int picture_structure;              /* 88 */
    int chroma_format;                  /* 92 */
    int bit_rate;                       /* 96 */
    int vbv_buffer_size;                /* 100 */
    unsigned short display_horizontal_size; /* 104 */
    unsigned short display_vertical_size;   /* 106 */
    signed char progressive_frame;      /* 108 */
    signed char top_field_first;        /* 109 */
    signed char repeat_first_field;     /* 110 */
    unsigned char aspect_ratio_information; /* 111 */
    unsigned char constrained_parameters_flag; /* 112 */
    unsigned char frame_rate_extension_n; /* 113 */
    unsigned char frame_rate_extension_d; /* 114 */
    unsigned char profile_and_level_indication; /* 115 */
    unsigned char progressive_sequence; /* 116 */
    unsigned char low_delay;            /* 117 */
    unsigned char video_format;         /* 118 */
    unsigned char colour_description;   /* 119 */
    unsigned char colour_primaries;     /* 120 */
    unsigned char transfer_characteristics; /* 121 */
    unsigned char matrix_coefficients;  /* 122 */
    char pad123[5];
} SfdFrameDetail;

/* The frame information handed to the application. Its fields are enums, pointers and a union as
 * in CRI's header: the details from 72 on are also the seven words MWSFD hands on unchanged, and
 * a store through the union conflicts with every load. The counts at 36..52 become MwsfdFrmObj's
 * errcnt, rcvcnt, concat_cnt, time_per_file and time. */
typedef struct SfdFrameInfo {
    int width;               /* 0 */
    int height;              /* 4 */
    int x_mb;                /* 8 */
    int y_mb;                /* 12 */
    SfdPicType picType;      /* 16 */
    int time;                /* 20: the frame's time */
    int unit;                /* 24 */
    SfdBufFmt bufFmt;        /* 28 */
    void *buf;               /* 32 */
    int errcnt;              /* 36 */
    int rcvcnt;              /* 40 */
    int concat_cnt;          /* 44 */
    int time_per_file;       /* 48 */
    int cat_time;            /* 52 */
    SfdSjChunk *picUsr;      /* 56 */
    M2vPicStruct picture_structure;  /* 60: the picture attributes from picture_structure on */
    M2vChromaFormat chroma_format;   /* 64 */
    int progressive_frame;   /* 68 */
    int top_field_first;     /* 72 */
    int repeat_first_field;  /* 76 */
    SfdChromaPos rsv[2];     /* 80: the chroma sample positions, across and down (MwsfdPicInf takes them) */
} SfdFrameInfo;

/* A frame of the handle's frame buffer: whether it is handed out, and the information handed out with it. */
typedef struct SfdVfrm {
    int used;                /* 0 */
    SfdFrameInfo inf;        /* 4 */
} SfdVfrm;                   /* 92 bytes in Outbreak */

#endif

#endif
