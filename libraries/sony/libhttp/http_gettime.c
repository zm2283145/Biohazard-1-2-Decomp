// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libhttp > http_gettime.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp): the current time, from the disc drive's clock. The clock is read
   again only once an alarm has marked the last reading as old. */

typedef union {
    unsigned char b[8]; /* BCD: seconds 1, minutes 2, hours 3, day 5, month 6, year 7 */
    unsigned long all;
} CdClock;

extern int D_00715174;

/* 1: the clock has to be read again */
extern CdClock D_0071FC80;

/* the last reading */
extern int date_timer;

/* the alarm that sets D_00715174 */
int DIntr(void);

int EIntr(void);

int sceCdReadClock(CdClock *clock);

unsigned long TimerUSec2BusClock(unsigned int sec, unsigned int usec);

int SetTimerAlarm(unsigned long clocks, int (*handler)(), void *arg);

int handler();

long maketime(int year, int month, int day, int hour, int min, int sec);

#define BCD(x) (((x) >> 4) * 10 + ((x) & 0xf))

long sceHTTPLibGetTime(void) {
    CdClock now;
    int intr, id;

    intr = DIntr();
    if (D_00715174) {
        D_00715174 = 0;
        if (intr) {
            EIntr();
        }
        if (!sceCdReadClock(&now)) {
            return -1;
        }
        intr = DIntr();
        D_0071FC80 = now;
        if (intr) {
            EIntr();
        }
        id = SetTimerAlarm(TimerUSec2BusClock(0, 500000), handler, &D_00715174);
        if (id < 0) {
            return -1;
        }
        date_timer = id;
    } else {
        if (intr) {
            EIntr();
        }
    }
    return maketime(BCD(D_0071FC80.b[7]) + 2000, BCD(D_0071FC80.b[6]), BCD(D_0071FC80.b[5]), BCD(D_0071FC80.b[3]),
                    BCD(D_0071FC80.b[2]), BCD(D_0071FC80.b[1]));
}
