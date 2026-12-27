/* US FILE 2 | engine > starting up > clear_messages_us.c */
/* Emptying the loaded messages or speech. */
#include "common.h"
#include "options.h"

/* Marks the messages' second part empty, or with 0 the room's speech. */
void clear_messages_or_speech(s32 messages) {
    u8 *p;

    if (messages != 0) {
        p = (u8 *)((s32)gOptions.unk6C + 0x10000);
    } else {
        p = gOptions.speech;
    }
    *(s32 *)p = 0;
}
