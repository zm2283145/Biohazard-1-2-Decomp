/* FILE 2 ONLY | menus > inventory map and files > files_and_map_12_f2.c */
/* The file, map, message and inventory screens. */

#include "common.h"
#include "actord.h"
#include "actor_f2.h"
#include "actorm.h"
#include "enemy.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "object.h"
#include "ver.h"
#include "thing.h"
#include "effect.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "options.h"

extern char D_0070DDB0[];
extern u8 D_00720BE1[];             /* the answer picked: 0 the first */
extern char D_00766CF0[];
extern char D_00766DE0[];
void set_font_line_and_advance_size(s32 size);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_active_font_draw_order_word78(s32 z);
void set_active_font_palette_index_word(s32 clut);
void set_active_font_packed_rgba(u32 color);
char *get_plain_yes_no_label_unchecked(s32 n);
char *get_message_table_entry_text(s32 id);
char *get_message_string_second(s32 id);
char **func_1C1DA0(void);
void func_1B5090(const char *text);

#ifdef NON_MATCHING

/* apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate, File 2 version (0x615A40): about 57 words differ; the original loads the four bytes at 0x148..0x14B for func_00615CB0 one by one, mine shares the address. */
extern u8 D_0071A030[];
void func_00615CB0(void *rec, s32 a, u8 b, u8 c, u8 d, u8 e);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
s32 accumulate_actor_contact_response_score_from_damage_word_and_difficulty_candidate(Thing *t);

#endif

/* Sets up the two image packet buffers (the File 2 twin of File 1 0x6A5CB0): stores the buffer settings, halves the alpha bytes of the set-up image in mode 2, then writes one GS packet (a GIF tag and its register settings) per buffer and returns the end of them, aligned to 64 bytes. */
typedef struct {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[0x14 - 8];
    s32 unk14;
    s32 unk18;
    u8 *unk1C;
    s32 unk20[2];
    s32 unk28[2];
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    u8 pad48[0x50 - 0x48];
    s32 unk50;
    u8 pad54[4];
    s32 unk58;
    s32 unk5C;
    s32 unk60;
    s32 unk64;
    s32 unk68;
} GsBuf;

extern GsBuf D_00767110;
extern s32 D_00767128[];
extern s32 D_00767114[];
extern s32 D_0076711C[];
extern s32 D_00767120[];
extern s32 D_00767124[];
extern s32 D_0076712C[];
extern s32 D_00767154[];
extern s32 D_0076A6EC[];
extern u8 D_0048C00C[];
s32 func_006B8780(GsBuf *g, s32 a, void *b);
#ifdef NON_MATCHING
/* The item message window's work block (File 2 layout), named by offset. */
typedef struct ItemMsgWork {
    u8 pad000[0x30];
    s32 selected; /* 0x30: index into the table at 0x58 */
    u8 pad034[0x58 - 0x34];
    void *table[1]; /* 0x58 */
} ItemMsgWork;

/* One piece of the message window's frame handed to func_006A9E20 (36 bytes). */
typedef struct ItemMsgPiece {
    s16 x; /* 0x00 */
    s16 y; /* 0x02 */
    u8 pad04[0x20 - 0x4];
    void *data; /* 0x20 */
} ItemMsgPiece;

extern ItemMsgWork *D_24B244;
extern ItemMsgPiece D_006FFAA4;
extern ItemMsgPiece D_006FFAC8;
extern s16 D_0023B208[];
extern u8 D_00723F9E;
void func_006A9E20(ItemMsgPiece *piece);
void write_item_message_background_uv_scroll(ItemMsgWork *work, void *slot);

/* The display environment of the GS list (File 2 layout), named by offset. */
typedef struct GsPacketList {
    u8 pad00[0xA0];
    s32 unkA0; /* 0xA0 */
    u8 *unkA4; /* 0xA4 */
    u8 *unkA8; /* 0xA8 */
    u8 *unkAC[2]; /* 0xAC */
    u32 *unkB4[2]; /* 0xB4 */
    s32 unkBC; /* 0xBC */
    u32 *unkC0; /* 0xC0 */
    s32 unkC4; /* 0xC4 */
    s32 unkC8; /* 0xC8 */
    s32 unkCC; /* 0xCC */
    s32 unkD0; /* 0xD0 */
} GsPacketList;

extern GsPacketList D_00720AA0;
extern s32 D_00720B44[];
extern s32 D_007671A4[];
extern s32 D_007671A8[];
extern s32 D_007671AC[];
extern s32 D_007671B0[];
extern s32 D_007671B8[];
extern s32 D_0076A6E8[];
u32 *func_006B8810(GsPacketList *list, u32 *cursor, u8 *start);
#endif

/* A 12-byte draw record for the sprite and rectangle drawer; the popup sets only its position. */
typedef struct UiRect {
    s16 unk0; /* 0x00 */
    s16 unk2; /* 0x02 */
    s16 x; /* 0x04 */
    s16 y; /* 0x06 */
    f32 unk8; /* 0x08 */
} UiRect;

typedef struct UiPoint {
    s16 x;
    s16 y;
} UiPoint;

/* The highlight record seen as pairs of halfwords, the way the popup copies it. */
typedef struct UiRectRaw {
    UiPoint pt[3];
} UiRectRaw;
extern u8 D_007671F2[];
extern u8 D_00767210[];
extern u8 D_00767211[];
extern u8 *D_0073F330[];
extern UiPoint D_0073FB60[];
extern UiRect D_0073FB80;
extern UiRect D_0073FB8C;

extern u8 D_00720BA4[];
void draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(UiRect *rect, s32 n, u32 color);
char *func_001C1740(s32 n);
s32 measure_text_width(char *s);
void draw_text_at_cursor(char *s);

void request_bank_zero_sound_event_two(void);
void request_bank_zero_sound_event_one(void);
void request_bank_zero_sound_event_zero(void);
void func_006AE930(void);
s32 func_006AEF40(void);
s32 func_006B6C00(void);
void func_006C6520(s32 n);
void DemoCameraRequest(s32 a, s32 b);
#ifdef NON_MATCHING
/* One 0x98-byte record of the panel slots at 0x20 of the work block; bit 7 of its first byte marks a full-width entry. */
typedef struct PanelSlot {
    u8 flags; /* 0x00 */
    u8 pad01[0x98 - 0x1];
} PanelSlot;

/* A slot of the actor table (0x1100 bytes each). */
typedef struct ActorSlot {
    u8 pad000[0x1E2];
    u16 unk1E2; /* 0x1E2 */
    u8 pad1E4[0x1100 - 0x1E4];
} ActorSlot;

/* Where the two player panels of the lobby overlay sit (File 2 layout), named by offset. */
typedef struct PanelPlacement {
    u8 pad00[0xC];
    s8 unkC; /* 0x0C */
    s8 unkD; /* 0x0D */
    s16 unkE; /* 0x0E */
    s16 unk10; /* 0x10 */
    s8 unk12; /* 0x12 */
    s8 unk13; /* 0x13 */
    s16 unk14; /* 0x14 */
    s16 unk16; /* 0x16 */
    u8 pad18[0x23 - 0x18];
    s8 unk23; /* 0x23 */
} PanelPlacement;

extern PanelPlacement D_00720B80;
extern s16 D_00740A90[];
extern s16 D_00740A92[];
extern ActorSlot D_00476DD0[];
extern u32 D_24AFCC;
s32 test_any_room_owner_by_session_mode(s32 player);
#endif

void f2_func_006B5440(void);
void func_006B5E40(void *p);
extern void *D_24B228;
extern s32 D_0076A708[];
extern s32 D_0076A718[];
typedef struct {
    u16 base;
    u16 count;
} NameRange;

extern NameRange D_006FE4E0[];
extern u8 D_006FE508[];
extern u8 D_006FE509[];
extern s32 D_00723EC4[];
extern s8 D_00723FA2[];
extern u8 *D_24B230;
u8 *find_four_entry_scene_record_by_first_byte_candidate(u8 id);
void decode_ff_xor_message_string(u8 *src, s8 *dst);

/* Shows the actor. */
void func_006B4F30(ActorF2 *a) {
    a->visible = 1;
}

/* Shows the actor. */
void func_006B4F40(ActorF2 *a) {
    a->visible = 1;
}

s32 setup_image_packet_buffers(s32 unused0, u8 *base, s32 unused2, s32 clutBase) {
    s32 i;
    s32 step;
    GsBuf *g = &D_00767110;
    u8 c;
    u8 *p;
    s32 *slot;
    u8 mode;
    u8 *q;

    D_00767114[0] = 0x30;
    D_0076711C[0] = 0x81;
    D_00767120[0] = 0x900;
    D_00767124[0] = 2;
    D_00767154[0] = 0x28;
    mode = D_0048C00C[0];
    D_00767128[0] = D_0076A6EC[0];
    D_0076712C[0] = (D_0076A6EC[0] + D_00767120[0] * D_0076711C[0] + 0x3F) & ~0x3F;
    if (mode == 2) {
        p = g->unk1C;
        p += 3;
        for (i = 0; i < (g->unk14 << 8); i++, p += 4) {
            c = *p;
            if (c != 0) {
                if (c == 0xFF) {
                    *p = 0x80;
                } else {
                    *p = c >> 1;
                    if (*p == 0) {
                        *p = 1;
                    }
                }
            }
        }
    }
    step = (g->unk14 * 0x90 + 0x9F + g->unk44 * 0x120) & ~0x3F;
    q = base;
    g->unk38 = clutBase;
    g->unk3C = clutBase + 0x20;
    for (i = 0; i < 2; i++) {
        u8 *e = q;

        slot = (s32 *)g + i;
        slot[8] = (s32)q;
        q += step;
        *(s32 *)(e + 0) = 0x10000004;
        *(s32 *)(e + 4) = 0;
        *(s32 *)(e + 8) = 0;
        *(s32 *)(e + 12) = 0x51000004;
        *(s64 *)(e + 0x10) = 3 | ((s64)0x10000000 << 32);
        *(s64 *)(e + 0x18) = 0xE;
        *(s64 *)(e + 0x20) = 0x3000F;
        *(s64 *)(e + 0x28) = 0x47;
        *(s64 *)(e + 0x30) = 0x44;
        *(s64 *)(e + 0x38) = 0x42;
        *(s64 *)(e + 0x40) = 5;
        *(s64 *)(e + 0x48) = 8;
        slot[10] = func_006B8780(g, (s32)(e + 0x50), e);
    }
    g->unk30 = 0;
    g->unk34 = g->unk28[0];
    g->unk40 = (s32)q - g->unk18;
    g->unk50 = g->unk4;
    g->unk58 = 0;
    g->unk5C = 0;
    g->unk60 = -2;
    g->unk64 = 0;
    g->unk68 = 0x80808080;
    return ((s32)q + 0x3F) & ~0x3F;
}
#ifdef NON_MATCHING

/* Lays out the two display packets of the GS list (one per buffer) from `base` and returns the 64-byte aligned end;
   halves the palette's alpha first in video mode 2. Twin of File 1's setup_file_image_packet_buffers.
   Draft, 22 words off: the constants and the video mode byte load in another order (statement orders tried); next: permuter. */
u32 f2_func_006B5740(s32 unused0, s32 base, s32 unused2, s32 clutBase) {
    s32 n;
    u8 *alpha;
    u8 a;
    s32 aligned;
    s32 listSize;
    GsPacketList *buf = &D_00720AA0;
    u8 *slot;
    u8 *end;
    s32 i;

    D_007671A4[0] = 0x80;
    D_007671A8[0] = 7;
    D_007671AC[0] = 0x4000;
    D_007671B0[0] = 7;
    D_007671B8[0] = ((D_00720B44[0] = D_0076A6E8[0]) + D_007671AC[0] * D_007671A8[0] + 0x3F) & ~0x3F;
    if (*(u8 *)0x49134C == 2) {
        for (alpha = buf->unkA8, alpha += 3, n = 0; n < (s32)(buf->unkA0 << 8); n++, alpha += 4) {
            a = *alpha;
            if (a != 0) {
                if (a == 0xFF) {
                    *alpha = 0x80;
                } else {
                    *alpha = a >> 1;
                    if (*alpha == 0) {
                        *alpha = 1;
                    }
                }
            }
        }
    }
    end = (u8 *)base;
    listSize = (buf->unkA0 * 0x90 + 0x1BF) & ~0x3F;
    buf->unkC4 = clutBase;
    buf->unkC8 = clutBase + 0x40;
    for (i = 0; i < 2; i++) {
        u8 *list = end;

        slot = (u8 *)buf + i * 4;
        *(s32 *)(slot + 0xAC) = (s32)end;
        end += listSize;
        *(s32 *)(list + 0) = 0x10000004;
        *(s32 *)(list + 4) = 0;
        *(s32 *)(list + 8) = 0;
        *(s32 *)(list + 12) = 0x51000004;
        *(s64 *)(list + 0x10) = 3 | ((s64)0x10000000 << 32);
        *(s64 *)(list + 0x18) = 0xE;
        *(s64 *)(list + 0x20) = 0x3000F;
        *(s64 *)(list + 0x28) = 0x47;
        *(s64 *)(list + 0x30) = 0x44;
        *(s64 *)(list + 0x38) = 0x42;
        *(s64 *)(list + 0x40) = 5;
        *(s64 *)(list + 0x48) = 8;
        *(s32 *)(slot + 0xB4) = (s32)func_006B8810(buf, (u32 *)(list + 0x50), list);
    }
    buf->unkD0 = 0;
    buf->unkBC = 0;
    buf->unkC0 = buf->unkB4[0];
    buf->unkCC = end - buf->unkA4;
    return ((u32)end + 0x3F) & ~0x3F;
}

/* REWRITE | 61 words off (75 vs 66) | confidence high | next: the original keeps the work pointer in t9 across the calls
   (the callees leave it alone); the 36-byte copy is a word loop, so copy through s32 pointers.
   Draws the item message window's frame: the three side pieces, then the piece for the current style. */
void func_006AA100(void) {
    ItemMsgWork *work = D_24B244;
    ItemMsgPiece piece;
    s32 i;

    piece = D_006FFAA4;
    for (i = 0; i < 3; i++) {
        piece.x = D_0023B208[i] + 7;
        piece.y = 0x1C;
        func_006A9E20(&piece);
    }
    piece = D_006FFAC8;
    piece.data = work->table;
    piece.x = D_0023B208[D_00723F9E] + 7;
    piece.y = 0x1C;
    func_006A9E20(&piece);
    write_item_message_background_uv_scroll(work, work->table[work->selected]);
}
#endif

/* Starts loading the common item messages (mode 0) or the room's map (mode 1), marking the other as gone, unless it is
   loaded already; returns 1 if it started. */
s32 func_006BAB40(s32 mode) {
    D_0048BF60.unkAE = 1;
    if (mode == 0) {
        D_0048BF60.unkAD = 0;
        if (D_0048BF60.unkAC == 1) {
            return 0;
        }
        f2_func_006B5440();
        return 1;
    }
    if (mode == 1) {
        D_0048BF60.unkAC = 0;
        if (D_0048BF60.unkAD == 1) {
            return 0;
        }
        func_006B5E40(D_24B228);
        return 1;
    }
    return 0;
}

/* Points the map loader at the file buffer and passes it to func_006B5E40. */
void func_006AB4B0(void) {
    if (D_24B228 != NULL) {
        D_0076A718[0] = D_0076A708[0];
        func_006B5E40(D_24B228);
    }
}

/* Copies the first string of a message table entry into a buffer (an empty one when there is none) and returns the
   buffer. */
char *func_006BB160(s32 id) {
    const char *text = get_message_table_entry_text(id);

    if (text == NULL) {
        D_00766DE0[0] = 0;
    } else {
        strcpy(D_00766DE0, text);
    }
    return D_00766DE0;
}

/* Copies the second string of a message table entry into a buffer (an empty one when there is none) and returns the
   buffer. */
char *func_006BB1B0(s32 id) {
    const char *text = get_message_string_second(id);

    if (text == NULL) {
        D_00766CF0[0] = 0;
    } else {
        strcpy(D_00766CF0, text);
    }
    return D_00766CF0;
}

/* Returns the decoded name of an item number in the shared buffer D_00723FA2; an empty string when it has none. */
s8 *resolve_and_decode_item_name_for_obtained_notification_candidate(s32 itemId) {
    s32 itemNo = itemId & 0xFFFF;
    s8 *name = D_00723FA2;
    u8 *srcText = NULL;
    u8 *sceneRec;
    u8 *table;
    u8 *entry;
    s32 row;
    s32 itemKey;
    u32 first;
    u32 rangeBase;

    D_00723FA2[0] = 0;
    if (itemNo >= 0x2710) {
        sceneRec = find_four_entry_scene_record_by_first_byte_candidate((u8)D_00306590.scenario);
        if (sceneRec != NULL) {
            itemKey = (u16)itemId - D_00723EC4[0];
            entry = sceneRec + 4;
            for (row = 0; row < 32; row++, entry += 4) {
                if (itemKey == entry[3]) {
                    break;
                }
            }
            if (row <= sceneRec[3]) {
                srcText = sceneRec + (row << 6) + 0x84;
            }
        }
    } else {
        table = D_24B230;
        if (table != NULL) {
            for (row = 0; row < 9; row++) {
                if (itemNo < D_006FE4E0[row].base + D_006FE4E0[row].count) {
                    break;
                }
            }
            if (row >= 9) {
                row = 8;
            }
            rangeBase = D_006FE4E0[row].base;
            first = D_006FE508[row];
            row = D_006FE509[row];
            entry = table + 4;
            itemKey = itemNo - rangeBase;
            entry += first * 4;
            while ((s32)first <= (s32)row) {
                if (itemKey == entry[3]) {
                    break;
                }
                first++;
                entry += 4;
            }
            if ((s32)first <= row) {
                srcText = table + (first << 6) + 0x204;
            }
        }
    }
    if (srcText == NULL) {
        return name;
    }
    decode_ff_xor_message_string(srcText, name);
    return D_00723FA2;
}
#ifdef NON_MATCHING

/* REWRITE | 226 words off (259 vs 266) | confidence high | next: the original keeps the slot flag pointer and both coordinates across the three
   layout loops (one loop copy per mode), and each coordinate step is a separate s16 truncation.
   Works out where a panel of the given player goes (the cell for its place among the other players, then a column of
   entries laid two to a row, a full-width entry taking a whole row) and stores it, with the entry count, in the
   placement record chosen by which; also returns the count through out. */
void func_006BE460(s8 count, s8 *out, s32 who, s32 mode, s32 which) {
    PanelSlot *slots = (PanelSlot *)D_24B22C->slotArea;
    PanelSlot *slot;
    s16 rank = 0;
    s16 x;
    s16 y;
    s16 startX;
    s32 column;
    s32 i;
    u32 player;

    if (who != *(u8 *)0x4912BD) {
        for (player = 0; player < D_24AFCC; player++) {
            if (player == *(u8 *)0x4912BD) {
                continue;
            }
            if (test_any_room_owner_by_session_mode(player) == 1 && *(u16 *)0x3137BC == D_00476DD0[player].unk1E2) {
                rank++;
            }
            if (player == who) {
                break;
            }
        }
    }
    if (mode == 0) {
        s32 col = 0;

        slot = &slots[who * 12];
        startX = D_00740A90[rank * 2] - 2;
        y = D_00740A92[rank * 2] + 0x30;
        x = startX;
        if ((count & 0xFF) >= 4) {
            x = (s16)(D_00740A90[0] - 2) + 0x34;
            y = (s16)(D_00740A92[0] + 0x30) + (s16)((D_24B22C->unk3109[who] >> 1) * 0x34 + 4);
        } else {
            for (i = 0; i < (count & 0xFF); i++) {
                column = col & 1;
                if (slot->flags & 0x80) {
                    x = startX;
                    y += 0x34;
                    col += 2;
                } else {
                    if (column == 0) {
                        x += 0x34;
                    } else {
                        x = startX;
                        y += 0x34;
                    }
                    col += 1;
                }
                slot++;
            }
        }
    } else if (mode == 1) {
        slot = &slots[49];
        x = (s16)(D_00740A90[0] - 2) + 0x34;
        y = (s16)(D_00740A92[0] + 0x30) + (s16)((D_24B22C->unk3109[who] >> 1) * 0x34 + 4);
    } else {
        s32 col = 0;

        slot = &slots[50];
        startX = D_00740A90[0] - 2;
        x = startX;
        y = D_00740A92[0] + 0x30;
        for (i = 0; i < (count & 0xFF); i++) {
            column = col & 1;
            if (slot->flags & 0x80) {
                x = startX;
                y += 0x34;
                col += 2;
            } else {
                if (column == 0) {
                    x += 0x34;
                } else {
                    x = startX;
                    y += 0x34;
                }
                col += 1;
            }
            slot++;
        }
    }
    if (which == 0) {
        D_00720B80.unkC = count;
        D_00720B80.unkD = (slot->flags & 0x80) ? 1 : 0;
        D_00720B80.unkE = x;
        D_00720B80.unk10 = y;
    } else {
        D_00720B80.unk12 = count;
        D_00720B80.unk13 = (slot->flags & 0x80) ? 1 : 0;
        D_00720B80.unk14 = x;
        D_00720B80.unk16 = y;
        D_00720B80.unk23 = 1;
    }
    *out = count;
}
#endif

/* Pad handling of the item screen: step 0 sets the lists up, step 1 waits for the entries, step 2 moves the row cursor
   and picks, step 3 moves the choice cursor or goes back; in steps 1 and 2 the pad bits 0x400 and 0x800 request the
   previous or next screen. */
/* match: copy propagation is off, which keeps the cursor step's values in the original's registers. */
#pragma push
#pragma opt_propagation off
void func_006C2D90(void) {
    u8 *row;
    s16 *scroll;
    u32 repeated;
    s16 *scroll2;
    ItemMenuState *list2;
    u8 *row2;
    ItemMenuState *list;
    ItemMenuInput *menu = &D_00720BE0;

    if (func_006AEF40() != 1) {
        if (menu->step == 1 || menu->step == 2) {
            if (menu->pressed & 0x400) {
                menu->unk33C0 = 1;
                return;
            }
            if (menu->pressed & 0x800) {
                menu->unk33C0 = 2;
                return;
            }
        }
        switch (menu->step) {
        default:
            return;
        case 0:
            D_00720BA4[0] = 1;
            D_24B22C->unk3074 = 0;
            D_24B22C->unk3075 = 0;
            D_24B22C->unk3076 = 0;
            D_24B22C->unk3077 = 0xFF;
            D_24B22C->unk307A = (u8)func_006B6C00();
            D_24B22C->unk307C = 0;
            menu->step++;
            return;
        case 1:
            if (D_24B22C->unk307A != 0) {
                menu->step++;
                break;
            }
            if (menu->pressed & 0x8010) {
                func_006AE930();
            }
            break;
        case 2:
            repeated = menu->repeated;
            if (repeated & 1) {
                list = D_24B22C;
                row = &list->unk3076;
                if (list->unk3076 != 0) {
                    *row = list->unk3076 - 1;
                    request_bank_zero_sound_event_two();
                    return;
                }
                scroll = &list->unk307C;
                if (list->unk307C != 0) {
                    *scroll = list->unk307C - 1;
                    request_bank_zero_sound_event_two();
                    return;
                }
            }
            if (repeated & 2) {
                list2 = D_24B22C;
                row2 = &list2->unk3076;
                if (list2->unk3076 != 5) {
                    if (list2->unk3076 != list2->unk307A - 1) {
                        *row2 = list2->unk3076 + 1;
                        request_bank_zero_sound_event_two();
                        return;
                    }
                } else {
                    scroll2 = &list2->unk307C;
                    if (list2->unk307C + 5 != list2->unk307A - 1) {
                        *scroll2 = list2->unk307C + 1;
                        request_bank_zero_sound_event_two();
                        return;
                    }
                }
            }
            if (menu->pressed & 0x8010) {
                func_006AE930();
                return;
            }
            if (menu->pressed & 0x20) {
                D_24B22C->unk307F = 0;
                menu->step++;
                func_006C6520(D_24B22C->unk3076 + D_24B22C->unk307C);
                request_bank_zero_sound_event_zero();
                return;
            }
            break;
        case 3:
            if (menu->pressed & 0x8000) {
                func_006AE930();
                return;
            }
            if (menu->pressed & 0x10) {
                menu->step--;
                request_bank_zero_sound_event_one();
                return;
            }
            if (menu->repeated & 8) {
                if (D_24B22C->unk307F != D_24B22C->unk307E - 1) {
                    D_24B22C->unk307F++;
                    DemoCameraRequest(0xA, 0);
                    return;
                }
            }
            if (menu->repeated & 4) {
                if (D_24B22C->unk307F != 0) {
                    D_24B22C->unk307F--;
                    DemoCameraRequest(0xA, 0);
                }
            }
            break;
        }
    }
}
#pragma pop

/* Draws the item action popup: a box for each action in the 0xFF-terminated list, a highlight on the chosen one and the
   action's name centred in the box. */
void draw_inventory_action_popup_from_ff_terminated_numeric_action_list_candidate(void) {
    s16 x;
    UiRect box;
    UiRect highlight;
    s32 i;
    u8 *action;
    char *name;
    s16 *rowX;
    s16 *rowY;
    s16 *highlightX;
    s32 offset;
    s16 y;
    s16 *highlightY;

    if (D_00767210[0] == 0) {
        return;
    }
    action = D_0073F330[D_00767211[0]];
    if (action == NULL) {
        return;
    }
    if (D_24B22C->unk3038 < 5) {
        set_font_line_and_advance_size(0x10);
        set_active_font_packed_rgba(0x80808080);
        box = D_0073FB80;
        i = 0;
        /* match: the highlight record is copied as three pairs of halfwords. */
        *(UiRectRaw *)&highlight = *(UiRectRaw *)&D_0073FB8C;
        rowX = &box.x;
        rowY = &box.y;
        highlightX = &highlight.x;
        highlightY = &highlight.y;
        for (; *action != 0xFF; action++, i++) {
            x = D_0073FB60[i].x;
            y = D_0073FB60[i].y;
            *rowX = x;
            *rowY = y;
            draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(&box, 1, -1);
            if (D_007671F2[0] == i) {
                *highlightX = x;
                *highlightY = y;
                draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(&highlight, 1, -1);
            }
            set_active_font_cursor_xy(x + 0x12, y + 4);
            if (D_00767211[0] == 9 && *action == 4) {
                name = func_001C1740(0xB);
            } else {
                name = func_001C1740(*action - 1);
            }
            offset = measure_text_width(name);
            offset = (0x70 - offset * 8) / 2;
            set_active_font_cursor_xy(x + offset, y + 4);
            draw_text_at_cursor(name);
        }
    }
}

/* Draws a two-line question with a yes and a no, the picked one (D_00720BE1) in red. */
void func_006CA1C0(void) {
    set_active_font_draw_order_word78(-2);
    set_font_line_and_advance_size(0x14);
    set_active_font_palette_index_word(0);
    set_active_font_packed_rgba(0x80808080);
    set_active_font_cursor_xy(0x96, 0xB8);
    func_1B5090(func_1C1DA0()[0]);
    set_active_font_cursor_xy(0x96, 0xCC);
    func_1B5090(func_1C1DA0()[1]);
    if (D_00720BE1[0] == 0) {
        set_active_font_packed_rgba(0x80000080);
        func_1B5090(get_plain_yes_no_label_unchecked(0));
        set_active_font_packed_rgba(0x80808080);
        func_1B5090(D_0070DDB0);
        func_1B5090(get_plain_yes_no_label_unchecked(1));
    } else {
        set_active_font_packed_rgba(0x80808080);
        func_1B5090(get_plain_yes_no_label_unchecked(0));
        func_1B5090(D_0070DDB0);
        set_active_font_packed_rgba(0x80000080);
        func_1B5090(get_plain_yes_no_label_unchecked(1));
    }
}
