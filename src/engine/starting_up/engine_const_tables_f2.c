/* FILE 2 ONLY | engine > starting up > engine_const_tables_f2.c */
/* FILE 2 | engine > starting up > engine_const_tables_f2.c */
/* main ELF: initialized engine parameter, format, and lookup constants. */
#include "common.h"
#include "cri/sfd.h"
#include "pad.h"
#include "sprite2d.h"

s8 D_00218290[112] = {
    -127, 64, -127, 91, -127, 74, -127, 75, -127, 95, -127, -113, -127, 124, -127, 79, -127, -105, -127,
    109, -127, 110, -127, 71, -127, 70, -127, 67, -127, 68, -127, 94, -127, 98, -127, 117, -127, 118, -127,
    65, -127, 66, -127, 69, -127, -54, -127, 119, -127, -110, -127, 88, -127, -111, -125, -106, -127, 120,
    -127, 81, -127, 73, -127, 104, -127, -108, -127, -112, -127, -109, -127, -107, -127, 102, -127, 105,
    -127, 106, -127, 96, -127, -127, -127, 96, -127, 101, -127, 111, -127, 112, -127, 123, -127, -106, -127,
    -125, -127, -124, -127, 72, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

char D_00219100[40] = "sceCdCbfunc= %d sceCdCbfunc_num= %d\n";

char D_00219160[16] = "search name %s\n";

char D_00219170[16] = "search size %d\n";

char D_00219180[24] = "search loc lbn %d\n";

char D_002191C0[24] = "Libcdvd bind err N CMD\n";

char D_00219220[24] = "Libcdvd bind err S cmd\n";

char D_00219280[32] = "Libcdvd bind err CdDiskReady\n";

char D_002192A0[24] = "DiskReady ended\n";

char D_00221BB0[48] = "\nSKG/PS2EE Ver.0.64 Build:Jul 28 2003 17:49:54\n";

char D_002224B0[56] = "\nADXF/PS2EE Ver.7.10 Build:Jul 28 2003 17:49:52\n";

char f2_D_00223620[56] = "\nADXENC/PS2EE Ver.1.08 Build:Jul 28 2003 17:49:56\n";

char f2_D_002251A0[48] = "\nDTX Ver.1.04 Build:Jul 28 2003 17:50:08\n";

char Hello_from_EE_d[24] = "Hello from EE (%d)";

char f2_D_002252A0[64] = "\nDVCI/PS2EE Ver.2.64 Build:Jul 28 2003 17:50:09\n";

char D_00225670[64] = "\nHTCI/PS2EE Ver.2.68 Build:Jul 28 2003 17:50:10\n";

char D_0021EB50[56] = "HTCI: sceOpen failed. IOP Module version is invalid.\n";

char D_0021EBB0[56] = "HTCI: sceOpen failed. file desc is insufficient.\n";

char D_0021EC70[40] = "E0092709:rw is illigal.(htCiOpen)";

char D_0021ECF0[40] = "E0092711:sceOpen fail.(htCiOpen)";

char D_0021ED90[24] = "E0082401:handl is null.";

char D_0021EE00[32] = "HTCI: \"%s\" Opened.(sceOpen)\n";

char D_0021EE20[24] = "HTCI: Total %d files.\n";

char D_0021EE90[32] = "HTCI: \"%s\" Closed.(sceClose)\n";

char D_0021EEB0[24] = "HTCI: Total %d files\n";

char D_0021EF50[48] = "E0111501:can't read filelist.(htCiLoadDirInfo)";

char D_00225D30[48] = "\nPS2RNA Ver 1.21 Build:Jul 28 2003 17:50:11\n";

char D_0021F430[40] = "E1072601: not enough PSJ handle\n";

char D_0021F480[40] = "E1072602: can't create DTR handle\n";

char cri_mpv_version[80] = {
    10, 67, 82, 73, 32, 77, 80, 86, 47, 80, 83, 50, 69, 69, 32, 86, 101, 114, 46, 49, 46, 56, 54, 50, 32,
    66, 117, 105, 108, 100, 58, 74, 117, 108, 32, 50, 57, 32, 50, 48, 48, 51, 32, 49, 53, 58, 49, 51, 58,
    52, 53, 10, 0, 65, 112, 112, 101, 110, 100, 58, 32, 71, 67, 67, 50, 48, 57, 54, 32, 83, 67, 69, 50, 56,
    48, 48, 10, 0, 0, 0,
};

char E202231_mwPlyGetNumSkipDisp_inv_hn[56] = "E202231: mwPlyGetNumSkipDisp: handle is invalid.";

char f2_D_00228400[16] = "le is invalid.";

char cri_sfd_version[80] = {
    10, 67, 82, 73, 32, 83, 70, 68, 47, 80, 83, 50, 69, 69, 32, 86, 101, 114, 46, 49, 46, 56, 54, 50, 32,
    66, 117, 105, 108, 100, 58, 74, 117, 108, 32, 50, 57, 32, 50, 48, 48, 51, 32, 49, 53, 58, 49, 51, 58,
    51, 53, 10, 0, 65, 112, 112, 101, 110, 100, 58, 32, 71, 67, 67, 50, 48, 57, 54, 32, 83, 67, 69, 50, 56,
    48, 48, 10, 0, 0, 0,
};

int SFTIM_prate[10] = {
    1, 23976, 24000, 25000, 29970, 30000, 50000, 59940, 60000, 0,
};

char D_00229F80[32] = "Sony PS2 Memory Card Format";

char D_00229FA0[16] = " 1.2.0.0";

char f2_D_00229FB0[32] = "libmc2: Fatal Error [%08x]\n";

char f2_D_00229FF0[16] = "** PANIC!\n";

char D_0023DB30[48] = "../data/rom/sound/ps2/snd/%s.snd";

char D_0023DBE0[32] = "DATA\\ROM\\FONT\\SCE20I22.GF";

char D_0023DC00[32] = "DATA\\ROM\\FONT\\SCE20I22.BN";

char D_0023DC20[32] = "DATA\\ROM\\FONT\\SCE20I22.NEC";

char D_0023DC40[32] = "DATA\\ROM\\FONT\\SCE20I22.NE1";

char D_0023DC60[32] = "DATA\\ROM\\FONT\\S20RM04.BIN";

char D_0023DC80[32] = "DATA\\ROM\\FONT\\S20RM16.BIN";

char D_0023DCA0[32] = "DATA\\ROM\\FONT\\D20LE04.BIN";

char D_0023DCC0[32] = "DATA\\ROM\\FONT\\D20GO04.BIN";

char D_0023DCE0[32] = "DATA\\ROM\\FONT\\S20LE04.BIN";

char D_0023E060[32] = "\203o\203C\203I\203n\203U\201[\203h\201@\203A\203E\203g\203u\203\214\203C\203N";

char D_0023E080[16] = "\202e\202h\202k\202d\201@\202Q";

char D_0023E090[16] = "icon.sys";

char D_0023E0A0[16] = "icon00.ico";

char D_0023E0B0[16] = "icon01.ico";

char D_0023E0C0[16] = "BISLPM-65692OB2";

char D_0023E0D0[16] = "game.bin";

char D_0023E0E0[16] = "patch.bin";

char D_0023E0F0[16] = "\202b\202`\202o\202b\202n\202l";

char D_0023E100[16] = "\202m\202d\202s\203t\203@\203C\203\213";

char D_0023E110[16] = "icon_20.ico";

char D_0023E120[16] = "icon_21.ico";

char D_0023E130[16] = "icon_22.ico";

char D_0023E140[16] = "BISLPM-65286NET";

char D_0023E150[16] = "\203\201\203C\203\223\203f\201[\203^";

char D_0023E160[24] = "BISLPM-65428NETBIO";

char D_0023E630[32] = "\215\241\202\315\216g\202\244\225K\227v\202\252\202\310\202\242";

char D_0023E650[48] = "\202\340\202\244\202\261\202\352\210\310\217\343\202\261\202\314\225\224\211"
    "\256\202\311\202\315\222u\202\257\202\310\n\202\242";

char D_0023EA70[16] = "\203W\203\207\201[\203W";

char D_0023EA80[16] = "\203f\203r\203b\203g";

char D_0023EA90[16] = "\203A\203\212\203b\203T";

char D_0023FFC0[32] = "\203^\203C\203g\203\213\211\346\226\312\202\311\226\337\202\350\202\334\202\267"
    "\202\251\201H";

char D_00240FB0[16] = "\203}\203N\203h\203E\203F\203\213";

char D_00240FC0[16] = "\203\215\203h\203\212\203Q\203X";

char D_00240FD0[16] = "\203R\203\223\203\211\203b\203h";

char D_00241090[16] = "\203I\201[\203X\203`\203\223";

char D_002410A0[16] = "\203N\203\212\203\223\203g";

char D_002410C0[16] = "\203l\203C\203T\203\223";

char D_002410D0[16] = "\203T\203~\203\205\203G\203\213";

char D_002411A0[16] = "\203\201\203A\203\212\201[";

char D_002412B0[16] = "\203}\203V\203\205\201[";

char D_002412C0[16] = "\203\215\203o\201[\203g";

char D_002412D0[16] = "\203`\203\203\203b\203N";

char D_002412E0[16] = "\203W\203\223\203W\203\203\201[";

char D_00241350[16] = "\203t\203\211\203\223\203N";

char D_00241360[16] = "\203\215\203h\203j\201[";

char D_00241380[16] = "\203O\203\212\201[\203\223";

char D_00241390[16] = "\203S\201[\203\213\203h";

char D_002413A0[16] = "\203u\203\211\203b\203N";

char D_002413B0[16] = "\203z\203\217\203C\203g";

char D_00242450[16] = "training ground";

char D_00242460[16] = "wild things";

char D_00242470[16] = "underbelly";

char D_00242480[16] = "flashback";

char D_00242490[16] = "desperate times";

char D_002424A0[16] = "end of the road";

char D_002424B0[16] = "elimination 1";

char D_002424C0[16] = "elimination 2";

char D_002424D0[16] = "elimination 3";

char D_002424E0[16] = "showdown 1";

char D_002424F0[16] = "showdown 2";

char D_00242500[16] = "showdown 3";

char D_002435C0[264] = "\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201"
    "\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201"
    "\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201@\201I"
    "\201h\201\224\201\220\201\223\201\225\201f\201i\201j\201\226\201{\201C\201|\201D\201^\202O\202P"
    "\202Q\202R\202S\202T\202U\202V\202W\202X\201F\201G\201\203\201\201\201\204\201H\201\227\202`\202a"
    "\202b\202c\202d\202e\202f\202g\202h\202i\202j\202k\202l\202m\202n\202o\202p\202q\202r\202s\202t"
    "\202u\202v\202w\202x\202y\201m\201\217\201n\201O\201Q\201e\202\201\202\202\202\203\202\204\202"
    "\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214\202\215\202\216\202\217\202\220\202"
    "\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230\202\231\202\232\201o\201b\201p\201`"
    "\201E";

char D_002439F0[32] = "Ethernet (Network Adaptor)";

char lit_317_0036CDD0[32] = "Capcom_USB_Device_Searcher";

char D_00247220[16] = "DATA\\ROM\\MODEL\\";

char D_002479E0[24] = "data\\rom\\sound\\ps2\\snd\\";

char D_00247B10[48] = "data/rom/scene/spk/r%03d/sp%02d%02d%02d.bin";

char D_00247B40[32] = "sp%02d%02d%02d.bin";

char D_00247B60[48] = "data/rom/scene/spk/r%03d/sp%02d%02d08.bin";

char D_00247B90[32] = "sp%02d%02d08.bin";

char D_00247BB0[48] = "data/rom/scene/spk/r%03d/spm%02d%02d%02d.bin";

char D_00247BE0[32] = "spm%02d%02d%02d.bin";

char D_00247C00[48] = "data/rom/scene/spk/r%03d/spm%02d%02d08.bin";

char D_00247C30[32] = "spm%02d%02d08.bin";

char D_00247C80[16] = "%s/r%03d.npc";

char D_00247C90[24] = "data/rom/scene/npc_set";

char D_002480B0[32] = "data/rom/netwk/player_11.tm2";

char D_002480D0[32] = "data/rom/netwk/player_12.tm2";

char D_002480F0[32] = "data/rom/netwk/player_15.tm2";

char D_00248110[32] = "data/rom/netwk/player_13.tm2";

char D_00248130[32] = "data/rom/netwk/player_14.tm2";

char D_00248150[32] = "data/rom/netwk/player_16.tm2";

char D_00248170[32] = "data/rom/netwk/player_17.tm2";

char D_00248190[32] = "data/rom/netwk/player_18.tm2";

char D_002481B0[32] = "data/rom/netwk/player_10.tm2";

s16 D_0023B208[8] = {
    200, 280, 360, 0, 95, 145, 195, 245,
};
