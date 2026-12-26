#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > item_msg_bg.h */
#ifndef ITEM_MSG_BG_H
#define ITEM_MSG_BG_H

/* Scrolling and packet submission for the item-message and file-screen backgrounds. */

#include "common.h"

typedef struct DmaQueue DmaQueue;

/* A sprite of the background: its screen box, its picture box and how it is blended. */
typedef struct FileBgSprite {
    s16 x;              /* 0x00 */
    s16 y;              /* 0x02 */
    s16 w;              /* 0x04 */
    s16 h;              /* 0x06 */
    s16 u;              /* 0x08 */
    s16 v;              /* 0x0A */
    u16 tw;             /* 0x0C */
    u16 th;             /* 0x0E */
    s32 depth;          /* 0x10: the depth (Z) both corners get; worked out from append_sprite_geometry */
    s32 color;          /* 0x14: the colour (red, green, blue, alpha); worked out from append_sprite_geometry */
    s8 part;            /* 0x18 */
    s8 clut;            /* 0x19 */
    u8 flipU;           /* 0x1A */
    u8 unk1B;
    u8 unk1C;
    u8 flush;           /* 0x1D */
    u8 blend;           /* 0x1E */
    u8 mode;            /* 0x1F */
    void **uvSlots;     /* 0x20 */
} FileBgSprite;

typedef struct {
    u8 pad0[0x20];
    u32 tag[2];
    u32 *buf[2];
    s32 side;
    u32 *cur;
    u8 pad38[0x50 - 0x38];
    u64 *uv[2];
    u8 pad58[0x68 - 0x58];
    s32 scroll;
    u8 pad6C[0x84 - 0x6C];
    s32 count;
} ItemMsgBgDraw;

extern u8 gOptionsVramKind[];
extern FileBgSprite D_006FF860[4];
extern FileBgSprite D_006FFB40;
extern u8 gOpenMenuPage[];
extern u32 flPs2VIF1Control[];

s32 flPS2DmaAddQueue(u32 entry, DmaQueue *q);
void Menu_DrawVirusPicture(void);
void append_background_sprite(FileBgSprite *p);
void Menu_DrawItemPagePanels(s32 onlySpark);
void draw_screen_tab_strip(void);
void queue_menu_background(s32 onlySpark);

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > item_msg_bg.h */
#ifndef ITEM_MSG_BG_H
#define ITEM_MSG_BG_H

/* Scrolling and packet submission for the item-message and file-screen backgrounds. */

#include "common.h"

typedef struct DmaQueue DmaQueue;

/* A sprite of the background: its screen box, its picture box and how it is blended. */
typedef struct FileBgSprite {
    s16 x;              /* 0x00 */
    s16 y;              /* 0x02 */
    s16 w;              /* 0x04 */
    s16 h;              /* 0x06 */
    s16 u;              /* 0x08 */
    s16 v;              /* 0x0A */
    u16 tw;             /* 0x0C */
    u16 th;             /* 0x0E */
    s32 depth;          /* 0x10: the depth (Z) both corners get; worked out from append_sprite_geometry */
    s32 color;          /* 0x14: the colour (red, green, blue, alpha); worked out from append_sprite_geometry */
    s8 part;            /* 0x18 */
    s8 clut;            /* 0x19 */
    u8 flipU;           /* 0x1A */
    u8 unk1B;
    u8 unk1C;
    u8 flush;           /* 0x1D */
    u8 blend;           /* 0x1E */
    u8 mode;            /* 0x1F */
    void **uvSlots;     /* 0x20 */
} FileBgSprite;

typedef struct {
    u8 pad0[0x20];
    u32 tag[2];
    u32 *buf[2];
    s32 side;
    u32 *cur;
    u8 pad38[0x50 - 0x38];
    u64 *uv[2];
    u8 pad58[0x68 - 0x58];
    s32 scroll;
    u8 pad6C[0x84 - 0x6C];
    s32 count;
} ItemMsgBgDraw;

extern u8 gOptionsVramKind[];
extern FileBgSprite D_006FF860[4];
extern FileBgSprite D_006FFB40;
extern u8 gOpenMenuPage[];
extern u32 flPs2VIF1Control[];

s32 flPS2DmaAddQueue(u32 entry, DmaQueue *q);
void Menu_DrawVirusPicture(void);
void append_background_sprite(FileBgSprite *p);
void func_006AA210(s32 onlySpark);
void draw_screen_tab_strip(void);
void queue_menu_background(s32 onlySpark);

#endif

#else
#ifndef ITEM_MSG_BG_H
#define ITEM_MSG_BG_H

/* Scrolling and packet submission for the item-message and file-screen backgrounds. */

#include "common.h"

typedef struct DmaQueue DmaQueue;

/* A sprite of the background: its screen box, its picture box and how it is blended. */
typedef struct FileBgSprite {
    s16 x;              /* 0x00 */
    s16 y;              /* 0x02 */
    s16 w;              /* 0x04 */
    s16 h;              /* 0x06 */
    s16 u;              /* 0x08 */
    s16 v;              /* 0x0A */
    u16 tw;             /* 0x0C */
    u16 th;             /* 0x0E */
    s32 color;          /* 0x10 */
    s32 depth;          /* 0x14 */
    s8 part;            /* 0x18 */
    s8 clut;            /* 0x19 */
    u8 flipU;           /* 0x1A */
    u8 unk1B;
    u8 unk1C;
    u8 flush;           /* 0x1D */
    u8 blend;           /* 0x1E */
    u8 mode;            /* 0x1F */
    void **uvSlots;     /* 0x20 */
} FileBgSprite;

typedef struct {
    u8 pad0[0x20];
    u32 tag[2];
    u32 *buf[2];
    s32 side;
    u32 *cur;
    u8 pad38[0x50 - 0x38];
    u64 *uv[2];
    u8 pad58[0x68 - 0x58];
    s32 scroll;
    u8 pad6C[0x84 - 0x6C];
    s32 count;
} ItemMsgBgDraw;

extern u8 D_003065D5[];
extern FileBgSprite D_006FF860[4];
extern FileBgSprite D_006FFB40;
extern u8 gOpenMenuPage[];
extern u32 flPs2VIF1Control[];

s32 flPS2DmaAddQueue(u32 entry, DmaQueue *q);
void func_006AAE20(void);
void append_background_sprite(FileBgSprite *p);
void func_006AA210(s32 onlySpark);
void draw_screen_tab_strip(void);
void queue_menu_background(s32 onlySpark);

#endif

#endif
