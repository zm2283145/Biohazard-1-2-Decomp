#ifdef UPSTREAM_F2_PORT
/* Declarations for Sony's PlayStation 2 libraries: the names, record layouts and function lists that the code in
   libraries/sony shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef SDK_KERNEL_STARTUP_ENTRIES_H
#define SDK_KERNEL_STARTUP_ENTRIES_H

#include "sdk/common_12.h"

typedef struct {
    u32 index;
    union {
        u32 *(*find)(u32 *, const u32 *, u32);
        s32 (*wordCopy)(u32 *, const u32 *, u32);
        s32 (*byteCopy)(u8 *, const u8 *, u32);
        void *resident;
    } entry;
} kernelStartupEntryPair_t;

extern kernelStartupEntryPair_t systemCallEntryPairs[2];
extern kernelStartupEntryPair_t execEntryPairs[3];
extern kernelStartupEntryPair_t setArgEntryPairs[1];

#endif

#else
#ifndef SDK_KERNEL_STARTUP_ENTRIES_H
#define SDK_KERNEL_STARTUP_ENTRIES_H

#include "sdk/common_12.h"

typedef struct {
    u32 index;
    union {
        u32 *(*find)(u32 *, const u32 *, u32);
        s32 (*wordCopy)(u32 *, const u32 *, u32);
        s32 (*byteCopy)(u8 *, const u8 *, u32);
        void *resident;
    } entry;
} kernelStartupEntryPair_t;

extern kernelStartupEntryPair_t systemCallEntryPairs[2];
extern kernelStartupEntryPair_t execEntryPairs[3];
extern kernelStartupEntryPair_t setArgEntryPairs[1];

#endif

#endif
