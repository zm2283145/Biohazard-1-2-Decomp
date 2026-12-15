// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > sony > libhttp > scehttp_http_status_is_redirect.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttp.c).
   check_state: meant to say whether a response is a redirect to follow. */

#include <ctype.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "http/scehttp_2.h"

/* Returns 1 if the response is a redirect to follow. */
// src: OPENBN src/http/scehttp.c http_status_is_redirect
int check_state(struct sceHTTPClient *conn) {
    int ret = 0;

    switch (conn->response.status_code / 100) {
    case 3:
        switch (conn->response.status_code) {
        case 300:
        case 301:
        case 302:
        case 303:
        case 305:
        case 307:
            ret = 1;
            break;
        case 304:
            ret = 0;
            break;
        }
    case 1:  /* @bug: case 3 falls through, so this always returns 0 */
    case 2:
    case 4:
    case 5:
        ret = 0;
        break;
    }
    return ret;
}
