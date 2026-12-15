// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > bn_me_word_mont_ctx_set_word.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (bn_me_word.c).
   bn_mont_ctx_set_word: the word method's set function: sets the Montgomery context for a modulus, or stores an
   exponent's program. */

#include <stdio.h>
#include "nethttp/sslc-2.1.0/crypto/bn/bn.h"
#include "rcom/bn_me.h"

void bn_zexpand(BIGNUM *a, int words);

#include "rcom/r_com.h"
#include <string.h>

/* The setFn of the word method. Mode 1 sets the Montgomery context from mod (BN_MONT_CTX_set_word)
 * and pads RR and N with zero words up to the nwords of the method; mode 3 stores the exponent
 * program of mod (BN_gen_exp_bits) in prog. Other modes return 1. In mode 3 the program pointer comes
 * back through nwords. */
// src: OPENBN ref/rcom-1.1.0/bn_me_word.c bn_mont_ctx_set_word
#line 65

int bn_mont_ctx_set_word(BN_ME_WORD *ctxArg, BIGNUM *mod, int mode, int flags, BN_CTX *bnctx) {
    int r;
    BN_MONT_CTX *mont;
    int nwords;
    unsigned char *prog;
    int i;

    if (mode == 1) {
        mont = ctxArg->mont;
        r = BN_MONT_CTX_set_word(mont, mod, bnctx);
        nwords = ctxArg->base.meth->nwords;

        /* match: Outbreak calls bn_zexpand */
        if (mod->top < nwords) {
            bn_zexpand(&(mont->RR), nwords);
            bn_zexpand(&(mont->N), nwords);
        }

        return r == 0;
    } else if (mode == 3) {
        i = BN_gen_exp_bits(mod, &prog, flags, bnctx);
        if (i < 2) {
            return 1;
        }

        if (ctxArg->prog != 0) {
            R_free(ctxArg->prog);
        }

        if ((ctxArg->prog = R_malloc(i)) == 0) {
            return 1;
        }

        memcpy(ctxArg->prog, prog, i);

        return 0;
    } else {
        return 1;
    }
}
