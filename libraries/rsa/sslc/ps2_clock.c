// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > ps2_clock.c */
/* NETHTTP.BIN: RCOM's time on the PS2: the clock of the disc drive, and the conversion to seconds since 1970. */

/* The members of the C library's struct tm the conversion uses. */
struct PsTm {
    /* 0x00 */ int tm_sec;
    /* 0x04 */ int tm_min;
    /* 0x08 */ int tm_hour;
    /* 0x0C */ int tm_mday;
    /* 0x10 */ int tm_mon;
    /* 0x14 */ int tm_year; /* since 1900 */
    /* 0x18 */ int tm_yday;
};

/* days before each month, [leap year][month] */

const unsigned short __mon_yday[2][13] __attribute__((section(".data.__mon_yday"))) = {
    { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334, 365 },
    { 0, 31, 60, 91, 121, 152, 182, 213, 244, 274, 305, 335, 366 },
};

/* The days of the year before day mday (from 0) of month mon, plus mday. */
int get_yday(int year, int mon, int mday) {
    return __mon_yday[year % 4 == 0 && (year % 100 != 0 || year % 400 == 0)][mon] + mday;
}

long mktime(const struct PsTm *tm);

long ydhms_tm_diff(int year, int yday, int hour, int min, int sec, const struct PsTm *tm);

int sceCdReadClock(unsigned char *clock);

int decode_one_packed_bcd_byte_without_digit_validation(unsigned char *bcd);

/* The disc drive's clock as seconds since 1970, or -1. */
long sceGetTime(void) {
    unsigned char clock[8];
    struct PsTm tm;

    if (!sceCdReadClock(clock) || clock[0] != 0) {
        return -1;
    }
    tm.tm_year = decode_one_packed_bcd_byte_without_digit_validation(&clock[7]) + 100;
    tm.tm_mon = decode_one_packed_bcd_byte_without_digit_validation(&clock[6]) - 1;
    tm.tm_mday = decode_one_packed_bcd_byte_without_digit_validation(&clock[5]);
    tm.tm_hour = decode_one_packed_bcd_byte_without_digit_validation(&clock[3]);
    tm.tm_min = decode_one_packed_bcd_byte_without_digit_validation(&clock[2]);
    tm.tm_sec = decode_one_packed_bcd_byte_without_digit_validation(&clock[1]);
    tm.tm_yday = get_yday(tm.tm_year + 1900, tm.tm_mon, tm.tm_mday);
    return mktime(&tm);
}

extern int date_timer;

/* Seconds since 1970 of a broken-down UTC time, a month outside 0 to 11 carried into the year and the seconds held
   to 0 to 59. */
long mktime(const struct PsTm *tm) {
    struct PsTm epoch;
    int sec = tm->tm_sec;
    int min = tm->tm_min;
    int hour = tm->tm_hour;
    int mday = tm->tm_mday;
    int mon = tm->tm_mon;
    int year = tm->tm_year;
    int rest = mon % 12;
    int negative = rest < 0;
    int requested; /* the year, since 1900, with whole years of months moved into it */
    int month;
    int full;
    int yday;

    month = negative * 12 + rest;
    requested = year + (mon / 12 - negative);
    full = requested + 1900;
    yday = __mon_yday[full % 4 == 0 && (full % 100 != 0 || full % 400 == 0)][month] + mday - 1;
    if (sec < 0) {
        sec = 0;
    }
    if (sec > 59) {
        sec = 59;
    }
    epoch.tm_sec = 0;
    epoch.tm_min = 0;
    epoch.tm_hour = 0;
    epoch.tm_year = 70;
    epoch.tm_yday = 0;
    return ydhms_tm_diff(requested, yday, hour, min, sec, &epoch);
}

/* The seconds from the time *tm to the time of the given year (since 1900), day of the year, hour, minute and second;
   1 without tm. The leap days between the two years are counted by fours, hundreds and four hundreds.
   The computation is the one of the GNU C library's mktime.c, whose name the symbol list gives it; this C was written
   from the disassembly. */
long ydhms_tm_diff(int year, int yday, int hour, int min, int sec, const struct PsTm *tm) {
    int to_fours, from_fours, to_hundreds, from_hundreds;

    if (tm == 0) {
        return 1;
    }
    /* the fours, hundreds and four hundreds of years before each year, counted from the year 0 */
    to_fours = (year >> 2) + (1900 >> 2) - !(year & 3);
    from_fours = (tm->tm_year >> 2) + (1900 >> 2) - !(tm->tm_year & 3);
    to_hundreds = to_fours / 25 - (to_fours % 25 < 0);
    from_hundreds = from_fours / 25 - (from_fours % 25 < 0);
    {
        int to_cycles = to_hundreds >> 2;
        int from_cycles = from_hundreds >> 2;
        int leap_days = (to_fours - from_fours) - (to_hundreds - from_hundreds) + (to_cycles - from_cycles);
        long years = year - (long)tm->tm_year;
        long days = 365 * years + leap_days + (yday - tm->tm_yday);
        long hours = 24 * days + (hour - tm->tm_hour);
        long minutes = 60 * hours + (min - tm->tm_min);

        return 60 * minutes + (sec - tm->tm_sec);
    }
}

/* The alarm that ends a wait for the clock. */
int handler(int id, int scheduled, int actual, int *expired) {
    *expired = 1;
    date_timer = -1;
    return 0;
}
