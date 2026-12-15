// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > sony > libhttp > scehttpredirect.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpredirect.c). HTTP redirection: the Location headers of a response
   and the redirection option of a connection. */

#include "http/scehttp_2.h"

/* Enables redirection (up to count times) through option 3, or 4 if flag
   is set. */
/* Returns a NULL-terminated array with copies of the values of the
   "Location" headers (case-insensitive) of the response. */
// src: OPENBN src/http/scehttpredirect.c sceHTTPSetRedirection
#line 59

int sceHTTPSetRedirection(struct sceHTTPClient *conn, struct sceHTTPParsedURI *uri, int flag) {
    int option_id;
    int result;

    if (conn == 0 || uri == 0) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);  /* @bug: conn may be NULL here */
        return -1;
    }
    option_id = flag ? 4 : 3;
    result = sceHTTPSetOption(conn, option_id, uri);
    if (result < 0) {
        return -1;
    }
    conn->redirect_flag = 1;
    return 0;
}
