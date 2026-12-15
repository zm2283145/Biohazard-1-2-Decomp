#ifndef LIBMC2_H
#define LIBMC2_H

/* File 2's memory card library (libmc2) and the Dbc socket table under it: the types its functions share. Members
   are named by offset until their use is shown. */

typedef int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

/* A 16-byte block, copied whole. */
typedef struct DbcBlock {
    s32 w[4];
} DbcBlock;

/* One Dbc socket slot of D_0027D048 (two of them, 0x24 bytes each). */
typedef struct DbcSocket {
    s32 used;       /* 0x00: the slot is taken */
    s32 unk4;       /* 0x04: the socket handle */
    DbcBlock unk8;  /* 0x08 */
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} DbcSocket;

extern DbcSocket D_0027D048[2];

/* Two words, copied whole. */
typedef struct Mc2Pair {
    s32 w[2];
} Mc2Pair;

/* The reply buffer a Dbc request fills (D_0027F140; a second one follows 0x80 bytes later). */
typedef struct Mc2Reply {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    Mc2Pair unkC;
} Mc2Reply;

extern Mc2Reply D_0027F140;
extern Mc2Reply D_0027F1C0;

/* The request block sent to a Dbc socket (D_0027D0C0); unk28 holds the data of a write. */
typedef struct Mc2Send {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    char unk28[0x2000];
} Mc2Send;

extern Mc2Send D_0027D0C0;
extern s32 D_00216324;

/* A two-byte tag copied whole. */
typedef struct Mc2Tag {
    char c[2];
} Mc2Tag;

/* One of D_002772C8's 0x898-byte entries; the members are set to the values of a new one. */
typedef struct Mc2Slot {
    s32 unk0[0x100];
    s32 unk400[0x100];
    s32 unk800;
    s32 unk804;
    Mc2Tag unk808;
    char unk80A[0x7E];
    s32 unk888;
    s32 unk88C;
    s32 unk890;
    s32 unk894;
} Mc2Slot;

extern Mc2Slot D_002772C8[];
extern Mc2Tag D_00229F78;

/* The one request the card worker takes (D_0026AC80): the handle, the operation number, the result and up to
   three argument words, then up to two path strings. */
typedef struct Mc2Request {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    char unk1C[0x400];
    char unk41C[0x80];
    char unk49C[0x80];
} Mc2Request;

extern Mc2Request D_0026AC80;

s32 sceDbcGetConnection();
s32 sceDbcSendData3();
void *memset();
void SyncDCache();
void sceMc2SifCallback();

#endif
