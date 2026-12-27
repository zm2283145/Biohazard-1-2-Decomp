/* FILE 2 ONLY | engine > not sorted yet > own2_f2.c */
/* File 2's own functions of the engine section (no File 1 twin). Names marked as guesses in the symbol list; the rest
   keep their address names until someone works out what they do. */
#include "common.h"
#include "model.h"
#include "vu0.h"
#include "options.h"

extern u8 D_491341[];     /* the voice member playing now */
extern u16 D_47C8F8[];
extern u16 D_490C1C[];

extern s32 *gCurrentUpdatePatch[];
extern s32 *gCurrentUpdatePatchWork[];
extern s32 *gCurrentUpdatePatchInfo[];
extern s32 gUpdatePatch[];
extern s32 gUpdatePatchWork[];
extern s32 gUpdatePatchInfo[];
s32 release_motion_store_pairs();
s32 release_scene_motion_resources();
s32 func_001B1A60();
s32 release_extra_motion_stores();
s32 restore_saved_options_from_block(s32);
s32 copy_game_state_from_block(s32);
s32 Profile_DecodeInPlace();

extern s32 sbuff_idx[];        /* bytes in the send buffer */
extern u8 sbuff[];         /* the sound driver's send buffer (ended by 0xFF) */
extern u8 D_003065CD[];         /* (Options) the language */
extern char ***D_0021EC60[];    /* per language: each text is a list of lines */

extern unsigned char D_0023E440[];
extern unsigned char D_0023F538[];
extern unsigned char D_0023F548[];
extern unsigned char D_0023F5A8[];
extern unsigned char D_0023F5B8[];
extern unsigned char D_0023F600[];
extern unsigned char D_0023F620[];
extern unsigned char D_0023F650[];
extern unsigned char D_0023F680[];
extern unsigned char D_0023F6A0[];
extern unsigned char D_0023F6D0[];
extern unsigned char D_0023F6F0[];
extern unsigned char D_0023F740[];
extern unsigned char D_0023F790[];
extern unsigned char D_0023F7E0[];
extern unsigned char D_0023F810[];
extern unsigned char D_0023F830[];
extern unsigned char D_0023F930[];
extern unsigned char D_0023FFC0[];
extern unsigned char D_0024ADF4[];
extern unsigned char D_0024ADF8[];
extern unsigned char D_0024ADFC[];
extern unsigned char D_0024AE00[];
extern unsigned char D_0024AE04[];
extern unsigned char D_0024AE08[];
extern unsigned char D_0024AE0C[];
extern unsigned char D_0024AE10[];

u8 D_0021BF00[16] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
    255, 0, 0, 0,
};

u8 D_0021BFE0[32] = {
    1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 74,
    75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86,
    87, 88, 89, 90, 91, 92, 177, 0,
};

u8 D_0021C020[64] = {
    12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23,
    24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35,
    36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47,
    48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59,
    60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71,
    72, 73, 0, 0,
};

u8 D_0021C060[64] = {
    0, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103,
    104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115,
    116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127,
    128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 178,
    139, 140, 145, 146, 147, 148, 149, 150, 151, 152, 153, 0,
    0, 0, 0, 0,
};

u8 D_0021C0A0[16] = {
    155, 156, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166,
    167, 168, 169, 170,
};

u32 D_0021C0E0[4] = {
    0x72400C40u, 0xFF03C200u, 0x03FFC0FBu, 0x00000000u,
};

u32 D_0021C0F0[4] = {
    0x098FF082u, 0x00D80DF8u, 0x1C000000u, 0x00000000u,
};

u32 D_0021C100[4] = {
    0xFFFFFFFFu, 0xFFFFFFFFu, 0x03FFFFFFu, 0x00000000u,
};

u8 D_0021C110[80] = {
    26, 255, 255, 255, 255, 24, 25, 255, 255, 255, 47, 83,
    255, 255, 255, 48, 49, 255, 255, 255, 52, 53, 255, 255,
    255, 86, 255, 255, 255, 255, 80, 81, 255, 255, 255, 17,
    255, 255, 255, 255, 56, 255, 255, 255, 255, 50, 255, 255,
    255, 255, 18, 19, 21, 22, 255, 31, 32, 255, 255, 255,
    55, 255, 255, 255, 255, 38, 255, 255, 255, 255, 9, 255,
    255, 255, 255, 1, 255, 255, 255, 255,
};

char D_0023F560[32] = "\202`\202t\202s\202n\202k\202n\202`\202c";

char D_0023F580[32] = "\202l\202d\202l\202n\202q\202x \202b\202`\202q\202c\215\267\215\236\214\373\202P";

char D_0023F5A0[16] =
    "YES\0\0\0\0\0"
    "NO";

u32 D_0023F5B0[4] = {
    0x0000002FU, 0x00000000U, 0x0000A581U, 0x00000000U,
};

unsigned int D_0021D470[12] = {
    (unsigned int)D_0023F538, (unsigned int)D_0023F548, (unsigned int)D_0023F560, (unsigned int)D_0023F580,
    (unsigned int)D_0023F5A0, (unsigned int)D_0023F5A8, (unsigned int)D_0023F5B0, (unsigned int)D_0023F5B8,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

char *D_0021D4A0[4] = {
    "\115\105\115\117\122\131\040\103\101\122\104\215\267\215\236\214\373\045\163\202\314",
    "\042\120\154\141\171\123\164\141\164\151\157\156\040\062\042\220\352\227\160\203"
    "\201\203\202\203\212\201\133\203\112\201\133\203\150\050\070\115\102\051\202\251"
    "\202\347",
    "\203\201\203\103\203\223\203\146\201\133\203\136\202\360\203\215\201\133\203\150"
    "\202\265\202\304\202\242\202\334\202\267\201\102\045\164",
    NULL,
};

char *D_0021D4B0[8] = {
    "\203\107\203\211\201\133\202\252\224\255\220\266\202\265\202\334\202\265\202\275\201\102",
    "\115\105\115\117\122\131\040\103\101\122\104\215\267\215\236\214\373\045\163\202\314",
    "\042\120\154\141\171\123\164\141\164\151\157\156\040\062\042\220\352\227\160\203"
    "\201\203\202\203\212\201\133\203\112\201\133\203\150\050\070\115\102\051\202\251"
    "\202\347",
    "\220\263\202\265\202\255\203\215\201\133\203\150\202\305\202\253\202\334\202\271"
    "\202\361\202\305\202\265\202\275\201\102\045\162",
    NULL,
    NULL,
    NULL,
    NULL,
};

char *D_0021D4D0[4] = {
    "\115\105\115\117\122\131\040\103\101\122\104\215\267\215\236\214\373\045\163\202\311",
    "\042\120\154\141\171\123\164\141\164\151\157\156\040\062\042\220\352\227\160\203"
    "\201\203\202\203\212\201\133\203\112\201\133\203\150\050\070\115\102\051\202\252",
    "\215\267\202\263\202\352\202\304\202\242\202\334\202\271\202\361\201\102\045\162",
    NULL,
};

char *D_0021D4E0[4] = {
    "\115\105\115\117\122\131\040\103\101\122\104\215\267\215\236\214\373\045\163\202\314",
    "\042\120\154\141\171\123\164\141\164\151\157\156\040\062\042\220\352\227\160\203"
    "\201\203\202\203\212\201\133\203\112\201\133\203\150\050\070\115\102\051\202\315",
    "\203\164\203\110\201\133\203\175\203\142\203\147\202\263\202\352\202\304\202\242"
    "\202\334\202\271\202\361\201\102\045\162",
    NULL,
};

char *D_0021D4F0[4] = {
    "\115\105\115\117\122\131\040\103\101\122\104\215\267\215\236\214\373\045\163\202\314",
    "\042\120\154\141\171\123\164\141\164\151\157\156\040\062\042\220\352\227\160\203"
    "\201\203\202\203\212\201\133\203\112\201\133\203\150\050\070\115\102\051\202\311"
    "\202\315",
    "\203\201\203\103\203\223\203\146\201\133\203\136\202\252\202\240\202\350\202\334"
    "\202\271\202\361\201\102\045\162",
    NULL,
};

char *D_0021D500[4] = {
    "\115\105\115\117\122\131\040\103\101\122\104\215\267\215\236\214\373\045\163\202\314",
    "\042\120\154\141\171\123\164\141\164\151\157\156\040\062\042\220\352\227\160\203"
    "\201\203\202\203\212\201\133\203\112\201\133\203\150\050\070\115\102\051\202\311",
    "\203\101\203\116\203\132\203\130\202\265\202\304\202\242\202\334\202\267\201\102\045\164",
    NULL,
};

char *D_0021D510[4] = {
    "\115\105\115\117\122\131\040\103\101\122\104\215\267\215\236\214\373\045\163\202\314",
    "\042\120\154\141\171\123\164\141\164\151\157\156\040\062\042\220\352\227\160\203"
    "\201\203\202\203\212\201\133\203\112\201\133\203\150\050\070\115\102\051\202\314",
    "\203\101\203\116\203\132\203\130\202\311\216\270\224\163\202\265\202\334\202\265"
    "\202\275\201\102\045\162",
    NULL,
};

char *D_0021D520[8] = {
    "\115\105\115\117\122\131\040\103\101\122\104\215\267\215\236\214\373\045\163\202\314",
    "\042\120\154\141\171\123\164\141\164\151\157\156\040\062\042\220\352\227\160\203"
    "\201\203\202\203\212\201\133\203\112\201\133\203\150\050\070\115\102\051\202\311"
    "\202\315",
    "\203\201\203\103\203\223\203\146\201\133\203\136\202\252\202\240\202\350\202\334"
    "\202\271\202\361\201\102",
    "\220\126\213\113\215\354\220\254\202\265\202\334\202\267\202\251\201\110",
    NULL,
    NULL,
    NULL,
    NULL,
};

char *D_0021D540[4] = {
    "\115\105\115\117\122\131\040\103\101\122\104\215\267\215\236\214\373\045\163\202\314",
    "\042\120\154\141\171\123\164\141\164\151\157\156\040\062\042\220\352\227\160\203"
    "\201\203\202\203\212\201\133\203\112\201\133\203\150\050\070\115\102\051\202\311",
    "\203\201\203\103\203\223\203\146\201\133\203\136\202\360\220\126\213\113\215\354"
    "\220\254\222\206\202\305\202\267\201\102\045\164",
    NULL,
};

char *D_0021D550[4] = {
    "\203\201\203\103\203\223\203\146\201\133\203\136\202\252\224\152\221\271\202\265"
    "\202\304\202\242\202\334\202\267\201\102",
    "\220\263\202\265\202\255\203\215\201\133\203\150\202\305\202\253\202\334\202\271"
    "\202\361\202\305\202\265\202\275\201\102\045\162",
    NULL,
    NULL,
};

char D_0023F950[32] = "\203t\203H\201[\203}\203b\203g\202\265\202\334\202\267\202\251\201H";

unsigned int D_0021D560[8] = {
    (unsigned int)D_0023F600, (unsigned int)D_0023F740, (unsigned int)D_0023F930, (unsigned int)D_0023F950,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

char D_0023F970[48] = "\"PlayStation 2\"\220\352\227p\203\201\203\202\203\212\201[\203J\201[\203h(8MB)"
    "\202\360";

char D_0023F9A0[32] = "\203t\203H\201[\203}\203b\203g\222\206\202\305\202\267\201B%t";

unsigned int D_0021D580[4] = {
    (unsigned int)D_0023F600, (unsigned int)D_0023F970, (unsigned int)D_0023F9A0, 0x00000000U,
};

char D_0023F9C0[48] = "\220\263\202\265\202\255\203t\203H\201[\203}\203b\203g\202\305\202\253\202\334"
    "\202\271\202\361\202\305\202\265\202\275\201B%r";

unsigned int D_0021D590[8] = {
    (unsigned int)D_0023F680, (unsigned int)D_0023F600, (unsigned int)D_0023F970, (unsigned int)D_0023F9C0,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

char D_0023FA30[48] = "\202\267\202\305\202\311\203\201\203C\203\223\203f\201[\203^\202\252\221\266"
    "\215\335\202\265\202\334\202\267\201B";

char D_0023FA60[32] = "\217\343\217\221\202\253\202\265\202\304\202\340\202\346\202\353\202\265\202"
    "\242\202\305\202\267\202\251\201H";

unsigned int D_0021D5B0[8] = {
    (unsigned int)D_0023F600, (unsigned int)D_0023F790, (unsigned int)D_0023FA30, (unsigned int)D_0023FA60,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

char D_0023FA80[48] = "\203\201\203C\203\223\203f\201[\203^\202\360\203Z\201[\203u\202\265\202\304\202"
    "\242\202\334\202\267\201B%t";

unsigned int D_0021D5D0[4] = {
    (unsigned int)D_0023F600, (unsigned int)D_0023F7E0, (unsigned int)D_0023FA80, 0x00000000U,
};

char D_0023FAD0[48] = "\220\263\202\265\202\255\203Z\201[\203u\202\305\202\253\202\334\202\271\202\361"
    "\202\305\202\265\202\275\201B%r";

unsigned int D_0021D5E0[8] = {
    (unsigned int)D_0023F680, (unsigned int)D_0023F600, (unsigned int)D_0023F7E0, (unsigned int)D_0023FAD0,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

char D_0023FB00[32] = "\217\\\225\252\202\310\213\363\202\253\227e\227\312\202\252\202\240\202\350\202"
    "\334\202\271\202\361\201B";

char D_0023FB20[48] = "\202\261\202\314\203Q\201[\203\200\202\314\203\201\203C\203\223\203f\201[\203^"
    "\202\360\203Z\201[\203u\202\267\202\351\202\311\202\315";

char D_0023FB50[40] = "%a\202j\202a\210\310\217\343\202\314\213\363\202\253\227e\227\312\202\252\225K"
    "\227v\202\305\202\267\201B%r";

unsigned int D_0021D600[8] = {
    (unsigned int)D_0023F600, (unsigned int)D_0023F7E0, (unsigned int)D_0023FB00, (unsigned int)D_0023FB20,
    (unsigned int)D_0023FB50, 0x00000000U, 0x00000000U, 0x00000000U,
};

char D_0023FB78[] = "\201@\201@\201@\201@";

char D_0023FB90[48] = "\201@\201@\210\310\211\272\202\314\203f\201[\203^\202\305\203Q\201[\203\200\202"
    "\314\221\261\202\253\202\360\215s\202\242\202\334\202\267\202\251\201H";

char D_0023FBC0[32] = "\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@";

unsigned int D_0021D620[4] = {
    (unsigned int)D_0023FB78, (unsigned int)D_0023FB90, (unsigned int)D_0023FBC0, 0x00000000U,
};

char D_0023FBE0[32] = "\202l\202d\202l\202n\202q\202x \202b\202`\202q\202c\215\267\215\236\214\373%s"
    "\202\314";

char D_0023FC00[48] = "\203\201\203\202\203\212\201[\203J\201[\203h(PS2)\202\326\203e\203X\203g\217"
    "\221\202\253\215\236\202\335\222\206\202\305\202\267\201c";

unsigned int D_0021D630[4] = {
    (unsigned int)D_0023FBE0, (unsigned int)D_0023FC00, 0x00000000U, 0x00000000U,
};

unsigned int D_0021D640[8] = {
    (unsigned int)D_0023F680, (unsigned int)D_0023F600, (unsigned int)D_0023F620, (unsigned int)D_0023F6A0,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

char D_0023FC60[48] = "MEMORY CARD\215\267\215\236\214\373%s\202\311\215\267\202\263\202\352\202\304"
    "\202\242\202\334\202\271\202\361\201B";

char D_0023FC90[48] = "%a\202j\202a\210\310\217\343\202\314\213\363\202\253\227e\227\312\202\252\225K"
    "\227v\202\305\202\267\201B";

char D_0023FCC0[32] = "\202\261\202\314\202\334\202\334\203Q\201[\203\200\202\360\216n\202\337\202\334"
    "\202\267\202\251\201H";

unsigned int D_0021D660[8] = {
    (unsigned int)D_0023F6F0, (unsigned int)D_0023FC60, (unsigned int)D_0023FB20, (unsigned int)D_0023FC90,
    (unsigned int)D_0023FCC0, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_0021D680[8] = {
    (unsigned int)D_0023F600, (unsigned int)D_0023F7E0, (unsigned int)D_0023FB00, (unsigned int)D_0023FB20,
    (unsigned int)D_0023FC90, (unsigned int)D_0023FCC0, 0x00000000U, 0x00000000U,
};

unsigned int D_0021D6A0[4] = {
    (unsigned int)D_0023F600, (unsigned int)D_0023F7E0, (unsigned int)D_0023F810, 0x00000000U,
};

char D_0023FD20[32] = "\203\201\203C\203\223\203f\201[\203^\202\360\203Z\201[\203u\202\265\202\334\202"
    "\267\202\251\201H";

unsigned int D_0021D6B0[4] = {
    (unsigned int)D_0023F600, (unsigned int)D_0023F7E0, (unsigned int)D_0023FD20, 0x00000000U,
};

char D_0023FD40[32] = "\203\201\203C\203\223\203f\201[\203^\202\360\203\215\201[\203h\202\265\202\334"
    "\202\267\202\251\201H";

unsigned int D_0021D6C0[4] = {
    (unsigned int)D_0023F600, (unsigned int)D_0023F620, (unsigned int)D_0023FD40, 0x00000000U,
};

unsigned int D_0021D6D0[4] = {
    (unsigned int)D_0023F600, (unsigned int)D_0023F7E0, (unsigned int)D_0023FA80, 0x00000000U,
};

unsigned int D_0021D6E0[8] = {
    (unsigned int)D_0023F680, (unsigned int)D_0023F600, (unsigned int)D_0023F7E0, (unsigned int)D_0023FAD0,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_0021D700[4] = {
    (unsigned int)D_0023F600, (unsigned int)D_0023F620, (unsigned int)D_0023F650, 0x00000000U,
};

char D_0023FD80[48] = "\221O\215\354\201uOUTBREAK\201v\202\314\203\201\203C\203\223\203f\201[\203^\202\360";

char D_0023FDB0[32] = "\203\215\201[\203h\202\265\202\304\202\242\202\334\202\267\201B%t";

unsigned int D_0021D710[8] = {
    (unsigned int)D_0023F600, (unsigned int)D_0023F620, (unsigned int)D_0023FD80, (unsigned int)D_0023FDB0,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

char D_0023FDD0[32] = "\203\215\201[\203h\202\305\202\253\202\334\202\271\202\361\202\305\202\265\202"
    "\275\201B";

char D_0023FDF0[48] = "\221O\215\354\201uOUTBREAK\201v\202\314\203\201\203C\203\223\203f\201[\203^\202"
    "\252\202\240\202\350\202\334\202\271\202\361\201B";

char D_0023FE20[48] = "MEMORY CARD\215\267\215\236\214\373%s\202\311\221O\215\354\201uOUTBREAK\201v"
    "\202\314";

char D_0023FE50[32] = "\203\201\203C\203\223\203f\201[\203^\202\252\203Z\201[\203u\202\263\202\352\202"
    "\304\202\242\202\351";

char D_0023FE70[32] = "\215\267\202\265\202\304\202\255\202\276\202\263\202\242\201B%r";

unsigned int D_0021D730[12] = {
    (unsigned int)D_0023FDD0, (unsigned int)D_0023F600, (unsigned int)D_0023F790, (unsigned int)D_0023FDF0,
    (unsigned int)D_0023E440, (unsigned int)D_0023FE20, (unsigned int)D_0023FE50, (unsigned int)D_0023F970,
    (unsigned int)D_0023FE70, 0x00000000U, 0x00000000U, 0x00000000U,
};

char D_0023FE90[32] = "\215\267\202\263\202\352\202\304\202\242\202\334\202\271\202\361\201B";

unsigned int D_0021D760[12] = {
    (unsigned int)D_0023F6D0, (unsigned int)D_0023F6F0, (unsigned int)D_0023FE90, (unsigned int)D_0023E440,
    (unsigned int)D_0023FE20, (unsigned int)D_0023FE50, (unsigned int)D_0023F970, (unsigned int)D_0023FE70,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

char D_0023FEB0[48] = "\221O\215\354\201uOUTBREAK\201v\202\314\203\201\203C\203\223\203f\201[\203^\202\252";

char D_0023FEE0[32] = "\224j\221\271\202\265\202\304\202\242\202\334\202\267\201B";

unsigned int D_0021D790[4] = {
    (unsigned int)D_0023FEB0, (unsigned int)D_0023FEE0, (unsigned int)D_0023F6A0, 0x00000000U,
};

char D_0023FF00[32] = "\203Z\201[\203u\202\265\202\304\202\242\202\334\202\267\201B%t";

unsigned int D_0021D7A0[8] = {
    (unsigned int)D_0023F600, (unsigned int)D_0023F7E0, (unsigned int)D_0023FD80, (unsigned int)D_0023FF00,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

char D_0023FF20[40] = "\202\267\202\305\202\311\221O\215\354\201uOUTBREAK\201v\202\314\203\201\203C"
    "\203\223\203f\201[\203^\202\252";

char D_0023FF48[] = "\221\266\215\335\202\265\202\334\202\267\201B";

unsigned int f2_D_0021D7C0[8] = {
    (unsigned int)D_0023F600, (unsigned int)D_0023F790, (unsigned int)D_0023FF20, (unsigned int)D_0023FF48,
    (unsigned int)D_0023FA60, 0x00000000U, 0x00000000U, 0x00000000U,
};

char D_0023FF60[32] = "\203Q\201[\203\200\203o\201[\203W\203\207\203\223\203`\203F\203b\203N\222\206"
    "\202\305\202\267";

char D_0023FF80[32] = "\202\265\202\316\202\347\202\255\202\250\202\334\202\277\202\255\202\276\202"
    "\263\202\242\201B";

unsigned int D_0021D7E0[8] = {
    (unsigned int)D_0023FF60, (unsigned int)D_0023FF80, (unsigned int)D_0023E440, (unsigned int)D_0023F600,
    (unsigned int)D_0023F7E0, (unsigned int)D_0023F810, 0x00000000U, 0x00000000U,
};

char D_0023FFA0[32] = "\203l\203b\203g\203\217\201[\203N\220\332\221\261\202\360\222\206\216~\202\265"
    "\202\304";

unsigned int D_0021D800[4] = {
    (unsigned int)D_0023FFA0, (unsigned int)D_0023FFC0, 0x00000000U, 0x00000000U,
};

char D_0023FFE0[48] = "\203\201\203C\203\223\203f\201[\203^\202\252\214\251\202\302\202\251\202\350"
    "\202\334\202\271\202\361\202\305\202\265\202\275\201B";

char D_00240010[48] = "\203Q\201[\203\200\203o\201[\203W\203\207\203\223\202\252\215X\220V\202\263\202"
    "\352\202\304\202\242\202\351\202\275\202\337\202\311";

char D_00240040[64] = "\203\201\203C\203\223\203f\201[\203^\202\252\202\310\202\242\202\306\203I\203"
    "\223\203\211\203C\203\223\203v\203\214\203C\202\252\202\305\202\253\202\334\202\271\202\361\201B";

unsigned int D_0021D810[8] = {
    (unsigned int)D_0023FFE0, (unsigned int)D_0023E440, (unsigned int)D_00240010, (unsigned int)D_00240040,
    (unsigned int)D_0023E440, (unsigned int)D_0023FFA0, (unsigned int)D_0023FFC0, 0x00000000U,
};

char D_00240080[32] = "\224\262\202\253\215\267\202\265\202\263\202\352\202\334\202\265\202\275\201B%r";

unsigned int D_0021D830[4] = {
    (unsigned int)D_0023F600, (unsigned int)D_0023F6F0, (unsigned int)D_00240080, 0x00000000U,
};

unsigned int D_0021D840[8] = {
    (unsigned int)D_0023F680, (unsigned int)D_0023F600, (unsigned int)D_0023F620, (unsigned int)D_0023F6A0,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

char D_002400A0[32] = "\203\201\203C\203\223\203f\201[\203^\202\360\203Z\201[\203u\202\271\202\270\202\311";

char D_002400C0[48] = "\203Q\201[\203\200\202\360\217I\227\271\202\265\202\304\202\340\202\346\202\353"
    "\202\265\202\242\202\305\202\267\202\251\201H";

char D_002400F0[32] = "\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@";

unsigned int f2_D_0021D860[4] = {
    (unsigned int)D_002400A0, (unsigned int)D_002400C0, (unsigned int)D_002400F0, 0x00000000U,
};

char D_00240110[32] = "\203A\203N\203Z\203X\202\311\216\270\224s\202\265\202\334\202\265\202\275\201B";

unsigned int D_0021D870[8] = {
    (unsigned int)D_0023F600, (unsigned int)D_0023F830, (unsigned int)D_00240110, (unsigned int)D_0023FCC0,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

char D_00240130[32] = "\217I\227\271\202\265\202\304\202\340\202\346\202\353\202\265\202\242\202\305"
    "\202\267\202\251\201H";

char D_00240150[16] = "\201@\201@\201@\201@\201@\201@\201@";

unsigned int D_0021D890[4] = {
    (unsigned int)D_002400A0, (unsigned int)D_00240130, (unsigned int)D_00240150, 0x00000000U,
};

char D_00240160[32] = "\203\201\203C\203\223\203f\201[\203^\202\360\203\215\201[\203h\202\271\202\270"
    "\202\311";

unsigned int D_0021D8A0[4] = {
    (unsigned int)D_00240160, (unsigned int)D_00240130, (unsigned int)D_00240150, 0x00000000U,
};

char D_00240180[32] = "\220\263\202\265\202\255\203\215\201[\203h\202\305\202\253\202\334\202\271\202"
    "\361\202\305\202\265\202\275\201B";

unsigned int D_0021D8B0[8] = {
    (unsigned int)D_0023F680, (unsigned int)D_0023F600, (unsigned int)D_0023F620, (unsigned int)D_00240180,
    (unsigned int)D_0023FCC0, 0x00000000U, 0x00000000U, 0x00000000U,
};

char D_002401A0[32] = "\210\310\211\272\202\314\203f\201[\203^\202\252\221\266\215\335\202\265\202\334"
    "\202\267\201B";

unsigned int D_0021D8D0[8] = {
    (unsigned int)D_0023F600, (unsigned int)D_0023F790, (unsigned int)D_002401A0, (unsigned int)D_0023FA60,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_0021D8F0[4] = {
    (unsigned int)D_0023F600, (unsigned int)D_0023F7E0, (unsigned int)D_0023FF00, 0x00000000U,
};

char D_002401C0[40] = "\203V\203i\203\212\203I\202\314\203Z\201[\203u\203f\201[\203^\202\252\202\240"
    "\202\350\202\334\202\271\202\361\201B%r";

unsigned int f2_D_0021D900[4] = {
    (unsigned int)D_0023E440, (unsigned int)D_002401C0, 0x00000000U, 0x00000000U,
};

char D_002401E8[] = "\223\357\210\325\223x\201@\201@\201@\201F";

char D_002401F8[] = "\203\202\201[\203h\202P\201@\201@\201F";

char D_00240208[] = "\203\202\201[\203h\202Q\201@\201@\201F";

char D_00240218[] = "\203V\203i\203\212\203I\226\274\201@\201F";

char D_00240228[] = "\225\224\211\256\226\274\201@\201@\201@\201F";

char D_00240238[] = "\203L\203\203\203\211\203N\203^\201[\201F";

char D_00240248[] = "\203^\203C\203\200\201@\201@\201@\201F";

unsigned int D_0021D910[8] = {
    (unsigned int)D_002401E8, (unsigned int)D_002401F8, (unsigned int)D_00240208, (unsigned int)D_00240218,
    (unsigned int)D_00240228, (unsigned int)D_00240238, (unsigned int)D_00240248, 0x00000000U,
};

char D_00240260[32] = "\221O\215\354\201uOUTBREAK\201v\202\314";

char D_00240280[32] = "COLLECTION\203\202\201[\203h\202\314\203f\201[\203^\202\360";

char D_002402A0[32] = "FILE 2\202\311\210\370\202\253\214p\202\254\202\334\202\265\202\275\201B%r";

unsigned int D_0021D930[4] = {
    (unsigned int)D_00240260, (unsigned int)D_00240280, (unsigned int)D_002402A0, 0x00000000U,
};

char D_002402C0[48] = "FILE 2\202\314COLLECTION\203\202\201[\203h\202\314\203f\201[\203^\202\360";

char D_002402F0[32] = "\221O\215\354\201uOUTBREAK\201v\202\314\203f\201[\203^\202\311";

char D_00240310[32] = "\210\370\202\253\214p\202\254\202\334\202\265\202\275\201B%r";

unsigned int D_0021D940[4] = {
    (unsigned int)D_002402C0, (unsigned int)D_002402F0, (unsigned int)D_00240310, 0x00000000U,
};

char D_00240330[32] = "\224\262\202\253\215\267\202\265\202\263\202\352\202\334\202\265\202\275\201B";

char D_00240350[48] = "\203f\201[\203^\202\314\210\370\214p\202\254\202\360\222\206\216~\202\265\202"
    "\334\202\265\202\275\201B%r";

unsigned int D_0021D950[6] = {
    (unsigned int)D_0023F600, (unsigned int)D_0023F6F0, (unsigned int)D_00240330, (unsigned int)D_00240350,
    0x00000000U, 0x00000000U,
};

char D_00240380[48] = "\202\261\202\261\202\334\202\305\202\314\203v\203\214\203C\217\363\213\265\202"
    "\360\213L\230^\201i\203Z\201[\203u\201j\202\265\202\334\202\267\202\251\201H";

unsigned int D_0021D968[3] = {
    (unsigned int)D_00240380, (unsigned int)D_0023FBC0, 0x00000000U,
};

char D_002403B0[48] = "\201\246\203Z\201[\203u\202\360\215s\202\244\202\306\201A\203V\203i\203\212\203"
    "I\202\314\203Z\201[\203u\203f\201[\203^\202\315";

char D_002403E0[32] = "\217\343\217\221\202\253\202\263\202\352\202\334\202\267\201B";

unsigned int D_0021D978[3] = {
    (unsigned int)D_002403B0, (unsigned int)D_002403E0, 0x00000000U,
};

char D_00240400[48] = "\"PlayStation 2\"\220\352\227p\203\201\203\202\203\212\201[\203J\201[\203h(8MB)"
    "\202\342";

char D_00240430[48] = "\203R\203\223\203g\203\215\201[\203\211\202\360\224\262\202\253\215\267\202\265"
    "\202\265\202\275\202\350\201A\226{\221\314\202\314\223d\214\271\202\360";

char D_00240460[48] = "\220\330\202\301\202\275\202\350\202\340\202\265\202\255\202\315\203\212\203Z"
    "\203b\203g\202\265\202\310\202\242\202\305\211\272\202\263\202\242\201B";

unsigned int D_0021D990[8] = {
    (unsigned int)D_0023E440, (unsigned int)D_00240400, (unsigned int)D_00240430, (unsigned int)D_00240460,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

char D_0023F5C0[64] = "\202\307\202\277\202\347\202\314\202l\202d\202l\202n\202q\202x \202b\202`\202q"
    "\202c\215\267\215\236\214\373\202\360\216g\227p\202\265\202\334\202\267\202\251\201H";

unsigned int D_002494C8[2] = {
    (unsigned int)D_0023F5C0, 0x00000000U,
};

char D_0023F910[32] = "\220\263\202\265\202\255\215\354\220\254\202\305\202\253\202\334\202\271\202"
    "\361\202\305\202\265\202\275\201B%r";

unsigned int D_002494D0[2] = {
    (unsigned int)D_0023F910, 0x00000000U,
};

char D_0023F9F0[32] = "\202\307\202\314\203t\203@\203C\203\213\202\360\203\215\201[\203h\202\265\202"
    "\334\202\267\202\251\201H";

unsigned int D_002494D8[2] = {
    (unsigned int)D_0023F9F0, 0x00000000U,
};

char D_0023FA10[32] = "\202\307\202\314\203t\203@\203C\203\213\202\311\203Z\201[\203u\202\265\202\334"
    "\202\267\202\251\201H";

unsigned int D_002494E0[2] = {
    (unsigned int)D_0023FA10, 0x00000000U,
};

char D_0023FAB0[32] = "\203Z\201[\203u\202\252\217I\227\271\202\265\202\334\202\265\202\275\201B%r";

unsigned int D_002494E8[2] = {
    (unsigned int)D_0023FAB0, 0x00000000U,
};

char D_0023FC30[48] = "\203\201\203C\203\223\203f\201[\203^\202\314\203\215\201[\203h\202\252\217I\227"
    "\271\202\265\202\334\202\265\202\275\201B";

unsigned int D_002494F0[2] = {
    (unsigned int)D_0023FC30, 0x00000000U,
};

char D_0023FCE0[32] = "\n\211\275\202\251\203{\203^\203\223\202\360\211\237\202\265\202\304\202\255"
    "\202\276\202\263\202\242\201B";

unsigned int D_002494F8[2] = {
    (unsigned int)D_0023FCE0, 0x00000000U,
};

char D_0023FD00[32] = "\203\215\201[\203h\202\252\217I\227\271\202\265\202\334\202\265\202\275\201B%r";

unsigned int D_00249500[2] = {
    (unsigned int)D_0023FD00, 0x00000000U,
};

char D_0023FD60[32] = "\203Z\201[\203u\202\252\217I\227\271\202\265\202\334\202\265\202\275\201B";

unsigned int D_00249508[2] = {
    (unsigned int)D_0023FD60, 0x00000000U,
};

unsigned int D_00249510[2] = {
    (unsigned int)D_0023FD60, 0x00000000U,
};

unsigned int D_00249518[2] = {
    (unsigned int)D_00240350, 0x00000000U,
};

unsigned int D_0021D9B0[76] = {
    (unsigned int)D_0024ADF4, (unsigned int)D_0021D470, (unsigned int)D_002494C8, (unsigned int)D_0021D4A0,
    (unsigned int)D_0021D4B0, (unsigned int)D_0021D4D0, (unsigned int)D_0021D4E0, (unsigned int)D_0021D4F0,
    (unsigned int)D_0021D500, (unsigned int)D_0021D510, (unsigned int)D_0021D520, (unsigned int)D_0021D540,
    (unsigned int)D_0021D550, (unsigned int)D_002494D0, (unsigned int)D_0021D560, (unsigned int)D_0021D580,
    (unsigned int)D_0021D590, (unsigned int)D_002494D8, (unsigned int)D_002494E0, (unsigned int)D_0021D5B0,
    (unsigned int)D_0021D5D0, (unsigned int)D_002494E8, (unsigned int)D_0021D5E0, (unsigned int)D_0021D600,
    (unsigned int)D_0021D620, (unsigned int)D_0021D630, (unsigned int)D_002494F0, (unsigned int)D_0021D640,
    (unsigned int)D_0021D660, (unsigned int)D_0021D680, (unsigned int)D_0021D6A0, (unsigned int)D_002494F8,
    (unsigned int)D_00249500, (unsigned int)D_0021D6B0, (unsigned int)D_0021D6C0, (unsigned int)D_0021D6D0,
    (unsigned int)D_00249508, (unsigned int)D_0021D6E0, (unsigned int)D_0021D700, (unsigned int)D_0021D710,
    (unsigned int)D_0021D730, (unsigned int)D_0021D760, (unsigned int)D_0021D790, (unsigned int)D_0021D7A0,
    (unsigned int)f2_D_0021D7C0, (unsigned int)D_0021D7E0, (unsigned int)D_0021D800,
    (unsigned int)D_0021D810, (unsigned int)D_0021D830, (unsigned int)D_0024ADF8, (unsigned int)D_0024ADFC,
    (unsigned int)D_0024AE00, (unsigned int)D_0021D840, (unsigned int)f2_D_0021D860,
    (unsigned int)D_0021D870, (unsigned int)D_0021D890, (unsigned int)D_0021D8A0, (unsigned int)D_0021D8B0,
    (unsigned int)D_0021D8D0, (unsigned int)D_0021D8F0, (unsigned int)D_0024AE04, (unsigned int)D_0024AE08,
    (unsigned int)D_0024AE0C, (unsigned int)D_00249510, (unsigned int)f2_D_0021D900,
    (unsigned int)D_0021D910, (unsigned int)D_0021D930, (unsigned int)D_0021D940, (unsigned int)D_0021D950,
    (unsigned int)D_00249518, (unsigned int)D_0024AE10, (unsigned int)D_0021D968, (unsigned int)D_0021D978,
    (unsigned int)D_0021D990, 0x00000000U, 0x00000000U,
};

u32 f2_D_0021E790[16] = {
    0x0000007AU, 0x000000E8U, 0x00000000U, 0x00000001U, 0x000000F8U, 0x00000136U, 0x00000002U, 0xFFFFFFFFU,
    0x0000013AU, 0x000001B9U, 0x00000003U, 0x00000004U, 0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU,
};

u32 D_0021E7D0[12] = {
    0x0000005CU, 0x000000BAU, 0x00000005U, 0x00000006U, 0x000000C2U, 0x00000137U, 0x00000007U, 0x00000008U,
    0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU,
};

u32 D_0021E800[28] = {
    0x00000140U, 0x00000163U, 0x00000009U, 0xFFFFFFFFU, 0x0000016BU, 0x000001AEU, 0x0000000AU, 0x0000000BU,
    0x000001B8U, 0x000001EDU, 0x0000000CU, 0xFFFFFFFFU, 0x000001F2U, 0x0000023DU, 0x0000000DU, 0xFFFFFFFFU,
    0x00000251U, 0x000002DDU, 0x0000000EU, 0x0000000FU, 0x000002E7U, 0x00000323U, 0x00000010U, 0xFFFFFFFFU,
    0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU,
};

u32 D_0021E870[16] = {
    0x000000AEU, 0x0000011BU, 0x00000011U, 0x00000012U, 0x00000192U, 0x000001CFU, 0x00000013U, 0x00000014U,
    0x00000222U, 0x0000025DU, 0x00000015U, 0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU,
};

u32 D_0021E8B0[12] = {
    0x0000008EU, 0x00000110U, 0x00000016U, 0x00000017U, 0x00000118U, 0x0000014DU, 0x00000018U, 0xFFFFFFFFU,
    0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU,
};

u32 D_0021E8E0[20] = {
    0x0000007FU, 0x000000C9U, 0x00000019U, 0xFFFFFFFFU, 0x000000D0U, 0x0000013BU, 0x0000001AU, 0x0000001BU,
    0x000001F9U, 0x00000242U, 0x0000001CU, 0xFFFFFFFFU, 0x000002C4U, 0x00000314U, 0x0000001DU, 0x0000001EU,
    0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU,
};

u32 D_0021E930[16] = {
    0x0000027EU, 0x000002CFU, 0x0000001FU, 0xFFFFFFFFU, 0x000002DEU, 0x00000356U, 0x00000020U, 0x00000021U,
    0x0000035BU, 0x000003ABU, 0x00000022U, 0x00000023U, 0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU,
};

u32 D_0021E970[12] = {
    0x0000027FU, 0x000002F5U, 0x00000024U, 0x00000025U, 0x000002FDU, 0x0000031DU, 0x00000026U, 0x00000027U,
    0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU,
};

u32 D_0021E9A0[20] = {
    0x00000035U, 0x00000131U, 0x00000028U, 0x00000029U, 0x00000138U, 0x0000018AU, 0x0000002AU, 0xFFFFFFFFU,
    0x00000191U, 0x0000029AU, 0x0000002BU, 0x0000002CU, 0x000002A2U, 0x000003C5U, 0x0000002DU, 0x0000002EU,
    0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU,
};

s32 *D_0021E9F0[12] = {
    (s32 *)f2_D_0021E790, (s32 *)D_0021E7D0, (s32 *)D_0021E800, (s32 *)D_0021E870, (s32 *)D_0021E8B0,
    (s32 *)D_0021E8E0, (s32 *)D_0021E930, (s32 *)D_0021E970, (s32 *)D_0021E9A0, NULL, NULL, NULL,
};

char ***D_0021EC60[8] = { (char ***)D_0021D9B0 };

char D_00243500[64] = "\203A\203i\203\215\203O\203R\203\223\203g\203\215\201[\203\211\201iDUALSHOCK 2"
    "\201j\202\252\220\332\221\261\202\263\202\352\202\304\202\242\202\334\202\271\202\361\201B";

char D_00243540[64] = "\203R\203\223\203g\203\215\201[\203\211\222[\216q\202P\202\311\203A\203i\203"
    "\215\203O\203R\203\223\203g\203\215\201[\203\211\201iDUALSHOCK 2\201j\202\360";

char D_00243580[64] = "\220\263\202\265\202\255\220\332\221\261\202\265\202\310\202\250\202\265\202"
    "\304\202\251\202\347\201A\201Z\203{\203^\203\223\202\360\211\237\202\265\202\304\202\255\202\276"
    "\202\263\202\242\201B";

char *D_0021F0A0[4] = {
    (char *)D_00243500, (char *)D_00243540, (char *)D_00243580, NULL,
};

char D_0023DDB0[16] = "vo%03d%02d.afs";

char D_00247948[] = "weapon%02d";

u8 D_0021C000[32] = {
    0, 2, 4, 6, 8, 0x0A, 0x0E, 0x12, 0x0B, 0x0F, 0x13, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F,
    0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0,
};

unsigned char D_0023FFC0[32] = {
    0x83, 0x5E, 0x83, 0x43, 0x83, 0x67, 0x83, 0x8B, 0x89, 0xE6, 0x96, 0xCA, 0x82, 0xC9, 0x96, 0xDF, 0x82, 0xE8, 0x82,
    0xDC, 0x82, 0xB7, 0x82, 0xA9, 0x81, 0x48, 0, 0, 0, 0, 0, 0,
};

/* Releases the extra, paired and scene motion stores and the resources tied to them.
   File 2 only. */
void release_all_motion_resources(void) {
    func_001B1A60();
    release_extra_motion_stores();
    release_motion_store_pairs();
    release_scene_motion_resources();
}

/* Points the three update patch pointers at their default areas.
   File 2 only. */
void reset_update_patch_pointers(void) {
    gCurrentUpdatePatch[0] = gUpdatePatch;
    gCurrentUpdatePatchWork[0] = gUpdatePatchWork;
    gCurrentUpdatePatchInfo[0] = gUpdatePatchInfo;
}

/* Verifies a save block and, when it is valid, restores two sections of it; returns -1 when the check fails.
   File 2 only. */
s32 verify_and_restore_save_sections(void *arg0) {
    s32 base;

    base = *(s32 *)((u8 *)arg0 + 0xEC);
    if (Profile_DecodeInPlace(base, 0x2030, *(s32 *)((u8 *)arg0 + 0x20)) < 0) {
        return -1;
    }
    restore_saved_options_from_block(base + 0x10);
    copy_game_state_from_block(base + 0x30);
    return 0;
}

/* Sets bit n of a bit array.
   File 2 only. */
static void set_bit_in_array(u32 *bits, s32 n) {
    bits[n >> 5] |= 1 << (n & 0x1F);
}

/* Returns text n of the save screens, in the current language.
   File 2 only. */
char **get_save_screen_text(s32 n) {
    return D_0021EC60[D_003065CD[0]][n];
}

extern char *D_0021F0A0[];
void set_font_square_size(s32 a);
void set_active_font_packed_rgba(u32 color);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_text_no_shadow(s32 a);
void draw_text_at_cursor(char *s);

/* Where the list of text lines goes, and how tall a line is. */
#ifdef VERSION_F2_PAL
#define TEXT_LIST_LEFT 0x3C
#define TEXT_LIST_TOP 0x28
#define TEXT_LIST_LINE 0x12
#else
#define TEXT_LIST_LEFT 0x1E
#define TEXT_LIST_TOP 0xB4
#define TEXT_LIST_LINE 0x14
#endif

/* Draws the list D_0021F0A0 (ends at a NULL) as 20-pixel lines from y = 180 at x = 30.
   File 2 only. */
void draw_text_list_fixed_lines(void) {
    char **p;
    s32 y;

    set_font_square_size(TEXT_LIST_LINE);
    set_active_font_packed_rgba(0x80808080);
    set_text_no_shadow(1);
    p = D_0021F0A0;
    y = TEXT_LIST_TOP;
    while (*p != NULL) {
        set_active_font_cursor_xy(TEXT_LIST_LEFT, y);
        draw_text_at_cursor(*p);
        p++;
        y += TEXT_LIST_LINE;
    }
    set_text_no_shadow(0);
}

/* Where a player's save block keeps its two sets of bits. */
#ifdef VERSION_F2_PAL
#define SAVE_FLAGS_1 0x235C
#define SAVE_FLAGS_2 0x237C
#else
#define SAVE_FLAGS_1 0x4094
#define SAVE_FLAGS_2 0x40F4
#endif

/* File 2's small leaf functions (placeholders: what they are for is not shown yet). */
extern s32 flSystemRenderOperation;
void flPS2SendRenderState_ALPHA(s32 op, s32 value);
void merge_save_flags_into_game_state(s32 p);
extern char D_003164D0[];
extern s32 D_0024AE18;
extern s32 D_00249564;
extern u8 D_00325921[];
void mcsls_set_status(s32 status);
extern s8 D_0024AEF4;
extern s8 D_0024AEF0;
extern s8 D_0024AEEC;
extern s8 D_0024AEE8;
void load_overlay_4_or_6(s32 a);

/* Sets the alpha render state to mode 2.
   File 2 only. */
void set_alpha_render_state_two(void) {
    flPS2SendRenderState_ALPHA(flSystemRenderOperation, 2);
}

/* Restores the flag sets from the save block's flag area.
   File 2 only. */
void restore_flag_sets_from_save(s32 base) {
    merge_save_flags_into_game_state(*(s32 *)(base + 0xEC) + 0x108);
}

/* Clears the 0x140-byte extra save block.
   File 2 only. */
void clear_extra_save_block(void) {
    memset(D_003164D0, 0, 0x140);
}

/* Starts the online session play status: copies a timer value, clears a flag and sets status 5.
   File 2 only. */
void func_001CCAF0(void) {
    D_0024AE18 = D_00249564;
    D_00325921[0] = 0;
    mcsls_set_status(5);
}

/* Clears four front-end counters and loads overlay 6.
   File 2 only. */
void reset_data_check_state(void) {
    D_0024AEF4 = 0;
    D_0024AEF0 = 0;
    D_0024AEEC = 0;
    D_0024AEE8 = 0;
    load_overlay_4_or_6(1);
}

extern char D_002F87F0[];       /* name of the patch set in use */
void apply_overlay_patch(s32 id);
s32 func_006AF1D0(s8 *step, s8 *count, u8 *data, s32 size, s32 limit);
s32 strncmp(const char *a, const char *b, u32 n);
void *memcpy(void *dst, const void *src, u32 n);

/* step_dnas_data_check: step online disc check (DNAS) data check.
   Runs one step of the DNAS data check on the block at src (copied into work) described by info, and applies the
   patches that pass it: returns 1 nothing to check, 2 passed, -1 failed, 0 still running.
   File 2 only. */
s32 step_dnas_data_check(u8 *src, u8 *work, s32 desc) {
    s32 r;
    u8 *info = (u8 *)desc;

    if (D_0024AEE8 != 0) {
        return (s8)(s32)D_0024AEE8;
    }
    switch (D_0024AEF4) {
    case 0:
        if (src == NULL || work == NULL || desc == 0) {
            D_0024AEE8 = 1;
            break;
        }
        if (*(s32 *)(info + 0x14) == 0) {
            D_0024AEE8 = 1;
            break;
        }
        D_0024AEF4++;
        D_0024AEF0 = 0;
        D_0024AEEC = 0;
        memcpy(work, src, 0x8000);
    case 1:
        D_0024AEF4++;
    case 2:
        D_0024AEF4++;
        break;
    case 3:
        r = func_006AF1D0(&D_0024AEF0, &D_0024AEEC, work, *(s32 *)(info + 0x14), 0x8000);
        if (r > 0) {
            if (strncmp(D_002F87F0, (char *)info, 8) < 0) {
                memcpy(gUpdatePatch, src, 0x8000);
                memcpy(gUpdatePatchWork, work, 0x8000);
                memcpy(gUpdatePatchInfo, info, 0x18);
                memcpy(D_002F87F0, info, 0xA);
                apply_overlay_patch(0);
            }
            D_0024AEF4 = 0;
            D_0024AEE8 = 2;
            D_0024AEF0 = 0;
            D_0024AEEC = 0;
        } else if (r < 0) {
            D_0024AEF4 = 0;
            D_0024AEE8 = -1;
            D_0024AEF0 = 0;
            D_0024AEEC = 0;
        }
        break;
    }
    return D_0024AEE8;
}

/* Tells whether bit n is set in a bit array.
   File 2 only. */
static s32 test_bit_in_array(u32 *bits, s32 n) {
    return (bits[n >> 5] & (1 << (n & 0x1F))) != 0;
}

/* Sets the bits whose numbers are the n bytes at src, in a bit set of 32-bit words.
   File 2 only. */
static void set_bits_from_byte_list(u8 *src, u32 *bits, s32 n) {
    s32 i;
    s32 c;

    for (i = 0; i < n; i++) {
        c = *src++;
        bits[c >> 5] |= 1 << (c & 0x1F);
    }
}

/* Tells whether the text at the extra block of a save block is not empty.
   File 2 only. */
s32 save_block_has_extra_text(char *base) {
    return strlen(base + 0x8390) != 0;
}

typedef struct OptionsTail {
    char pad0[0xE0];
    u8 unkE0[4];
    u16 unkE4[4];
} OptionsTail;

typedef struct Slot8C {
    s16 unk0;
    char pad2[9];
    u8 unkB;
    char padC[0x80];
} Slot8C;

extern Slot8C D_002F7450[32];
extern char gSuspendedGame[];
extern char D_002479B8[];
extern u16 gOptionsScenario[];
extern u8 D_003181D6[];
extern char app_send_que[];
extern char tcp_send_buff[];
extern u8 gLastNetOverlay[];
s32 load_overlay(s32 a);
s32 CCnNetMsg_CnGetReadSize(void *q);
void release_assets_by_key_range(s32 id, s32 n);
void flCompact(void);
void read_snd_file_and_install_bank(char *name, s32 n);

/* Clears four pairs of option values.
   File 2 only. */
void clear_four_option_pairs(void) {
    OptionsTail *o = (OptionsTail *)&gOptions;
    s32 i;

    for (i = 0; i < 4; i++) {
        o->unkE0[i] = 0;
        o->unkE4[i] = 0;
    }
}

/* Clears every one of the 32 slots in use whose value at offset 0xB is above limit.
   File 2 only. */
void clear_slots_over_limit(s32 limit) {
    Slot8C *e = D_002F7450;
    s32 i;

    for (i = 0; i < 32; i++, e++) {
        if (e->unk0 != 0 && limit < e->unkB) {
            e->unk0 = 0;
        }
    }
}

/* Copies two sections of a save block (0x7800 and 0x140 bytes) into the work areas.
   File 2 only. */
void load_save_sections_from_block(char *base) {
    memcpy(gSuspendedGame, base + 0x10, 0x7800);
    memcpy(D_003164D0, base + 0x8390, 0x140);
}

/* Loads the current scenario's sound bank into slot 13.
   File 2 only. */
void load_scenario_sound_bank(void) {
    char name[0x80];

    sprintf(name, D_002479B8, gOptionsScenario[0]);
    read_snd_file_and_install_bank(name, 0xD);
}

/* Loads overlay 4 when a is 0 and overlay 6 otherwise, and records which is loaded.
   File 2 only. */
void load_overlay_4_or_6(s32 a) {
    if (a == 0) {
        load_overlay(4);
        gLastNetOverlay[0] = 4;
    } else {
        load_overlay(6);
        gLastNetOverlay[0] = 6;
    }
}

/* Releases the list screen's asset keys 1 to 4 and 10 and compacts memory.
   File 2 only. */
void release_list_channels_and_flush(void) {
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    release_assets_by_key_range(1, 7);
#else
    release_assets_by_key_range(1, 4);
#endif
    release_assets_by_key_range(10, 1);
    flCompact();
}

/* Releases the assets under the lobby's texture keys and compacts memory.
   File 2 only. */
void register_lobby_texture_slots(void) {
    release_assets_by_key_range(0x4000, 0x18);
    release_assets_by_key_range(0x4019, 4);
    release_assets_by_key_range(0x4018, 1);
    release_assets_by_key_range(0x4100, 1);
    flCompact();
}

/* Returns the unread bytes in the two send queues, or 0 when the session is in its final status (7).
   File 2 only. */
s32 count_pending_send_bytes(void) {
    s32 n;

    if (D_003181D6[0] == 7) {
        return 0;
    }
    n = 0;
    n += CCnNetMsg_CnGetReadSize(app_send_que);
    n += CCnNetMsg_CnGetReadSize(tcp_send_buff);
    return n;
}

extern s8 D_73DED1[];   /* (GAME.BIN) */
extern s8 D_73E000[];   /* (GAME.BIN) */

/* Returns a value from one of two tables, chosen by the object's variant and kind fields.
   File 2 only. */
s32 func_001B87B0(u8 *obj) {
    u16 k = *(u16 *)(obj + 0xBC8);
    s32 i;

    if (k) {
        i = (k - 1) * 2;
        return D_73DED1[i];
    }
    return D_73E000[obj[0xBB0] * 5 + obj[0xBD0]];
}

typedef struct {
    f32 x, y, z;
} SoundPos;

/* File 2 only. */
static inline void set_sound_pos(SoundPos *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

u16 random_number(s32 n);
u16 func_005445D0(SoundPos *pos);   /* (GAME.BIN) */
void attenuate_spatial_sound_and_request(s32 bank, s32 id, s32 unused, SoundPos *pos, s32 k, s32 once, s32 flag);
extern f32 gViewMatrix[4][4];

/* Plays the actor's sound of one kind at the actor or at one of its bones, on a second channel too when the place
   asks for one. */
extern f32 gViewMatrix[4][4];
s32 func_001B87B0(u8 *obj);
void Actor_PlayKindSound(u8 *obj, s32 kind, s32 part) {
    f32 inverse[4][4];
    SoundPos from;
    SoundPos at;
    u16 sound;
    u16 id;
    u16 channels;
    u16 inverted;
    f32 *p;
    s32 style;

    if (part == 0) {
        p = (f32 *)(obj + 0x38);
    } else {
        p = ((f32 (**)[4])(*(u8 **)(obj + 0x34) + 0x820))[part][3];
    }
    at = *(SoundPos *)p;
    style = (s8)kind;
    switch (style) {
    case 0:
    case 1:
        sound = style * 2 + (random_number(1) & 1);
        break;
    case 2:
        sound = 4;
        break;
    case 3:
        sound = 5;
        break;
    case 4:
        sound = (random_number(1) & 1) + 6;
        break;
    }
    inverted = 0;
    if (obj[2] == 0) {
        id = sound + (s8)func_001B87B0(obj);
        if (obj[0x54B] == 0x2B && obj[9] == 0x6D) {
            inverted = 1;
        }
    } else {
        id = sound;
    }
    channels = func_005445D0(&at);
    if (inverted) {
        flmatInvert(inverse, gViewMatrix);
        from.x = inverse[3][0];
        from.y = inverse[3][1];
        from.z = inverse[3][2];
    } else {
        from = at;
    }
    attenuate_spatial_sound_and_request(3, id, obj[3], &from, 1, 0, channels & 0xFF);
    if ((u16)(channels >> 8)) {
        attenuate_spatial_sound_and_request(3, id, obj[3], &from, 1, 0, (u16)(channels >> 8));
    }
}

extern char gSuspendedGame[];
extern char gSystemSave[][20];
extern u8 D_002493F8[5];
extern s32 *D_0021E9F0[];
extern s32 D_0021EA20[];
#ifdef VERSION_F2_PAL
extern s32 *gTimedTextTimes[];   /* per language */
extern s32 **gTimedTexts[];      /* per language */
#endif
typedef struct F2Menu {
    s32 unk0;
    s32 unk4;
    s32 *unk8;
    s32 *unkC;
#ifdef VERSION_F2_PAL
    char pad10[0x314];
#else
    char pad10[0x210];
#endif
} F2Menu;
extern F2Menu D_003160B0;
void load_next_timed_text(F2Menu *m);
extern char D_0023DDB0[];
extern u8 D_48C001[];
s32 request_voice_archive_member(s32 id, s32 n);
s32 query_stream_channel(s32 a, s32 b);
void f2_func_001AD420(s32 a, s32 b, s32 c);
void request_voice_member(s32 id, s32 n);

/* Clears two sections of a save block and fills them from the work areas (0x7800 and 0x140 bytes).
   File 2 only. */
void store_save_sections_to_block(char *base) {
    memset(base + 0x10, 0, 0x7800);
    memcpy(base + 0x10, gSuspendedGame, 0x7800);
    memset(base + 0x8390, 0, 0x140);
    memcpy(base + 0x8390, D_003164D0, 0x140);
}

/* Copies the update patches (0x8000 and 0x40 bytes) into a save block, setting the default buffer pointers first
   when unset.
   File 2 only. */
void store_update_patches_to_block(char *base) {
    if (gCurrentUpdatePatch[0] == NULL || gCurrentUpdatePatchInfo[0] == NULL) {
        gCurrentUpdatePatch[0] = gUpdatePatch;
        gCurrentUpdatePatchWork[0] = gUpdatePatchWork;
        gCurrentUpdatePatchInfo[0] = gUpdatePatchInfo;
    }
    memcpy(base + 0x10, gCurrentUpdatePatch[0], 0x8000);
    memcpy(base + 0x10010, gCurrentUpdatePatchInfo[0], 0x40);
}

/* Sets up the menu list entry for item n and loads it.
   File 2 only. */
void start_timed_text(s32 n) {
#ifdef VERSION_F2_PAL
    memset(&D_003160B0, 0, sizeof(D_003160B0));
    D_003160B0.unk8 = gTimedTextTimes[gOptions.language];
    D_003160B0.unkC = gTimedTexts[gOptions.language][n];
#else
    memset(&D_003160B0, 0, 0x220);
    D_003160B0.unk8 = D_0021EA20;
    D_003160B0.unkC = D_0021E9F0[n];
#endif
    load_next_timed_text(&D_003160B0);
}

extern u8 D_0021BFE0[];
extern u8 D_0021C000[];
extern u8 D_0021C020[];
extern u8 D_0021C060[];
extern u8 D_0021C0A0[];
extern u32 D_0021C100[];
extern u8 D_002493E0[4];
extern u8 D_002493E8[8];

extern u8 D_0021C110[];         /* 16 groups of 5 item ids, 0xFF ending a short one */

/* One entry of the numbered item table; the list ends at id 999. */
typedef struct {
    u16 id;
    u16 unk2[5];
} NumberedItem;

extern NumberedItem D_35A080[];

/* Adds the flags of the save block at obj to the game state (the other way round from fill_save_flag_sets), and
   marks each group whose items the state now all has.
   File 2 only. */
void merge_save_flags_into_game_state(s32 block) {
    u8 *obj = (u8 *)block;
    u8 *g = (u8 *)gSystemSave;
    u8 v;
    s32 i;
    s32 k;
    s32 n;
    s32 all;
    u8 id;
    u8 index;
    NumberedItem *item;

    for (i = 0; i < 8; i++) {
        v = obj[4 + i];
        g[8 + i] |= v & D_002493E8[i];
    }
    for (i = 0; i < 4; i++) {
        *(u32 *)(g + 0x10 + i * 4) |= *(u32 *)(obj + 0xC + i * 4) & D_0021C100[i];
    }
    for (k = 0; k < 16; k++) {
        all = 1;
        for (n = 0; n < 5; n++) {
            id = D_0021C110[k * 5 + n];
            if (id == 0xFF) {
                break;
            }
            for (item = D_35A080, index = 0; item->id != 999; index++, item++) {
                if (item->id == (u16)id) {
                    break;
                }
            }
            if (item->id != 999) {
                if (!(*(u32 *)(g + 0x10 + (index >> 5) * 4) & (1 << (index % 32)))) {
                    all = 0;
                    break;
                }
            }
        }
        if (all) {
            set_bit_in_array((u32 *)(g + 0x13BC), k + 0x16);
            set_bit_in_array((u32 *)(g + 0x1420), k + 0x16);
        }
    }
    /* match: the cast keeps the loop test at the bottom, entered by a jump (as fill_save_flag_sets). */
    for (k = 0; (u8)((u32)k < 0x1F); k++) {
        if (test_bit_in_array((u32 *)(obj + SAVE_FLAGS_2), D_0021BFE0[k])) {
            set_bit_in_array((u32 *)(g + 0x13BC), D_0021C000[k]);
            set_bit_in_array((u32 *)(g + 0x1420), D_0021C000[k]);
        }
    }
    *(u32 *)(g + 0x13F8) |= 0x100;
}

/* Fills the flag sets of the save block at obj from the table at gSystemSave: the bit lists, the masked words at
   obj + 4 and obj + 0xC, and the bits at obj + SAVE_FLAGS_2 for the entries of D_0021BFE0 that are set in the table's
   bit set at +0x1420.
   File 2 only. */
void fill_save_flag_sets(u8 *obj) {
    u8 *g = (u8 *)gSystemSave;
    s32 i;
    u32 j;
    u8 v;

    set_bits_from_byte_list(D_0021BFE0, (u32 *)(obj + SAVE_FLAGS_1), 0x1F);
    set_bits_from_byte_list(D_0021C020, (u32 *)(obj + SAVE_FLAGS_1), 0x3E);
    set_bits_from_byte_list(D_0021C060, (u32 *)(obj + SAVE_FLAGS_1), 0x3B);
    set_bits_from_byte_list(D_0021C0A0, (u32 *)(obj + SAVE_FLAGS_1), 0x10);
    set_bits_from_byte_list(D_002493E0, (u32 *)(obj + SAVE_FLAGS_1), 4);
    for (i = 0; i < 8; i++) {
        v = g[8 + i];
        obj[4 + i] |= v & D_002493E8[i];
    }
    for (i = 0; i < 4; i++) {
        *(u32 *)(obj + 0xC + i * 4) |= *(u32 *)(g + 0x10 + i * 4) & D_0021C100[i];
    }
    /* match: the cast makes the loop test stay at the bottom, entered by a jump (as the original's). */
    for (j = 0; (u8)(j < 0x1F); j++) {
        if (test_bit_in_array((u32 *)(g + 0x1420), D_0021C000[j])) {
            set_bit_in_array((u32 *)(obj + SAVE_FLAGS_2), D_0021BFE0[j]);
        }
    }
}

/* Sets, in each of five flag sets, the first bits given by a table of counts.
   File 2 only. */
void set_default_flag_bits(void) {
    char (*q)[20] = gSystemSave;
    s32 i;
    s32 j;
    u32 *e;

    for (i = 0; i < 5; i++) {
#ifdef VERSION_F2_PAL
        e = (u32 *)q[i];
        for (j = 0; j < D_002493F8[i]; j++) {
            set_bit_in_array(e + 0x13A8 / 4, j);
        }
#else
        e = (u32 *)(q[i] + 0x13A8);
        for (j = 0; j < D_002493F8[i]; j++) {
            set_bit_in_array(e, j);
        }
#endif
    }
}

extern u8 D_002493F0[8];
extern u32 D_0021C0E0[4];
extern u32 D_0021C0F0[4];
extern u8 D_00311D53[];     /* unlock flags */

/* Gives a new game state its opening flags: the extra flag sets, the eight bytes at +8, the words at +0x10 and the
   fixed values.
   File 2 only. */
void set_new_game_flags(void) {
    char (*q)[20] = gSystemSave;
    u8 *g;
    s32 i;
    s32 j;
    u32 *e;

    set_default_flag_bits();
    for (i = 0; i < 5; i++) {
#ifdef VERSION_F2_PAL
        e = (u32 *)q[i];
        for (j = 0; j < D_002493F8[i]; j++) {
            set_bit_in_array(e + 0x140C / 4, j);
        }
#else
        e = (u32 *)(q[i] + 0x140C);
        for (j = 0; j < D_002493F8[i]; j++) {
            set_bit_in_array(e, j);
        }
#endif
    }
    g = (u8 *)q;
    for (i = 0; i < 8; i++) {
        g[8 + i] = D_002493F0[i];
    }
    for (i = 0; i < 4; i++) {
        *(u32 *)(g + 0x10 + i * 4) |= D_0021C0E0[i] | D_0021C0F0[i];
    }
    *(s32 *)(g + 0x138C) = 0xFFF;
    *(s32 *)(g + 0xA28) = 0xFFE;
    g[0x25] = 0xF;
    D_00311D53[0] |= 0xD;
}

/* Requests voice archive member n for voice slot id (0 to 4) and records n plus 1, or 0 when the request fails.
   File 2 only. */
void request_voice_member(s32 id, s32 n) {
    char buf[0x100];

    if (id < 5) {
        sprintf(buf, D_0023DDB0, 2, n);
        if (request_voice_archive_member(id, n) != 0) {
            D_48C001[id] = n + 1;
        } else {
            D_48C001[id] = 0;
        }
    }
}

/* Makes sure voice member 5 is loaded for slot 0 and starts stream channel 1 when it is not already running.
   File 2 only. */
void start_voice_member_5_stream(s32 a, s32 b) {
    s32 r;

    if (a == 0) {
        s32 v = D_491341[0];

        if (v == 0 || v != 5) {
            request_voice_member(0, 5);
        }
    }
    r = query_stream_channel(1, 0);
    if (r == 1 || r == 2) {
        return;
    }
    f2_func_001AD420(1, b, 5);
}

extern u8 *D_0031383C[];
s32 copy_saved_option_bytes();
void func_001C6AB0();
s32 encode_profile_container();
void fill_save_flag_sets();

/* Fills the save image of the object at base+0xE8 (three parts: 0x2030 bytes, 0x84D0 and 0x10050) and signs each.
   File 2 only. */
void fill_and_sign_save_image(char *obj) {
    char *p = *(char **)(obj + 0xE8);
    char *a = p + 0x2030;
    char *b = a + 0x84D0;

    copy_saved_option_bytes(p + 0x10);
    func_001C6AB0(p + 0x30, *(s32 *)(obj + 0x20));
    encode_profile_container(p, 0x2030, *(s32 *)(obj + 0x20));
    store_save_sections_to_block(a);
    encode_profile_container(a, 0x84D0, *(s32 *)(obj + 0x20));
    store_update_patches_to_block(b);
    encode_profile_container(b, 0x10050, *(s32 *)(obj + 0x20));
}

/* Allocates and clears the update patches and fills them from a save block.
   File 2 only. */
void load_update_patches_from_block(char *base) {
    u8 *p = D_0031383C[0];

    memset(p, 0, 0x10040);
    gCurrentUpdatePatch[0] = (s32 *)p;
    gCurrentUpdatePatchInfo[0] = (s32 *)((s32)gCurrentUpdatePatch[0] + 0x8000);
    gCurrentUpdatePatchWork[0] = (s32 *)((s32)gCurrentUpdatePatchInfo[0] + 0x100);
    memcpy(gCurrentUpdatePatch[0], base + 0x10, 0x8000);
    memcpy(gCurrentUpdatePatchInfo[0], base + 0x10010, 0x40);
}

/* Verifies a save block, copies it to the work buffer, restores the flag sets and re-encodes the profile; returns
   -1 when the check fails.
   File 2 only. */
s32 verify_and_restore_save_block(char *obj) {
    char *p;
#ifdef VERSION_F2_PAL
    char *image;

    if (Profile_DecodeInPlace(*(s32 *)(obj + 0xEC), 0x248A, *(s32 *)(obj + 0x20)) < 0) {
        return -1;
    }
    /* the records start at 0x4A: they are copied to an aligned place and back */
    image = *(char **)(obj + 0xEC);
    p = *(char **)(obj + 0xE8);
    memcpy(p, image + 0x4A, 0x2440);
    fill_save_flag_sets(p);
    memcpy(image + 0x4A, p, 0x2440);
    memcpy(p, image, 0x248A);
    encode_profile_container(p, 0x248A, *(s32 *)(obj + 0x20));
#else

    if (Profile_DecodeInPlace(*(s32 *)(obj + 0xEC), 0x3FCC8, *(s32 *)(obj + 0x20)) < 0) {
        return -1;
    }
    p = *(char **)(obj + 0xE8);
    memcpy(p, *(char **)(obj + 0xEC), 0x3FCC8);
    fill_save_flag_sets(p + 0x108);
    encode_profile_container(p, 0x3FCC8, *(s32 *)(obj + 0x20));
#endif
    return 0;
}

/* Writes one part of the save image (the one the object's mode at +0xF8 names) and signs it.
   File 2 only. */
void write_and_sign_save_part(char *obj) {
    char *p = *(char **)(obj + 0xE8);
    char *a = p + 0x2030;
    char *b = a + 0x84D0;

    switch (*(s32 *)(obj + 0xF8)) {
    case 0:
        copy_saved_option_bytes(p + 0x10);
        func_001C6AB0(p + 0x30, *(s32 *)(obj + 0x20));
        encode_profile_container(p, 0x2030, *(s32 *)(obj + 0x20));
        break;
    case 1:
        store_save_sections_to_block(a);
        encode_profile_container(a, 0x84D0, *(s32 *)(obj + 0x20));
        break;
    case 2:
        store_update_patches_to_block(b);
        encode_profile_container(b, 0x10050, *(s32 *)(obj + 0x20));
        break;
    }
}

extern s32 D_003130BC[];
extern s32 D_00312758[];
extern u8 D_00311D51[];
extern u8 D_00311D55[];
extern u8 D_00311D54[];
extern u8 D_0021BF00[];
void set_starting_flag_bits(void);

/* Clears the game state and sets the starting flags of a new game (File 2's version).
   File 2 only. */
void start_new_game_state(void) {
    s32 i;

    memset(gSystemSave, 0, 0x1474);
    D_003130BC[0] = 0x1F;
    D_00312758[0] = 0x1E;
    D_00311D51[0] = 1;
    D_00311D55[0] |= 3;
    set_starting_flag_bits();
    for (i = 0; D_0021BF00[i] != 0xFF; i++) {
    }
    D_00311D54[0] = i;
}

s32 is_overlay_loaded();
s32 func_34E4B0();
char *func_001C1EC0(s32 n);
char *get_default_character_name_unchecked(s32 n);
void copy_map_room_name(void *out);
s32 find_npc_model_name_index();
char *strcpy();
char *get_alternate_character_name(s32 n);
extern u16 gOptionsScenario[];
extern u8 gPlayers[];

/* Builds the summary text of a save (area and character names) in the extra save block.
   File 2 only. */
void build_save_summary_text(void) {
    char *p = D_003164D0;
    u8 *o;
    s32 r;

    if (is_overlay_loaded(2, 0) != 0) {
        strcpy(p, func_001C1EC0(func_34E4B0(gOptionsScenario[0])));
        copy_map_room_name(p + 0x80);
        o = gPlayers;
        if (D_47C8F8[0] == 0) {
            strcpy(p + 0x100, get_default_character_name_unchecked(o[0xBB0]));
        } else {
            r = find_npc_model_name_index(*(u16 *)(o + 0xBC8) - 1);
            if (r >= 0) {
                strcpy(p + 0x100, get_alternate_character_name(r));
            } else {
                p[0x100] = 0;
            }
        }
    }
}

extern u8 *gPadInputPorts;
s32 forward_analog_select_switch();
s32 is_known_pad_in_port0();

/* check_first_pad_ready: check first controller ready.
   Checks the first pad's state and returns a negative code for each reason it cannot continue.
   File 2 only. */
s32 check_first_pad_ready(void) {
    u8 i;
    u8 *t = gPadInputPorts;
    u8 *q;

    for (i = 0; i <= 0; i++) {
        if (t[(u8)i * 120] == 2) {
            return -1;
        }
    }
    forward_analog_select_switch(1);
    q = gPadInputPorts;
    if (*(u16 *)(q + 2) == 0) {
        return -2;
    }
    if (*(u16 *)(q + 2) != 1 || q[1] != 0x73) {
        return -2;
    }
    return (s8)is_known_pad_in_port0();
}

typedef struct FadeRect {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    u32 color;
} FadeRect;

typedef struct F2Overlay {
    u8 enabled;     /* 0x00 */
    char pad1[0xB];
    u32 unkC;
    u8 unk10;
} F2Overlay;

extern F2Overlay gFullscreenFade;
s32 disabled_feature_query_zero(s32 id);
s32 Sprite2D_DrawRectScreen();

/* Draws the full-screen fade rectangle (640 by 448) when the fade overlay is enabled.
   File 2 only. */
void draw_fullscreen_fade_rect(void) {
    FadeRect r;
    F2Overlay *o = &gFullscreenFade;

    if (disabled_feature_query_zero(0x58) == 0 && o->enabled != 0) {
        r.x = 0;
        r.w = 0x280;
        r.y = 0;
        r.h = 0x1C0;
        r.color = (o->unkC & 0xFFFFFF) | (o->unk10 << 24);
        Sprite2D_DrawRectScreen(&r);
    }
}

typedef struct McFile {
    char pad0[0x54];
    s32 unk54;
} McFile;

extern McFile *mc_file_tbl[];
extern s32 D_00316094[];
extern s32 D_00308E18[];
extern s32 D_00308DA4[];
extern s32 MemcardWork[];
extern s32 D_00308D84[];
extern s32 D_00308D94[];
extern s32 D_00308E1C[];
extern char D_00308DC4[];
extern char gCardPathFmt[];
extern char D_00316010[];
extern s32 D_0031607C[];

/* Starts memory card job 2 for the current layout with two parameters.
   File 2 only. */
void start_card_job_two(s32 a, s32 b) {
    McFile *mc = mc_file_tbl[D_00316094[0]];

    D_00308E18[0] = 2;
    D_00308DA4[0] = -1;
    MemcardWork[0] = 0;
    D_00308D84[0] = 0;
    D_00308D94[0] = a;
    D_00308E1C[0] = b;
    sprintf(D_00308DC4, gCardPathFmt, D_00316010, D_00316010);
    D_0031607C[0] = mc->unk54;
}

extern char D_00247948[];
s32 func_5895C0(u8 a);
void func_6905D0();
s32 enqueue_sound_bank_load(char *name, s32 slot);

/* Builds the sound bank name of the object's costume and queues it for loading into slot obj[3] plus 8.
   File 2 only. */
void func_001DABC0(u8 *obj) {
    char buf[0x80];
    s32 v;
    s32 c = obj[0xC8C];

    if (c != 0xFF) {
        v = (s8)func_5895C0(c);
        if (v != -1) {
            func_6905D0(obj[3], v);
            sprintf(buf, D_00247948, v);
            enqueue_sound_bank_load(buf, obj[3] + 8);
        }
    }
}

extern u16 gOptionsRoom[];
extern u16 D_490910[];  /* (GAME.BIN) */
extern u16 D_490A10[];  /* (GAME.BIN) */
extern u16 D_490B10[];  /* (GAME.BIN) */

extern u16 D_490C10[];  /* the three stage kinds that group rooms (GAME.BIN) */

/* 1 when the actor's kind (byte 2) groups rooms and its room (byte 0x22) is in the same group as the room in view.
   File 2 only. */
s32 func_001B2E80(u8 *actor) {
    if (actor[2] == D_490C10[0] && D_490910[gOptionsRoom[0]] == D_490910[actor[0x22]]) {
        return 1;
    }
    if (actor[2] == D_490C10[1] && D_490A10[gOptionsRoom[0]] == D_490A10[actor[0x22]]) {
        return 1;
    }
    if (actor[2] == D_490C10[2] && D_490B10[gOptionsRoom[0]] == D_490B10[actor[0x22]]) {
        return 1;
    }
    return 0;
}

void func_001C6AB0(p)
char *p;
{
    memset(p, 0, 4);
    memcpy(p, gSystemSave, 0x1474);
}

/* Loads the sound bank of the object's costume straight into slot obj[3] plus 8.
   File 2 only. */
void load_weapon_sound_bank(u8 *obj) {
    char buf[0x80];
    s32 v;
    s32 c = obj[0xC8C];

    if (c != 0xFF) {
        v = (s8)func_5895C0(c);
        if (v != -1) {
            func_6905D0(obj[3], v);
            sprintf(buf, D_00247948, v);
            read_snd_file_and_install_bank(buf, obj[3] + 8);
        }
    }
}

extern char D_00247988[];
extern char D_00247998[];
extern char D_002479A8[];

/* Loads the sound bank named for the object's variant into its slot.
   File 2 only. */
void load_character_voice_bank(u8 *obj) {
    char buf[0x80];
    s32 k = *(u16 *)(obj + 0xBC8);

    if (k == 0) {
        sprintf(buf, D_00247988, obj[0xBB0]);
    } else if ((u16)k == 0x5B) {
        sprintf(buf, D_00247998);
    } else {
        sprintf(buf, D_002479A8, obj[0xBB0]);
    }
    read_snd_file_and_install_bank(buf, obj[3] + 4);
}

void *flFindGroupRoot(void *g);
s32 func_00193270(FlBone *n, f32 t, f32 inv, s32 id);

/* Blends one layer's motion with weight t and 1 minus t.
   File 2 only. */
s32 blend_layer_motion(void *g, s32 a, f32 t) {
    void *root = flFindGroupRoot(g);

    if (root != NULL) {
        func_00193270(root, t, 1.0f - t, a);
    }
    return 1;
}

/* Clears a 16-bit session value.
   File 2 only. */
void f2_func_001B29F0(void) {
    D_490C1C[0] = 0;
}

/* Clears a 0x820-byte block and sets its halfword at offset 0x810 to 0xFFFF.
   File 2 only. */
void f2_func_001B1E30(char *p) {
    memset(p, 0, 0x820);
    *(u16 *)(p + 0x810) = 0xFFFF;
}

s32 func_00193270(FlBone *n, f32 t, f32 inv, s32 id) {
    f32 y[3];
    f32 x[3];

    if (n->layer == (u16)id) {
        n->cur[0][0] = n->cur[0][0] * t + n->savedScale[0] * inv;
        n->cur[0][1] = n->cur[0][1] * t + n->savedScale[1] * inv;
        n->cur[0][2] = n->cur[0][2] * t + n->savedScale[2] * inv;
        x[0] = n->local[0][0] * t + n->savedAxisX[0] * inv;
        x[1] = n->local[0][1] * t + n->savedAxisX[1] * inv;
        x[2] = n->local[0][2] * t + n->savedAxisX[2] * inv;
        y[0] = n->local[1][0] * t + n->savedAxisY[0] * inv;
        y[1] = n->local[1][1] * t + n->savedAxisY[1] * inv;
        y[2] = n->local[1][2] * t + n->savedAxisY[2] * inv;
        Mat_MakeBasisXAxisXY(n->local, x, y);
        n->local[3][0] = n->local[3][0] * t + n->savedPos[0] * inv;
        n->local[3][1] = n->local[3][1] * t + n->savedPos[1] * inv;
        n->local[3][2] = n->local[3][2] * t + n->savedPos[2] * inv;
        if (n->child != NULL) {
            func_00193270(n->child, t, inv, id);
        }
    }
    if (n->next != NULL) {
        func_00193270(n->next, t, inv, id);
    }
    return 1;
}
