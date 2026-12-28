// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > switched_lamps_jobs_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's room with switches and lamps: which lamps are on, and how its models move. */

#include "common.h"
#include "switched_lamps_jobs_f2.h"

SixLampModels D_0074EF30 = {
    {4, 5, 3, 7, 8, 6},
};

TwoSwitchPlaces D_0074EF40 = {
    {{3500.0f, 131.0f, 10713.0f}, {1649.0f, 101.0f, 10431.0f}},
};

SixLampPlaces D_0074EF60 = {
    {
        {3500.0f, 180.0f, 10720.0f},
        {3500.0f, 30.0f, 10720.0f},
        {3500.0f, 130.0f, 10720.0f},
        {1650.0f, 170.0f, 10435.0f},
        {1650.0f, 15.0f, 10435.0f},
        {1650.0f, 100.0f, 10435.0f},
    },
};

u32 D_0074FE20[12] = {
    0x00000000U, 0x00000000U, 0xC0400000U, 0x00000001U, 0x40400000U, 0x00000004U,
    0x00000000U, 0x00000006U, 0x00000000U, 0xFFFFFFFFU, 0x00000000U, 0x00000000U,
};

u32 D_0074FE50[12] = {
    0x00000000U, 0x00000000U, 0x3D0EFAA4U, 0x00000002U, 0xBD0EFAA4U, 0x00000005U,
    0x00000000U, 0x00000007U, 0x00000000U, 0xFFFFFFFFU, 0x00000000U, 0x00000000U,
};

u32 D_0074FE80[12] = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000002U, 0xC0600000U, 0x00000004U,
    0x3FD48D76U, 0x00000006U, 0x00000000U, 0x00000007U, 0x00000000U, 0xFFFFFFFFU,
};

SwayKey *D_0074FEB0[4] = {
    (SwayKey *)D_0074FE20,
    (SwayKey *)D_0074FE50,
    (SwayKey *)D_0074FE80,
    NULL,
};

TwoPlaces D_0074FEC0 = {
    {{3500.0f, 131.0f, 10713.0f}, {1649.0f, 101.0f, 10431.0f}},
};

extern u8 D_0074F018[];
extern u8 D_0074F028[];
extern u8 D_0074F058[];
extern u8 D_0074F138[];
extern u8 D_0074F168[];
extern u8 D_0074F198[];
extern u8 D_0074F1E8[];
extern u8 D_0074F1F8[];
extern u8 D_0074F208[];
extern u8 D_0074F2A8[];
extern u8 D_0074F2B8[];
extern u8 D_0074F308[];
extern u8 D_0074F318[];
extern u8 D_0074F348[];
extern unsigned char D_0074F520[];
extern unsigned char D_0074FC60[];

u32 D_0074EFC0[4] = {
    0xD01000E, 0x140200, 0x2000401, 255,
};

u32 D_0074EFD0[4] = {
    0xB01000C, 0x70200, 0x1000601, 255,
};

u32 D_0074EFE0[8] = {
    0x5020009, 0xD0100, 0x3000B02, 0x303000E, 0xFF0200, 0, 0, 0,
};

u32 D_0074F000[16] = {
    0x9030005, 0x40100, 0x2000601, 0x14010015, 0xFF0100, 0, 0x901000A, 0xB0200, 0x3000D02, 255, 0xE01000F, 0x100100,
    0x2000B01, 255, 0, 0,
};

u32 D_0074F040[12] = {
    0x1010004, 0x50100, 0x1000B02, 0xFF020009, 0, 0, 0xE01000F, 0xD0100, 0xFF02, 0, 0, 0,
};

u32 D_0074F070[8] = {
    0xD02000B, 0x90300, 0x1001402, 0xFF020004, 0, 0, 0, 0,
};

u32 D_0074F090[8] = {
    0xB010009, 0x40200, 0x2000502, 0x14020001, 0xFF0200, 0, 0, 0,
};

u32 D_0074F0B0[40] = {
    3600, 0x24A428, (u32)D_0074EFC0, 3600, 0x24A42C, (u32)D_0074EFD0, 3600, 0x24A430, (u32)D_0074EFE0, 3600, 0x24A434,
    (u32)D_0074F000, 3600, 0x24A438, (u32)D_0074F018, 2700, 0x24A43C, (u32)D_0074F028, 2700, 0x24A440,
    (u32)D_0074F040, 2700, 0x24A444, (u32)D_0074F058, 2700, 0x24A448, (u32)D_0074F070, 2700, 0x24A44C,
    (u32)D_0074F090, 0xFFFF, 0, 0, 0, 0x901000A, 0x100200, 0x2000B01, 255, 0, 0,
};

u32 D_0074F150[12] = {
    0xD01000E, 0x1B0200, 0x1000702, 0xFF030001, 0, 0, 0x6010007, 0x140100, 0x2000401, 255, 0, 0,
};

u32 D_0074F180[12] = {
    0x5020009, 0xD0100, 0x3000B02, 0x303000E, 0xFF0200, 0, 0xB01000C, 0xF0200, 0x1000E01, 255, 0, 0,
};

u32 D_0074F1B0[8] = {
    0x4010005, 0x60100, 0x1000902, 0x14010015, 0xFF0100, 0, 0, 0,
};

u32 D_0074F1D0[20] = {
    0xD02000B, 0x90300, 0x2001B02, 0x1010007, 0xFF0300, 0, 0x14010004, 0x10100, 0x3000502, 255, 0xB01000C, 0xD0100,
    0x2000302, 255, 0x6010007, 0x150100, 0x1001401, 255, 0, 0,
};

u32 D_0074F220[44] = {
    3600, 0x24A450, (u32)D_0074F138, 3600, 0x24A454, (u32)D_0074F150, 3600, 0x24A458, (u32)D_0074F168, 3600, 0x24A45C,
    (u32)D_0074F180, 3600, 0x24A460, (u32)D_0074F198, 2700, 0x24A464, (u32)D_0074F1B0, 2700, 0x24A468,
    (u32)D_0074F1D0, 2700, 0x24A46C, (u32)D_0074F1E8, 2700, 0x24A470, (u32)D_0074F1F8, 2700, 0x24A474,
    (u32)D_0074F208, 0xFFFF, 0, 0, 0, 0xD01000E, 0x140200, 0x1000401, 255, 0xB01000C, 0x70200, 0x1000601, 255, 0, 0,
};

u32 D_0074F2D0[8] = {
    0x5020009, 0xD0100, 0x3000E03, 0xB020003, 0xFF0300, 0, 0, 0,
};

u32 D_0074F2F0[16] = {
    0x6020005, 0x40200, 0x1000901, 0x14010015, 0xFF0100, 0, 0x901000A, 0xB0200, 0xFF01, 0, 0xE01000F, 0x100100,
    0x2000B01, 255, 0, 0,
};

u32 D_0074F330[12] = {
    0x1010004, 0x50200, 0x2001403, 0xD02000B, 0x90300, 0xFF02, 0xE01000F, 0xD0100, 0xFF02, 0, 0, 0,
};

u32 D_0074F360[8] = {
    0xD02000B, 0x90300, 0x1001402, 0xFF020004, 0, 0, 0, 0,
};

u32 D_0074F380[8] = {
    0xB010009, 0x50200, 0x1000402, 0x14010001, 0xFF0200, 0, 0, 0,
};

u32 D_0074F3A0[40] = {
    2700, 0x24A478, (u32)D_0074F2A8, 2700, 0x24A47C, (u32)D_0074F2B8, 2700, 0x24A480, (u32)D_0074F2D0, 2700, 0x24A484,
    (u32)D_0074F2F0, 2700, 0x24A488, (u32)D_0074F308, 2700, 0x24A48C, (u32)D_0074F318, 2700, 0x24A490,
    (u32)D_0074F330, 2700, 0x24A494, (u32)D_0074F348, 2700, 0x24A498, (u32)D_0074F360, 2700, 0x24A49C,
    (u32)D_0074F380, 0xFFFF, 0, 0, 0, 0x901000A, 0x100200, 0x2000B01, 255, 0, 0,
};

u32 D_0074F5B0[8] = {
    0xD01000E, 0x140200, 0x1000401, 0x5020001, 0xFF0300, 0, 0, 0,
};

u32 D_0074F5D0[8] = {
    0xB01000C, 0x70200, 0x1000601, 0x901000A, 0xFF0100, 0, 0, 0,
};

u32 D_0074F5F0[8] = {
    0xB010009, 0x50300, 0x2000D01, 0x303000E, 0x1B0200, 0x3000101, 0xFF010007, 0,
};

u32 D_0074F610[8] = {
    0x4010005, 0x90100, 0x1001501, 0x7010014, 0x1B0300, 0xFF01, 0, 0,
};

u32 D_0074F630[8] = {
    0x901000A, 0xB0200, 0x3000D01, 0x1010004, 0x50200, 0x2001402, 255, 0,
};

u32 D_0074F650[8] = {
    0xE01000F, 0x100100, 0x2000B01, 0x4010005, 0x60100, 0x1000902, 255, 0,
};

u32 D_0074F670[8] = {
    0x1010004, 0x50200, 0x2001402, 0x901000B, 0xD0200, 0x2000E03, 0xFF020003, 0,
};

u32 D_0074F690[8] = {
    0xE01000F, 0xD0100, 0x1001502, 0xFF010014, 0, 0, 0, 0,
};

u32 D_0074F6B0[8] = {
    0xD02000B, 0x90300, 0x1001402, 0x1B020004, 0x10100, 0x1000701, 255, 0,
};

u32 D_0074F6D0[8] = {
    0xB010009, 0x50200, 0x3000401, 0x10020006, 0xFF0100, 0, 0, 0,
};

u32 D_0074F6F0[36] = {
    1800, 0x24A4C8, (u32)D_0074F5B0, 1800, 0x24A4CC, (u32)D_0074F5D0, 1800, 0x24A4D0, (u32)D_0074F5F0, 1800, 0x24A4D4,
    (u32)D_0074F610, 1800, 0x24A4D8, (u32)D_0074F630, 1800, 0x24A4DC, (u32)D_0074F650, 1800, 0x24A4E0,
    (u32)D_0074F670, 1800, 0x24A4E4, (u32)D_0074F690, 1800, 0x24A4E8, (u32)D_0074F6B0, 1800, 0x24A4EC,
    (u32)D_0074F6D0, 0xFFFF, 0, 0, 0, 0, 0,
};

u32 D_0074F780[8] = {
    0x901000A, 0x100200, 0x1000B01, 0x6010007, 0x1B0100, 0xFF01, 0, 0,
};

u32 D_0074F7A0[8] = {
    0xD01000E, 0x1B0200, 0x1000702, 0x4010001, 0x50100, 0x2001403, 255, 0,
};

u32 D_0074F7C0[8] = {
    0x1B030007, 0x60100, 0x1001401, 0x10020004, 0xB0100, 0xFF02, 0, 0,
};

u32 D_0074F7E0[8] = {
    0xB010009, 0x50300, 0x3000D01, 0x302000E, 0x150200, 0x1001401, 255, 0,
};

u32 D_0074F800[8] = {
    0xB01000C, 0xF0100, 0x1000E01, 0x901000A, 0xFF0200, 0, 0, 0,
};

u32 D_0074F820[8] = {
    0x9030005, 0x40100, 0x2000601, 0x14010015, 0x100100, 0x1000B01, 255, 0,
};

u32 D_0074F840[8] = {
    0xD02000B, 0x90300, 0x1001B03, 0x7030001, 0x50100, 0x2000602, 0xFF030004, 0,
};

u32 D_0074F860[8] = {
    0x5020004, 0x10300, 0x1001401, 0x1B030007, 0x60100, 0xFF01, 0, 0,
};

u32 D_0074F880[8] = {
    0xB01000C, 0xD0100, 0x2000E02, 0x901000A, 0xFF0200, 0, 0, 0,
};

u32 D_0074F8A0[8] = {
    0x6010007, 0x1B0100, 0x1001501, 0xF010014, 0xE0100, 0xFF01, 0, 0,
};

u32 D_0074F8C0[36] = {
    1800, 0x24A4F0, (u32)D_0074F780, 1800, 0x24A4F4, (u32)D_0074F7A0, 1800, 0x24A4F8, (u32)D_0074F7C0, 1800, 0x24A4FC,
    (u32)D_0074F7E0, 1800, 0x24A500, (u32)D_0074F800, 1800, 0x24A504, (u32)D_0074F820, 1800, 0x24A508,
    (u32)D_0074F840, 1800, 0x24A50C, (u32)D_0074F860, 1800, 0x24A510, (u32)D_0074F880, 1800, 0x24A514,
    (u32)D_0074F8A0, 0xFFFF, 0, 0, 0, 0, 0,
};

u32 D_0074F950[8] = {
    0xD01000E, 0x140200, 0x2000401, 0x1030005, 0xFF0100, 0, 0, 0,
};

u32 D_0074F970[8] = {
    0xB01000C, 0x70200, 0x1000601, 0xA01001B, 0x90100, 0xFF02, 0, 0,
};

u32 D_0074F990[8] = {
    0x5020009, 0xB0100, 0x3000D03, 0x302000E, 0x1B0200, 0x3000101, 0xFF010007, 0,
};

u32 D_0074F9B0[8] = {
    0x9030005, 0x40100, 0x1001501, 0x7010014, 0x1B0300, 0xFF01, 0, 0,
};

u32 D_0074F9D0[8] = {
    0x901000A, 0xB0200, 0x3000D01, 0x5020004, 0x10200, 0x2001402, 255, 0,
};

u32 D_0074F9F0[8] = {
    0xE01000F, 0x100100, 0x2000B01, 0x4010005, 0x60100, 0x1000902, 255, 0,
};

u32 D_0074FA10[8] = {
    0x5020004, 0x10200, 0x2001402, 0x901000B, 0xD0200, 0x2000E03, 255, 0,
};

u32 D_0074FA30[8] = {
    0xE01000F, 0xD0100, 0x1001502, 0xFF010014, 0, 0, 0, 0,
};

u32 D_0074FA50[8] = {
    0xD02000B, 0x90300, 0x1001402, 0x1B020004, 0x10100, 0x1000703, 255, 0,
};

u32 D_0074FA70[8] = {
    0xB010009, 0x50200, 0x1000401, 0x10020006, 0xFF0100, 0, 0, 0,
};

u32 D_0074FA90[36] = {
    900, 0x24A518, (u32)D_0074F950, 900, 0x24A51C, (u32)D_0074F970, 900, 0x24A520, (u32)D_0074F990, 900, 0x24A524,
    (u32)D_0074F9B0, 900, 0x24A528, (u32)D_0074F9D0, 900, 0x24A52C, (u32)D_0074F9F0, 900, 0x24A530, (u32)D_0074FA10,
    900, 0x24A534, (u32)D_0074FA30, 900, 0x24A538, (u32)D_0074FA50, 900, 0x24A53C, (u32)D_0074FA70, 0xFFFF, 0, 0, 0,
    0, 0,
};

u32 D_0074FCF0[4] = {
    (u32)D_0074F0B0, (u32)D_0074F220, (u32)D_0074F0B0, (u32)D_0074F220,
};

u32 D_0074FD00[4] = {
    (u32)D_0074F3A0, (u32)D_0074F520, (u32)D_0074F3A0, (u32)D_0074F520,
};

u32 D_0074FD10[4] = {
    (u32)D_0074F6F0, (u32)D_0074F8C0, (u32)D_0074F6F0, (u32)D_0074F8C0,
};

u32 D_0074FD20[4] = {
    (u32)D_0074FA90, (u32)D_0074FC60, (u32)D_0074FA90, (u32)D_0074FC60,
};

PlaceNumberRow **D_0074FD30[4] = {
    (PlaceNumberRow **)D_0074FCF0, (PlaceNumberRow **)D_0074FD00, (PlaceNumberRow **)D_0074FD10,
    (PlaceNumberRow **)D_0074FD20,
};

typedef struct {
    s8 room;
    s8 entry;
    s8 variant;
} RoomVariant;

unsigned char D_0074F520[132] = {
    0x8C, 0x0A, 0, 0, 0xA0, 0xA4, 0x24, 0, 0x28, 0xF4, 0x74, 0, 0x8C, 0x0A, 0, 0, 0xA4, 0xA4, 0x24, 0, 0x40, 0xF4,
    0x74, 0, 0x8C, 0x0A, 0, 0, 0xA8, 0xA4, 0x24, 0, 0x58, 0xF4, 0x74, 0, 0x8C, 0x0A, 0, 0, 0xAC, 0xA4, 0x24, 0, 0x70,
    0xF4, 0x74, 0, 0x8C, 0x0A, 0, 0, 0xB0, 0xA4, 0x24, 0, 0x88, 0xF4, 0x74, 0, 0x8C, 0x0A, 0, 0, 0xB4, 0xA4, 0x24, 0,
    0xA0, 0xF4, 0x74, 0, 0x8C, 0x0A, 0, 0, 0xB8, 0xA4, 0x24, 0, 0xC0, 0xF4, 0x74, 0, 0x8C, 0x0A, 0, 0, 0xBC, 0xA4,
    0x24, 0, 0xD8, 0xF4, 0x74, 0, 0x8C, 0x0A, 0, 0, 0xC0, 0xA4, 0x24, 0, 0xF0, 0xF4, 0x74, 0, 0x8C, 0x0A, 0, 0, 0xC4,
    0xA4, 0x24, 0, 8, 0xF5, 0x74, 0, 0xFF, 0xFF, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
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

unsigned char D_0074FC60[132] = {
    0x84, 3, 0, 0, 0x40, 0xA5, 0x24, 0, 0x20, 0xFB, 0x74, 0, 0x84, 3, 0, 0, 0x44, 0xA5, 0x24, 0, 0x40, 0xFB, 0x74, 0,
    0x84, 3, 0, 0, 0x48, 0xA5, 0x24, 0, 0x60, 0xFB, 0x74, 0, 0x84, 3, 0, 0, 0x4C, 0xA5, 0x24, 0, 0x80, 0xFB, 0x74, 0,
    0x84, 3, 0, 0, 0x50, 0xA5, 0x24, 0, 0xA0, 0xFB, 0x74, 0, 0x84, 3, 0, 0, 0x54, 0xA5, 0x24, 0, 0xC0, 0xFB, 0x74, 0,
    0x84, 3, 0, 0, 0x58, 0xA5, 0x24, 0, 0xE0, 0xFB, 0x74, 0, 0x84, 3, 0, 0, 0x5C, 0xA5, 0x24, 0, 0, 0xFC, 0x74, 0,
    0x84, 3, 0, 0, 0x60, 0xA5, 0x24, 0, 0x20, 0xFC, 0x74, 0, 0x84, 3, 0, 0, 0x64, 0xA5, 0x24, 0, 0x40, 0xFC, 0x74, 0,
    0xFF, 0xFF, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* Moves or turns a model of the room by its keys each time its job is switched on, with a sound.
   Runs as entry 1 of the table that resolve_scenario_callback_pointer reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void ModelTask_MoveWhenSwitched(SwitchedModelTask *t) {
    Vec3 at;
    Mat44 turn;
    TwoPlaces places = D_0074FEC0;
    SwayKey *k;
    f32 y;
    u16 n;
    RoomModelMats *room = &D_00470090;

    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->mtx = room->at[t->slot];
        bind_model_slot_to_external_pose_and_copy_current_pose(t->slot, &t->mtx);
        break;
    case 1:
        if (t->job != NULL && t->job->on != 0) {
            t->act[0]++;
            t->timer0 = 0;
            t->timer1 = 0;
            if (t->kind == 0) {
                if (t->which == 0) {
                    at = places.at[0];
                    request_bank2_sound_remapped(&at, 0x62);
                } else {
                    at = places.at[1];
                    request_bank2_sound_remapped(&at, 0x61);
                }
            }
        }
        break;
    case 2:
        for (n = 0; n < gOptionsHalfRate[0] + 1; n++) {
            k = &D_0074FEB0[t->kind][t->timer1];
            switch (t->kind) {
            case 0:
            case 2:
                y = (k[1].y - k[0].y) * (f32)(t->timer0 - k[0].frame) / (f32)(k[1].frame - k[0].frame);
                y += k[0].y;
                t->timer0++;
                if (k[1].frame <= t->timer0) {
                    k++;
                    t->timer1++;
                }
                if (k[1].frame < 0) {
                    t->act[0]--;
                }
                t->mtx.m[3][0] = room->at[t->slot].m[3][0];
                t->mtx.m[3][1] = room->at[t->slot].m[3][1];
                t->mtx.m[3][2] = room->at[t->slot].m[3][2] + y;
                t->mtx.m[3][3] = room->at[t->slot].m[3][3];
                break;
            case 1:
                y = (k[1].y - k[0].y) * (f32)(t->timer0 - k[0].frame) / (f32)(k[1].frame - k[0].frame);
                y += k[0].y;
                t->timer0++;
                if (k[1].frame <= t->timer0) {
                    k++;
                    t->timer1++;
                }
                if (k[1].frame < 0) {
                    t->act[0]--;
                }
                func_00340310(0, (u16)flConvertRtoS(y), 0, &turn);
                flmatMul33(&t->mtx, &room->at[t->slot], &turn);
                t->mtx.m[3][0] = room->at[t->slot].m[3][0];
                t->mtx.m[3][1] = room->at[t->slot].m[3][1];
                t->mtx.m[3][2] = room->at[t->slot].m[3][2];
                t->mtx.m[3][3] = room->at[t->slot].m[3][3];
                break;
            }
        }
        break;
    }
}

/* Picks one of four patterns, by the difficulty, and sets the flags of its lamps for step `k`; alone, also the variants
   of the rooms it changes. Below 0 it puts all back.
   Runs when Job_TurnToNextFlag calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_SetLampPattern(Job *j, s32 k) {
    LampPattern **sets;
    LampPattern *rows;
    s32 base;
    s32 lamps;
    s32 n;
    u16 i;
    s8 *p;
    s8 *v;

    sets = (LampPattern **)D_0074FD30[gGameDifficulty[0]];
    rows = sets[random_number(0) & 3];
    for (i = 0; rows[i].room >= 0; i++) {
    }
    n = i;
    base = ((LampPatternArgs *)j)->first;
    lamps = ((LampPatternArgs *)j)->lamps;
    for (i = 0; i < n; i++) {
        s32 id = base + i;
        D_0048AC10.flagBanks[7][id >> 5] &= ~(1 << (id & 31));
    }
    for (i = 0; i < 28; i++) {
        s32 id = lamps + i;
        D_0048AC10.flagBanks[0][id >> 5] &= ~(1 << (id & 31));
        D_0048AC10.flagBanks[3][id >> 5] &= ~(1 << (id & 31));
    }
    if (k >= 0) {
        s32 id;

        D_0048AC10.flagBanks[0][((LampPatternArgs *)j)->flag >> 5] |= 1 << (((LampPatternArgs *)j)->flag & 31);
        id = base + k;
        gGlobalFlags[id >> 5] |= 1 << (id & 31);
        p = rows[k].flags;
        for (i = 0; p[i] >= 0; i++) {
            s32 id = lamps + p[i];
            D_0048AC10.flagBanks[0][id >> 5] |= 1 << (id & 31);
        }
        if (is_session_offline() == 1) {
            v = rows[k].variants;
            for (i = 0; i < D_0024B2A8; i++) {
                select_single_resource_variant(D_0076AE40[i].room, D_0076AE40[i].variant, D_0076AE40[i].before);
            }
            D_0024B2A8 = 0;
            for (i = 0; v[0] > 0; i++) {
                D_0076AE40[i].room = v[0];
                D_0076AE40[i].variant = v[1];
                D_0076AE40[i].before = func_7D63E0(v[0], v[1]);
                select_single_resource_variant(v[0], v[1], v[2]);
                v += 3;
                D_0024B2A8++;
            }
        }
    } else {
        if (is_session_offline() == 1) {
            for (i = 0; i < D_0024B2A8; i++) {
                select_single_resource_variant(D_0076AE40[i].room, D_0076AE40[i].variant, D_0076AE40[i].before);
            }
            D_0024B2A8 = 0;
        }
        k = 0;
    }
    D_00491278[0] = rows[k].room;
}

/* Makes the tasks of nine models, shows the lamps whose flags are set, and breaks those that are on when its flag
   comes.
   Runs as entry 9 of the table that ScenarioTask_RunTypeHandlerA reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_RunSwitchedLamps(Job *j) {
    SwitchLampsJob *w = (SwitchLampsJob *)j;
    SixLampModels slots = D_0074EF30;
    TwoSwitchPlaces spots = D_0074EF40;
    SixLampPlaces lamps = D_0074EF60;
    RoomModelsShown *room = (RoomModelsShown *)&D_00470090;
    Vec3 at;
    SwitchedModelTask *task;
    s32 base;
    u16 i;
    u16 k;
    u8 any;
    s32 id;
    s32 slot;

    if (((ActorF2 *)&gPlayers[j->player])->unkBB4 != 0) {
        Job_Clear(j);
        return;
    }
    switch (j->step) {
    case 0:
        j->step++;
        w->on = 0;
        w->wait = 150;
        for (i = 0; i < 9; i++) {
            if ((task = create_callback_task(j, ModelTask_MoveWhenSwitched)) == NULL) {
                break;
            }
            if (i <= 2) {
                task->slot = resolve_resource_byte_id_table32((u8)i);
                task->kind = i & 1;
                task->which = i;
            } else {
                task->slot = resolve_resource_byte_id_table32((u8)slots.v[i - 3]);
                task->kind = 2;
                task->which = j->args[0] + (i - 3);
            }
        }
    case 1:
        if (D_0048AC10.flagBanks[0][(u32)j->args[1] >> 5] & (1 << (j->args[1] & 31))) {
            j->step++;
            base = j->args[0];
            for (i = 0; i < 2; i++) {
                any = 0;
                for (k = 0; k < 3; k++) {
                    id = base + i * 3 + k;
                    if (D_0048AC10.flagBanks[6][id >> 5] & (1 << (id & 31))) {
                        any = 1;
                        at = lamps.at[i * 3 + k];
                        func_005B0DC0(&at, -0x8000, i);
                    }
                }
                if (any) {
                    at = spots.at[i];
                    request_bank2_sound_remapped(&at, 0x6A);
                }
            }
        } else {
            if (w->on != 0) {
                w->on = 0;
                w->wait = 150;
            } else if (--w->wait <= 0) {
                w->on = 1;
            }
            base = j->args[0];
            for (i = 0; i < 6; i++) {
                slot = resolve_resource_byte_id_table32((u8)slots.v[i]);
                id = base + i;
                if (D_0048AC10.flagBanks[6][id >> 5] & (1 << (id & 31))) {
                    room->shown[slot] &= 0x7F;
                } else {
                    room->shown[slot] |= 0x80;
                }
            }
        }
        break;
    case 2:
        Job_Clear(j);
        break;
    }
}

u32 D_0074F440[12] = {
    0xD01000E, 0x1B0200, 0x1000702, 0xFF030001, 0, 0, 0x6010007, 0x140100, 0x2000401, 255, 0, 0,
};

u32 D_0074F470[12] = {
    0x5020009, 0xB0100, 0x2000D03, 0x303000E, 0xFF0200, 0, 0xB01000C, 0xF0100, 0x1000E01, 255, 0, 0,
};

u32 D_0074F4A0[8] = {
    0x4010005, 0x60100, 0x1000902, 0x14010015, 0xFF0100, 0, 0, 0,
};

u32 D_0074F4C0[12] = {
    0x901000B, 0xD0200, 0x2001B03, 0x1010007, 0xFF0200, 0, 0x1010004, 0x50100, 0x1001403, 255, 0, 0,
};

u32 D_0074F4F0[12] = {
    0xB01000C, 0xD0100, 0x3000E02, 0xFF020003, 0, 0, 0x6010007, 0x150100, 0x1001401, 255, 0, 0,
};

u32 D_0074FB20[8] = {
    0x901000A, 0x100100, 0x2000B01, 0x6010007, 0x1B0100, 0xFF01, 0, 0,
};

u32 D_0074FB40[8] = {
    0xD01000E, 0x1B0200, 0x1000101, 0x4010007, 0x50200, 0x2001403, 255, 0,
};

u32 D_0074FB60[8] = {
    0x6010007, 0x1B0100, 0x1001401, 0x10020004, 0xB0100, 0xFF01, 0, 0,
};

u32 D_0074FB80[8] = {
    0x5020009, 0xB0100, 0x3000D03, 0x1503000E, 0x140100, 0xFF01, 0, 0,
};

u32 D_0074FBA0[8] = {
    0xB01000C, 0xF0100, 0x1000E01, 0x901000A, 0xFF0200, 0, 0, 0,
};

u32 D_0074FBC0[8] = {
    0x9030005, 0x40100, 0x2000601, 0x14010015, 0x100100, 0x2000B01, 255, 0,
};

u32 D_0074FBE0[8] = {
    0xD02000B, 0x90300, 0x1001B03, 0x7030001, 0x50100, 0x3000401, 0xFF020006, 0,
};
