/* BOTH GAMES | include > room_steps_f1_decls.h */
#ifndef ROOM_STEPS_F1_DECLS_H
#define ROOM_STEPS_F1_DECLS_H

#include "common.h"
#include "netwk_front.h"

void MatchEntry_Reset();
/* match: called with the work and the menu, as member_list.c calls them (they are defined with the work alone) */
s32 MatchEntry_Cancel();
s32 MatchEntry_Enter();
void Lb_mix_init_member(void);
void NetFront_ResetBackground(u8 *);
extern u8 gLobbyFloor[];
extern NetPlazaInfo PlazaInfo[];
void *strncpy(void *dst, const void *src, u32 n);
extern s32 D_0062EB84[], D_0062EB88[], gRoomRestTime[];
extern u8 D_0062EB7D[], D_0062EB7F[];
extern s8 gNetFront[], gNetFrontStep[], gNetFrontStep2[], gNetFrontStep3[], gNetFrontStep4[];
extern u16 D_0062E682[], D_0062E684[];
typedef struct {
char id[8];
char name[0x10];
u8 unk18[0x18];
} SavedMember;
extern SavedMember tmp_friend_data[];
extern SavedMember D_005FF530;

#endif
