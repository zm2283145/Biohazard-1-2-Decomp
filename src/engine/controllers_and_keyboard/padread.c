/* BOTH GAMES | engine > controllers and keyboard > padread.c */
/* Reading the controller each frame: libpad2's data becomes the game's button bits, stick angles and
   hold counters. */
#include "common.h"
#include "pad.h"

double atan2(double y, double x);
double sqrt(double x);

extern u8 D_0023BAAC;           /* a controller of a known type is in */
extern u32 gPadButtonBits[];        /* the game's button bits, in libpad2 order */

void read_pad_port0(void);
extern f32 D_00239CAC;      /* stick scale */
extern f32 D_00239CB0;      /* 2 pi */
extern u8 gStickDirectionBits[];     /* direction bits for 16 angles */
extern u8 gDpadCancelTable[];         /* d-pad: opposite directions cancel */
extern u8 D_0023BADC;
extern u8 gFixedAnalogSwitch;
s32 decode_controller_packet(s32 port);
s32 scePad2GetState(s32 socket);
s32 scePad2Read(s32 socket, u8 *data);
s32 scePad2GetButtonProfile(s32 socket, u8 *profile);
s32 sceVibGetProfile(s32 socket, u8 *info); /* libdbc: actuator info */
s32 sceVibSetActParam(s32 socket, s32 n, u8 *mode, s32 len, u8 *data); /* libdbc: send actuator data */
extern PadMap gDigitalPadMap[16]; /* map for a digital pad */
extern PadMap gAnalogPadMap[16]; /* map for an analog pad */
void read_pad_socket(s32 port);
static s32 scale_stick_axis(u32 v);

#ifdef VERSION_F2
extern unsigned char D_001FE000[];
void f2_func_00100000();
#else
extern unsigned char htci_err_obj[];
void func_00100000();
#endif

PadMap gAnalogPadMap[16] = {
    { 0x1000, 1 },
    { 0x4000, 1 },
    { 0x8000, 1 },
    { 0x2000, 1 },
    { 0x40, 2 },
    { 0x20, 2 },
    { 0x2, 3 },
    { 0x1, 3 },
    { 0x80, 2 },
    { 0x10, 2 },
    { 0x8, 3 },
    { 0x4, 3 },
    { 0x200, 0 },
    { 0x400, 0 },
    { 0x100, 0 },
    { 0x800, 0 },
};

PadMap gDigitalPadMap[16] = {
    { 0x400, 0 },
    { 0x1000, 0 },
    { 0x2000, 0 },
    { 0x800, 0 },
    { 0x10, 0 },
    { 0x8, 0 },
    { 0x8000, 0 },
    { 0x4000, 0 },
    { 0x20, 0 },
    { 0x4, 0 },
    { 0x2, 0 },
    { 0x1, 0 },
    { 0x0, 0 },
    { 0x0, 0 },
    { 0x100, 0 },
    { 0x200, 0 },
};

u8 gDpadCancelTable[16] = {
    0, 1, 2, 0, 4, 5, 6, 4, 8, 9, 10, 8,
    0, 1, 2, 0,
};

u8 gStickDirectionBits[16] = {
    8, 9, 9, 1, 1, 5, 5, 4, 4, 6, 6, 2, 2, 10, 10, 8,
};

#ifdef VERSION_F2
unsigned int gPadButtonBits[28] = {
    0x00000001U, 0x00000002U, 0x00000004U, 0x00000008U, 0x00000010U, 0x00000020U, 0x00000040U, 0x00000080U,
    0x00000100U, 0x00000200U, 0x00000400U, 0x00000800U, 0x00001000U, 0x00002000U, 0x00004000U, 0x00008000U,
    0x00010000U, 0x00020000U, 0x00040000U, 0x00080000U, (unsigned int)f2_func_00100000,
    (unsigned int)D_001FE000, 0x00400000U, 0x00800000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};
#else
unsigned int gPadButtonBits[28] = {
    0x00000001U, 0x00000002U, 0x00000004U, 0x00000008U, 0x00000010U, 0x00000020U, 0x00000040U, 0x00000080U,
    0x00000100U, 0x00000200U, 0x00000400U, 0x00000800U, 0x00001000U, 0x00002000U, 0x00004000U, 0x00008000U,
    0x00010000U, 0x00020000U, 0x00040000U, 0x00080000U, (unsigned int)func_00100000,
    (unsigned int)htci_err_obj, 0x00400000U, 0x00800000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U,
};
#endif

#ifdef VERSION_F2
u32 D_00239D7C[12] = {
    0x3E4CCCCD, 0x40C90FDB, 0x39C90FDB, 0xBF7AE148, 0x3D4CCCCD, 0xBE61C776, 0xBF688332, 0x3E5792FB, 0xC0C7DF3B,
    0xC0DCDD2F, 0x40C2C083, 0x3ECCCCCD,
};
#endif

/* Updates a pad's button state: previous, current, newly pressed, newly released and changed.
   Both games. */
// src: MH1 0x0018EFD0
void flupdate_pad_button_data(Input *in, u32 buttons) {
    in->prev = in->cur;
    in->cur = buttons;
    in->pressed = in->cur & (in->prev ^ in->cur);
    in->released = in->prev & (in->prev ^ in->cur);
    in->changed = in->pressed | in->released;
}

/* Counts how many frames each of 24 buttons has been held, up to 255.
   Both games. */
void count_button_hold_frames(Input *in) {
    s16 i;

    for (i = 0; i < 24; i++) {
        if (in->cur & gPadButtonBits[i]) {
            if (*(u8 *)&in->hold[i] != 0xFF) {
                (*(u8 *)&in->hold[i])++;
            }
        } else {
            in->hold[i] = 0;
        }
    }
}

/* poll_port0_pad: poll port 0 controller.
   Reads pad port 0 and updates the game's input record: known-pad flag, sticks, buttons, edges and hold counts. The
   input record is the first of gPadInputPorts.
   Both games. */
/* match: needs `#pragma opt_propagation off` (set when matched; not re-tried in the review). */
#pragma push
#pragma opt_propagation off
void poll_port0_pad(void) {
    Input *in;
    PadInfo *p;

    read_pad_port0();
    p = &gPadStates[0];
    D_0023BAAC = 0;
    gPadInputPorts->status = p->status;
    gPadInputPorts->flags = p->flags;
    gPadInputPorts->type = p->type;
    *(f32 *)gPadInputPorts->id = *(f32 *)&p->port;
    in = gPadInputPorts;
    if (in->type != 0 && in->type != 0x8000) {
        D_0023BAAC++;
    }
    p = &gPadStates[0];
    in->right = p->right;
    in->left = p->left;
    flupdate_pad_button_data(in, p->buttons);
    count_button_hold_frames(gPadInputPorts);
    gPadInputPorts->pressed2 = gPadInputPorts->pressed;
}
#pragma pop

/* A stick axis (0-255) to -127..127; the bytes 87 to 168 give 0 (the dead zone).
   Both games. */
static s32 scale_stick_axis(u32 v) {
    f32 f = v;

    if (f >= 128.0f) {
        f -= 168.0f;
        if (f < 0.0f) {
            f = 0.0f;
        }
    } else {
        if (f > 87.0f) {
            f = 87.0f;
        }
        f -= 87.0f;
    }
    f *= D_00239CAC;
    return f;
}

/* A stick's angle and how far it's pushed; below `dead` it counts as centred.
   Both games. */
/* match: needs `#pragma opt_propagation off` (set when matched; not re-tried in the review). */
#pragma push
#pragma opt_propagation off
#ifdef VERSION_F2_PAL
void compute_stick_angle_and_magnitude(PadStick *s, s16 dead) {
    f32 rad;

    if ((s->y | s->x) == 0) {
        rad = 0.0f;
    } else {
        rad = atan2(-s->y, s->x);
        if (rad < 0.0f) {
            rad += D_00239CB0;
        }
    }
    s->rad = rad;
    s->angle = 360.0f * (rad / D_00239CB0);
    s->mag = sqrt((double)(s->x * s->x) + (double)(s->y * s->y));
    if (s->mag > 0x7F) {
        s->mag = 0x7F;
    }
    if (s->mag < dead) {
        s->x = 0;
        s->y = 0;
        s->rad = 0;
        s->angle = 0;
        s->mag = 0;
    }
}
#else
void compute_stick_angle_and_magnitude(PadStick *s, s16 dead) {
    f32 zero;
    f32 rad;

    if ((s->y | s->x) == 0) {
        zero = 0.0f;
        rad = zero;
    } else {
        rad = atan2(-s->y, s->x);
        zero = 0.0f;
        if (rad < zero) {
            rad += D_00239CB0;
        }
    }
    s->rad = rad;
    s->angle = 360.0f * (rad / D_00239CB0);
    s->mag = sqrt((double)(s->x * s->x) + (double)(s->y * s->y));
    if (s->mag > 0x7F) {
        s->mag = 0x7F;
    }
    if (s->mag < dead) {
        s->x = 0;
        s->y = 0;
        s->rad = zero;
        s->angle = 0;
        s->mag = 0;
    }
}
#endif
#pragma pop

/* Returns the direction bits of a stick pushed past 37, picked from 16 slices of its angle; 0 near the centre.
   Both games. */
// src: MH1-SYM 0x00195670
u8 lever_analog_to_digital(PadStick *s) {
    if (s->mag < 0x25) {
        return 0;
    }
    return gStickDirectionBits[(u32)(s->angle / 22.5f)];
}

/* read_pad_port0: read controller port 0.
   Reads port 0 into gPadStates: d-pad cleanup, stick angles and their direction bits.
   Both games. */
/* match: needs `#pragma opt_propagation off` (set when matched; not re-tried in the review). */
#pragma push
#pragma opt_propagation off
void read_pad_port0(void) {
    PadInfo *p;
    PadVec *dz;
    s32 r;
    s32 l;

    if (decode_controller_packet(0) != 0) {

        p = &gPadStates[0];
        dz = &gPadDeadZones[0];
        p->vibrate = ps2slot[0].vibrate;
        p->buttons = (p->buttons & 0xFFF0) | gDpadCancelTable[p->buttons & 0xF];
        compute_stick_angle_and_magnitude(&p->right, dz->y);
        compute_stick_angle_and_magnitude(&p->left, dz->z);
        r = lever_analog_to_digital(&p->right) & 0xFF;
        l = lever_analog_to_digital(&p->left) & 0xFF;
        p->buttons |= r << 16;
        p->buttons |= l << 20;
    }
    D_0023BADC = gFixedAnalogSwitch;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/* Read a socket: connect, read the button profile once, then the buttons and sticks every frame.
   Ported from Monster Hunter 2's decomp (mh2-decomp, CC0): Pad_ReadPort.
   Both games. */
// src: MH2 0x0018B800
/* match: built at optimization level 4, as MH2's pad code is; at level 3 the registers differ. */
void read_pad_socket(s32 port) {
    u8 data[40];
    u8 buttonProfile[4];
    u8 vibBytes[4];
    s32 i;

    gPadRawData[port] = ps2pad_backup[port];
    /* scePad2GetState: 1 goes on to read; 0 and the rest read as no pad */
    switch (scePad2GetState(ps2slot[port].socket)) {
    case 1:
        ps2slot[port].state = 2;
        break;
    case 0:
        ps2slot[port].state = 1;
        ps2slot[port].tries = 0;
        ps2slot[port].unk4 = 0;
        ps2slot[port].vibrate = 0;
        ps2slot[port].profile = 0;
        ps2slot[port].actuators = 0;
        gPadRawData[port] = ps2pad_clear;
        gPadStates[port].type = 0;
        gPadStates[port].flags = 0;
        gPadStates[port].status = ps2slot[port].state;
        return;
    case 2:
    case 3:
    default:
        ps2slot[port].state = 2;
        ps2slot[port].tries = 0;
        ps2slot[port].unk4 = 0;
        ps2slot[port].vibrate = 0;
        ps2slot[port].profile = 0;
        ps2slot[port].actuators = 0;
        gPadRawData[port] = ps2pad_clear;
        gPadStates[port].type = 0;
        gPadStates[port].flags = 0;
        gPadStates[port].status = ps2slot[port].state;
        return;
    }
    if (ps2slot[port].tries == 0) {
        gPadRawData[port] = ps2pad_clear;
        if (scePad2GetButtonProfile(ps2slot[port].socket, buttonProfile) < 0) {
            return;
        }
        ps2slot[port].profile =
            (buttonProfile[3] << 24) | (buttonProfile[2] << 16) | (buttonProfile[1] << 8) | buttonProfile[0];
        if (sceVibGetProfile(ps2slot[port].socket, vibBytes) >= 0) {
            ps2slot[port].actuators = vibBytes[0];
        }
        /* the profile's high half lists the analog parts: the sticks from bit
         * 16, the pressures from bit 20 */
        if (ps2slot[port].profile & 0xFFFF0000) {
            if (ps2slot[port].profile & 0xFFF00000) {
                ps2slot[port].kind = 2;
            } else {
                ps2slot[port].kind = 1;
            }
        } else {
            ps2slot[port].kind = 0;
        }
        switch (ps2slot[port].kind) {
        case 0:
            gPadStates[port].type = 1;
            gPadStates[port].flags = 0;
            for (i = 0; i < 16; i++) {
                gPadButtonMaps[port][i].mask = gDigitalPadMap[i].mask;
                gPadButtonMaps[port][i].unk4 = gDigitalPadMap[i].unk4;
            }
            break;
        case 1:
            gPadStates[port].type = 1;
            gPadStates[port].flags = 0x60;
            for (i = 0; i < 16; i++) {
                gPadButtonMaps[port][i].mask = gAnalogPadMap[i].mask;
                gPadButtonMaps[port][i].unk4 = gAnalogPadMap[i].unk4;
            }
            break;
        case 2:
            gPadStates[port].type = 1;
            gPadStates[port].flags = 0x73;
            for (i = 0; i < 16; i++) {
                gPadButtonMaps[port][i].mask = gAnalogPadMap[i].mask;
                gPadButtonMaps[port][i].unk4 = gAnalogPadMap[i].unk4;
            }
            break;
        }
        if ((ps2slot[port].actuators & 3) == 0) {   /* neither motor */
            ps2slot[port].vibrate = 0;
        } else {
            ps2slot[port].vibrate = 1;
        }
        ps2slot[port].tries++;
    } else {
        if (scePad2Read(ps2slot[port].socket, data) < 0) {
            return;
        }
        ps2slot[port].state = 1;
        gPadRawData[port].status = 0;
        gPadRawData[port].unk1 = 0;
        gPadRawData[port].buttons = (data[0] << 8) | data[1];
        switch (ps2slot[port].kind) {
        case 0:
            break;
        case 1:
            gPadRawData[port].stick[0] = data[2];
            gPadRawData[port].stick[1] = data[3];
            gPadRawData[port].stick[2] = data[4];
            gPadRawData[port].stick[3] = data[5];
            break;
        case 2:
            gPadRawData[port].stick[0] = data[2];
            gPadRawData[port].stick[1] = data[3];
            gPadRawData[port].stick[2] = data[4];
            gPadRawData[port].stick[3] = data[5];
            gPadRawData[port].pressure[0] = data[6];
            gPadRawData[port].pressure[1] = data[7];
            gPadRawData[port].pressure[2] = data[8];
            gPadRawData[port].pressure[3] = data[9];
            gPadRawData[port].pressure[4] = data[10];
            gPadRawData[port].pressure[5] = data[11];
            gPadRawData[port].pressure[6] = data[12];
            gPadRawData[port].pressure[7] = data[13];
            gPadRawData[port].pressure[8] = data[14];
            gPadRawData[port].pressure[9] = data[15];
            gPadRawData[port].pressure[10] = data[16];
            gPadRawData[port].pressure[11] = data[17];
            break;
        default:
            gPadRawData[port] = ps2pad_clear;
            break;
        }
        if (ps2slot[port].vibTimer != 0) {
            if (--ps2slot[port].vibTimer == 0) {
                flPADShockSet(port, 0, 0);
            }
        }
    }
    gPadStates[port].status = ps2slot[port].state;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/* Reads a port's data for this frame: flips the active-low buttons, maps the hardware bits to the game's bits through
   the pad's map, and scales the sticks.
   Both games. */
/* match: optimization level 4, as read_pad_socket (MH2 builds its pad code so). */
s32 decode_controller_packet(s32 port) {
    u16 *btn;
    s32 i;
    PadMap *map;
    u32 b;

    if (ps2slot[port].state == 0) {
        return 0;
    }
    read_pad_socket(port);
    if (gPadRawData[port].status == 0xFF) {
        gPadStates[port].buttons = 0;
        gPadStates[port].right.x = 0;
        gPadStates[port].right.y = 0;
        gPadStates[port].left.x = 0;
        gPadStates[port].left.y = 0;
        return 1;
    }
    if (gPadStates[port].type != 0 && !(gPadStates[port].type & 1)) {
        gPadStates[port].type = 0x8000;
    }
    gPadRawData[port].buttons = ~gPadRawData[port].buttons;
    switch (gPadStates[port].type) {
    case 0x01:
    case 0x02:
    case 0x04:
    case 0x08:
    case 0x10:
    case 0x20:
#ifdef VERSION_F2_PAL
        b = 0;
        map = gPadButtonMaps[port];
#else
        map = gPadButtonMaps[port];
        b = 0;
#endif
#ifndef VERSION_F2_PAL
        btn = &gPadRawData[port].buttons;
#endif
        for (i = 0; i < 16; i++) {
#ifdef VERSION_F2_PAL
            if (gPadRawData[port].buttons & map[i].mask) {
#else
            if (*btn & map[i].mask) {
#endif
                b |= gPadButtonBits[i];
            }
        }
        gPadStates[port].buttons = b;
        if (gPadStates[port].flags & 0x20) {
            gPadStates[port].right.x = scale_stick_axis(gPadRawData[port].stick[2]);
            gPadStates[port].right.y = scale_stick_axis(gPadRawData[port].stick[3]);
        }
        if (gPadStates[port].flags & 0x40) {
            gPadStates[port].left.x = scale_stick_axis(gPadRawData[port].stick[0]);
            gPadStates[port].left.y = scale_stick_axis(gPadRawData[port].stick[1]);
        }
        ps2pad_backup[port] = gPadRawData[port];
        ps2pad_backup[port].buttons = ~ps2pad_backup[port].buttons;
        break;
    default:
        gPadStates[port].buttons = 0;
        gPadStates[port].right.x = 0;
        gPadStates[port].right.y = 0;
        gPadStates[port].left.x = 0;
        gPadStates[port].left.y = 0;
        break;
    }
    return 1;
}
#pragma pop

/* Stores the switch that locks the pads to analog mode.
   Both games. */
// src: MHG 0x00157870
void tarPADFixedAnalogSelectSwitch(u8 v) {
    gFixedAnalogSwitch = v;
}

/* flPADFixedAnalogSelectSwitch: Capcom's low-level library, controller fixed analog select switch.
   Sets the analog lock; the same as tarPADFixedAnalogSelectSwitch. File 1 only: File 2's twin is
   forward_analog_select_switch (own1_f2.c).
   File 1 only. */
void flPADFixedAnalogSelectSwitch(u8 v) {
    tarPADFixedAnalogSelectSwitch(v);
}

/* Returns 1 when a controller of a known type is in port 0, else 0. Capcom's name for it is get_analog_mode, but it
   does not read the analog mode.
   Both games. */
// src: MHG 0x00151CB0
u8 is_known_pad_in_port0(void) {
    return D_0023BAAC;
}

/* Boot check, called each frame: -1 while the pad in port 1 is still being identified; otherwise turns the analog lock
   on and returns 1 when a known pad is in, else 0. File 1 only: File 2's twin is check_first_pad_ready (own2_f2.c).
   File 1 only. */
s32 poll_pad_identify(void) {
    u8 i;

    for (i = 0; i < 1; i++) {
        if (gPadInputPorts[i].status == 2) {
            return -1;
        }
    }
    flPADFixedAnalogSelectSwitch(1);
#ifdef VERSION_F1_PAL
    /* only a pad of type 1 with both sticks will do */
    if (gPadInputPorts[0].type == 0) {
        return -2;
    }
    if (gPadInputPorts[0].type != 1 || gPadInputPorts[0].flags != 0x73) {
        return -2;
    }
#endif
    return (s8)is_known_pad_in_port0();
}

#ifndef VERSION_F2
#undef D_00239CAC
f32 D_00239CAC = 1.46000004f;
#endif

#ifdef VERSION_F2
f32 D_00239CAC = 1.46f;
#else
f32 D_00239CB0 = 6.2831855f;
#endif
