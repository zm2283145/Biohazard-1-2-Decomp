/* BOTH GAMES | include > player_4_decls.h */
#ifndef PLAYER_4_DECLS_H
#define PLAYER_4_DECLS_H

#include "common.h"
#include "npc.h"
#include "enemy.h"
#include "world_state.h"

extern u8 D_006D5820[];
extern u8 D_006D5920[];
extern u8 D_006DC328[];
void Char_SaveStart(DrawObjFull *o);
s32 Char_TakeMotionChange(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);
extern u8 gClaimHolders[0x10]; /* holder, 0xFF none */
extern s16 gClaimTimes[8];
extern s16 gClaimCounts[8];
extern DrawObjFull gPlayers[8];
extern u8 D_0048BFF8[]; /* our effects as last seen */
extern u8 D_0048BFFC[];
extern Vec3 D_006D59C0[];
extern Npc *gNpcList;
void func_001AF000(s32 to, void *m, s32 kind, s32 a3);
/* match: send_descriptor_type_8_message passes its loop counter unmasked, as if the callee took an int. */
void publish_zero_actor_transition_payload_candidate(s32 slot);
s32 is_player_in_session(s32 i);
void serialize_actor_state_message_candidate(DrawObjFull *o, u8 kind);
void initialize_scene_record_request(DrawObjFull*);
void *Zone_FindDoor(u8 id);
s32 get_first_room_owner(s32 room);
void func_1AF000(s32 type, void *msg, s32 a, s32 b);
void show_item_notice_lines(s32 itemId, u8 slot, u8 isGuest);
#ifdef VERSION_F2
/* File 2's own room counter decrease (it is longer than File 1's). */
void Door_TakeDamage(u8 room, u8 slot, s32 amount);
#endif
typedef struct {
    u8 used;
    u8 type;
    u8 unk2;
    u8 owner;
    s16 id;
    u8 state;
    u8 operation;
    s8 targetRoom;
    u8 delaySeconds;
    u8 padA[0x10 - 0xA];
    u16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u8 unk18[4];
} Mark;
typedef struct {
    u8 unk0[VER(0x4700, 0x4F00)];
    s16 sw[VER(0x18, 0x20)];
} RoomSwitches;
typedef struct {
    u8 unk0;
    u8 room;
    u8 unk2[0x78 - 2];
} Rec3614F0;
typedef struct {
    u8 unk0;
    u8 room;
    u8 unk2[2];
    u16 model;
    u8 unk6[2];
    Vec3 pos;
    u16 unk14;
    u16 unk16;
    u8 unk18[0x1E - 0x18];
    u8 unk1E;
    u8 unk1F;
    u8 unk20;
    u8 unk21;
    u8 unk22[2];
    s8 unk24;
    s8 unk25;
    u8 unk26[2];
    s32 unk28;
    u8 unk2C[4];
    s32 unk30;
    u8 unk34[0x78 - 0x34];
} ActorRec;

/* An NPC's message: its header, then what each kind carries. */
typedef struct {
    u16 model;          /* 0x04 */
    u8 b6;              /* 0x06 */
    u8 b7;              /* 0x07 */
    union {
        struct {
            s32 state;
            s32 w;
            u16 hp;
        } k0;
        struct {
            s32 state;
            f32 pos[3];
            s32 w;
            u16 dir;
        } k1;
        struct {
            s32 state;
            f32 pos[3];
            u16 dir;
            u16 hp;
            s32 w;
            s32 b;
        } k6;
        struct {
            f32 pos[3];
            u16 dir;
        } k7;
    } u;
    u8 unk2C[4];
} NpcBody;

typedef struct {
    u8 kind;            /* 0x00 */
    u8 size;            /* 0x01 */
    u8 from;            /* 0x02: the sender's player number */
    u8 unk3;
    NpcBody b;          /* 0x04 */
} NpcMsg;               /* 0x30 */

extern Mark gRoomEntityRegistry[0x40];
extern RoomSwitches D_00470090;
extern Rec3614F0 D_003614F0[];

extern u16 gRoomCounters[0x80][0x18];

extern u8 D_004747CB[];

#endif
