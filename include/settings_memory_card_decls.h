/* BOTH GAMES | include > settings_memory_card_decls.h */
#ifndef SETTINGS_MEMORY_CARD_DECLS_H
#define SETTINGS_MEMORY_CARD_DECLS_H

#include "common.h"

extern u8 table[];
extern char D_005FE6A8[]; /* "BWNETCNF" */
extern char lit_230_00541190[]; /* "BISLPM-65286NET" */
void McActInit(int);
void McActFormatSet(int);
void McActMain(void);
s32 McActResult(void);

#endif
