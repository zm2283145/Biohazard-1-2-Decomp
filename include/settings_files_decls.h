/* BOTH GAMES | include > settings_files_decls.h */
#ifndef SETTINGS_FILES_DECLS_H
#define SETTINGS_FILES_DECLS_H

#include "common.h"
#include "online_lobby_network_settings_types.h"

int DeviceLoadDriver();
int sceSifStopModule(s32 id, s32 argLen, char *args, s32 *result);
int sceSifUnloadModule(s32 id);
s32 strcmp(char *a, char *b);
extern s32 CurDevice; /* the one in use, or 0 */
int DeviceUpdateStatus();
extern DEVW DeviceWork[35];

#endif
