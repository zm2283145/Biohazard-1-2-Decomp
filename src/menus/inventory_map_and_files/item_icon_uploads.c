// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | menus > inventory map and files > item_icon_uploads.c */
/* GAME.BIN: the item message window's icon upload loop and the drawing of a floor of the map, with the file-local
   functions they share above them (the screen offset setter, two packet setting stubs and the icon pixel address). The
   callers keep arguments in a and t registers across the stub calls only because the stubs are static and defined
   above. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "object.h"
#include "game.h"
#include "gamedecl.h"
#include "map_floor_draw.h"
#include "menus_inventory_map_and_files_decls.h"

extern u8 D_003065D5[];
extern u8 D_003137F5[];
void *append_item_icon_sprite();

/* flAdjustScreen: Capcom's low-level library, adjust screen.
   Sets the screen position adjustment.
   Both games. */
// src: MH2 0x00186D10
static void flAdjustScreen(s32 x, s32 y) {
    gSysDispAdjX[0] = x;
    gSysDispAdjY[0] = y;
}

/* Sets the palette choice for item message packets.
   Both games. */
static void set_item_icon_palette(s32 v) {
    D_00720B04[0] = v;
}

/* Sets the colour word for item message packets.
   Both games. */
static void set_item_icon_color(s32 v) {
    D_00720B08[0] = v;
}

/* Returns the address of row y of a texture's pixels.
   Both games. */
static u8 *get_item_icon_row(MapState *tex, s32 y) {
    return tex->pixels + tex->stride * y;
}

/* Adds the packets for a run of item icons to the item message, one after the other.
   Both games. */
void append_consecutive_item_icon_uploads(s32 first, s32 palette, s32 count, s32 adjX, s32 adjY, s32 flag) {
    s32 i;
    MapState *m = &gMapScreen;
    u8 *cur;
    u8 *p;
    u8 *src;

    if (D_00720AB8[0] != 0 && *(u8 *)VER_LABEL(D_003065D5, D_003137F5) == 1) {
        set_item_icon_palette(palette);
        flAdjustScreen(adjX, adjY);
        if (flag == 1) {
            set_item_icon_color(0x80808080);
        } else {
            set_item_icon_color(0x40808080);
        }
        for (i = 0; i < count; i++) {
            cur = m->cursor;
            src = get_item_icon_row(m, first);
            p = append_item_icon_sprite(m, cur, src, 0);
            first++;
            m->npackets++;
            m->spriteX += m->spriteW;
            m->cursor = p;
        }
    }
}

/* Whether the scenario's rooms are on the map.
   Both games. */
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
#define HAS_ROOM_MAPS (scenario_silences_map_close() == 0)
#else
#define HAS_ROOM_MAPS \
    (gOptions.scenario == 0x1C || gOptions.scenario == 0x29 || (u32)gOptions.scenario <= 2 || gOptions.scenario == 0x23)
#endif

/* Draws floor `floor` of the map at (x, y), its rooms' sizes times `scale` (`size` is not used): the rooms seen, the
   one we are in lit, and the others when the level is shown. Leaves in gMapDefinition the names of the floor and of
   the room in the middle of the screen, the edges of what was drawn, and which marks, position records and other
   players are in the rooms drawn.
   Both games. */
s32 Map_DrawFloor(s32 floor, s32 x, s32 y, f32 size, f32 scale) {
    MapState *map = &gMapScreen;
    s32 nparts;
    MapPart *part;
    MapRoom *room;
    PositionRecord *rec;
    u8 *found;
    MapFloor *f;
    u8 *next;
    s8 *to;
    s32 top;
    s32 i;
    s32 k;
    s32 n;
    s32 shown;
    s32 drawn;
    s32 j;
    s32 left;
    s8 *in;
    s8 *out;
    s32 right;
    s32 bottom;

    gMapDefinition->areaName[0] = 0;
    gMapDefinition->roomName[0] = 0;
    gMapDefinition->right = 0;
    gMapDefinition->left = 0;
    gMapDefinition->bottom = 0;
    gMapDefinition->top = 0;
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
    gMapDefinition->room = -1;
#endif
    for (i = 0; i < 64; i++) {
        gMapDefinition->records[i] = 0xFF;
    }
    for (i = 0; i < 4; i++) {
        gMapDefinition->playerAt[i] = 0xFF;
    }
    if (map->pixels == NULL) {
        return 0;
    }
    if (gOptions.unk45 != 1) {
        return 0;
    }
    if (gMapDefinition != NULL) {
        for (k = 0; k < 4; k++) {
            if (gMapDefinition->markTime[k] != 0) {
                gMapDefinition->markTime[k]--;
                if (gMapDefinition->markTime[k] == 0) {
                    gMapDefinition->markRoom[k] = 0;
                }
            }
            gMapDefinition->markShown[k] = 0;
        }
    }
    f = map->floors;
    f += floor;
    shown = Map_IsLevelShown(f->level);
    part = (MapPart *)MAP_FILE_AT(f->parts);
    drawn = 0;
    nparts = f->nparts;
    set_item_icon_color(0x80808080);
    for (j = 0; j < nparts; part++, j++) {
        if (HAS_ROOM_MAPS) {
            room = map->rooms + part->room;
            if (room->id != 0) {
                if (VER(1, f->level != 0xFF) && !test_room_seen(part->roomKey, room->id)) {
                    if (!shown) {
                        continue;
                    }
                    set_item_icon_palette(0);
                } else if (gOptions.room == room->id) {
                    set_item_icon_palette(2);
                } else {
                    set_item_icon_palette(1);
                }
                if (gMapDefinition != NULL) {
                    for (i = 0; i < 4; i++) {
                        if (room->id == gMapDefinition->markRoom[i] && gMapDefinition->markTime[i] != 0) {
                            gMapDefinition->markShown[i] = 1;
                        }
                    }
                }
            } else {
                if (!shown || room->w == 0 || room->h == 0) {
                    continue;
                }
                set_item_icon_palette(0);
            }
        } else {
            set_item_icon_palette(0);
        }
        drawn++;
        room = map->rooms + part->room;
#ifdef VERSION_F2
        if (f->level == 0xFF) {
            left = f->x;
            top = f->y;
        } else
#endif
        {
            left = x + (s32)(part->x * scale);
            top = y + (s32)(part->y * scale);
        }
        flAdjustScreen(left, top);
        map->u = room->u + room->page % 4 * 256;
        map->v = (u32)room->v + (s32)((u32)room->page >> 2 << 8);
        map->uw = room->w;
        map->vh = room->h;
        map->spriteW = room->w * scale;
        map->spriteH = room->h * scale;
        if (drawn == 1) {
            gMapDefinition->left = part->x;
            gMapDefinition->top = part->y;
            gMapDefinition->right = part->x + room->w;
            gMapDefinition->bottom = part->y + room->h;
        } else {
            if (part->x < gMapDefinition->left) {
                gMapDefinition->left = part->x;
            }
            if (part->y < gMapDefinition->top) {
                gMapDefinition->top = part->y;
            }
            if (gMapDefinition->right < part->x + room->w) {
                gMapDefinition->right = part->x + room->w;
            }
            if (gMapDefinition->bottom < part->y + room->h) {
                gMapDefinition->bottom = part->y + room->h;
            }
        }
        right = left + map->spriteW;
        if (right < 0 || left >= 640) {
            continue;
        }
        bottom = top + map->spriteH;
        if (bottom < 0 || top >= 448) {
            continue;
        }
        if (room->id != 0 && left <= 320 && right >= 320 && top <= 224 && bottom >= 224) {
            s32 c;
            s32 len;
            s8 *src;
            s8 *dst;

#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
            gMapDefinition->room = room->id;
#endif
            if (gOptions.unk3D == 0) {
                src = room->nameJp;
                len = 0x20;
            } else {
                src = room->name;
                len = 0x30;
            }
            dst = gMapDefinition->roomName;
            for (c = 0; c < len; c++) {
                if (*src == 0) {
                    break;
                }
                *dst++ = *src++ ^ 0xFF;
            }
            *dst = 0;
            to = strchr(gMapDefinition->roomName, '\n');
            if (to != NULL) {
                *to = ' ';
            }
        }
        rec = gPositionRecords;
        found = gMapDefinition->records;
        for (i = 0; i < 64; i++, found++) {
            if (*found == 0xFF) {
                break;
            }
        }
        for (i = 0; i < 64; i++, rec++) {
            if ((rec->flags & 0x80) && (u16)rec->a == room->id) {
                *found++ = i;
            }
        }
        for (i = 0; i < 4; i++) {
            if (i != gGame.playerNo) {
                if ((gPlayers[i].status & VER(0x4A0, 0x70)) && room->id == gPlayers[i].room &&
                    gMapDefinition->playerAt[i] == 0xFF) {
                    gMapDefinition->playerAt[i] = 1;
                } else if ((gPlayers[i].status & VER(0x18, 8)) && room->id == gPlayers[i].room &&
                           gMapDefinition->playerAt[i] == 0xFF) {
                    gMapDefinition->playerAt[i] = 2;
                }
            }
        }
        next = append_map_tile_sprite_packet_from_cached_uv_and_draw_state_candidate(map, map->cursor);
        map->npackets++;
        map->cursor = next;
    }
    next = map->cursor;
    map->npackets++;
    map->cursor = next;
    set_item_icon_palette(0);
    in = f->area;
    out = gMapDefinition->areaName;
    n = strlen(in);
    for (i = 0; i < n; i++) {
        *out++ = *in++ ^ 0xFF;
    }
    *out = 0;
    in = f->name;
    out = gMapDefinition->floorName;
    n = strlen(in);
    for (i = 0; i < n; i++) {
        *out++ = *in++ ^ 0xFF;
    }
    *out = 0;
    return 0;
}
