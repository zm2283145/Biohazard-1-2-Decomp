#ifdef UPSTREAM_F2_PORT
/* FILE 2 ONLY | include > room_variant_schedule_f2.h */
#ifndef ROOM_VARIANT_SCHEDULE_F2_H
#define ROOM_VARIANT_SCHEDULE_F2_H

#include "common.h"

/* Arguments to select_single_resource_variant. A negative room ends the list. */
typedef struct {
    s8 room;
    s8 entry;
    s8 variant;
} RoomVariant;

typedef struct RoomVariantStep {
    s16 delay;
    s8 *rooms;
    RoomVariant *changes;
} RoomVariantStep;

/* Ten lists in MAIN per schedule. A negative byte ends each list. */
extern s8 D_0024A4A0[10][4];
extern s8 D_0024A540[10][4];

/* Some variant lists start partway through an existing table. */
extern RoomVariant D_0074F428[], D_0074F458[], D_0074F488[], D_0074F4D8[], D_0074F508[];

/* Other lists still have their word layout in the earlier data files. */
extern u32 D_0074F440[], D_0074F470[], D_0074F4A0[], D_0074F4C0[], D_0074F4F0[];
extern u32 D_0074FB20[], D_0074FB40[], D_0074FB60[], D_0074FB80[];
extern u32 D_0074FBA0[], D_0074FBC0[], D_0074FBE0[];

extern RoomVariantStep D_0074F520[];
extern RoomVariantStep D_0074FC60[];

#endif

#else
#ifndef ROOM_VARIANT_SCHEDULE_F2_H
#define ROOM_VARIANT_SCHEDULE_F2_H

#include "common.h"

/* Arguments to select_single_resource_variant. A negative room ends the list. */
typedef struct {
    s8 room;
    s8 entry;
    s8 variant;
} RoomVariant;

typedef struct RoomVariantStep {
    s16 delay;
    s8 *rooms;
    RoomVariant *changes;
} RoomVariantStep;

/* Ten lists in MAIN per schedule. A negative byte ends each list. */
extern s8 D_0024A4A0[10][4];
extern s8 D_0024A540[10][4];

/* Some variant lists start partway through an existing table. */
extern RoomVariant D_0074F428[], D_0074F458[], D_0074F488[], D_0074F4D8[], D_0074F508[];

/* Other lists still have their word layout in the earlier data files. */
extern u32 D_0074F440[], D_0074F470[], D_0074F4A0[], D_0074F4C0[], D_0074F4F0[];
extern u32 D_0074FB20[], D_0074FB40[], D_0074FB60[], D_0074FB80[];
extern u32 D_0074FBA0[], D_0074FBC0[], D_0074FBE0[];

extern RoomVariantStep D_0074F520[];
extern RoomVariantStep D_0074FC60[];

#endif

#endif
