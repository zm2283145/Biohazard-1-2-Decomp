// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > timeralarm_0_iReleaseTimerAlarm.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/timeralarm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sdk/libkernl.h"
#define KE_ILLEGAL_ID 0x80008002

typedef struct Alarm {
    struct Alarm *next;
    volatile int counter;
    AlarmCallback callback;
    void *arg;
} Alarm;

#define ALARM_OF(id) ((Alarm *)(((unsigned int)(id) >> 8) << 4))

extern Alarm *freeAlarms;

// src: DW4 src/sony/libkernl/timeralarm.c iReleaseTimerAlarm
int iReleaseTimerAlarm(int id)  {
    Alarm *alarm;
    int result;
    alarm = ALARM_OF(id);
    if (id < 0 || ((id ^ alarm->counter) & 0xff) != 0) return KE_ILLEGAL_ID;
    result = iFreeTimerCounter(alarm->counter);
    if (result == 0) {
        alarm->next = freeAlarms;
        freeAlarms = alarm;
        alarm->counter = 0;
    }
    return result;
}
