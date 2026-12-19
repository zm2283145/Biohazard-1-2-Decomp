// cc: mwcps2-3.0b52-030722 -O3,p -sdatathreshold 0 -str readonly
/* BOTH GAMES | engine > sound > sound_p.c */
/* Sound banks: Sound_StageBank copies a loaded .snd file's header and sample data into the staging areas that
   sebank.c's merge reads. The file's layout is described there.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/sound.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define gSndStageCount hdpack
#define Sound_StageBank flSndJointSet

#include "capcom/cse.h"
#include "capcom/syssettings.h"
#include "capcom/bgm.h"
#include "capcom/sound.h"
#include "capcom/display.h"
#include "capcom/engine_math.h"
#include "capcom/rand.h"

typedef struct SndFile {
    u32 unk0[2];
    u32 headOffset;     /* 0x08: bank header (Head/Prog/Smpl/Vagi) */
    u32 headSize;       /* 0x0C */
    u32 bodyOffset;     /* 0x10: sample data */
    u32 bodySize;       /* 0x14 */
    u32 seOffset;       /* 0x18: SE table */
    u32 seSize;         /* 0x1C */
} SndFile;

extern s32 gSndStageCount;

extern u8 *gSndStageHeads[4];

extern u32 gSndStageHeadUsed;

extern u32 gSndStageBodyUsed;

extern u8 *gSndStageHeadBase;

extern u8 *gSndStageBodyBase;

void *memcpy(void *dst, void *src, u32 n);

/* Copies a .snd file's bank header and sample data to the staging areas.
   Both games. */
// src: MH2 0x0018FAC0
// src: MH1 0x002162F0
void Sound_StageBank(SndFile *file) {
    u8 *head = gSndStageHeadBase + gSndStageHeadUsed;

    /* match: the volatile read takes headSize through a0 before the parameter is copied to s0; a plain read
       loads it afterwards. */
    memcpy(head, (u8 *)file + file->headOffset, ((volatile SndFile *)file)->headSize);
    gSndStageHeads[gSndStageCount] = head;
    memcpy(gSndStageBodyBase + gSndStageBodyUsed, (u8 *)file + file->bodyOffset, file->bodySize);
    gSndStageHeadUsed += file->headSize;
    gSndStageBodyUsed += file->bodySize;
    gSndStageCount++;
}
