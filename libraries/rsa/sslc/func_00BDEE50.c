// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDEE50.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509v3_cleanup_extensions: frees the registered extension methods.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/X509v3_cleanup_extensions.c. */

#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

extern void sk_free(STACK *);

extern STACK *extensions;

// src: PES6 src/overlays/https/X509v3_cleanup_extensions.c X509v3_cleanup_extensions
void X509v3_cleanup_extensions(void) {
    int i;
    if (extensions != 0) {
        for (i = 0; i < extensions->num; i++) {
            R_free((char *)extensions->data[i]);
        }

        sk_free(extensions);
        extensions = (void *)0;
    }
}
