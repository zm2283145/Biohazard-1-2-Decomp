// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > ssl > ssl_connect_state.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (ssl_connect_state.c).
   SSL_set_connect_state: prepares a connection to act as the client. */

#include <stdio.h>
#include "ssl/crypto/objects/objects_2.h"
#include "ssl/crypto/lhash/lhash_2.h"
#include "ssl/ssl/ssl_locl_2.h"

// src: OPENBN ref/sslc-2.1.0/ssl/ssl_connect_state.c SSL_set_connect_state
void SSL_set_connect_state(s) SSL *s;
{
    s->new_session = 0;
    s->shutdown = 0;
    s->state = SSL_ST_CONNECT | SSL_ST_BEFORE;
    s->handshake_func = SSL_connect;
    ssl_clear_internal(s, 0);
}
