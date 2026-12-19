/* FILE 2 ONLY | game > game flow > game setup > event_messages_f2.c */
/* File 2's versions of the message queue clear, the two sound stream channel 0 helpers and two empty functions. */

#include "common.h"
#include "effect.h"
#include "job.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "options.h"
#include "message.h"
#include "src/game/game_flow/game_setup/event_messages.h"

void restore_channel_level_and_unpause(s32 n);
void stop_stream_channel_after_backend_noop(s32 n);
extern u8 D_00755BA0[0x80];

/* Restores the level of sound stream channel 0 and resumes it.
   File 2 only. */
void StreamChannel0_Resume(void) {
    restore_channel_level_and_unpause(0);
}

/* Stops sound stream channel 0.
   File 2 only. */
void StreamChannel0_Stop(void) {
    stop_stream_channel_after_backend_noop(0);
}

/* Empties the message queue, clears the message work and the players' acknowledgement bits.
   File 2 only. */
void Msg_ClearQueue(void) {
    gMsgQueueWritePos = 0;
    gMsgQueueReadPos = 0;
    memset(D_003839B0, 0, sizeof(D_003839B0));
    memset(&gMsgWork, 0, sizeof(gMsgWork));
    memset(D_00755BA0, 0, sizeof(D_00755BA0));
}

/* Empty function.
   File 2 only. */
void func_005C25E0(void) {
}

/* Empty function.
   File 2 only. */
void func_005C5670(void) {
}
