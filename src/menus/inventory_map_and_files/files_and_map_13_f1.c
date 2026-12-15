/* FILE 1 ONLY | menus > inventory map and files > files_and_map_13_f1.c */
/* The file, map, message and inventory screens. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "gamedecl.h"
#include "ver.h"
#include "item.h"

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

extern MapData D_00720990;
extern u8 D_00720770[];
extern u8 D_00720680[];
extern u8 *D_0023BFD0;
extern FarPlayers *D_0023BFB8;
extern DrawObjFull D_00476DD0[];

extern u8 D_0048C00C[];
extern s8 D_0048BF88[];
extern s32 D_0023BFB4;
extern u8 *D_0023BFC0;
extern u8 D_0070D9B0[];
extern u8 D_0070DAB8[];
extern u8 D_0070DAC8[];
extern u8 D_0070DAE0[];
extern u8 D_0070DAF0[];
extern u8 D_0070DB08[];
extern u8 D_0070DB18[];
extern u8 D_0070DB30[];
extern u8 D_0070DB58[];
extern u8 *D_00306610[];
extern u8 D_003065CD[];
extern s8 D_003065A7[];

s32 sprintf(char *dst, const char *fmt, ...);
s32 load_map_definition_bind_relative(void *map);
s32 func_006A5BA0(void);
void func_006AB960(s8 *src, s8 *dst);

s32 request_actor_voice_stream(void *who, s32 a, s32 b);
void func_006B9390(void);
void draw_four_sixteen_pixel_ui_border_rectangles_candidate(void);
extern s32 D_006FFCE0[];
void collect_unowned_flagged_item_positions(void);
extern u8 D_00720BE4[];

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

extern PosPoolEntry D_00724030[];
void deactivate_first_position_record(s32 id);

/* Stores a position record in the 64-entry pool, reusing the slot of an active record with the same id, or the first
   free slot, or the last slot after shifting the others down. */
void insert_or_replace_bounded_position_record_by_byte_id_candidate(PosPoolEntry *rec);
extern s8 D_00723F98[];
u8 *ItemSlot_GetInfo(u8 id, void *base);

extern u8 D_0048C026[];

/* Tells whether the map is loaded and has seen the given room. */
s32 test_map_room_admission_byte(s32 unused, s32 room) {
    MapData *m = &D_00720990;

    if (D_00720990.loaded != 0 && m->seen[room] != 0) {
        return 1;
    }
    return 0;
}

/* Loads the map display's pictures and message table, with the map definition when which is 1 and the files screen's
   otherwise; -1 loads again whichever was loaded last. */
void func_006AB4E0(s32 which) {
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
            if (D_0023BFB8 != NULL) {
                D_0023BFB4 = load_map_definition_bind_relative(D_0023BFB8);
            }
            D_0023BFB8->unk2C = 0;
            D_0023BFB8->unk2E = 0;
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
                    sprintf(name, (char *)D_0070DAE0, D_0070D9B0, D_003065AA[0]);
                } else {
                    sprintf(name, (char *)D_0070DAF0, D_0070D9B0, D_003065AA[0]);
                }
                n = gfx_decode_image_dispatch(p, buf, 1, 0);
                if (n != 0) {
                    D_0023BFC4 = buf;
                }
            } else {
                if (D_003065CD[0] == 0) {
                    sprintf(name, (char *)D_0070DB08, D_003065AA[0]);
                } else {
                    sprintf(name, (char *)D_0070DB18, D_003065AA[0]);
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
            D_0023BFB4 = func_006A5BA0();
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
                sprintf(name, (char *)D_0070DAE0, D_0070D9B0, D_003065AA[0]);
            } else {
                sprintf(name, (char *)D_0070DAF0, D_0070D9B0, D_003065AA[0]);
            }
            n = gfx_decode_image_dispatch(p, buf, 1, 0);
            if (n != 0) {
                D_0023BFC4 = buf;
            }
        } else {
            if (D_003065CD[0] == 0) {
                sprintf(name, (char *)D_0070DB08, D_003065AA[0]);
            } else {
                sprintf(name, (char *)D_0070DB18, D_003065AA[0]);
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
        D_0023BFB4 = func_006A5BA0();
    }
}

/* Returns the first string of entry n of the special items' message table, stored with every byte inverted, decoded
   into D_00720770; NULL when the table is not loaded. */
u8 *func_006AB9D0(s32 n) {
    if (D_0023BFD0 == NULL) {
        return NULL;
    }
    func_006AB960((s8 *)D_0023BFD0 + n * 0x108 + 4, (s8 *)D_00720770);
    return D_00720770;
}

/* The same for the entry's second string (at 0x18), decoded into D_00720680. */
u8 *func_006ABA20(s32 n) {
    if (D_0023BFD0 == NULL) {
        return NULL;
    }
    func_006AB960((s8 *)D_0023BFD0 + n * 0x108 + 0x18, (s8 *)D_00720680);
    return D_00720680;
}

/* Starts the character's voice stream, picked by its kind. */
s32 configure_actor_ui_text(DrawObjFull *o) {
    return request_actor_voice_stream(o, 0, D_006FFCE0[o->unkB98]);
}

/* Records another player's room, position and a 90-frame wait for the map display. */
void func_006AD4C0(s32 p) {
    DrawObjFull *o;

    if (p != D_0048BF7D[0] && D_0023BFB8 != NULL) {
        o = &D_00476DD0[p];
        D_0023BFB8->room[p] = o->unk1E2;
        D_0023BFB8->x[p] = o->unk38[0];
        D_0023BFB8->y[p] = o->unk38[1];
        D_0023BFB8->z[p] = o->unk38[2];
        D_0023BFB8->wait[p] = 0x5A;
    }
}

/* Clears 0x174 bytes of an object and marks it as in use. */
void func_006AE3D0(u8 *o) {
    memset(o, 0, 0x174);
    FIELD(o, u8, 4) = 1;
}

/* Returns a counter minus one. */
s32 func_006AE410(void) {
    return D_00720BE4[0] - 1;
}

/* Stores in D_00723F98 the byte at offset 0x10 of the item info for an inventory slot (0 when the slot is empty);
   base == NULL selects the current inventory's slot, else a slot at +0x1D38 of the global base. */
s32 func_006AEE70(s32 idx, u8 *base) {
    u8 *slot;
    s32 v;

    if (base == NULL) {
        base = D_0023BFBC;
        slot = base + base[5] * 0x720 + idx * 0x98 + 0x20;
    } else {
        slot = D_0023BFBC + idx * 0x98 + 0x1D38;
    }
    if (slot[0] == 0) {
        v = 0;
    } else {
        v = (s8)ItemSlot_GetInfo(slot[1], base)[0x10];
    }
    D_00723F98[0] = v;
    return v;
}

/* Decides from the mode flags and the content id whether an inventory entry's detail is shown: the low ids and a few
   special ones follow the flags, some id ranges are shown unless a global bit is set, and the ids around 0x136 and
   0x199 are always shown. */
s32 test_item_detail_shown(s32 flags, s32 id) {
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

/* Draws the interface background and its four 16-pixel border rectangles. */
void draw_ui_background_then_fixed_border_candidate(void) {
    func_006B9390();
    draw_four_sixteen_pixel_ui_border_rectangles_candidate();
}

/* (empty) */
void scene_context_noop_entry_6ec9f0(void) {
}
#ifdef NON_MATCHING /* 1 word: the original leaves a nop in the delay slot of the type-5 test; ours fills it */

void insert_or_replace_bounded_position_record_by_byte_id_candidate(PosPoolEntry *rec) {
    PosPoolEntry *e;
    s32 i;
    PosPoolEntry *src;
    s32 n;

    if (rec->type == 5) {
        rec->type = 4;
    }
    for (i = 0, e = D_00724030; i < 64; i++, e++) {
        if (e->type & 0x80) {
            if (e->id == rec->id) {
                if ((e->type & 0x7F) != 4) {
                    return;
                }
                deactivate_first_position_record(e->id);
                break;
            }
        } else {
            break;
        }
    }
    if (i >= 0x40) {
        e = D_00724030;
        src = &D_00724030[1];
        for (n = 0; n < 63; n++) {
            *e = *src;
            src++;
            e++;
        }
    }
    *e = *rec;
    e->type = (e->type & 0x7F) | 0x80;
}
#endif

/* Calls collect_unowned_flagged_item_positions. */
void collect_world_resource_positions_adapter(void) {
    collect_unowned_flagged_item_positions();
}
