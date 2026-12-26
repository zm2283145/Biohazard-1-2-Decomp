#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > access_ask_kana_kanji_decls.h */
#ifndef ACCESS_ASK_KANA_KANJI_DECLS_H
#define ACCESS_ASK_KANA_KANJI_DECLS_H

#include "common.h"

void reset_typing_engine(void);
s32 AskRom_SetDictionary(s32, s32);
void apiask_24_AllKakutei(int a);
void apiask_28_OpenDic(void);

#endif

#else
/* BOTH GAMES | include > access_ask_kana_kanji_decls.h */
#ifndef ACCESS_ASK_KANA_KANJI_DECLS_H
#define ACCESS_ASK_KANA_KANJI_DECLS_H

#include "common.h"

void func_0059A980(void);
s32 AskRom_SetDictionary(s32, s32);
void apiask_24_AllKakutei(int a);
void apiask_28_OpenDic(void);

#endif

#endif
