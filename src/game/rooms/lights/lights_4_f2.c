/* FILE 2 ONLY | game > rooms > lights > lights_4_f2.c */
/* File 2 behaviour drafts: readable C that does what the original does but is not byte-identical. Build with
   -DNON_MATCHING to compile them; the matching build ignores them. */
#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "actorm.h"
#include "item.h"
#include "effect.h"
#include "game.h"
#include "sce.h"
#include "itemm.h"
#include "message.h"
#include "thing.h"
#include "motionm.h"
#ifdef NON_MATCHING

/* Steps of the item screen (the byte at 0x3038 of its work block). */
#define ITEMSTEP_PICK 1
#define ITEMSTEP_PLACE 2
#endif

/* A cutscene light's key record, and the block of values its light work starts from (0x34 bytes). */
typedef struct LightKey {
    u8 pad0[0x1 - 0x0];
    u8 unk1; /* 0x01 */
    u16 time; /* 0x02 */
    s16 flags; /* 0x04 */
    s16 list; /* 0x06 */
    f32 pos[3]; /* 0x08 */
    f32 unk14[3]; /* 0x14 */
    f32 unk20; /* 0x20 */
    u8 colorA[3]; /* 0x24 */
    u8 pad27[0x28 - 0x27];
    u8 colorB[3]; /* 0x28 */
    u8 pad2B[0x2C - 0x2B];
    f32 unk2C; /* 0x2C */
} LightKey;

typedef struct LightStart {
    f32 colorA[4];
    f32 colorB[4];
    f32 pos[3];
    f32 unk2C;
    f32 unk20;
} LightStart;

extern LightKey *D_0035FE60[][2]; /* per light: the key record of each of its two lists */
extern u8 *D_007122A0[32]; /* the light works */
f32 query_floor_height_and_return_class_with_local_scratch_candidate(const f32 *p, u8 *sub, s32 want);

/* Binds a cutscene light's key record in list 0 (or just remembers it for list 1): the colours as 0 to 1 values, the
   position, the floor class under it and a kind chosen by the record's low bit. The value at 0x2C is zeroed when the
   byte at 1 is 0.
   File 2 only. */
/* match: the position's address is kept in a local, as the original computes it once for the copy and the floor query. */
void bind_cutscene_light_key_record_and_initialize_normalized_color_core_candidate(LightKey *m, s8 i) {
    LightStart start;
    f32 *pos;
    u8 floorClass;
    u8 **slot;

    if (m->list == 0) {
        D_0035FE60[i][0] = m;
        if (m != NULL && D_007122A0 != NULL) {
            start.colorA[0] = m->colorA[0] / 255.0f;
            start.colorA[1] = m->colorA[1] / 255.0f;
            start.colorA[2] = m->colorA[2] / 255.0f;
            start.colorA[3] = 0.0f;
            start.colorB[0] = m->colorB[0] / 255.0f;
            start.colorB[1] = m->colorB[1] / 255.0f;
            start.colorB[2] = m->colorB[2] / 255.0f;
            start.colorB[3] = 0.0f;
            pos = start.pos;
            *(Vec3 *)pos = *(Vec3 *)m->pos;
            start.unk20 = m->unk20;
            start.unk2C = m->unk2C;
            if ((s8)m->unk1 == 0) {
                start.unk2C = 0.0f;
            }
            query_floor_height_and_return_class_with_local_scratch_candidate(pos, &floorClass, 0xFF);
            slot = &D_007122A0[i & 0x1F];
            memcpy(*slot + 4, &start, 0x34);
            (*slot)[1] = floorClass;
            (*slot)[2] = (m->flags & 1) + 2;
        }
    } else {
        D_0035FE60[i][1] = m;
    }
}
#ifdef NON_MATCHING
#include "message.h"
#endif
