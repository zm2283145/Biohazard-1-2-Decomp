// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | engine > controllers and keyboard > input.c */
/* Controllers. */
#include "common.h"
#include "libpad2.h"
#include "pad.h"

extern u8 D_00292B80[];         /* socket buffer */
extern s32 D_00239F08;          /* which controllers to open: -1 port 1 only, 0 every port of a multitap... */
extern PadVec D_00239F10;
extern s32 D_0023BAD8;          /* slots per port */
extern u8 D_0023BADC;
extern u8 D_0023BAE0;

void flpad_ram_clear(void *dst, s32 size);
s32 tarPADInit(void);

extern Input D_002922C0[1];

typedef struct {
    s16 a, b, c, d;
} PadCfg;

extern PadCfg D_00223780[]; /* default analog setting */
extern PadCfg D_0023BAB0[1];
void flPADWorkClear(void);
void flPADConfigSet(PadCfg *cfg, s32 i);
s32 test_port_status_and_device_id(s32 n);

/* Starts the controller libraries; returns 0 when either fails. */
// src: MH1 0x00195700
s32 PADDeviceInit(void) {
    if (sceDbcInit() != 1) {
        return 0;
    }
    return scePad2Init(0) == 1;
}

/* Clears the pad work areas. */
void ps2PADWorkClear(void) {
    flpad_ram_clear(D_00292D80, sizeof(D_00292D80));
    flpad_ram_clear(D_00292D40, sizeof(D_00292D40));
    flpad_ram_clear(D_00292D20, sizeof(D_00292D20));
    flpad_ram_clear(&D_00292D00, sizeof(D_00292D00));
}

/* Opens a pad socket on the given port and slot. */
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
static inline PadData pad_copy(PadData data) {
    return data;
}
static inline PadVec vec_copy(PadVec value) {
    return value;
}

/* Starts the pad system and sets every pad's data to the neutral state; returns 0 on failure. */
s32 tarPADInit(void) {
    s32 i;
    PadPort *first;
    PadPort *slot0;
    PadInfo *info;

    if (PADDeviceInit() == 0) {
        return 0;
    }
    ps2PADWorkClear();
    D_00292D00.status = 0xFF;
    D_00292D00.buttons = 0xFFFF;
    D_00292D20[0] = pad_copy(D_00292D00);
    first = ps2slot;
    first->state = 0;
    first->tries = 0;
    first->port = 0;
    first->slot = 0;
    first->vibrate = 0;
    first->buffer = D_00292B80;
    if (D_00239F08 == -1) {
        PADPortOpen(0, 0, &ps2slot[0]);
    } else if (D_00239F08 == 0) {
        for (i = 0; i < D_0023BAD8; i++) {
            PADPortOpen(D_00239F08, i, &ps2slot[i]);
        }
        if (i <= 0) {
            PADPortOpen(1, 0, &ps2slot[i]);
        }
    } else {
        PADPortOpen(0, 0, &ps2slot[0]);
        for (i = 0; i < D_0023BAD8; i++) {
            PADPortOpen(D_00239F08, i, &ps2slot[i + 1]);
        }
    }
    D_0023BAE8[0] = vec_copy(D_00239F10);
    info = D_00292D80;
    slot0 = ps2slot;
    info->port = slot0->port;
    info->slot = slot0->slot;
    D_0023BADC = 0;
    D_0023BAE0 = 0;
    return 1;
}
#pragma pop

/* Stores three pad configuration values for pad i. */
void flPADConfigSetACRtoXX(s32 i, s16 a, s16 b, s16 c) {
    D_0023BAE8[i].x = a;
    D_0023BAE8[i].y = b;
    D_0023BAE8[i].z = c;
}

/* Input setup: controllers, then the button-mapping table. */
s32 flPADInitialize(void) {
    s32 ok = tarPADInit();

    flPADWorkClear();
    D_0023BAB8 = D_002922C0;
    D_0023BABC = D_002922C0;
    flPADConfigSet(D_00223780, 0);
    return ok;
}

/* Clears the pad configuration area. */
void flPADWorkClear(void) {
    flpad_ram_clear(D_002922C0, sizeof(D_002922C0));
}

/* Stores the configuration of pad i and applies its three values. */
void flPADConfigSet(PadCfg *cfg, s32 i) {
    D_0023BAB0[i] = *cfg;
    flPADConfigSetACRtoXX(i, D_0023BAB0[i].a, D_0023BAB0[i].b, D_0023BAB0[i].c);
}

/* Pad n is connected (type 0x8000: none). */
s32 test_port_status_and_device_id(s32 n) {
    if (D_0023BAB8[n].status == 0) {
        return 0;
    }
    if (D_0023BAB8[n].type == 0 || D_0023BAB8[n].type == 0x8000) {
        return 0;
    }
    return 1;
}
