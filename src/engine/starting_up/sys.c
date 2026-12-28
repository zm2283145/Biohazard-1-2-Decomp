/* BOTH GAMES | engine > starting up > sys.c */
/* Boot-time system setup: IOP reboot and modules, DMA channels, the GS and the frame timer. */
#include "sce.h"
#include "kernel.h"
#include "libgraph.h"
#include "ps2mem.h"
#include "cri.h"
#include "system.h"

/* The size of the game's main heap. */
#ifdef VERSION_F1_PAL
#define WORK_MEMORY_SIZE 0x01700000
#else
#define WORK_MEMORY_SIZE 0x01600000
#endif

#ifdef VERSION_F2_PAL
#define WORK_MEMORY_ADDRESS 0x00880000   /* fixed: the others take the memory from malloc */
#endif

typedef struct {
    s32 index;
    s32 argLen;
    char *args;
} ModuleEntry;

/* DRIVE.DAT: packed IOP modules */
typedef struct {
    s32 offset;
    s32 size;
} DriveEntry;
typedef struct {
    s32 unk0;
    s32 count;
    DriveEntry entry[1];  /* offset from the file start; IOP address once copied */
} DriveDat;

extern char D_00231A40[];        /* "cdrom0:\IOP\MODULES\DNAS280.IMG;1" (IOP replacement image) */
extern char D_00231A70[];        /* "cdrom0:\IOP\MODULES\DRIVE.DAT;1" (packed IOP modules) */
extern char D_00231A90[];        /* "cdrom0:\IOP\MODULES\USBD.IRX;1" */
extern char D_00231AB0[];        /* "cdrom0:\IOP\MODULES\USBKB.IRX;1" */
extern char D_00231AD0[];        /* "keybd=1" */
ModuleEntry D_00216380[12] = {
    { 0, 0, 0 }, { 1, 0, 0 }, { 2, 0, 0 }, { 3, 0, 0 },
    { 4, 0, 0 }, { 5, 0, 0 }, { 6, 0, 0 }, { 7, 0, 0 },
    { 8, 0, 0 }, { 10, 0, 0 },
    { 9, 28, "thpri=39\0spucore=1\0debug=0\0" },
    { -1, 0, 0 },
}; /* which modules of DRIVE.DAT to start, -1 terminated */

#ifdef VERSION_F2_PAL   /* the entry before which the voices are set up */
#define VOICE_MODULE 10
#else
#define VOICE_MODULE 9
#endif

extern DriveEntry D_01000008[]; /* DRIVE.DAT's entries once it is loaded at 0x01000000 */

void flPS2IopModuleLoad(char *path, s32 argLen, char *args, s32 tries);
void set_up_hdd_driver_stack(void);

void sceVpu0Reset(void);
void flPS2DmaInitControl(DmaQueue *q, s32 size, s32 (*handler)(s32));
s32 flPS2DmaInterrupt(s32 channel);
void flPS2VramFullClear(void);
void Gs_SetupDisplay(s32 a, s32 b, s32 c, s32 d, s32 e);
void Gs_ShowFrame(s32 a, s32 b);
void flPADInitialize(void);
extern s32 flClayNum;
extern s32 gPalCount;
extern s32 flSystemRenderOperation;
extern s32 flSystemRenderState;
extern s32 D_0023BA94;
extern s32 gTexCount;
extern void *D_0023BAD0;    /* free() for the engine */
extern void *D_0023BAD4;    /* malloc() for the engine */
#ifdef VERSION_F2   /* File 2's names */
#define D_0023BAD0 D_0024ACD8
#define D_0023BAD4 D_0024ACDC
#define D_0023BA94 D_0024AC9C
extern void *D_0024ACD8, *D_0024ACDC;
extern s32 D_0024AC9C;
#endif
extern s32 D_0024AC1C;       /* (dmaq.c, frame.c) */
extern s32 D_0023BAA8;
void mflInit(u32 base, u32 size, s32 align);
void flPS2SystemTmpBuffFlush(void);
extern s32 gClays;

#ifdef VERSION_F2
char D_00231A40[32] = {
    "\143\144\162\157\155\060\072\134\115\117\104\125\114\105\123\134\104\116\101\123"
    "\062\070\060\056\111\115\107\073\061"
};

char D_00231A70[32] = {
    "\143\144\162\157\155\060\072\134\115\117\104\125\114\105\123\134\104\122\111\126"
    "\105\056\104\101\124\073\061"
};

char D_00231A90[32] = {
    "\143\144\162\157\155\060\072\134\115\117\104\125\114\105\123\134\125\123\102\104"
    "\056\111\122\130\073\061"
};

char D_00231AB0[32] = {
    "\143\144\162\157\155\060\072\134\115\117\104\125\114\105\123\134\125\123\102\113"
    "\102\056\111\122\130\073\061"
};
#else
char D_00231A40[48] = {
    "\143\144\162\157\155\060\072\134\111\117\120\134\115\117\104\125\114\105\123\134"
    "\104\116\101\123\062\070\060\056\111\115\107\073\061"
};

char D_00231A70[32] = {
    "\143\144\162\157\155\060\072\134\111\117\120\134\115\117\104\125\114\105\123\134"
    "\104\122\111\126\105\056\104\101\124\073\061"
};

char D_00231A90[32] = {
    "\143\144\162\157\155\060\072\134\111\117\120\134\115\117\104\125\114\105\123\134"
    "\125\123\102\104\056\111\122\130\073\061"
};

char D_00231AB0[32] = {
    "\143\144\162\157\155\060\072\134\111\117\120\134\115\117\104\125\114\105\123\134"
    "\125\123\102\113\102\056\111\122\130\073\061"
};
#endif

char D_00231AD0[16] =
    "keybd=1\0"
    "debug=0";

/* Loads and starts an IOP module held in the boot archive, retrying until the load succeeds, and returns its
   result.
   Both games. */
s32 start_embedded_iop_module(DriveDat *archive, s32 index, s32 argLen, char *args) {
    s32 result;
    void *module = (void *)archive->entry[index].offset;

    while (sceSifLoadStartModuleBuffer(module, argLen, args, &result) < 0) {
    }
    return result;
}

/* reset_iop_and_init_usb: reset second processor (IOP) and set up USB.
   Resets the IOP, loads its modules from the boot archive and starts the USB driver.
   Both games. */
void reset_iop_and_init_usb(void) {
    s32 fd, size, id;
    DriveEntry *entry;
    sceSifDmaData dma;
    s32 i, n;
    DriveDat *drive = (DriveDat *)PS2_RAM(0x01000000);
    u8 *iop;
    ModuleEntry *m;

    sceSifInitRpc(0);
    sceSifInitIopHeap();
    sceCdInit(0);
    sceFsReset();
    while (!sceSifRebootIop(D_00231A40)) {
    }
    while (!sceSifSyncIop()) {
    }
    sceSifInitRpc(0);
    sceSifLoadFileReset();
    sceFsReset();
    sceSifInitIopHeap();
    sceCdInit(0);
    sceCdMmode(2);

    /* read DRIVE.DAT, copy it to IOP memory, turn its offsets into IOP addresses */
    while ((fd = sceOpen(D_00231A70, 1)) < 0) {
    }
    size = sceLseek(fd, 0, 2);
    sceLseek(fd, 0, 0);
    sceRead(fd, drive, size);
    sceClose(fd);
    while ((iop = sceSifAllocIopHeap(size)) == NULL) {
    }
    dma.src = drive;
    dma.dest = iop;
    dma.size = size;
    dma.attr = 0;
    FlushCache(0);
    id = sceSifSetDma(&dma, 1);
    while (sceSifDmaStat(id) >= 0) {
    }
    n = drive->count;
    entry = D_01000008;
    for (i = 0; i < n; i++) {
        entry->offset += (s32)iop;
        entry++;
    }
    for (m = D_00216380; m->index != -1; m++) {
        if (m->index == VOICE_MODULE) {
#ifdef VERSION_F2
            ADXPS2_SetupVoice(1, 2);   /* 1 stereo, 2 mono voices */
#else
            ADXPS2_SetupVoice(2, 1);   /* 2 stereo, 1 mono voices */
#endif
        }
        start_embedded_iop_module(drive, m->index, m->argLen, m->args);
    }
    sceSifFreeIopHeap(iop);
#ifndef VERSION_F1_PAL   /* no hard disk and no USB keyboard in the PAL game */
    set_up_hdd_driver_stack();
#if !defined(VERSION_F2_US) && !defined(VERSION_F2_PAL)
    flPS2IopModuleLoad(D_00231A90, 0, NULL, 0);
#endif
    flPS2IopModuleLoad(D_00231AB0, 0x10, D_00231AD0, 0);
#endif
}

/* flPS2VramInit: Capcom's PS2 hardware code, graphics memory set up.
   Clears the video memory block table and the texture block records.
   Both games. */
void flPS2VramInit(void) {
    s32 i;

    gVramBlockCount = 0;
    D_0023BAA8 = 1;
    for (i = 0; i < 6; i++) {
        flMemset(&gVramBlocks[i], 0, sizeof(VramBlock));
    }
    gVramNodeCount = 0;
    flVramList = NULL;
    for (i = 0; i < 512; i++) {
        flMemset(&flVramControl[i], 0, sizeof(TexEntry));
    }
}

/* Clears the engine's work area and takes its memory: a 22 MiB heap from malloc, 14 MiB of it managed by the block
   allocator. Returns 0 when there isn't enough.
   Both games. */
s32 system_work_init(void) {
    u32 mem;

    flMemset(&flPs2State, 0, sizeof(SysWork));
#ifdef VERSION_F2_PAL
    flPs2State.clearColor = 0xFF000000;
    flPS2VramInit();
    fmsInitialize(&flFMS, WORK_MEMORY_ADDRESS, WORK_MEMORY_SIZE, 0x40);
#else
    flPS2VramInit();
    mem = ((u32)malloc(WORK_MEMORY_SIZE + 0x3F) + 0x3F) & ~0x3F;
    if (mem == 0) {
        return 0;
    }
    fmsInitialize(&flFMS, mem, WORK_MEMORY_SIZE, 0x40);
#endif
    flPs2State.blockSize = 0xE00000;
    mem = flAllocMemoryS(flPs2State.blockSize);
    flPs2State.blockMem = mem;
    mflInit(mem, flPs2State.blockSize, 0x40);
    flPs2State.unk3F0 = 0;
    D_0023BAD4 = flAllocMemory;
    gTexCount = 0;
    gPalCount = 0;
    D_0023BAD0 = free;
    flClayNum = 0;
    D_0023BA94 = 100;
#if defined(VERSION_F2) || defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
    D_0024AC1C = 0;
#endif
    flPs2State.unk3EC = -1;
    flSystemRenderState = 0x202;
    flSystemRenderOperation = 0x0138B032;
    return 1;
}

/* Allocates the packet buffers: two 512 KiB blocks, one filled while the other is drawn.
   Both games. */
void flPS2SystemTmpBuffInit(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        flPs2State.bufHandle[i] = flPS2GetSystemMemoryHandle(0x80000, 1);
    }
    flPS2SystemTmpBuffFlush();
}

/* Points the packet buffer at the one of the current frame and rewinds it.
   Both games. */
// src: MH1 0x0016F900
void flPS2SystemTmpBuffFlush(void) {
    switch (flPs2State.bufState) {
    case 0:
    case 2:
    case 1:
        flPs2State.bufBase = flPS2GetSystemBuffAdrs(flPs2State.bufHandle[flPs2State.bufIndex]);
        flPs2State.bufCur = flPs2State.bufBase;
        flPs2State.bufEnd = flPs2State.bufBase + 0x80000;
        break;
    }
}

/* Resets the IOP, the system work, the GS paths and DMA, notes the ten DMA channels and starts the DMA queue;
   returns 0 on failure.
   Both games. */
// src: PAL-SERVER 0x00195E00 GUESS (confidence: medium)
s32 init_iop_and_graphics_hardware(void) {
    s32 i;

    reset_iop_and_init_usb();
    if (system_work_init() == 0) {
        return 0;
    }
    sceGsResetPath();
    sceDmaReset(1);
    for (i = 0; i < 10; i++) {
        flPs2State.dmaChan[i] = sceDmaGetChan(i);
    }
    sceVpu0Reset();
    flPs2VIF1Control.channel = 1;
    flPS2DmaInitControl(&flPs2VIF1Control, 0x1000, flPS2DmaInterrupt);
    return 1;
}

/* flInitialize: Capcom's low-level library, initialize.
   Starts the graphics system for a screen of the given size; returns 0 on failure.
   Both games. */
s32 flInitialize(s32 width, s32 height) {
    if (init_iop_and_graphics_hardware() == 0) {
        return 0;
    }
    flPS2SystemTmpBuffInit();
    flPs2State.swapWait = 0;
    flPs2State.nextSwapWait = 0;
    flPs2State.vcount = 0;
    flPS2VramFullClear();
#ifdef VERSION_F2_PAL
    D_0024AC1C = 2;
#endif
#if defined(VERSION_F1_PAL) || defined(VERSION_F2_PAL)
    Gs_SetupDisplay(4, 4, 1, 1, 1);
#else
    Gs_SetupDisplay(4, 4, 1, 0, 1);
#endif
    Gs_ShowFrame(0, 1);
    flPADInitialize();
    while ((flPs2State.vsync = sceGsSyncV(0)) != 0) {
    }
    HW_REG32(0x10000810) = 0x80;   /* T1_MODE: count bus clocks */
    HW_REG32(0x10000800) = 0;      /* T1_COUNT */
    return 1;
}

/* flInitPhaseStarted: Capcom's low-level library, set up phase started.
   Marks the start of the loading phase of the graphics system.
   Both games. */
void flInitPhaseStarted(void) {
    flPs2State.bufState = 0;
}

/* flInitPhaseFinished: Capcom's low-level library, set up phase finished.
   Marks the end of the loading phase of the graphics system.
   File 1 only. */
// src: MH1 0x0018D890
void flInitPhaseFinished(void) {
    flPs2State.bufState = 2;
}

/* Sets how many v-blanks each frame lasts, from the next frame on.
   File 1 only. */
// src: MH1-SYM 0x0018D8A0
void flSetFPS(s32 wait) {
    flPs2State.nextSwapWait = wait;
}

/* Stores a value in a graphics state word.
   File 1 only. */
void set_clay_buffer_address(s32 value) {
    gClays = value;
}
