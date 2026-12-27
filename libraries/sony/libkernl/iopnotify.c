// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libkernl > iopnotify.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/iopnotify.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"
#include "cri/string_2.h"

#define SCE_SIF_SYSTEM_NOTIFY 0x80000000
#define SYSTEM_NOTIFY_SLOTS 32
#define SCE_EINVAL 105

#define KE_EINVAL (0x80000000 | SCE_EINVAL)

typedef void (*NotifyHandler)(void *arg, void *data);

typedef struct {
    NotifyHandler func;
    void *data;
    void *gp;
    int pad;
} NotifyEntry;

extern unsigned int rebootNotifyCount;
extern NotifyEntry rebootNotifySysTable[SYSTEM_NOTIFY_SLOTS];

NotifyEntry *rebootNotifyTable = 0;

// src: DW4 src/sony/libkernl/iopnotify.c sceSifInitRebootNotify
void sceSifInitRebootNotify(void) {
    rebootNotifyTable = 0;
    rebootNotifyCount = 0;
    memset(rebootNotifySysTable, 0, sizeof(rebootNotifySysTable));
}


/* Gives the library the program's table of `count` handlers; returns the table it had. */
// src: DW4 src/sony/libkernl/iopnotify.c sceSifSetRebootNotifyBuffer
NotifyEntry *sceSifSetRebootNotifyBuffer(NotifyEntry *table, int count) {
    int intr;
    NotifyEntry *old;
    intr = DIntr();
    old = rebootNotifyTable;
    rebootNotifyTable = table;
    rebootNotifyCount = count;
    memset(table, 0, count << 4);
    if (intr) EIntr();
    return old;
}


// src: DW4 src/sony/libkernl/iopnotify.c sceSifAddRebootNotifyHandler
int sceSifAddRebootNotifyHandler(unsigned int index, NotifyHandler func, void *data) {
    NotifyEntry *table;
    unsigned int count;
    int intr;
    if ((int)index < 0) {
        index &= ~SCE_SIF_SYSTEM_NOTIFY;
        table = rebootNotifySysTable;
        count = SYSTEM_NOTIFY_SLOTS;
    } else {
        table = rebootNotifyTable;
        count = rebootNotifyCount;
    }
    if (index >= count) return KE_EINVAL;
    intr = DIntr();
    table[index].func = func;
    table[index].data = data;
    table[index].gp = GetGp();
    if (intr) EIntr();
    return 0;
}


// src: DW4 src/sony/libkernl/iopnotify.c sceSifRemoveRebootNotifyHandler
int sceSifRemoveRebootNotifyHandler(unsigned int index) {
    NotifyEntry *table;
    unsigned int count;
    if ((int)index < 0) {
        index &= ~SCE_SIF_SYSTEM_NOTIFY;
        table = rebootNotifySysTable;
        count = SYSTEM_NOTIFY_SLOTS;
    } else {
        table = rebootNotifyTable;
        count = rebootNotifyCount;
    }
    if (index >= count) return -SCE_EINVAL;
    table[index].func = 0;
    return 0;
}


/* Calls every handler of the library's table (`system` set) or the program's, each with its own $gp. */
// src: DW4 src/sony/libkernl/iopnotify.c sceSifExecNotifyHandler
void sceSifExecNotifyHandler(int system, void *arg) {
    NotifyEntry *entry;
    int count;
    int i;
    void *savedGp;
    if (system) {
        entry = rebootNotifySysTable;
        count = SYSTEM_NOTIFY_SLOTS;
    } else {
        entry = rebootNotifyTable;
        count = rebootNotifyCount;
    }
    savedGp = GetGp();
    for (i = 0; i < count; i++) {
        if (entry[i].func) {
            SetGp(entry[i].gp);
            entry[i].func(arg, entry[i].data);
        }
    }
    SetGp(savedGp);
}
