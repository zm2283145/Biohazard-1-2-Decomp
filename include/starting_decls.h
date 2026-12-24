/* BOTH GAMES | include > starting_decls.h */
#ifndef STARTING_DECLS_H
#define STARTING_DECLS_H

#include "common.h"

extern u8 gBrowserKeepAccount; /* set: keep the account pages' texts */
extern u8 *gBrowserAccount; /* the account pages' texts */
extern u8 gAccountTexts[];
void *memcpy(void *, const void *, u32);
void func_0059A980(void);
s32 AskRom_SetDictionary(s32, s32);

#endif
