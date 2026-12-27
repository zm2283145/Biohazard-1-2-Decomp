// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > sony > libhttp > scehttpdate_parse.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpdate.c).
   HTTP dates: parsing the RFC 1123, RFC 850 and asctime forms into seconds, and formatting a time as RFC 1123. */

/* the donor headers' and sources' names for these */
#define g_days_in_month ndays
#define g_monthName monstr
#define g_wdayName wdaystr
#define http_make_time maketime
#define http_parse_2digits digit2
#define http_parse_4digits digit4
#define http_parse_month month3
#define http_parse_weekday wkday
#define http_parse_weekday_long weekday
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "http/scehttp_2.h"

extern char g_days_in_month[2][12];

extern const char *g_wdayName[7];

extern const char *g_monthName[12];

int http_parse_weekday(const char *str);

int http_parse_weekday_long(const char *str, int len);

int http_parse_month(const char *str);

int http_parse_2digits(const char *p);

int http_parse_4digits(const char *p);

long long http_make_time(int year, int month, int day, int hour, int min, int sec);

/* Parses "Wdy, DD Mon YYYY HH:MM:SS GMT" (RFC 1123), or the RFC 850 form
   with the full weekday name and '-' between the date fields. Returns 0, or
   -1 on error. */
const char D_0071A700[] = " GMT";

extern unsigned char D_0071A538[];
#ifdef VERSION_F2
extern unsigned char D_0071A558[];

extern unsigned char D_0071A568[];

extern unsigned char D_0071A578[];

extern unsigned char D_0071A588[];

extern unsigned char D_0071A598[];

extern unsigned char D_0071A5A8[];

extern unsigned char D_0071A5B8[];
#else
extern unsigned char D_0071A548[];

extern unsigned char D_0071A558[];

extern unsigned char D_0071A568[];

extern unsigned char D_0071A578[];

extern unsigned char D_0071A588[];

extern unsigned char D_0071A598[];

extern unsigned char D_0071A5A8[];

extern unsigned char D_0071A5B8[];
#endif

char ndays[2][12] __attribute__((section(".data.ndays"))) = {
    { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 },
    { 31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 },
};

char D_0071A530[16] __attribute__((section(".data.D_0071A530"))) =
    "Sat\0\0\0\0\0"
    "Fri";

#ifdef VERSION_F2
char D_0071A540[] __attribute__((section(".data.D_0071A540"))) = "Thu";

char D_0071A548[8] __attribute__((section(".data.D_0071A548"))) = "Wed";
#else
char D_0071A540[16] __attribute__((section(".data.D_0071A540"))) =
    "Thu\0\0\0\0\0"
    "Wed";
#endif

char D_0071A550[16] __attribute__((section(".data.D_0071A550"))) =
    "Tue\0\0\0\0\0"
    "Mon";

char D_0071A560[16] __attribute__((section(".data.D_0071A560"))) =
    "Sun\0\0\0\0\0"
    "Dec";

const char *wdaystr[7] __attribute__((section(".data.wdaystr"))) = {
    (const char *)D_0071A560, (const char *)D_0071A558, (const char *)D_0071A550, (const char *)D_0071A548,
    (const char *)D_0071A540, (const char *)D_0071A538, (const char *)D_0071A530,
};

char D_0071A570[16] __attribute__((section(".data.D_0071A570"))) =
    "Nov\0\0\0\0\0"
    "Oct";

char D_0071A580[16] __attribute__((section(".data.D_0071A580"))) =
    "Sep\0\0\0\0\0"
    "Aug";

char D_0071A590[16] __attribute__((section(".data.D_0071A590"))) =
    "Jul\0\0\0\0\0"
    "Jun";

char D_0071A5A0[16] __attribute__((section(".data.D_0071A5A0"))) =
    "May\0\0\0\0\0"
    "Apr";

char D_0071A5B0[16] __attribute__((section(".data.D_0071A5B0"))) =
    "Mar\0\0\0\0\0"
    "Feb";

char D_0071A5C0[16] __attribute__((section(".data.D_0071A5C0"))) = "Jan";

const char *monstr[12] __attribute__((section(".data.monstr"))) = {
    (const char *)D_0071A5C0, (const char *)D_0071A5B8, (const char *)D_0071A5B0, (const char *)D_0071A5A8,
    (const char *)D_0071A5A0, (const char *)D_0071A598, (const char *)D_0071A590, (const char *)D_0071A588,
    (const char *)D_0071A580, (const char *)D_0071A578, (const char *)D_0071A570, (const char *)D_0071A568,
};

// src: OPENBN src/http/scehttpdate.c http_parse_date_fmt2
long long rfc_date2time(const char *str, int len, long long *out) {
    const char *end;
    char sep1, sep2;
    int day, month, year, hour, min, sec, leap;

    end = sceHTTPLibSkipToken((char *)str);
    if ((end - str == 3 ? http_parse_weekday(str) : http_parse_weekday_long(str, end - str)) < 0) {
        goto bad;
    }
    len -= end - str;
    if (len < 26) {
        goto bad;
    }
    str = end;
    if (*str++ != ',') {
        goto bad;
    }
    sep1 = *str++;
    if (sep1 != ' ') {
        goto bad;
    }
    day = http_parse_2digits(str);
    if (day <= 0) {
        goto bad;
    }
    str += 2;
    if (*str != sep1 && *str != '-') {
    bad: /* match: the shared failure sits here */
        return -1;
    }
    sep2 = *str++;
    month = http_parse_month(str);
    if (month <= 0) {
        goto bad;
    }
    if (month >= 13) {
        goto bad;
    }
    str += 3;
    if (*str++ != sep2) {
        goto bad;
    }
    year = http_parse_4digits(str);
    if (year < 1970) {
        goto bad;
    }
    str += 4;
    if (*str++ != ' ') {
        goto bad;
    }
    hour = http_parse_2digits(str);
    if (hour < 0) {
        goto bad;
    }
    if (hour >= 24) {
        goto bad;
    }
    str += 2;
    sep2 = *str++;
    if (sep2 != ':') {
        goto bad;
    }
    min = http_parse_2digits(str);
    if (min < 0) {
        goto bad;
    }
    if (min >= 60) {
        goto bad;
    }
    str += 2;
    if (*str++ != sep2) {
        goto bad;
    }
    sec = http_parse_2digits(str);
    if (sec < 0) {
        goto bad;
    }
    if (sec >= 60) {
        goto bad;
    }
    if (sceHTTPLibStrsub(str + 2, D_0071A700 /* " GMT" */) != 0) {
        goto bad;
    }
    if (year % 4 != 0) {
        goto notleap;
    }
    if (year % 100 != 0) {
        goto isleap;
    }
    if (year % 400 != 0) {
        goto notleap;
    }
isleap:
    leap = 1;
    goto gotleap;
notleap:
    leap = 0;
gotleap:
    if (g_days_in_month[leap][month - 1] < day) {
        goto bad;
    }
    *out = http_make_time(year, month, day, hour, min, sec);
    return 0;
}

/* Parses an asctime-like date, "Wdy Mon DD YYYY HH:MM:SS". Returns 0, or
   -1 on error. */
// src: OPENBN src/http/scehttpdate.c http_parse_date_fmt1
long long asctime_date2time(const char *str, int len, long long *out) {
    const char *end;
    char sep, c;
    int day, month, year, hour, min, sec, leap;

    end = sceHTTPLibSkipToken((char *)str);
    if ((end - str == 3 ? http_parse_weekday(str) : http_parse_weekday_long(str, end - str)) < 0) {
        goto bad;
    }
    len -= end - str;
    if (len < 21) {
        return -1;
    }
    str = end;
    sep = *str++;
    if (sep != ' ') {
        goto bad;
    }
    month = http_parse_month(str);
    if (month <= 0) {
        goto bad;
    }
    if (month >= 13) {
        goto bad;
    }
    str += 3;
    c = *str++;
    if (c != sep) {
        goto bad;
    }
    sep = c;
    day = http_parse_2digits(str);
    if (day <= 0) {
        goto bad;
    }
    str += 2;
    c = *str++;
    if (c != sep) {
        goto bad;
    }
    sep = c;
    year = http_parse_4digits(str);
    if (year < 1970) {
        goto bad;
    }
    str += 4;
    if (*str++ != sep) {
        goto bad;
    }
    hour = http_parse_2digits(str);
    if (hour < 0) {
        goto bad;
    }
    if (hour >= 24) {
        goto bad;
    }
    str += 2;
    sep = *str++;
    if (sep != ':') {
        goto bad;
    }
    min = http_parse_2digits(str);
    if (min < 0) {
        goto bad;
    }
    if (min >= 60) {
        goto bad;
    }
    str += 2;
    if (*str++ != sep) {
        goto bad;
    }
    sec = http_parse_2digits(str);
    if (sec < 0) {
        goto bad;
    }
    if (sec >= 60) {
        goto bad;
    }
    if (year % 4 != 0) {
        goto notleap;
    }
    if (year % 100 != 0) {
        goto isleap;
    }
    if (year % 400 != 0) {
        goto notleap;
    }
isleap:
    leap = 1;
    goto gotleap;
notleap:
    leap = 0;
gotleap:
    if (g_days_in_month[leap][month - 1] < day) {
    bad: /* match: the shared failure sits here */
        return -1;
    }
    *out = http_make_time(year, month, day, hour, min, sec);
    return 0;
}

/* Formats t (seconds since the epoch, UTC) as an RFC 1123 date in a new
   32-byte buffer. */
const char D_0071A708[] = "%s, %02d %s %4d %02d:%02d:%02d GMT";

// src: OPENBN src/http/scehttpdate.c sceHTTPLibTimeToDate
char *sceHTTPLibTimeToDate(long long when) {
    unsigned int t; /* match: the time is split up as 32-bit */
    char *buf;
    int sec, min, hour;
    int wday, years, yday, mon, leap;

    buf = xmalloc(32);
    if (buf == 0) {
        return 0;
    }

    t = (int)when;
    sec = t % 60;
    t /= 60;
    min = t % 60;
    t /= 60;
    hour = t % 24;
    t /= 24;
    wday = (t + 4) % 7;
    years = t / 365;
    if (years * 365 + (years + 1) / 4 > t) {
        years--;
    }
    yday = t - (years * 365 + (years + 1) / 4);

    leap = years % 4 == 2;
    mon = 0;
    yday -= g_days_in_month[leap][0];
    if (yday >= 0) {
        do {
            mon++;
            if (mon >= 12) {
                break;
            }
            yday -= g_days_in_month[leap][mon];
        } while (yday >= 0);
    }

    yday += g_days_in_month[leap][mon] + 1;
    sprintf(buf, D_0071A708 /* "%s, %02d %s %4d %02d:%02d:%02d GMT" */, g_wdayName[wday], yday, g_monthName[mon],
            years + 1970, hour, min, sec);
    buf[29] = 0;
    return buf;
}
