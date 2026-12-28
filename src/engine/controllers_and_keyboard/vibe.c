/* BOTH GAMES | engine > controllers and keyboard > vibe.c */
/* Controller vibration patterns, run by a task (slot 14). */
#include "sce.h"
#include "pad.h"
#include "task.h"
#include "options.h"

typedef struct {
    s16 frames;         /* 0: end */
    s16 pad2;
    u8 *motor;          /* 0x04: small on/off, large strength */
} VibStep;

typedef struct {
    u8 enabled;         /* 0x00: the pad can vibrate */
    u8 playing;         /* 0x01 */
    u8 pad2[0xC - 2];
    s16 timer;          /* 0x0C */
    s16 step;           /* 0x0E */
    VibStep *pattern;   /* 0x10 */
    u8 pad14[0x1C - 0x14];
} Vibration;

extern Vibration gVibration;
extern s32 D_0023BB58;
extern s32 D_0023BB5C;
s32 sceVibSetActParam(s32 socket, s32 n, u8 *mode, s32 len, u8 *data);

#define VIBRATION_PATTERN_COUNT 9
extern VibStep *gVibrationPatterns[VIBRATION_PATTERN_COUNT];  /* the patterns */

extern unsigned char D_00217124[];
#ifdef VERSION_F2
extern unsigned int D_0021CA10[];
#else
extern unsigned int D_00217118[];
#endif
extern unsigned int D_00217140[];
extern unsigned int D_00217150[];
extern unsigned int D_00217170[];
#ifdef VERSION_F2
extern unsigned int f2_D_0021CA20[];

extern unsigned int f2_D_0021CA90[];
#else
extern unsigned int D_00217190[];

extern unsigned int D_002171C0[];

extern unsigned int D_002171E0[];
#endif

#ifdef VERSION_F2
unsigned int D_00217118[2] = {
    0x00010000U,
    0x9F007F00U,
};
#endif

unsigned int D_00217130[4] = {
    0x00000001U,
    (unsigned int)D_00217118,
    0x00000000U,
    0x00000000U,
};

#ifdef VERSION_F2
u32 f2_D_0021C9F0[4] = {
    0xDF00BF00U,
    0x0000FF00U,
    0x00000000U,
    0x00000000U,
};

unsigned int D_0021CAD0[4] = {
    0x0000000AU,
    (unsigned int)f2_D_0021C9F0,
    0x00000000U,
    0x00000000U,
};
#else
u32 D_00217200[4] = {
    0x0000000AU,
    0x00217120U,
    0x00000000U,
    0x00000000U,
};
#endif

unsigned int D_00217210[4] = {
    0x0000000FU,
    (unsigned int)D_00217124,
    0x00000000U,
    0x00000000U,
};

#ifdef VERSION_F2
VibStep *gVibrationPatterns[9] = {
    (VibStep *)D_00217130, (VibStep *)D_0021CA10, (VibStep *)f2_D_0021CA20,
    (VibStep *)D_00217140, (VibStep *)D_00217150, (VibStep *)f2_D_0021CA90,
    (VibStep *)D_00217170, (VibStep *)D_0021CAD0, (VibStep *)D_00217210,
};
#else
VibStep *gVibrationPatterns[9] = {
    (VibStep *)D_00217130, (VibStep *)D_00217140, (VibStep *)D_00217150, (VibStep *)D_00217170, (VibStep *)D_00217190,
    (VibStep *)D_002171C0, (VibStep *)D_002171E0, (VibStep *)D_00217200, (VibStep *)D_00217210,
};
#endif

#ifdef VERSION_F2
extern unsigned char D_0021C9EC[];
extern unsigned char D_00217124[];
extern unsigned int D_00217118[];
#else
extern unsigned char D_0021711C[];
#endif

#ifdef VERSION_F2
unsigned int D_00217140[8] = {
    0x00000007U, (unsigned int)D_00217124, 0x00000008U, (unsigned int)((unsigned char *)D_00217118 + 2), 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00217150[12] = {
    0x00000008U, (unsigned int)D_00217124, 0x00000008U, (unsigned int)f2_D_0021C9F0, 0x00000008U,
    (unsigned int)D_0021C9EC, 0x00000006U, (unsigned int)((unsigned char *)D_00217118 + 2), 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U,
};

unsigned int D_00217170[8] = {
    0x00000005U, (unsigned int)D_0021C9EC, 0x00000005U, (unsigned int)((unsigned char *)D_00217118 + 2), 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_0021CA10[4] = {
    0x0000000FU, (unsigned int)((unsigned char *)D_00217118 + 2), 0x00000000U, 0x00000000U,
};

unsigned int f2_D_0021CA20[8] = {
    0x00000007U, (unsigned int)f2_D_0021C9F0, 0x00000008U, (unsigned int)((unsigned char *)D_00217118 + 2), 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int f2_D_0021CA90[8] = {
    0x0000000AU, (unsigned int)((unsigned char *)f2_D_0021C9F0 + 2), 0x0000000AU, (unsigned int)((unsigned char *)D_00217118 + 2),
    0x0000000AU, (unsigned int)(D_0021C9EC + 2), 0x00000000U, 0x00000000U,
};
#else
unsigned int D_00217118[2] = {
    0x00010000U, 0x9F007F00U,
};

u32 D_00217120[4] = {
    0xDF00BF00U, 0x0000FF00U, 0x00000000U, 0x00000000U,
};

unsigned int D_00217140[4] = {
    0x0000000FU, (unsigned int)((unsigned char *)D_00217118 + 2), 0x00000000U, 0x00000000U,
};

unsigned int D_00217150[8] = {
    0x00000007U, (unsigned int)D_00217120, 0x00000008U, (unsigned int)((unsigned char *)D_00217118 + 2), 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00217170[8] = {
    0x00000007U, (unsigned int)D_00217124, 0x00000008U, (unsigned int)((unsigned char *)D_00217118 + 2), 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00217190[12] = {
    0x00000008U, (unsigned int)D_00217124, 0x00000008U, (unsigned int)D_00217120, 0x00000008U,
    (unsigned int)D_0021711C, 0x00000006U, (unsigned int)((unsigned char *)D_00217118 + 2), 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U,
};

unsigned int D_002171C0[8] = {
    0x0000000AU, 0x00217122U, 0x0000000AU, 0x0021711AU, 0x0000000AU, (unsigned int)(D_0021711C + 2),
    0x00000000U, 0x00000000U,
};

unsigned int D_002171E0[8] = {
    0x00000005U, (unsigned int)D_0021711C, 0x00000005U, (unsigned int)((unsigned char *)D_00217118 + 2), 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U,
};
#endif

/* Clears the vibration state.
   Both games. */
void clear_vibration_state(void) {
    memset(&gVibration, 0, sizeof(Vibration));
}

/* Turns vibration on when the pad in this port is connected and off, stopping any pattern, when it is not.
   Both games. */
void refresh_vibration_connection(s32 port) {
    Vibration *v = &gVibration;

    if (ps2slot[port].state != 1) {
        v->enabled = 0;
        v->timer = 0;
        v->step = 0;
        v->pattern = NULL;
        v->playing = 0;
        return;
    }
    v->enabled = 1;
}

/* Sends the two motor bytes to the pad's vibration actuators, when it has them.
   Both games. */
void submit_vibration_bytes(s32 port, u8 *motor) {
    PadPort *pp = &ps2slot[port];
    u8 mode;
    u16 d;

    if (pp->actuators != 0 && pp->state == 1) {
        mode = 3;
        d = (motor[1] << 1) | (motor[0] & 1);
        sceVibSetActParam(pp->socket, 1, &mode, 2, (u8 *)&d);
    }
}

/* Switches both motors off and ends the running pattern.
   Both games. */
void stop_vibration_pattern(s32 port) {
    u8 off[2];

    off[0] = 0;
    off[1] = 0;
    submit_vibration_bytes(port, off);
    gVibration.timer = 0;
    gVibration.step = 0;
    gVibration.pattern = NULL;
    gVibration.playing = 0;
}

void advance_vibration_pattern(s32 port) {
    Vibration *v = &gVibration;

    if (gVibration.enabled != 0 && v->pattern != NULL) {
        v->timer -= (s16)(1 << gOptions.halfRate);
        if (v->timer <= 0) {
            v->timer = v->pattern[v->step].frames;
            if (v->timer == 0) {
                goto stop; /* match: the original shares one call to stop_vibration_pattern */
            }
            submit_vibration_bytes(port, v->pattern[v->step].motor);
            v->step++;
        }
        return;
    }
stop:
    stop_vibration_pattern(port);
}

/* Task: keeps the vibration state current each frame and advances the pattern that is playing.
   Both games. */
void run_vibration_task(Task *t) {
    switch (t->step) {
    case 0:
        clear_vibration_state();
        D_0023BB5C = 0;
        D_0023BB58 = 0;
        t->step++;
    case 1:
        refresh_vibration_connection(0);
        switch (gVibration.playing) {
        case 0:
            break;
        case 1:
            advance_vibration_pattern(0);
            break;
        }
        break;
    }
}

/* Starts vibration pattern n when the player's Vibration option is on and the pad has a motor; `port` is not used.
   Both games. */
void start_vibration_pattern(s32 port, s32 n) {
    Vibration *v = &gVibration;

    if (gOptions.vibration != 0 && v->enabled != 0 && n < VIBRATION_PATTERN_COUNT) {
        v->pattern = gVibrationPatterns[n];
        v->step = 0;
        v->timer = 1;
        v->playing = 1;
    }
}

/* Starts vibration pattern n (0 to 8) from its first step even when the player has turned vibration off (it skips the
   option the other function checks); `port` is not used.
   Both games. */
void start_vibration_pattern_ungated(s32 port, s32 n) {
    Vibration *v = &gVibration;

    if (gVibration.enabled != 0 && n < VIBRATION_PATTERN_COUNT) {
        v->pattern = gVibrationPatterns[n];
        v->step = 0;
        v->timer = 1;
        v->playing = 1;
    }
}

/* Starts vibration pattern n on pad port 0, respecting the player's Vibration option.
   Both games. */
void start_pad0_vibration(s32 n) {
    start_vibration_pattern(0, n);
}

/* Stops the vibration on pad port 0.
   Both games. */
void stop_pad0_vibration(void) {
    stop_vibration_pattern(0);
}
