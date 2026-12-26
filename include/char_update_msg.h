#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > char_update_msg.h */
#ifndef CHAR_UPDATE_MSG_H
#define CHAR_UPDATE_MSG_H

#include "common.h"
#include "ver.h"

/* What a machine tells the others about a character it runs (serialize_actor_state_message_candidate): the bytes 4 and up of the message. */

/* Kind 1: its whole state. */
typedef struct {
    u8 act[4];
#ifdef VERSION_F2
    s16 x;
    s16 z;
    f32 y;
    s16 heading;
    s16 hp;
    s32 status;
    u8 room;
    u8 virusBand;
    u8 handItem;
    u8 useItem;
    u8 unkC80;
    u8 unkCB0;
    s16 aimPitch;
    u8 unkCDC;
    u8 npcModel;
    u8 unkCAA[2];
    u8 flag29;
    u8 chance;
#else
    f32 x;
    f32 y;
    f32 z;
    s16 heading;
    s16 hp;
    s32 status;
    u8 handItem;
    u8 useItem;
    u8 unkC80;
    u8 unkCB0;
    s16 aimPitch;
    s16 aimPitchAdd;
    u8 room;
    u8 unkCDC;
    u8 npcModel;
    u8 virusBand;
    u8 unkCAA[2];
    u8 flag29;          /* flags has 0x20000000 */
#endif
} CharStateMsg;

/* Kind 2: where it is. */
typedef struct {
#ifdef VERSION_F2
    s32 status;
    s16 x;
    s16 z;
    f32 y;
    s16 heading;
    u8 virusBand;
#else
    f32 x;
    f32 y;
    f32 z;
    s32 status;
    s16 heading;
    u8 virusBand;
#endif
} CharPlaceMsg;

/* Kind 3: the door it wants to go through (Character's doorPending to doorSide). */
typedef struct {
    s32 v[7];
} CharDoorMsg;

/* Kind 4: what it picks up (pickUpAsked to unkC7B). */
typedef struct {
    u8 v[4];
} CharPickUpMsg;

/* Kind 5: the hit it took. */
typedef struct {
    u8 act[4];
#ifdef VERSION_F2
    s16 x;
    s16 z;
    f32 y;
    s16 heading;
    s16 hp;
    s32 status;
    u8 room;
    u8 npcModel;
#else
    s16 x;
    s16 y;
    s16 z;
    s16 heading;
    s16 hp;
    u8 room;
    u8 npcModel;
    s32 status;
#endif
    u8 hitterType;
    u8 hitterIndex;
    u8 hitterOwnerType;
    u8 hitterOwnerIndex;
    u8 hitStrength;
    u8 hitMotion;
    u8 unk14C;
    u8 hitKind;
    u8 hitFlags;
    u8 virusBand;
#ifdef VERSION_F2
    u8 hitWeapon;
#endif
    Vec3 hitDir;
    void *partner;
} CharHitMsg;

/* Kind 6: where it is moved to; in File 2, what it holds. */
typedef struct {
#ifdef VERSION_F2
    u8 handItem;
    u8 unkFB0;
#else
    f32 x;
    f32 y;
    f32 z;
    s16 heading;
#endif
} CharMoveMsg;

/* Kind 7: what happens to items between it and others. */
typedef struct {
    u16 events;
    u8 itemA;
    u8 itemB;
    u8 holder;
    u8 unkDA5;
    u8 useItem;
} CharItemMsg;

/* Kind 8: a joint action (unkC64 to unkC6B): what, and with whom (0x8000: an NPC). */
typedef struct {
    s16 action;
    u16 with;
    s16 unk4;
    s16 unk6;
} CharJointMsg;

/* Kind 9: the object it pushes. */
typedef struct {
    u8 object;
    s8 x;
    s8 y;
    u8 unk3;            /* File 2 only */
} CharPushMsg;

/* Kind 10: what it carries, with two bytes more. */
typedef struct {
    u8 unkCAA[2];
    u8 items[4];
} CharCarryMsg;

/* Kind 11: what it says. */
typedef struct {
    s32 entry;
    u16 listener;
    u16 listenerPlayer;
    s8 picked;
    s8 infected;        /* its virus stands at 90% or more */
    s8 cmd;
    s8 unk5F;           /* File 2 only */
    s32 unkDC1;
} CharTalkMsg;

/* Kind 14: its health. */
typedef struct {
    s32 status;
    s16 hp;
} CharHealthMsg;

/* A message's part of its own, by kind. */
typedef union {
    CharStateMsg state;
    CharPlaceMsg place;
    CharDoorMsg door;
    CharPickUpMsg pickUp;
    CharHitMsg hit;
    CharMoveMsg move;
    CharItemMsg item;
    CharJointMsg joint;
    CharPushMsg push;
    CharCarryMsg carry;
    CharTalkMsg talk;
    CharHealthMsg health;
    u8 items[4];        /* kinds 12 and 15 */
    u8 data[0x3C];
} CharUpdateData;

typedef struct {
    u8 kind;
    u8 len;
    u8 unk2;
    u8 unk3;
    CharUpdateData u;
} CharUpdateMsg;        /* 0x40 */

#endif

#else
/* BOTH GAMES | include > char_update_msg.h */
#ifndef CHAR_UPDATE_MSG_H
#define CHAR_UPDATE_MSG_H

#include "common.h"
#include "ver.h"

/* What a machine tells the others about a character it runs (serialize_actor_state_message_candidate): the bytes 4 and up of the message. */

/* Kind 1: its whole state. */
typedef struct {
    u8 act[4];
#ifdef VERSION_F2
    s16 x;
    s16 z;
    f32 y;
    s16 heading;
    s16 hp;
    s32 status;
    u8 room;
    u8 virusBand;
    u8 handItem;
    u8 useItem;
    u8 unkC80;
    u8 unkCB0;
    s16 aimPitch;
    u8 unkCDC;
    u8 npcModel;
    u8 unkCAA[2];
    u8 flag29;
    u8 chance;
#else
    f32 x;
    f32 y;
    f32 z;
    s16 heading;
    s16 hp;
    s32 status;
    u8 handItem;
    u8 useItem;
    u8 unkC80;
    u8 unkCB0;
    s16 aimPitch;
    s16 aimPitchAdd;
    u8 room;
    u8 unkCDC;
    u8 npcModel;
    u8 virusBand;
    u8 unkCAA[2];
    u8 flag29;          /* flags has 0x20000000 */
#endif
} CharStateMsg;

/* Kind 2: where it is. */
typedef struct {
#ifdef VERSION_F2
    s32 status;
    s16 x;
    s16 z;
    f32 y;
    s16 heading;
    u8 virusBand;
#else
    f32 x;
    f32 y;
    f32 z;
    s32 status;
    s16 heading;
    u8 virusBand;
#endif
} CharPlaceMsg;

/* Kind 3: the door it wants to go through (Character's doorPending to doorSide). */
typedef struct {
    s32 v[7];
} CharDoorMsg;

/* Kind 4: what it picks up (pickUpAsked to unkC7B). */
typedef struct {
    u8 v[4];
} CharPickUpMsg;

/* Kind 5: the hit it took. */
typedef struct {
    u8 act[4];
#ifdef VERSION_F2
    s16 x;
    s16 z;
    f32 y;
    s16 heading;
    s16 hp;
    s32 status;
    u8 room;
    u8 npcModel;
#else
    s16 x;
    s16 y;
    s16 z;
    s16 heading;
    s16 hp;
    u8 room;
    u8 npcModel;
    s32 status;
#endif
    u8 hitterType;
    u8 hitterIndex;
    u8 hitterOwnerType;
    u8 hitterOwnerIndex;
    u8 hitStrength;
    u8 hitMotion;
    u8 unk14C;
    u8 hitKind;
    u8 hitFlags;
    u8 virusBand;
#ifdef VERSION_F2
    u8 hitWeapon;
#endif
    Vec3 hitDir;
    void *partner;
} CharHitMsg;

/* Kind 6: where it is moved to; in File 2, what it holds. */
typedef struct {
#ifdef VERSION_F2
    u8 handItem;
    u8 unkFB0;
#else
    f32 x;
    f32 y;
    f32 z;
    s16 heading;
#endif
} CharMoveMsg;

/* Kind 7: what happens to items between it and others. */
typedef struct {
    u16 events;
    u8 itemA;
    u8 itemB;
    u8 holder;
    u8 unkDA5;
    u8 useItem;
} CharItemMsg;

/* Kind 8: a joint action (unkC64 to unkC6B): what, and with whom (0x8000: an NPC). */
typedef struct {
    s16 action;
    u16 with;
    s16 unk4;
    s16 unk6;
} CharJointMsg;

/* Kind 9: the object it pushes. */
typedef struct {
    u8 object;
    s8 x;
    s8 y;
    u8 unk3;            /* File 2 only */
} CharPushMsg;

/* Kind 10: what it carries, with two bytes more. */
typedef struct {
    u8 unkCAA[2];
    u8 items[4];
} CharCarryMsg;

/* Kind 11: what it says. */
typedef struct {
    s32 entry;
    u16 listener;
    u16 listenerPlayer;
    s8 picked;
    s8 infected;        /* its virus stands at 90% or more */
    s8 cmd;
    s8 unk5F;           /* File 2 only */
    s32 unkDC1;
} CharTalkMsg;

/* Kind 14: its health. */
typedef struct {
    s32 status;
    s16 hp;
} CharHealthMsg;

/* A message's part of its own, by kind. */
typedef union {
    CharStateMsg state;
    CharPlaceMsg place;
    CharDoorMsg door;
    CharPickUpMsg pickUp;
    CharHitMsg hit;
    CharMoveMsg move;
    CharItemMsg item;
    CharJointMsg joint;
    CharPushMsg push;
    CharCarryMsg carry;
    CharTalkMsg talk;
    CharHealthMsg health;
    u8 items[4];        /* kinds 12 and 15 */
    u8 data[0x3C];
} CharUpdateData;

typedef struct {
    u8 kind;
    u8 len;
    u8 unk2;
    u8 unk3;
    CharUpdateData u;
} CharUpdateMsg;        /* 0x40 */

#endif

#endif
