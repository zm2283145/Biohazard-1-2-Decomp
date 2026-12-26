#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > itemm.h */
#ifndef ITEMM_H
#define ITEMM_H

#include "common.h"
#include "inventory_ui_screen.h"

/* A character record as the item screen reads it (0x1100 bytes each, gPlayers). */
typedef struct InvChar {
    u8 pad000[0x3];
    u8 pad; /* 0x003: the controller the character is on */
    u8 pad004[0x8 - 0x4];
    u8 unk8; /* 0x008 */
    u8 unk9; /* 0x009 */
    u8 pad00A[0x48 - 0xA];
    u32 flags48; /* 0x048 */
    u8 pad04C[0x54B - 0x4C];
    u8 unk54B; /* 0x54B */
    u8 pad54C[0xBB0 - 0x54C];
    u8 unkBB0; /* 0xBB0 */
    u8 padBB1[0xC8C - 0xBB1];
    u8 unkC8C; /* 0xC8C */
    u8 padC8D[0xC94 - 0xC8D];
    u8 items[0x20]; /* 0xC94: the carried item ids, slot by slot */
    u8 unkCB4; /* 0xCB4 */
    u8 padCB5[0xD96 - 0xCB5];
    u16 unkD96; /* 0xD96 */
    u8 padD98[0x1100 - 0xD98];
} InvChar;

#endif
#elif defined(UPSTREAM_F2_PORT)
#ifndef ITEMM_H
#define ITEMM_H

#include "common.h"
#include "menu_ver.h"

/* The item screen's work block (File 2 layout), for the behaviour drafts in m_drafts*.c: members named by offset where the role is not shown by the code. */
typedef struct ItemMenuState {
    u8 pad000;
    s8 unk1; /* 0x001 */
    u8 pad002[0x5 - 0x2];
    u8 player; /* 0x005: which of the four characters the screen shows */
    u8 pad006[0x12 - 0x6];
    u8 slot; /* 0x012: the highlighted slot */
    u8 pad013[0x20 - 0x13];
    u8 slotArea[MENU_AT(0x3038) - 0x20]; /* 0x20: PanelSlot records */
    u8 unk3038; /* 0x3038: the screen's step */
    u8 pad3039;
    u8 unk303A; /* 0x303A */
    u8 pad303B;
    u8 unk303C; /* 0x303C */
    u8 unk303D; /* 0x303D */
    u8 pad303E;
    u8 unk303F; /* 0x303F */
    u8 pad3040[0x3044 - 0x3040];
    s16 unk3044; /* 0x3044 */
    s16 unk3046; /* 0x3046 */
    s16 unk3048; /* 0x3048 */
    u8 pad304A[0x306B - 0x304A];
    u8 unk306B; /* 0x306B */
    u8 pad306C[0x306E - 0x306C];
    s8 unk306E; /* 0x306E */
    u8 pad306F[0x3071 - 0x306F];
    u8 unk3071; /* 0x3071 */
    u8 pad3072[0x3074 - 0x3072];
    u8 unk3074; /* 0x3074 */
    u8 unk3075; /* 0x3075 */
    u8 unk3076; /* 0x3076: cursor row */
    u8 unk3077; /* 0x3077 */
    u8 pad3078[0x307A - 0x3078];
    s16 unk307A; /* 0x307A: entry count */
    s16 unk307C; /* 0x307C: first visible entry */
    u8 unk307E; /* 0x307E: choice count */
    u8 unk307F; /* 0x307F: choice */
    u8 pad3080[0x3109 - 0x3080];
    u8 unk3109[4]; /* 0x3109 */
} ItemMenuState;

/* The item screen's input block: its step and the pad words (File 2 layout). */
typedef struct ItemMenuInput {
    u8 step; /* 0x0000 */
    u8 pad0001;
    u8 level; /* 0x0002: how many screens are stacked above the item screen */
    u8 pad0003[MENU_AT(0x32C0) - 0x3];
    u16 pressed; /* 0x32C0 */
    u8 pad32C2[0x32C4 - 0x32C2];
    u16 repeated; /* 0x32C4 */
    u8 pad32C6[0x33BC - 0x32C6];
    u8 boxRow; /* 0x33BC: the highlighted row of the item box */
    u8 boxItem; /* 0x33BD: the highlighted carried item while the box is open */
    u8 pad33BE[0x33C0 - 0x33BE];
    s8 unk33C0; /* 0x33C0 */
} ItemMenuInput;

/* A character record as the item screen reads it (0x1100 bytes each, gPlayers). */
typedef struct InvChar {
    u8 pad000[0x3];
    u8 pad; /* 0x003: the controller the character is on */
    u8 pad004[0x8 - 0x4];
    u8 unk8; /* 0x008 */
    u8 unk9; /* 0x009 */
    u8 pad00A[0x48 - 0xA];
    u32 flags48; /* 0x048 */
    u8 pad04C[0x54B - 0x4C];
    u8 unk54B; /* 0x54B */
    u8 pad54C[0xBB0 - 0x54C];
    u8 unkBB0; /* 0xBB0 */
    u8 padBB1[0xC8C - 0xBB1];
    u8 unkC8C; /* 0xC8C */
    u8 padC8D[0xC94 - 0xC8D];
    u8 items[0x20]; /* 0xC94: the carried item ids, slot by slot */
    u8 unkCB4; /* 0xCB4 */
    u8 padCB5[0xD96 - 0xCB5];
    u16 unkD96; /* 0xD96 */
    u8 padD98[0x1100 - 0xD98];
} InvChar;

extern ItemMenuState *D_24B22C;
#ifndef UPSTREAM_F2_PORT
extern ItemMenuInput D_00720BE0;
#endif

#endif

#else
#ifndef ITEMM_H
#define ITEMM_H

#include "common.h"
#include "menu_ver.h"

/* The item screen's work block (File 2 layout), for the behaviour drafts in m_drafts*.c: members named by offset where the role is not shown by the code. */
typedef struct ItemMenuState {
    u8 pad000;
    s8 unk1; /* 0x001 */
    u8 pad002[0x5 - 0x2];
    u8 player; /* 0x005: which of the four characters the screen shows */
    u8 pad006[0x12 - 0x6];
    u8 slot; /* 0x012: the highlighted slot */
    u8 pad013[0x20 - 0x13];
    u8 slotArea[MENU_AT(0x3038) - 0x20]; /* 0x20: PanelSlot records */
    u8 unk3038; /* 0x3038: the screen's step */
    u8 pad3039;
    u8 unk303A; /* 0x303A */
    u8 pad303B;
    u8 unk303C; /* 0x303C */
    u8 unk303D; /* 0x303D */
    u8 pad303E;
    u8 unk303F; /* 0x303F */
    u8 pad3040[0x3044 - 0x3040];
    s16 unk3044; /* 0x3044 */
    s16 unk3046; /* 0x3046 */
    s16 unk3048; /* 0x3048 */
    u8 pad304A[0x306B - 0x304A];
    u8 unk306B; /* 0x306B */
    u8 pad306C[0x306E - 0x306C];
    s8 unk306E; /* 0x306E */
    u8 pad306F[0x3071 - 0x306F];
    u8 unk3071; /* 0x3071 */
    u8 pad3072[0x3074 - 0x3072];
    u8 unk3074; /* 0x3074 */
    u8 unk3075; /* 0x3075 */
    u8 unk3076; /* 0x3076: cursor row */
    u8 unk3077; /* 0x3077 */
    u8 pad3078[0x307A - 0x3078];
    s16 unk307A; /* 0x307A: entry count */
    s16 unk307C; /* 0x307C: first visible entry */
    u8 unk307E; /* 0x307E: choice count */
    u8 unk307F; /* 0x307F: choice */
    u8 pad3080[0x3109 - 0x3080];
    u8 unk3109[4]; /* 0x3109 */
} ItemMenuState;

/* The item screen's input block: its step and the pad words (File 2 layout). */
typedef struct ItemMenuInput {
    u8 step; /* 0x0000 */
    u8 pad0001;
    u8 level; /* 0x0002: how many screens are stacked above the item screen */
    u8 pad0003[MENU_AT(0x32C0) - 0x3];
    u16 pressed; /* 0x32C0 */
    u8 pad32C2[0x32C4 - 0x32C2];
    u16 repeated; /* 0x32C4 */
    u8 pad32C6[0x33BC - 0x32C6];
    u8 boxRow; /* 0x33BC: the highlighted row of the item box */
    u8 boxItem; /* 0x33BD: the highlighted carried item while the box is open */
    u8 pad33BE[0x33C0 - 0x33BE];
    s8 unk33C0; /* 0x33C0 */
} ItemMenuInput;

/* A character record as the item screen reads it (0x1100 bytes each, gPlayers). */
typedef struct InvChar {
    u8 pad000[0x3];
    u8 pad; /* 0x003: the controller the character is on */
    u8 pad004[0x8 - 0x4];
    u8 unk8; /* 0x008 */
    u8 unk9; /* 0x009 */
    u8 pad00A[0x48 - 0xA];
    u32 flags48; /* 0x048 */
    u8 pad04C[0x54B - 0x4C];
    u8 unk54B; /* 0x54B */
    u8 pad54C[0xBB0 - 0x54C];
    u8 unkBB0; /* 0xBB0 */
    u8 padBB1[0xC8C - 0xBB1];
    u8 unkC8C; /* 0xC8C */
    u8 padC8D[0xC94 - 0xC8D];
    u8 items[0x20]; /* 0xC94: the carried item ids, slot by slot */
    u8 unkCB4; /* 0xCB4 */
    u8 padCB5[0xD96 - 0xCB5];
    u16 unkD96; /* 0xD96 */
    u8 padD98[0x1100 - 0xD98];
} InvChar;

extern ItemMenuState *D_24B22C;
extern ItemMenuInput D_00720BE0;

#endif

#endif
