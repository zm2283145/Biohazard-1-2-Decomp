/* BOTH GAMES | menus > inventory map and files > files_and_map_28.c */
/* File 1's menu loading and drawing: the icon pictures, palette uploads, the files screen sparks, the text window
   texts in both languages, the virus meter start, the item confirm screens, and the list of players the item screen
   cycles through. */

#include "common.h"
#include "files_background.h"
#include "thing.h"
#include "object.h"
#include "ver.h"
#include "uiscreen.h"
#include "sce.h"
#include "game.h"
#include "message.h"

extern u8 D_003065D5[16];
extern s32 D_00306620[16];
extern u16 D_003065E6[16];
extern u8 D_0048C00C[];
extern char D_0070D9E0[];
extern char D_0070DA10[];
void func_003478F0(void);
s32 gfx_decode_image_dispatch(char *name, void *buf, s32 flags, s32 size);
s32 load_files_screen_data(void);
s32 setup_image_packet_buffers(s32 a, s32 buf, s32 count, u16 tbp);
s32 setup_file_image_packet_buffers(s32 a, s32 buf, s32 b, s32 tbp);
extern u8 gMapScreen[];

u32 *append_gs_image_upload_dma_packet(u32 *p, u32 src, s32 dbp, s32 dbw, s32 psm, s32 dx, s32 dy, s32 w, s32 h);

extern DrawObjFull gPlayers[];
extern u8 gGamePlayerNo[];
extern u8 D_00389740[];
extern u8 D_00389741[];
extern u8 D_00389743[];
extern u8 D_00389745[];
extern u8 gOptionsHalfRate[];
extern u8 D_00720B8C[];
extern u16 D_00723EA0[];

void close_status_menu(void);
void place_inventory_cursor(s32 a, u8 *b, u8 c, s32 d, s32 e);
void request_bank_zero_sound_event_two(void);
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(DrawObjFull *o, s32 a, u8 b);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
s32 update_item_prompt(DrawObjFull *o, s32 a);
s32 move_bounded_byte_cursor(UiScreen *s, u8 *cur, s32 limit);

typedef struct {
    u8 unk0;
    u8 item;
    u16 id;
} Choice;

/* The records of a table with a 0x3C stride; the first byte tells whether one is in use. */
typedef struct {
    s8 used;
    u8 pad[0x3B];
} Slot3C;

/* A saved snapshot to copy back into gMapData's table, the 0x80-byte table at D_007209A8 and the position records. */
typedef struct {
    u32 len;
    void *src0;
    void *src1;
    void *src2;
} Restore;

extern s8 D_00723F94[];
extern Slot3C gRoomItems[];
extern u8 D_00389744[];
extern void *gMapData[];
extern void *D_007209A8[];
extern u8 gPositionRecords[];
extern u32 D_007209A4[];
void route_or_apply_selected_actor_resource_notification_and_peer_cache();
void request_bank_zero_sound_event_zero(void);
void request_bank_zero_sound_event_one(void);
void clear_item_message(void);
void show_item_use_message(void *p, s32 a);
void Char_PlayVoiceStream(void *p);

/* Returns v.
   File 1 only. */
static inline u32 U8Val(u8 v) {
    return v;
}

void func_006AB010(void *buf);

extern FilesBackground *gFilesBackground;

/* Keeps a spark inside the box x 522..580, y 334..392 and flips its velocity on the side it hit. */
void bounce_spark_in_box(s32 i);

extern u8 gEventFlagOwners[];
extern s32 D_00360010[];
extern char D_0070DBA8[];   /* "same time" */
extern char D_0070DBB8[];   /* the same marker in Japanese */
extern char D_0070DBC8[];   /* a bar before the text */

char *strchr(const char *s, s32 c);
void String_CopyInverted();

extern u8 gOpenMenuPage[];
void load_item_message_files(s32);
void reset_files_background_tint(void);
void play_bank_sound_default(s32, s32);
void register_unique_render_callback_up(void *);
void Inventory_DrawVirusPercent(void);
typedef struct {
    u8 v;
    u8 pad[0x10DF];
} Byte10E0;
extern Byte10E0 D_0047731F[];
extern u8 *D_00720B84[];
extern u8 D_006FFD00[];
extern u8 D_006FFD68[];
extern u8 D_006FFDD0[];
void flSetRenderState();
s32 Sprite2D_FillScreenRect(u8 mode, u32 c);
void Camera_SetFixedView(void);
void Camera_SendToRenderer(void);
void setup_item_preview_model(u8 *out, u8 *src, s32 flag, s32 c);
void func_003424B0(u8 *p);

#ifdef VERSION_F1
/* Loads the menu's two icon pictures (D_0070D9E0 for the item icons, D_0070DA10 for the file icons) into the memory at
   D_00306620 the first time and sets up their image packets, then the files screen background; returns 0 while that
   memory is not ready.
   File 1 only. */
s32 load_menu_icon_images(void) {
    s32 buf;

    func_003478F0();
    if (D_003065D5[0] != 1) {
        return 0;
    }
    if (D_00306620[0] == 0) {
        return 0;
    }
    buf = (D_00306620[0] + 0x3F) / 64 * 64;
    memset(gMapScreen, 0, 0xD4);
    if (D_0048C00C[0] == 0) {
        gfx_decode_image_dispatch(D_0070D9E0, (void *)buf, 1, 0);
    }
    buf = setup_image_packet_buffers(0, buf, 0x28, D_003065E6[0]);
    if (D_0048C00C[0] == 0) {
        gfx_decode_image_dispatch(D_0070DA10, (void *)buf, 1, 0);
    }
    setup_file_image_packet_buffers(0, buf, 1, D_003065E6[0] + 0x600);
    D_0048C00C[0] = 1;
    return load_files_screen_data();
}

/* Appends upload packets for an item icon's palettes, one 16 by 16 block each, and returns the next packet.
   File 1 only. */
u32 *append_item_icon_clut_upload_reference(u8 *o, u32 *p) {
    u32 i = 0;
    s32 dbp = *(s32 *)(o + 0x3C);

    for (; i < *(u32 *)(o + 0x14); i++) {
        p = append_gs_image_upload_dma_packet(p, *(u32 *)(o + 0x1C) + (i << 10), dbp, 1, 0, 0, 0, 16, 16);
        dbp += 4;
    }
    return p;
}

/* Appends upload packets for a file's palettes, one 16 by 16 block each, and returns the next packet.
   File 1 only. */
u32 *append_file_clut_upload_reference(u8 *o, u32 *p) {
    u32 i = 0;
    s32 dbp = *(s32 *)(o + 0xC8);

    for (; i < *(u32 *)(o + 0xA0); i++) {
        p = append_gs_image_upload_dma_packet(p, *(u32 *)(o + 0xA8) + (i << 10), dbp, 1, 0, 0, 0, 16, 16);
        dbp += 4;
    }
    return p;
}

/* Sets the alpha blend for the item message: mode selects the clamp/test setup, blend (0 to 5) the ALPHA register
   value.
   File 1 only. */
u64 *append_sprite_blend_state(u64 *p, u32 blend, s32 mode) {
    switch (mode) {
    case 0:
        ((u32 *)p)[0] = 0x10000004;
        ((u32 *)p)[1] = 0;
        ((u32 *)p)[2] = 0;
        ((u32 *)p)[3] = 0x51000004;
        p[2] = 3 | ((u64)0x10000000 << 32);
        p[3] = 0xE;
        p[4] = 0x3000F;
        p[5] = 0x47;
        p += 6;
        break;
    case 1:
        ((u32 *)p)[0] = 0x10000002;
        ((u32 *)p)[1] = 0;
        ((u32 *)p)[2] = 0;
        ((u32 *)p)[3] = 0x51000002;
        p[2] = 1 | ((u64)0x10000000 << 32);
        p[3] = 0xE;
        p += 4;
        break;
    case 2:
        ((u32 *)p)[0] = 0x10000003;
        ((u32 *)p)[1] = 0;
        ((u32 *)p)[2] = 0;
        ((u32 *)p)[3] = 0x51000003;
        p[2] = 2 | ((u64)0x10000000 << 32);
        p[3] = 0xE;
        p[4] = 0x3400F;
        p[5] = 0x47;
        p += 6;
        break;
    case 3:
        ((u32 *)p)[0] = 0x10000003;
        ((u32 *)p)[1] = 0;
        ((u32 *)p)[2] = 0;
        ((u32 *)p)[3] = 0x51000003;
        p[2] = 2 | ((u64)0x10000000 << 32);
        p[3] = 0xE;
        p[4] = 0x3000F;
        p[5] = 0x47;
        p += 6;
        break;
    }
    switch (blend) {
    case 0:
        p[0] = 0xA1 | ((u64)0x80 << 32);
        p++;
        break;
    case 1:
        p[0] = 0x68 | ((u64)0x80 << 32);
        p++;
        break;
    case 2:
        p[0] = 0x58;
        p++;
        break;
    case 3:
        p[0] = 0x44;
        p++;
        break;
    case 4:
        p[0] = 0x54;
        p++;
        break;
    case 5:
        p[0] = 0x54;
        p++;
        break;
    }
    p[0] = 0x42;
    p++;
    if (mode == 0) {
        p[0] = 0;
        p[1] = 8;
        p += 2;
    }
    return p;
}

/* Writes the TEX0 and TEX1 registers for a picture of width w and height h at texture base tbp, with its
   palette at cbp, optionally preceded by a texture flush; the log2 sizes are worked out from w and h.
   File 1 only. */
u64 *append_sprite_texture_setup(u64 *p, s32 tbp, s32 cbp, s32 w, s32 h, s32 flush, s32 filter) {
    s32 tw;
    s32 th;
    s32 tbw;

    th = 0;
    tw = 0;
    if (w > 0x200) {
        tw = 10;
    } else {
        s32 t = w;
        for (;;) {
            t = t >> 1;
            if (t <= 1) {
                break;
            }
            tw++;
        }
        tw++;
    }
    for (;;) {
        h = h >> 1;
        if (h <= 1) {
            break;
        }
        th++;
    }
    if (flush == 1) {
        p[0] = 3 | ((u64)0x10000000 << 32);
        p[1] = 0xE;
        p[2] = 0;
        p[3] = 0x3F;
        p += 4;
    } else {
        p[0] = 2 | ((u64)0x10000000 << 32);
        p[1] = 0xE;
        p += 2;
    }
    tbw = w / 64;
    p[0] = ((u64)cbp << 37) | (((u64)(th + 1) << 30) | (((u64)tw << 26) | (((u64)tbp | ((u64)tbw << 14)) | 0x1400000)) | ((u64)4 << 32)) | ((u64)0x20000000 << 32);
    p[1] = 6;
    p[2] = ((u64)filter << 5) | ((u64)filter << 6);
    p[3] = 0x14;
    return p + 4;
}
#endif

/* match: only optimisation level 4 gives the original's instructions for this function.
   File 1 only. */
#pragma push
#pragma optimization_level 4
#ifdef VERSION_F1
/* Keeps spark i of the files background inside its box, x 522 to 580 and y 334 to 392: a spark that reaches an edge is
   put back on it and turns round on that axis.
   File 1 only. */
void bounce_spark_in_box(s32 i) {
    FilesBackground *bg = gFilesBackground;

    if (bg->pos[i].x <= 522.0f) {
        bg->pos[i].x = 522.0f;
        bg->vel[i].x *= -1.0f;
    }
    if (bg->pos[i].y <= 334.0f) {
        bg->pos[i].y = 334.0f;
        bg->vel[i].y *= -1.0f;
    }
    if (!(bg->pos[i].x < 580.0f)) {
        bg->pos[i].x = 580.0f;
        bg->vel[i].x *= -1.0f;
    }
    if (!(bg->pos[i].y < 392.0f)) {
        bg->pos[i].y = 392.0f;
        bg->vel[i].y *= -1.0f;
    }
}
#endif
#pragma pop

#ifdef NON_MATCHING /* 78 words off, two instructions short: the original works out &spr.depth and &spr.y once before the loop and keeps them in t9 and t8 across the calls; the rest is the same code in other saved registers */
/* One player's record (stride 0x10E0), seen at its flags word. */
typedef struct {
    u32 flags;
    u8 pad4[0x10E0 - 4];
} PlayerFlagsWord;
typedef struct FileBgSprite FileBgSprite;
struct FileBgSprite {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    s16 u;
    s16 v;
    u16 tw;
    u16 th;
    s32 color;
    s32 depth;
    s8 part;
    s8 clut;
    u8 flipU;
    u8 unk1B;
    u8 unk1C;
    u8 flush;
    u8 blend;
    u8 mode;
    void **uvSlots;
};
extern u8 D_0048C00E[];
extern PlayerFlagsWord D_00477974[];
extern FileBgSprite D_006FFB70[4];
extern s32 D_006FFC10[8];
void func_006AAB60(void);
void append_background_sprite(FileBgSprite *p);

#ifdef VERSION_F1
/* Queues the files screen's four background sprites (D_006FFB70) after func_006AAB60, unless D_0048C00E is clear or
   this player's flag 0x1000 is set: the second with the picture for the virus level (D_006FFC10), the third once at
   each of the first tintSteps sparks, the others as they are.
   File 1 only. */
void func_006AAE20(void) {
    FilesBackground *bg = gFilesBackground;
    FileBgSprite *t;
    FileBgSprite spr;
    s32 i;
    s32 j;

    if (D_0048C00E[0] == 0) {
        return;
    }
    if (D_00477974[gGamePlayerNo[0]].flags & 0x1000) {
        return;
    }
    func_006AAB60();
    for (i = 0, t = D_006FFB70; i < 4; i++, t++) {
        switch (i) {
        case 1:
            spr = *t;
            spr.depth = D_006FFC10[bg->virusLevel];
            append_background_sprite(&spr);
            break;
        case 2:
            spr = *t;
            for (j = 0; j < bg->tintSteps; j++) {
                spr.x = bg->pos[j].x;
                spr.y = bg->pos[j].y;
                append_background_sprite(&spr);
            }
            break;
        default:
            append_background_sprite(t);
            break;
        }
    }
}
#endif
#endif

/* Clears a 0x800-byte record and fills it with a snapshot of the three inventory menu data blocks, the first capped
   at 0x5C0 bytes.
   File 2 keeps where each copy starts as an offset into the record.
   Both games. */
void func_006AB010(void *buf) {
    void **blocks;
    Restore *r;

    r = buf; /* match: assigned as its own statement, which keeps the original's register order */
    memset(r, 0, 0x800);
    blocks = gMapData;
    r->len = D_007209A4[0] + 0x80;
    if (r->len >= 0x5C0) {
        r->len = 0x5C0;
    }
#ifdef VERSION_F2
    /* File 2 keeps where each copy starts as an offset into the record */
    memcpy((u8 *)r + 0x40, blocks[0], r->len);
    r->src0 = (u8 *)0x40;
    memcpy((u8 *)r + 0x600, blocks[6], 0x80);
    r->src1 = (u8 *)0x600;
    memcpy((u8 *)r + 0x680, gPositionRecords, 0x200);
    r->src2 = (u8 *)0x680;
#else
    r->src0 = (u8 *)r + 0x40;
    r->src1 = (u8 *)r + 0x600;
    r->src2 = (u8 *)r + 0x680;
    memcpy(r->src0, blocks[0], r->len);
    memcpy(r->src1, blocks[6], 0x80);
    memcpy(r->src2, gPositionRecords, 0x200);
#endif
}

/* Copies three blocks of inventory menu data from a record into their work areas. File 2's record keeps where each
   block starts as an offset into it.
   File 1 only. */
void func_006AB0C0(Restore *r) {
#ifdef VERSION_F2
    u32 *h = (u32 *)r; /* the length, then the three offsets */
    u8 *base = (u8 *)r;

    memcpy(gMapData[0], &base[h[1]], h[0]);
    memcpy(D_007209A8[0], &base[h[2]], 0x80);
    memcpy(gPositionRecords, &base[h[3]], 0x200);
#else
    memcpy(gMapData[0], r->src0, r->len);
    memcpy(D_007209A8[0], r->src1, 0x80);
    memcpy(gPositionRecords, r->src2, 0x200);
#endif
}

#ifdef VERSION_F2
s32 measure_text_width(char *s);
void decode_ff_xor_message_string(char *in, char *out);
#endif

/* Puts the message text into the speaker line. When the local player is the speaker and the first line says
   "same time", only the text after that line is kept.
   In File 2 a first line that starts with @ names the speaker, and a leading @ is dropped.
   Both games. */
void set_window_text_en(TextWindow *window, char *id) {
    char text[0x40];
    char line[0x40];
    char *eol;

    VER_LABEL(String_CopyInverted, decode_ff_xor_message_string)(id, text); /* File 2 has its own copy */
    if (gEventFlagOwners[D_00360010[0]] == gGamePlayerNo[0] + 1) {
        strcpy(line, text);
        eol = strchr(line, 0xA);
        if (eol != NULL) {
            *eol = 0;
#ifdef VERSION_F2
            /* File 2: a first line that starts with @ names the speaker. */
            if (measure_text_width(line) && line[0] == '@') {
#else
            if (strcmp(line, D_0070DBA8) == 0) {
#endif
                strcpy(window->speaker, strchr(text, 0xA) + 1);
                return;
            }
        }
    }
#ifdef VERSION_F2
    if (text[0] == '@') {
        strcpy(window->speaker, text + 1);
    } else {
        strcpy(window->speaker, text);
    }
#else
    strcpy(window->speaker, text);
#endif
}

#ifdef VERSION_F1

/* Handles the item confirmation screen: confirm applies the item and closes it, cancel closes it; returns 0 on
   cancel and 1 otherwise.
   File 1 only. */
s32 run_item_confirm_screen_a(UiScreen *scr, Choice *c) {
    D_00723F94[0] = 1;
    if (scr->pad & 0x20) {
        if (gRoomItems[c->item].used != 0) {
            route_or_apply_selected_actor_resource_notification_and_peer_cache(gGamePlayerNo[0], D_0023BFBC->sel,
                    c->id, c->item, 0);
            request_bank_zero_sound_event_zero();
        } else {
            request_bank_zero_sound_event_one();
        }
        D_00389744[0]--;
        clear_item_message();
        if (gRoomItems[c->item].used != 0) {
            show_item_use_message(&gPlayers[D_0023BFBC->sel], 0);
            Char_PlayVoiceStream(&gPlayers[gGamePlayerNo[0]]);
        }
        close_status_menu();
    }
    if (scr->pad & 0x10) {
        request_bank_zero_sound_event_one();
        D_00389744[0]--;
        clear_item_message();
        return 0;
    }
    return 1;
}

/* Handles the second item confirmation screen: confirm applies the item and closes it, cancel closes it; returns 0
   on cancel and 1 otherwise.
   File 1 only. */
s32 run_item_confirm_screen_b(UiScreen *scr, Choice *c) {
    D_00723F94[0] = 1;
    if (scr->pad & 0x20) {
        if (gRoomItems[c->item].used != 0) {
            route_or_apply_selected_actor_resource_notification_and_peer_cache(gGamePlayerNo[0], D_0023BFBC->sel,
                    c->id, c->item, 1);
            request_bank_zero_sound_event_zero();
        } else {
            request_bank_zero_sound_event_one();
        }
        D_00389744[0]--;
        clear_item_message();
        if (gRoomItems[c->item].used != 0) {
            show_item_use_message(&gPlayers[D_0023BFBC->sel], 1);
        }
        close_status_menu();
    }
    if (scr->pad & 0x10) {
        request_bank_zero_sound_event_one();
        D_00389744[0]--;
        clear_item_message();
        return 0;
    }
    return 1;
}

/* Steps of the item pickup choice that goes through the server: step 0 records the item and sends the request, then
   waits up to 600 or 1200 frames; step 1 waits for the server's answer; step 2 shows the prompt, where cancel withdraws
   the request; step 3 moves the cursor over the player's items and gives the chosen one on confirm. Returns 0 when the
   choice ends.
   File 1 only. */
s32 run_room_item_take_request(UiScreen *scr, Choice *c) {
    DrawObjFull *o = &gPlayers[gGamePlayerNo[0]];

    switch (D_00389745[0]) {
    case 0:
        o->pickUpItem = c->item;
        clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 1, o->pickUpItem);
        D_0023BFBC->unk310D = 1;
        o->timer0 = gOptionsHalfRate[0] ? 0x258 : 0x4B0;
        D_00389741[0] = D_0023BFBC->sel;
        D_00389745[0]++;
        D_00389743[0] = 0;
        break;
    case 1:
        D_00389741[0] = D_0023BFBC->sel;
        if (o->serverAnswer != 0 && o->serverAnswerTo != o->requestId) {
            o->serverAnswer = 0;
        }
        if (o->serverAnswer == 1) {
            D_00389745[0]++;
        }
        if (--o->timer0 != 0) {
            if (o->serverAnswer != 2) {
                break;
            }
        }
        return 0;
    case 2:
        D_00389741[0] = D_0023BFBC->sel;
        if (update_item_prompt(o, 0) == 1) {
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->pickUpItem);
            D_0023BFBC->unk310D = 0;
            return 0;
        }
        D_00389743[0] = D_00389740[0];
        if (D_00723EA0[0] & 0x20) {
            D_0023BFBC->sel = gGamePlayerNo[0];
            D_0023BFBC->cursor = 0;
            D_00389740[0] = 0;
            D_00720B8C[0] = 0;
            D_00389745[0]++;
        }
        break;
    case 3:
        if (move_bounded_byte_cursor(scr, &D_0023BFBC->cursor, D_0023BFBC->unk3109[D_0023BFBC->sel]) == 1) {
            request_bank_zero_sound_event_two();
        }
        /* match: the original reads the player number before the cursor; the inline makes the call load it first. */
        place_inventory_cursor(D_0023BFBC->cursor, &D_0023BFBC->cursor, U8Val(D_0023BFBC->sel), 0, 0);
        D_00720B8C[0] = D_0023BFBC->cursor;
        D_00389740[0] = D_0023BFBC->cursor;
        if (D_00723EA0[0] & 0x20) {
            update_item_prompt(o, 1);
            D_0023BFBC->unk310D = 0;
            if (o->itemEvents != 0) {
                serialize_actor_state_message_candidate(o, 7);
                o->itemEvents = 0;
            }
            return 0;
        }
        if (D_00723EA0[0] & 0x10) {
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->pickUpItem);
            D_0023BFBC->unk310D = 0;
            return 0;
        }
        break;
    }
    return 1;
}

/* Returns the next player in the menu's player list (forward when button bit 3 is held, else backward, skipping
   empty entries) after the selected one, or -1 when there is none.
   File 1 only. */
s32 find_next_listed_player(u16 buttons) {
    u8 *selp;
    s32 me;
    UiScreen *s;
    s32 k;
    s32 n;

    s = D_0023BFBC;
    selp = &s->sel;
    for (me = 0; me < 4; me++) {
        if (s->players[me] == *selp) {
            break;
        }
    }
    k = me;
    if (buttons & 8) {
        for (n = 0; n < 4; n++) {
            k = (k + 1) & 3;
            if (k == me) {
                break;
            }
            if (s->players[k] != 0xFF) {
                return s->players[k];
            }
        }
    } else {
        for (n = 0; n < 4; n++) {
            k = (k - 1) & 3;
            if (k == me) {
                break;
            }
            if (s->players[k] != 0xFF) {
                return s->players[k];
            }
        }
    }
    return -1;
}

/* When byte 0 of the menu state is 0: picks the record at 0x1CA0 of the menu state (or D_00720B84 when the local
   player's byte 0x54F is not 9), and if its first byte is set draws it with the shared render states and packet
   helpers.
   File 1 only. */
void draw_item_screen_item_model(void) {
    u8 buf[0x250];
    UiScreen *ui = D_0023BFBC;
    u8 *sel;

    if (ui->unk0[0] == 0) {
        if (D_0047731F[gGamePlayerNo[0]].v == 9) {
            sel = (u8 *)ui + 0x1CA0 + 48 * INVCELL_EXTRA;
        } else {
            sel = D_00720B84[0];
        }
        if (sel[0] != 0) {
            flSetRenderState(0x6C, (void *)1);
            Sprite2D_FillScreenRect(0, 0);
            Camera_SetFixedView();
            flSetRenderState(0x63, 0);
            flSetRenderState(0x67, (void *)-1);
            flSetRenderState(0xE, (void *)-1);
            flSetRenderState(0x5A, D_006FFD00);
            flSetRenderState(0x5B, D_006FFD68);
            flSetRenderState(0x5C, D_006FFDD0);
            setup_item_preview_model(buf, sel, sel[0x4D] != 0, 0);
            func_003424B0(buf);
            Camera_SendToRenderer();
        }
    }
}
#endif
