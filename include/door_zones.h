#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > door_zones.h */
#ifndef DOOR_ZONES_H
#define DOOR_ZONES_H

#include "common.h"
#include "object.h"

/* A door without another side, as Zone_OnDoorTouched reads it. */
typedef struct {
    u8 pad0[0x34 - 0x0];
    DrawObjFull *actor;        /* 0x34 */
    u8 pad38[0x3E - 0x38];
    u8 kind;                    /* 0x3E */
    u8 pad3F;
    s32 slot;                   /* 0x40 */
    s32 part;                   /* 0x44: whose matrix */
    s32 door;                   /* 0x48: its type */
    s32 heading;                /* 0x4C */
    s32 id;                     /* 0x50 */
    u8 pad54[0x58 - 0x54];
    s32 mode;                   /* 0x58: 0-3 */
    u8 pad5C[0x64 - 0x5C];
    s16 hp;                     /* 0x64: what's left of the lock */
    s16 power;                  /* 0x66: the row of the lock-pick limits */
    u16 text;                   /* 0x68: what it says when locked (0xFFFF: nothing) */
    u16 callArg2;               /* 0x6A: File 2 keeps callArg here */
    s32 item;                   /* 0x6C: the item that opens it (-2: none) */
    u8 pad70[0x72 - 0x70];
    s8 call;                    /* 0x72: (1) set_missing_session_flag when gone through */
    u8 pad73;
    u16 callArg;                 /* 0x74 */
} DoorPanel;

/* A door's trigger zone (an Aot of kind 5) as
   Zone_StepDoor reads it. */
typedef struct {
    u8 unk0[0x34];
    DrawObjFull *who;   /* 0x34: who stepped in */
    u8 unk38[6];
    u8 kind;            /* 0x3E: the kind of who (5: a player opening it, 2 with a key, 6 ...) */
    u8 unk3F;
    s32 id;             /* 0x40: the door's switch */
    s32 room2;          /* 0x44: the room on the other side */
    s32 id2;            /* 0x48: its switch there */
    s32 model;          /* 0x4C: whose matrix */
    s32 unk50;
    s32 type;           /* 0x54: the door's type (D_0023A8F0, gDoorStandOffsets) */
    s32 dir;            /* 0x58 */
    s32 unk5C;
    s32 state;          /* 0x60: 0-3 */
    s16 lock;           /* 0x64: what's left to open it (kind 6) */
    s16 power;          /* 0x66: the row of the lock-pick limits */
    u16 text;           /* 0x68: what it says when locked (0xFFFF: nothing) */
    u16 callArg2;       /* 0x6A: File 2 keeps callArg here */
    s32 key;            /* 0x6C: the item that opens it (-2: none) */
    u8 unk70[2];
    u8 linked;          /* 0x72: the other side follows */
    s8 call;            /* 0x73: (1) set_missing_session_flag when gone through */
    u16 callArg;        /* 0x74 */
} DoorZone;

extern u8 gDoorOpen[][0x60];            /* by door */
#ifdef VERSION_F2
extern s16 gDoorBroken[][0x30];         /* by door */
#endif
extern u16 gRoomItemId[][30];           /* by item slot */
/* Where to stand at a door, by its type. */
extern Vec3 gDoorStandOffsets[];
extern Vec3 gDoorWalkOffsets[];         /* for actions 0x1A and 0x29 */
extern Vec3 gDoorEnemyOffsets[];        /* for an enemy */
extern Vec3 gDoorEnemyOffsetsLocked[];  /* for an enemy, for actions 0x27 and 0x28 */

void RoomCamera_SetOverride(s8 s);
s32 is_locally_controlled_actor();
void Char_UseItemById(DrawObjFull *o, u16 item);
void route_eight_byte_type_seven_three(s32 room, s32 door, s32 on);
void set_missing_session_flag(s32 kind, s32 number);
void Door_SetLockedTold(u8 row, u8 bit, s32 on);
void FlagWord_SetTold(s32 row, s32 bit, s32 col);
void FlagWord_ClearTold(s32 row, s32 bit, s32 col);
s32 Door_ChooseSoundCode(u8 sel, u8 slot);
s32 Lockpick_RollProgress(s16 base, u8 index);
void TimedText_ShowMode2Delayed(s32 text, s32 delay, s32 life);
void TimedText_ShowMode0Delayed(s32 text, s32 delay, s32 life, s32 prio);
void request_bank1_sound_no_owner(f32 *pos, s32 id);
void ItemMenu_CloseStatus(void);

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > door_zones.h */
#ifndef DOOR_ZONES_H
#define DOOR_ZONES_H

#include "common.h"
#include "object.h"

/* A door without another side, as Zone_OnDoorTouched reads it. */
typedef struct {
    u8 pad0[0x34 - 0x0];
    DrawObjFull *actor;        /* 0x34 */
    u8 pad38[0x3E - 0x38];
    u8 kind;                    /* 0x3E */
    u8 pad3F;
    s32 slot;                   /* 0x40 */
    s32 part;                   /* 0x44: whose matrix */
    s32 door;                   /* 0x48: its type */
    s32 heading;                /* 0x4C */
    s32 id;                     /* 0x50 */
    u8 pad54[0x58 - 0x54];
    s32 mode;                   /* 0x58: 0-3 */
    u8 pad5C[0x64 - 0x5C];
    s16 hp;                     /* 0x64: what's left of the lock */
    s16 D_0023B790;                  /* 0x66: the row of the lock-pick limits */
    u16 text;                   /* 0x68: what it says when locked (0xFFFF: nothing) */
    u16 callArg2;               /* 0x6A: File 2 keeps callArg here */
    s32 item;                   /* 0x6C: the item that opens it (-2: none) */
    u8 pad70[0x72 - 0x70];
    s8 call;                    /* 0x72: (1) set_missing_session_flag when gone through */
    u8 pad73;
    u16 callArg;                 /* 0x74 */
} DoorPanel;

/* A door's trigger zone (an Aot of kind 5) as
   collision_proxy_classify_kind_zero_room_mask_contact_and_publish_target_candidate reads it. */
typedef struct {
    u8 unk0[0x34];
    DrawObjFull *who;   /* 0x34: who stepped in */
    u8 unk38[6];
    u8 kind;            /* 0x3E: the kind of who (5: a player opening it, 2 with a key, 6 ...) */
    u8 unk3F;
    s32 id;             /* 0x40: the door's switch */
    s32 room2;          /* 0x44: the room on the other side */
    s32 id2;            /* 0x48: its switch there */
    s32 model;          /* 0x4C: whose matrix */
    s32 unk50;
    s32 type;           /* 0x54: the door's type (D_0023A8F0, D_006D7600) */
    s32 dir;            /* 0x58 */
    s32 unk5C;
    s32 state;          /* 0x60: 0-3 */
    s16 lock;           /* 0x64: what's left to open it (kind 6) */
    s16 D_0023B790;          /* 0x66: the row of the lock-pick limits */
    u16 text;           /* 0x68: what it says when locked (0xFFFF: nothing) */
    u16 callArg2;       /* 0x6A: File 2 keeps callArg here */
    s32 key;            /* 0x6C: the item that opens it (-2: none) */
    u8 unk70[2];
    u8 linked;          /* 0x72: the other side follows */
    s8 call;            /* 0x73: (1) set_missing_session_flag when gone through */
    u16 callArg;        /* 0x74 */
} DoorZone;

extern u8 D_004747C1[][0x60];            /* by door */
#ifdef VERSION_F2
extern s16 D_00479736[][0x30];         /* by door */
#endif
extern u16 gRoomItemId[][30];           /* by item slot */
/* Where to stand at a door, by its type. */
extern Vec3 D_006D7600[];
extern Vec3 D_006D7630[];         /* for actions 0x1A and 0x29 */
extern Vec3 D_00719550[];        /* for an enemy */
extern Vec3 gDoorEnemyOffsetsLocked[];  /* for an enemy, for actions 0x27 and 0x28 */

void RoomCamera_SetOverride(s8 s);
s32 is_locally_controlled_actor(void *o);
void consume_matching_primary_inventory(DrawObjFull *o, u16 item);
void route_eight_byte_type_seven_three(s32 room, s32 door, s32 on);
void set_missing_session_flag(s32 kind, s32 number);
void Door_SetLockedTold(u8 row, u8 bit, s32 on);
void FlagWord_SetTold(s32 row, s32 bit, s32 col);
void FlagWord_ClearTold(s32 row, s32 bit, s32 col);
s32 func_00543FD0(u8 sel, u8 slot);
s32 Lockpick_RollProgress(s16 base, u8 index);
void TimedText_ShowMode2Delayed(s32 text, s32 delay, s32 life);
void TimedText_ShowMode0Delayed(s32 text, s32 delay, s32 life, s32 prio);
void request_bank1_sound_no_owner(f32 *pos, s32 id);
void clear_gameplay_ui_owner_gate_and_close_candidate(void);

#endif

#else
/* BOTH GAMES | include > door_zones.h */
#ifndef DOOR_ZONES_H
#define DOOR_ZONES_H
#ifdef VERSION_F2
/* BOTH GAMES | include > door_zones.h */

#include "common.h"
#include "object.h"

/* A door without another side, as Zone_OnDoorTouched reads it. */
typedef struct {
    u8 pad0[0x34 - 0x0];
    DrawObjFull *actor;        /* 0x34 */
    u8 pad38[0x3E - 0x38];
    u8 kind;                    /* 0x3E */
    u8 pad3F;
    s32 slot;                   /* 0x40 */
    s32 part;                   /* 0x44: whose matrix */
    s32 door;                   /* 0x48: its type */
    s32 heading;                /* 0x4C */
    s32 id;                     /* 0x50 */
    u8 pad54[0x58 - 0x54];
    s32 mode;                   /* 0x58: 0-3 */
    u8 pad5C[0x64 - 0x5C];
    s16 hp;                     /* 0x64: what's left of the lock */
    s16 power;                  /* 0x66: the row of the lock-pick limits */
    u16 text;                   /* 0x68: what it says when locked (0xFFFF: nothing) */
    u16 callArg2;               /* 0x6A: File 2 keeps callArg here */
    s32 item;                   /* 0x6C: the item that opens it (-2: none) */
    u8 pad70[0x72 - 0x70];
    s8 call;                    /* 0x72: (1) set_missing_session_flag when gone through */
    u8 pad73;
    u16 callArg;                 /* 0x74 */
} DoorPanel;

/* A door's trigger zone (an Aot of kind 5) as
   collision_proxy_classify_kind_zero_room_mask_contact_and_publish_target_candidate reads it. */
typedef struct {
    u8 unk0[0x34];
    DrawObjFull *who;   /* 0x34: who stepped in */
    u8 unk38[6];
    u8 kind;            /* 0x3E: the kind of who (5: a player opening it, 2 with a key, 6 ...) */
    u8 unk3F;
    s32 id;             /* 0x40: the door's switch */
    s32 room2;          /* 0x44: the room on the other side */
    s32 id2;            /* 0x48: its switch there */
    s32 model;          /* 0x4C: whose matrix */
    s32 unk50;
    s32 type;           /* 0x54: the door's type (D_0023A8F0, D_006D7600) */
    s32 dir;            /* 0x58 */
    s32 unk5C;
    s32 state;          /* 0x60: 0-3 */
    s16 lock;           /* 0x64: what's left to open it (kind 6) */
    s16 power;          /* 0x66: the row of the lock-pick limits */
    u16 text;           /* 0x68: what it says when locked (0xFFFF: nothing) */
    u16 callArg2;       /* 0x6A: File 2 keeps callArg here */
    s32 key;            /* 0x6C: the item that opens it (-2: none) */
    u8 unk70[2];
    u8 linked;          /* 0x72: the other side follows */
    s8 call;            /* 0x73: (1) set_missing_session_flag when gone through */
    u16 callArg;        /* 0x74 */
} DoorZone;

extern u8 D_004747C1[][0x60];            /* by door */
#ifdef VERSION_F2
extern s16 D_00479736[][0x30];         /* by door */
#endif
extern u16 gRoomItemId[][30];           /* by item slot */
/* Where to stand at a door, by its type. */
extern Vec3 D_006D7600[];
extern Vec3 D_006D7630[];         /* for actions 0x1A and 0x29 */
extern Vec3 D_00719550[];        /* for an enemy */
extern Vec3 gDoorEnemyOffsetsLocked[];  /* for an enemy, for actions 0x27 and 0x28 */

void RoomCamera_SetOverride(s8 s);
s32 is_locally_controlled_actor(void *o);
void consume_matching_primary_inventory(DrawObjFull *o, u16 item);
void route_eight_byte_type_seven_three(s32 room, s32 door, s32 on);
void set_missing_session_flag(s32 kind, s32 number);
void Door_SetLockedTold(u8 row, u8 bit, s32 on);
void FlagWord_SetTold(s32 row, s32 bit, s32 col);
void FlagWord_ClearTold(s32 row, s32 bit, s32 col);
s32 func_00543FD0(u8 sel, u8 slot);
s32 Lockpick_RollProgress(s16 base, u8 index);
void TimedText_ShowMode2Delayed(s32 text, s32 delay, s32 life);
void TimedText_ShowMode0Delayed(s32 text, s32 delay, s32 life, s32 prio);
void request_bank1_sound_no_owner(f32 *pos, s32 id);
void clear_gameplay_ui_owner_gate_and_close_candidate(void);


#else
/* BOTH GAMES | include > door_zones.h */

#include "common.h"
#include "object.h"

/* A door without another side, as Zone_OnDoorTouched reads it. */
typedef struct {
    u8 pad0[0x34 - 0x0];
    DrawObjFull *actor;        /* 0x34 */
    u8 pad38[0x3E - 0x38];
    u8 kind;                    /* 0x3E */
    u8 pad3F;
    s32 slot;                   /* 0x40 */
    s32 part;                   /* 0x44: whose matrix */
    s32 door;                   /* 0x48: its type */
    s32 heading;                /* 0x4C */
    s32 id;                     /* 0x50 */
    u8 pad54[0x58 - 0x54];
    s32 mode;                   /* 0x58: 0-3 */
    u8 pad5C[0x64 - 0x5C];
    s16 hp;                     /* 0x64: what's left of the lock */
    s16 power;                  /* 0x66: the row of the lock-pick limits */
    u16 text;                   /* 0x68: what it says when locked (0xFFFF: nothing) */
    u16 callArg2;               /* 0x6A: File 2 keeps callArg here */
    s32 item;                   /* 0x6C: the item that opens it (-2: none) */
    u8 pad70[0x72 - 0x70];
    s8 call;                    /* 0x72: (1) set_missing_session_flag when gone through */
    u8 pad73;
    u16 callArg;                 /* 0x74 */
} DoorPanel;

/* A door's trigger zone (an Aot of kind 5) as
   collision_proxy_classify_kind_zero_room_mask_contact_and_publish_target_candidate reads it. */
typedef struct {
    u8 unk0[0x34];
    DrawObjFull *who;   /* 0x34: who stepped in */
    u8 unk38[6];
    u8 kind;            /* 0x3E: the kind of who (5: a player opening it, 2 with a key, 6 ...) */
    u8 unk3F;
    s32 id;             /* 0x40: the door's switch */
    s32 room2;          /* 0x44: the room on the other side */
    s32 id2;            /* 0x48: its switch there */
    s32 model;          /* 0x4C: whose matrix */
    s32 unk50;
    s32 type;           /* 0x54: the door's type (D_0023A8F0, D_006D7600) */
    s32 dir;            /* 0x58 */
    s32 unk5C;
    s32 state;          /* 0x60: 0-3 */
    s16 lock;           /* 0x64: what's left to open it (kind 6) */
    s16 power;          /* 0x66: the row of the lock-pick limits */
    u16 text;           /* 0x68: what it says when locked (0xFFFF: nothing) */
    u16 callArg2;       /* 0x6A: File 2 keeps callArg here */
    s32 key;            /* 0x6C: the item that opens it (-2: none) */
    u8 unk70[2];
    u8 linked;          /* 0x72: the other side follows */
    s8 call;            /* 0x73: (1) set_missing_session_flag when gone through */
    u16 callArg;        /* 0x74 */
} DoorZone;

extern u8 D_004747C1[][0x60];            /* by door */
#ifdef VERSION_F2
extern s16 gDoorBroken[][0x30];         /* by door */
#endif
extern u16 gRoomItemId[][30];           /* by item slot */
/* Where to stand at a door, by its type. */
extern Vec3 D_006D7600[];
extern Vec3 D_006D7630[];         /* for actions 0x1A and 0x29 */
extern Vec3 D_006D7660[];        /* for an enemy */
extern Vec3 D_006D7690[];  /* for an enemy, for actions 0x27 and 0x28 */

void RoomCamera_SetOverride(s8 s);
s32 is_locally_controlled_actor(void *o);
void consume_matching_primary_inventory(DrawObjFull *o, u16 item);
void route_eight_byte_type_seven_three(s32 room, s32 door, s32 on);
void set_missing_session_flag(s32 kind, s32 number);
void Door_SetLockedTold(u8 row, u8 bit, s32 on);
void FlagWord_SetTold(s32 row, s32 bit, s32 col);
void FlagWord_ClearTold(s32 row, s32 bit, s32 col);
s32 Door_ChooseSoundCode(u8 sel, u8 slot);
s32 Lockpick_RollProgress(s16 base, u8 index);
void TimedText_ShowMode2Delayed(s32 text, s32 delay, s32 life);
void TimedText_ShowMode0Delayed(s32 text, s32 delay, s32 life, s32 prio);
void request_bank1_sound_no_owner(f32 *pos, s32 id);
void clear_gameplay_ui_owner_gate_and_close_candidate(void);


#endif
#endif

#endif
