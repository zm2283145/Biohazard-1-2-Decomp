/* FILE 2 ONLY | online > lobby > menus > sebank_f2.c */
/* NETWK.BIN, File 2: the lobby's music request (no File 1 twin). */
#include "cri.h"
#include "sce.h"
#include "object.h"

/* Asks for stream 10 on channel 0. */
void func_0058AD50(void) {
    request_stream_or_prior_transition(0, 10, 0);
}
