/* FILE 2 ONLY | game > rooms > room_variant_schedule_f2.c */
#include "common.h"
/* D_0074FD30 selects a group by difficulty, then two random bits select
   a schedule in that group. Each step updates the rooms and sets a timer.
   Only the offline game applies the list of room variant changes. */
#include "room_variant_schedule_f2.h"

RoomVariantStep D_0074F520[] = {
    { 2700, D_0024A4A0[0], D_0074F428 },
    { 2700, D_0024A4A0[1], (RoomVariant *)D_0074F440 },
    { 2700, D_0024A4A0[2], D_0074F458 },
    { 2700, D_0024A4A0[3], (RoomVariant *)D_0074F470 },
    { 2700, D_0024A4A0[4], D_0074F488 },
    { 2700, D_0024A4A0[5], (RoomVariant *)D_0074F4A0 },
    { 2700, D_0024A4A0[6], (RoomVariant *)D_0074F4C0 },
    { 2700, D_0024A4A0[7], D_0074F4D8 },
    { 2700, D_0024A4A0[8], (RoomVariant *)D_0074F4F0 },
    { 2700, D_0024A4A0[9], D_0074F508 },
    { -1 },
};

RoomVariant D_0074FC00[] = {
    { 4, 0, 2 }, { 5, 0, 3 }, { 1, 0, 1 }, { 20, 0, 1 },
    { 7, 0, 1 }, { 6, 0, 1 }, { 27, 0, 1 }, { -1 },
};

RoomVariant D_0074FC20[] = {
    { 12, 0, 1 }, { 11, 0, 1 }, { 13, 0, 2 }, { 14, 0, 2 },
    { 3, 0, 2 }, { 10, 0, 1 }, { 9, 0, 2 }, { -1 },
};

RoomVariant D_0074FC40[] = {
    { 7, 0, 1 }, { 6, 0, 1 }, { 27, 0, 1 }, { 21, 0, 1 },
    { 20, 0, 1 }, { 15, 0, 1 }, { 14, 0, 1 }, { -1 },
};

RoomVariantStep D_0074FC60[] = {
    { 900, D_0024A540[0], (RoomVariant *)D_0074FB20 },
    { 900, D_0024A540[1], (RoomVariant *)D_0074FB40 },
    { 900, D_0024A540[2], (RoomVariant *)D_0074FB60 },
    { 900, D_0024A540[3], (RoomVariant *)D_0074FB80 },
    { 900, D_0024A540[4], (RoomVariant *)D_0074FBA0 },
    { 900, D_0024A540[5], (RoomVariant *)D_0074FBC0 },
    { 900, D_0024A540[6], (RoomVariant *)D_0074FBE0 },
    { 900, D_0024A540[7], D_0074FC00 },
    { 900, D_0024A540[8], D_0074FC20 },
    { 900, D_0024A540[9], D_0074FC40 },
    { -1 },
};
