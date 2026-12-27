// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | menus > inventory map and files > map_doors_draw.c */
/* GAME.BIN: draws the doors of a floor of the map. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "object.h"
#include "game.h"
#include "gamedecl.h"
#include "vu0.h"
#include "map_floor_draw.h"
#include "map_doors_draw.h"
#include "world_state.h"

extern u8 D_003065D5[], D_003137F5[];

/* Draws the doors of the rooms seen on floor `floor` of the map, whose corner is at (x, y), its size times `scale`
   (`size` is not used).
   Both games. */
/* match: the gotos (draw, flat, next) join the paths of a door where the game joins them. */
void Map_DrawDoors(s32 floor, s32 x, s32 y, f32 size, f32 scale) {
    s32 count;
    Rect2D rect;
    Vec3 a;
    Vec3 b;
    Vec3 c;
    Vec3 d;
    s32 px;
    s32 py;
    u8 drawn[128];
    FlatTri2D tri;
    s32 j;
    MapFloor *f;
    MapPart *part;
    s32 nparts;
    MapState *map = &gMapScreen;
    s32 k;
    MapRoom *room;
    u16 open;
    u16 known;
    s32 turn;
    u8 kind;
    MapDoor *door;
    s32 i;
    f32 w;
    f32 h;
    f32 unit;
    f32 l;
    f32 t;
    f32 angle;

    if (D_00720AB8[0] != 0 && *(u8 *)VER_LABEL(D_003065D5, D_003137F5) == 1) {
        flSetRenderState(0x6C, 0);
        f = map->floors;
        f += floor;
        part = (MapPart *)MAP_FILE_AT(f->parts);
        nparts = f->nparts;
        for (i = 127; i >= 0; i--) {
            drawn[i] = 0xFF;
        }
        for (i = 0; i < nparts; part++, i++) {
#if !defined(VERSION_F2) && !defined(VERSION_F1_PAL)
            if (part->room == 0) {
                continue;
            }
#endif
            room = map->rooms + part->room;
            if (!test_room_seen(part->roomKey, room->id)) {
                continue;
            }
            /* match: gRoomState, through the block it is in, whose address the original takes */
            open = D_0048AC10.rooms[room->id][0];
            known = D_0048AC10.rooms[room->id][1];
            door = get_or_mark_marker_group(part->roomKey, &count);
            for (j = 0; j < count; door++, j++) {
                if (door->x == -1 && door->y == -1) {
                    goto next;
                }
                for (k = 0; k < 128; k++) {
                    if (drawn[k] == 0xFF) {
                        drawn[k] = door->id;
                        goto draw;
                    }
                    if (room->id != gOptions.room && drawn[k] == door->id) {
                        goto next;
                    }
                }
                goto next;
            draw:
                kind = (door->kind & 0xF0) >> 4;
                switch (kind) {
                case 2:
                case 3:
#ifndef VERSION_F2
                case 5:
#endif
                case 6:
                case 7:
                    if (known & 1) {
                        if (kind == 7) {
                            kind = 0;
                            goto flat;
                        }
                        if (open & 1) {
                            tri.color = 0xFFFF0000;
                        } else {
                            tri.color = 0xFF0000FF;
                        }
                    } else {
                        if (kind == 7) {
                            goto next;
                        }
                        tri.color = 0xFFFFFF00;
                    }
                    unit = f->size / 6.0f;
                    w = 8.0f * scale * unit;
                    h = 3.0f * scale * unit;
                    if (w < 2.0f) {
                        w = 2.0f;
                    }
                    if (h < 1.0f) {
                        h = 1.0f;
                    }
                    px = (s16)(0.8f * ((door->x + 1) * scale));
                    py = (s16)((door->y - 1) * scale);
                    l = -(w / 2.0f);
                    a.x = l;
                    t = -(h / 2.0f);
                    a.y = t;
                    a.z = 0.0f;
                    b.x = a.x + w;
                    b.y = t;
                    b.z = 0.0f;
                    c.x = l;
                    c.y = a.y + h;
                    c.z = 0.0f;
                    d.x = a.x + w;
                    d.y = a.y + h;
                    d.z = 0.0f;
                    switch (kind) {
                    case 2:
                        turn = 0x2000;
                        break;
                    case 3:
                        turn = 0xE000;
                        break;
                    case 5:
                        turn = 0x1000;
                        break;
                    case 6:
                        turn = 0xF000;
                        break;
                    }
                    angle = 6.2831855f * (u32)(u16)turn / 65536.0f;
                    flvecRotZ((f32 *)&a, angle);
                    flvecRotZ((f32 *)&b, angle);
                    flvecRotZ((f32 *)&c, angle);
                    flvecRotZ((f32 *)&d, angle);
                    tri.x0 = (s16)(0.8f * x) + ((s16)a.x + px);
                    tri.y0 = (s16)y + ((s16)a.y + py);
                    tri.x1 = (s16)(0.8f * x) + ((s16)b.x + px);
                    tri.y1 = (s16)y + ((s16)b.y + py);
                    tri.x2 = (s16)(0.8f * x) + ((s16)c.x + px);
                    tri.y2 = (s16)y + ((s16)c.y + py);
                    if (tri.x1 >= 0 && tri.x0 < 640 && tri.y1 >= 0 && tri.y0 < 448) {
                        emit_flat_screen_triangle(&tri);
                        tri.x0 = (s16)(0.8f * x) + ((s16)b.x + px);
                        tri.y0 = (s16)y + ((s16)b.y + py);
                        tri.x1 = (s16)(0.8f * x) + ((s16)c.x + px);
                        tri.y1 = (s16)y + ((s16)c.y + py);
                        tri.x2 = (s16)(0.8f * x) + ((s16)d.x + px);
                        tri.y2 = (s16)y + ((s16)d.y + py);
                        if (tri.x1 >= 0 && tri.x0 < 640 && tri.y1 >= 0 && tri.y0 < 448) {
                            emit_flat_screen_triangle(&tri);
                        }
                    }
                    goto next;
#ifdef VERSION_F2
                case 5:
                    unit = f->size / 6.0f;
                    px = (s16)((door->x + 1) * scale);
                    py = (s16)((door->y - 1) * scale);
                    w = 3.0f * scale * unit;
                    h = 22.0f * scale * unit;
                    break;
#endif
                default:
                    if (door->kind & 0x10) {
                        unit = f->size / 6.0f;
                        px = (s16)((door->x + 1) * scale);
                        py = (s16)((door->y - 1) * scale);
                        w = 3.0f * scale * unit;
                        h = 7.0f * scale * unit;
                    } else {
                    flat:
                        if (kind == 4) {
                            unit = f->size / 6.0f;
                            w = 16.0f * scale * unit;
                        } else {
                            unit = f->size / 6.0f;
                            w = 8.0f * scale * unit;
                        }
                        h = 3.0f * scale * unit;
                        px = (s16)(door->x * scale);
                        py = (s16)(door->y * scale);
                    }
                    break;
                }
                if (w < 2.0f) {
                    w = 2.0f;
                }
                if (h < 1.0f) {
                    h = 1.0f;
                }
                rect.x0 = px + (s16)x;
                rect.y0 = py + (s16)y;
                rect.x1 = rect.x0 + (s16)w;
                rect.y1 = rect.y0 + (s16)h;
                if (rect.x1 >= 0 && rect.x0 < 640 && rect.y1 >= 0 && rect.y0 < 448) {
                    if (known & 1) {
                        if (open & 1) {
                            rect.color = 0xFFFF0000;
                        } else {
                            rect.color = 0xFF0000FF;
                        }
                    } else {
                        rect.color = 0xFFFFFF00;
                    }
                    Sprite2D_DrawRectScreen(&rect);
                }
            next:
                open >>= 1;
                known >>= 1;
            }
        }
        flSetRenderState(0x6C, 1);
    }
}
