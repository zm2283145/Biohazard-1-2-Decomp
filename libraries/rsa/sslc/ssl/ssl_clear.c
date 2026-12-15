// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > ssl > ssl_clear.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (ssl_clear.c). SSL_clear and ssl_clear_internal: SSL_clear is a
   wrapper of ssl_clear_internal in SSL-C. */

#include <stdio.h>
#include "ssl/crypto/objects/objects_2.h"
#include "ssl/crypto/lhash/lhash_2.h"
#include "ssl/ssl/ssl_locl_2.h"

// src: OPENBN ref/sslc-2.1.0/ssl/ssl_clear.c SSL_clear
int SSL_clear(s)
SSL *s;
{
    return (ssl_clear_internal(s, 0));
}
