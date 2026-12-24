/* BOTH GAMES | include > sound_bank_queue.h */
#ifndef SOUND_BANK_QUEUE_H
#define SOUND_BANK_QUEUE_H

#include "cri.h"

/* The queue of sound banks waiting to be loaded (gSoundBankQueue), and which banks are loaded. sebank.c fills it in
   and sdr.c clears it and reads it. File 2's queue is larger. */
typedef struct {
    u8 state;           /* 0x000: 0 idle, 1 next request, 2 reading, 3-5 sending */
    u8 count;           /* 0x001: requests queued */
    u8 head;            /* 0x002 */
    u8 tail;            /* 0x003: where the next request goes */
    s32 cur;            /* 0x004: request being loaded */
    u8 *buffer;         /* 0x008 */
    u8 slot[8];         /* 0x00C: each request's bank slot */
    s16 result[8];      /* 0x014 */
    char name[8][16];   /* 0x024 */
#ifdef VERSION_F2
    char loaded[16][16];    /* 0x0A4: name of the bank in each slot (File 2 keeps a copy of the name) */
#else
    char *loaded[16];   /* 0x0A4: name of the bank in each slot */
#endif
    u8 slotState[16];   /* 1 loading, 2 loaded */
    u8 slotUsed[16];
    ADXF adxf;          /* the bank file being read */
} SoundBankQueue;

extern SoundBankQueue gSoundBankQueue;

/* Where slotState and adxf are in the queue, as byte counts (for the places that read them through a byte pointer). */
#define SOUND_BANK_SLOT_STATE_OFFSET ((s32)&((SoundBankQueue *)0)->slotState)
#define SOUND_BANK_FILE_OFFSET ((s32)&((SoundBankQueue *)0)->adxf)

#endif
