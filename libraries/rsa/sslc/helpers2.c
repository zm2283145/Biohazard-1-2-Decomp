// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > helpers2.c */
/* NETHTTP.BIN: libhttp's connect alarm handler. The name is the game's symbol lists' (Monster Hunter's symbols). */
#include "http/scehttp_2.h"

void iSignalSema(int sema);

/* The alarm that ends a connection attempt that takes too long. */
int calarm_handler(int id, unsigned short time, int a, struct sceHTTPClient *conn) {
    conn->connect_alarm = -1;
    conn->sock_flags |= 4;
    iSignalSema(conn->connect_sema);
    return 0;
}
