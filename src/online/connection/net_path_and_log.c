/* BOTH GAMES | online > connection > net_path_and_log.c */
/* Network helpers: turning a path's slashes into backslashes, and the connection log that was compiled out.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/net_arena.c. */

#include "capcom/common_9.h"
#include "capcom/sif_2.h"
#include "capcom/arena.h"
#include "capcom/libkernl_2.h"

/* Turns every '/' of a path into a backslash.
   Both games. */
// src: MH2 0x0030E420
// src: MH1 0x0022FE10
s32 SlashToBackslash(char *path) {
    while (*path != 0) {
        if (*path == '/') {
            *path = '\\';
        }
        path++;
    }
    return 0;
}

/* The network code's log, compiled out: it does nothing. Its callers pass three numbers
 * before the format and its arguments (seen: 1, 26 or 27, 1, and 1, 7, 0).
 * Both games. */
// src: MH2 0x0030E460
// src: MH1 0x0022FE50
void InetDbgPrint(s32 level, s32 id, s32 flags, char *format, ...) {
}
