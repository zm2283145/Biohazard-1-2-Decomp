// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > crypto > x509 > by_dir.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (by_dir.c).
   X509_LOOKUP_hash_dir: the directory lookup method. */

/* crypto/x509/by_dir.c */
/* Copyright (C) 1995-1998 Eric Young (eay@cryptsoft.com)
 * All rights reserved.
 * See crypto/README for full SSLeay licensing terms.
 */

/* the donor headers' and sources' names for these */
#include <stdio.h>
#include <time.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/lhash/lhash_2.h"
#include "ssl/crypto/x509/x509_2.h"

extern X509_LOOKUP_METHOD D_00715450;

// src: OPENBN ref/sslc-2.1.0/crypto/x509/by_dir.c X509_LOOKUP_hash_dir
X509_LOOKUP_METHOD *X509_LOOKUP_hash_dir() {
    return (&D_00715450);
}
