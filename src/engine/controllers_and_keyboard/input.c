// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | engine > controllers and keyboard > input.c */
/* Controllers. */
#include "common.h"
#include "libpad2.h"
#include "pad.h"

extern u8 D_00292B80[];         /* socket buffer */
extern s32 gPadOpenMode;          /* which controllers to open: -1 port 1 only, 0 every port of a multitap... */
extern s32 gPadSlotsPerPort;          /* slots per port */
extern u8 D_0023BADC;
extern u8 gFixedAnalogSwitch;

void flpad_ram_clear(void *dst, s32 size);
s32 tarPADInit(void);

extern Input flpad_root[1];

typedef struct {
    s16 a, b, c, d;
} PadCfg;

extern PadCfg gDefaultPadConfig[]; /* default analog setting */
extern PadCfg gPadConfigs[1];
void flPADWorkClear(void);
void flPADConfigSet(PadCfg *cfg, s32 i);
s32 is_pad_connected(s32 n);

s32 gPadOpenMode = -1;

PadVec D_00239F10 = {
    1, 1, 1, 0,
};

/* PADDeviceInit: controller device set up.
   Starts the controller libraries; returns 0 when either fails.
   Both games. */
// src: MH1 0x00195700
s32 PADDeviceInit(void) {
    if (sceDbcInit() != 1) {
        return 0;
    }
    return scePad2Init(0) == 1;
}

/* ps2PADWorkClear: PS2 controller work clear.
   Clears the pad work areas.
   Both games. */
void ps2PADWorkClear(void) {
    flpad_ram_clear(gPadStates, sizeof(gPadStates));
    flpad_ram_clear(gPadRawData, sizeof(gPadRawData));
    flpad_ram_clear(ps2pad_backup, sizeof(ps2pad_backup));
    flpad_ram_clear(&ps2pad_clear, sizeof(ps2pad_clear));
}

/* PADPortOpen: controller port open.
   Opens a pad socket on the given port and slot.
   Both games. */
// src: MH1 0x00195750
void PADPortOpen(s32 port, s32 slot, PadPort *pp) {
    scePad2SocketParam param;
    u8 socket;

    param.number = 0;
    param.port = port;
    param.slot = slot;
    param.flag = 2;
    socket = scePad2CreateSocket(&param, pp->buffer);
    pp->socket = socket;
    if (socket >= 0) {
        pp->state = 1;
        pp->tries = 0;
        pp->port = port;
        pp->slot = slot;
    }
}

/* match: the neutral state and the dead-zone value are passed by value, which gives the original's stack
   copies; propagation is off so the slot pointers stay in registers. */
#pragma push
#pragma opt_propagation off
/* pad_copy: controller copy.
   Returns a copy of the pad data.
   Both games. */
static inline PadData pad_copy(PadData data) {
    return data;
}
/* Returns a copy of the dead-zone values.
   Both games. */
static inline PadVec vec_copy(PadVec value) {
    return value;
}

/* Starts the pad system and sets every pad's data to the neutral state; returns 0 on failure. Opens the pad sockets
   by gPadOpenMode: -1 port 0 slot 0 only; 0 every slot of port 0 (port 1 when there are none); otherwise port 0 slot 0,
   then the slots of port gPadOpenMode.
   Both games. */
s32 tarPADInit(void) {
    s32 i;
    PadPort *first;
    PadPort *slot0;
    PadInfo *info;

    if (PADDeviceInit() == 0) {
        return 0;
    }
    ps2PADWorkClear();
    ps2pad_clear.status = 0xFF;
    ps2pad_clear.buttons = 0xFFFF;
    ps2pad_backup[0] = pad_copy(ps2pad_clear);
    first = ps2slot;
    first->state = 0;
    first->tries = 0;
    first->port = 0;
    first->slot = 0;
    first->vibrate = 0;
    first->buffer = D_00292B80;
    if (gPadOpenMode == -1) {
        PADPortOpen(0, 0, &ps2slot[0]);
    } else if (gPadOpenMode == 0) {
        for (i = 0; i < gPadSlotsPerPort; i++) {
            PADPortOpen(gPadOpenMode, i, &ps2slot[i]);
        }
        if (i <= 0) {
            PADPortOpen(1, 0, &ps2slot[i]);
        }
    } else {
        PADPortOpen(0, 0, &ps2slot[0]);
        for (i = 0; i < gPadSlotsPerPort; i++) {
            PADPortOpen(gPadOpenMode, i, &ps2slot[i + 1]);
        }
    }
    gPadDeadZones[0] = vec_copy(D_00239F10);
    info = gPadStates;
    slot0 = ps2slot;
    info->port = slot0->port;
    info->slot = slot0->slot;
    D_0023BADC = 0;
    gFixedAnalogSwitch = 0;
    return 1;
}
#pragma pop

/* Stores the three dead-zone values of pad i (x, then y for the right stick and z for the left).
   Both games. */
void flPADConfigSetACRtoXX(s32 i, s16 a, s16 b, s16 c) {
    gPadDeadZones[i].x = a;
    gPadDeadZones[i].y = b;
    gPadDeadZones[i].z = c;
}

/* flPADInitialize: Capcom's low-level library, controller initialize.
   Starts the pads and gives the game an empty input record per pad, with the default dead zones.
   Both games. */
s32 flPADInitialize(void) {
    s32 ok = tarPADInit();

    flPADWorkClear();
    gPadInputPorts = flpad_root;
    D_0023BABC = flpad_root;
    flPADConfigSet(gDefaultPadConfig, 0);
    return ok;
}

/* flPADWorkClear: Capcom's low-level library, controller work clear.
   Clears the game's per-pad input records (flpad_root).
   Both games. */
void flPADWorkClear(void) {
    flpad_ram_clear(flpad_root, sizeof(flpad_root));
}

/* Stores the configuration of pad i and applies its three dead-zone values.
   Both games. */
void flPADConfigSet(PadCfg *cfg, s32 i) {
    gPadConfigs[i] = *cfg;
    flPADConfigSetACRtoXX(i, gPadConfigs[i].a, gPadConfigs[i].b, gPadConfigs[i].c);
}

/* is_pad_connected: is controller connected.
   Pad n is connected (type 0x8000: none).
   Both games. */
s32 is_pad_connected(s32 n) {
    if (gPadInputPorts[n].status == 0) {
        return 0;
    }
    if (gPadInputPorts[n].type == 0 || gPadInputPorts[n].type == 0x8000) {
        return 0;
    }
    return 1;
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

#ifdef VERSION_F2
PadCfg gDefaultPadConfig[1] = {
    {1, 0, 0, 0},
};
#else
PadCfg gDefaultPadConfig[2] = {
    {1, 0, 0, 0},
    {0, 0, 0, 0},
};
#endif
