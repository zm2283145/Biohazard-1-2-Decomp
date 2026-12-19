#ifndef DEMO_STREAMS_H
#define DEMO_STREAMS_H

#include "common.h"

/* Demo streams of messages (menus/in_game/message_demo_streams.c). */
char *find_demo_stream_name(char *key);
void prepare_message_demo_stream(void);          /* File 1 only */
void select_demo_streams_for_messages(void);     /* File 1 only */

#endif
