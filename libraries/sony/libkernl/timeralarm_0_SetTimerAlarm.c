// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > timeralarm_0_SetTimerAlarm.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/timeralarm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sdk/libkernl.h"

typedef unsigned long u_long;

#define KE_NO_ALARM 0x80008005
#define KE_ILLEGAL_HANDLER 0x80000016

typedef struct Alarm {
    struct Alarm *next;
    volatile int counter;
    AlarmCallback callback;
    void *arg;
} Alarm;

#define ALARM_ID(a, counter) (((int)(a) << 4) | ((counter) & 0xfe) | 1)

extern Alarm *freeAlarms;

int AlarmHandler(int counter, int schedule, int actual, Alarm *alarm);

// src: DW4 src/sony/libkernl/timeralarm.c SetTimerAlarm
int SetTimerAlarm(u_long clocks, AlarmCallback callback, void *arg)  {
    Alarm *alarm;
    Alarm *head;
    int counter;
    int intr;
    if (callback == 0) return KE_ILLEGAL_HANDLER;
    intr = DIntr();
    head = freeAlarms;
    if (head) freeAlarms = head->next;
    alarm = head;
    if (alarm == 0) {
        if (intr) EIntr();
        return KE_NO_ALARM;
    }
    counter = AllocTimerCounter();
    if (counter < 0) {
        alarm->next = freeAlarms;
        freeAlarms = alarm;
        alarm->counter = 0;
        if (intr) EIntr();
        return counter;
    }
    alarm->callback = callback;
    alarm->arg = arg;
    alarm->counter = counter;
    SetTimerHandler(counter, clocks, AlarmHandler, alarm);
    StartTimerCounter(counter);
    if (intr) EIntr();
    return ALARM_ID(alarm, counter);
}
