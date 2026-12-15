// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDCE40.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_get_pubkey.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDCE40.c. */

#include "http/m2c.h"
#include "nethttp/sslc/x509_obj.h"

s32 X509_PUBKEY_get(s32);

// src: PES6 src/overlays/https/func_00BDCE40.c func_00BDCE40
s32 X509_get_pubkey(void *cert) {
    void *info;

    if ((cert == NULL) || (info = ((SslcX509 *)cert)->cert_info, (info == NULL))) {
        return 0;
    }
    return X509_PUBKEY_get(((SslcCertInfo *)info)->key);
}
