// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > timeralarm_0_AlarmHandler.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/timeralarm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sdk/libkernl.h"

typedef struct Alarm {
    struct Alarm *next;
    volatile int counter;
    AlarmCallback callback;
    void *arg;
} Alarm;

#define ALARM_ID(a, counter) (((int)(a) << 4) | ((counter) & 0xfe) | 1)

extern Alarm *freeAlarms;

/* The counter's handler: calls the callback with the alarm's id, and frees the alarm (returning -1,
 * which stops the counter's handler) when the callback returns 0. */
// src: DW4 src/sony/libkernl/timeralarm.c AlarmHandler
int AlarmHandler(int counter, int schedule, int actual, Alarm *alarm)  {
    int next;
    next = alarm->callback(ALARM_ID(alarm, counter), schedule, actual, alarm->arg);
    if (next == 0) {
        alarm->next = freeAlarms;
        freeAlarms = alarm;
        alarm->counter = 0;
        return -1;
    }
    return next;
}
