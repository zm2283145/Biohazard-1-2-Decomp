// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > crypto > bio > bio_acc.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (bio_acc.c).
   BIO accessors, which are macros in SSLeay and functions in SSL-C: the retry flags, the callback and the method's
   name and type. */
/* crypto/bio/bio_acc.c */

/* SSL-C: the BIO accessors, macros of bio.h in SSLeay, are functions here. */
#include <stdio.h>
#include <errno.h>
#include "ssl/crypto/crypto.h"
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/bio/bio.h"
#include "ssl/crypto/stack/stack_2.h"

// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_set_flags
void BIO_set_flags(b, f) BIO *b;
int f;
{
    b->flags |= (f);
}

// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_get_flags
int BIO_get_flags(b)
BIO *b;
{
    return (b->flags);
}

// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_set_retry_special
void BIO_set_retry_special(b) BIO *b;
{
    b->flags |= (BIO_FLAGS_IO_SPECIAL | BIO_FLAGS_SHOULD_RETRY);
}

// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_set_retry_read
void BIO_set_retry_read(b) BIO *b;
{
    b->flags |= (BIO_FLAGS_READ | BIO_FLAGS_SHOULD_RETRY);
}

// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_set_retry_write
void BIO_set_retry_write(b) BIO *b;
{
    b->flags |= (BIO_FLAGS_WRITE | BIO_FLAGS_SHOULD_RETRY);
}

// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_clear_flags
void BIO_clear_flags(b, f) BIO *b;
int f;
{
    b->flags &= ~(f);
}

// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_clear_retry_flags
void BIO_clear_retry_flags(b) BIO *b;
{
    b->flags &= ~(BIO_FLAGS_RWS | BIO_FLAGS_SHOULD_RETRY);
}

// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_get_retry_flags
int BIO_get_retry_flags(b)
BIO *b;
{
    return (b->flags & (BIO_FLAGS_RWS | BIO_FLAGS_SHOULD_RETRY));
}

// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_should_read
int BIO_should_read(a)
BIO *a;
{
    return (a->flags & BIO_FLAGS_READ);
}

// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_should_write
int BIO_should_write(a)
BIO *a;
{
    return (a->flags & BIO_FLAGS_WRITE);
}

// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_should_io_special
int BIO_should_io_special(a)
BIO *a;
{
    return (a->flags & BIO_FLAGS_IO_SPECIAL);
}

// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_retry_type
int BIO_retry_type(a)
BIO *a;
{
    return (a->flags & BIO_FLAGS_RWS);
}

// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_should_retry
int BIO_should_retry(a)
BIO *a;
{
    return (a->flags & BIO_FLAGS_SHOULD_RETRY);
}

// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_set_bio_cb
void BIO_set_bio_cb(b, cb, arg) BIO *b;
long (*cb)();
char *arg;
{
    b->callback = cb;
    b->cb_arg = arg;
}

// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_method_name
char *BIO_method_name(b)
BIO *b;
{
    return (b->method->name);
}

// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_method_type
int BIO_method_type(b)
BIO *b;
{
    return (b->method->type);
}
