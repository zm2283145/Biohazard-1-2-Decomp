// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > partner ai > weapons.c */
/* SINGLE.BIN, the computer-controlled partner: its weapons: how good each one it carries is, which one it should
   have in hand, and the parts of a fight that turn on what it holds: a plan picked at random, the reach, and pulling
   the trigger. They share classify_record_empty_state, which the compiler has to see as this file's own. */
#include "partner_ai.h"
#include "partner_ai_talking.h"

typedef struct {
    u8 unk0[0x820];
    u8 *bone[16];       /* 0x820: its bones (position at 0x30) */
} PartnerModel;

static s32 classify_record_empty_state(DrawObjFull *obj);
extern u8 D_006E594B[][0x44];       /* (gWeapons + 0xB) a weapon's reach, in hundreds */
extern PartnerOdds D_00839530[];     /* (D_00839500 + 0x30) */

#ifdef VERSION_F2
/* match: declared with a byte for the slot, though the function takes an int, so that the call passes the byte as
   it is. */
u8 Partner_RankCapsuleShooter(DrawObjFull *obj, u8 item);
#endif

typedef struct {
    s32 v[4];
} RangeBits;

RangeBits D_0083A290 = { { -0x13100309, 0x44634400, 0x4020400, 0x4000000 } };    /* per rounds left (0-3): bit character * 4 + range */

typedef struct {
    u16 id;             /* 0xFFFF ends */
    u8 min;             /* rounds in it, min-max */
    u8 max;
    u8 rank;            /* lower is better */
    u8 unk5;
} WeaponRank;

#ifdef VERSION_F2
WeaponRank D_00839D50[25] = {
    { 0x0197, 1, 255, 142, 20 },
    { 0x001E, 1, 255, 105, 15 },
    { 0x001E, 0, 0, 191, 0 },
    { 0x0067, 1, 255, 131, 25 },
    { 0x0068, 1, 255, 154, 15 },
    { 0x0069, 1, 255, 166, 5 },
    { 0x006E, 1, 255, 145, 15 },
    { 0x006F, 1, 255, 165, 10 },
    { 0x0070, 1, 255, 167, 5 },
    { 0x006A, 1, 255, 143, 15 },
    { 0x0066, 1, 255, 155, 15 },
    { 0x0064, 1, 255, 139, 15 },
    { 0x0065, 1, 255, 156, 10 },
    { 0x0071, 1, 255, 75, 30 },
    { 0x0075, 1, 255, 73, 40 },
    { 0x0073, 1, 255, 74, 20 },
    { 0x0074, 1, 255, 141, 15 },
    { 0x0077, 1, 255, 168, 5 },
    { 0x0076, 1, 255, 138, 10 },
    { 0x009E, 1, 255, 85, 30 },
    { 0x009F, 1, 255, 83, 30 },
    { 0x009D, 1, 255, 39, 30 },
    { 0x006B, 1, 255, 140, 10 },
    { 0x006D, 1, 255, 18, 50 },
    { 0xFFFF, 0, 0, 0, 0 },
};
#else
WeaponRank D_00839D50[26] = {
    { 0x0197, 1, 255, 100, 20 },
    { 0x0067, 1, 255, 78, 25 },
    { 0x0068, 1, 255, 79, 15 },
    { 0x0069, 1, 255, 92, 5 },
    { 0x006E, 1, 255, 81, 15 },
    { 0x006F, 1, 255, 82, 10 },
    { 0x0070, 1, 255, 93, 5 },
    { 0x0066, 1, 255, 84, 15 },
    { 0x0064, 1, 255, 85, 15 },
    { 0x0065, 1, 255, 86, 10 },
    { 0x006A, 1, 255, 80, 15 },
    { 0x0075, 1, 255, 72, 40 },
    { 0x0073, 1, 255, 73, 20 },
    { 0x0071, 1, 255, 74, 30 },
    { 0x0074, 1, 255, 76, 15 },
    { 0x0077, 1, 255, 95, 5 },
    { 0x0076, 1, 255, 77, 10 },
    { 0x009F, 1, 255, 88, 30 },
    { 0x009E, 1, 255, 90, 30 },
    { 0x009D, 1, 255, 87, 30 },
    { 0x009C, 1, 255, 89, 30 },
    { 0x006D, 1, 255, 71, 50 },
    { 0x006B, 1, 255, 83, 10 },
    { 0x006C, 1, 255, 94, 5 },
    { 0x009B, 1, 255, 91, 1 },
    { 0xFFFF, 0, 0, 0, 0 },
};
#endif     /* by weapon class (ItemSlot_TestFlags 0xF000): 0x1000 */
#ifdef VERSION_F2
WeaponRank D_00839DF0[35] = {
    { 0x0190, 1, 255, 15, 60 },
    { 0x0190, 0, 0, 174, 0 },
    { 0x0191, 1, 255, 16, 40 },
    { 0x0191, 0, 0, 175, 0 },
    { 0x0000, 10, 255, 48, 40 },
    { 0x0000, 4, 9, 87, 30 },
    { 0x0000, 1, 3, 104, 15 },
    { 0x0000, 0, 0, 126, 0 },
    { 0x0001, 10, 255, 45, 40 },
    { 0x0001, 4, 9, 80, 30 },
    { 0x0001, 1, 3, 100, 15 },
    { 0x0001, 0, 0, 127, 0 },
    { 0x0002, 10, 255, 46, 40 },
    { 0x0002, 4, 9, 81, 30 },
    { 0x0002, 1, 3, 101, 15 },
    { 0x0002, 0, 0, 128, 0 },
    { 0x0004, 4, 255, 21, 60 },
    { 0x0004, 1, 3, 29, 50 },
    { 0x0004, 0, 0, 121, 0 },
    { 0x0008, 10, 255, 47, 40 },
    { 0x0008, 4, 9, 71, 30 },
    { 0x0008, 1, 3, 102, 15 },
    { 0x0008, 0, 0, 129, 0 },
    { 0x0003, 4, 255, 20, 60 },
    { 0x0003, 1, 3, 28, 50 },
    { 0x0003, 0, 0, 120, 0 },
    { 0x0007, 10, 255, 43, 60 },
    { 0x0007, 4, 9, 86, 50 },
    { 0x0007, 1, 3, 103, 40 },
    { 0x0007, 0, 0, 130, 0 },
    { 0x0005, 10, 255, 44, 40 },
    { 0x0005, 4, 9, 79, 30 },
    { 0x0005, 1, 3, 99, 15 },
    { 0x0005, 0, 0, 125, 0 },
    { 0xFFFF, 0, 0, 0, 0 },
};
#else
WeaponRank D_00839DF0[35] = {
    { 0x0190, 1, 255, 5, 60 },
    { 0x0190, 0, 0, 101, 0 },
    { 0x0191, 1, 255, 28, 40 },
    { 0x0191, 0, 0, 148, 0 },
    { 0x0000, 10, 255, 29, 40 },
    { 0x0000, 4, 9, 44, 30 },
    { 0x0000, 1, 3, 61, 15 },
    { 0x0000, 0, 0, 149, 0 },
    { 0x0001, 10, 255, 30, 40 },
    { 0x0001, 4, 9, 45, 30 },
    { 0x0001, 1, 3, 62, 15 },
    { 0x0001, 0, 0, 150, 0 },
    { 0x0004, 4, 255, 9, 60 },
    { 0x0004, 1, 3, 17, 50 },
    { 0x0004, 0, 0, 134, 0 },
    { 0x0008, 10, 255, 32, 40 },
    { 0x0008, 4, 9, 47, 30 },
    { 0x0008, 1, 3, 64, 15 },
    { 0x0008, 0, 0, 152, 0 },
    { 0x0020, 0, 255, 6, 60 },
    { 0x0003, 4, 255, 8, 60 },
    { 0x0003, 1, 3, 16, 50 },
    { 0x0003, 0, 0, 133, 0 },
    { 0x0002, 10, 255, 31, 40 },
    { 0x0007, 10, 255, 33, 60 },
    { 0x0007, 4, 9, 48, 50 },
    { 0x0007, 1, 3, 65, 40 },
    { 0x0007, 0, 0, 153, 0 },
    { 0x0002, 4, 9, 46, 30 },
    { 0x0002, 1, 3, 63, 15 },
    { 0x0002, 0, 0, 151, 0 },
    { 0x0006, 6, 255, 10, 60 },
    { 0x0006, 1, 3, 18, 50 },
    { 0x0006, 1, 3, 135, 0 },
    { 0xFFFF, 0, 0, 0, 0 },
};
#endif     /* 0x2000 */
#ifdef VERSION_F2
WeaponRank D_00839ED0[32] = {
    { 0x000B, 4, 255, 41, 50 },
    { 0x000B, 1, 3, 67, 40 },
    { 0x000B, 0, 0, 124, 0 },
    { 0x000C, 4, 255, 42, 50 },
    { 0x000C, 1, 3, 68, 40 },
    { 0x000C, 0, 0, 122, 0 },
    { 0x0017, 6, 255, 23, 60 },
    { 0x0017, 3, 5, 33, 50 },
    { 0x0017, 1, 2, 64, 40 },
    { 0x0017, 0, 0, 117, 0 },
    { 0x0018, 6, 255, 24, 60 },
    { 0x0018, 3, 5, 34, 50 },
    { 0x0018, 1, 2, 65, 40 },
    { 0x0018, 0, 0, 118, 0 },
    { 0x0019, 6, 255, 25, 60 },
    { 0x0019, 3, 5, 35, 50 },
    { 0x0019, 1, 2, 66, 40 },
    { 0x0019, 0, 0, 119, 0 },
    { 0x000E, 20, 255, 31, 60 },
    { 0x000E, 10, 19, 49, 40 },
    { 0x000E, 4, 9, 69, 40 },
    { 0x000E, 1, 3, 97, 40 },
    { 0x000E, 0, 0, 115, 0 },
    { 0x000A, 20, 255, 32, 60 },
    { 0x000A, 10, 19, 50, 40 },
    { 0x000A, 4, 9, 70, 40 },
    { 0x000A, 1, 3, 98, 40 },
    { 0x000A, 0, 0, 116, 0 },
    { 0x0014, 1, 255, 5, 60 },
    { 0x000D, 1, 255, 17, 40 },
    { 0x000D, 0, 0, 40, 0 },
    { 0xFFFF, 0, 0, 0, 0 },
};
#else
WeaponRank D_00839ED0[42] = {
    { 0x000B, 4, 255, 27, 50 },
    { 0x000B, 1, 3, 43, 40 },
    { 0x000B, 0, 0, 146, 0 },
    { 0x001B, 6, 255, 15, 60 },
    { 0x001B, 3, 5, 26, 50 },
    { 0x001B, 1, 2, 42, 40 },
    { 0x001B, 0, 0, 140, 0 },
    { 0x0019, 6, 255, 13, 60 },
    { 0x0019, 3, 5, 24, 50 },
    { 0x0019, 1, 2, 40, 40 },
    { 0x0019, 0, 0, 138, 0 },
    { 0x0017, 6, 255, 11, 60 },
    { 0x0017, 3, 5, 22, 50 },
    { 0x0017, 1, 2, 38, 40 },
    { 0x0017, 0, 0, 136, 0 },
    { 0x000E, 20, 255, 20, 60 },
    { 0x000E, 10, 19, 36, 40 },
    { 0x000E, 4, 9, 36, 40 },
    { 0x000E, 1, 3, 68, 40 },
    { 0x000E, 0, 0, 155, 0 },
    { 0x000A, 20, 255, 21, 60 },
    { 0x000A, 10, 19, 37, 40 },
    { 0x000A, 4, 9, 37, 40 },
    { 0x000A, 1, 3, 69, 40 },
    { 0x000A, 0, 0, 156, 0 },
    { 0x0014, 1, 255, 7, 60 },
    { 0x0013, 20, 255, 19, 60 },
    { 0x0013, 10, 19, 35, 40 },
    { 0x0013, 4, 9, 35, 40 },
    { 0x0013, 1, 3, 67, 40 },
    { 0x0013, 0, 0, 154, 0 },
    { 0x0018, 6, 255, 12, 60 },
    { 0x0018, 3, 5, 23, 50 },
    { 0x0018, 1, 2, 39, 40 },
    { 0x0018, 0, 0, 137, 0 },
    { 0x001A, 6, 255, 14, 60 },
    { 0x001A, 3, 5, 25, 50 },
    { 0x001A, 1, 2, 41, 40 },
    { 0x001A, 0, 0, 139, 0 },
    { 0x000D, 1, 2, 70, 40 },
    { 0x000D, 0, 0, 176, 0 },
    { 0xFFFF, 0, 0, 0, 0 },
};
#endif     /* 0x4000 */
#ifdef VERSION_F2
WeaponRank D_00839FD0[22] = {
    { 0x000F, 6, 255, 27, 0 },
    { 0x000F, 1, 5, 36, 0 },
    { 0x000F, 0, 0, 172, 0 },
    { 0x0012, 6, 255, 19, 15 },
    { 0x0012, 1, 5, 26, 10 },
    { 0x0012, 0, 0, 153, 0 },
    { 0x0010, 6, 255, 37, 0 },
    { 0x0010, 1, 5, 77, 0 },
    { 0x0010, 0, 0, 176, 0 },
    { 0x0011, 6, 255, 38, 0 },
    { 0x0011, 1, 5, 78, 0 },
    { 0x0011, 0, 0, 177, 0 },
    { 0x001C, 6, 255, 82, 15 },
    { 0x001C, 1, 5, 132, 10 },
    { 0x001C, 0, 0, 190, 0 },
    { 0x001D, 6, 255, 133, 30 },
    { 0x001D, 1, 5, 146, 20 },
    { 0x001D, 0, 0, 189, 0 },
    { 0x0072, 1, 255, 76, 30 },
    { 0x0013, 1, 255, 6, 0 },
    { 0x006C, 1, 255, 4, 0 },
    { 0xFFFF, 0, 0, 0, 0 },
};
#else
WeaponRank D_00839FD0[12] = {
    { 0x001F, 10, 255, 34, 20 },
    { 0x001F, 4, 9, 49, 15 },
    { 0x001F, 1, 3, 66, 10 },
    { 0x001F, 0, 0, 177, 0 },
    { 0x001C, 6, 255, 96, 15 },
    { 0x001C, 1, 5, 98, 10 },
    { 0x001C, 0, 0, 175, 0 },
    { 0x0072, 1, 255, 75, 30 },
    { 0x001D, 6, 255, 97, 30 },
    { 0x001D, 1, 5, 99, 20 },
    { 0x001D, 0, 0, 174, 0 },
    { 0xFFFF, 0, 0, 0, 0 },
};
#endif     /* 0x8000 */
#ifdef VERSION_F2
WeaponRank D_0083A020[18] = {
    { 0x012C, 1, 255, 134, 0 },
    { 0x012D, 1, 255, 160, 0 },
    { 0x012E, 1, 255, 161, 0 },
    { 0x0135, 1, 255, 90, 0 },
    { 0x012F, 1, 255, 95, 0 },
    { 0x0131, 1, 255, 91, 0 },
    { 0x0132, 1, 255, 96, 0 },
    { 0x0139, 1, 255, 159, 0 },
    { 0x0134, 1, 255, 89, 0 },
    { 0x0130, 1, 255, 92, 0 },
    { 0x0133, 1, 255, 94, 0 },
    { 0x0137, 1, 255, 157, 0 },
    { 0x013C, 1, 255, 135, 0 },
    { 0x0136, 4, 255, 88, 0 },
    { 0x0136, 1, 3, 93, 0 },
    { 0x013A, 1, 255, 158, 0 },
    { 0x013E, 1, 255, 162, 0 },
    { 0xFFFF, 0, 0, 0, 0 },
};
#else
WeaponRank D_0083A020[20] = {
    { 0x0138, 1, 255, 4, 0 },
    { 0x012C, 1, 255, 102, 0 },
    { 0x012D, 1, 255, 141, 0 },
    { 0x012E, 1, 255, 144, 0 },
    { 0x0135, 1, 255, 54, 0 },
    { 0x012F, 1, 255, 59, 0 },
    { 0x0131, 1, 255, 55, 0 },
    { 0x0132, 1, 255, 60, 0 },
    { 0x0139, 1, 255, 143, 0 },
    { 0x0134, 1, 255, 53, 0 },
    { 0x0130, 1, 255, 57, 0 },
    { 0x0133, 1, 255, 58, 0 },
    { 0x0137, 1, 255, 145, 0 },
    { 0x013D, 1, 255, 104, 0 },
    { 0x013C, 1, 255, 105, 0 },
    { 0x013B, 1, 255, 56, 0 },
    { 0x0136, 1, 255, 103, 0 },
    { 0x013A, 1, 255, 142, 0 },
    { 0x013E, 1, 255, 106, 0 },
    { 0xFFFF, 0, 0, 0, 0 },
};
#endif     /* not a weapon: flag 4 */
#ifdef VERSION_F2
WeaponRank D_0083A0A0[38] = {
    { 0x00FA, 1, 14, 114, 0 },
    { 0x00FA, 15, 255, 63, 0 },
    { 0x00C8, 1, 255, 151, 0 },
    { 0x00C8, 0, 0, 180, 0 },
    { 0x00D2, 1, 255, 192, 0 },
    { 0x00D2, 0, 0, 179, 0 },
    { 0x0106, 1, 255, 193, 0 },
    { 0x00FE, 1, 4, 113, 0 },
    { 0x00FE, 5, 255, 60, 0 },
    { 0x00CB, 1, 255, 58, 0 },
    { 0x00CB, 0, 0, 185, 0 },
    { 0x00FB, 1, 255, 56, 0 },
    { 0x00FB, 1, 255, 110, 0 },
    { 0x00CC, 1, 255, 59, 0 },
    { 0x00CC, 0, 0, 186, 0 },
    { 0x00FC, 1, 255, 57, 0 },
    { 0x00FC, 1, 255, 111, 0 },
    { 0x00CD, 1, 255, 62, 0 },
    { 0x00CD, 0, 0, 184, 0 },
    { 0x00FD, 1, 255, 61, 0 },
    { 0x00FD, 1, 255, 112, 0 },
    { 0x00C9, 1, 255, 149, 0 },
    { 0x00C9, 0, 0, 181, 0 },
    { 0x00CA, 1, 255, 150, 0 },
    { 0x00CA, 0, 0, 182, 0 },
    { 0x00D3, 1, 255, 147, 0 },
    { 0x00D3, 0, 0, 178, 0 },
    { 0x00D1, 0, 0, 183, 0 },
    { 0x00D1, 1, 255, 148, 0 },
    { 0x00CF, 1, 255, 51, 0 },
    { 0x00CF, 0, 0, 187, 0 },
    { 0x00CE, 1, 255, 52, 0 },
    { 0x00CE, 0, 0, 188, 0 },
    { 0x0101, 1, 255, 107, 0 },
    { 0x0102, 1, 255, 108, 0 },
    { 0x0103, 1, 255, 109, 0 },
    { 0x00FF, 1, 255, 55, 0 },
    { 0xFFFF, 0, 0, 0, 0 },
};
#else
WeaponRank D_0083A0A0[37] = {
    { 0x00FA, 1, 255, 108, 0 },
    { 0x00FE, 1, 255, 120, 0 },
    { 0x0106, 1, 255, 132, 0 },
    { 0x0105, 1, 255, 128, 0 },
    { 0x0103, 1, 255, 126, 0 },
    { 0x0101, 1, 255, 124, 0 },
    { 0x00FC, 1, 255, 118, 0 },
    { 0x00FB, 1, 255, 116, 0 },
    { 0x00C8, 1, 255, 109, 0 },
    { 0x00C8, 0, 0, 164, 0 },
    { 0x00C9, 1, 255, 110, 0 },
    { 0x00C9, 0, 0, 165, 0 },
    { 0x00CC, 1, 255, 117, 0 },
    { 0x00CC, 0, 0, 170, 0 },
    { 0x00D1, 0, 0, 167, 0 },
    { 0x00D1, 1, 255, 112, 0 },
    { 0x00CF, 1, 255, 122, 0 },
    { 0x00CF, 0, 0, 172, 0 },
    { 0x00CE, 1, 255, 123, 0 },
    { 0x00CE, 0, 0, 173, 0 },
    { 0x00FD, 1, 255, 114, 0 },
    { 0x0102, 1, 255, 125, 0 },
    { 0x0104, 1, 255, 127, 0 },
    { 0x0100, 1, 255, 130, 0 },
    { 0x0107, 1, 255, 119, 0 },
    { 0x00D2, 1, 255, 131, 0 },
    { 0x00D2, 0, 0, 163, 0 },
    { 0x00D0, 1, 255, 121, 0 },
    { 0x00D0, 0, 0, 171, 0 },
    { 0x00CA, 1, 255, 111, 0 },
    { 0x00CA, 0, 0, 166, 0 },
    { 0x00CB, 1, 255, 115, 0 },
    { 0x00CB, 0, 0, 169, 0 },
    { 0x00CD, 1, 255, 113, 0 },
    { 0x00CD, 0, 0, 168, 0 },
    { 0x00FF, 1, 255, 129, 0 },
    { 0xFFFF, 0, 0, 0, 0 },
};
#endif     /* flag 0xC02 */
#ifdef VERSION_F2
WeaponRank D_0083A180[13] = {
    { 0x01A2, 1, 255, 12, 0 },
    { 0x01A3, 1, 255, 13, 0 },
    { 0x01A4, 1, 255, 14, 0 },
    { 0x01C2, 1, 255, 137, 0 },
    { 0x01C3, 1, 255, 164, 0 },
    { 0x01C4, 1, 255, 136, 0 },
    { 0x01C7, 1, 255, 144, 0 },
    { 0x00A0, 1, 255, 72, 0 },
    { 0x01C5, 1, 255, 170, 0 },
    { 0x01C6, 1, 255, 169, 0 },
    { 0x01C8, 1, 255, 171, 0 },
    { 0x009B, 1, 255, 163, 0 },
    { 0xFFFF, 0, 0, 0, 0 },
};
#else
WeaponRank D_0083A180[8] = {
    { 0x01C2, 1, 255, 158, 0 },
    { 0x01C3, 1, 255, 160, 0 },
    { 0x01C6, 1, 255, 147, 0 },
    { 0x01C8, 1, 255, 157, 0 },
    { 0x01C7, 1, 255, 161, 0 },
    { 0x01C4, 1, 255, 159, 0 },
    { 0x01C5, 1, 255, 162, 0 },
    { 0xFFFF, 0, 0, 0, 0 },
};
#endif     /* others */
s16 sum_compatible_item_quantities(DrawObjFull *obj, u8 slot);

/* Picks the next thinking step by the character's odds (the facing row when mode is 1 and the watched character
   looks our way): step 1 for 50 frames, or step 2 for 200 (1), or with D_00839530's odds and nothing usable in
   hand step 6 for 60.
   Both games. */
s32 select_policy_task_random(DrawObjFull *obj, s32 mode) {
    f32 *odds = D_00839500[obj->unk103E].unk0[0];
    DrawObjFull *t;
    s16 a;

    if (mode == 1) {
        t = obj->watched;
        if (t != NULL) {
            a = func_00346C50(obj->pos, t->pos);
            /* match: the byte cast keeps 0x8001 and the result in ordinary registers (a plain test uses $at) */
            if ((u8)((u16)(s16)(t->unk92 - a + 0x4000) < 0x8001)) {
                odds = D_00839500[obj->unk103E].unk0[1];
            }
        }
    }
    if ((f32)((random_number(1) & 0xFFFF) % 100) < odds[obj->unk104C[4]]) {
        if ((f32)((random_number(1) & 0xFFFF) % 100) < D_00839530[obj->unk103E].chance && !classify_record_empty_state(obj)) {
            obj->unk103B = 6;
            obj->thinkStep[1] = 0x3C;
            return 0;
        }
        obj->unk103B = 2;
        obj->thinkStep[1] = 0xC8;
        return 1;
    }
    obj->unk103B = 1;
    obj->thinkStep[1] = 0x32;
    return 0;
}

/* The attack step (sub-step unk1008[2]): holds button 0x400, presses 0x800 when ready, then by what is in hand
   (classify_record_empty_state) 0x20 or 0x10, and keeps 0x20 held for unk1042 frames with a loaded weapon. 1 when done.
   Both games. */
s32 run_control_400_trigger_repeat(DrawObjFull *obj) {
    s32 k;

    switch (obj->moveSubStep[2]) {
    case 0:
        obj->moveSubStep[2]++;
    case 1:
        obj->ctrl.cur |= 0x400;
        if (obj->motionKind == 0x80) {
            if (obj->act[1] == 1 || (obj->act[1] == 0 && !(gWeapons[(u16)obj->weaponKind].flags & 2))) {
                obj->moveSubStep[2]++;
                obj->ctrl.pressed |= 0x800;
            }
        }
        break;
    case 2:
        obj->ctrl.cur |= 0x400;
        if (obj->motionKind == 0x80) {
            if (obj->act[1] == 1 || (obj->act[1] != 10 && !(gWeapons[(u16)obj->weaponKind].flags & 2))) {
                obj->moveSubStep[2]++;
                k = classify_record_empty_state(obj);
                if (obj->unkCDC == 0xFF) {
                    k = 2;
                }
                switch (k) {
                case 0:
                    obj->ctrl.pressed |= 0x20;
                    obj->ctrl.prev[0] &= ~0x20;
                    break;
                case 1:
                    obj->ctrl.pressed |= 0x10;
                    obj->ctrl.prev[0] &= ~0x10;
                    break;
                case 2:
                default:
                    obj->holdTimer = 0;
                    obj->unk1042 = 0;
                    obj->moveSubStep[2] = 0xFF;
                    break;                }
            }
        }
        break;
    case 3:
        obj->ctrl.cur |= 0x400;
        if ((gWeapons[(u16)obj->weaponKind].flags & 8) && gRoomItems[obj->handItem].count != 0) {
            if (obj->unk1042 != 0) {
                obj->ctrl.cur |= 0x20;
            }
            if (obj->timer0 == 0 && obj->unk1042 != 0) {
                obj->unk1042--;
            }
        }
        if (obj->motionKind != 0x80 || obj->act[1] != 1) {
            break;
        }
    default:
        obj->moveSubStep[2] = 0xFF;
        break;
    }
    if (obj->moveSubStep[2] == 0xFF) {
        obj->moveSubStep[2] = 0;
        return 1;
    }
    return 0;
}

/* Whether the watched character (unk1068) is within reach: 100 for classify_record_empty_state's 1, else the weapon's reach
   (at least 200 for character kind 0x13; 100 more in thinking step 6 with a weapon that needn't be loaded);
   1 at once when it is the target already (unkC53, unkC54).
   Both games. */
s32 single_target_within_descriptor_reach(DrawObjFull *obj) {
    DrawObjFull *t = obj->watched;
    s32 k = classify_record_empty_state(obj);
    f32 *b;
    f32 lim;
    PartnerModel *m;
    f32 step;
    u8 *a;
#ifdef VERSION_F2
    u8 **bones;
#endif

    if (obj->hasTarget != 0 && obj->targetId == (s32)obj->watched) {
        return 1;
    }
    step = 100.0f;
    if (k == 1) {
        lim = step;
    } else {
        lim = 100.0f * (f32)(u32)D_006E594B[(u16)obj->weaponKind][0];
    }
    if (t->kind == 0x13 && lim < 200.0f) {
        lim = 200.0f;
    }
    if (obj->unk103B == 6 && k == 0 && !(gWeapons[(u16)obj->weaponKind].flags & 0x10)) {
        lim += step;
    }
#ifdef VERSION_F2
    /* File 2 also takes the position when the watched character has no model */
    m = (PartnerModel *)t->model;
    bones = m->bone;
    if (m == NULL) {
        b = t->pos;
    } else if (m->bone[0] != NULL) {
        b = (f32 *)(bones[t->unk550[1]] + 0x30);
    } else {
        b = t->pos;
    }
    if (lim > flvecCalcDistance((f32 *)(((PartnerModel *)obj->model)->bone[11] + 0x30), b)) {
        return 1;
    }
    return 0;
#else
    a = ((PartnerModel *)obj->model)->bone[11];
    m = (PartnerModel *)t->model;
    /* match: b holds the bone table first and the address is summed as integers; the original keeps both in one
       register and adds table + index (struct indexing and a separate local give other registers) */
    b = (f32 *)m->bone;
    if (m->bone[0] != NULL) {
        b = (f32 *)(*(u8 **)((s32)b + t->unk550[1] * 4) + 0x30);
    } else {
        b = t->pos;
    }
    if (lim > flvecCalcDistance((f32 *)(a + 0x30), b)) {
        return 1;
    }
    return 0;
#endif
}

/* What the partner can do with the item in hand: 0 nothing in hand, or one with a count (unk24) left; else 1 for
   characters 0 and 3, 2 for the others.
   Both games. */
static s32 classify_record_empty_state(DrawObjFull *obj) {
    s32 item = obj->handItem;

    if (item == 0) {
        return 0;
    }
    if (gRoomItems[(u8)item].count != 0) {
        return 0;
    }
    switch (obj->character) {
    case 0:
        return 1;
    case 3:
        return 1;
#ifdef VERSION_F2
    case 4:
        return 1;
#endif
    }
    return 2;
}

/* When classify_record_empty_state gives 2: step 2 for 200 frames
   Both games. */
s32 select_single_empty_record_fallback_task(DrawObjFull *obj) {
    if (classify_record_empty_state(obj) == 2) {
        obj->unk103B = 2;
        obj->thinkStep[1] = 0xC8;
        return 1;
    }
    return 0;
}

/* Which carried item reloads weapon w: the fullest ammunition that holds more than the weapon does, else the
   fullest box that combines with it; File 2 lets Partner_ChooseCapsuleMedicine pick for the capsule shooters.
   0 when the weapon is full or nothing fits.
   Both games. */
u8 find_compatible_partner_id(DrawObjFull *obj, u8 w) {
    u8 slots[8];
    s16 have;
    s32 i;
    u8 gun = 0;
    u8 box = 0;
    s8 k;
    s16 most = 0;
    s32 n;
    s16 boxes = 0;

    k = func_00584800(w);
    if (k == 0 || !(gWeapons[k].flags & 0x10)) {
        return 0;
    }
    have = gRoomItems[w].count;
    if (!(have < (s16)ItemSlot_GetFullCount(w))) {
        return 0;
    }
#ifdef VERSION_F2
    n = flatten_single_actor_carried_item_ids(obj, slots, 8);
#else
    n = flatten_single_actor_carried_item_ids(obj, slots);
#endif
#ifdef VERSION_F2   /* File 2 handles items 0xF to 0x12 apart */
    if (gRoomItems[w].itemId >= 0xF && gRoomItems[w].itemId < 0x13) {
        /* match: the pick goes through gun, which gives the original its registers */
        gun = Partner_ChooseCapsuleMedicine(obj, w);
        return gun;
    }
#endif
    for (i = 0; i < n; i++) {
        ItemSlot *e;
        u8 *p = &slots[i];
        if (*p != 0 && *p != w) {
            e = &gRoomItems[*p];
            if (e != NULL && e->active != 0) {
                s16 c = Item_GetCombineKind(w, *p);
                if (c == 12 && have < e->count && most < e->count) {
                    gun = *p;
                    most = e->count;
                } else if (c == 1 || c == 0x16) {
                    if (boxes < e->count) {
                        box = *p;
                        boxes = e->count;
                    }
                }
            }
        }
    }
    if (gun == 0) {
        if (box != 0) {
            gun = box;
        }
    }
    return gun;
}

/* How good the item in slot is to the partner in hand (lower better, 0xFF never): breakable
   ones by what's left of them, others by D_00839D50's tables of id and rounds.
   Both games. */
u8 get_single_inventory_priority_byte(DrawObjFull *obj, u8 slot) {
    u8 rank;
    ItemSlot *e;
    s32 i;
    WeaponRank *t;

    rank = 0xFF;
    e = &gRoomItems[slot];
    if (e == NULL || e->active == 0) {
        return 0xFF;
    }
    if (e->itemId >= 10000 || ItemSlot_GetInfo(slot)[0x15] > 0) {
        if ((u16)e->owner > 0) {
            return 3 - ItemSlot_GetInfo(slot)[0x15];
        }
        return 0xFF;
    }
#ifdef VERSION_F2   /* File 2: one more such item, and other ranks for the two special ones */
    if (func_00584800(slot) == 0 || e->itemId == 0x135 || e->itemId == 0x1C2) {
        if (obj != NULL && obj->character == 0) {
            if (e->itemId == 0x106) {
                return 0x35;
            }
            if (e->itemId == 0xD2) {
                return 0x36;
            }
        }
#else
    if (func_00584800(slot) == 0 || e->itemId == 0x135) {
        if (obj != NULL && obj->character == 0 && e->itemId == 0x106) {
            return 0x6B;
        }
#endif
        if (ItemSlot_TestFlags(slot, 4) != 0) {
            t = D_0083A020;
        } else if (ItemSlot_TestFlags(slot, 0xC02) != 0) {
            t = D_0083A0A0;
        } else {
            t = D_0083A180;
        }
    } else {
        switch (ItemSlot_TestFlags(slot, 0xF000)) {
        case 0x1000:
            t = D_00839D50;
            break;
        case 0x2000:
            t = D_00839DF0;
            break;
        case 0x4000:
            t = D_00839ED0;
            break;
        case 0x8000:
            t = D_00839FD0;
            break;
        default:
            return 0xFF;
        }
    }
#ifdef VERSION_F2
    if (t == NULL) {
        return 0xFF;
    }
#endif
    for (i = 0; t[i].id != 0xFFFF; i++) {
        if (e->itemId == t[i].id && !(e->count < (s16)t[i].min) && !(e->count > (s16)t[i].max)) {
            rank = t[i].rank;
            break;
        }
    }
    return rank;
}

/* With its enemy out of D_0083A1F0's range: the best (get_single_inventory_priority_byte) of the partner's other
   weapons that can be loaded (find_compatible_partner_id) into *item, 1; else 0.
   Both games. */
s32 func_008356E0(DrawObjFull *obj, u8 *item) {
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL) || defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    /* match: this order sets the registers. */
    s32 i;
    s32 n;
    u8 best = 0;
    u8 rank = 0xFF;
    f32 dist = 10000;
    u8 c;
    u8 slots[8];
#else
    u8 rank = 0xFF;
    u8 slots[8];
    s32 i;
    s32 n;
    u8 best = 0;
    f32 dist = 10000;
    u8 c;
#endif

    if ((u8)obj->dangerEnemy != 0xFF) {
        dist = gPlayerRelations[obj->kind][(u8)obj->dangerEnemy].dist;
    }
    if (dist <= D_0083A1F0[obj->character]) {
        return 0;
    }
#ifdef VERSION_F2
    n = flatten_single_actor_carried_item_ids(obj, slots, 8);
#else
    n = flatten_single_actor_carried_item_ids(obj, slots);
#endif
    c = obj->character;
    if (c == 0 || c == 1) {
        if (obj->extraItems[0] != 0 && obj->extraItems[0] != obj->handItem) {
            slots[n] = obj->extraItems[0];
            n++;
        }
    }
    for (i = 0; i < n; i++) {
        u8 *p = &slots[i];
        if (*p != 0 && *p != obj->handItem) {
            u8 w = find_compatible_partner_id(obj, *p);
            if (w != 0) {
                if ((u8)obj->dangerEnemy != 0xFF && gRoomItems[*p].count > D_0023B980[obj->character]) {
                    continue;
                }
                {
                    u8 v = get_single_inventory_priority_byte(obj, w);
                    if (v < rank) {
                        best = *p;
                        rank = v;
                    }
                }
            }
        }
    }
    if (best > 0) {
        *item = best;
        return 1;
    }
    return 0;
}

/* The weapon the partner should hold (the best get_single_inventory_priority_byte ranks of the weapons it has, not
   0x135 or 0x20) into *item: 1 to change to it, 2 an empty one it keeps in hand at the range of its
   enemy (D_0083A290), 0 none.
   Both games. */
s32 select_single_current_inventory_item(DrawObjFull *obj, u8 *item) {
    u8 slots[8];
    RangeBits bits;
    f32 dist;
    s32 i;
    s32 n;
    u8 rank = 0xFF;
    s32 r;
    u8 best;
    u8 c;
    s8 k;
    s8 bit;

    r = 0;
    best = 0;
#ifdef VERSION_F2   /* File 2: not with flag 0x2000000 or its unk10BA 4; it leaves out items 0x13 and 0x6C instead
                       of 0x20, and ranks items 0xF-0x12 by Partner_RankCapsuleShooter */
    if (obj->flags & 0x2000000) {
        return 0;
    }
    if (obj->f2_unk10BA & 4) {
        return 0;
    }
#endif
    *item = obj->handItem;
    if ((s8)func_008356E0(obj, item) != 0) {
        return 1;
    }
#ifdef VERSION_F2
    n = flatten_single_actor_carried_item_ids(obj, slots, 8);
#else
    n = flatten_single_actor_carried_item_ids(obj, slots);
#endif
    c = obj->character;
    if (c == 0 || c == 1) {
        if (obj->extraItems[0] != 0) {
            slots[n] = obj->extraItems[0];
            n++;
        }
    } else if (c == 4) {
        for (i = 0; i < 4; i++) {
            u8 x = obj->extraItems[1 + i];
            if (x != 0 && gRoomItems[x].itemId == 0x197) {
                slots[n] = x;
                n++;
            }
        }
    }
    for (i = 0; i < n; i++) {
        u8 *p = &slots[i];
        if (*p != 0 && ItemSlot_TestFlags(*p, 1) != 0) {
            u16 id = gRoomItems[*p].itemId;
#ifdef VERSION_F2
            if (id != 0x135 && id != 0x13 && id != 0x6C) {
                u8 v;

                if (id >= 0xF && id < 0x13) {
                    v = Partner_RankCapsuleShooter(obj, *p);
                } else {
                    v = get_single_inventory_priority_byte(obj, *p);
                }
#else
            if (id != 0x135 && id != 0x20) {
                u8 v = get_single_inventory_priority_byte(obj, *p);
#endif
                if (v < rank) {
                    best = *p;
                    rank = v;
                }
            }
        }
    }
    if (best == 0) {
        return 0;
    }
    if (gRoomItems[best].count <= 0) {
        k = func_00584800(best);
        if (k != 0 && (gWeapons[k].flags & 0x10)) {
            dist = 10000;
            bits = D_0083A290;
            if ((u8)obj->dangerEnemy != 0xFF) {
                dist = gPlayerRelations[obj->kind][(u8)obj->dangerEnemy].dist;
            }
            {
                s16 q = sum_compatible_item_quantities(obj, best);

                k = q < 3 ? q : 3;
            }
            if (dist == 10000) {
                bit = obj->character * 4 + 3;
            } else if (!(dist <= 500.0f)) {
                bit = obj->character * 4 + 2;
            } else if (!(dist <= 200.0f)) {
                bit = obj->character * 4 + 1;
            } else {
                bit = obj->character * 4;
            }
            if ((1 << bit) & bits.v[k]) {
                r = 2;
            }
            if ((s8)r == 2) {     /* match: r held as a word and read as its low byte */
                return obj->handItem != 0 ? 2 : 0;
            }
            if (obj->handItem == 0) {
                return 0;
            }
        }
    }
    if (obj->handItem != best) {
        *item = best;
        return 1;
    }
    return r;
}

/* The bonus for the item in hand: by its class (ItemSlot_TestFlags 0xF000) and count; 5 with nothing.
   Both games. */
s8 get_single_item_signed_policy_score(u8 item) {
    s8 r = 0;
    ItemSlot *it;
    s32 i;
    WeaponRank *t;

    if (item == 0) {
        return 5;
    }
    it = &gRoomItems[item];
    if (it == NULL || !it->active) {
        return 0;
    }
    switch (ItemSlot_TestFlags(item, 0xF000)) {
    case 0x1000:
        t = D_00839D50;
        break;
    case 0x2000:
        t = D_00839DF0;
        break;
    case 0x4000:
        t = D_00839ED0;
        break;
    case 0x8000:
        t = D_00839FD0;
        break;
    default:
        return 0;
    }
    for (i = 0; t[i].id != 0xFFFF; i++) {
        if (it->itemId == t[i].id && it->count >= (s16)t[i].min && it->count <= (s16)t[i].max) {
            r = t[i].unk5;
            break;
        }
    }
    return r;
}

/* get_single_inventory_priority_byte's score of weapon item (0xFF: none or no weapon).
   Both games. */
u8 get_item_priority_no_actor(u8 item) {
    u8 score = 0xFF;

    if (item == 0) {
        return 0xFF;
    }
    if (ItemSlot_TestFlags(item, 1)) {
        score = get_single_inventory_priority_byte(NULL, item);
    }
    return score;
}

/* The rounds the partner carries that go with item (Item_GetCombineKind 1 or 12).
   Both games. */
s16 sum_compatible_item_quantities(DrawObjFull *obj, u8 item) {
    u8 slots[8];
    s32 i;
    s32 n;
    s16 sum;
    s16 k;

    sum = 0;
#ifdef VERSION_F2
    n = flatten_single_actor_carried_item_ids(obj, slots, 8);
#else
    n = flatten_single_actor_carried_item_ids(obj, slots);
#endif

    for (i = 0; i < n; i++) {
        if (slots[i] != 0 && slots[i] != item) {
            k = Item_GetCombineKind(item, slots[i]);
            if (k == 1 || k == 0xC) {
                sum += gRoomItems[slots[i]].count;
            }
        }
    }
    return sum;
}

/* The best weapon among items (not 0x135, 0x20): those with weapon flag 0x10 first; -1 when none.
   Both games. */
s8 select_index_by_compat_priority(DrawObjFull *obj, u8 *items, s32 n) {
    s32 i;
    s8 k;
    s8 shot = -1;
    s8 other = -1;
    u8 bestOther = 0xFF;
    u8 bestShot = 0xFF;
    u8 score;
    u16 id;

    for (i = 0; i < n; i++) {
        if (items[i] != 0 && ItemSlot_TestFlags(items[i], 1)) {
            id = gRoomItems[items[i]].itemId;
#ifdef VERSION_F2
            if (id != 0x135) {
#else
            if (id != 0x135 && id != 0x20) {
#endif
                k = func_00584800(items[i]);
                if (k != 0) {
                    score = get_single_inventory_priority_byte(obj, items[i]);
                    if (gWeapons[k].flags & 0x10) {
                        if (score < bestShot) {
                            bestShot = score;
                            shot = i;
                        }
                    } else if (score < bestOther) {
                        bestOther = score;
                        other = i;
                    }
                }
            }
        }
    }
    if (shot < 0) {
        if (other >= 0) {
            shot = other;
        }
    }
    return shot;
}

/* The best weapon among items (not 0x135, 0x20) by get_single_inventory_priority_byte; -1 when none.
   Both games. */
s8 select_single_mask_one_index_by_priority(DrawObjFull *obj, u8 *items, s32 n) {
    s32 i;
    s8 found = -1;
    u8 best = 0xFF;
    u8 score;
    u16 id;

    for (i = 0; i < n; i++) {
        if (items[i] != 0 && ItemSlot_TestFlags(items[i], 1)) {
            id = gRoomItems[items[i]].itemId;
#ifdef VERSION_F2
            if (id != 0x135) {
#else
            if (id != 0x135 && id != 0x20) {
#endif
                score = get_single_inventory_priority_byte(obj, items[i]);
                if (score < best) {
                    best = score;
                    found = i;
                }
            }
        }
    }
    return found;
}

/* The best of items with flag 4 by get_single_inventory_priority_byte; -1 when none.
   Both games. */
s8 select_mask4_index_by_priority(DrawObjFull *obj, u8 *items, s32 n) {
    s32 i;
    s8 found = -1;
    u8 best = 0xFF;
    u8 score;

    for (i = 0; i < n; i++) {
        if (items[i] != 0 && ItemSlot_TestFlags(items[i], 4)) {
            score = get_single_inventory_priority_byte(obj, items[i]);
            if (score < best) {
                best = score;
                found = i;
            }
        }
    }
    return found;
}

/* The best loaded one of items with flags 0xC02.
   Both games. */
s8 select_single_nonempty_mask_c02_index(DrawObjFull *obj, u8 *items, s32 n) {
    s32 i;
    s8 found = -1;
    u8 best = 0xFF;
    u8 score;

    for (i = 0; i < n; i++) {
        if (items[i] != 0 && gRoomItems[items[i]].count != 0 && ItemSlot_TestFlags(items[i], 0xC02)) {
            score = get_single_inventory_priority_byte(obj, items[i]);
            if (score < best) {
                best = score;
                found = i;
            }
        }
    }
    return found;
}

/* The best of items with flags 0x218.
   Both games. */
s8 select_single_mask_218_index_by_priority(DrawObjFull *obj, u8 *items, s32 n) {
    s32 i;
    s8 found = -1;
    u8 best = 0xFF;
    u8 score;

    for (i = 0; i < n; i++) {
        if (items[i] != 0 && ItemSlot_TestFlags(items[i], 0x218)) {
            score = get_single_inventory_priority_byte(obj, items[i]);
            if (score < best) {
                best = score;
                found = i;
            }
        }
    }
    return found;
}

PartnerPlan D_00839500[28] = {
    { { { 10.0f, 5.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00, 0x00,
        0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 10.0f, 10.0f, 5.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00, 0x00,
        0xB4, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 30.0f, 30.0f, 10.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00, 0x00,
        0xA0, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 100.0f, 100.0f, 100.0f, 100.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00,
        0x00, 0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 90.0f, 60.0f, 30.0f, 0.0f }, { 95.0f, 90.0f, 50.0f, 0.0f } }, 50.0f, 10.0f, 15.0f, { 0x00,
        0x00, 0xC8, 0x42, 0x00, 0x00, 0xF0, 0x41 } },
    { { { 90.0f, 60.0f, 30.0f, 0.0f }, { 95.0f, 90.0f, 50.0f, 0.0f } }, 50.0f, 10.0f, 15.0f, { 0x00,
        0x00, 0xC8, 0x42, 0x00, 0x00, 0xF0, 0x41 } },
    { { { 70.0f, 50.0f, 30.0f, 0.0f }, { 90.0f, 80.0f, 50.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00,
        0x00, 0xC8, 0x42, 0x00, 0x00, 0xF0, 0x41 } },
    { { { 100.0f, 100.0f, 100.0f, 100.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00,
        0x00, 0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 90.0f, 60.0f, 30.0f, 0.0f }, { 95.0f, 90.0f, 50.0f, 0.0f } }, 50.0f, 10.0f, 15.0f, { 0x00,
        0x00, 0xC8, 0x42, 0x00, 0x00, 0xF0, 0x41 } },
    { { { 50.0f, 10.0f, 30.0f, 0.0f }, { 90.0f, 80.0f, 50.0f, 0.0f } }, 50.0f, 10.0f, 15.0f, { 0x00,
        0x00, 0xC8, 0x42, 0x00, 0x00, 0x20, 0x41 } },
    { { { 80.0f, 50.0f, 30.0f, 0.0f }, { 90.0f, 80.0f, 50.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00,
        0x00, 0xC8, 0x42, 0x00, 0x00, 0x20, 0x42 } },
    { { { 100.0f, 0.0f, 100.0f, 100.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00,
        0x00, 0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 100.0f, 100.0f, 100.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00,
        0x00, 0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 100.0f, 100.0f, 100.0f, 100.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00,
        0x00, 0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 100.0f, 100.0f, 100.0f, 100.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00,
        0x00, 0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 100.0f, 100.0f, 100.0f, 100.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00,
        0x00, 0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 20.0f, 60.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 50.0f, 10.0f, 15.0f, { 0x00, 0x00,
        0xC8, 0x42, 0x00, 0x00, 0xF0, 0x41 } },
    { { { 20.0f, 60.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 50.0f, 10.0f, 15.0f, { 0x00, 0x00,
        0xC8, 0x42, 0x00, 0x00, 0xA0, 0x41 } },
    { { { 60.0f, 60.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00, 0x00,
        0xC8, 0x42, 0x00, 0x00, 0xF0, 0x41 } },
    { { { 100.0f, 100.0f, 100.0f, 100.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00,
        0x00, 0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00, 0x00,
        0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00, 0x00,
        0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00, 0x00,
        0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00, 0x00,
        0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00, 0x00,
        0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00, 0x00,
        0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00, 0x00,
        0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00, 0x00,
        0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
};
