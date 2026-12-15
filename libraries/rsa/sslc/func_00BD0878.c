// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BD0878.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl2_part_read: after a short SSL 2 read, reports an error message the peer sent, and keeps the bytes received so
   far.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD0878.c. */

#include "nethttp/sslc/err.h"
#include "http/types_5.h"

typedef struct {
    s32 length;
    char *data;
    s32 capacity;
} SSLBuffer;

typedef struct {
    u8 reserved00[0x3c];
    SSLBuffer *init_buf;
    s32 init_num;
} SSL;

extern int ssl_mt_error(int error);

// src: PES6 src/overlays/https/func_00BD0878.c func_00BD0878
int ssl2_part_read(SSL *s, unsigned long function, int count) {
    unsigned char *data;
    int error;
    if (s->init_num == 0 && count >= 3) {
        data = (unsigned char *)s->init_buf->data;
        if (data[0] == 0) {
            error = (data[1] << 8) | data[2];
            ERR_put_error(20, (int)function, ssl_mt_error(error), 0, 0);
        }
    }
    if (count < 0) {
        return count;
    }
    s->init_num += count;
    return 0;
}
