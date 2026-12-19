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

#ifdef NON_MATCHING   /* the pointer to the state is set a little earlier in the original */
/* Counts the current step down and sends the next step's motor bytes when it ends; stops the pattern after its
   last step.
   Both games. */
void advance_vibration_pattern(s32 port) {
    Vibration *v = &gVibration;

    if (gVibration.enabled != 0 && v->pattern != NULL) {
        v->timer -= (s16)(1 << gOptions.halfRate);
        if (v->timer > 0) {
            return;
        }
        v->timer = v->pattern[v->step].frames;
        if (v->timer != 0) {
            submit_vibration_bytes(port, v->pattern[v->step].motor);
            v->step++;
            return;
        }
    }
    stop_vibration_pattern(port);
}
#endif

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
