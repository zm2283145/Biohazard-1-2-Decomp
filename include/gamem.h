#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > gamem.h */
#ifndef GAMEM_H
#define GAMEM_H
#include "common.h"

/* Views of File 2 game objects, named by offset, shared by the matched and the draft code of the game overlay. */

/* An entry of the content property table at gItemTypeProps (8 bytes). */
typedef struct ItemPropEntry {
    s16 unk0; /* 0x00 */
    s16 unk2; /* 0x02 */
    s16 unk4; /* 0x04 */
    s16 unk6; /* 0x06 */
} ItemPropEntry;

/* A task that shows a text bank after a delay (File 2 layout), named by offset. */
typedef struct TextShowTask {
    u8 pad00[5];
    u8 unk5; /* 0x05 */
    u8 pad06[8 - 6];
    u8 step; /* 0x08 */
    u8 pad09[0xC - 0x9];
    s16 timer; /* 0x0C: frames the text stays up */
    s16 unkE; /* 0x0E: bank kind */
    s16 delay; /* 0x10: frames before it shows */
    s16 unk12; /* 0x12: bank entry */
    u8 pad14[0x70 - 0x14];
    f32 unk70; /* 0x70 */
    f32 unk74; /* 0x74 */
} TextShowTask;

/* The actor members the local-player publishing code touches (File 2 layout), named by offset. */
typedef struct PlayerFlagsView {
    u8 pad000[3];
    u8 kind; /* 0x003 */
    u8 pad004[8 - 4];
    u8 act[4]; /* 0x008 */
    u8 pad00C[0x1E2 - 0xC];
    u16 unk1E2; /* 0x1E2 */
    u8 pad1E4[0xBB8 - 0x1E4];
    u32 unkBB8; /* 0xBB8 */
    u32 unkBBC; /* 0xBBC */
    u8 padBC0[0xD96 - 0xBC0];
    u16 unkD96; /* 0xD96 */
} PlayerFlagsView;

/* Three floats, copied as one unit (a position or a velocity). */
typedef struct {
    f32 v[3];
} V3F;

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > gamem.h */
#ifndef GAMEM_H
#define GAMEM_H
#include "common.h"

/* Views of File 2 game objects, named by offset, shared by the matched and the draft code of the game overlay. */

/* An entry of the content property table at gItemTypeProps (8 bytes). */
typedef struct ItemPropEntry {
    s16 unk0; /* 0x00 */
    s16 unk2; /* 0x02 */
    s16 unk4; /* 0x04 */
    s16 unk6; /* 0x06 */
} ItemPropEntry;

/* A task that shows a text bank after a delay (File 2 layout), named by offset. */
typedef struct TextShowTask {
    u8 pad00[5];
    u8 unk5; /* 0x05 */
    u8 pad06[8 - 6];
    u8 step; /* 0x08 */
    u8 pad09[0xC - 0x9];
    s16 timer; /* 0x0C: frames the text stays up */
    s16 unkE; /* 0x0E: bank kind */
    s16 delay; /* 0x10: frames before it shows */
    s16 unk12; /* 0x12: bank entry */
    u8 pad14[0x70 - 0x14];
    f32 unk70; /* 0x70 */
    f32 unk74; /* 0x74 */
} TextShowTask;

/* The actor members the local-player publishing code touches (File 2 layout), named by offset. */
typedef struct PlayerFlagsView {
    u8 pad000[3];
    u8 kind; /* 0x003 */
    u8 pad004[8 - 4];
    u8 act[4]; /* 0x008 */
    u8 pad00C[0x1E2 - 0xC];
    u16 unk1E2; /* 0x1E2 */
    u8 pad1E4[0xBB8 - 0x1E4];
    u32 unkBB8; /* 0xBB8 */
    u32 unkBBC; /* 0xBBC */
    u8 padBC0[0xD96 - 0xBC0];
    u16 unkD96; /* 0xD96 */
} PlayerFlagsView;

/* Three floats, copied as one unit (a position or a velocity). */
typedef struct {
    f32 v[3];
} V3F;

#endif

#else
#ifndef GAMEM_H
#define GAMEM_H
#include "common.h"

/* Views of File 2 game objects, named by offset, shared by the matched and the draft code of the game overlay. */

/* An entry of the content property table at gItemTypeProps (8 bytes). */
typedef struct ItemPropEntry {
    s16 unk0; /* 0x00 */
    s16 unk2; /* 0x02 */
    s16 unk4; /* 0x04 */
    s16 unk6; /* 0x06 */
} ItemPropEntry;

/* A task that shows a text bank after a delay (File 2 layout), named by offset. */
typedef struct TextShowTask {
    u8 pad00[5];
    u8 unk5; /* 0x05 */
    u8 pad06[8 - 6];
    u8 step; /* 0x08 */
    u8 pad09[0xC - 0x9];
    s16 timer; /* 0x0C: frames the text stays up */
    s16 unkE; /* 0x0E: bank kind */
    s16 delay; /* 0x10: frames before it shows */
    s16 unk12; /* 0x12: bank entry */
    u8 pad14[0x70 - 0x14];
    f32 unk70; /* 0x70 */
    f32 unk74; /* 0x74 */
} TextShowTask;

/* The actor members the local-player publishing code touches (File 2 layout), named by offset. */
typedef struct PlayerFlagsView {
    u8 pad000[3];
    u8 kind; /* 0x003 */
    u8 pad004[8 - 4];
    u8 act[4]; /* 0x008 */
    u8 pad00C[0x1E2 - 0xC];
    u16 unk1E2; /* 0x1E2 */
    u8 pad1E4[0xBB8 - 0x1E4];
    u32 unkBB8; /* 0xBB8 */
    u32 unkBBC; /* 0xBBC */
    u8 padBC0[0xD96 - 0xBC0];
    u16 unkD96; /* 0xD96 */
} PlayerFlagsView;

/* Three floats, copied as one unit (a position or a velocity). */
typedef struct {
    f32 v[3];
} V3F;

#endif

#endif
