#ifdef UPSTREAM_F2_PORT
/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* (Outbreak's layout, from dw4/cri/sfdply.h with sfd_ob.h's and sfmpv_ob.h's types; offsets from Outbreak's
 * code. It uses sfdply.h's include guard.)
 * The SFD handle (SFD_Create): the one object every SFD file reads, with the seek record it is given. */
#ifndef DW4_CRI_SFDPLY_H
#define DW4_CRI_SFDPLY_H

#include "cri/sj.h"
#include "cri/sfd_ob.h"
#include "cri/sfmpv_ob.h"

typedef struct SfdPly SfdPly;

typedef struct SfdRec SfdRec;

/* A seek request (SFD_Seek): the time to seek to, -3 for none, and its unit. */
typedef struct SfdRecSub {
    int rsv;       /* 0: cleared by SFSEE_InitHn, copied with the request, read nowhere */
    int time;
    int unit;
} SfdRecSub;

/* The seek record of a handle (SFD_EntrySeek) and the request kept with it. */
typedef struct SfdRecSlot {
    SfdRec *rec;   /* 0 */
    SfdRecSub sub; /* 4 */
} SfdRecSlot;

/* The pack and system headers of the video and the audio stream, kept for seeking. */
typedef struct SfdSysHd {
    char data[2][176];   /* 0 */
    int len[2];          /* 352 */
} SfdSysHd;

/* The system stream analysis kept in the seek record (sfmps.c, sfd_mps.c in RE4's library): the byte
 * rate, the streams of the system header, the first time stamps and stream ids, and the headers. */
typedef struct SfdRecSys {     /* 396 bytes in Outbreak: its time stamps are 32-bit */
    int valid;            /* 0: analysed */
    int time;             /* 4: bytes per unit */
    int unit;             /* 8 */
    int nvid;             /* 12: video streams of the system header */
    int naud;             /* 16: audio streams */
    int scrBase;          /* 20 */
    int ptsMin;           /* 24 */
    int stmidVid;         /* 28: the first video stream id */
    int stmidAud;         /* 32: the first audio stream id */
    SfdSysHd syshd;       /* 36 */
} SfdRecSys;

/* The audio stream's analysis. */
typedef struct SfdRecAudio {
    int valid;
    int time;
    int unit;
    int nch;
    int sfreq;
    int nsmpl;
} SfdRecAudio;

/* The seek record SFD_EntrySeek hands a handle (sfdrec.c): the header and stream analysis of the movie,
 * then the totals the application sets. The names learntSize to posTable are worked out from their use. */
struct SfdRec {                   /* 3524 bytes in Outbreak */
    int state;                    /* 0 */
    int time;                     /* 4 */
    int unit;                     /* 8 */
    SfdHdrInf hdrInf;             /* 12 */
    SfdRecSys sys;                /* 2208 */
    char pad2604[152];
    SfdRecVideo video;            /* 2756 */
    SfdRecAudio audio;            /* 3324 */
    char pad3348[128];
    int derived;                  /* 3476 */
    int learntSize;               /* 3480: the size in bytes, learnt by playing the movie to its end */
    int learntTime;               /* 3484: the length, learnt the same way (-8: not known) */
    int learntUnit;               /* 3488: its counts a second */
    int hasVideo;                 /* 3492: 1: the movie has pictures, 0: not, -1: not known yet */
    int hasAudio;                 /* 3496: 1: the movie has sound, 0: not, -1: not known yet */
    int posTable;                 /* 3500: a game-supplied table of file places; 0 for none */
    int fsize;                    /* 3504: SFD_SetFileSize */
    int tottime;                  /* 3508: SFD_SetTotTime */
    int tunit;                    /* 3512 */
    int byterate;                 /* 3516: SFD_SetByteRate */
    int seekpos;                  /* 3520: SFD_SetSeekPos */
};

/* The SFD handle: the creation parameters, the play state, the movie's header and information, the
 * conditions, the time work, the buffers and frames, the stream graph with the system, video, audio and
 * output modules' work, the seek record and the server statistics. */
struct SfdPly {                   /* 11136 bytes in Outbreak */
    SfdCrePrm cre;               /* 0 */
    volatile int pending;        /* 68: set by a change the server has to see (volatile: its store stays put) */
    int stat;                    /* 72 */
    int reqStat;                 /* 76 */
    int pause;                   /* 80 */
    int pauseCnt;                /* 84 */
    char pad88[32];
    SfdHdrInf hdr;               /* 120 */
    SfdMvInf mvInf;              /* 2316 */
    SfdPlyInf plyInf;            /* 2380 */
    SfdErrInf err;               /* 2444 */
    int cond[SFD_COND_NUM];      /* 2464 */
    int cond2[SFD_COND_NUM];     /* 2864: the conditions a reset restores */
    SfdTim tim;                  /* 3264 */
    SfdBufEnt buf[8];            /* 4416 */
    SfdVfrm vfrm[16];            /* 5344 */
    SfdTrnSlot trn[9];           /* 6816 */
    SfdMpsPrm mps;               /* 7428: SFMPS_Create */
    char pad7764[172];           /* the system stream work is 336 bytes in Outbreak */
    SfdMpv mpv;                  /* 7936: SFMPV_Create */
    SfdAdxCtx adxt;              /* 10672: set up by Sofdec_audio_create_or_reuse_ADXT_and_install_child_interface_candidate */
    char pad10752[92];
    SfdAoap aoap;                /* 10844 */
    char pad10868[4];
    SfainfList uo;               /* 10872 */
    char pad10924[4];
    SfdRecSlot see;              /* 10928 */
    SfdTmrInf tmr;               /* 10944 */
};

#endif

#else
/* (Outbreak's layout, from dw4/cri/sfdply.h with sfd_ob.h's and sfmpv_ob.h's types; offsets from Outbreak's
 * code. It uses sfdply.h's include guard.)
 * The SFD handle (SFD_Create): the one object every SFD file reads, with the seek record it is given. */
#ifndef DW4_CRI_SFDPLY_H
#define DW4_CRI_SFDPLY_H

#include "cri/sj.h"
#include "cri/sfd_ob.h"
#include "cri/sfmpv_ob.h"

typedef struct SfdPly SfdPly;

typedef struct SfdRec SfdRec;

/* A seek request (SFD_Seek): the time to seek to, -3 for none, and its unit. */
typedef struct SfdRecSub {
    int rsv;       /* 0: cleared by SFSEE_InitHn, copied with the request, read nowhere */
    int time;
    int unit;
} SfdRecSub;

/* The seek record of a handle (SFD_EntrySeek) and the request kept with it. */
typedef struct SfdRecSlot {
    SfdRec *rec;   /* 0 */
    SfdRecSub sub; /* 4 */
} SfdRecSlot;

/* The pack and system headers of the video and the audio stream, kept for seeking. */
typedef struct SfdSysHd {
    char data[2][176];   /* 0 */
    int len[2];          /* 352 */
} SfdSysHd;

/* The system stream analysis kept in the seek record (sfmps.c, sfd_mps.c in RE4's library): the byte
 * rate, the streams of the system header, the first time stamps and stream ids, and the headers. */
typedef struct SfdRecSys {     /* 396 bytes in Outbreak: its time stamps are 32-bit */
    int valid;            /* 0: analysed */
    int time;             /* 4: bytes per unit */
    int unit;             /* 8 */
    int nvid;             /* 12: video streams of the system header */
    int naud;             /* 16: audio streams */
    int scrBase;          /* 20 */
    int ptsMin;           /* 24 */
    int stmidVid;         /* 28: the first video stream id */
    int stmidAud;         /* 32: the first audio stream id */
    SfdSysHd syshd;       /* 36 */
} SfdRecSys;

/* The audio stream's analysis. */
typedef struct SfdRecAudio {
    int valid;
    int time;
    int unit;
    int nch;
    int sfreq;
    int nsmpl;
} SfdRecAudio;

/* The seek record SFD_EntrySeek hands a handle (sfdrec.c): the header and stream analysis of the movie,
 * then the totals the application sets. */
struct SfdRec {                   /* 3524 bytes in Outbreak */
    int state;                    /* 0 */
    int time;                     /* 4 */
    int unit;                     /* 8 */
    SfdHdrInf hdrInf;             /* 12 */
    SfdRecSys sys;                /* 2208 */
    char pad2604[152];
    SfdRecVideo video;            /* 2756 */
    SfdRecAudio audio;            /* 3324 */
    char pad3348[128];
    int derived;                  /* 3476 */
    int default_value;            /* 3480 */
    int default_divisor;          /* 3484 */
    int default_scale;            /* 3488 */
    int id3512;                   /* 3492 */
    int id3516;                   /* 3496 */
    int delegate;                 /* 3500 */
    int fsize;                    /* 3504: SFD_SetFileSize */
    int tottime;                  /* 3508: SFD_SetTotTime */
    int tunit;                    /* 3512 */
    int byterate;                 /* 3516: SFD_SetByteRate */
    int seekpos;                  /* 3520: SFD_SetSeekPos */
};

/* The SFD handle: the creation parameters, the play state, the movie's header and information, the
 * conditions, the time work, the buffers and frames, the stream graph with the system, video, audio and
 * output modules' work, the seek record and the server statistics. */
struct SfdPly {                   /* 11136 bytes in Outbreak */
    SfdCrePrm cre;               /* 0 */
    int pending;                 /* 68: set by a change the server has to see */
    int stat;                    /* 72 */
    int reqStat;                 /* 76 */
    int pause;                   /* 80 */
    int pauseCnt;                /* 84 */
    char pad88[32];
    SfdHdrInf hdr;               /* 120 */
    SfdMvInf mvInf;              /* 2316 */
    SfdPlyInf plyInf;            /* 2380 */
    SfdErrInf err;               /* 2444 */
    int cond[SFD_COND_NUM];      /* 2464 */
    int cond2[SFD_COND_NUM];     /* 2864: the conditions a reset restores */
    SfdTim tim;                  /* 3264 */
    SfdBufEnt buf[8];            /* 4416 */
    SfdVfrm vfrm[16];            /* 5344 */
    SfdTrnSlot trn[9];           /* 6816 */
    SfdMpsPrm mps;               /* 7428: SFMPS_Create */
    char pad7764[172];           /* the system stream work is 336 bytes in Outbreak */
    SfdMpv mpv;                  /* 7936: SFMPV_Create */
    SfdAdxCtx adxt;              /* 10672: func_001654B8 (SFADXT_Create) */
    char pad10752[92];
    SfdAoap aoap;                /* 10844 */
    char pad10868[4];
    SfainfList uo;               /* 10872 */
    char pad10924[4];
    SfdRecSlot see;              /* 10928 */
    SfdTmrInf tmr;               /* 10944 */
};

#endif

#endif
