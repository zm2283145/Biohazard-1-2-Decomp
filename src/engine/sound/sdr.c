/* BOTH GAMES | engine > sound > sdr.c */
/* SDR: the EE side of the Tamsoft Sound Driver (TSNDDRV.IRX on the IOP). Commands go over
   two SIF RPC channels: TSNDDRV_DEV sends commands, TSNDGET_DEV reads the driver's state. */
#include "kernel.h"
#include "sce.h"
#include "system.h"

extern u8 D_00295C34[];

typedef struct {
    u32 pkt_addr;
    u32 rpc_id;
    s32 sema_id;
    u32 mode;
    u32 command;
    void *buff;
    void *cbuff;
    void (*end_function)(void *);
    void *end_param;
    void *server;           /* 0x24: set once the IOP side answers */
} sceSifClientData;

s32 sceSifBindRpc(sceSifClientData *cd, u32 rpc_number, u32 mode);
s32 sceSifCallRpc(sceSifClientData *cd, u32 fno, u32 mode, void *send, s32 ssize, void *recv, s32 rsize,
                  void (*end_func)(void *), void *end_param);
s32 SetAlarm(u16 time, void (*handler)(s32, u16, void *), void *arg);
s32 SleepThread(void);
s32 interrupt_wakeup_thread_or_defer_current_thread_candidate(s32 thread);   /* wakes a thread from an interrupt handler */

#define SDR_DEV 0x00000000       /* RPC ids of the two driver channels */
#define SDR_GET 0x00000001

typedef struct {
    s32 id;
    s32 a;
    s32 b;
} SdrSlot;

extern s32 D_00292DA8[];
extern volatile s32 sque_w_idx[];   /* queue write index (reloaded on every use) */
extern s32 D_00292DB8[];
extern SdrSlot sndque_tbl[32];

extern sceSifClientData D_00292F40;   /* TSNDGET_DEV */
extern sceSifClientData D_00292F70;   /* TSNDDRV_DEV */
extern s32 D_00292FC0[4];             /* state request buffer */
extern s32 D_00239F18;                /* semaphore: command channel */
extern s32 D_00239F1C;                /* semaphore: state channel */
extern s32 D_0023BAF0;                /* connected */
extern s32 D_0023BB0C;

extern char D_00223BB0[];   /* "SDR: SdrDelayThread: Error: SetAlarm faild.\n" */
extern char D_00223BE0[];   /* "SDR: SdrInit: Error: TSNDDRV_DEV: sceSifBindRpc faild.\n" */
extern char D_00223C20[];   /* "SDR: SdrInit: Error: TSNDGET_DEV: sceSifBindRpc faild.\n" */
extern char D_00223C60[];   /* "SDR: SdrInit: Error: SmId_send faild.\n" */
extern char D_00223C90[];   /* "SDR: SdrInit: Error: SmId_get faild.\n" */
extern char D_00223CC0[];   /* "Connected to TamsoftSoundDriver: Version %d.%d (C)Tamsoft\n" */
extern char D_002240C0[];   /* "SDR: SdrGetStateSend: Error: Rpc faild.\n" */
extern char D_00223D60[];   /* "SDR: SdrSeChg: Warning: sndque overflow!\n" */

s32 printf(const char *fmt, ...);
#ifdef VERSION_F2
#define SDR_WARN(...)             /* File 2 prints none of the driver's messages */
#define sending_req func_001A7F00   /* File 2's name */
#else
#define SDR_WARN(...) printf(__VA_ARGS__)
#endif
void clear_sound_bank_queue(void);
void *memset(void *dst, s32 c, u32 n);

#ifdef VERSION_F2
extern u8 D_00295B40[0x1C8];
#else
extern u8 D_00295B40[0x108];
#endif

extern s32 D_00295B48[];
extern s32 D_003065DC[];
extern s32 D_00295C44[];
s32 ADXF_Close(s32 adxf);

/* Sound command queue: 32 slots, a slot is free while its first word is negative. A command word
   is (opcode << 24) | 24-bit argument. */
extern char D_00223D90[];   /* "SDR: SdrSeMasterVol: Warning: sndque overflow!\n" */

extern char D_00223DC0[];   /* "SDR: SdrMasterVol: Warning: sndque overflow!\n" */
extern char D_00223F30[];   /* "SDR: SdrAllMute: Warning: sndque overflow!\n" */
extern char D_00223D00[];   /* "SDR: SdrSeReq: Warning: sndque overflow!\n" */
extern char D_00223D30[];   /* "SDR: SdrSeCancel: Warning: sndque overflow!\n" */

/* A sound effect request in the queue: opcode bits 0-2 say which of volume, pan and pitch are given. */
typedef struct {
    s32 id;
    s8 vol;             /* 0x04 */
    s8 pan;
    s16 pitch;          /* 0x06 */
    s8 flag;            /* 0x08 */
} SdrSeSlot;

s32 SdrSeReq(u32 key, s8 vol, s8 pan, s16 pitch, s8 flag);
s32 SdrSeChg(u32 key, s8 vol, s8 pan, s16 pitch);
extern char D_00223F00[]; /* "SDR: SdrAllStop: Warning: sndque overflow!\n" */
extern char D_00223F60[]; /* "SDR: SdrSetOutputMode: Warning: sndque overflow!\n" */
extern u8 D_00293000[0x200];
extern char D_00224030[]; /* "SDR: SdrSendReq: Caution: sbuff overflow. ..." */
extern char D_00224090[]; /* "SDR: SdrSendReq: Error: Rpc faild.\n" */
extern char D_002240F0[]; /* "SDR: snddrv.c: makebuff8: Error: Length over\n" */
extern char D_00224120[]; /* "SDR: snddrv.c: makebuff: Error: Length over\n" */
extern char D_00224150[]; /* "SDR: snddrv.c: makebuff_ext: Error: Length invalid\n" */
extern char D_00224190[]; /* "SDR: snddrv.c: sending_req: Error: unknown command\n" */
#define SLOT_U8(s, off) (((u8 *)(s))[off])
#define SLOT_U16(s, off) (*(u16 *)((u8 *)(s) + (off)))
s32 sending_req(SdrSlot *s);
extern char D_00223ED0[]; /* "SDR: SdrPortClr: Warning: sndque overflow!\n" */
extern char D_00223DF0[]; /* "SDR: SdrDmaLoadReq: Error: tbl_idx over.\n" */
extern char D_00223E20[]; /* "SDR: SdrDmaLoadReq: Error: Dma address invalid. (use 16byte alignment)\n" */
extern char D_00223E70[]; /* "SDR: SdrDmaLoadReq: Error: Dma size over.\n" */
extern char D_00223EA0[]; /* "SDR: SdrDmaLoadReq: Warning: sndque overflow!\n" */
s32 SdrGetStateSend(u32 cmd, s32 arg);
extern char D_00223FA0[]; /* "SDR: SdrSetRev: Error: core invalid.\n" */
extern char D_00223FD0[]; /* "SDR: SdrSetRev: Error: mode invalid.\n" */
extern char D_00224000[]; /* "SDR: SdrSetRev: Warning: sndque overflow!\n" */

/* SdrInitSlots */
// src: MH1 0x002141B0
void sdr_initQue(void) {
    s32 i = 31;

    D_00292DA8[0] = 0;
    D_00292DB8[0] = 0;
    sque_w_idx[0] = 0;
    do {
        sndque_tbl[i].id = -1;
        i--;
    } while (i >= 0);
}

/* SdrDelayThread's alarm: wake the sleeping thread */
// src: MH1-SYM 0x00214130
void wait_alarm(s32 id, u16 time, void *thread) {
    interrupt_wakeup_thread_or_defer_current_thread_candidate((s32)thread);
    SYNC_EI();
}

/* SdrDelayThread: sleep for `hsync` horizontal blanks */
s32 SdrDelayThread(s32 hsync) {
    if (SetAlarm(hsync & 0xFFFF, wait_alarm, (void *)GetThreadId()) < 0) {
        SDR_WARN(D_00223BB0);
        return -2;
    }
    return SleepThread();
}

/* SdrBind: bind an RPC channel, waiting until the IOP side is up */
// src: MH1 0x00214210
s32 sdr_initDev(sceSifClientData *cd, u32 id) {
loop:
    if (sceSifBindRpc(cd, id, 0) < 0) {
        return -1;
    }
    if (cd->server == NULL) {
        if (SdrDelayThread(1) < 0) {
            return -1;
        }
        goto loop;
    }
    return 0;
}

/* SdrInit */
s32 SdrInit(void) {
    struct SemaParam sp;
    s32 id;

    if (D_0023BAF0 != 0) {
        return 0;
    }
    sdr_initQue();
    if (sdr_initDev(&D_00292F70, SDR_DEV) < 0) {
        SDR_WARN(D_00223BE0);
        return -1;
    }
    if (sdr_initDev(&D_00292F40, SDR_GET) < 0) {
        SDR_WARN(D_00223C20);
        return -1;
    }
    sp.initCount = 1;
    sp.maxCount = 1;
    sp.option = 0;
    if (D_00239F18 < 0) {
        if ((id = CreateSema(&sp)) <= 0) {
            SDR_WARN(D_00223C60);
            return -1;
        }
        D_00239F18 = id;
    }
    if (D_00239F1C < 0) {
        if ((id = CreateSema(&sp)) <= 0) {
            SDR_WARN(D_00223C90);
            return -1;
        }
        D_00239F1C = id;
    }
    D_0023BAF0 = 1;
    SDR_WARN(D_00223CC0, 2, 0);
    return 0;
}

/* end of a state request: release the channel (the semaphore id comes as the parameter) */
// src: MH1-SYM 0x00214CA0
void cb_sifRpc(void *sema) {
    iSignalSema((s32)sema);
}
#ifdef VERSION_F2   /* File 2 has it in not_sorted_yet/own1_f2.c */
void signal_semaphore_from_interrupt(void *sema);
#define cb_sifRpc signal_semaphore_from_interrupt
#endif

/* NOT USED BY FILE 2: its own is in libraries/unidentified/nh9_a_f2.c. */
/* SdrGetStateSend: ask the driver for its state (answer arrives in D_00292FC0) */
s32 SdrGetStateSend(u32 cmd, s32 arg) {
    WaitSema(D_00239F1C);
    D_00292FC0[0] = arg;
    if (sceSifCallRpc(&D_00292F40, cmd, 1, D_00292FC0, 16, D_00292FC0, 16, cb_sifRpc, (void *)D_00239F1C) < 0) {
        SDR_WARN(D_002240C0);
        SignalSema(D_00239F1C);
        return -9;
    }
    return 0;
}

/* Starts the sound driver, queries its state and clears the sound bank queue. */
s32 init_sdr_audio_control(void) {
    SdrInit();
    SdrGetStateSend(0x10, 0);
    D_0023BB0C = 0;
    clear_sound_bank_queue();
    return 1;
}

/* Starts the audio engine and the sound bank queue. */
void init_engine_audio_and_banks(void) {
    init_sdr_audio_control();
}

/* Clears the sound bank load queue and points its buffer into the load area. */
void clear_sound_bank_queue(void) {
    memset(D_00295B40, 0, sizeof(D_00295B40));
    if (D_003065DC[0] != 0) {
        D_00295B48[0] = D_003065DC[0] + 0x80000;
    }
}

/* Entry i: 0 when D_00295C34[i] is clear, 1 when its byte at D_00295B40 + 0xE4 is 2, else -1. */
s32 query_sound_bank_request_state(s32 i) {
    u8 *open = D_00295C34;
    u8 *rec = D_00295B40;

    if (open[i] == 0) {
        return 0;
    }
    /* match: a one-case switch; an if gives another branch layout */
    switch (rec[i + 0xE4]) {
    case 2:
        return 1;
    }
    return -1;
}

/* Closes the streamed file (unk104) and clears the stream state. */
void close_sound_bank_loader(void) {
    u8 *p = D_00295B40;

    if (D_00295C44[0] != 0) {
#ifdef VERSION_F2
        ADXF_Close(*(s32 *)(p + 0x1C4));
#else
        ADXF_Close(*(s32 *)(p + 0x104));
#endif
    }
    clear_sound_bank_queue();
}

/* The queue's request fields, each reached from its own address. */
typedef struct {
    s8 v;
    u8 pad[11];
} SdrQueueByte;

typedef struct {
    s16 v;
    u8 pad[10];
} SdrQueueHalf;

extern SdrQueueByte D_00292DC4[], D_00292DC5[], D_00292DC8[];
extern SdrQueueHalf D_00292DC6[];

/* 1 when a volume or pan argument is given (not negative). */
#define SDR_GIVEN(x) (((x) < 0 ^ 1) & 1)

#ifdef NON_MATCHING /* 10 words off: the two given bits are built one after the other, the original computes both first */
/* SdrSeReq: play sound key (bank << 16 | sound << 8 | ...); negative vol, pan or pitch: the bank's. */
#pragma push
#pragma optimization_level 4
s32 SdrSeReq(u32 key, s8 vol, s8 pan, s16 pitch, s8 flag) {
    s32 w = sque_w_idx[0];
    s8 op;

    if (sndque_tbl[w].id >= 0) {
        SDR_WARN(D_00223D00);
        return -1;
    }
    op = ((SDR_GIVEN(pan) << 1) | SDR_GIVEN(vol)) | ((pitch >= 0) << 2);
    sndque_tbl[w].id = (op << 24) | (key & 0xFFFFFF);
    D_00292DC4[w].v = vol;
    D_00292DC5[w].v = pan;
    D_00292DC6[w].v = pitch;
    D_00292DC8[w].v = flag;
    sque_w_idx[0] = (sque_w_idx[0] + 1) % 32;
    return 0;
}
#pragma pop
#endif

/* SdrSeCancel: drop queued requests for the sound and queue a stop (opcode 8), once. */
s32 SdrSeCancel(u32 key) {
    s32 i = D_00292DB8[0];
    u32 k = key & 0x7F7F7F;
    s32 w = sque_w_idx[0];
    SdrSlot *s;
    s32 id;

    while ((id = (s = &sndque_tbl[i])->id) >= 0) {
        if ((id & 0x7F7F7F) == k) {
            if ((id >> 24) == 8) {
                return 0;
            }
            s->id = 0x7F000000;
        }
        i = (i + 1) % 32;
        if (i == w) {
            break;
        }
    }
    s = &sndque_tbl[w];
    if (s->id >= 0) {
        SDR_WARN(D_00223D30);
        return -1;
    }
    w = sque_w_idx[0];
    s->id = (key & 0xFFFFFF) | 0x08000000;
    sque_w_idx[0] = (w + 1) % 32;
    return 0;
}

#ifdef NON_MATCHING /* not matching: the given bits are built as in SdrSeReq */
/* SdrSeChg: change a playing sound's volume, pan or pitch (negative: leave it); 1 when none
   is given. */
#pragma push
#pragma optimization_level 4
s32 SdrSeChg(u32 key, s8 vol, s8 pan, s16 pitch) {
    s32 w = sque_w_idx[0];
    s8 op;

    if (sndque_tbl[w].id >= 0) {
        SDR_WARN(D_00223D60);
        return -1;
    }
    op = ((SDR_GIVEN(pan) << 1) | SDR_GIVEN(vol)) | 8 | ((pitch >= 0) << 2);
    if (op == 8) {
        return 1;
    }
    sndque_tbl[w].id = (op << 24) | (key & 0xFFFFFF);
    D_00292DC4[w].v = vol;
    D_00292DC5[w].v = pan;
    D_00292DC6[w].v = pitch;
    D_00292DC8[w].v = 0;
    sque_w_idx[0] = (sque_w_idx[0] + 1) % 32;
    return 0;
}
#pragma pop
#endif

/* SdrSeMasterVol */
s32 SdrSeMasterVol(u16 vol) {
    SdrSlot *s = &sndque_tbl[sque_w_idx[0]];

    if (s->id >= 0) {
        SDR_WARN(D_00223D90);
        return -1;
    }
    s->id = 0x29000000 | ((u32)(vol << 8) & 0xFFFFFF);
    sque_w_idx[0] = (sque_w_idx[0] + 1) % 32;
    return 0;
}

/* SdrMasterVol */
s32 SdrMasterVol(u8 ch, u16 vol) {
    SdrSlot *s = &sndque_tbl[sque_w_idx[0]];

    if (s->id >= 0) {
        SDR_WARN(D_00223DC0);
        return -1;
    }
    s->id = 0x4C000000 | ((u32)((ch << 16) | vol) & 0xFFFFFF);
    sque_w_idx[0] = (sque_w_idx[0] + 1) % 32;
    return 0;
}

/* SdrAllStop */
s32 SdrAllStop(void) {
    SdrSlot *s = &sndque_tbl[sque_w_idx[0]];

    if (s->id >= 0) {
        SDR_WARN(D_00223F00);
        return -1;
    }
    s->id = 0x40000000;
    sque_w_idx[0] = (sque_w_idx[0] + 1) % 32;
    return 0;
}

/* SdrAllMute */
s32 SdrAllMute(s32 mute) {
    SdrSlot *s = &sndque_tbl[sque_w_idx[0]];

    if (s->id >= 0) {
        SDR_WARN(D_00223F30);
        return -1;
    }
    s->id = 0x41000000 | ((u32)((mute != 0) << 16) & 0xFFFFFF);
    sque_w_idx[0] = (sque_w_idx[0] + 1) % 32;
    return 0;
}

/* stereo (1) / mono (0) output */
s32 SdrSetOutputMode(s32 stereo) {
    SdrSlot *s = &sndque_tbl[sque_w_idx[0]];

    if (s->id >= 0) {
        SDR_WARN(D_00223F60);
        return -1;
    }
    s->id = 0x42000000 | ((u32)((stereo != 0) << 16) & 0xFFFFFF);
    sque_w_idx[0] = (sque_w_idx[0] + 1) % 32;
    return 0;
}

/* Sending: each frame the queued commands are packed into a byte stream (D_00293000, ended by 0xFF)
   and sent to the driver in one RPC. */

/* A command with optional bytes: flags in the opcode's low bits say which follow. */
s32 pack_sdr_se_command_with_optional_fields(u32 cmd, u8 a, u8 b, u16 c, u8 d) {
    u32 op = cmd >> 24;
    s32 len;
    s32 hasA = op & 1;
    s32 hasB;
    s32 hasC;
    u8 *p;

    len = 4;

    if (hasA) {
        len++;
    }
    hasB = op & 2;
    hasC = op & 4;
    if (hasB) {
        len++;
    }
    if (hasC) {
        len += 2;
    }
    if (D_00292DA8[0] + len >= 0x200) {
        return -1;
    }
    p = &D_00293000[D_00292DA8[0]];
    p[0] = op;
    p[1] = cmd >> 16;
    p[2] = cmd >> 8;
    p[3] = cmd;
    p += 4;
    if (hasA) {
        *p++ = a;
    }
    if (hasB) {
        *p++ = b;
    }
    if (hasC) {
        p[0] = (c & 0xFFFF) >> 8;
        p[1] = c & 0xFFFF;
        p += 2;
    }
    p[0] = d;
    D_00292DA8[0] += len + 1;
    p[1] = 0xFF;
    return 0;
}

/* Opcode 0x35: the command word and three more bytes. */
s32 pack_sdr_word_and_payload(SdrSlot *s) {
    s32 sh;
    s32 n;
    u32 w;

    if (D_00292DA8[0] + 8 >= 0x200) {
        return -1;
    }
    w = s->id;
    sh = 24;
    n = 4;
    do {
        D_00293000[D_00292DA8[0]] = w >> sh;
        n--;
        sh -= 8;
        D_00292DA8[0]++;
    } while (n > 0);
    w = s->a;
    sh = 16;
    n = 3;
    do {
        D_00293000[D_00292DA8[0]] = w >> sh;
        n--;
        sh -= 8;
        D_00292DA8[0]++;
    } while (n > 0);
    D_00293000[D_00292DA8[0]] = 0xFF;
    return 0;
}

/* makebuff8: up to 4 bytes of the command word, then up to 4 more bytes */
s32 makebuff8(u32 cmd, s32 len, u8 b0, u8 b1, u8 b2, u8 b3) {
    s32 sh;
    s32 n;

    if (len > 8) {
        SDR_WARN(D_002240F0);
        return -1;
    }
    if (D_00292DA8[0] + len >= 0x200) {
        return -1;
    }
    for (sh = 24, n = 4; n > 0 && len > 0; sh -= 8, n--, len--) {
        D_00293000[D_00292DA8[0]++] = cmd >> sh;
    }
    if (len-- > 0) {
        D_00293000[D_00292DA8[0]++] = b0;
    }
    if (len-- > 0) {
        D_00293000[D_00292DA8[0]++] = b1;
    }
    if (len-- > 0) {
        D_00293000[D_00292DA8[0]++] = b2;
    }
    if (len-- > 0) {
        D_00293000[D_00292DA8[0]++] = b3;
    }
    D_00293000[D_00292DA8[0]] = 0xFF;
    return 0;
}

/* makebuff: the first len bytes of the command word */
s32 makebuff(u32 cmd, s32 len) {
    s32 sh;

    if (len > 4) {
        SDR_WARN(D_00224120);
        return -1;
    }
    if (D_00292DA8[0] + len >= 0x200) {
        return -1;
    }
    for (sh = 24; len > 0; len--) {
        D_00293000[D_00292DA8[0]] = cmd >> sh;
        sh -= 8;
        D_00292DA8[0]++;
    }
    D_00293000[D_00292DA8[0]] = 0xFF;
    return 0;
}

/* makebuff_ext: the first len bytes of a command that goes on for total bytes (no end mark yet) */
s32 makebuff_ext(u32 cmd, s32 len, s32 total) {
    s32 sh;

    if (len >= total || len > 4) {
        SDR_WARN(D_00224150);
        return -1;
    }
    if (D_00292DA8[0] + total >= 0x200) {
        return -1;
    }
    for (sh = 24; len > 0; len--) {
        D_00293000[D_00292DA8[0]] = cmd >> sh;
        sh -= 8;
        D_00292DA8[0]++;
    }
    return 0;
}

#ifdef NON_MATCHING /* keeps the command word in a0; the original in v0 (and three instructions fewer) */
/* sending_req: pack one queued command; its opcode says how many bytes it takes. */
s32 sending_req(SdrSlot *s) {
    s32 cmd = s->id;
    s32 op = cmd >> 24;
    s32 grp;

    if (op == 0x7F) {
        return 0;
    }
    grp = op & 0xF0;
    if (op == -1) {
        return 0;
    }
    switch (grp) {
    case 0x00:
        return pack_sdr_se_command_with_optional_fields(cmd, SLOT_U8(s, 4), SLOT_U8(s, 5), SLOT_U16(s, 6), SLOT_U8(s, 8));
    case 0x20:
        if (op & 8) {
            if (op == 0x29) {
                return makebuff(cmd, 3);
            }
            return makebuff(cmd, 1);
        }
        if (op == 0x22 || op == 0x20 || op == 0x24 || op == 0x23) {
            return makebuff(cmd, 3);
        }
        return makebuff(cmd, 2);
    case 0x30:
    case 0x70:
        if (op == 0x38 || op == 0x30 || op == 0x71 || op == 0x73) {
            return makebuff(cmd, 2);
        }
        if (op == 0x31 || op == 0x37 || (op >= 0x39 && op <= 0x3B) || op == 0x72 || op == 0x75) {
            return makebuff(cmd, 3);
        }
        if (op == 0x3D || op == 0x36 || op == 0x74) {
            return makebuff(cmd, 4);
        }
        if (op == 0x77 || op == 0x3C || op == 0x3E) {
            return makebuff8(cmd, 5, SLOT_U8(s, 4), 0, 0, 0);
        }
        if (op == 0x3F) {
            return makebuff8(cmd, 7, SLOT_U8(s, 4), SLOT_U8(s, 5), SLOT_U8(s, 6), 0);
        }
        if (op == 0x35) {
            return pack_sdr_word_and_payload(s);
        }
        return makebuff(cmd, 1);
    case 0x40:
        if ((op >= 0x47 && op <= 0x4A) || op == 0x41 || op == 0x42) {
            return makebuff(cmd, 2);
        }
        if (op == 0x4B) {
            return makebuff(cmd, 3);
        }
        if (op == 0x45 || op == 0x4C) {
            return makebuff(cmd, 4);
        }
        if (op == 0x44) {
            return makebuff8(cmd, 6, SLOT_U8(s, 4), SLOT_U8(s, 5), 0, 0);
        }
        if (op == 0x4D || op == 0x4E) {
            return makebuff_ext(cmd, 3, 0x15);
        }
        if (op == 0x4F) {
            return makebuff8(s->a, 6, (cmd >> 8) & 0xFF, cmd & 0xFF, 0, 0);
        }
        return makebuff(cmd, 1);
    case 0x60:
    case 0x50:
        return makebuff(cmd, 2);
    default:
        SDR_WARN(D_00224190);
        break;
    }
}
#endif

/* SdrSendReq: pack the queued commands and send them (nowait: give up if the last send is still
   going). The RPC's end callback releases the semaphore. */
s32 SdrSendReq(s32 nowait) {
    s32 i;
    SdrSlot *s;
    s32 size;

    if (nowait != 0) {
        if (PollSema(D_00239F18) < 0) {
            return -1;
        }
    } else {
        WaitSema(D_00239F18);
    }
    i = D_00292DB8[0];
    while ((s = &sndque_tbl[i])->id >= 0) {
        if (sending_req(s) < 0) {
            SDR_WARN(D_00224030);
            break;
        }
        s->id = -1;
        i = (i + 1) % 32;
    }
    D_00292DB8[0] = i;
    if (D_00292DA8[0] != 0) {
        size = (D_00292DA8[0] + 16) & ~15;
        if (nowait != 0) {
            nowait = 1;
        }
        if (sceSifCallRpc(&D_00292F70, SDR_DEV, nowait, D_00293000, size, D_00293000, 0, cb_sifRpc,
                          (void *)D_00239F18) < 0) {
            SDR_WARN(D_00224090);
            SignalSema(D_00239F18);
            return -1;
        }
        D_00292DA8[0] = 0;
    } else {
        SignalSema(D_00239F18);
    }
    return 0;
}

/* Sends the queued sound commands to the driver. */
s32 flSndControll(s32 nowait) {
    return SdrSendReq(nowait);
}

/* SdrPortClr */
s32 SdrPortClr(s32 port) {
    SdrSlot *s = &sndque_tbl[sque_w_idx[0]];

    if (s->id >= 0) {
        SDR_WARN(D_00223ED0, s);
        return -1;
    }
    s->id = 0x4A000000 | ((u32)((port & 0xFF) << 16) & 0xFFFFFF);
    sque_w_idx[0] = (sque_w_idx[0] + 1) % 32;
    return 0;
}

#ifdef NON_MATCHING /* 45 words off: the original masks the size field with 64-bit shifts and keeps the index in t4 */
/* Queues the three blocks of a sound bank (command 0x4F); the driver reads each from EE memory. The queue index is
   read once and written back at the end. */
// src: MH1-SYM 0x002145D0
#pragma push
#pragma opt_propagation off
void sdr_dmaadr_set(u32 a0, s32 n0, u32 a1, s32 n1, u32 a2, s32 n2) {
    SdrSlot *q = sndque_tbl;
    s32 i;

    n0 = (n0 + 15) & ~15;
    i = sque_w_idx[0];
    q[i].id = 0x4F000000 | ((u32)(n0 >> 4) & 0xFFFFFF);
    q[i].a = a0 | (n0 >> 20);
    i = (i + 1) % 32;
    n1 = (n1 + 15) & ~15;
    q[i].id = 0x4F000000 | ((u32)(n1 >> 4) & 0xFFFFFF);
    q[i].a = a1 | (n1 >> 20);
    i = (i + 1) % 32;
    n2 = (n2 + 15) & ~15;
    q[i].id = 0x4F000000 | ((u32)(n2 >> 4) & 0xFFFFFF);
    q[i].a = a2 | (n2 >> 20);
    i = (i + 1) % 32;
    sque_w_idx[0] = i;
}
#pragma pop
#endif

/* SdrDmaLoadReq: queue the load of sound bank `bank` (header, wave table, waves; each 16-byte aligned). */
s32 SdrDmaLoadReq(u32 bank, u32 a0, s32 n0, u32 a1, s32 n1, u32 a2, s32 n2) {
    s32 n;
    s32 i;

    if (bank > 0xFFF) {
        SDR_WARN(D_00223DF0);
        return -2;
    }
    if ((a2 | (a0 | a1)) & 0xF) {
        SDR_WARN(D_00223E20);
        return -3;
    }
    if (n0 > 0x1FFFF0 || n1 > 0x1FFFF0 || n2 > 0x1FFFF0) {
        SDR_WARN(D_00223E70);
        return -4;
    }
    for (i = sque_w_idx[0], n = 4; n > 0; n--) {
        if (sndque_tbl[i].id >= 0) {
            SDR_WARN(D_00223EA0);
            return -1;
        }
        i = (i + 1) % 32;
    }
    i = sque_w_idx[0];
    sndque_tbl[i].id = 0x4D000000 | ((u32)(bank << 8) & 0xFFFFFF);
    sque_w_idx[0] = (i + 1) % 32;
    sdr_dmaadr_set(a0, n0, a1, n1, a2, n2);
    return 0;
}

/* Has the last send finished? (nowait: 1 if it hasn't) */
// src: MH1 0x00214C50
s32 SdrChkSendReq(s32 nowait) {
    if (nowait != 0) {
        if (PollSema(D_00239F18) < 0) {
            return 1;
        }
    } else {
        WaitSema(D_00239F18);
    }
    SignalSema(D_00239F18);
    return 0;
}

/* The driver state asked for with SdrGetStateSend */
// src: MH1 0x00214D50
s32 SdrGetStateReceive(s32 nowait) {
    s32 v;

    if (nowait != 0) {
        if (PollSema(D_00239F1C) < 0) {
            return -1;
        }
    } else {
        WaitSema(D_00239F1C);
    }
    v = D_00292FC0[0];
    SignalSema(D_00239F1C);
    return v;
}

/* Ask for a state value and read it */
// src: MH1 0x00214DB0
s32 SdrGetState(u32 cmd, s32 arg) {
    s32 r = SdrGetStateSend(cmd, arg);

    if (r < 0) {
        return r;
    }
    return SdrGetStateReceive(0);
}

/* SdrSetRev: reverb of an SPU2 core. */
s32 SdrSetRev(u32 core, u32 mode, s16 depth, u8 delay, u8 feedback) {
    SdrSlot *s;

    if (core > 2) {
        SDR_WARN(D_00223FA0);
        return -3;
    }
    if (mode >= 10) {
        SDR_WARN(D_00223FD0);
        return -2;
    }
    s = &sndque_tbl[sque_w_idx[0]];
    if (s->id >= 0) {
        SDR_WARN(D_00224000);
        return -1;
    }
    mode |= (core + 1) << 6;
    s->id = 0x44000000 | ((u32)((mode << 16) | (depth & 0xFFFF)) & 0xFFFFFF);
    ((u8 *)&s->a)[0] = delay;
    ((u8 *)&s->a)[1] = feedback;
    sque_w_idx[0] = (sque_w_idx[0] + 1) % 32;
    return 0;
}
