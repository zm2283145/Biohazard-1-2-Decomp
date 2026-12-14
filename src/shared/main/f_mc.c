/* Memory card: whether a controller port's card is connected.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/mc/f_mc.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#ifndef VERSION_F2
#define MemcardWork D_00308D74
#endif

#include "mh1/g_alias.h"
#include "mh1/types.h"
#include "mh1/mcw.h"

// src: MH1 0x00280D00
int McActConChk(port)
int port;
{
    return MemcardWork.state[port];
}
