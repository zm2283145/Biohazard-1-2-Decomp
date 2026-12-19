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
s32 scale_stick_axis(u32 v);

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
s32 scale_stick_axis(u32 v) {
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

#ifdef NON_MATCHING /* not matching, and not checked instruction by instruction: some offsets, constants or calls read
   differently from the original (the original unrolls the copies) */
/* Read a socket: connect, read the button profile once, then the buttons and sticks every frame.
   Both games. */
void read_pad_socket(s32 port) {
    PadData *raw = &gPadRawData[port];
    PadPort *pp;
    u8 prof[4];
    u8 info[4];
    u8 d[0x20];
    s32 i;

    *raw = ps2pad_backup[port];
    pp = &ps2slot[port];
    switch (scePad2GetState(pp->socket)) {
    case 1:
        pp->state = 2;
        if (pp->tries == 0) {
            *raw = ps2pad_clear;
            if (scePad2GetButtonProfile(pp->socket, prof) < 0) {
                return;
            }
            pp->profile = prof[0] | (prof[1] << 8) | ((prof[3] << 24) | (prof[2] << 16));
            if (sceVibGetProfile(pp->socket, info) >= 0) {
                pp->actuators = info[0];
            }
            if (pp->profile & 0xFFFF0000) {
                if (pp->profile & 0xFFF00000) {
                    pp->kind = 2;
                } else {
                    pp->kind = 1;
                }
            } else {
                pp->kind = 0;
            }
            switch (pp->kind) {
            case 0:
                gPadStates[port].type = 1;
                gPadStates[port].flags = 0;
                for (i = 0; i < 16; i++) {
                    gPadButtonMaps[port][i] = gDigitalPadMap[i];
                }
                break;
            case 1:
                gPadStates[port].type = 1;
                gPadStates[port].flags = 0x60;
                for (i = 0; i < 16; i++) {
                    gPadButtonMaps[port][i] = gAnalogPadMap[i];
                }
                break;
            case 2:
                gPadStates[port].type = 1;
                gPadStates[port].flags = 0x73;
                for (i = 0; i < 16; i++) {
                    gPadButtonMaps[port][i] = gAnalogPadMap[i];
                }
                break;
            }
            if (!(pp->actuators & 3)) {
                pp->vibrate = 0;
            } else {
                pp->vibrate = 1;
            }
            pp->tries++;
        } else {
            if (scePad2Read(pp->socket, d) < 0) {
                return;
            }
            pp->state = 1;
            raw->status = 0;
            raw->unk1 = 0;
            raw->buttons = (d[0] << 8) | d[1];
            switch (pp->kind) {
            case 2:
                raw->stick[0] = d[2];
                raw->stick[1] = d[3];
                raw->stick[2] = d[4];
                raw->stick[3] = d[5];
                for (i = 0; i < 12; i++) {
                    raw->pressure[i] = d[6 + i];
                }
                break;
            case 1:
                raw->stick[0] = d[2];
                raw->stick[1] = d[3];
                raw->stick[2] = d[4];
                raw->stick[3] = d[5];
                break;
            case 0:
                break;
            default:
                *raw = ps2pad_clear;
                break;
            }
            if (pp->vibTimer != 0 && --pp->vibTimer == 0) {
                flPADShockSet(port, 0, 0);
            }
        }
        gPadStates[port].status = pp->state;
        return;
    case 0:
        pp->state = 1;
        break;
    default:
        pp->state = 2;
        break;
    }
    pp->tries = 0;
    pp->unk4 = 0;
    pp->vibrate = 0;
    pp->profile = 0;
    pp->actuators = 0;
    *raw = ps2pad_clear;
    gPadStates[port].type = 0;
    gPadStates[port].flags = 0;
    gPadStates[port].status = pp->state;
}
#endif

/* Reads a port's data for this frame: flips the active-low buttons, maps the hardware bits to the game's bits through
   the pad's map, and scales the sticks.
   Both games. */
#ifdef NON_MATCHING   /* not matching: 153 of 205 words differ. With scale_stick_axis static the frame, calls and copy loop agree; what is left is register choice (the original keeps port*32 in a2 and the PadData pointer in a3, ours uses v1/a1) and the original shares one 'return 1' tail */
s32 decode_controller_packet(s32 port) {
    s32 i;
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
        b = 0;
        for (i = 0; i < 16; i++) {
            if (gPadRawData[port].buttons & gPadButtonMaps[port][i].mask) {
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
#endif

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
    return (s8)is_known_pad_in_port0();
}
