/* BOTH GAMES | online > connection > cpinet_sleep.c */
/* CpInet: puts the calling thread to sleep for a number of ticks, woken by an alarm.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cpinet22.c. */
#include "capcom/types_4.h"
#include "system.h"

int GetThreadId();

int SetAlarm();

int SleepThread();

int CancelWakeupThread();

void interrupt_wakeup_thread_or_defer_current_thread_candidate(int thread);


/* The alarm handler: wakes the thread whose id arg points to.
   Both games. */
// src: MH1 0x002378D0
void al_cbfunc(int alarm, unsigned short ticks, int *arg) {
    interrupt_wakeup_thread_or_defer_current_thread_candidate(*arg);
    SYNC_EI();
}

/* CpInetDelayThread: network layer, delay thread.
   Sleeps for ms ticks of the alarm clock; al_cbfunc wakes the thread.
   Both games. */
// src: MH1 0x00237900
void CpInetDelayThread(int ms) {
    int id;

    id = GetThreadId();
    SetAlarm(ms & 0xFFFF, al_cbfunc, &id);
    SleepThread();
    CancelWakeupThread(id);
}
