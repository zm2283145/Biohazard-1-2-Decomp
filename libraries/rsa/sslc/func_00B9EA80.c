// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00B9EA80.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_PRINTABLE_type.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9EA80.c. */

// src: PES6 src/overlays/https/func_00B9EA80.c func_00B9EA80
int ASN1_PRINTABLE_type(unsigned char *s, int len) {
    int c;
    int ia5 = 0;
    int t61 = 0;
    if (len <= 0) {
        len = -1;
    }
    if (s == 0) {
        return 19;
    }
    while ((*s) && ((len--) != 0)) {
        c = *(s++);
        if (!(((((((((((((((((c >= 'a') && (c <= 'z')) || ((c >= 'A') && (c <= 'Z'))) || (c == ' ')) ||
                          ((c >= '0') && (c <= '9'))) ||
                         (c == ' ')) ||
                        (c == '\'')) ||
                       (c == '(')) ||
                      (c == ')')) ||
                     (c == '+')) ||
                    (c == ',')) ||
                   (c == '-')) ||
                  (c == '.')) ||
                 (c == '/')) ||
                (c == ':')) ||
               (c == '=')) ||
              (c == '?'))) {
            ia5 = 1;
        }
        if (c & 0x80) {
            t61 = 1;
        }
    }

    if (t61) {
        return 20;
    }
    if (ia5) {
        return 22;
    }
    return 19;
}
