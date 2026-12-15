// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB43C0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   EVP_read_pw_string: asks for a passphrase, with the stored default prompt when none is given.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB43C0.c. */

/* the shared headers below still use these donor placeholders */
#define func_00BAF0D0 passwd_read_pw_string
#include "http/evp_prompt.h"

// src: PES6 src/overlays/https/func_00BB43C0.c func_00BB43C0
int EVP_read_pw_string(char *buffer, int size, char *prompt, int verify) {
    if (!prompt && D_007206A8[0]) {
        prompt = D_007206A8;
    }
    return passwd_read_pw_string(buffer, size, prompt, verify);
}
