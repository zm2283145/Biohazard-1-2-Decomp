#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > map_state.h */
#ifndef MAP_STATE_H
#define MAP_STATE_H

#include "common.h"

/* A floor record of the map file (0x5C bytes). */
typedef struct {
    s8 name[0x20];      /* 0x00: its two names, every byte inverted */
    s8 area[0x20];      /* 0x20 */
    u8 level;           /* 0x40: its level (Map_IsLevelShown says whether it is shown) */
    u8 group;           /* 0x41: floors of a group are stacked by height */
#ifdef VERSION_F2
    u8 nparts;          /* 0x42 */
    u8 unk43;
#else
    s16 nparts;         /* 0x42 */
#endif
    s32 parts;          /* 0x44: in the map file, 6 bytes each (byte 0: its room record) */
    s16 size;           /* 0x48: the map's scale; also what the doors' size goes by */
    s16 left;           /* 0x4A: where the map's left edge is in the level (its x). -1 here, in height and in top:
                           the floor is not placed in the level */
    s16 height;         /* 0x4C: the floor above starts here */
    s16 top;            /* 0x4E: where the map's top edge is in the level (its z) */
    s16 x;              /* 0x50: where a floor that is on no level (0xFF) is drawn (File 2) */
    s16 y;              /* 0x52 */
    u8 unk54[4];
    f32 scale;          /* 0x58 */
} MapFloor;

/* A part of a floor: a room's picture and where it goes on the floor. */
typedef struct {
    u8 room;            /* 0x00: its room record */
    u8 roomKey;         /* 0x01: what test_room_seen and get_or_mark_marker_group are asked for */
    s16 x;              /* 0x02 */
    s16 y;              /* 0x04 */
} MapPart;

/* A room's record in the map file (0x58 bytes). */
typedef struct {
    u8 page;            /* 0x00: the 256-pixel page of the texture its picture is on: across, and down in bits 2-7 */
    u8 id;              /* 0x01: the room */
    u8 u;               /* 0x02: its picture's place on the page */
    u8 v;               /* 0x03 */
    u16 w;              /* 0x04: its picture's size */
    u16 h;              /* 0x06 */
    s8 nameJp[0x20];    /* 0x08: its name, every byte inverted */
    s8 name[0x30];      /* 0x28: and in the other languages */
} MapRoom;

/* The in-game menu's pictures in video memory (gMapScreen, 0xD4 bytes, cleared when the menu opens). The name is
   from the map screen, but the item, file and map pages all use it. It holds two sets of pictures with the same
   kinds of member:
   - 0x00: the small pictures (the item icons, or the map's rooms), 16 colours each;
   - 0x8C: the large pictures of the files page, 256 colours each (members starting `file`).
   Each set has its pixels, its colour tables ("cluts") and two lists of drawing commands ("packets"), used on
   alternate frames, that send them to the graphics chip. Between the two sets (0x48 to 0x8C) is the sprite being
   drawn and the map file's floor and room lists.
   Every file reads gMapScreen through this one type. */
typedef struct {
    s32 shown;          /* 0x00: 1 while the menu's page is being drawn (MenuPage_SetShown) */
    u32 width;          /* 0x04: the small pictures' texture (0x100-0x400; 0x30 for the item icons) */
    u32 height;         /* 0x08 */
    s32 rows;           /* 0x0C: how many icon rows the pixels hold */
    s32 stride;         /* 0x10: bytes from one icon row to the next */
    u32 nclut;          /* 0x14: colour tables (3 for the map: the plain one and two highlighted) */
    u8 *pixels;         /* 0x18: the pixels; also where the whole buffer begins (also gImagePacketBase) */
    u8 *clut;           /* 0x1C: the colour tables, 16 colours each (4 bytes a colour, alpha last) */
    u8 *pkt[2];         /* 0x20: the two packet lists */
    u8 *pktEnd[2];      /* 0x28: where each list ends */
    s32 side;           /* 0x30: which of the two lists is in use, 0 or 1 */
    u8 *cursor;         /* 0x34: where the next packet goes */
    s32 tbp;            /* 0x38: where in video memory the colour tables go */
    s32 tbp2;           /* 0x3C: the same, 0x20 on */
    s32 used;           /* 0x40: bytes of the buffer used */
    s32 unk44;          /* 0x44: packet entries */
    s32 npackets;       /* 0x48: sprites added to the list this frame */
    s32 prevNpackets;   /* 0x4C: and last frame */
    u32 spriteW;        /* 0x50: the sprite's size, position (from the screen's corner) and depth */
    u32 spriteH;        /* 0x54 */
    s32 spriteX;        /* 0x58 */
    s32 spriteY;        /* 0x5C */
    u32 spriteZ;        /* 0x60 */
    s32 palette;        /* 0x64 */
    u32 rgba;           /* 0x68 */
    u32 nfloors;        /* 0x6C */
    u32 unk70;          /* 0x70 */
    MapRoom *rooms;     /* 0x74 */
    MapFloor *floors;   /* 0x78 */
    u32 u;              /* 0x7C: the sprite's place and size in the texture */
    u32 v;              /* 0x80 */
    u32 tw;             /* 0x84: log2 of width (8-10) */
    u32 th;             /* 0x88 */
    u32 uw;             /* 0x8C */
    u32 vh;             /* 0x90 */
    s32 fileHeight;     /* 0x94: the files page's set from here: 0x80 */
    s32 fileRows;       /* 0x98: 7 */
    s32 fileStride;     /* 0x9C: bytes from one picture row to the next (0x4000) */
    u32 fileNclut;      /* 0xA0: colour tables (7), 256 colours each */
    u8 *filePixels;     /* 0xA4: the pixels; also where this buffer begins */
    u8 *fileClut;       /* 0xA8: the colour tables (4 bytes a colour, alpha last) */
    u8 *filePkt[2];     /* 0xAC: the two packet lists */
    u8 *filePktEnd[2];  /* 0xB4: where each list ends */
    s32 fileSide;       /* 0xBC: which of the two lists is in use */
    u32 *fileCursor;    /* 0xC0: where the next packet goes */
    u32 fileTbp;        /* 0xC4: where in video memory this set's texture goes */
    s32 fileTbp2;       /* 0xC8: where its first colour table goes (0x40 on) */
    s32 fileUsed;       /* 0xCC: bytes of this buffer used */
    s32 fileReady;      /* 0xD0: 1 once a picture's packets have been added this frame */
} MapState;

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > map_state.h */
#ifndef MAP_STATE_H
#define MAP_STATE_H

#include "common.h"

/* A floor record of the map file (0x5C bytes). */
typedef struct {
    s8 name[0x20];      /* 0x00: its two names, every byte inverted */
    s8 area[0x20];      /* 0x20 */
    u8 level;           /* 0x40: its level (Map_IsLevelShown says whether it is shown) */
    u8 group;           /* 0x41: floors of a group are stacked by height */
#ifdef VERSION_F2
    u8 nparts;          /* 0x42 */
    u8 unk43;
#else
    s16 nparts;         /* 0x42 */
#endif
    s32 parts;          /* 0x44: in the map file, 6 bytes each (byte 0: its room record) */
    s16 size;           /* 0x48: the map's scale; also what the doors' size goes by */
    s16 left;           /* 0x4A: where the map's left edge is in the level (its x). -1 here, in height and in top:
                           the floor is not placed in the level */
    s16 height;         /* 0x4C: the floor above starts here */
    s16 top;            /* 0x4E: where the map's top edge is in the level (its z) */
    s16 x;              /* 0x50: where a floor that is on no level (0xFF) is drawn (File 2) */
    s16 y;              /* 0x52 */
    u8 unk54[4];
    f32 scale;          /* 0x58 */
} MapFloor;

/* A part of a floor: a room's picture and where it goes on the floor. */
typedef struct {
    u8 room;            /* 0x00: its room record */
    u8 roomKey;         /* 0x01: what test_room_seen and get_or_mark_marker_group are asked for */
    s16 x;              /* 0x02 */
    s16 y;              /* 0x04 */
} MapPart;

/* A room's record in the map file (0x58 bytes). */
typedef struct {
    u8 page;            /* 0x00: the 256-pixel page of the texture its picture is on: across, and down in bits 2-7 */
    u8 id;              /* 0x01: the room */
    u8 u;               /* 0x02: its picture's place on the page */
    u8 v;               /* 0x03 */
    u16 w;              /* 0x04: its picture's size */
    u16 h;              /* 0x06 */
    s8 nameJp[0x20];    /* 0x08: its name, every byte inverted */
    s8 name[0x30];      /* 0x28: and in the other languages */
} MapRoom;

/* The in-game menu's pictures in video memory (gMapScreen, 0xD4 bytes, cleared when the menu opens). The name is
   from the map screen, but the item, file and map pages all use it. It holds two sets of pictures with the same
   kinds of member:
   - 0x00: the small pictures (the item icons, or the map's rooms), 16 colours each;
   - 0x8C: the large pictures of the files page, 256 colours each (members starting `file`).
   Each set has its pixels, its colour tables ("cluts") and two lists of drawing commands ("packets"), used on
   alternate frames, that send them to the graphics chip. Between the two sets (0x48 to 0x8C) is the sprite being
   drawn and the map file's floor and room lists.
   Every file reads gMapScreen through this one type. */
typedef struct {
    s32 shown;          /* 0x00: 1 while the menu's page is being drawn (set_item_icon_drawing) */
    u32 width;          /* 0x04: the small pictures' texture (0x100-0x400; 0x30 for the item icons) */
    u32 height;         /* 0x08 */
    s32 rows;           /* 0x0C: how many icon rows the pixels hold */
    s32 stride;         /* 0x10: bytes from one icon row to the next */
    u32 nclut;          /* 0x14: colour tables (3 for the map: the plain one and two highlighted) */
    u8 *pixels;         /* 0x18: the pixels; also where the whole buffer begins (also D_00720AB8) */
    u8 *clut;           /* 0x1C: the colour tables, 16 colours each (4 bytes a colour, alpha last) */
    u8 *pkt[2];         /* 0x20: the two packet lists */
    u8 *pktEnd[2];      /* 0x28: where each list ends */
    s32 side;           /* 0x30: which of the two lists is in use, 0 or 1 */
    u8 *cursor;         /* 0x34: where the next packet goes */
    s32 tbp;            /* 0x38: where in video memory the colour tables go */
    s32 tbp2;           /* 0x3C: the same, 0x20 on */
    s32 used;           /* 0x40: bytes of the buffer used */
    s32 unk44;          /* 0x44: packet entries */
    s32 npackets;       /* 0x48: sprites added to the list this frame */
    s32 prevNpackets;   /* 0x4C: and last frame */
    u32 spriteW;        /* 0x50: the sprite's size, position (from the screen's corner) and depth */
    u32 spriteH;        /* 0x54 */
    s32 spriteX;        /* 0x58 */
    s32 spriteY;        /* 0x5C */
    u32 spriteZ;        /* 0x60 */
    s32 palette;        /* 0x64 */
    u32 rgba;           /* 0x68 */
    u32 nfloors;        /* 0x6C */
    u32 unk70;          /* 0x70 */
    MapRoom *rooms;     /* 0x74 */
    MapFloor *floors;   /* 0x78 */
    u32 u;              /* 0x7C: the sprite's place and size in the texture */
    u32 v;              /* 0x80 */
    u32 tw;             /* 0x84: log2 of width (8-10) */
    u32 th;             /* 0x88 */
    u32 uw;             /* 0x8C */
    u32 vh;             /* 0x90 */
    s32 fileHeight;     /* 0x94: the files page's set from here: 0x80 */
    s32 fileRows;       /* 0x98: 7 */
    s32 fileStride;     /* 0x9C: bytes from one picture row to the next (0x4000) */
    u32 fileNclut;      /* 0xA0: colour tables (7), 256 colours each */
    u8 *filePixels;     /* 0xA4: the pixels; also where this buffer begins */
    u8 *fileClut;       /* 0xA8: the colour tables (4 bytes a colour, alpha last) */
    u8 *filePkt[2];     /* 0xAC: the two packet lists */
    u8 *filePktEnd[2];  /* 0xB4: where each list ends */
    s32 fileSide;       /* 0xBC: which of the two lists is in use */
    u32 *fileCursor;    /* 0xC0: where the next packet goes */
    u32 fileTbp;        /* 0xC4: where in video memory this set's texture goes */
    s32 fileTbp2;       /* 0xC8: where its first colour table goes (0x40 on) */
    s32 fileUsed;       /* 0xCC: bytes of this buffer used */
    s32 fileReady;      /* 0xD0: 1 once a picture's packets have been added this frame */
} MapState;

#endif

#else
/* BOTH GAMES | include > map_state.h */
#ifndef MAP_STATE_H
#define MAP_STATE_H

#include "common.h"

/* A floor record of the map file (0x5C bytes). */
typedef struct {
    s8 name[0x20];      /* 0x00: its two names, every byte inverted */
    s8 area[0x20];      /* 0x20 */
    u8 level;           /* 0x40: its level (Map_IsLevelShown says whether it is shown) */
    u8 group;           /* 0x41: floors of a group are stacked by height */
#ifdef VERSION_F2
    u8 nparts;          /* 0x42 */
    u8 unk43;
#else
    s16 nparts;         /* 0x42 */
#endif
    s32 parts;          /* 0x44: in the map file, 6 bytes each (byte 0: its room record) */
    s16 size;           /* 0x48: what the doors' size goes by */
    u8 unk4A[2];
    s16 height;         /* 0x4C: the floor above starts here */
    u8 unk4E[2];
    s16 x;              /* 0x50: where a floor that is on no level (0xFF) is drawn (File 2) */
    s16 y;              /* 0x52 */
    u8 unk54[4];
    f32 scale;          /* 0x58 */
} MapFloor;

/* A part of a floor: a room's picture and where it goes on the floor. */
typedef struct {
    u8 room;            /* 0x00: its room record */
    u8 roomKey;         /* 0x01: what test_room_seen and get_or_mark_marker_group are asked for */
    s16 x;              /* 0x02 */
    s16 y;              /* 0x04 */
} MapPart;

/* A room's record in the map file (0x58 bytes). */
typedef struct {
    union { u8 page; u8 unk0; }; /* 0x00: the 256-pixel page of the texture its picture is on: across, and down in bits 2-7 */
    u8 id;              /* 0x01: the room */
    u8 u;               /* 0x02: its picture's place on the page */
    u8 v;               /* 0x03 */
    u16 w;              /* 0x04: its picture's size */
    u16 h;              /* 0x06 */
    s8 nameJp[0x20];    /* 0x08: its name, every byte inverted */
    s8 name[0x30];      /* 0x28: and in the other languages */
} MapRoom;

/* The map screen's state (gMapScreen, 0xD4 bytes, cleared when the map opens): its texture, its draw packets and
   the sprite being drawn. */
typedef struct {
    s32 unk0;
    u32 width;          /* 0x04: the map texture's (0x100-0x400) */
    u32 height;         /* 0x08 */
    u8 unkC[4];
    s32 stride;         /* 0x10: bytes from one item icon row to the next */
    u32 nclut;          /* 0x14: palettes (3: the plain one and two highlighted) */
    union { u8 *pixels; u8 *unk18; }; /* 0x18: the texture */
    u8 *clut;           /* 0x1C: 16 colours each */
    u8 *pkt[2];         /* 0x20: the two draw packets */
    u8 *pktEnd[2];      /* 0x28 */
    s32 unk30;          /* 0x30 */
    union { u8 *cursor; u8 *unk34; }; /* 0x34: where the next packet goes */
    s32 tbp;            /* 0x38 */
    s32 tbp2;           /* 0x3C: the palettes' */
    s32 used;           /* 0x40: bytes of the map buffer used */
    s32 unk44;          /* 0x44: packet entries */
    s32 npackets;       /* 0x48: sprites drawn */
    u8 unk4C[0x50 - 0x4C];
    u32 spriteW;        /* 0x50: the sprite's size, position (from the screen's corner) and depth */
    u32 spriteH;        /* 0x54 */
    s32 spriteX;        /* 0x58 */
    s32 spriteY;        /* 0x5C */
    u32 spriteZ;        /* 0x60 */
    s32 palette;        /* 0x64 */
    u32 rgba;           /* 0x68 */
    u32 nfloors;        /* 0x6C */
    u32 unk70;          /* 0x70 */
    MapRoom *rooms;     /* 0x74 */
    MapFloor *floors;   /* 0x78 */
    u32 u;              /* 0x7C: the sprite's place and size in the texture */
    u32 v;              /* 0x80 */
    u32 tw;             /* 0x84: log2 of width (8-10) */
    u32 th;             /* 0x88 */
    u32 uw;             /* 0x8C */
    u32 vh;             /* 0x90 */
    u8 unk94[0xD4 - 0x94];
} MapState;

#endif

#endif
