#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > npc_table_and_talk_f2.h */
#ifndef NPC_TABLE_AND_TALK_F2_H
#define NPC_TABLE_AND_TALK_F2_H

#include "common.h"
#include "talk_choice_conditions_f2.h"

typedef struct {
    s16 low;
    s16 high;
} HealthRange;

typedef struct {
    u8 unk0[2];
    u8 group;           /* 0x02 */
    u8 unk3[5];
    f32 scale;          /* 0x08 */
    f32 gravity;        /* 0x0C */
    u8 unk10[4];
} NpcModelRow;

typedef struct {
    u16 id;             /* 0x00 */
    u8 unk2;
    u8 health;          /* 0x03 */
    u8 start;           /* 0x04 */
    u8 virus;           /* 0x05 */
    u8 speed;           /* 0x06 */
    u8 unk7;
    f32 damage;         /* 0x08 */
} NpcIdRow;

typedef struct {
    u8 unk0[0x54];
    u16 line;           /* 0x54 */
    u16 unk56;
    u8 unk58[0x20];
} NpcTalkRow;

typedef struct {
    s16 id;             /* 0x00 */
    s8 kind;            /* 0x02 */
    s8 use;             /* 0x03 */
    u8 unk4[6];
    s16 answers;        /* 0x0A */
    u8 unkC[0x34];
    s32 count;          /* 0x40 */
} TalkLine;

extern NpcIdRow gNpcIdRecords[];
extern HealthRange D_007284A0[];    /* by health class */
extern f32 D_00728450[];    /* online, by difficulty */
extern f32 D_00728460[];    /* by speed class */
extern f32 D_249E20[];    /* by start class */
extern u8 D_308093[];
extern NpcTalkRow gNpcRecords[];
extern NpcModelRow gNpcModelTable[];
extern s32 D_0075FB9C[];

s32 get_session_mode_byte(void);
u16 random_number(s32 n);
s32 Npc_GetLifeStatus();
void Npc_StepConversationTurn();
void queue_actor_message_with_zero_payload(u8 slot);
void Npc_SendActionToOthers();
TalkRef *Talk_GetEntryF2();
s32 Talk_GetReplyLimit();
void Talk_CheckEntryConditions();

void Npc_SetUpFromTable(ActorF2 *o);
void Npc_UpdateTalkAndLife(ActorF2 *o);
s32 Talk_AnswerOrStart(DrawObjFull *o);

#endif
#else
/* FILE 2 ONLY | include > npc_table_and_talk_f2.h */
#ifndef NPC_TABLE_AND_TALK_F2_H
#define NPC_TABLE_AND_TALK_F2_H

#include "common.h"
#include "talk_choice_conditions_f2.h"

typedef struct {
    s16 low;
    s16 high;
} HealthRange;

typedef struct {
    u8 unk0[2];
    u8 group;           /* 0x02 */
    u8 unk3[5];
    f32 scale;          /* 0x08 */
    f32 gravity;        /* 0x0C */
    u8 unk10[4];
} NpcModelRow;

typedef struct {
    u16 id;             /* 0x00 */
    u8 unk2;
    u8 health;          /* 0x03 */
    u8 start;           /* 0x04 */
    u8 virus;           /* 0x05 */
    u8 speed;           /* 0x06 */
    u8 unk7;
    f32 damage;         /* 0x08 */
} NpcIdRow;

typedef struct {
    u8 unk0[0x54];
    u16 line;           /* 0x54 */
    u16 unk56;
    u8 unk58[0x20];
} NpcTalkRow;

typedef struct {
    s16 id;             /* 0x00 */
    s8 kind;            /* 0x02 */
    s8 use;             /* 0x03 */
    u8 unk4[6];
    s16 answers;        /* 0x0A */
    u8 unkC[0x34];
    s32 count;          /* 0x40 */
} TalkLine;

extern NpcIdRow D_00358F00[];
extern HealthRange D_007284A0[];    /* by health class */
extern f32 D_00728450[];    /* online, by difficulty */
extern f32 D_00728460[];    /* by speed class */
extern f32 D_249E20[];    /* by start class */
extern u8 D_308093[];
extern NpcTalkRow D_003614F0[];
extern NpcModelRow gNpcModelTable[];
extern s32 D_0075FB9C[];

s32 get_session_mode_byte(void);
u16 random_number(s32 n);
s32 Npc_GetLifeState();
void tick_actor_related_record_retry_sequence_candidate();
void publish_zero_actor_transition_payload_candidate(u8 slot);
void Npc_SendActionToOthers();
TalkRef *Talk_GetEntryF2();
s32 read_selected_active_spk_metadata();
void Talk_CheckEntryConditions();

void Npc_SetUpFromTable(ActorF2 *o);
void Command_RouteResult(ActorF2 *o);
s32 Talk_AnswerOrStart(DrawObjFull *o);

#endif
#endif
