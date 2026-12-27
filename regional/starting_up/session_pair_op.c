/* US AND PAL FILE 2 | engine > starting up > session_pair_op.c */
/* A call that goes to the overlay of the session mode. */
#include "common.h"

s32 get_session_mode_byte(void);
void session_pair_op_offline(s32 a, s32 b);
void session_pair_op_online(s32 a, s32 b);

/* Hands two numbers to the overlay for the session mode; modes 2 and 3 do nothing. */
void route_session_pair_op(s32 a, s32 b) {
    switch (get_session_mode_byte()) {
    case 0:
        session_pair_op_offline(a, b);
        break;
    case 1:
        session_pair_op_online(a, b);
        break;
    case 2:
    case 3:
        break;
    }
}
