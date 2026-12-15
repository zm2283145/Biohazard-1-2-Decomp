/* BOTH GAMES | menus > inventory map and files > files_and_map_6.c */
/* GAME.BIN: the map screen's view of one map: its scale and origin, and a player's place on it. */

#include "common.h"
#include "object.h"
#include "game.h"

/* A map's entry (0x5C bytes). Left and top are -1, with unk4C, for a map that is not placed in the world. */
typedef struct {
    u8 unk0[0x40];
    u8 unk40;           /* 0x40 */
    u8 unk41[2];
    u8 unk43;           /* 0x43 */
    u8 unk44[4];
    s16 size;           /* 0x48 */
    s16 left;           /* 0x4A */
    s16 unk4C;
    s16 top;            /* 0x4E */
    u8 unk50[0xC];
} MapDef;

typedef struct {
    u8 unk0[0x78];
    MapDef *defs;       /* 0x78 */
} MapData;

typedef struct {
    u8 unk0[0x14];
    u8 map;             /* 0x14 */
    u8 unk15;
    s16 centreX;        /* 0x16 */
    s16 centreY;        /* 0x18 */
    u8 unk1A[2];
    f32 size;           /* 0x1C */
    f32 scale;          /* 0x20 */
    s16 originX;        /* 0x24 */
    s16 originY;        /* 0x26 */
    s16 unk28;
    s16 unk2A;
    u8 unk2C[0x3C];
#ifdef VERSION_F2
    s16 unk68;          /* 0x68 */
    s16 unk6A;          /* 0x6A */
#else
    s32 unk68;          /* 0x68 */
#endif
} MapView;

extern MapData D_00720AA0;
extern MapDef *D_00720B18[];       /* D_00720AA0.defs */
extern DrawObjFull D_00476DD0[];
f32 read_selected_map_view_float_scale(s32 map);

#ifdef VERSION_F2
#define initialize_map_view_scale_origin_and_player_center_candidate func_006B6490
#endif

/* Sets the view's scale from its map and centres it on our player. */
void initialize_map_view_scale_origin_and_player_center_candidate(MapView *view) {
    MapDef *def;
    MapData *map = &D_00720AA0;

    if (D_00720AA0.defs != NULL) {
        def = map->defs;
        def += view->map;
        view->scale = read_selected_map_view_float_scale(view->map);
        view->size = def->size;
        if (def->left == -1 && def->unk4C == -1 && def->top == -1) {
            view->originX = 0;
            view->originY = 0;
            view->unk28 = 0;
            view->unk2A = 0;
            view->centreX = 0x140;
            view->centreY = 0xE0;
        } else {
            view->originX = view->scale * (def->left / 100.0f * view->size);
            view->originY = view->scale * (def->top / 100.0f * view->size);
            view->unk28 = 0;
            view->unk2A = 0;
            view->centreX = view->scale * (view->size * ((D_00476DD0[D_0048BF60.unk1D].unk38[0] - def->left) / 100.0f));
            view->centreY = view->scale * (view->size * ((D_00476DD0[D_0048BF60.unk1D].unk38[2] - def->top) / 100.0f));
        }
#ifdef VERSION_F2
        view->unk68 = def->unk40;
        view->unk6A = def->unk43;
#else
        view->unk68 = def->unk40;
#endif
    }
}

#ifdef VERSION_F2
/* Puts player's place on the view's map in out (x, y); 0 when no map is loaded or the map is not placed. File 1's
   project_actor_xz_to_selected_map_coordinates_candidate. */
s32 func_006B6690(MapView *view, s32 player, f32 *out) {
    MapData *map = &D_00720AA0;
    MapDef *def;
    s16 left;

    if (D_00720AA0.defs == NULL) {
        return 0;
    }
    def = map->defs;
    def += view->map;
    view->size = def->size;
    left = def->left;
    if (left == -1 && def->unk4C == -1 && def->top == -1) {
        return 0;
    }
    out[0] = view->scale * (view->size * ((D_00476DD0[player].unk38[0] - left) / 100.0f));
    out[1] = view->scale * (view->size * ((D_00476DD0[player].unk38[2] - def->top) / 100.0f));
    return 1;
}
#endif
