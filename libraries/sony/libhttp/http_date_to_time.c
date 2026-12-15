// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libhttp > http_date_to_time.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpdate.c). */

int asctime_date2time(const char *str, int len, long long *out);

long long rfc_date2time(const char *str, int len, long long *out);

/* Reads an HTTP date: asctime's form has a space after the three letters of the day. */
// src: OPENBN src/http/scehttpdate.c sceHTTPLibDateToTime
int sceHTTPLibDateToTime(const char *str, int len, long long *out) {
    long long r;

    if (len < 3) {
        return -1;
    }
    if (str[3] == ' ') {
        r = asctime_date2time(str, len, out);
    } else {
        r = rfc_date2time(str, len, out);
    }
    return r; /* match: the two parsers are declared with different results */
}
