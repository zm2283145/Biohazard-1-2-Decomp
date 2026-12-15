// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BD7540.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ll_append_tail: moves a node of the cipher preference list to its end.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD7540.c. */

#include "http/ssleay_091b_types.h"

typedef struct cipher_order_st {
    SSL_CIPHER *cipher;
    int active;
    int dead;
    struct cipher_order_st *next;
    struct cipher_order_st *prev;
} CIPHER_ORDER;

// src: PES6 src/overlays/https/func_00BD7540.c func_00BD7540
void ll_append_tail(CIPHER_ORDER **head, CIPHER_ORDER *curr, CIPHER_ORDER **tail) {
    if (curr == (*tail)) {
        return;
    }
    if (curr == (*head)) {
        *head = curr->next;
    }
    if (curr->prev != 0) {
        curr->prev->next = curr->next;
    }
    if (curr->next != 0) {
        curr->next->prev = curr->prev;
    }
    (*tail)->next = curr;
    curr->prev = *tail;
    curr->next = (void *)0;
    *tail = curr;
}
