/* NETWK.BIN: constants that differ between the two games (command ids, offsets into works that File 2 made bigger),
   written once with both values. */
#ifndef NETWK_VER_H
#define NETWK_VER_H

#ifdef VERSION_F2
#define BY_GAME(file1, file2) (file2)
#else
#define BY_GAME(file1, file2) (file1)
#endif

/* A lobby server command number. Japan's File 2 renumbered the commands; the US and PAL builds of File 2
   (NETFRONT_REGIONAL) send File 1's numbers. */
#if defined(VERSION_F2) && !defined(NETFRONT_REGIONAL)
#define LBS_CMD(file1, file2) (file2)
#else
#define LBS_CMD(file1, file2) (file1)
#endif

/* The length of a text the lobby shows. PAL File 2 asks the text drawing code (SLES_533.19 main 0x1AE3E0) where the
   other builds call strlen. */
#ifdef VERSION_F2_PAL
int measure_text_width(); /* no parameter list: the files that use it declare it with char * or with u8 * */
#define SHOWN_LENGTH(s) measure_text_width((void *)(s))
char *PalLobby_GetText0(int);
void *PalLobby_GetText1(int);
void *PalLobby_GetText2(int);
void *PalLobby_GetText3(int);
void *PalLobby_GetText4(int);
char *PalLobby_GetText56(int, int);
char **PalLobby_GetText7(int);
char *PalLobby_GetText8(int);
char *PalLobby_GetText9(int);
char *PalLobby_GetText10(int);
extern unsigned char gPalVideoMode;
extern const float gListRefreshScale50;
#else
#define SHOWN_LENGTH(s) strlen(s)
#endif

/* The regional builds (VERSION_F1_US, or NETFRONT_REGIONAL for File 2 US and PAL) have 8 bytes more between
 * 0x45C and 0x498, and 0x50 (File 1) or 0x70 (File 2) more between 0x982 and 0xFA6 (measured from the discs' code). */
#if defined(VERSION_F1_US) || defined(NETFRONT_REGIONAL)
#define NETFRONT_US(n) (n)
#else
#define NETFRONT_US(n) 0
#endif

/* A File 1 offset into the front work (gNetFront) as the build has it: US File 1 has 8 bytes more from 0x45D to
   0x982, 0x50 more from 0xF09 (the member id being looked up), and 0x58 more from 0xF12, where the id, 8 bytes
   longer there, ends (see NETFRONT_US). */
#ifdef VERSION_F1_US
#define NFU(o) ((o) > 0x45C && (o) <= 0x982 ? (o) + 8 : (o) >= 0xF09 && (o) < 0xF12 ? (o) + 0x50 \
    : (o) >= 0xF12 && (o) < 0xFB0 ? (o) + 0x58 : (o))
#else
#define NFU(o) (o)
#endif

/* A File 2 offset into the front work (NetF2Work, netwk_f2.h) as the US and PAL builds of File 2 have it
   (NETFRONT_REGIONAL), for the files that reach the work through a byte pointer. Member ids are 0x10 bytes there, not
   8, so each of the eight mails kept from 0x9CA (0x9D bytes each in Japan), the mail being edited after them and the
   three message targets from 0xFEC (0x1D bytes each) is 8 bytes longer; an id sits one byte into each. There are
   also 8 bytes more before 0x4AF and before 0xF6C. Measured from the discs' code at the offsets the lobby uses; the
   two 8-byte gaps are placed at 0x49C and 0xF4F, the nearest known members below them. */
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
#define NF2_ROW(o, base, len) (((o) - (base)) / (len) * 8 + (((o) - (base)) % (len) >= 9 ? 8 : 0))
#define NF2(o) ((o) < 0x49C ? (o) : (o) <= 0x9CA ? (o) + 8 \
    : (o) < 0xF4F ? (o) + 8 + NF2_ROW(o, 0x9CA, 0x9D) \
    : (o) < 0xF6C ? (o) + 0x50 : (o) < 0xFEC ? (o) + 0x58 \
    : (o) < 0x1043 ? (o) + 0x58 + NF2_ROW(o, 0xFEC, 0x1D) : (o) < 0x13F4 ? (o) + 0x70 : (o))
#else
#define NF2(o) (o)
#endif

/* How a lobby callback that does not read its result takes it: by value in Japan, by address on the US and PAL
   discs of File 2 (NETFRONT_REGIONAL), as their callers pass it. */
#if defined(VERSION_F1_US) || (defined(NETFRONT_REGIONAL) && defined(VERSION_F2))
#define CNET_RES_IN(res) CNET_RES *res
#else
#define CNET_RES_IN(res) CNET_RES res
#endif

/* A value that only US File 1 changes. */
#ifndef F1_US
#ifdef VERSION_F1_US
#define F1_US(jp, us) (us)
#else
#define F1_US(jp, us) (jp)
#endif
#endif

/* A File 2 constant that its US and PAL builds (NETFRONT_REGIONAL) both changed the same way. */
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
#define F2_WEST(jp, west) (west)
#else
#define F2_WEST(jp, west) (jp)
#endif

/* A File 2 constant that its US build (VERSION_F2_US) and its PAL build (VERSION_F2_PAL) changed differently. */
#if defined(VERSION_F2_US)
#define F2_REG(jp, us, pal) (us)
#elif defined(VERSION_F2_PAL)
#define F2_REG(jp, us, pal) (pal)
#else
#define F2_REG(jp, us, pal) (jp)
#endif

/* A File 2 constant that only its US build (VERSION_F2_US) is known to have changed. */
#define F2_US(jp, us) F2_REG(jp, us, jp)

/* A constant that differs in US File 1 (SLUS_207.65), written US value first. */
#if defined(VERSION_F1_US) || defined(NETFRONT_REGIONAL)
#define US_F1(us, other) (us)
#else
#define US_F1(us, other) (other)
#endif

/* A constant that only US File 1 (VERSION_F1_US) changed, written Japanese value first. Unlike US_F1 it leaves the
   US and PAL builds of File 2 with the Japanese value. */
#ifdef VERSION_F1_US
#define F1_US(jp, us) (us)
#else
#define F1_US(jp, us) (jp)
#endif

/* The lobby's confirm and back buttons in the pressed mask. US File 1 swapped them. */
#define NET_PAD_OK F1_US(0x20, 0x10)
#define NET_PAD_BACK F1_US(0x10, 0x20)

/* The number of a network settings message (Ncm_mssage_disp_req). US File 1 put four more messages in front of
   0x5A; the numbers up to 0x10 are the same. */
#define NET_MSG(n) ((n) + F1_US(0, 4))

/* A friend row: a member id (0x10 bytes in US File 1, 8 elsewhere), a 0x10-byte name, then 0x18 bytes more.
   The list holds 0x32 rows (SLUS_207.65 0x5D7600 steps 0x38 a row). */
#define NET_ID_LEN US_F1(0x10, 8)
#define NET_FRIEND_SIZE (NET_ID_LEN + 0x28)
#define NET_FRIENDS_SIZE (0x32 * NET_FRIEND_SIZE)
/* Where a row's lookup key is, and its length: US File 1 finds rows by the field at 0x10 (SLUS_207.65 0x5DA0F0). */
#define NET_KEY_OFS US_F1(0x10, 0)
#define NET_KEY_LEN US_F1(0x10, 8)

#endif

/* PAL File 2's SoftKeyboard (lpSKey) packs repeatKeys as u16 at 0x1A, adds 4 bytes at 0x48..0x4B so text stays at
   0x4C, and places usbKey..stepKeyLast at 0x49C..0x4A5. */
#if defined(VERSION_F2_PAL) && defined(USE_PAL_SKEY) && defined(KEYBOARD_H) && !defined(NETWK_PAL_SKEY)
#define NETWK_PAL_SKEY
typedef struct SoftKeyboardPal {
    KbdLayout *layout;
    KbdKeyPos *keyPos;
    KbdKey *key;
    u8 *keyInfo;
    struct SoftKeyboardSetup *kindConf;
    f32 keyScale;
    u16 frame;
    u16 repeatKeys;
    s8 repeatWait;
    u8 inputMode;
    u8 board;
    u8 mode;
    s32 barredBoards;
    u8 col;
    u8 row;
    u8 offGrid;
    u8 cursorShown;
    u8 blink;
    s8 boxCount;
    u16 textPos;
    u16 kanaPos;
    s8 keyIdx;
    u8 converting;
    s8 skbActive;
    s8 open;
    s8 result;
    u8 modeFlags;
    u8 layoutBoxes;
    u8 freeKeysFailed;
    s8 symbolMode;
    s8 polled;
    s16 y;
    u16 maxLen;
    s32 firstShown;
    f32 x;
    s32 submitWait;
    s16 unk48;
    u8 unk4A;
    u8 unk4B;
    char text[0x100];
    s32 candIdx;
    s32 candPage;
    s32 candValue;
    s32 candCount;
    s32 candCol;
    char kana[0x100];
    char kanaWide[0x100];
    char clauseBefore[0x4C];
    char clause[0x78];
    char clauseAfter[0x78];
    u8 usbKey;
    u8 usbPrevKey;
    u8 usbNewKey;
    u8 usbMods;
    u8 usbPrevMods;
    u8 usbModsDown;
    u8 kanaInput;
    u8 repeat;
    u8 stepKey;
    u8 stepKeyLast;
} SoftKeyboardPal;
#define SoftKeyboard SoftKeyboardPal
#define lpSKey ((SoftKeyboardPal *)lpSKey)
#endif
