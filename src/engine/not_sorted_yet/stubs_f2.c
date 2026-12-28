/* FILE 2 ONLY | engine > not sorted yet > stubs_f2.c */
/* File 2's own small functions (no File 1 twin): empty ones, ones returning a constant, ones that only
   pass their arguments on to another function, and global getters and setters. */
#include "common.h"
#include "options.h"

extern char **gDifficultyNames[];     /* per language: the difficulty names */
extern char **gExtraRuleNames[];     /* per language: the extra rule names */
extern s32 gClays;
extern s32 D_00281E08[];
extern u8 D_00307FD0[];
s32 f2_func_001AD420();
s32 SdrSendReq();
s32 func_001AD1B0();
s32 boot_sequence_step();
void reset_data_check_state();

extern unsigned char D_00202020[];
extern unsigned char D_0023E440[];
extern unsigned char D_0023E9A8[];
extern unsigned char D_0023EA48[];
extern unsigned char D_0023EA50[];
extern unsigned char D_0023EB58[];
extern unsigned char D_0023EB70[];
extern unsigned char D_0023EB78[];
extern unsigned char D_0023EB80[];
extern unsigned char D_0023EB88[];
extern unsigned char D_0023F148[];
extern unsigned char D_0023F158[];
extern unsigned char D_0023F168[];
extern unsigned char D_0023F1E8[];
extern unsigned char D_0023F2C8[];
extern unsigned char D_0023F328[];
extern unsigned char D_0023F408[];
extern unsigned char D_0023FFC0[];
extern unsigned char D_00240C88[];
extern unsigned char D_002413D8[];
extern unsigned char D_00241508[];
extern unsigned char D_002415F8[];
extern unsigned char D_00241638[];
extern unsigned char D_00241678[];
extern unsigned char D_00241848[];
extern unsigned char D_00241858[];
extern unsigned char D_00241868[];
extern unsigned char D_00241E10[];
extern unsigned char D_00241F48[];
extern unsigned char D_00241F58[];
extern unsigned char D_00241F68[];
extern unsigned char D_00241F78[];
extern unsigned char D_00241F88[];
extern unsigned char D_00241F98[];
extern unsigned int D_00240C90[];

char D_0023F140[16] = "TYPE-B\0\0"
                      "TYPE-C";

char D_0023F150[16] = "TYPE-D\0\0"
                      "TYPE-E";

char D_0023F160[16] = "TYPE-F\0\0"
                      "Kevin";

unsigned int f2_D_0021D370[8] = {
    (unsigned int)D_0023EB78,
    (unsigned int)D_0023F140,
    (unsigned int)D_0023F148,
    (unsigned int)D_0023F150,
    (unsigned int)D_0023F158,
    (unsigned int)D_0023F160,
    0x00000000U,
    0x00000000U,
};

u32 D_0023EB00[28] = {
    0x54495845U, 0x00000000U, 0x474E4953U, 0x5020454CU, 0x0059414CU, 0x00000000U, 0x5754454EU,
    0x204B524FU, 0x59414C50U, 0x00000000U, 0x4C4C4F43U, 0x49544345U, 0x00004E4FU, 0x00000000U,
    0x52414843U, 0x474F4C41U, 0x00000000U, 0x00000000U, 0x20444448U, 0x54534E49U, 0x004C4C41U,
    0x00000000U, 0x69835683U, 0x49838A83U, 0x00000000U, 0x00000000U, 0x48814881U, 0x00004881U,
};

char D_0023F170[16] = "P.OFFICER";

char D_0023F180[16] = "Age: 31";

char D_0023F190[32] = "Height:182cm  Weight: 89kg";

char D_0023F1B0[48] = "He has a high-quality\nhandgun from the start.";

char D_0023F1E0[16] = "Mark\0\0\0\0"
                      "S.GUARD";

char D_0023F1F0[16] = "Age: 52";

char D_0023F200[32] = "Height:185cm  Weight:101kg";

char D_0023F220[40] = "He is strong with\nnon-gun weapons.";

char D_0023F248[8] = "Jim";

char D_0023F250[16] = "SUBWAY STAFF";

char D_0023F260[16] = "Age: 24";

char D_0023F270[32] = "Height:176cm  Weight: 70kg";

char D_0023F290[40] = "He will rarely be\nattacked by enemies.";

char D_0023F2B8[8] = "George";

char D_0023F2C0[16] = "DOCTOR\0\0"
                      "Age: 39";

char D_0023F2D0[32] = "Height:179cm  Weight: 79kg";

char D_0023F2F0[40] = "He can create many\ntypes of medicines.";

char D_0023F318[8] = "David";

char D_0023F320[32] = "PLUMBER\0"
                      "Age:unknown";

char D_0023F340[32] = "Height:185cm  Weight: 92kg";

char D_0023F360[40] = "He can create new\nweapons with tools.";

char D_0023F388[8] = "Alyssa";

char D_0023F390[16] = "REPORTER";

char D_0023F3A0[16] = "Age: 28";

char D_0023F3B0[32] = "Height:176cm  Weight: 62kg";

char D_0023F3D0[40] = "She is a master\nof unlocking things.";

char D_0023F3F8[8] = "Yoko";

char D_0023F400[16] = "STUDENT\0"
                      "Age: 20";

char D_0023F410[32] = "Height:163cm  Weight: 58kg";

char D_0023F430[40] = "She can hold more\nitems at once.";

char D_0023F458[8] = "Cindy";

char D_0023F460[16] = "WAITRESS";

char D_0023F470[32] = "Height:175cm  Weight: 64kg";

char D_0023F490[32] = "She can heal her\nfriends.";

char D_0023F4B0[16] = "NPC";

char D_0023F4C0[32] = "\202m\202o\202b\221I\221\360\202\311\210\332\202\350\202\334\202\267";

char D_0023F4E0[32] = "\202o\202`\202q\202s\202m\202d\202q\221I\221\360\202\360\n\217I\227\271\202\265"
                      "\202\334\202\267";

char D_0023F500[16] = "Age: ?";

char D_0023F510[32] = "Height: ?     Weight: ?   ";

u32 D_0023F530[12] = {
    0x003F3F3FU, 0x00000000U, 0x6E826B82U, 0x63826082U, 0x00000000U, 0x00000000U,
    0x60827282U, 0x64827582U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_0021D390[56] = {
    (unsigned int)D_0023F168, (unsigned int)D_0023F170, (unsigned int)D_0023F180, (unsigned int)D_0023F190,
    (unsigned int)D_0023F1B0, (unsigned int)D_0023F1E0, (unsigned int)D_0023F1E8, (unsigned int)D_0023F1F0,
    (unsigned int)D_0023F200, (unsigned int)D_0023F220, (unsigned int)D_0023F248, (unsigned int)D_0023F250,
    (unsigned int)D_0023F260, (unsigned int)D_0023F270, (unsigned int)D_0023F290, (unsigned int)D_0023F2B8,
    (unsigned int)D_0023F2C0, (unsigned int)D_0023F2C8, (unsigned int)D_0023F2D0, (unsigned int)D_0023F2F0,
    (unsigned int)D_0023F318, (unsigned int)D_0023F320, (unsigned int)D_0023F328, (unsigned int)D_0023F340,
    (unsigned int)D_0023F360, (unsigned int)D_0023F388, (unsigned int)D_0023F390, (unsigned int)D_0023F3A0,
    (unsigned int)D_0023F3B0, (unsigned int)D_0023F3D0, (unsigned int)D_0023F3F8, (unsigned int)D_0023F400,
    (unsigned int)D_0023F408, (unsigned int)D_0023F410, (unsigned int)D_0023F430, (unsigned int)D_0023F458,
    (unsigned int)D_0023F460, (unsigned int)D_0023F260, (unsigned int)D_0023F470, (unsigned int)D_0023F490,
    (unsigned int)D_0023F4B0, (unsigned int)D_0023E440, (unsigned int)D_0023F4C0, (unsigned int)D_0023E440,
    (unsigned int)D_0023E440, (unsigned int)D_0023EB00, (unsigned int)D_0023E440, (unsigned int)D_0023F4E0,
    (unsigned int)D_0023E440, (unsigned int)D_0023E440, (unsigned int)D_0023E440, (unsigned int)D_0023F4B0,
    (unsigned int)D_0023F500, (unsigned int)D_0023F510, (unsigned int)D_0023F530, 0x00000000U,
};

char D_002413E0[24] = "CONTROLLER SETTINGS";

char D_002413F8[] = "SOUND SETTINGS";

char D_00241410[24] = "BRIGHTNESS ADJUST";

char D_00241428[] = "SCREEN ADJUST";

char D_00241438[] = "SAVE/LOAD";

char D_00241450[32] = "EDIT NETWORK CONFIGURATION";

char D_00241470[16] = "HDD SETTING";

unsigned int D_0021DFD0[12] = {
    (unsigned int)D_002413D8,
    (unsigned int)D_002413E0,
    (unsigned int)D_002413F8,
    (unsigned int)D_00241410,
    (unsigned int)D_00241428,
    (unsigned int)D_00241438,
    (unsigned int)D_00241450,
    (unsigned int)D_00241470,
    (unsigned int)D_0023EB00,
    0x00000000U,
    0x00000000U,
    0x00000000U,
};

char D_00241480[16] = "\203A\203s\201[\203\213\203V\203t\203g";

char D_00241490[16] = "\210\332\223\256/\221I\221\360";

char D_002414A0[16] = "\203I\203v\203V\203\207\203\223";

char D_002414B0[16] = "\221O\225\373\215\\\202\246";

char D_002414C0[16] = "\203T\201[\203`\215\\\202\246";

char D_002414D0[16] = "\203}\203b\203v\211\346\226\312";

char D_002414E0[16] = "\203A\203s\201[\203\213";

char D_002414F0[16] = "\203X\203e\201[\203^\203X";

char D_00241500[16] = "TYPE\0\0\0\0"
                      "A";

char D_00241510[16] = "VIBRATION";

char D_00241520[16] = ": EXIT";

char D_00241530[24] = ": DEFAULT SETTINGS";

unsigned int D_0021E000[18] = {
    (unsigned int)D_00241480, (unsigned int)D_0023E9A8, (unsigned int)D_00241490, (unsigned int)D_00241490,
    (unsigned int)D_002414A0, (unsigned int)D_002414B0, (unsigned int)D_002414C0, (unsigned int)D_002414D0,
    (unsigned int)D_002414E0, (unsigned int)D_002414F0, (unsigned int)D_002413E0, (unsigned int)D_00241500,
    (unsigned int)D_00241508, (unsigned int)D_00241510, (unsigned int)D_0023EA48, (unsigned int)D_0023EA50,
    (unsigned int)D_00241520, (unsigned int)D_00241530,
};

char D_00241548[] = "\203A\203h\203\212\203u";

char D_00241558[] = "\214\210\222\350/\215U\214\202";

char D_00241568[] = "\203_\203b\203V\203\205";

unsigned int D_0021E048[3] = {
    (unsigned int)D_00241548,
    (unsigned int)D_00241558,
    (unsigned int)D_00241568,
};

unsigned int D_0021E058[3] = {
    (unsigned int)D_00241568,
    (unsigned int)D_00241558,
    (unsigned int)D_00241548,
};

unsigned int D_0021E068[3] = {
    (unsigned int)D_00241548,
    (unsigned int)D_00241568,
    (unsigned int)D_00241558,
};

unsigned int D_0021E078[3] = {
    (unsigned int)D_00241568,
    (unsigned int)D_00241548,
    (unsigned int)D_00241558,
};

unsigned int D_0021E088[3] = {
    (unsigned int)D_00241558,
    (unsigned int)D_00241568,
    (unsigned int)D_00241548,
};

unsigned int D_0021E098[3] = {
    (unsigned int)D_00241558,
    (unsigned int)D_00241548,
    (unsigned int)D_00241568,
};

unsigned int f2_D_0021E0B0[8] = {
    (unsigned int)D_0021E048,
    (unsigned int)D_0021E058,
    (unsigned int)D_0021E068,
    (unsigned int)D_0021E078,
    (unsigned int)D_0021E088,
    (unsigned int)D_0021E098,
    0x00000000U,
    0x00000000U,
};

char D_00241580[48] = "\203o\201[\202\314\211\272\221\244\202\314\220F\202\252\202\335\202\246\202\310"
                      "\202\255\202\310\202\351\227l\202\311";

char D_002415B0[32] = "\226\276\202\351\202\263\202\360\222\262\220\256\202\265\202\304\202\255\202"
                      "\276\202\263\202\242\201B";

char D_002415D0[24] = ": DEFAULT SETTING";

unsigned int D_0021E0D0[8] = {
    (unsigned int)D_00241410, (unsigned int)D_00241580, (unsigned int)D_002415B0, (unsigned int)D_0023E440,
    (unsigned int)D_0023E440, (unsigned int)D_00241520, (unsigned int)D_002415D0, 0x00000000U,
};

unsigned int D_0021E0F0[4] = {
    (unsigned int)D_00241428,
    (unsigned int)D_00241520,
    (unsigned int)D_00241530,
    0x00000000U,
};

char D_002415E8[8] = "SOUND";

char D_002415F0[32] = "STEREO\0\0"
                      "MONAURAL";

char D_00241610[16] = "BGM & SE VOLUME";

char D_00241620[16] = "\203A\203h\203\212\203u VOLUME";

char D_00241630[16] = "MIN\0\0\0\0\0"
                      "MAX";

unsigned int D_0021E100[12] = {
    (unsigned int)D_002413F8, (unsigned int)D_002415E8, (unsigned int)D_002415F0, (unsigned int)D_002415F8,
    (unsigned int)D_00241610, (unsigned int)D_00241620, (unsigned int)D_00241630, (unsigned int)D_00241638,
    (unsigned int)D_00241630, (unsigned int)D_00241638, (unsigned int)D_00241520, (unsigned int)D_00241530,
};

char D_00241640[16] = "SAVE DATA";

char D_00241650[16] = "LOAD DATA";

char D_00241660[16] = "AUTO SAVE";

unsigned int D_0021E130[8] = {
    (unsigned int)D_00241438, (unsigned int)D_00241640, (unsigned int)D_00241650, (unsigned int)D_00241660,
    (unsigned int)D_0023EA50, (unsigned int)D_0023EA48, (unsigned int)D_00241520, 0x00000000U,
};

char D_00241670[16] = "DVD-ROM\0"
                      "HDD";

char D_00241680[48] = "\202c\202u\202c\201|\202q\202n\202l\202\251\202\347\203Q\201[\203\200\203f\201["
                      "\203^\202\360\n";

char D_002416B0[32] = "\223\307\202\335\215\236\202\361\202\305\216g\227p\202\265\202\334\202\267\201B";

char D_002416D0[48] = "\203n\201[\203h\203f\203B\203X\203N\203h\203\211\203C\203u\202\311\203C\203\223"
                      "\203X\203g\201[\203\213\n";

char D_00241700[48] = "\202\263\202\352\202\304\202\242\202\351\203Q\201[\203\200\203f\201[\203^\202"
                      "\360\216g\227p\202\265\202\334\202\267\201B";

char D_00241730[48] = "\"\202\240\202\310\202\275\202\314\203l\203b\203g\203\217\201[\203N\220\335\222"
                      "\350\203t\203@\203C\203\213\"\202\314";

char D_00241760[32] = "\225\322\217W\202\360\215s\202\242\202\334\202\267\202\251\201H";

char D_00241780[48] = "\203l\203b\203g\203\217\201[\203N\220\335\222\350\202\360\215s\202\244\202\306"
                      "\201A\203Z\201[\203u\202\265\202\304\202\242\202\310\202\242";

char D_002417B0[48] = "\203\201\203C\203\223\203f\201[\203^\202\315\221S\202\304\216\270\202\355\202"
                      "\352\202\304\202\265\202\334\202\242\202\334\202\267\201B";

char D_002417E0[48] = "\226\242\225\333\221\266\202\314\203\201\203C\203\223\203f\201[\203^\202\252"
                      "\202\240\202\351\217\352\215\207\202\315\201A";

char D_00241810[48] = "\203^\203C\203g\203\213\211\346\226\312\202\314OPTIONS\202\305\203Z\201[\203u"
                      "\202\265\202\304\202\255\202\276\202\263\202\242\201B";

unsigned int D_0021E150[16] = {
    (unsigned int)D_00241470, (unsigned int)D_00241670, (unsigned int)D_00241678, (unsigned int)D_00241520,
    (unsigned int)D_00241680, (unsigned int)D_002416B0, (unsigned int)D_002416D0, (unsigned int)D_00241700,
    (unsigned int)D_00241450, (unsigned int)D_00241730, (unsigned int)D_00241760, (unsigned int)D_00241780,
    (unsigned int)D_002417B0, (unsigned int)D_002417E0, (unsigned int)D_00241810, 0x00000000U,
};

unsigned int D_0021E190[4] = {
    (unsigned int)D_0023EB70,
    (unsigned int)D_0023EB78,
    (unsigned int)D_0023EB80,
    (unsigned int)D_0023EB88,
};

char D_00241840[64] = "DEFAULT\0"
                      "NO PARTNER\0\0\0\0\0\0"
                      "INFINITY\0\0\0\0\0\0\0\0"
                      "NIGHTMARE";

unsigned int f2_D_0021E1A0[4] = {
    (unsigned int)D_00241840,
    (unsigned int)D_00241848,
    (unsigned int)D_00241858,
    (unsigned int)D_00241868,
};

char D_00241880[32] = "\203\215\203r\201[\203g\203b\203v\202\311\226\337\202\350\202\334\202\267\202"
                      "\251\201H";

char D_002418A0[16] = "\202\315\202\242/\202\242\202\242\202\246";

char D_002418B0[32] = "\201\246\203Q\201[\203\200\203I\201[\203o\201[\210\265\202\242\202\311\202\310"
                      "\202\350\202\334\202\267";

char D_002418D0[48] = "\201\246\202\261\202\314\202\334\202\334\220V\202\265\202\255\203V\203i\203\212"
                      "\203I\202\360\216n\202\337\202\304\203Z\201[\203u\202\360\n";

char D_00241900[48] = "\215s\202\301\202\275\217\352\215\207\202\315\201A\214\273\215\335\202\314\203V"
                      "\203i\203\212\203I\202\314\203Z\201[\203u\203f\201[\203^\202\360\n";

char D_00241930[32] = "\217\343\217\221\202\253\202\267\202\351\202\261\202\306\202\311\202\310\202"
                      "\350\202\334\202\267\201B";

char D_00241950[48] = "\214\273\215\335\203Z\201[\203u\202\263\202\352\202\304\202\242\202\351\203V"
                      "\203i\203\212\203I\202\314\221\261\202\253\202\251\202\347\n";

char D_00241980[24] = "\203Q\201[\203\200\202\360\215\304\212J\202\265\202\334\202\267\201B\n";

unsigned int D_0021E1B0[14] = {
    (unsigned int)D_0023FFC0, (unsigned int)D_00241880,
    (unsigned int)D_002418A0, (unsigned int)D_0023E440,
    (unsigned int)D_002418B0, (unsigned int)D_0023E440,
    (unsigned int)D_0023E440, (unsigned int)D_002418D0,
    (unsigned int)D_00241900, (unsigned int)D_00241930,
    (unsigned int)D_00241950, (unsigned int)D_00241980,
    (unsigned int)D_0023E440, 0x00000000U,
};

char D_00241998[] = ": \203A\203h\203\212\203u";

char D_002419B0[24] = ": \203L\203\203\203\223\203Z\203\213/\203_\203b\203V\203\205";

char D_002419C8[] = ": \214\210\222\350/\215U\214\202";

unsigned int D_0021E1E8[3] = {
    (unsigned int)D_00241998,
    (unsigned int)D_002419B0,
    (unsigned int)D_002419C8,
};

char D_002419E0[24] = "DEFAULT SETTINGS";

char D_002419F8[] = "\203Q\201[\203\200\217I\227\271";

unsigned int D_0021E200[16] = {
    (unsigned int)D_002413E0, (unsigned int)D_002413F8, (unsigned int)D_00241410, (unsigned int)D_00241428,
    (unsigned int)D_002419E0, (unsigned int)D_002419F8, (unsigned int)D_002419F8, (unsigned int)D_0023EB00,
    (unsigned int)D_00241500, (unsigned int)D_0023EA48, (unsigned int)D_0023EA50, (unsigned int)D_002415F0,
    (unsigned int)D_002415F8, (unsigned int)D_00241610, (unsigned int)D_00241620, (unsigned int)D_00241510,
};

char D_00241A10[32] = "\202\261\202\261\202\334\202\305\202\314\217\363\213\265\202\360\213L\230^\202"
                      "\265\202\334\202\267\202\251\201H";

char D_00241A30[40] = "\210\310\211\272\202\314\203f\201[\203^\202\311\217\343\217\221\202\253\202\360"
                      "\215s\202\242\202\334\202\267\202\251\201H";

char D_00241A58[] = "DATA CONVERT";

char D_00241A70[48] = "FILE 2\202\314COLLECTION\203\202\201[\203h\202\305\217o\214\273\202\263\202\271"
                      "\202\275";

char D_00241AA0[48] = "\227v\221f\202\360\221O\215\354\202\314OUTBREAK\202\311\210\370\202\253\214p"
                      "\202\254\202\334\202\267";

char D_00241AD0[48] = "\221O\215\354\202\314OUTBREAK\202\314COLLECTION\203\202\201[\203h\202\305";

char D_00241B00[48] = "\217o\214\273\202\263\202\271\202\275\227v\221f\202\360FILE 2\202\311\210\370"
                      "\202\253\214p\202\254\202\334\202\267";

unsigned int D_0021E240[14] = {
    (unsigned int)D_00241A10, (unsigned int)D_0023E440,
    (unsigned int)D_00241A30, (unsigned int)D_0023E440,
    (unsigned int)D_00241A58, (unsigned int)D_00241A70,
    (unsigned int)D_00241AA0, (unsigned int)D_0023E440,
    (unsigned int)D_0023E440, (unsigned int)D_00241AD0,
    (unsigned int)D_00241B00, (unsigned int)D_0023E440,
    (unsigned int)D_0023E440, 0x00000000U,
};

char D_00241B30[32] = "\222B\220\254\202\265\202\275\215\200\226\332\202\315\202\240\202\350\202\334"
                      "\202\271\202\361";

char D_00241B50[32] = "\212l\223\276\202r\202o\203A\203C\203e\203\200";

char D_00241B70[40] = "\212l\223\276\202\265\202\275\202r\202o\203A\203C\203e\203\200\202\315\202\240"
                      "\202\350\202\334\202\271\202\361";

unsigned int f2_D_0021E278[3] = {
    (unsigned int)D_00241B30,
    (unsigned int)D_00241B50,
    (unsigned int)D_00241B70,
};

char D_00241E20[32] = "<c1>\201y\212\356\226{\203f\201[\203^\201z<c0>";

char D_00241E40[32] = "<c2>\201\203\203v\203\214\203C\216\236\212\324\201\204<c0>";

char D_00241E60[32] = "<c2>\201\203\203\212\203U\203\213\203g\203|\203C\203\223\203g\201\204<c0>";

char D_00241E80[32] = "<c2>\201\203\203L\203\203\203\211\203N\203^\201[\216g\227p\227\246\201\204<c0>";

char D_00241EA0[32] = "<c2>\201\203\210\332\223\256\213\227\227\243\201\204<c0>";

char D_00241EC0[32] = "<c2>\201\203\220\266\221\266\227\246\201\204<c0>";

char D_00241EE0[32] = "<c2>\201\203\214\222\215N\217\363\221\324\201\204<c0>";

char D_00241F00[40] = "<c2>\201\203\203Q\201[\203\200\217I\227\271\216\236\202\314\225\275\213\317\212"
                      "\264\220\365\227\246\201\204<c0>";

char D_00241F28[8] = "\216\236\212\324";

char D_00241F30[16] = "\203|\203C\203\223\203g";

u32 D_00241F40[24] = {
    0x00006D6BU, 0x00000000U, 0x454E4946U, 0x20202020U, 0x00000020U, 0x00000000U, 0x54554143U, 0x204E4F49U,
    0x00000020U, 0x00000000U, 0x474E4144U, 0x20205245U, 0x00000020U, 0x00000000U, 0x53494F50U, 0x20204E4FU,
    0x00000020U, 0x00000000U, 0x45454C42U, 0x20202044U, 0x00000020U, 0x00000000U, 0xCC82BB82U, 0x0000BC91U,
};

unsigned int D_0021E340[20] = {
    (unsigned int)D_00241E20,
    (unsigned int)D_00241E40,
    (unsigned int)D_00241E60,
    (unsigned int)D_00241E80,
    (unsigned int)D_00241EA0,
    (unsigned int)D_00241EC0,
    (unsigned int)D_00241EE0,
    (unsigned int)D_00241F00,
    (unsigned int)D_00241F28,
    (unsigned int)D_00240C88,
    (unsigned int)D_00241F30,
    (unsigned int)D_00241F40,
    (unsigned int)D_00241F48,
    (unsigned int)D_00241F58,
    (unsigned int)D_00241F68,
    (unsigned int)D_00241F78,
    (unsigned int)D_00241F88,
    (unsigned int)D_00241F98,
    0x00000000U,
    0x00000000U,
};

char D_00241FA0[48] = "<c1>\201y\203V\203i\203\212\203I\203v\203\214\203C\203f\201[\203^\201z<c0>";

char D_00241FD0[48] = "<c2>\201\203\203V\203i\203\212\203I\203N\203\212\203A/\203v\203\214\203C\211"
                      "\361\220\224\201\204<c0>";

char D_00242000[48] = "<c2>\201\203\203L\203\203\203\211\203N\203^\201[\225\312\203N\203\212\203A\203f"
                      "\201[\203^\201\204<c0>";

char D_00242030[32] = "<c2>\201\203\215\305\221\254\203N\203\212\203A\203^\203C\203\200\201\204<c0>";

char D_00242050[48] = "<c2>\201\203\215\305\215\202\203\212\203U\203\213\203g\203|\203C\203\223\203g"
                      "\201\204<c0>";

char D_00242080[48] = "<c2>\201\203\225\220\212\355\226\242\216g\227p\203N\203\212\203A\211\361\220"
                      "\224\201\204<c0>";

char D_002420B0[48] = "<c2>\201\203\203m\201[\203_\203\201\201[\203W\203N\203\212\203A\211\361\220\224"
                      "\201\204<c0>";

unsigned int D_0021E390[16] = {
    (unsigned int)D_00241FA0,
    (unsigned int)D_00241FD0,
    (unsigned int)D_00242000,
    (unsigned int)D_00242030,
    (unsigned int)D_00242050,
    (unsigned int)D_00242080,
    (unsigned int)D_002420B0,
    (unsigned int)D_00241E10,
    (unsigned int)D_00241F98,
    (unsigned int)D_00241F28,
    (unsigned int)D_00240C88,
    (unsigned int)D_00240C90,
    (unsigned int)D_00241F30,
    0x00000000U,
    0x00000000U,
    0x00000000U,
};

char D_002420E0[32] = "<c1>\201y\220\355\223\254\201\225\213\246\227\315\203f\201[\203^\201z<c0>";

char D_00242100[48] = "<c2>\201\203\211\361\225\234\203A\203C\203e\203\200\216g\227p\211\361\220\224"
                      "\201\204<c0>";

char D_00242130[48] = "<c2>\201\203\225\220\212\355\203J\203e\203S\203\212\201[\226\210\202\314\216g"
                      "\227p\227\246\201\204<c0>";

char D_00242160[48] = "<c2>\201\203\225m\216\200\217\363\221\324\202\314\222\207\212\324\202\360\217"
                      "\225\202\257\213N\202\261\202\265\202\275\211\361\220\224\201\204<c0>";

char D_00242190[48] = "<c2>\201\203\225m\216\200\217\363\221\324\202\251\202\347\217\225\202\257\202"
                      "\304\202\340\202\347\202\301\202\275\211\361\220\224\201\204<c0>";

char D_002421C0[32] = "<c2>\201\203\203A\203C\203e\203\200\214\360\212\267\201\204<c0>";

char D_002421E0[48] = "<c2>\201\203\217P\202\355\202\352\202\304\202\242\202\351\222\207\212\324\202"
                      "\360\217\225\202\257\202\275\211\361\220\224\201\204<c0>";

unsigned int D_00242210[4] = {
    0x828CC591U,
    0x20202020U,
    (unsigned int)D_00202020,
    0x00000000U,
};

unsigned int D_00242220[4] = {
    0xCE89658FU,
    0x2020ED8AU,
    (unsigned int)D_00202020,
    0x00000000U,
};

unsigned int D_00242230[4] = {
    0xE88E6691U,
    0x20202020U,
    (unsigned int)D_00202020,
    0x00000000U,
};

unsigned int D_00242240[4] = {
    0xCC82BB82U,
    0x2020BC91U,
    (unsigned int)D_00202020,
    0x00000000U,
};

char D_00242250[32] = "\203A\203C\203e\203\200\215\267\202\265\217o\202\265  ";

char D_00242270[32] = "\203A\203C\203e\203\200\216\363\202\257\216\346\202\350  ";

unsigned int D_0021E3D0[16] = {
    (unsigned int)D_002420E0,
    (unsigned int)D_00242100,
    (unsigned int)D_00242130,
    (unsigned int)D_00242160,
    (unsigned int)D_00242190,
    (unsigned int)D_002421C0,
    (unsigned int)D_002421E0,
    (unsigned int)D_00241E10,
    (unsigned int)D_00242210,
    (unsigned int)D_00242220,
    (unsigned int)D_00242230,
    (unsigned int)D_00242240,
    (unsigned int)D_00242250,
    (unsigned int)D_00242270,
    0x00000000U,
    0x00000000U,
};

char D_002422D8[] = "CHARACTER LOG";

char D_002422F0[32] = "SINGLE PLAY DATA";

char D_00242310[32] = "NETWORK PLAY DATA";

char D_00242330[24] = "NETWORK PERSONAL RANK";

char D_00242348[] = ": \203y\201[\203W\221\227\202\350";

char D_00242358[8] = ": \226\337\202\351";

char D_00242360[32] = ": \223\357\210\325\223x\220\330\202\350\221\326\202\246";

char D_00242380[32] = ": \203V\203i\203\212\203I\222B\220\254\215\200\226\332";

char D_002423A0[32] = ": \212l\223\276\202r\202o\203A\203C\203e\203\200";

char D_002423C0[24] = ": \203V\203i\203\212\203I\203v\203\214\203C\203f\201[\203^";

unsigned int D_0021E410[12] = {
    (unsigned int)D_002422D8, (unsigned int)D_002422F0, (unsigned int)D_00242310, (unsigned int)D_00242330,
    (unsigned int)D_00242348, (unsigned int)D_00242358, (unsigned int)D_00241520, (unsigned int)D_00242360,
    (unsigned int)D_00242380, (unsigned int)D_002423A0, (unsigned int)D_002423C0, 0x00000000U,
};

char D_002423D8[8] = "\212\356\226{";

char D_002423E0[16] = "\220\355\223\254\201\225\213\246\227\315";

unsigned int f2_D_0021E440[4] = {
    (unsigned int)D_002423D8,
    (unsigned int)D_002423E0,
    (unsigned int)D_0023EB58,
    0x00000000U,
};

char D_00242510[32] = "\202\261\202\314\203Q\201[\203\200\202\311\202\315\226\\\227\315\203V\201[\203"
                      "\223\202\342";

char D_00242530[40] = "\203O\203\215\203e\203X\203N\202\310\225\\\214\273\202\252\212\334\202\334\202"
                      "\352\202\304\202\242\202\334\202\267\201B";

unsigned int D_0021E4B0[4] = {
    (unsigned int)D_00242510,
    (unsigned int)D_00242530,
    0x00000000U,
    0x00000000U,
};

char **gCostumeNames[8] = {(char **)f2_D_0021D370};

char **gCharacterProfileTexts[8] = {(char **)D_0021D390};

s32 gOptionsMenuTexts[8] = {(s32)D_0021DFD0};

char **gButtonActionNames[8] = {(char **)D_0021E000};

char **gButtonLayoutLists[8] = {(char **)f2_D_0021E0B0};

s32 gBrightnessScreenTexts[8] = {(s32)D_0021E0D0};

s32 gScreenAdjustTexts[8] = {(s32)D_0021E0F0};

s32 gSoundSettingsTexts[8] = {(s32)D_0021E100};

s32 gSaveLoadSettingsTexts[8] = {(s32)D_0021E130};

s32 gHddSettingsTexts[8] = {(s32)D_0021E150};

char **gDifficultyNames[8] = {(char **)D_0021E190};

char **gExtraRuleNames[8] = {(char **)f2_D_0021E1A0};

s32 gQuitConfirmTexts[8] = {(s32)D_0021E1B0};

char **gButtonHintTexts[8] = {(char **)D_0021E1E8};

char **gInGameOptionsTexts[8] = {(char **)D_0021E200};

s32 gSaveConfirmTexts[8] = {(s32)D_0021E240};

/* Achievements and the character log. */
char **gAchievementListTexts[8] = {(char **)f2_D_0021E278};

char **gCharacterLogBasicTexts[8] = {(char **)D_0021E340};

s32 gCharacterLogScenarioTexts[8] = {(s32)D_0021E390};

s32 gCharacterLogBattleTexts[8] = {(s32)D_0021E3D0};

char D_00242290[32] = "<c1>\201y\203V\203i\203\212\203I\222B\220\254\215\200\226\332\201z<c0>";

char D_002422B0[40] = "<c1>\201y\212l\223\276SP\203A\203C\203e\203\200\203f\201[\203^\201z<c0>";

unsigned int D_00249548[2] = {
    (unsigned int)D_00242290,
    (unsigned int)D_002422B0,
};

s32 gCharacterLogAchievementTexts[8] = {(s32)D_00249548};

s32 gCharacterLogSpItemTexts[8] = {(s32)(D_00249548 + 1)};

s32 gCharacterLogMenuTexts[8] = {(s32)D_0021E410};

char **gCharacterLogTabTexts[8] = {(char **)f2_D_0021E440};

char **gViolenceWarningTexts[8] = {(char **)D_0021E4B0};

unsigned char D_0023EB70[16] = {
    0x45, 0x41, 0x53, 0x59, 0, 0, 0, 0, 0x4E, 0x4F, 0x52, 0x4D, 0x41, 0x4C, 0, 0,
};

unsigned char D_0023EB80[32] = {
    0x48, 0x41, 0x52, 0x44, 0, 0, 0, 0, 0x56, 0x45, 0x52, 0x59, 0x20, 0x48, 0x41, 0x52,
    0x44, 0,    0,    0,    0, 0, 0, 0, 0,    0,    0,    0,    0,    0,    0,    0,
};

u32 D_002413C0[8] = {
    0x5B817383U, 0x00006083U, 0x48834583U, 0x5E835B81U, 0x00005B81U, 0x00000000U, 0x4954504FU, 0x00534E4FU,
};

/* Stores how many vertical blanks each frame waits for.
   File 2 only. */
void set_frame_wait(s32 x) {
    D_00281E08[0] = x;
}

/* Stores a value in a graphics state word.
   File 2 only. */
void func_001A0990(s32 x) {
    gClays = x;
}

/* Returns 1.
   File 2 only. */
s32 func_001A8A90(void) {
    return 1;
}

/* Returns 0.
   File 2 only. */
s32 func_001AC0A0(void) {
    return 0;
}

/* Empty function.
   File 2 only. */
void func_001AC0B0(void) {
}

/* Empty function.
   File 2 only. */
void func_001AC0C0(void) {
}

/* Empty function.
   File 2 only. */
void func_001AC0D0(void) {
}

/* Empty function.
   File 2 only. */
void func_001AC0E0(void) {
}

/* Empty function.
   File 2 only. */
void func_001AC0F0(void) {
}

/* Sends the queued sound commands to the driver (calls SdrSendReq).
   File 2 only. */
s32 func_001AC140(s32 arg0) {
    return SdrSendReq(arg0);
}

/* Calls func_001AD1B0 and returns its result.
   File 2 only. */
s32 func_001AC9C0(void) {
    return func_001AD1B0();
}

/* Clears byte 0xD of the options.
   File 2 only. */
void func_001AEDF0(void) {
    gOptions.unkD = 0;
}

/* Empty function.
   File 2 only. */
void func_001AF180(void) {
}

/* Returns byte 0xB of the options.
   File 2 only. */
u8 func_001B0420(void) {
    return gOptions.unkB;
}

/* Empty function.
   File 2 only. */
void func_001B3450(void) {
}

/* Empty function.
   File 2 only. */
void func_001B3800(void) {
}

/* Empty function.
   File 2 only. */
void func_001B3810(void) {
}

/* Returns 0.
   File 2 only. */
s32 func_001B3820(void) {
    return 0;
}

/* Empty function.
   File 2 only. */
void func_001B7A80(void) {
}

/* Calls File 2's stop_stream_channel with the same arguments.
   File 2 only. */
s32 func_001B98E0(s32 arg0, s32 arg1, s32 arg2) {
    return f2_func_001AD420(arg0, arg1, arg2);
}

/* Empty function.
   File 2 only. */
void func_001BA950(void) {
}

/* Returns a boot state byte.
   File 2 only. */
u8 func_001BBD90(void) {
    return D_00307FD0[0];
}

/* Calls reset_data_check_state.
   File 2 only. */
void func_001BC1A0(void) {
    reset_data_check_state();
}

/* Runs one step of the boot sequence.
   File 2 only. */
s32 func_001BC6C0(s32 arg0) {
    return boot_sequence_step(arg0);
}

/* Empty function.
   File 2 only. */
void func_001BFBE0(void) {
}

/* Returns the current language's entry of gOptionsMenuTexts.
   File 2 only. */
s32 get_options_menu_text(void) {
    return gOptionsMenuTexts[gOptions.unk3D];
}

/* Returns the current language's list of the controller settings' action names (appeal shift, reload, move/select
   ...) (read from the disc).
   File 2 only. */
char **get_button_action_names(void) {
    return gButtonActionNames[gOptions.unk3D];
}

/* Returns the current language's list of six lists of three button actions in different orders (read from the disc).
   File 2 only. */
char **get_button_layout_lists(void) {
    return gButtonLayoutLists[gOptions.unk3D];
}

/* Returns the current language's entry of gBrightnessScreenTexts.
   File 2 only. */
s32 get_brightness_screen_text(void) {
    return gBrightnessScreenTexts[gOptions.unk3D];
}

/* Returns the current language's entry of gScreenAdjustTexts.
   File 2 only. */
s32 get_screen_adjust_text(void) {
    return gScreenAdjustTexts[gOptions.unk3D];
}

/* Returns the current language's entry of gSoundSettingsTexts.
   File 2 only. */
s32 get_sound_settings_text(void) {
    return gSoundSettingsTexts[gOptions.unk3D];
}

/* Returns the current language's entry of gSaveLoadSettingsTexts.
   File 2 only. */
s32 get_save_load_settings_text(void) {
    return gSaveLoadSettingsTexts[gOptions.unk3D];
}

/* Returns the current language's entry of gHddSettingsTexts.
   File 2 only. */
s32 get_hdd_settings_text(void) {
    return gHddSettingsTexts[gOptions.unk3D];
}

/* Returns the current language's list of NORMAL, TYPE-B ... TYPE-F (read from the disc).
   File 2 only. */
char **get_costume_names(void) {
    return gCostumeNames[gOptions.unk3D];
}

/* Returns the current language's list of a character's profile (name, job, age, height and weight) (read from the
   disc).
   File 2 only. */
char **get_character_profile_text(void) {
    return gCharacterProfileTexts[gOptions.unk3D];
}

/* Returns the difficulty names in the current language (the save summary shows the saved one).
   File 2 only. */
char **get_difficulty_names(void) {
    return gDifficultyNames[gOptions.unk3D];
}

/* Returns the extra rule names (default, no partner, infinity, nightmare) in the current language.
   File 2 only. */
char **get_extra_rule_names(void) {
    return gExtraRuleNames[gOptions.unk3D];
}

/* Returns the current language's entry of gQuitConfirmTexts.
   File 2 only. */
s32 func_001C1D40(void) {
    return gQuitConfirmTexts[gOptions.unk3D];
}

/* Returns the current language's entry of gButtonHintTexts.
   File 2 only. */
char **get_button_hint_text(void) {
    return gButtonHintTexts[gOptions.unk3D];
}

/* Returns the current language's entry of gInGameOptionsTexts.
   File 2 only. */
char **get_in_game_options_text(void) {
    return gInGameOptionsTexts[gOptions.unk3D];
}

/* Returns the current language's entry of gSaveConfirmTexts.
   File 2 only. */
s32 func_001C1DA0(void) {
    return gSaveConfirmTexts[gOptions.unk3D];
}

/* Returns the current language's list of achieved items and obtained SP items, CHARACTER, DIFFICULTY, PLAY TIME
   (read from the disc).
   File 2 only. */
char **get_achievement_list_text(void) {
    return gAchievementListTexts[gOptions.unk3D];
}

/* Returns the current language's list of basic data: play time, result points, moved distance, survival rate (read
   from the disc).
   File 2 only. */
char **get_character_log_basic_text(void) {
    return gCharacterLogBasicTexts[gOptions.unk3D];
}

/* Returns the current language's entry of gCharacterLogScenarioTexts.
   File 2 only. */
s32 get_character_log_scenario_text(void) {
    return gCharacterLogScenarioTexts[gOptions.unk3D];
}

/* Returns the current language's entry of gCharacterLogBattleTexts.
   File 2 only. */
s32 get_character_log_battle_text(void) {
    return gCharacterLogBattleTexts[gOptions.unk3D];
}

/* Returns the current language's entry of gCharacterLogAchievementTexts.
   File 2 only. */
s32 get_character_log_achievement_text(void) {
    return gCharacterLogAchievementTexts[gOptions.unk3D];
}

/* Returns the current language's entry of gCharacterLogSpItemTexts.
   File 2 only. */
s32 get_character_log_sp_item_text(void) {
    return gCharacterLogSpItemTexts[gOptions.unk3D];
}

/* Returns the current language's entry of gCharacterLogMenuTexts.
   File 2 only. */
s32 get_character_log_menu_text(void) {
    return gCharacterLogMenuTexts[gOptions.unk3D];
}

/* Returns the current language's list of tab names: basic, battle and cooperation, scenario (read from the disc).
   File 2 only. */
char **get_character_log_tab_text(void) {
    return gCharacterLogTabTexts[gOptions.unk3D];
}

/* Returns the current language's list of 'this game contains violent scenes and grotesque expressions' (read from
   the disc).
   File 2 only. */
char **get_violence_warning_text(void) {
    return gViolenceWarningTexts[gOptions.unk3D];
}

/* Returns 0.
   File 2 only. */
s32 func_001C50A0(void) {
    return 0;
}

/* Empty function.
   File 2 only. */
void func_001CCB60(void) {
}

/* Empty function.
   File 2 only. */
void func_001CCB70(void) {
}

/* CngExitSession: in-game network library, exit session.
   Empty function.
   File 2 only. */
void CngExitSession(void) {
}

/* Empty function.
   File 2 only. */
void func_001D30E0(void) {
}
