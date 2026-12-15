/* BOTH GAMES | engine > controllers and keyboard > padread.c */
/* Reading the controller each frame: libpad2's data becomes the game's button bits, stick angles and
   hold counters. */
#include "common.h"
#include "pad.h"

double atan2(double y, double x);
double sqrt(double x);

extern u8 D_0023BAAC;           /* a controller of a known type is in */
extern u32 D_00223790[];        /* the game's button bits, in libpad2 order */

void read_pad_port0(void);
extern f32 D_00239CAC;      /* stick scale */
extern f32 D_00239CB0;      /* 2 pi */
extern u8 D_002136B0[];     /* direction bits for 16 angles */
extern u8 D_002136A0[];         /* d-pad: opposite directions cancel */
extern u8 D_0023BADC;
extern u8 D_0023BAE0;
s32 decode_controller_packet(s32 port);
s32 scePad2GetState(s32 socket);
s32 scePad2Read(s32 socket, u8 *data);
s32 scePad2GetButtonProfile(s32 socket, u8 *profile);
s32 sceVibGetProfile(s32 socket, u8 *info); /* libdbc: actuator info */
s32 sceVibSetActParam(s32 socket, s32 n, u8 *mode, s32 len, u8 *data); /* libdbc: send actuator data */
extern PadMap D_00213620[16]; /* map for a digital pad */
extern PadMap D_002135A0[16]; /* map for an analog pad */
void service_input_device_init(s32 port);
s32 convert_raw_stick_axis_deadzone(u32 v);

/* Updates a pad's button state: previous, current, newly pressed, newly released and changed. */
// src: MH1 0x0018EFD0
void flupdate_pad_button_data(Input *in, u32 buttons) {
    in->prev = in->cur;
    in->cur = buttons;
    in->pressed = in->cur & (in->prev ^ in->cur);
    in->released = in->prev & (in->prev ^ in->cur);
    in->changed = in->pressed | in->released;
}

/* Counts how many frames each of 24 buttons has been held, up to 255. */
void tick_24_saturating_raw_button_hold_bytes(Input *in) {
    s16 i;

    for (i = 0; i < 24; i++) {
        if (in->cur & D_00223790[i]) {
            if (*(u8 *)&in->hold[i] != 0xFF) {
                (*(u8 *)&in->hold[i])++;
            }
        } else {
            in->hold[i] = 0;
        }
    }
}

/* Copies port 0's state into the game's controller view and updates its buttons. */
#pragma push
#pragma opt_propagation off
void copy_port0_pad_state(void) {
    Input *in;
    PadInfo *p;

    read_pad_port0();
    p = &D_00292D80[0];
    D_0023BAAC = 0;
    D_0023BAB8->status = p->status;
    D_0023BAB8->flags = p->flags;
    D_0023BAB8->type = p->type;
    *(f32 *)D_0023BAB8->id = *(f32 *)&p->port;
    in = D_0023BAB8;
    if (in->type != 0 && in->type != 0x8000) {
        D_0023BAAC++;
    }
    p = &D_00292D80[0];
    in->right = p->right;
    in->left = p->left;
    flupdate_pad_button_data(in, p->buttons);
    tick_24_saturating_raw_button_hold_bytes(D_0023BAB8);
    D_0023BAB8->pressed2 = D_0023BAB8->pressed;
}
#pragma pop

/* A stick axis (0-255) to -127..127, with a dead zone from 88 to 167. */
s32 convert_raw_stick_axis_deadzone(u32 v) {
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

/* A stick's angle and how far it's pushed; below `dead` it counts as centred. */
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

/* Turns an analog stick position into one of eight directions, or 0 when it is near the centre. */
// src: MH1-SYM 0x00195670
u8 lever_analog_to_digital(PadStick *s) {
    if (s->mag < 0x25) {
        return 0;
    }
    return D_002136B0[(u32)(s->angle / 22.5f)];
}

/* Reads port 0 into D_00292D80: d-pad cleanup, stick angles and their direction bits. */
#pragma push
#pragma opt_propagation off
void read_pad_port0(void) {
    PadInfo *p;
    PadVec *dz;
    s32 r;
    s32 l;

    if (decode_controller_packet(0) != 0) {

        p = &D_00292D80[0];
        dz = &D_0023BAE8[0];
        p->vibrate = ps2slot[0].vibrate;
        p->buttons = (p->buttons & 0xFFF0) | D_002136A0[p->buttons & 0xF];
        compute_stick_angle_and_magnitude(&p->right, dz->y);
        compute_stick_angle_and_magnitude(&p->left, dz->z);
        r = lever_analog_to_digital(&p->right) & 0xFF;
        l = lever_analog_to_digital(&p->left) & 0xFF;
        p->buttons |= r << 16;
        p->buttons |= l << 20;
    }
    D_0023BADC = D_0023BAE0;
}
#pragma pop

#ifdef NON_MATCHING /* not matching, and not checked instruction by instruction: some offsets, constants or calls read
   differently from the original (the original unrolls the copies) */
/* Read a socket: connect, read the button profile once, then the buttons and sticks every frame. */
void service_input_device_init(s32 port) {
    PadData *raw = &D_00292D40[port];
    PadPort *pp;
    u8 prof[4];
    u8 info[4];
    u8 d[0x20];
    s32 i;

    *raw = D_00292D20[port];
    pp = &ps2slot[port];
    switch (scePad2GetState(pp->socket)) {
    case 1:
        pp->state = 2;
        if (pp->tries == 0) {
            *raw = D_00292D00;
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
                D_00292D80[port].type = 1;
                D_00292D80[port].flags = 0;
                for (i = 0; i < 16; i++) {
                    D_00292C80[port][i] = D_00213620[i];
                }
                break;
            case 1:
                D_00292D80[port].type = 1;
                D_00292D80[port].flags = 0x60;
                for (i = 0; i < 16; i++) {
                    D_00292C80[port][i] = D_002135A0[i];
                }
                break;
            case 2:
                D_00292D80[port].type = 1;
                D_00292D80[port].flags = 0x73;
                for (i = 0; i < 16; i++) {
                    D_00292C80[port][i] = D_002135A0[i];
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
                *raw = D_00292D00;
                break;
            }
            if (pp->vibTimer != 0 && --pp->vibTimer == 0) {
                flPADShockSet(port, 0, 0);
            }
        }
        D_00292D80[port].status = pp->state;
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
    *raw = D_00292D00;
    D_00292D80[port].type = 0;
    D_00292D80[port].flags = 0;
    D_00292D80[port].status = pp->state;
}
#endif

/* This frame's buttons and sticks for a port. */
#ifdef NON_MATCHING   /* not matching: 153 of 205 words differ. With convert_raw_stick_axis_deadzone static the frame, calls and copy loop agree; what is left is register choice (the original keeps port*32 in a2 and the PadData pointer in a3, ours uses v1/a1) and the original shares one 'return 1' tail */
s32 decode_controller_packet(s32 port) {
    s32 i;
    u32 b;

    if (ps2slot[port].state == 0) {
        return 0;
    }
    service_input_device_init(port);
    if (D_00292D40[port].status == 0xFF) {
        D_00292D80[port].buttons = 0;
        D_00292D80[port].right.x = 0;
        D_00292D80[port].right.y = 0;
        D_00292D80[port].left.x = 0;
        D_00292D80[port].left.y = 0;
        return 1;
    }
    if (D_00292D80[port].type != 0 && !(D_00292D80[port].type & 1)) {
        D_00292D80[port].type = 0x8000;
    }
    D_00292D40[port].buttons = ~D_00292D40[port].buttons;
    switch (D_00292D80[port].type) {
    case 0x01:
    case 0x02:
    case 0x04:
    case 0x08:
    case 0x10:
    case 0x20:
        b = 0;
        for (i = 0; i < 16; i++) {
            if (D_00292D40[port].buttons & D_00292C80[port][i].mask) {
                b |= D_00223790[i];
            }
        }
        D_00292D80[port].buttons = b;
        if (D_00292D80[port].flags & 0x20) {
            D_00292D80[port].right.x = convert_raw_stick_axis_deadzone(D_00292D40[port].stick[2]);
            D_00292D80[port].right.y = convert_raw_stick_axis_deadzone(D_00292D40[port].stick[3]);
        }
        if (D_00292D80[port].flags & 0x40) {
            D_00292D80[port].left.x = convert_raw_stick_axis_deadzone(D_00292D40[port].stick[0]);
            D_00292D80[port].left.y = convert_raw_stick_axis_deadzone(D_00292D40[port].stick[1]);
        }
        D_00292D20[port] = D_00292D40[port];
        D_00292D20[port].buttons = ~D_00292D20[port].buttons;
        break;
    default:
        D_00292D80[port].buttons = 0;
        D_00292D80[port].right.x = 0;
        D_00292D80[port].right.y = 0;
        D_00292D80[port].left.x = 0;
        D_00292D80[port].left.y = 0;
        break;
    }
    return 1;
}
#endif

/* Stores the setting that fixes the analog mode. */
// src: MHG 0x00157870
void tarPADFixedAnalogSelectSwitch(u8 v) {
    D_0023BAE0 = v;
}

/* Stores the setting that fixes the analog mode (calls tarPADFixedAnalogSelectSwitch). */
void flPADFixedAnalogSelectSwitch(u8 v) {
    tarPADFixedAnalogSelectSwitch(v);
}

/* Returns the stored analog mode setting. */
// src: MHG 0x00151CB0
u8 get_analog_mode(void) {
    return D_0023BAAC;
}

/* Boot: wait while a controller is still being identified; then how many known ones are in. */
s32 wait_for_controller_identify(void) {
    u8 i;

    for (i = 0; i < 1; i++) {
        if (D_0023BAB8[i].status == 2) {
            return -1;
        }
    }
    flPADFixedAnalogSelectSwitch(1);
    return (s8)get_analog_mode();
}
