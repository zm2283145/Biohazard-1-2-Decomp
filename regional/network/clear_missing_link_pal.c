// cc: mwcps2-3.0b52-030722 -O3,p -sdatathreshold 0 -str readonly
/* PAL FILE 2 | online > connection > clear_missing_link_pal.c */
/* Forgetting that the network cable or line was missing. */
#include "common.h"

extern s32 Inet_interface_problem_status;
#define NET_IF_ERR_NO_LINK 3    /* the network device gives no status, or says it has no link */

/* Forgets the problem when it was a missing link, and returns the problem that is left. */
s32 clear_missing_link_problem(void) {
    switch (Inet_interface_problem_status) {
    case NET_IF_ERR_NO_LINK:
        Inet_interface_problem_status = 0;
        break;
    }
    return Inet_interface_problem_status;
}
