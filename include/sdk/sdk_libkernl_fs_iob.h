#ifdef UPSTREAM_F2_PORT
/* Declarations for Sony's PlayStation 2 libraries: the names, record layouts and function lists that the code in
   libraries/sony shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef SDK_LIBKERNL_FS_IOB_H
#define SDK_LIBKERNL_FS_IOB_H

#include "sdk/common_12.h"

typedef struct {
    u32 word0;
    s32 active;
    u8 opaque[8];
} fsRequestEntry_t;

SIZE_CHECK(fs_request_entry_size, fsRequestEntry_t, 0x10);
extern fsRequestEntry_t fsIobTable[32];

#endif

#else
#ifndef SDK_LIBKERNL_FS_IOB_H
#define SDK_LIBKERNL_FS_IOB_H

#include "sdk/common_12.h"

typedef struct {
    u32 word0;
    s32 active;
    u8 opaque[8];
} fsRequestEntry_t;

SIZE_CHECK(fs_request_entry_size, fsRequestEntry_t, 0x10);
extern fsRequestEntry_t fsIobTable[32];

#endif

#endif
