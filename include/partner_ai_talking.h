#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > partner_ai_talking.h */
/* What the computer partners' ad-lib, danger and item code shares (src/game/partner_ai/talking_f1.c, talking_f2.c,
   danger_f1.c, danger_f2.c and partner_items_f2.c).

   A partner calls out the way a player does with the ad-lib command: it leaves an ad-lib number for the talk code
   (Talk_Update, game/talk/speech), which looks the number up in its own table (D_006EF7B0) and says it. The tables
   below say which ad-lib a partner calls in each situation, how likely it is to, and how likely it is to do what the
   player's ad-lib asks. */
#ifndef PARTNER_AI_TALKING_H
#define PARTNER_AI_TALKING_H

#include "common.h"
#include "object.h"
#include "enums/item_id.h"
#include "enums/character.h"

#define PLAYER_COUNT 8          /* the players (and partners) a room can have */
#define GOAL_COUNT 8            /* the goals a partner weighs against each other (Character.weights) */
#define CARRIED_ITEM_COUNT 4    /* the items a character carries (Yoko has four more in extraItems[1] to [4]) */

/* The statuses a partner reacts to: 1 is poisoned (cured by the antidote), 2 is bleeding (cured by the hemostat). */
#define PARTNER_STATUS_ANTIDOTE 0x1
#define PARTNER_STATUS_HEMOSTAT 0x2

/* The kind of ad-lib a request is for, as Partner_RollObeyAdLib takes it in File 2: 0 to 2 are the player's ad-libs,
   and this one is the call that may be tried only once in each room. */
#define OBEY_ONCE_PER_ROOM 3

/* File 2's situation number carries a flag: set, the partner calls ad-lib 9 in place of the table's. */
#define SITUATION_CALL_FLAG 0x80
#define SITUATION_MASK 0x7F

/* How a capsule shooter ranks when the partner chooses its weapon (lower is better). */
#define CAPSULE_RANK_HEMOSTAT 7
#define CAPSULE_RANK_RECOVERY_MEDICINE 8
#define CAPSULE_RANK_ANTIDOTE 9
#define CAPSULE_RANK_ANTIVIRUS 10
#define CAPSULE_RANK_NONE 0xFF

/* Where Partner_TakeItem puts an item: into one of the character's own item slots, or into Yoko's extra slots. */
#define TAKE_FROM_ITEMS 1
#define TAKE_FROM_EXTRA_ITEMS 2

/* A roll at or over this (30%) swaps the table's ad-lib for the next one. */
#define ADLIB_SWAP_ROLL 70
#include "item.h"

/* Whether a character's state counts as danger: by its health level, by its virus level, or when it is poisoned or
   bleeding. */
typedef struct {
    u8 byHealthLevel[4];
    u8 byVirusLevel[4];
    u8 whenHurt;
} DangerRule;

/* File 1: by character, then 0 for a player or 1 for a computer-run NPC. */
extern DangerRule gDangerRules[][2];

#ifdef VERSION_F2
/* One situation's entry in File 2's ad-lib table (0x23 bytes). */
typedef struct {
    s8 leadIn;              /* 0x00: 0 none, 1: half the time, 2: always: ad-lib 7 first, the chosen one after it */
    s8 delay;               /* 0x01: frames before the first is called */
    u8 adLib[3][3];         /* 0x02: per danger level (0 to 2), up to three ad-libs to choose from (0 ends the list) */
    s8 percent[3][8];       /* 0x0B: per danger level and character, the chance (in 100) that it calls any */
} AdLibEntry;

extern DangerRule gPlayerDangerRules[8][8]; /* by the partner's character, then the lead's: is the lead in danger */
extern DangerRule gOwnDangerRules[];        /* by the partner's character: is the partner itself in danger */
extern s8 gObeyPercent[8][4][3];            /* by the player's character, ad-lib kind and the partner's danger level */
extern AdLibEntry gAdLibEntries[];          /* by situation */

extern f32 D_002492A4;      /* 0.6: the health share at or under which the player needs recovery medicine */
extern f32 D_00249154;      /* 0.3: the virus share over which the player needs the antivirus */
extern f32 D_0024925C;      /* 1.3: the boost to the chance of obeying when the player is in danger */
extern f32 D_00249238;      /* 0.7: the cut to it when the partner is in danger */

s32 Player_GetHealthLevel(s32 player);
s32 Player_GetVirusLevel(s32 player);
s32 Char_GetItemRoom(DrawObjFull *o);
s32 count_category_special_bank_capacity_for_active_resource_content_candidate(DrawObjFull *o, s32 item);
s32 remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *o, u8 item);
void ItemSlot_UseUp(u8 item);                    /* ItemSlot_UseUp in GAME.BIN */
void Char_AddItem();   /* Char_AddItem in GAME.BIN */
/* match: no prototype, so the item number is passed as it is, without being cut to a byte. */
void Char_AddExtraItem();
ItemSlot *ItemPlace_Take(s16 place);                  /* ItemPlace_Take in GAME.BIN */

void Partner_QueueAdLibEntry(DrawObjFull *obj, s32 id);
/* Partner_RankCapsuleShooter is declared in weapons.c, which must see its slot as a byte (see the match note there). */
u8 Partner_ChooseCapsuleMedicine(DrawObjFull *obj, u8 item);
s32 Partner_TakeItem(DrawObjFull *obj, s32 item, s16 place);
#else
extern s8 *gAdLibChance[];  /* by situation: the chance (in 100) per character that a partner calls its ad-lib */
extern s8 gAdLibDelay[][3];     /* by situation: the frames before the ad-lib is called; its table's first column */
extern s8 gAdLibNumber[][3];    /* the ad-lib's number: the table's second column */
extern s8 gAdLibExtra[][3];     /* the third column: see Partner_QueueAdLib */
extern s8 gObeyPercent[8];  /* by character: the chance (in 100) that a partner does as the player's ad-lib asks */
extern s8 gObeyOncePerRoomPercent[8];   /* the same where it has one try in each room */
extern f32 D_00239E34;      /* 1.3: the boost to the chance of obeying when the player is in danger */
extern f32 D_00239D80;      /* 0.7: the cut to it when the partner is in danger */

#endif

/* Both games: sets every player's danger flags each frame (danger_f1.c, danger_f2.c). */
void Players_UpdateDanger(void);

#endif

#else
/* What the computer partners' ad-lib, danger and item code shares (src/game/partner_ai/talking_f1.c, talking_f2.c,
   danger_f1.c, danger_f2.c and partner_items_f2.c).

   A partner calls out the way a player does with the ad-lib command: it leaves an ad-lib number for the talk code
   (Talk_Update, game/talk/speech), which looks the number up in its own table (D_006EF7B0) and says it. The tables
   below say which ad-lib a partner calls in each situation, how likely it is to, and how likely it is to do what the
   player's ad-lib asks. */
#ifndef PARTNER_AI_TALKING_H
#define PARTNER_AI_TALKING_H

#include "common.h"
#include "object.h"
#include "item_ids.h"
#include "characters.h"

#define PLAYER_COUNT 8          /* the players (and partners) a room can have */
#define GOAL_COUNT 8            /* the goals a partner weighs against each other (Character.weights) */
#define CARRIED_ITEM_COUNT 4    /* the items a character carries (Yoko has four more in extraItems[1] to [4]) */

/* The statuses a partner reacts to: 1 is poisoned (cured by the antidote), 2 is bleeding (cured by the hemostat). */
#define PARTNER_STATUS_ANTIDOTE 0x1
#define PARTNER_STATUS_HEMOSTAT 0x2

/* The kind of ad-lib a request is for, as Partner_RollObeyAdLib takes it in File 2: 0 to 2 are the player's ad-libs,
   and this one is the call that may be tried only once in each room. */
#define OBEY_ONCE_PER_ROOM 3

/* File 2's situation number carries a flag: set, the partner calls ad-lib 9 in place of the table's. */
#define SITUATION_CALL_FLAG 0x80
#define SITUATION_MASK 0x7F

/* How a capsule shooter ranks when the partner chooses its weapon (lower is better). */
#define CAPSULE_RANK_HEMOSTAT 7
#define CAPSULE_RANK_RECOVERY_MEDICINE 8
#define CAPSULE_RANK_ANTIDOTE 9
#define CAPSULE_RANK_ANTIVIRUS 10
#define CAPSULE_RANK_NONE 0xFF

/* Where Partner_TakeItem puts an item: into one of the character's own item slots, or into Yoko's extra slots. */
#define TAKE_FROM_ITEMS 1
#define TAKE_FROM_EXTRA_ITEMS 2

/* A roll at or over this (30%) swaps the table's ad-lib for the next one. */
#define ADLIB_SWAP_ROLL 70

/* Whether a character's state counts as danger: by its health level, by its virus level, or when it is poisoned or
   bleeding. */
typedef struct {
    u8 byHealthLevel[4];
    u8 byVirusLevel[4];
    u8 whenHurt;
} DangerRule;

/* File 1: by character, then 0 for a player or 1 for a computer-run NPC. */
extern DangerRule gDangerRules[][2];

#ifdef VERSION_F2
/* One situation's entry in File 2's ad-lib table (0x23 bytes). */
typedef struct {
    s8 leadIn;              /* 0x00: 0 none, 1: half the time, 2: always: ad-lib 7 first, the chosen one after it */
    s8 delay;               /* 0x01: frames before the first is called */
    u8 adLib[3][3];         /* 0x02: per danger level (0 to 2), up to three ad-libs to choose from (0 ends the list) */
    s8 percent[3][8];       /* 0x0B: per danger level and character, the chance (in 100) that it calls any */
} AdLibEntry;

extern DangerRule gPlayerDangerRules[8][8]; /* by the partner's character, then the lead's: is the lead in danger */
extern DangerRule gOwnDangerRules[];        /* by the partner's character: is the partner itself in danger */
extern s8 gObeyPercent[8][4][3];            /* by the player's character, ad-lib kind and the partner's danger level */
extern AdLibEntry gAdLibEntries[];          /* by situation */

extern f32 D_002492A4;      /* 0.6: the health share at or under which the player needs recovery medicine */
extern f32 D_00249154;      /* 0.3: the virus share over which the player needs the antivirus */
extern f32 D_0024925C;      /* 1.3: the boost to the chance of obeying when the player is in danger */
extern f32 D_00249238;      /* 0.7: the cut to it when the partner is in danger */

s32 Player_GetHealthLevel(s32 player);
s32 Player_GetVirusLevel(s32 player);
s32 Char_GetItemRoom(DrawObjFull *o);
s32 count_category_special_bank_capacity_for_active_resource_content_candidate(DrawObjFull *o, s32 item);
s32 remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *o, u8 item);
void ItemSlot_UseUp(u8 item);                    /* ItemSlot_UseUp in GAME.BIN */
void Char_AddItem();   /* Char_AddItem in GAME.BIN */
/* match: no prototype, so the item number is passed as it is, without being cut to a byte. */
void Char_AddExtraItem();
void ItemPlace_Take(s16 place);                  /* ItemPlace_Take in GAME.BIN */

void Partner_QueueAdLibEntry(DrawObjFull *obj, s32 id);
/* Partner_RankCapsuleShooter is declared in weapons.c, which must see its slot as a byte (see the match note there). */
u8 Partner_ChooseCapsuleMedicine(DrawObjFull *obj, u8 item);
s32 Partner_TakeItem(DrawObjFull *obj, s32 item, s16 place);
#else
extern s8 *gAdLibChance[];  /* by situation: the chance (in 100) per character that a partner calls its ad-lib */
extern s8 gAdLibDelay[][3];     /* by situation: the frames before the ad-lib is called; its table's first column */
extern s8 gAdLibNumber[][3];    /* the ad-lib's number: the table's second column */
extern s8 gAdLibExtra[][3];     /* the third column: see Partner_QueueAdLib */
extern s8 gObeyPercent[8];  /* by character: the chance (in 100) that a partner does as the player's ad-lib asks */
extern s8 gObeyOncePerRoomPercent[8];   /* the same where it has one try in each room */
extern f32 D_00239E34;      /* 1.3: the boost to the chance of obeying when the player is in danger */
extern f32 D_00239D80;      /* 0.7: the cut to it when the partner is in danger */

#endif

/* Both games: sets every player's danger flags each frame (danger_f1.c, danger_f2.c). */
void Players_UpdateDanger(void);

#endif

#endif
