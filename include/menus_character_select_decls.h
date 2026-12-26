/* BOTH GAMES | include > menus_character_select_decls.h */
#ifndef MENUS_CHARACTER_SELECT_DECLS_H
#define MENUS_CHARACTER_SELECT_DECLS_H

#include "common.h"
#include "object.h"

s32 func_0034B080(s32 x);
s32 func_0034B0C0(s32 x);
s8 func_0034CF90(void);
s8 func_0034D020(u8 n);
void func_0034D120(u8 n, u8 *out);
void func_0034D2B0(u8 n, u8 *out);
void func_0034D3C0(u8 n, u8 *out);
u8 func_0034D4C0(u8 n);
u8 func_0034D570(void);
u8 func_0034D610(u8 n);
void func_0034F050(void);
void restore_saved_world(void);

void copy_entire_room_entity_registry_state(void *buf, s8 fromCaller);
u8 func_00583D60(s16 id);
void select_actor_attached_resource_candidate(DrawObjFull *o, s32 slot);
void select_single_actor_weight_profile_candidate(DrawObjFull *o, s32 mode);
void select_single_resource_variant(s32 room, s32 entry, s32 n);  /* SINGLE.BIN */
extern s32 D_0023C28C;
extern u16 D_003065AE[];
extern u8 D_00358EE8[];             /* pairs, 0xFF-terminated */
extern f32 D_00359D70[];            /* per band, mode 1 */
extern f32 D_00359D90[];
extern s32 *D_00359DB0[];           /* per k: the bands' times, falling (mode 1) */
extern s32 *D_00359DD0[];           /* (the other modes) */
extern s32 *D_00359DF0[];           /* (the other modes, while gFilesFromHddOption) */
extern u8 *D_00359EF0[];            /* per document: the items that show it (0xFF ends); NULL ends */
extern u8 D_0035D370[];             /* per item: got */
extern u8 D_003896A4[];             /* (inside gScoreRecords) kinds of item in the scenario */
extern u16 D_003896A8[];

#ifndef VERSION_F2
extern u32 D_00359B20[];            /* play times, in frames, that unlock a file block's records 1 to 4 */
void Results_BuildGotList(void);
s32 Score_CalcTotal(u8 k);
s32 Score_CalcScenario(u8 k);
void Records_CopyLog(void);
void set_network_auxiliary_flag_byte(u8 v);     /* (NETAQ) */
void MatchPlayer_SetState(s32 kind, s32 id);   /* (NETAQ) */
void clamp_time_value(u32 t);                   /* (NETAQ) */
void set_session_time_clamped(s32 t);           /* (NETAQ) */
#endif

#ifdef VERSION_F2
extern f32 D_00359B40[];
extern f32 D_00359B50[];
extern f32 D_00359B60[];
extern f32 D_00359B70[];
extern u8 D_0035A1C0[];
extern u8 D_0049010C[];
#endif

/* An item of the got list that a found scenario item gives: the list entry, the scenario and the item's bit. */
typedef struct {
    u16 id;
    u16 scenario;
    u16 bit;
} FoundItemGoal;

extern u16 *D_00359E90[];           /* eleven lists of description numbers, each ended by 0xFFFF */
extern FoundItemGoal D_00359EC0[];  /* ended by an id of 0xFFFF */
extern u32 D_00389698[];            /* events done */
extern u8 D_00477968[];             /* in each player's 0x10E0-byte record (File 1) */
extern s32 D_00389654[];
void add_found_documents_to_save(void);

#endif
