// cc: mwcps2-3.0.3-020716 -O3 -sdatathreshold 0
/* FILE 2 ONLY | engine > sound > delay_thread_f2.c */
/* The sound driver (Sdr): making a thread wait. SdrDelayThread sets an alarm and sleeps; wake_thread_on_alarm, the
   alarm
   handler (sdr.c), wakes the thread again.
   From Marvel vs. Capcom 2's decomp (g-guthrie/mvc2-ps2-decomp, used with the author's permission):
   src/register_packet_wait_00422C20.c. */
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

s32 GetThreadId(void);
s32 SetAlarm(u16 time, void (*callback)(s32, u16, void *), void *common);
s32 SleepThread(void);
void wake_thread_on_alarm(s32 alarmId, u16 time, void *common);

/* SdrDelayThread: sound driver, delay thread.
   Sleeps for time horizontal lines: sets an alarm that wakes the thread. -2 when no alarm is free.
   File 2 only. */
// src: MVC2 src/register_packet_wait_00422C20.c func_00422C20
s32 SdrDelayThread(s32 time) {
    s32 threadId;
    s32 result;

    threadId = GetThreadId();
    result = SetAlarm((u16)time, wake_thread_on_alarm, (void *)(u32)threadId);
    if (result < 0) {
        return -2;
    }
    return SleepThread();
}
