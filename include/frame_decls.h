/* BOTH GAMES | include > frame_decls.h */
#ifndef FRAME_DECLS_H
#define FRAME_DECLS_H

#include "common.h"

void load_font_and_start_text_list(u32 mode);
extern u8 gBrowserLeaving;
#ifdef VERSION_F2
extern u8 gBrowserAwaitingAnswer;      /* File 2 only: cleared when a browser request answers, set while idle */
#endif

#endif
