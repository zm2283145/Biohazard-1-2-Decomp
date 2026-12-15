/* FILE 2 ONLY | game > enemies > common update > common_update_10_f2.c */
/* Turning, timers and which machine runs an enemy online. */

#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "enemy.h"
#include "object.h"
#include "savedtarget.h"

/* A position message as received from the network. */
typedef struct PosMsg {
    s16 pos[3]; /* 0x00 */
    u8 pad06[2];
    s16 unk8; /* 0x08 */
    s16 unkA; /* 0x0A */
    u8 unkC; /* 0x0C */
    u8 unkD; /* 0x0D */
} PosMsg;

/* A position message with byte values, as received from the network. */
typedef struct PosMsg2 {
    s16 pos[3]; /* 0x00 */
    u8 pad06[2];
    s16 unk8; /* 0x08 */
    u8 unkA; /* 0x0A */
    u8 unkB; /* 0x0B */
    u8 unkC; /* 0x0C */
    u8 unkD; /* 0x0D */
} PosMsg2;

extern s16 D_0071A004[];
extern s16 D_0071A008[];
extern s16 D_0071A00C[];
extern s16 D_0071A00E[];
extern u8 D_0071A00F[];
extern u8 D_00760610[];
extern u8 D_00760611[];
ActorF2 *func_006EFE00(NetRecord *rec);
extern u8 D_0071A000[];
extern u8 D_00760612[];
extern u8 D_00760613[];
extern u8 D_00760614[];
extern u8 D_00760615[];
extern u8 D_00760616[];
extern u8 D_00760617[];
extern u8 D_00760618[];
extern u8 D_00760619[];
void func_006F04C0(ActorF2 *a, s16 *p);
extern DrawObjFull D_00476DD0[];
void start_actor_follow(ActorF2 *a, u8 who);
u8 *decode_three_signed18bit_xyz_fields_to_integer_words_candidate(s32 *out, u8 *src, s32 mode, u8 *flag);

/* Copies the actor's position as integers, its heading and the bytes at 0xD39, 0xD3D, 0xC43 and 0xD3E into a network
   record and the shared message. */
void func_006EABC0(ActorF2 *a, NetRecord *rec) {
    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    D_0071A004[0] = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    D_0071A008[0] = (s32)a->pos[2];
    D_0071A00C[0] = a->rot[1];
    *(u8 *)D_0071A00E = a->unkD39;
    D_0071A00F[0] = a->unkD3D;
    D_00760610[0] = a->unkC43;
    /* This kind keeps a byte at 0xD3E, where another keeps an angle. */
    D_00760611[0] = *(u8 *)&a->unkD3E;
}

/* Creates the actor for a position message with byte values and copies the message into it; returns it (NULL when none
   is free). */
ActorF2 *func_006EAC90(NetRecord *rec, PosMsg2 *msg) {
    ActorF2 *a;

    rec->unkC = msg->unk8;
    rec->unk10 = msg->pos[0];
    rec->unk14 = msg->pos[1];
    rec->unk18 = msg->pos[2];
    a = func_006EFE00(rec);
    if (a == NULL) {
        return NULL;
    }
    a->pos[0] = msg->pos[0];
    a->pos[1] = msg->pos[1];
    a->pos[2] = msg->pos[2];
    a->rot[1] = msg->unk8;
    a->unkD39 = msg->unkA;
    a->unkD3D = msg->unkB;
    a->unkC43 = msg->unkC;
    /* This kind keeps a byte at 0xD3E, where another keeps an angle. */
    *(u8 *)&a->unkD3E = msg->unkD;
    return a;
}

/* Copies the actor's position, heading and health into its enemy set and, with five more bytes and a halfword, into the
   record that goes to the other players. */
void func_006EB460(ActorF2 *a, NetRecord *rec) {
    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    rec->unk1C = a->unk540;
    D_0071A004[0] = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    D_0071A008[0] = (s32)a->pos[2];
    D_0071A00C[0] = a->rot[1];
    D_0071A00E[0] = a->unk540;
    ((s16 *)D_00760610)[0] = a->unkCFC;
    D_00760612[0] = a->unk148;
    D_00760613[0] = a->unk149;
    D_00760614[0] = a->unk14A;
    D_00760615[0] = a->unk14B;
    D_00760616[0] = a->unk141;
}

/* Same copy as func_006EF5F0 for a kind that sends the timer at 0xE, its action and its step. */
void func_006EE020(ActorF2 *a, NetRecord *rec) {
    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    D_0071A004[0] = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    D_0071A008[0] = (s32)a->pos[2];
    D_0071A00C[0] = a->rot[1];
    D_0071A00E[0] = a->unkE;
    D_00760610[0] = a->act[0];
    D_00760611[0] = a->act[1];
}

/* Copies the actor's position and heading into its enemy set and, with its four action bytes and four more bytes, into
   the record that goes to the other players. */
void func_006EEDC0(ActorF2 *a, NetRecord *rec) {
    u16 i;

    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    for (i = 0; i < 4; i++) {
        D_0071A000[i + 0xE] = a->act[i];
    }
    D_0071A004[0] = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    D_0071A008[0] = (s32)a->pos[2];
    D_0071A00C[0] = a->rot[1];
    D_00760612[0] = a->unkCB7;
    D_00760613[0] = a->unkCB6;
    D_00760614[0] = a->unkBC7;
    D_00760615[0] = a->unkBC6;
}

/* Copies the actor's position as integers, its heading and its health into a network record; the shared message takes
   the position, heading, action and the byte at 0xAD0. */
void func_006EF330(ActorF2 *a, NetRecord *rec) {
    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    rec->unk1C = a->unk540;
    *(u8 *)D_0071A00E = a->act[0];
    D_0071A004[0] = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    D_0071A008[0] = (s32)a->pos[2];
    D_0071A00C[0] = a->rot[1];
    D_0071A00F[0] = a->unkAD0;
}

/* Copies the actor's position as integers and its heading into a network record and the shared message, which also
   takes its timer at 0x12, its step and the byte at 0xD0A. */
void func_006EF5F0(ActorF2 *a, NetRecord *rec) {
    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    D_0071A004[0] = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    D_0071A008[0] = (s32)a->pos[2];
    D_0071A00C[0] = a->rot[1];
    D_0071A00E[0] = a->unk12;
    D_00760610[0] = a->act[1];
    D_00760611[0] = a->unkD0A;
}

/* Creates the actor for a position message, copies the message's position, rotation and byte values into it and puts it
   in action 2; returns it (NULL when none is free). */
ActorF2 *func_006EF6B0(NetRecord *rec, PosMsg *msg) {
    ActorF2 *a;

    rec->unk10 = msg->pos[0];
    rec->unk14 = msg->pos[1];
    rec->unk18 = msg->pos[2];
    rec->unkC = msg->unk8;
    a = func_006EFE00(rec);
    if (a == NULL) {
        return NULL;
    }
    a->pos[0] = msg->pos[0];
    a->pos[1] = msg->pos[1];
    a->pos[2] = msg->pos[2];
    a->rot[1] = msg->unk8;
    a->unk12 = msg->unkA;
    a->unkD0A = msg->unkD;
    a->act[0] = 2;
    a->act[1] = msg->unkC;
    a->act[2] = 0;
    a->act[3] = 0;
    return a;
}

/* Decodes a network record's position from the stream and takes its byte 0x40, health (0x1C) and byte 0x45 from stream
   bytes 7 to 0xA; clears byte 0x39 when the record is type 1 and its byte 0x46 is 1. */
s32 func_006EF7E0(NetRecord *rec, u8 *src) {
    s32 pos[3];
    u8 flag = 0;

    decode_three_signed18bit_xyz_fields_to_integer_words_candidate(pos, src, 0, &flag);
    rec->unk10 = pos[0];
    rec->unk14 = pos[1];
    rec->unk18 = pos[2];
    rec->unk1C = *(s16 *)(src + 8);
    rec->unk45 = src[0xA];
    rec->unk40 = src[7];
    if (rec->type == 1 && rec->unk46 == 1) {
        rec->unk39 = 0;
    }
    return 0;
}

/* Copies the actor's position, heading and action bytes into its enemy set and into the record that goes to the other
   players, then calls func_006F04C0 for the rest of the record. */
void func_006EF970(ActorF2 *a, NetRecord *rec) {
    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    D_0071A004[0] = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    D_0071A008[0] = (s32)a->pos[2];
    D_0071A00C[0] = a->rot[1];
    D_00760616[0] = a->act[0];
    D_00760617[0] = a->act[1];
    D_00760618[0] = a->act[3]; /* @bug: overwritten at once by the next line. */
    D_00760618[0] = a->unkD8B;
    D_00760619[0] = a->unkC43;
    func_006F04C0(a, D_0071A00E);
}

/* Creates the actor for a network record, makes it follow the player src[0] names and returns it (NULL when none is
   free). */
ActorF2 *func_006EFB80(NetRecord *rec, u8 *src) {
    ActorF2 *a;
    u8 who;

    if ((a = func_006EFE00(rec)) == NULL) {
        return NULL;
    }
    rec->unk45 = src[1];
    a->unkC43 = src[0];
    who = a->unkC43;
    a->target = &D_00476DD0[who];
    start_actor_follow(a, who);
    return a;
}
