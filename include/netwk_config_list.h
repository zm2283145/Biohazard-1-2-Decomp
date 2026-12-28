/* BOTH GAMES | include > netwk_config_list.h */
#ifndef NETWK_CONFIG_LIST_H
#define NETWK_CONFIG_LIST_H

#include "common.h"
#include "netwk_ver.h"

/* The accounts the lobby's login server returned, copied from the lobby client's login_users by AccountChoice_RunStep
   (cnetGet_Login_UserID, _UserHandle, _UserMiniData); the configuration chooser lists and names them. */
typedef struct ConfigList {
    u8 used;                        /* 0x0: how many there are */
    u8 pad1[3];
    char ids[4][NET_ID_LEN];        /* 0x4: each one's user id (16 bytes on US File 1 and File 2's US and PAL discs); empty for a new account */
    char names[4][20];              /* 0x24: each one's handle */
    u8 mini[4][240];                /* 0x74: each one's mini data (NetMiniData and more) */
} ConfigList;
extern ConfigList gLoginUsers;

#endif
