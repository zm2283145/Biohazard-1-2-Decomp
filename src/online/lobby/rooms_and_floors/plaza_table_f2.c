/* FILE 2 ONLY | online > lobby > rooms and floors > plaza_table_f2.c */
/* NETWK.BIN, File 2: the plaza settings the server sends, one 0x3C-byte entry for each of the ten plazas: getters for
   one entry's fields, and whether the live table differs from the saved one. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_widget.h"
#include "netwk_f2.h"
#include "netwk_front.h"
#include "netwk_browser.h"
#include "capcom/lbnet_proto.h"
#include "lobby_rooms_and_floors_f2_decls.h"
#include "plaza_table_f2_decls.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4[0x10];                  /* 0x04 */
    s32 unk14;                      /* 0x14 */
    s32 unk18;                      /* 0x18 */
#if defined(NETFRONT_REGIONAL)
    u8 unk1C[0x18];                 /* 0x1C */
    char name[0x1B0];               /* 0x34; the US and PAL entry is 0x1E4 bytes */
#else
    char name[0x20];                /* 0x1C */
#endif
} F2Record; /* 0x3C */

/* Returns one of the plaza settings tables: 0 is the live one, 2 the saved copy.
   File 2 only. */
u8 *PlazaTable_Get(s32 table) {
    return D_0062E6D8[table];
}

/* Returns plaza i's kind (the entry's first byte).
   File 2 only. */
u8 PlazaTable_GetKind(u16 i) {
    return PlazaTable_Get(0)[i * F2_WEST(0x3C, 0x1E4)];
}

/* Returns the first word of plaza i's allowed scenarios.
   File 2 only. */
s32 PlazaTable_GetScenarioMask(u16 i) {
    return *(s32 *)(PlazaTable_Get(0) + i * F2_WEST(0x3C, 0x1E4) + 0x14);
}

/* Returns the second word of plaza i's allowed scenarios.
   File 2 only. */
s32 PlazaTable_GetScenarioMask2(u16 i) {
    return *(s32 *)(PlazaTable_Get(0) + i * F2_WEST(0x3C, 0x1E4) + 0x18);
}

/* Returns plaza i's allowed characters, a bit mask.
   File 2 only. */
u8 PlazaTable_GetCharacterMask(u16 i) {
    return PlazaTable_Get(0)[i * F2_WEST(0x3C, 0x1E4) + 3];
}

/* Returns plaza i's allowed NPCs, 16 bytes of bits.
   File 2 only. */
u8 *PlazaTable_GetNpcMask(u16 i) {
    return PlazaTable_Get(0) + i * F2_WEST(0x3C, 0x1E4) + 4;
}

/* Returns the value that says what bars entry to plaza i.
   File 2 only. */
s8 PlazaTable_GetEntryBar(u16 i) {
    return *(s8 *)(PlazaTable_Get(0) + i * F2_WEST(0x3C, 0x1E4) + 1);
}

/* Returns the third byte of plaza i's entry; what it sets is not known.
   File 2 only. */
s8 PlazaTable_GetByte2(u16 i) {
    return *(s8 *)(PlazaTable_Get(0) + i * F2_WEST(0x3C, 0x1E4) + 2);
}

/* Returns plaza i's name.
   File 2 only. */
u8 *PlazaTable_GetName(u16 i) {
    return PlazaTable_Get(0) + i * F2_WEST(0x3C, 0x1E4) + F2_WEST(0x1C, 0x34);
}

/* Returns the fourth byte after the ten entries; what it sets is not known.
   File 2 only. */
s32 PlazaTable_GetTrailingByte(void) {
    return *(s8 *)((u8 *)(PlazaTable_Get(0)) + F2_WEST(0x25B, 0x12EB));
}

/* Returns 1 when the live plaza settings differ from the saved copy.
   File 2 only. */
s32 PlazaTable_IsChanged(void) {
    s32 i;
    u8 *a, *b;

    for (i = 0; i < 10; i++) {
        if (PlazaTable_IsEntryChanged(i) != 0) {
            return 1;
        }
    }
    a = PlazaTable_Get(0);
    b = PlazaTable_Get(2);
    for (i = 0; i < 3; i++) {
        if (*(s8 *)(a + i + 0x258) != *(s8 *)(b + i + 0x258)) {
            return 1;
        }
    }
    return 0;
}

/* Returns 1 when plaza i's live entry differs from the saved one.
   File 2 only. */
s32 PlazaTable_IsEntryChanged(s32 i) {
    F2Record *a;
    F2Record *b;
    s32 j;

    a = (F2Record *)PlazaTable_Get(0);
    a += i;
    b = (F2Record *)PlazaTable_Get(F2_WEST(2, 1));
    b += i;
    if (a->unk0 != b->unk0) {
        return 1;
    }
    if (a->unk1 != b->unk1) {
        return 1;
    }
    if (a->unk2 != b->unk2) {
        return 1;
    }
    if (a->unk3 != b->unk3) {
        return 1;
    }
    if (a->unk14 != b->unk14) {
        return 1;
    }
    if (a->unk18 != b->unk18) {
        return 1;
    }
    if (strcmp(a->name, b->name) != 0) {
        return 1;
    }
    for (j = 0; j < 16; j++) {
        if (a->unk4[j] != b->unk4[j]) {
            return 1;
        }
    }
    return 0;
}
