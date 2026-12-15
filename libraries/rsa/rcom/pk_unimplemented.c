// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > pk_unimplemented.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk_unimplemented.c).
   pk_unimplemented: fills the PK method slots that are not supported; returns 2. */

/*
 * pk_unimplemented: the method of an unimplemented PK_METH slot. It reads no argument.
 */

// src: OPENBN ref/rcom-1.1.0/pk_unimplemented.c pk_unimplemented
int pk_unimplemented() {
    return 2;
}
