#ifndef CNET_LOGIN_H
#define CNET_LOGIN_H
/* The two records a lobby login sends, apart from lbnet.h so that files that take CNET_RES from lobby_b.h can use them
 * too. */
#include "capcom/types_4.h"

/* The first data, the client's answer to the server's 6103 (__cnet_SendSet_FirstData sends it field by field); copied
 * by value with a halfword loop (0x24 bytes). */
typedef struct CNET_FIRSTDATA {
    u8 x00[3];          /* 0x00 sent as three bytes */
    u8 _pad03;
    char version[0x10]; /* 0x04 the game's build date string (10 characters sent) */
    u16 state[8];       /* 0x14 [0..3] DeviceGetOptionalStatus's four values, [4] the average round trip */
} CNET_FIRSTDATA;

/* The login configuration (0x40 bytes), copied by value with a word loop. */
typedef struct CNET_LOGIN {
    u8 x00[2];          /* 0x00 */
    char key[0xB];      /* 0x02 key encoded into the connection-pair packet */
    char pass[0x13];    /* 0x0D */
    s32 patch_buf;      /* 0x20 patch download buffer */
    u8 x24[8];          /* 0x24 */
    char tel[0x14];     /* 0x2C telephone number */
} CNET_LOGIN;

#endif
