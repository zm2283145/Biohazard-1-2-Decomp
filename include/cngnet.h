#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > cngnet.h */
#ifndef CNGNET_H
#define CNGNET_H

/* The Capcom network library's in-game session ("Cng") and its message buffers, as Monster Hunter's decomp lays
   them out. Include after the project's types. */

/* The library's own true and false. They are enum constants, not the numbers 1 and 0: where a condition picks one
   of them, the compiler selects with a branch or a movn instead of comparing (CngRecvMsg, CngSessionStart_online).
   The names are ours. */
typedef enum CngBool {
    CNG_FALSE,
    CNG_TRUE
} CngBool;

/* A message buffer: bytes are appended at wr and read back from rd. */
typedef struct CNGMSG {
    s8 x00;             /* cleared by CngNet_MSG_Clear */
    u8 pad01[3];
    s32 rd;             /* 0x04 read offset */
    u8 *base;           /* 0x08 */
    s32 wr;             /* 0x0C write offset */
    s32 cap;            /* 0x10 capacity */
} CNGMSG;               /* 0x14 */

/* CCnNetMsg: the same buffer as a class of the lobby code, one word longer. */
typedef struct CCnNetMsg {
    s32 x00;
    s32 rd;             /* 0x04 read position */
    u8 *buf;            /* 0x08 */
    s32 size;           /* 0x0C bytes stored */
    s32 cap;            /* 0x10 capacity */
    s32 x14;            /* 0x14 cleared by CnClear / CnReadTop */
} CCnNetMsg;            /* 0x18 */

/* The online library's state (cng_net_lib_w). */
typedef struct CNGLIB {
    u8 state;           /* 0x00 last status from CnInetNetworkAveTcpPoll */
    u8 on;              /* 0x01 */
    u8 x02;             /* 0x02 */
    u8 pad03[5];
    s32 x08;            /* 0x08 */
} CNGLIB;

/* The peer-to-peer session. */
typedef struct CNGP2P {
    s32 state;          /* 0x00 0 idle .. 3 running, 5 error */
    CNGMSG rxm;         /* 0x04 */
    CNGMSG txm;         /* 0x18 */
    CNGMSG usrm;        /* 0x2C */
    s32 me;             /* 0x40 own player number, also the connect id (-1 before the session starts) */
    s8 isHost;          /* 0x44 1 when we are player 0, the host */
    u8 pad45[3];
    s32 num;            /* 0x48 players */
    s32 order[8];       /* 0x4C the players in order: order[i] = i */
    f32 start;          /* 0x6C the network time the session started */
    f32 elapsed;        /* 0x70 seconds since then, as of the last poll */
    f32 delta;          /* 0x74 seconds between the last two polls */
    u8 pad78[4];
    char ip[0x100];     /* 0x7C host ip */
    s32 x17C;
} CNGP2P;               /* 0x180 */

/* The packet queue over a session ("AQ"). */
typedef struct CNGAQ {
    CNGMSG rxm;         /* 0x00 */
    CNGMSG txm;         /* 0x14 */
    CNGP2P p2p;         /* 0x28 */
    u8 *cmdBuf;         /* 0x1A8 the buffer of commands to send */
    u8 *cmdNext;        /* 0x1AC its next free entry (0: none) */
    u16 cmdSize;        /* 0x1B0 its size in bytes */
    u8 pad1B2[2];
    u16 esize;          /* 0x1B4 the size of one entry */
    u8 *sbuf;           /* 0x1B8 send image buffer */
    u8 *scur;           /* 0x1BC */
    u16 ssize;          /* 0x1C0 */
    u8 pad1C2[2];
    u8 cnt;             /* 0x1C4 packets queued */
    u8 pad1C5[3];
    s32 bytes;          /* 0x1C8 bytes queued */
    s16 x1CC;           /* 0x1CC */
    u8 dropUserId;      /* 0x1CE the player who last disconnected */
    u8 pad1CF[0x1E0 - 0x1CF];
    u16 dropPolls;      /* 0x1E0 polls since the last send made while the traffic allowed it (see drop) */
    u8 pad1E2[6];
    u16 drop;           /* 0x1E8 drop-out count */
    u8 pad1EA[6];
} CNGAQ;                /* 0x1F0 */

#endif

#else
#ifndef CNGNET_H
#define CNGNET_H

/* The Capcom network library's in-game session ("Cng") and its message buffers, as Monster Hunter's decomp lays
   them out. Include after the project's types. */

/* A message buffer: bytes are appended at wr and read back from rd. */
typedef enum CngBool {
    CNG_FALSE,
    CNG_TRUE
} CngBool;

typedef struct CNGMSG {
    s8 x00;             /* cleared by CngNet_MSG_Clear */
    u8 pad01[3];
    s32 rd;             /* 0x04 read offset */
    u8 *base;           /* 0x08 */
    s32 wr;             /* 0x0C write offset */
    s32 cap;            /* 0x10 capacity */
} CNGMSG;               /* 0x14 */

/* CCnNetMsg: the same buffer as a class of the lobby code, one word longer. */
typedef struct CCnNetMsg {
    s32 x00;
    s32 rd;             /* 0x04 read position */
    u8 *buf;            /* 0x08 */
    s32 size;           /* 0x0C bytes stored */
    s32 cap;            /* 0x10 capacity */
    s32 x14;            /* 0x14 cleared by CnClear / CnReadTop */
} CCnNetMsg;            /* 0x18 */

/* The online library's state (cng_net_lib_w). */
typedef struct CNGLIB {
    u8 state;           /* 0x00 last status from CnInetNetworkAveTcpPoll */
    u8 on;              /* 0x01 */
    u8 x02;             /* 0x02 */
    u8 pad03[5];
    s32 x08;            /* 0x08 */
} CNGLIB;

/* The peer-to-peer session. */
typedef struct CNGP2P {
    s32 state;          /* 0x00 0 idle .. 3 running, 5 error */
    CNGMSG rxm;         /* 0x04 */
    CNGMSG txm;         /* 0x18 */
    CNGMSG usrm;        /* 0x2C */
    s32 me;             /* 0x40 own player number, also the connect id (-1 before the session starts) */
    s8 isHost;          /* 0x44 1 when we are player 0, the host */
    u8 pad45[3];
    s32 num;            /* 0x48 players */
    s32 order[8];       /* 0x4C the players in order: order[i] = i */
    f32 start;          /* 0x6C the network time the session started */
    f32 elapsed;        /* 0x70 seconds since then, as of the last poll */
    f32 delta;          /* 0x74 seconds between the last two polls */
    u8 pad78[4];
    char ip[0x100];     /* 0x7C host ip */
    s32 x17C;
} CNGP2P;               /* 0x180 */

/* The packet queue over a session ("AQ"). */
typedef struct CNGAQ {
    CNGMSG rxm;         /* 0x00 */
    CNGMSG txm;         /* 0x14 */
    CNGP2P p2p;         /* 0x28 */
    u8 *rbuf;           /* 0x1A8 receive packet buffer */
    u8 *rcur;           /* 0x1AC next free slot (0: none) */
    u16 rsize;          /* 0x1B0 total size */
    u8 pad1B2[2];
    u16 esize;          /* 0x1B4 slot size */
    u8 *sbuf;           /* 0x1B8 send image buffer */
    u8 *scur;           /* 0x1BC */
    u16 ssize;          /* 0x1C0 */
    u8 pad1C2[2];
    u8 cnt;             /* 0x1C4 packets queued */
    u8 pad1C5[3];
    s32 bytes;          /* 0x1C8 bytes queued */
    s16 x1CC;           /* 0x1CC */
    u8 dropUserId;      /* 0x1CE the player who last disconnected */
    u8 pad1CF[0x1E0 - 0x1CF];
    u16 dropPolls;      /* 0x1E0 polls since the last send made while the traffic allowed it (see drop) */
    u8 pad1E2[6];
    u16 drop;           /* 0x1E8 drop-out count */
    u8 pad1EA[6];
} CNGAQ;                /* 0x1F0 */

#endif

#endif
