/* FILE 2 ONLY | menus > title screen > menu_pictures_f2.c */
/* Pictures used when arranging the title screen. */
#include "demoui.h"

/* Title, background, logo and menu choices. */
SpriteBox gTitleSprites[14] = {
    { 50, 96, 540, 256, 0xFFFFFFFF, 0, 0, 512, 256 },
    { 0, 48, 640, 352, 0xFFFFFFFF, 0, 0, 512, 352 },
    { 80, 96, 479, 160, 0xFFFFFFFF, 0, 352, 479, 512 },
    { 156, 400, 336, 16, 0xFFFFFFFF, 0, 384, 336, 400 },
    { 256, 280, 128, 20, 0xFFFFFFFF, 0, 432, 128, 452 },
    { 244, 300, 152, 20, 0xFFFFFFFF, 0, 452, 152, 472 },
    { 252, 320, 136, 20, 0xFFFFFFFF, 256, 456, 392, 476 },
    { 236, 340, 168, 20, 0xFFFFFFFF, 256, 384, 424, 404 },
    { 278, 360, 84, 20, 0xFFFFFFFF, 156, 452, 240, 472 },
    { 256, 380, 128, 20, 0xFFFFFFFF, 128, 432, 256, 452 },
    { 264, 280, 112, 20, 0xFFFFFFFF, 256, 476, 368, 496 },
    { 260, 300, 108, 20, 0xFFFFFFFF, 368, 476, 476, 496 },
    { 244, 340, 152, 20, 0xFFFFFFFF, 0, 472, 152, 492 },
    { 212, 320, 220, 20, 0xFFFFFFFF, 0, 492, 220, 511 },
};

/* Alternate picture for title item 4. */
SpriteBox D_00568A88 __attribute__((aligned(4))) = { 252, 300, 136, 20, 0xFFFFFFFF, 256, 456, 392, 476 };

/* Alternate picture for title item 5. */
SpriteBox D_00568A9C __attribute__((aligned(4))) = { 244, 320, 152, 20, 0xFFFFFFFF, 0, 472, 152, 492 };
