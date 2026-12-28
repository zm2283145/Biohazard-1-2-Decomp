/* BOTH GAMES | engine > sound > sdr.c */
/* SDR: the EE side of the Tamsoft Sound Driver (TSNDDRV.IRX on the IOP). Commands go over two SIF RPC channels:
   TSNDDRV_DEV sends commands, TSNDGET_DEV reads the driver's state. SdrInit binds both. Each Sdr... call (SdrSeReq,
   SdrAllStop, SdrDmaLoadReq ...) writes one command into the next of 32 slots of a ring (sndque_tbl) and returns -1
   when the slot is still full; SdrSendReq packs the queued commands into one buffer (sending_req, with the
   makebuff functions) and sends it by RPC. The function names are Tamsoft's own: the driver's error messages
   print them. */
#include "kernel.h"
#include "sce.h"
#include "system.h"
#include "sound_bank_queue.h"

extern u8 gSoundBankSlotUsed[];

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
/* wakes a thread from an interrupt handler */
s32 interrupt_wakeup_thread_or_defer_current_thread_candidate(s32 thread);

#define SDR_DEV 0x00000000       /* RPC ids of the two driver channels */
#define SDR_GET 0x00000001

typedef struct {
    s32 id;
    s32 a;
    s32 b;
} SdrSlot;

extern s32 sbuff_idx[];
extern volatile s32 sque_w_idx[];   /* queue write index (reloaded on every use) */
extern s32 sque_r_idx[];
extern SdrSlot sndque_tbl[32];

extern sceSifClientData D_00292F40;   /* TSNDGET_DEV */
extern sceSifClientData ClientData;   /* TSNDDRV_DEV */
extern s32 D_00292FC0[4];             /* state request buffer */
extern s32 gSdrCommandSema;                /* semaphore: command channel */
extern s32 D_00239F1C;                /* semaphore: state channel */
extern s32 gSdrConnected;                /* connected */
extern s32 D_0023BB0C;

extern char gSdrDelayThreadAlarmMsg[];   /* "SDR: SdrDelayThread: Error: SetAlarm faild.\n" */
extern char gSdrInitSendBindMsg[];   /* "SDR: SdrInit: Error: TSNDDRV_DEV: sceSifBindRpc faild.\n" */
extern char gSdrInitGetBindMsg[];   /* "SDR: SdrInit: Error: TSNDGET_DEV: sceSifBindRpc faild.\n" */
extern char gSdrInitSendSemaMsg[];   /* "SDR: SdrInit: Error: SmId_send faild.\n" */
extern char gSdrInitGetSemaMsg[];   /* "SDR: SdrInit: Error: SmId_get faild.\n" */
extern char gSdrConnectedMsg[];   /* "Connected to TamsoftSoundDriver: Version %d.%d (C)Tamsoft\n" */
extern char gSdrGetStateSendRpcMsg[];   /* "SDR: SdrGetStateSend: Error: Rpc faild.\n" */
extern char gSdrSeChgOverflowMsg[];   /* "SDR: SdrSeChg: Warning: sndque overflow!\n" */

s32 printf(const char *fmt, ...);
#ifdef VERSION_F2
#define SDR_WARN(...)             /* File 2 prints none of the driver's messages */
#else
#define SDR_WARN(...) printf(__VA_ARGS__)
#endif
void clear_sound_bank_queue(void);
void *memset(void *dst, s32 c, u32 n);


extern s32 D_00295B48[];
extern s32 gOptionsWorkMemory[];
extern s32 gSoundBankFileHandle[];

/* Sound command queue: 32 slots, a slot is free while its first word is negative. A command word
   is (opcode << 24) | 24-bit argument. */
extern char gSdrSeMasterVolOverflowMsg[];   /* "SDR: SdrSeMasterVol: Warning: sndque overflow!\n" */

extern char gSdrMasterVolOverflowMsg[];   /* "SDR: SdrMasterVol: Warning: sndque overflow!\n" */
extern char gSdrAllMuteOverflowMsg[];   /* "SDR: SdrAllMute: Warning: sndque overflow!\n" */
extern char gSdrSeReqOverflowMsg[];   /* "SDR: SdrSeReq: Warning: sndque overflow!\n" */
extern char gSdrSeCancelOverflowMsg[];   /* "SDR: SdrSeCancel: Warning: sndque overflow!\n" */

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
extern char gSdrAllStopOverflowMsg[]; /* "SDR: SdrAllStop: Warning: sndque overflow!\n" */
extern char gSdrSetOutputModeOverflowMsg[]; /* "SDR: SdrSetOutputMode: Warning: sndque overflow!\n" */
extern u8 sbuff[0x200];
extern char gSdrSendReqBuffOverflowMsg[]; /* "SDR: SdrSendReq: Caution: sbuff overflow. ..." */
extern char gSdrSendReqRpcMsg[]; /* "SDR: SdrSendReq: Error: Rpc faild.\n" */
extern char gSdrMakebuff8LengthMsg[]; /* "SDR: snddrv.c: makebuff8: Error: Length over\n" */
extern char gSdrMakebuffLengthMsg[]; /* "SDR: snddrv.c: makebuff: Error: Length over\n" */
extern char gSdrMakebuffExtLengthMsg[]; /* "SDR: snddrv.c: makebuff_ext: Error: Length invalid\n" */
extern char gSdrUnknownCommandMsg[]; /* "SDR: snddrv.c: sending_req: Error: unknown command\n" */
#define SLOT_U8(s, off) (((u8 *)(s))[off])
#define SLOT_U16(s, off) (*(u16 *)((u8 *)(s) + (off)))
s32 sending_req(SdrSlot *s);
extern char gSdrPortClrOverflowMsg[]; /* "SDR: SdrPortClr: Warning: sndque overflow!\n" */
extern char gSdrDmaLoadBankMsg[]; /* "SDR: SdrDmaLoadReq: Error: tbl_idx over.\n" */
extern char gSdrDmaLoadAlignMsg[]; /* "SDR: SdrDmaLoadReq: Error: Dma address invalid. (use 16byte alignment)\n" */
extern char gSdrDmaLoadSizeMsg[]; /* "SDR: SdrDmaLoadReq: Error: Dma size over.\n" */
extern char gSdrDmaLoadOverflowMsg[]; /* "SDR: SdrDmaLoadReq: Warning: sndque overflow!\n" */
s32 SdrGetStateSend(u32 cmd, s32 arg);
extern char gSdrSetRevCoreMsg[]; /* "SDR: SdrSetRev: Error: core invalid.\n" */
extern char gSdrSetRevModeMsg[]; /* "SDR: SdrSetRev: Error: mode invalid.\n" */
extern char gSdrSetRevOverflowMsg[]; /* "SDR: SdrSetRev: Warning: sndque overflow!\n" */

#ifndef VERSION_F2
char gSdrDelayThreadAlarmMsg[48] = {
    "\123\104\122\072\040\123\144\162\104\145\154\141\171\124\150\162\145\141\144\072"
    "\040\105\162\162\157\162\072\040\123\145\164\101\154\141\162\155\040\146\141\151"
    "\154\144\056\012"
};

char gSdrInitSendBindMsg[64] = {
    "\123\104\122\072\040\123\144\162\111\156\151\164\072\040\105\162\162\157\162\072"
    "\040\124\123\116\104\104\122\126\137\104\105\126\072\040\163\143\145\123\151\146"
    "\102\151\156\144\122\160\143\040\146\141\151\154\144\056\012"
};

char gSdrInitGetBindMsg[64] = {
    "\123\104\122\072\040\123\144\162\111\156\151\164\072\040\105\162\162\157\162\072"
    "\040\124\123\116\104\107\105\124\137\104\105\126\072\040\163\143\145\123\151\146"
    "\102\151\156\144\122\160\143\040\146\141\151\154\144\056\012"
};

char gSdrInitSendSemaMsg[48] = {
    "\123\104\122\072\040\123\144\162\111\156\151\164\072\040\105\162\162\157\162\072"
    "\040\123\155\111\144\137\163\145\156\144\040\146\141\151\154\144\056\012"
};

char gSdrInitGetSemaMsg[48] = {
    "\123\104\122\072\040\123\144\162\111\156\151\164\072\040\105\162\162\157\162\072"
    "\040\123\155\111\144\137\147\145\164\040\146\141\151\154\144\056\012"
};

char gSdrConnectedMsg[64] = {
    "\103\157\156\156\145\143\164\145\144\040\164\157\040\124\141\155\163\157\146\164"
    "\123\157\165\156\144\104\162\151\166\145\162\072\040\126\145\162\163\151\157\156"
    "\040\045\144\056\045\144\040\050\103\051\124\141\155\163\157\146\164\012"
};

char gSdrSeReqOverflowMsg[48] = {
    "\123\104\122\072\040\123\144\162\123\145\122\145\161\072\040\127\141\162\156\151"
    "\156\147\072\040\163\156\144\161\165\145\040\157\166\145\162\146\154\157\167\041"
    "\012"
};

char gSdrSeCancelOverflowMsg[48] = {
    "\123\104\122\072\040\123\144\162\123\145\103\141\156\143\145\154\072\040\127\141"
    "\162\156\151\156\147\072\040\163\156\144\161\165\145\040\157\166\145\162\146\154"
    "\157\167\041\012"
};

char gSdrSeChgOverflowMsg[48] = {
    "\123\104\122\072\040\123\144\162\123\145\103\150\147\072\040\127\141\162\156\151"
    "\156\147\072\040\163\156\144\161\165\145\040\157\166\145\162\146\154\157\167\041"
    "\012"
};

char gSdrSeMasterVolOverflowMsg[48] = {
    "\123\104\122\072\040\123\144\162\123\145\115\141\163\164\145\162\126\157\154\072"
    "\040\127\141\162\156\151\156\147\072\040\163\156\144\161\165\145\040\157\166\145"
    "\162\146\154\157\167\041\012"
};

char gSdrMasterVolOverflowMsg[48] = {
    "\123\104\122\072\040\123\144\162\115\141\163\164\145\162\126\157\154\072\040\127"
    "\141\162\156\151\156\147\072\040\163\156\144\161\165\145\040\157\166\145\162\146"
    "\154\157\167\041\012"
};

char gSdrDmaLoadBankMsg[48] = {
    "\123\104\122\072\040\123\144\162\104\155\141\114\157\141\144\122\145\161\072\040"
    "\105\162\162\157\162\072\040\164\142\154\137\151\144\170\040\157\166\145\162\056"
    "\012"
};

char gSdrDmaLoadAlignMsg[80] = {
    "\123\104\122\072\040\123\144\162\104\155\141\114\157\141\144\122\145\161\072\040"
    "\105\162\162\157\162\072\040\104\155\141\040\141\144\144\162\145\163\163\040\151"
    "\156\166\141\154\151\144\056\040\050\165\163\145\040\061\066\142\171\164\145\040"
    "\141\154\151\147\156\155\145\156\164\051\012"
};

char gSdrDmaLoadSizeMsg[48] = {
    "\123\104\122\072\040\123\144\162\104\155\141\114\157\141\144\122\145\161\072\040"
    "\105\162\162\157\162\072\040\104\155\141\040\163\151\172\145\040\157\166\145\162"
    "\056\012"
};

char gSdrDmaLoadOverflowMsg[48] = {
    "\123\104\122\072\040\123\144\162\104\155\141\114\157\141\144\122\145\161\072\040"
    "\127\141\162\156\151\156\147\072\040\163\156\144\161\165\145\040\157\166\145\162"
    "\146\154\157\167\041\012"
};

char gSdrPortClrOverflowMsg[48] = {
    "\123\104\122\072\040\123\144\162\120\157\162\164\103\154\162\072\040\127\141\162"
    "\156\151\156\147\072\040\163\156\144\161\165\145\040\157\166\145\162\146\154\157"
    "\167\041\012"
};

char gSdrAllStopOverflowMsg[48] = {
    "\123\104\122\072\040\123\144\162\101\154\154\123\164\157\160\072\040\127\141\162"
    "\156\151\156\147\072\040\163\156\144\161\165\145\040\157\166\145\162\146\154\157"
    "\167\041\012"
};

char gSdrAllMuteOverflowMsg[48] = {
    "\123\104\122\072\040\123\144\162\101\154\154\115\165\164\145\072\040\127\141\162"
    "\156\151\156\147\072\040\163\156\144\161\165\145\040\157\166\145\162\146\154\157"
    "\167\041\012"
};

char gSdrSetOutputModeOverflowMsg[64] = {
    "\123\104\122\072\040\123\144\162\123\145\164\117\165\164\160\165\164\115\157\144"
    "\145\072\040\127\141\162\156\151\156\147\072\040\163\156\144\161\165\145\040\157"
    "\166\145\162\146\154\157\167\041\012"
};

char gSdrSetRevCoreMsg[48] = {
    "\123\104\122\072\040\123\144\162\123\145\164\122\145\166\072\040\105\162\162\157"
    "\162\072\040\143\157\162\145\040\151\156\166\141\154\151\144\056\012"
};

char gSdrSetRevModeMsg[48] = {
    "\123\104\122\072\040\123\144\162\123\145\164\122\145\166\072\040\105\162\162\157"
    "\162\072\040\155\157\144\145\040\151\156\166\141\154\151\144\056\012"
};

char gSdrSetRevOverflowMsg[48] = {
    "\123\104\122\072\040\123\144\162\123\145\164\122\145\166\072\040\127\141\162\156"
    "\151\156\147\072\040\163\156\144\161\165\145\040\157\166\145\162\146\154\157\167"
    "\041\012"
};

char gSdrSendReqBuffOverflowMsg[96] = {
    "\123\104\122\072\040\123\144\162\123\145\156\144\122\145\161\072\040\103\141\165"
    "\164\151\157\156\072\040\163\142\165\146\146\040\157\166\145\162\146\154\157\167"
    "\056\012\040\040\040\040\040\111\040\143\141\162\162\171\040\146\157\162\167\141"
    "\162\144\040\164\150\145\040\162\145\161\165\145\163\164\040\164\157\040\156\145"
    "\170\164\040\164\151\155\145\056\012"
};

char gSdrSendReqRpcMsg[48] = {
    "\123\104\122\072\040\123\144\162\123\145\156\144\122\145\161\072\040\105\162\162"
    "\157\162\072\040\122\160\143\040\146\141\151\154\144\056\012"
};

char gSdrGetStateSendRpcMsg[48] = {
    "\123\104\122\072\040\123\144\162\107\145\164\123\164\141\164\145\123\145\156\144"
    "\072\040\105\162\162\157\162\072\040\122\160\143\040\146\141\151\154\144\056\012"
};

char gSdrMakebuff8LengthMsg[48] = {
    "\123\104\122\072\040\163\156\144\144\162\166\056\143\072\040\155\141\153\145\142"
    "\165\146\146\070\072\040\105\162\162\157\162\072\040\114\145\156\147\164\150\040"
    "\157\166\145\162\012"
};

char gSdrMakebuffLengthMsg[48] = {
    "\123\104\122\072\040\163\156\144\144\162\166\056\143\072\040\155\141\153\145\142"
    "\165\146\146\072\040\105\162\162\157\162\072\040\114\145\156\147\164\150\040\157"
    "\166\145\162\012"
};

char gSdrMakebuffExtLengthMsg[64] = {
    "\123\104\122\072\040\163\156\144\144\162\166\056\143\072\040\155\141\153\145\142"
    "\165\146\146\137\145\170\164\072\040\105\162\162\157\162\072\040\114\145\156\147"
    "\164\150\040\151\156\166\141\154\151\144\012"
};

char gSdrUnknownCommandMsg[64] = {
    "\123\104\122\072\040\163\156\144\144\162\166\056\143\072\040\163\145\156\144\151"
    "\156\147\137\162\145\161\072\040\105\162\162\157\162\072\040\165\156\153\156\157"
    "\167\156\040\143\157\155\155\141\156\144\012"
};
#endif

#ifndef VERSION_F2
s32 gSdrCommandSema = -1;

s32 D_00239F1C = -1;
#endif

#ifdef VERSION_F2
s32 gSdrCommandSema = -1;
#endif

/* Empties the command queue: clears the read, write and send positions and marks all 32 slots free.
   (Tamsoft's driver calls this sdr_initQue; the name comes from the game's own symbols.)
   Both games. */
// src: MH1 0x002141B0
void sdr_initQue(void) {
    s32 i = 31;

    sbuff_idx[0] = 0;
    sque_r_idx[0] = 0;
    sque_w_idx[0] = 0;
    do {
        sndque_tbl[i].id = -1;
        i--;
    } while (i >= 0);
}

/* The alarm handler of SdrDelayThread: wakes the thread that is waiting there.
   Both games. */
// src: MH1-SYM 0x00214130
void wake_thread_on_alarm(s32 id, u16 time, void *thread) {
    interrupt_wakeup_thread_or_defer_current_thread_candidate((s32)thread);
    SYNC_EI();
}

/* SdrDelayThread: sound driver, delay thread.
   SdrDelayThread: sleep for `hsync` horizontal blanks
   Both games. */
s32 SdrDelayThread(s32 hsync) {
    if (SetAlarm(hsync & 0xFFFF, wake_thread_on_alarm, (void *)GetThreadId()) < 0) {
        SDR_WARN(gSdrDelayThreadAlarmMsg);
        return -2;
    }
    return SleepThread();
}

/* Binds the RPC channel `id` to the client data cd, trying again until the IOP side of the sound driver is up.
   Both games. */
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

/* SdrInit: sound driver, set up.
   Starts the sound driver: binds the command and state RPC channels and sets the connected flag. Does nothing when
   it is already connected.
   Both games. */
s32 SdrInit(void) {
    struct SemaParam sp;
    s32 id;

    if (gSdrConnected != 0) {
        return 0;
    }
    sdr_initQue();
    if (sdr_initDev(&ClientData, SDR_DEV) < 0) {
        SDR_WARN(gSdrInitSendBindMsg);
        return -1;
    }
    if (sdr_initDev(&D_00292F40, SDR_GET) < 0) {
        SDR_WARN(gSdrInitGetBindMsg);
        return -1;
    }
    sp.initCount = 1;
    sp.maxCount = 1;
    sp.option = 0;
    if (gSdrCommandSema < 0) {
        if ((id = CreateSema(&sp)) <= 0) {
            SDR_WARN(gSdrInitSendSemaMsg);
            return -1;
        }
        gSdrCommandSema = id;
    }
    if (D_00239F1C < 0) {
        if ((id = CreateSema(&sp)) <= 0) {
            SDR_WARN(gSdrInitGetSemaMsg);
            return -1;
        }
        D_00239F1C = id;
    }
    gSdrConnected = 1;
    SDR_WARN(gSdrConnectedMsg, 2, 0);
    return 0;
}

/* cb_sifRpc: callback processor link (SIF) remote call (RPC).
   end of a state request: release the channel (the semaphore id comes as the parameter)
   Both games. */
// src: MH1-SYM 0x00214CA0
void cb_sifRpc(void *sema) {
    iSignalSema((s32)sema);
}
#ifdef VERSION_F2   /* File 2 has it in not_sorted_yet/own1_f2.c */
void signal_semaphore_from_interrupt(void *sema);
#define cb_sifRpc signal_semaphore_from_interrupt
#endif

/* NOT USED BY FILE 2: its own is in libraries/unidentified/nh9_a_f2.c. */
/* SdrGetStateSend: sound driver, get state send.
   SdrGetStateSend: ask the driver for its state (answer arrives in D_00292FC0)
   File 1 only. */
s32 SdrGetStateSend(u32 cmd, s32 arg) {
    WaitSema(D_00239F1C);
    D_00292FC0[0] = arg;
    if (sceSifCallRpc(&D_00292F40, cmd, 1, D_00292FC0, 16, D_00292FC0, 16, cb_sifRpc, (void *)D_00239F1C) < 0) {
        SDR_WARN(gSdrGetStateSendRpcMsg);
        SignalSema(D_00239F1C);
        return -9;
    }
    return 0;
}

/* Starts the sound driver, queries its state and clears the sound bank queue.
   Both games. */
s32 init_sdr_audio_control(void) {
    SdrInit();
    SdrGetStateSend(0x10, 0);
    D_0023BB0C = 0;
    clear_sound_bank_queue();
    return 1;
}

/* Starts the audio engine and the sound bank queue.
   Both games. */
void init_engine_audio_and_banks(void) {
    init_sdr_audio_control();
}

/* Clears the sound bank load queue and points its buffer into the load area.
   Both games. */
void clear_sound_bank_queue(void) {
    memset(&gSoundBankQueue, 0, sizeof(gSoundBankQueue));
    if (gOptionsWorkMemory[0] != 0) {
        D_00295B48[0] = gOptionsWorkMemory[0] + 0x80000;
    }
}

/* Bank i's load state: 0 when no load was ever queued for it (its sounds play at once), 1 when its load has finished
   (slotState 2), else -1 (still loading).
   File 1 only. */
s32 query_sound_bank_request_state(s32 i) {
    u8 *open = gSoundBankSlotUsed;
    u8 *rec = (u8 *)&gSoundBankQueue;

    if (open[i] == 0) {
        return 0;
    }
    /* match: a one-case switch; an if gives another branch layout */
    switch (rec[i + SOUND_BANK_SLOT_STATE_OFFSET]) {
    case 2:
        return 1;
    }
    return -1;
}

/* Closes the sound bank file that is being read (the queue's adxf) and clears the queue.
   Both games. */
void close_sound_bank_loader(void) {
    u8 *p = (u8 *)&gSoundBankQueue;

    if (gSoundBankFileHandle[0] != 0) {
        ADXF_Close(*(ADXF *)(p + SOUND_BANK_FILE_OFFSET));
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

#define CheckCmdReq(vol, pan, pitch) (0x00 | 0 | ((vol) & 1) | (((pan) & 1) << 1) | (((pitch) & 1) << 2))
#define CheckCmdChg(vol, pan, pitch) (0x00 | 8 | ((vol) & 1) | (((pan) & 1) << 1) | (((pitch) & 1) << 2))
#pragma push
#pragma optimization_level 4
/* SdrSeReq: sound driver, sound effect request.
   Queues a request to play sound key (bank << 16 | sound << 8 | ...); a negative volume, pan or pitch means the
   bank's own.
   match: -O4 is what the original was built with; the flags made with CheckCmdReq from `? 1 : 0` tests, as in
   Code: Veronica X's SdrSeReq (recvx-decomp src/ps2/veronica/prog/ps2_snddrv.c, MIT; Outbreak's adds the flag).
   Both games. */
// src: RECVX src/ps2/veronica/prog/ps2_snddrv.c SdrSeReq
s32 SdrSeReq(u32 key, s8 vol, s8 pan, s16 pitch, s8 flag) {
    s32 w = sque_w_idx[0];
    s8 op;

    if (sndque_tbl[w].id >= 0) {
        SDR_WARN(gSdrSeReqOverflowMsg);
        return -1;
    }
    op = CheckCmdReq((vol >= 0) ? 1 : 0, (pan >= 0) ? 1 : 0, (pitch >= 0) ? 1 : 0);
    sndque_tbl[w].id = (op << 24) | (key & 0xFFFFFF);
    D_00292DC4[w].v = vol;
    D_00292DC5[w].v = pan;
    D_00292DC6[w].v = pitch;
    D_00292DC8[w].v = flag;
    sque_w_idx[0] = (sque_w_idx[0] + 1) % 32;
    return 0;
}
#pragma pop

/* SdrSeCancel: sound driver, sound effect cancel.
   SdrSeCancel: drop queued requests for the sound and queue a stop (opcode 8), once.
   Both games. */
s32 SdrSeCancel(u32 key) {
    s32 i = sque_r_idx[0];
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
        SDR_WARN(gSdrSeCancelOverflowMsg);
        return -1;
    }
    w = sque_w_idx[0];
    s->id = (key & 0xFFFFFF) | 0x08000000;
    sque_w_idx[0] = (w + 1) % 32;
    return 0;
}

#pragma push
#pragma optimization_level 4
/* SdrSeChg: sound driver, change sound effect.
   Queues a change of a playing sound's volume, pan or pitch (negative: leave it); returns 1 when none is given.
   match: -O4 as in SdrSeReq; CheckCmdChg and the slot reached by index each time, as in Code: Veronica X's SdrSeChg
   (recvx-decomp, MIT).
   Both games. */
// src: RECVX src/ps2/veronica/prog/ps2_snddrv.c SdrSeChg
s32 SdrSeChg(u32 key, s8 vol, s8 pan, s16 pitch) {
    s32 w = sque_w_idx[0];
    s8 op;

    if (sndque_tbl[w].id >= 0) {
        SDR_WARN(gSdrSeChgOverflowMsg);
        return -1;
    }
    op = CheckCmdChg((vol >= 0) ? 1 : 0, (pan >= 0) ? 1 : 0, (pitch >= 0) ? 1 : 0);
    if (op == (0 | 8)) {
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

/* Queues a change of the sound effects' master volume.
   Both games. */
s32 SdrSeMasterVol(u16 vol) {
    SdrSlot *s = &sndque_tbl[sque_w_idx[0]];

    if (s->id >= 0) {
        SDR_WARN(gSdrSeMasterVolOverflowMsg);
        return -1;
    }
    s->id = 0x29000000 | ((u32)(vol << 8) & 0xFFFFFF);
    sque_w_idx[0] = (sque_w_idx[0] + 1) % 32;
    return 0;
}

/* Queues a change of channel ch's master volume.
   Both games. */
s32 SdrMasterVol(u8 ch, u16 vol) {
    SdrSlot *s = &sndque_tbl[sque_w_idx[0]];

    if (s->id >= 0) {
        SDR_WARN(gSdrMasterVolOverflowMsg);
        return -1;
    }
    s->id = 0x4C000000 | ((u32)((ch << 16) | vol) & 0xFFFFFF);
    sque_w_idx[0] = (sque_w_idx[0] + 1) % 32;
    return 0;
}

/* SdrAllStop: sound driver, all stop.
   Queues a command that stops every sound.
   Both games. */
s32 SdrAllStop(void) {
    SdrSlot *s = &sndque_tbl[sque_w_idx[0]];

    if (s->id >= 0) {
        SDR_WARN(gSdrAllStopOverflowMsg);
        return -1;
    }
    s->id = 0x40000000;
    sque_w_idx[0] = (sque_w_idx[0] + 1) % 32;
    return 0;
}

/* SdrAllMute: sound driver, all mute.
   Queues a command that mutes every sound (mute non-zero) or lets them play again (0).
   Both games. */
s32 SdrAllMute(s32 mute) {
    SdrSlot *s = &sndque_tbl[sque_w_idx[0]];

    if (s->id >= 0) {
        SDR_WARN(gSdrAllMuteOverflowMsg);
        return -1;
    }
    s->id = 0x41000000 | ((u32)((mute != 0) << 16) & 0xFFFFFF);
    sque_w_idx[0] = (sque_w_idx[0] + 1) % 32;
    return 0;
}

/* SdrSetOutputMode: sound driver, set output mode.
   stereo (1) / mono (0) output
   Both games. */
s32 SdrSetOutputMode(s32 stereo) {
    SdrSlot *s = &sndque_tbl[sque_w_idx[0]];

    if (s->id >= 0) {
        SDR_WARN(gSdrSetOutputModeOverflowMsg);
        return -1;
    }
    s->id = 0x42000000 | ((u32)((stereo != 0) << 16) & 0xFFFFFF);
    sque_w_idx[0] = (sque_w_idx[0] + 1) % 32;
    return 0;
}

/* Sending: each frame the queued commands are packed into a byte stream (sbuff, ended by 0xFF)
   and sent to the driver in one RPC. */

/* A command with optional bytes: flags in the opcode's low bits say which follow.
   Both games. */
s32 pack_sdr_se_command_with_optional_fields(u32 cmd, s32 a, s32 b, s32 c, s32 d) {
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
    if (sbuff_idx[0] + len >= 0x200) {
        return -1;
    }
    p = &sbuff[sbuff_idx[0]];
#ifdef VERSION_F2_PAL
    *p++ = op;
    *p++ = cmd >> 16;
    *p++ = cmd >> 8;
    *p++ = cmd;
#else
    p[0] = op;
    p[1] = cmd >> 16;
    p[2] = cmd >> 8;
    p[3] = cmd;
    p += 4;
#endif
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
    sbuff_idx[0] += len + 1;
    p[1] = 0xFF;
    return 0;
}

/* Opcode 0x35: the command word and three more bytes.
   Both games. */
s32 pack_sdr_word_and_payload(SdrSlot *s) {
    s32 sh;
    s32 n;
    u32 w;

    if (sbuff_idx[0] + 8 >= 0x200) {
        return -1;
    }
    w = s->id;
    sh = 24;
    n = 4;
    do {
        sbuff[sbuff_idx[0]] = w >> sh;
        n--;
        sh -= 8;
        sbuff_idx[0]++;
    } while (n > 0);
    w = s->a;
    sh = 16;
    n = 3;
    do {
        sbuff[sbuff_idx[0]] = w >> sh;
        n--;
        sh -= 8;
        sbuff_idx[0]++;
    } while (n > 0);
    sbuff[sbuff_idx[0]] = 0xFF;
    return 0;
}

/* makebuff8: up to 4 bytes of the command word, then up to 4 more bytes
   Both games. */
s32 makebuff8(u32 cmd, s32 len, s32 b0, s32 b1, s32 b2, s32 b3) {
    s32 sh;
    s32 n;

    if (len > 8) {
        SDR_WARN(gSdrMakebuff8LengthMsg);
        return -1;
    }
    if (sbuff_idx[0] + len >= 0x200) {
        return -1;
    }
    for (sh = 24, n = 4; n > 0 && len > 0; sh -= 8, n--, len--) {
        sbuff[sbuff_idx[0]++] = cmd >> sh;
    }
    if (len-- > 0) {
        sbuff[sbuff_idx[0]++] = b0;
    }
    if (len-- > 0) {
        sbuff[sbuff_idx[0]++] = b1;
    }
    if (len-- > 0) {
        sbuff[sbuff_idx[0]++] = b2;
    }
    if (len-- > 0) {
        sbuff[sbuff_idx[0]++] = b3;
    }
    sbuff[sbuff_idx[0]] = 0xFF;
    return 0;
}

/* makebuff: the first len bytes of the command word
   File 1 only. */
s32 makebuff(u32 cmd, s32 len) {
    s32 sh;

    if (len > 4) {
        SDR_WARN(gSdrMakebuffLengthMsg);
        return -1;
    }
    if (sbuff_idx[0] + len >= 0x200) {
        return -1;
    }
    for (sh = 24; len > 0; len--) {
        sbuff[sbuff_idx[0]] = cmd >> sh;
        sh -= 8;
        sbuff_idx[0]++;
    }
    sbuff[sbuff_idx[0]] = 0xFF;
    return 0;
}

/* makebuff_ext: the first len bytes of a command that goes on for total bytes (no end mark yet)
   Both games. */
s32 makebuff_ext(u32 cmd, s32 len, s32 total) {
    s32 sh;

    if (len >= total || len > 4) {
        SDR_WARN(gSdrMakebuffExtLengthMsg);
        return -1;
    }
    if (sbuff_idx[0] + total >= 0x200) {
        return -1;
    }
    for (sh = 24; len > 0; len--) {
        sbuff[sbuff_idx[0]] = cmd >> sh;
        sh -= 8;
        sbuff_idx[0]++;
    }
    return 0;
}

/* sending_req: sending request.
   Pack one queued command; its opcode says how many bytes it takes.
   Both games.
   match: the byte parameters of the two packers it calls are plain ints (as Monster Hunter's prototypes have them).
   With u8 parameters the compiler converts each argument as it goes, which puts the command in a0 before the slot's
   bytes are read and moves s out of a0.
   Both games. */
// src: MH1 0x00215320
s32 sending_req(SdrSlot *s) {
    s32 op;
    s32 grp;
    s32 cmd;

    cmd = s->id;
    op = cmd >> 24;

    if (op == 0x7F) {
        return 0;
    }
    if (op == -1) {
        return 0;
    }
    grp = op & 0xF0;
    switch (grp) {
    case 0x00:
        return pack_sdr_se_command_with_optional_fields(cmd, SLOT_U8(s, 4), SLOT_U8(s, 5), SLOT_U16(s, 6),
                                                        SLOT_U8(s, 8));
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
        if (op == 0x31 || op == 0x37 || (u32)(op - 0x39) <= 2 || op == 0x72 || op == 0x75) {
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
        if ((u32)(op - 0x47) <= 3 || op == 0x41 || op == 0x42) {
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
        SDR_WARN(gSdrUnknownCommandMsg);
        return -1;
    }
}


/* SdrSendReq: sound driver, send request.
   SdrSendReq: pack the queued commands and send them (nowait: give up if the last send is still
   going). The RPC's end callback releases the semaphore.
   Both games. */
s32 SdrSendReq(s32 nowait) {
    s32 i;
    SdrSlot *s;
    s32 size;

    if (nowait != 0) {
        if (PollSema(gSdrCommandSema) < 0) {
            return -1;
        }
    } else {
        WaitSema(gSdrCommandSema);
    }
    i = sque_r_idx[0];
    while ((s = &sndque_tbl[i])->id >= 0) {
        if (sending_req(s) < 0) {
            SDR_WARN(gSdrSendReqBuffOverflowMsg);
            break;
        }
        s->id = -1;
        i = (i + 1) % 32;
    }
    sque_r_idx[0] = i;
    if (sbuff_idx[0] != 0) {
        size = (sbuff_idx[0] + 16) & ~15;
        if (nowait != 0) {
            nowait = 1;
        }
        if (sceSifCallRpc(&ClientData, SDR_DEV, nowait, sbuff, size, sbuff, 0, cb_sifRpc,
                          (void *)gSdrCommandSema) < 0) {
            SDR_WARN(gSdrSendReqRpcMsg);
            SignalSema(gSdrCommandSema);
            return -1;
        }
        sbuff_idx[0] = 0;
    } else {
        SignalSema(gSdrCommandSema);
    }
    return 0;
}

/* Sends the queued sound commands to the driver.
   File 1 only. */
s32 flSndControll(s32 nowait) {
    return SdrSendReq(nowait);
}

/* SdrPortClr: sound driver, clear port.
   Queues a command that clears sound port `port`.
   Both games. */
s32 SdrPortClr(s32 port) {
    SdrSlot *s = &sndque_tbl[sque_w_idx[0]];

    if (s->id >= 0) {
        SDR_WARN(gSdrPortClrOverflowMsg, s);
        return -1;
    }
    s->id = 0x4A000000 | ((u32)((port & 0xFF) << 16) & 0xFFFFFF);
    sque_w_idx[0] = (sque_w_idx[0] + 1) % 32;
    return 0;
}

typedef struct SdrDmaCmd {
    u32 id;
    u32 addr;
    u32 pad;
} SdrDmaCmd;
void sdr_dmaadr_set(u32 a0, s32 n0, u32 a1, s32 n1, u32 a2, s32 n2) {
    s32 i = sque_w_idx[0];
    SdrDmaCmd *s;
    SdrDmaCmd *q = (SdrDmaCmd *)sndque_tbl;
    u32 cmd;

    n0 = (n0 + 15) & ~15;
    s = &q[i];
    /* match: the first command word is built in two steps (it keeps its own register); the other two in one */
    cmd = n0 >> 4;
    cmd = 0x4F000000 | (cmd & 0xFFFFFF);
    s->id = cmd;
    s->addr = a0 | (n0 >> 20);
    i = (i + 1) % 32;
    n1 = (n1 + 15) & ~15;
    s = &q[i];
    cmd = 0x4F000000 | ((u32)(n1 >> 4) & 0xFFFFFF);
    s->id = cmd;
    s->addr = a1 | (n1 >> 20);
    i = (i + 1) % 32;
    n2 = (n2 + 15) & ~15;
    s = &q[i];
    cmd = 0x4F000000 | ((u32)(n2 >> 4) & 0xFFFFFF);
    s->id = cmd;
    s->addr = a2 | (n2 >> 20);
    sque_w_idx[0] = (i + 1) % 32;
}

/* SdrDmaLoadReq: sound driver, DMA copy load request.
   SdrDmaLoadReq: queue the load of sound bank `bank` (header, wave table, waves; each 16-byte aligned).
   Both games. */
s32 SdrDmaLoadReq(u32 bank, u32 a0, s32 n0, u32 a1, s32 n1, u32 a2, s32 n2) {
    s32 n;
    s32 i;

    if (bank > 0xFFF) {
        SDR_WARN(gSdrDmaLoadBankMsg);
        return -2;
    }
    if ((a2 | (a0 | a1)) & 0xF) {
        SDR_WARN(gSdrDmaLoadAlignMsg);
        return -3;
    }
    if (n0 > 0x1FFFF0 || n1 > 0x1FFFF0 || n2 > 0x1FFFF0) {
        SDR_WARN(gSdrDmaLoadSizeMsg);
        return -4;
    }
    for (i = sque_w_idx[0], n = 4; n > 0; n--) {
        if (sndque_tbl[i].id >= 0) {
            SDR_WARN(gSdrDmaLoadOverflowMsg);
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

/* Has the last send finished? (nowait: 1 if it hasn't)
   Both games. */
// src: MH1 0x00214C50
s32 SdrChkSendReq(s32 nowait) {
    if (nowait != 0) {
        if (PollSema(gSdrCommandSema) < 0) {
            return 1;
        }
    } else {
        WaitSema(gSdrCommandSema);
    }
    SignalSema(gSdrCommandSema);
    return 0;
}

/* SdrGetStateReceive: sound driver, get state receive.
   The driver state asked for with SdrGetStateSend
   Both games. */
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

/* SdrGetState: sound driver, get state.
   Ask for a state value and read it
   Both games. */
// src: MH1 0x00214DB0
s32 SdrGetState(u32 cmd, s32 arg) {
    s32 r = SdrGetStateSend(cmd, arg);

    if (r < 0) {
        return r;
    }
    return SdrGetStateReceive(0);
}

/* SdrSetRev: reverb of an SPU2 core.
   Both games. */
s32 SdrSetRev(u32 core, u32 mode, s16 depth, u8 delay, u8 feedback) {
    SdrSlot *s;

    if (core > 2) {
        SDR_WARN(gSdrSetRevCoreMsg);
        return -3;
    }
    if (mode >= 10) {
        SDR_WARN(gSdrSetRevModeMsg);
        return -2;
    }
    s = &sndque_tbl[sque_w_idx[0]];
    if (s->id >= 0) {
        SDR_WARN(gSdrSetRevOverflowMsg);
        return -1;
    }
    mode |= (core + 1) << 6;
    s->id = 0x44000000 | ((u32)((mode << 16) | (depth & 0xFFFF)) & 0xFFFFFF);
    ((u8 *)&s->a)[0] = delay;
    ((u8 *)&s->a)[1] = feedback;
    sque_w_idx[0] = (sque_w_idx[0] + 1) % 32;
    return 0;
}
