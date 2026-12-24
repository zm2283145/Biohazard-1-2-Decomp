/* BOTH GAMES | include > net_level1_settings_f2_decls.h */
#ifndef NET_LEVEL1_SETTINGS_F2_DECLS_H
#define NET_LEVEL1_SETTINGS_F2_DECLS_H

#include "common.h"

/* File 2's own request that sends the player's short record; onReply gets the server's answer. Its file keeps Monster
   Hunter 2's types, so the callers see the reply function without its parameters. */
s32 PersonalData_RequestSendF2(u8 *data, s32 len, void (*onReply)());

#endif
