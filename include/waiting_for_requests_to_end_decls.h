/* BOTH GAMES | include > waiting_for_requests_to_end_decls.h */
#ifndef WAITING_FOR_REQUESTS_TO_END_DECLS_H
#define WAITING_FOR_REQUESTS_TO_END_DECLS_H

#include "common.h"

#ifdef VERSION_F2
extern u8 gBrowserAwaitingAnswer;      /* File 2 only: cleared when a browser request answers, set while idle */
#endif

#endif
