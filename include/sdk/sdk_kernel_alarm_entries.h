#ifdef UPSTREAM_F2_PORT
/* Declarations for Sony's PlayStation 2 libraries: the names, record layouts and function lists that the code in
   libraries/sony shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef SDK_KERNEL_ALARM_ENTRIES_H
#define SDK_KERNEL_ALARM_ENTRIES_H
#include "sdk/common_12.h"
typedef s32 (*kernelAlarmCopyEntry_t)(u32 *, const u32 *, u32);
typedef struct {
    u32 index;
    union {
        kernelAlarmCopyEntry_t copy;
        void *resident;
    } entry;
} kernelAlarmEntryPair_t;
extern kernelAlarmEntryPair_t alarmEntryPairs[8];
#endif

#else
#ifndef SDK_KERNEL_ALARM_ENTRIES_H
#define SDK_KERNEL_ALARM_ENTRIES_H
#include "sdk/common_12.h"
typedef s32 (*kernelAlarmCopyEntry_t)(u32 *, const u32 *, u32);
typedef struct {
    u32 index;
    union {
        kernelAlarmCopyEntry_t copy;
        void *resident;
    } entry;
} kernelAlarmEntryPair_t;
extern kernelAlarmEntryPair_t alarmEntryPairs[8];
#endif

#endif
