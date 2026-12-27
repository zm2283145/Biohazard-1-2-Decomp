/* FILE 1 ONLY | menus > inventory map and files > files_and_map_13_f1.c */
/* File 1's loading of the item message files, the position records of the other players, the item name and text
   pieces and small helpers of the menu (voice stream, item detail test). */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "gamedecl.h"
#include "ver.h"
#include "item.h"
#include "uiscreen.h"
#include "menu_ver.h"

/* Names inside the room archive, selected by the message language. */
char D_0070DB08[] = "itmsg%03d.dat";
char D_0070DB18[] = "itmsg%03de.dat";

typedef struct {
    s32 size;
    void *map;
    void *door;
    void *frame;
} MapSnapshot;

typedef struct {
    s32 loaded;
    u8 *end;
    s32 *rooms;
    u8 unkC[0xC];
    u8 *seen;
} MapData;

/* Where the players that are not ours were last seen: their room, a countdown and their position. */
typedef struct {
    u8 pad0[0x2C];
    s16 unk2C;
    s16 unk2E;
    u8 pad30[0x44];
    u8 room[4];
    s32 wait[4];
    f32 x[4];
    f32 y[4];
    f32 z[4];
} FarPlayers;

extern MapData gMapData;
extern u8 D_00720770[];
extern u8 D_00720680[];
extern u8 *D_0023BFD0;
extern FarPlayers *gMapDefinition;
extern DrawObjFull gPlayers[];

extern u8 D_0048C00C[];
extern s8 D_0048BF88[];
extern s32 D_0023BFB4;
extern u8 *D_0023BFC0;
extern u8 D_0070D9B0[];
extern u8 D_0070DAB8[];
extern u8 D_0070DAC8[];
extern u8 D_0070DB58[];
extern u8 *D_00306610[];
extern u8 D_003065CD[];
extern s8 D_003065A7[];

s32 sprintf(char *dst, const char *fmt, ...);
s32 open_map_view(void *map);
s32 load_menu_icon_images(void);
void String_CopyInverted(s8 *src, s8 *dst);

s32 request_actor_voice_stream(void *who, s32 a, s32 b);
void draw_menu_backdrop(void);
void draw_menu_border(void);
void collect_unowned_flagged_item_positions(void);
extern u8 gOpenMenuPage[];

typedef struct {
    union {
        struct {
            u8 type;
            u8 id;
        };
        s16 head;
    };
    s16 x;
    s16 y;
    s16 z;
} PosPoolEntry;

extern PosPoolEntry gPositionRecords[];
void deactivate_first_position_record(s32 id);

/* Stores a position record in the 64-entry pool, reusing the slot of an active record with the same id, or the first
   free slot, or the last slot after shifting the others down. */
void store_position_record(PosPoolEntry *rec);
extern s8 D_00723F98[];
u8 *ItemSlot_GetInfo(u8 id, void *base);

extern u8 D_0048C026[];

s32 D_006FFCE0[8] = {
    425, 425, 324, 430, 408, 513, 514, 513,
};

u8 D_0070DAE0[16] = {
    0x25, 0x73, 0x69, 0x74, 0x6D, 0x73, 0x67, 0x25, 0x30, 0x33, 0x64, 0x2E, 0x64, 0x61, 0x74, 0,
};

u8 D_0070DAF0[24] = {
    0x25, 0x73, 0x69, 0x74, 0x6D, 0x73, 0x67, 0x25, 0x30, 0x33, 0x64, 0x65,
    0x2E, 0x64, 0x61, 0x74, 0,    0,    0,    0,    0,    0,    0,    0,
};

u8 D_0070DB30[64] = {
    0x64, 0x61, 0x74, 0x61, 0x5C, 0x72, 0x6F, 0x6D, 0x5C, 0x73, 0x63, 0x65, 0x6E, 0x65, 0x5C, 0x69,
    0x74, 0x65, 0x6D, 0x5F, 0x6D, 0x73, 0x67, 0x5C, 0x73, 0x70, 0x69, 0x74, 0x65, 0x6D, 0x2E, 0x64,
    0x61, 0x74, 0,    0,    0,    0,    0,    0,    0x25, 0x73, 0x73, 0x70, 0x69, 0x74, 0x65, 0x6D,
    0x2E, 0x64, 0x61, 0x74, 0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
};

/* Tells whether the map is loaded and has seen the given room.
   File 1 only. */
s32 test_room_seen(s32 unused, s32 room) {
    MapData *m = &gMapData;

#ifdef VERSION_F1_PAL
    /* SLES_515.89 has File 2's form. */
    if (gMapData.loaded == 0) {
        return 0;
    }
    return m->seen[room] != 0;
#else
    if (gMapData.loaded != 0 && m->seen[room] != 0) {
        return 1;
    }
    return 0;
#endif
}

/* Loads the map display's pictures and message table, with the map definition when which is 1 and the files screen's
   otherwise; -1 loads again whichever was loaded last.
   File 1 only. */
#ifdef VERSION_F1_PAL
/* SLES_515.89 has File 2's loader of the screens' data (start_screen_data_load), and this function is File 2's. */
s32 start_screen_data_load(s32 mode);

void load_item_message_files(s32 which) {
    if (D_0048BF88[0] == 0) {
        if (which != 1) {
            which = 0;
        }
        start_screen_data_load(which);
        if (which == 1) {
            gMapDefinition->unk2C = 0;
            gMapDefinition->unk2E = 0;
        }
    }
}
#else
void load_item_message_files(s32 which) {
    char name[0x100];
    char *p;
    u8 *buf;
    s32 n;

    if (D_0048BF88[0] == 0) {
        for (;;) {
            s32 a;

            switch (which) {
            case 0:
            case 2:
            case 3:
                D_0048C00C[1] = 0;
                break;
            case 1:
                D_0048C00C[0] = 0;
                break;
            case -1:
                a = D_0048C00C[0];
                if (a == 0 && D_0048C00C[1] == 0) {
                    which = 0;
                } else if (a != 0) {
                    which = 0;
                } else {
                    which = 1;
                }
                D_0048C00C[0] = 0;
                D_0048C00C[1] = 0;
                D_0048C00C[2] = 0;
                continue;
            }
            break;
        }
        if (which == 1) {
#ifdef VERSION_F1_US
            /* match: on the US discs this branch keeps the two in registers of its own */
            u8 *buf;
            char *p;

#endif
            if (gMapDefinition != NULL) {
                D_0023BFB4 = open_map_view(gMapDefinition);
            }
            gMapDefinition->unk2C = 0;
            gMapDefinition->unk2E = 0;
            if (D_0023BFB4 == 0) {
                D_0048C00C[1] = 0;
                return;
            }
            D_0023BFC0 = NULL;
            buf = D_00306610[0];
            D_0023BFC4 = NULL;
            if (D_003065CD[0] == 0) {
                sprintf(name, (char *)D_0070DAB8, D_0070D9B0);
            } else {
                sprintf(name, (char *)D_0070DAC8, D_0070D9B0);
            }
            p = name;
            n = gfx_decode_image_dispatch(p, buf, 1, 0);
            if (n != 0) {
                D_0023BFC0 = buf;
            }
            buf += n;
            if (D_003065A7[0] == 0) {
                if (D_003065CD[0] == 0) {
                    sprintf(name, (char *)D_0070DAE0, D_0070D9B0, gOptionsScenario[0]);
                } else {
                    sprintf(name, (char *)D_0070DAF0, D_0070D9B0, gOptionsScenario[0]);
                }
                n = gfx_decode_image_dispatch(p, buf, 1, 0);
                if (n != 0) {
                    D_0023BFC4 = buf;
                }
            } else {
                if (D_003065CD[0] == 0) {
                    sprintf(name, D_0070DB08, gOptionsScenario[0]);
                } else {
                    sprintf(name, D_0070DB18, gOptionsScenario[0]);
                }
                n = read_room_file(name, buf);
                if (n != 0) {
                    D_0023BFC4 = buf;
                }
            }
            buf += n;
            n = gfx_decode_image_dispatch((char *)D_0070DB30, buf, 1, 0);
            if (n != 0) {
                D_0023BFD0 = buf;
            }
            D_0048C00C[1] = 1;
            return;
        }
        if (D_0048C00C[0] != 0) {
            D_0023BFB4 = load_menu_icon_images();
            return;
        }
        D_0023BFC0 = NULL;
        buf = D_00306610[0];
        D_0023BFC4 = NULL;
        if (D_003065CD[0] == 0) {
            sprintf(name, (char *)D_0070DAB8, D_0070D9B0);
        } else {
            sprintf(name, (char *)D_0070DAC8, D_0070D9B0);
        }
        p = name;
        n = gfx_decode_image_dispatch(p, buf, 1, 0);
        if (n != 0) {
            D_0023BFC0 = buf;
        }
        buf += n;
        if (D_003065A7[0] == 0) {
            if (D_003065CD[0] == 0) {
                sprintf(name, (char *)D_0070DAE0, D_0070D9B0, gOptionsScenario[0]);
            } else {
                sprintf(name, (char *)D_0070DAF0, D_0070D9B0, gOptionsScenario[0]);
            }
            n = gfx_decode_image_dispatch(p, buf, 1, 0);
            if (n != 0) {
                D_0023BFC4 = buf;
            }
        } else {
            if (D_003065CD[0] == 0) {
                sprintf(name, D_0070DB08, gOptionsScenario[0]);
            } else {
                sprintf(name, D_0070DB18, gOptionsScenario[0]);
            }
            n = read_room_file(name, buf);
            if (n != 0) {
                D_0023BFC4 = buf;
            }
        }
        buf += n;
        sprintf(name, (char *)D_0070DB58, D_0070D9B0);
        n = gfx_decode_image_dispatch(p, buf, 1, 0);
        if (n != 0) {
            D_0023BFD0 = buf;
        }
        D_0023BFB4 = load_menu_icon_images();
    }
}
#endif

/* Returns the first string of entry n of the special items' message table, stored with every byte inverted, decoded
   into D_00720770; NULL when the table is not loaded.
   File 1 only. */
u8 *func_006AB9D0(s32 n) {
    if (D_0023BFD0 == NULL) {
        return NULL;
    }
    String_CopyInverted((s8 *)D_0023BFD0 + n * JP_WEST(0x108, 0x100) + 4, (s8 *)D_00720770);
    return D_00720770;
}

/* The same for the entry's second string (at 0x18), decoded into D_00720680.
   File 1 only. */
u8 *copy_special_item_description(s32 n) {
    if (D_0023BFD0 == NULL) {
        return NULL;
    }
    String_CopyInverted((s8 *)D_0023BFD0 + n * JP_WEST(0x108, 0x100) + JP_WEST(0x18, 0x2E), (s8 *)D_00720680);
    return D_00720680;
}

/* Starts the character's voice stream, picked by its kind.
   File 1 only. */
s32 Char_PlayVoiceStream(DrawObjFull *o) {
    return request_actor_voice_stream(o, 0, D_006FFCE0[o->character]);
}

/* Records another player's room, position and a 90-frame wait for the map display.
   File 1 only. */
void remember_far_player_position(s32 p) {
    DrawObjFull *o;

    if (p != gGamePlayerNo[0] && gMapDefinition != NULL) {
        o = &gPlayers[p];
        gMapDefinition->room[p] = o->room;
        gMapDefinition->x[p] = o->pos[0];
        gMapDefinition->y[p] = o->pos[1];
        gMapDefinition->z[p] = o->pos[2];
        gMapDefinition->wait[p] = 0x5A;
    }
}

extern u8 D_00720BD5[];
extern ItemSlot gRoomItems[];
void fill_item_cell_text(ItemSlot *item, InvCell *out);

/* Fills player n's item cells of the item screen from the player's pockets: the first four and, for a player in
   character 6 (Yoko) who is not us, the extra ones after them, up to the player's item count (unk3109[n]). The pockets
   come from the scene record instead when D_00720BD5[n] is 1. For our own player the 32 storage cells are filled as
   well. An empty pocket clears its cell.
   File 1 only. */
void func_006AE0F0(s32 n) {
    /* match: p declared first and storage assigned to cell before p's last read keep p in s0 and cell in s4 */
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
    /* match: SLES_515.89 needs this order of the locals, and one more pointer */
    DrawObjFull *p;
    s32 i;
    InvCell *cell;
    u8 *ids;
    u8 flag;
    u8 *more;
#else
    DrawObjFull *p;
    u8 *ids;
    s32 i;
    InvCell *cell;
    u8 flag;
#endif

    p = &gPlayers[n];
    cell = D_0023BFBC->items[n];
    flag = D_00720BD5[n];
    if (flag == 1) {
        ids = (u8 *)&D_0048AC10 + n * 8 + 0x11D2;
    } else {
        ids = p->items;
    }
    if (n != gGamePlayerNo[0] && p->character == 6 && flag != 1) {
        for (i = 0; i < 4; i++) {
            if (*ids != 0) {
                fill_item_cell_text(&gRoomItems[*ids], cell);
            } else {
                memset(cell, 0, sizeof(InvCell));
            }
            ids++;
            cell++;
        }
#ifdef VERSION_F1_PAL
        /* SLES_515.89 walks the extra pockets with a pointer of its own. */
        more = &p->extraItems[1];
        for (; i < D_0023BFBC->unk3109[n]; i++) {
            if (*more != 0) {
                fill_item_cell_text(&gRoomItems[*more], cell);
            } else {
                memset(cell, 0, sizeof(InvCell));
            }
            more++;
            cell++;
        }
        return;
#else
        ids = &p->extraItems[1];
        for (; i < D_0023BFBC->unk3109[n]; i++) {
            if (*ids != 0) {
                fill_item_cell_text(&gRoomItems[*ids], cell);
            } else {
                memset(cell, 0, sizeof(InvCell));
            }
            ids++;
            cell++;
        }
        return;
#endif
    }
    for (i = 0; i < D_0023BFBC->unk3109[n]; i++) {
        if (*ids != 0) {
            fill_item_cell_text(&gRoomItems[*ids], cell);
        } else {
            memset(cell, 0, sizeof(InvCell));
        }
        ids++;
        cell++;
    }
    if (n == gGamePlayerNo[0]) {
        cell = D_0023BFBC->storage;
        ids = p->extraItems;
        for (i = 0; i < 32; i++) {
            if (*ids != 0) {
                fill_item_cell_text(&gRoomItems[*ids], cell);
            } else {
                memset(cell, 0, sizeof(InvCell));
            }
            ids++;
            cell++;
        }
    }
}

/* Clears 0x174 bytes of an object and marks it as in use.
   File 1 only. */
void func_006AE3D0(u8 *o) {
    memset(o, 0, 0x174);
    FIELD(o, u8, 4) = 1;
#ifdef VERSION_F1_PAL
    FIELD(o, s16, 6) = -1;
#endif
}

/* Returns a counter minus one.
   File 1 only. */
s32 func_006AE410(void) {
    return gOpenMenuPage[0] - 1;
}

/* D_00720BE0 as func_006AE420 sees it: the menu page, the status menu's mode and the screen state D_0023BFBC points
   at (0x10 on). */
typedef struct {
    u8 page[4];
    u8 mode;                /* 0x4: 0 closed, 1 the items, 2 the map, 3 the files list, 4 and 5 the files */
    u8 pad5[0x10 - 5];
    u8 screen[MENU_AT(0x32BC) - 0x10]; /* 0x10: the UiScreen */
    f32 scale;              /* 0x32BC */
} StatusMenuView;

extern s16 D_0023BB98;
extern f32 D_00239D4C;
extern u8 D_00720BE0[];
extern u8 D_00720BE1[];
extern u8 D_00720BE2[];
extern u8 D_00720BE3[];
extern u8 D_00720BA4[];
extern u8 D_00723F9E[];
extern s32 D_00723EC4[];
extern u8 D_00389740[];
extern u8 D_0048BF7E[];
extern u8 D_0048BFC1[];
extern s16 D_0048BDE0[];
extern u8 D_0048C019[];
extern u8 D_0048C01C[];
extern u8 D_0048C01D[];
extern u8 D_0048C027[];
extern s8 D_0030659F[];
extern u8 gGamePlayerNo[];
extern u16 gOptionsScenario[];
void close_status_menu(void);
void clear_timed_messages(void);
void hide_virus_meter(void);
void reset_item_screen_marks(s32 reset);
void request_bank_zero_sound_event_four(void);
void reset_files_background_tint(void);
void register_menu_draw(void);
u8 count_found_files(void);
s32 open_file_by_number(s32 n);

#ifdef VERSION_F1_PAL
s32 scenario_silences_map_close(void);
#endif
/* Opens the status menu in `mode` (the low half of a; the high half is the file to show in mode 3) for `player`: 0
   the items, 1 the map (only in scenarios 1, 2, 0x1C, 0x23 and 0x29), 2 the next page, 3 a file, 4 the files, 5 the
   files again. Except in mode 4, it does nothing while the menu is closed for good or busy, and first clears the timed
   messages and hides the virus meter. File 2 has its own copy in status_menu_open_f2.c.
   File 1 only. */
void func_006AE420(s32 a, u8 player) {
    StatusMenuView *m;
    s32 file;
    DrawObjFull *o;
    s32 mode;
    s32 i;

    if (D_0023BB98 == 1) {
        return;
    }
    mode = a & 0xFFFF;
    file = (u32)(a & 0xFFFF0000) >> 16;
    o = &gPlayers[gGamePlayerNo[0]];
    m = (StatusMenuView *)D_00720BE0;
    if (mode != 4) {
        if (m->mode == 2 && mode == 0) {
            close_status_menu();
        }
        if (D_0048C01C[0] == 0 || (D_0048C019[0] & 1) || D_0048C01D[0] != 0) {
            return;
        }
        if (m->mode != 0) {
            return;
        }
        clear_timed_messages();
        D_00723EC4[0] = gOptionsScenario[0] * 100 + 10000;
        hide_virus_meter();
    }
    switch (mode) {
    case 0:
        if (FIELD(o, u8, 0x54F) == 9) {
            for (i = 0; i < 4; i++) {
                if (FIELD((u8 *)o + i, u8, CHR(0xC84)) == 0) {
                    D_00389740[0] = i;
                    break;
                }
            }
            if (i == 4) {
                D_00389740[0] = 0;
            }
        }
        load_item_message_files(mode);
        D_00720BE3[0] = 0;
        D_00720BE2[0] = 0;
        D_00720BE1[0] = 0;
        D_00720BE0[0] = 0;
        D_00723F9E[0] = 0;
        D_0023BFBC->unk0[0] = 0;
        D_0023BFBC->sel = player;
        D_0023BFBC->unk3073 = 0;
        Menu_LoadPlayerItems((UiScreen *)m->screen, D_0023BFBC->sel, 1);
        reset_item_screen_marks(0);
        m->mode = 1;
        show_virus_meter();
        request_bank_zero_sound_event_four();
        reset_files_background_tint();
        break;
    case 1:
        if (disabled_feature_query_zero(0x5A)) {
            D_0048BFC1[0] = 1;
            D_0048BDE0[0] = 0x1F;
        }
        D_0023BFBC->sel = player;
        func_006AE3D0((u8 *)gMapDefinition);
        load_item_message_files(mode);
        m->mode = 2;
        FIELD(gMapDefinition, f32, 0x6C) = 1.0f;
#ifdef VERSION_F1_PAL
        /* SLES_515.89 has the test in a function of its own (regional/menus/screen_data_pal.c). */
        if (scenario_silences_map_close() != 0) {
            close_status_menu();
            return;
        }
#else
        if (gOptionsScenario[0] != 1 && gOptionsScenario[0] != 2 && gOptionsScenario[0] != 0x1C &&
            gOptionsScenario[0] != 0x29 && gOptionsScenario[0] != 0x23) {
            close_status_menu();
            return;
        }
#endif
        request_bank_zero_sound_event_four();
        break;
    case 2:
        load_item_message_files(0);
        m->mode = 3;
        FIELD(D_0023BFBC, s16, 8) = 0x96;
        register_menu_draw();
        break;
    case 3:
        load_item_message_files(mode);
        D_00720BE3[0] = 0;
        D_00720BE0[0] = 3;
        D_00723F9E[0] = 2;
        D_00720BE2[0] = 0;
        D_00720BE1[0] = 0;
        D_0023BFBC->unk0[0] = 0;
        D_0023BFBC->sel = player;
        D_0023BFBC->unk3073 = 0;
        m->mode = 1;
        reset_files_background_tint();
        D_00720BA4[0] = 1;
        D_0023BFBC->unk3074[0] = 0;
        D_0023BFBC->unk3074[1] = 0;
        D_0023BFBC->unk3074[2] = 0;
        FIELD(D_0023BFBC, s16, MENU_AT(0x307A)) = count_found_files();
        FIELD(D_0023BFBC, s16, MENU_AT(0x307C)) = 0;
        FIELD(D_0023BFBC, u8, MENU_AT(0x307F)) = 0;
        if (open_file_by_number(file) == 0) {
            close_status_menu();
            return;
        }
        request_bank_zero_sound_event_four();
        register_menu_draw();
        D_0048BF7E[0] = 1;
        break;
    case 4:
        if (m->mode == 5 || m->mode == 4) {
            return;
        }
        clear_timed_messages();
        load_item_message_files(0);
        D_00720BE3[0] = 0;
        D_0048BF7E[0] = 1;
        D_00720BE2[0] = 0;
        D_00720BE1[0] = 0;
        D_00720BE0[0] = 0;
        if (D_0048C027[0] == 1) {
            m->mode = 5;
        } else {
            m->mode = 4;
        }
        request_bank_zero_sound_event_four();
        break;
    case 5:
        load_item_message_files(0);
        D_00720BE3[0] = 0;
        D_00720BE2[0] = 0;
        D_00720BE1[0] = 0;
        D_00720BE0[0] = 0;
        m->mode = 5;
        register_menu_draw();
        break;
    }
    if (D_0030659F[0] == 0) {
        m->scale = 1.0f;
    } else {
        m->scale = D_00239D4C;
    }
}
/* Stores in D_00723F98 the byte at offset 0x10 of the item info for an inventory slot (0 when the slot is empty);
   base == NULL selects the current inventory's slot, else a slot at +0x1D38 of the global base.
   File 1 only. */
s32 func_006AEE70(s32 idx, u8 *base) {
    InvCell *slot;
    s32 v;

    if (base == NULL) {
        base = (u8 *)D_0023BFBC;
        slot = &D_0023BFBC->items[D_0023BFBC->sel][idx];
    } else {
        slot = &D_0023BFBC->storage[idx];
    }
    if (slot->present == 0) {
        v = 0;
    } else {
        v = (s8)ItemSlot_GetInfo(slot->id, base)[0x10];
    }
    D_00723F98[0] = v;
    return v;
}

/* Decides from the mode flags and the content id whether an inventory entry's detail is shown: the low ids and a few
   special ones follow the flags, some id ranges are shown unless a global bit is set, and the ids around 0x136 and
   0x199 are always shown.
   File 1 only. */
s32 item_shows_count(s32 flags, s32 id) {
    if (!(D_0048C026[0] & 1)) {
        if (((flags & 1) && (id < 0x64 || (u32)(id - 0x190) <= 1)) || (flags & 0xC02)) {
            return 1;
        }
        if (id >= 0x9C && id < 0xA0) {
            return 1;
        }
        if (id == 0x72) {
            return 1;
        }
        if (id == 0x198) {
            return 1;
        }
    }
    if (id >= 0x199 && id < 0x19B) {
        return 1;
    }
    if ((u32)(id - 0x136) <= 1 || (id >= 0x13A && id < 0x13E)) {
        return 1;
    }
    return 0;
}

/* Draws the interface background and its four 16-pixel border rectangles.
   File 1 only. */
void draw_menu_backdrop_and_border(void) {
    draw_menu_backdrop();
    draw_menu_border();
}

/* (empty)
   File 1 only. */
void empty_context_callback(void) {
}
/* Puts a position record into the table of 64 position records: a type 5 record is stored as type 4, a used slot with
   the same id is replaced, and when the table is full the oldest record is dropped to make room.
   File 1 only. */
void store_position_record(PosPoolEntry *rec) {
    PosPoolEntry *e;
    s32 i;
    PosPoolEntry *src;
    s32 n;

    if (rec->type == 5) {
        rec->type = 4;
    }
    for (i = 0, e = gPositionRecords; i < 64; i++, e++) {
        if (e->type & 0x80) {
            if (e->id == rec->id) {
                /* match: == 4 with else return leaves the delay slot of the type-5 test above unfilled */
                if ((e->type & 0x7F) == 4) {
                    deactivate_first_position_record(e->id);
                    break;
                } else {
                    return;
                }
            }
        } else {
            break;
        }
    }
    if (i >= 0x40) {
        e = gPositionRecords;
        src = &gPositionRecords[1];
        for (n = 0; n < 63; n++) {
            *e = *src;
            src++;
            e++;
        }
    }
    *e = *rec;
    e->type = (e->type & 0x7F) | 0x80;
}

/* Calls collect_unowned_flagged_item_positions.
   File 1 only. */
void collect_item_positions(void) {
    collect_unowned_flagged_item_positions();
}
