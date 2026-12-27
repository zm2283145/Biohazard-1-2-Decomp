/* FILE 2 ONLY | game > enemies > zombie > type_45_door_data_f2.c */
/* Type 45 uses these local offsets when moving to the door and attacking. */
#include "common.h"

f32 D_0071CD40[3] = { 0.0f, 0.0f, -40.0f };
f32 D_0071CD50[3] = { 0.0f, 0.0f,   5.0f };
f32 D_0071CD60[3] = { 0.0f, 0.0f,  50.0f };
f32 D_0071CD70[3] = { 0.0f, 0.0f,   5.0f };

/* The first byte selects a door or a fixed pose. The second is the
   door ID or the index of that pose. Room 26 is the last explicit entry,
   and the table goes on in zeros up to the next one: 40 rooms. */
typedef struct {
    u8 fixed;
    u8 index;
} DoorTarget;

DoorTarget D_0071CD80[40] = {
    /* Rooms 0 to 7 */
    { 0, 0 }, { 0, 0 }, { 0,  0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 16 }, { 0,  0 },
    /* Rooms 8 to 15 */
    { 0, 0 }, { 0, 16 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0,  0 }, { 0, 16 },
    /* Rooms 16 to 23 */
    { 0, 0 }, { 0, 16 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0,  0 }, { 0,  0 },
    /* Rooms 24 to 26 */
    { 0, 0 }, { 0, 0 }, { 1, 0 },
};

typedef struct {
    Vec3 pos;
    s16 heading;
} DoorPose;

DoorPose D_0071CDD0[] = {
    { { 7980.0f, 1600.0f, 5395.0f }, 0x4000 },
};
