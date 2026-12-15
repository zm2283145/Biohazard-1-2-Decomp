// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > sony > libhttp > http_access.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp): small accessors of a client. The names are the game's symbol lists'
   (Monster Hunter's symbols). */
#include "http/scehttp_2.h"

void lap_start(struct sceHTTPClient *conn) {
    conn->start_time = 0;
}

int laptime(struct sceHTTPClient *conn) {
    return conn->start_time;
}

/* An alarm ended the transfer, or it was aborted. */
int io_interrupted(struct sceHTTPClient *conn) {
    return conn->sock_flags & 0xC;
}

int io_aborted(struct sceHTTPClient *conn) {
    return conn->sock_flags & 0x8;
}

struct sceHTTPResponse *sceHTTPGetResponse(struct sceHTTPClient *conn) {
    return &conn->response;
}

int sceHTTPGetClientError(struct sceHTTPClient *conn) {
    return conn->client_error;
}

long long sceHTTPGetContentLength(struct sceHTTPClient *conn) {
    return conn->response.content_length;
}
