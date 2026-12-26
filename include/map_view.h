#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > map_view.h */
#ifndef MAP_VIEW_H
#define MAP_VIEW_H

#include "common.h"

/* The opened map (gMapDefinition): the floor shown and how, and the names and marks drawn with it. */
typedef struct {
    u8 step;            /* 0x00: 0 looked at, 1 its size changes, 2 the next level is taken */
    u8 smaller;         /* 0x01: whether its size goes down */
    u8 sizeStep;        /* 0x02: its size: 0 half, 1 whole, 2 one and a half (the icons grow with it) */
    u8 unk3;
    u8 quick;           /* 0x04: 1 opened by a button that may be held, 2 it is held, 0 not opened so */
    u8 unk5;
    s16 room;           /* 0x06: the room in the middle of the screen, -1 for none (File 2) */
    s16 heldFor;        /* 0x08: frames the button was held */
    s16 sizeWait;       /* 0x0A: frames until its size can change again */
    u8 unkC[2];
    s16 blink;          /* 0x0E: the marks of the other players step through four pictures by its bits 2-3 */
    u8 unk10[0x14 - 0x10];
    u8 floor;           /* 0x14: the floor shown */
    u8 nrooms;          /* 0x15 */
    s16 centreX;        /* 0x16: what is in the middle of the screen */
    s16 centreY;        /* 0x18 */
    u8 here;            /* 0x1A: the floor we are on */
    u8 unk1B;
    f32 zoom;           /* 0x1C */
    f32 floorScale;     /* 0x20: the floor's scale */
    s16 scroll[4];      /* 0x24 */
    s16 panX;           /* 0x2C: how far it is moved from there */
    s16 panY;           /* 0x2E */
    u8 *file;           /* 0x30: the map file: a header of 8 words, offsets from here */
    u8 unk34;           /* 0x34 */
    u8 nfloors;         /* 0x35: floor records (gMapScreen.floors, 0x5C bytes each) */
    u8 nused;           /* 0x36: floors with rooms */
    u8 shownLevel;      /* 0x37: the shown floor's level */
    u8 *unk38;          /* 0x38 */
    u8 *unk3C;          /* 0x3C */
    s16 unk40;          /* 0x40 */
    s16 unk42;          /* 0x42 */
    u8 *unk44;          /* 0x44 */
    u8 group[16];       /* 0x48: per floor record, its group (copy_up_to_sixteen_map_view_identifier) */
    u8 level[16];       /* 0x58: per floor record, its level (0xFF: not shown) */
#ifdef VERSION_F2
    s16 shownGroup;     /* 0x68: only floors of this group can be chosen, 0xFF for none */
    s16 unk6A;          /* 0x6A */
#else
    s32 shownGroup;     /* 0x68: only floors of this group can be chosen */
#endif
    f32 magnify;        /* 0x6C: how much the map is enlarged */
    u8 markShown[4];    /* 0x70: whether a mark's room is on the floor shown */
    u8 markRoom[4];     /* 0x74: the rooms with a mark, and how long the mark stays */
    s32 markTime[4];    /* 0x78 */
    u8 unk88[0xB8 - 0x88];
    s8 floorName[0x20]; /* 0xB8 */
    s8 areaName[0x20];  /* 0xD8 */
    s8 roomName[0x30];  /* 0xF8: the room in the middle of the screen */
    u8 records[0x40];   /* 0x128: the position records in the rooms drawn, 0xFF for none */
    u8 playerAt[4];     /* 0x168: for each other player seen in a room drawn, 1 or 2; 0xFF for none */
    s16 left;           /* 0x16C: the edges of the rooms drawn */
    s16 top;            /* 0x16E */
    s16 right;          /* 0x170 */
    s16 bottom;         /* 0x172 */
} MapView;

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > map_view.h */
#ifndef MAP_VIEW_H
#define MAP_VIEW_H

#include "common.h"

/* The opened map (gMapDefinition): the floor shown and how, and the names and marks drawn with it. */
typedef struct {
    u8 step;            /* 0x00: 0 looked at, 1 its size changes, 2 the next level is taken */
    u8 smaller;         /* 0x01: whether its size goes down */
    u8 sizeStep;        /* 0x02: its size: 0 half, 1 whole, 2 one and a half (the icons grow with it) */
    u8 unk3;
    u8 quick;           /* 0x04: 1 opened by a button that may be held, 2 it is held, 0 not opened so */
    u8 unk5;
    s16 room;           /* 0x06: the room in the middle of the screen, -1 for none (File 2) */
    s16 heldFor;        /* 0x08: frames the button was held */
    s16 sizeWait;       /* 0x0A: frames until its size can change again */
    u8 unkC[2];
    s16 blink;          /* 0x0E: the marks of the other players step through four pictures by its bits 2-3 */
    u8 unk10[0x14 - 0x10];
    u8 floor;           /* 0x14: the floor shown */
    u8 nrooms;          /* 0x15 */
    s16 centreX;        /* 0x16: what is in the middle of the screen */
    s16 centreY;        /* 0x18 */
    u8 here;            /* 0x1A: the floor we are on */
    u8 unk1B;
    f32 zoom;           /* 0x1C */
    f32 floorScale;     /* 0x20: the floor's scale */
    s16 scroll[4];      /* 0x24 */
    s16 panX;           /* 0x2C: how far it is moved from there */
    s16 panY;           /* 0x2E */
    u8 *file;           /* 0x30: the map file: a header of 8 words, offsets from here */
    u8 unk34;           /* 0x34 */
    u8 nfloors;         /* 0x35: floor records (gMapScreen.floors, 0x5C bytes each) */
    u8 nused;           /* 0x36: floors with rooms */
    u8 shownLevel;      /* 0x37: the shown floor's level */
    u8 *unk38;          /* 0x38 */
    u8 *unk3C;          /* 0x3C */
    s16 unk40;          /* 0x40 */
    s16 unk42;          /* 0x42 */
    u8 *unk44;          /* 0x44 */
    u8 group[16];       /* 0x48: per floor record, its group (copy_up_to_sixteen_map_view_identifier) */
    u8 level[16];       /* 0x58: per floor record, its level (0xFF: not shown) */
#ifdef VERSION_F2
    s16 shownGroup;     /* 0x68: only floors of this group can be chosen, 0xFF for none */
    s16 unk6A;          /* 0x6A */
#else
    s32 shownGroup;     /* 0x68: only floors of this group can be chosen */
#endif
    f32 magnify;        /* 0x6C: how much the map is enlarged */
    u8 markShown[4];    /* 0x70: whether a mark's room is on the floor shown */
    u8 markRoom[4];     /* 0x74: the rooms with a mark, and how long the mark stays */
    s32 markTime[4];    /* 0x78 */
    u8 unk88[0xB8 - 0x88];
    s8 floorName[0x20]; /* 0xB8 */
    s8 areaName[0x20];  /* 0xD8 */
    s8 roomName[0x30];  /* 0xF8: the room in the middle of the screen */
    u8 records[0x40];   /* 0x128: the position records in the rooms drawn, 0xFF for none */
    u8 playerAt[4];     /* 0x168: for each other player seen in a room drawn, 1 or 2; 0xFF for none */
    s16 left;           /* 0x16C: the edges of the rooms drawn */
    s16 top;            /* 0x16E */
    s16 right;          /* 0x170 */
    s16 bottom;         /* 0x172 */
} MapView;

#endif

#else
/* BOTH GAMES | include > map_view.h */
#ifndef MAP_VIEW_H
#define MAP_VIEW_H

#include "common.h"

/* The opened map (gMapDefinition): the floor shown and how, and the names and marks drawn with it. */
typedef struct {
    u8 step;            /* 0x00: 0 looked at, 1 its size changes, 2 the next level is taken */
    u8 smaller;         /* 0x01: whether its size goes down */
    u8 sizeStep;        /* 0x02: its size: 0 half, 1 whole, 2 one and a half (the icons grow with it) */
    u8 unk3;
    u8 quick;           /* 0x04: 1 opened by a button that may be held, 2 it is held, 0 not opened so */
    u8 unk5;
    s16 room;           /* 0x06: the room in the middle of the screen, -1 for none (File 2) */
    s16 heldFor;        /* 0x08: frames the button was held */
    s16 sizeWait;       /* 0x0A: frames until its size can change again */
    u8 unkC[2];
    s16 blink;          /* 0x0E: the marks of the other players step through four pictures by its bits 2-3 */
    u8 unk10[0x14 - 0x10];
    u8 floor;           /* 0x14: the floor shown */
    u8 nrooms;          /* 0x15 */
    s16 centreX;        /* 0x16: what is in the middle of the screen */
    s16 centreY;        /* 0x18 */
    u8 here;            /* 0x1A: the floor we are on */
    u8 unk1B;
    f32 zoom;           /* 0x1C */
    f32 floorScale;     /* 0x20: the floor's scale */
    s16 scroll[4];      /* 0x24 */
    s16 panX;           /* 0x2C: how far it is moved from there */
    s16 panY;           /* 0x2E */
    u8 *file;           /* 0x30: the map file: a header of 8 words, offsets from here */
    u8 unk34;           /* 0x34 */
    u8 nfloors;         /* 0x35: floor records (D_00720B18, 0x5C bytes) */
    u8 nused;           /* 0x36: floors with rooms */
    u8 shownLevel;      /* 0x37: the shown floor's level */
    u8 *unk38;          /* 0x38 */
    u8 *unk3C;          /* 0x3C */
    s16 unk40;          /* 0x40 */
    s16 unk42;          /* 0x42 */
    u8 *unk44;          /* 0x44 */
    u8 group[16];       /* 0x48: per floor record, its group (copy_up_to_sixteen_map_view_identifier) */
    u8 level[16];       /* 0x58: per floor record, its level (0xFF: not shown) */
#ifdef VERSION_F2
    s16 shownGroup;     /* 0x68: only floors of this group can be chosen, 0xFF for none */
    s16 unk6A;          /* 0x6A */
#else
    s32 shownGroup;     /* 0x68: only floors of this group can be chosen */
#endif
    f32 magnify;        /* 0x6C: how much the map is enlarged */
    u8 markShown[4];    /* 0x70: whether a mark's room is on the floor shown */
    u8 markRoom[4];     /* 0x74: the rooms with a mark, and how long the mark stays */
    s32 markTime[4];    /* 0x78 */
    u8 unk88[0xB8 - 0x88];
    s8 floorName[0x20]; /* 0xB8 */
    s8 areaName[0x20];  /* 0xD8 */
    s8 roomName[0x30];  /* 0xF8: the room in the middle of the screen */
    u8 records[0x40];   /* 0x128: the position records in the rooms drawn, 0xFF for none */
    u8 playerAt[4];     /* 0x168: for each other player seen in a room drawn, 1 or 2; 0xFF for none */
    s16 left;           /* 0x16C: the edges of the rooms drawn */
    s16 top;            /* 0x16E */
    s16 right;          /* 0x170 */
    s16 bottom;         /* 0x172 */
} MapView;

#endif

#endif
