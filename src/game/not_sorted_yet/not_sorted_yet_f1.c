/* FILE 1 ONLY | game > not sorted yet > not_sorted_yet_f1.c */
/* GAME.BIN (File 1): guarded drafts, second set. Each sits under NON_MATCHING with one line on what differs; the
   original assembly still builds. */

#include "common.h"
#include "object.h"
#include "clearbytes.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "thing.h"
#include "vu0.h"

/* An enemy as the hit-reaction code sees it. */
typedef struct HitThing {
    s8 active;              /* 0x000 */
    s8 visible;             /* 0x001 */
    u8 type;                /* 0x002 */
    u8 pad3;
    u8 unk4;                /* 0x004: 6 and 9 are the two kinds with their own reaction */
    u8 pad5[3];
    u8 act[4];              /* 0x008: action, its step and sub-steps */
    u8 pad0C[0x38 - 0xC];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                /* 0x092 */
    u8 pad94[0x115 - 0x94];
    u8 flags115;            /* 0x115 */
    u8 pad116[0x11C - 0x116];
    void *held;             /* 0x11C: the object it is holding or held by */
    u8 pad120[0x138 - 0x120];
    s32 unk138;             /* 0x138 */
    u8 pad13C[4];
    u8 unk140;              /* 0x140: how it was hit: 1 or 2 count as a hard hit */
    u8 handler;             /* 0x141: its entry in gHitEffects */
    u8 pad142;
    u8 unk143;              /* 0x143: bit 4 raises the alarm */
    u8 pad144[0x544 - 0x144];
    s16 hp;                 /* 0x544 */
    u8 pad546[0xB1E - 0x546];
    u8 unkB1E;              /* 0xB1E: 1 hit by the held object, 6 hit */
    u8 behind;              /* 0xB1F: the held object is behind it */
    u8 padB20[0xB24 - 0xB20];
    struct HitThing *unkB24;    /* 0xB24: the one that hit it */
    u8 padB28[0xB98 - 0xB28];
    u8 set;                 /* 0xB98: its entry in gEnemySets */
    u8 padB99[2];
    u8 unkB9B;              /* 0xB9B */
    u8 padB9C[2];
    u8 unkB9E;              /* 0xB9E */
    u8 padB9F[0xBA3 - 0xB9F];
    u8 unkBA3;              /* 0xBA3 */
    u8 padBA4[0xBE8 - 0xBA4];
    u8 lastAct[2];          /* 0xBE8: action and step before this update */
    u8 padBEA[0xCEF - 0xBEA];
    u8 unkCEF;              /* 0xCEF */
    u8 padCF0[0xD1C - 0xCF0];
    u8 slots[0x10];         /* 0xD1C */
} HitThing;
s32 func_00346C50(f32 *from, f32 *to);

/* A door's trigger zone as the door-approach code reads it (an entry of the zone list, kind 0). */
typedef struct DoorTrigger {
    u8 pad0[0x28];
    struct DoorTrigger *next;   /* 0x28 */
    u8 pad2C[4];
    u8 kind;                    /* 0x30: 0 for a door */
    u8 pad31[0x40 - 0x31];
    s32 id;                     /* 0x40: the door's switch */
    s32 room2;                  /* 0x44: the room on the other side */
    s32 id2;                    /* 0x48: its switch there */
    s32 model;                  /* 0x4C: whose matrix (D_00470090) */
    s32 shape;                  /* 0x50: its entry in D_0023A8F0, D_006D7600 */
    s32 type;                   /* 0x54 */
    s32 yaw;                    /* 0x58 */
    u8 pad5C[4];
    s32 state;                  /* 0x60: 0-3 */
} DoorTrigger;

/* A character or enemy as the door-approach code sees it. */
typedef struct {
    u8 pad0[2];
    u8 type;                    /* 0x02: 0 walking through, 1 waiting, 2 other kinds that open doors */
    u8 character;               /* 0x03 */
    u8 pad4[0x38 - 4];
    f32 pos[3];                 /* 0x38 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                    /* 0x092 */
    u8 pad94[0xAB8 - 0x94];
    u8 atDoor;                  /* 0xAB8 */
    u8 motion;                  /* 0xAB9 */
    u8 padABA;
    s8 doorModel;               /* 0xABB */
    f32 startPos[3];            /* 0xABC: where it was when it reached the door */
    s32 doorYaw;                /* 0xAC8 */
    f32 reach;                  /* 0xACC */
} DoorActor;

extern DoorTrigger *gZoneList;
extern s16 gFreeZoneCount;
extern u8 D_0023A8F0[];         /* per door shape: its first motion */
extern u8 D_00470090[];
extern u8 D_0048BFC4[];
extern u8 D_004747C1[];
extern u16 D_0048AFB2[][6];
extern u16 D_0048AFB4[][6];
extern f32 D_006D7600[][3];
extern f32 D_006D7630[][3];
extern f32 D_006D76C0[][3];
extern u16 gOptionsScenario[];
void FlagWord_ClearTold(s32 row, s32 bit, s32 col);
void RoomCamera_SetOverride(s32 a);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);

#define DOOR_MATRIX(d) ((f32 *)(D_00470090 + ((d)->model << 6) + 0xB20))
#define DOOR_REACH 168.0f

/* Gives the bits of a flag word that are in the mask. A helper, not a plain `&`: written this way it gives the
   original's operand order.
   File 1 only. */
/* match: a helper, not a plain "&": it gives the original's operand order */
static inline s32 IsFlagged(u16 set, s32 mask) {
    return set & mask;
}

/* Starts character `a` walking through the door whose switch is `doorId`: picks its motion and the offset it starts
   from by the door's state and shape, and remembers where it began. `opener` 5 is a player opening the door.
   File 1 only. */
void func_00550220(u8 opener, s32 doorId, DoorActor *a) {
    DoorTrigger *z;
    DoorTrigger *door;
    f32 offset[3]; /* left unset for an actor type above 2, as in the original */

    if (gFreeZoneCount == 0x80) {
        return;
    }
    door = NULL;
    /* match: the loop advances in each branch, as the original does */
    z = gZoneList;
    while (z != NULL) {
        if (z->kind != 0) {
            z = z->next;
            continue;
        }
        if (z->id != (doorId & 0xFF)) {
            z = z->next;
            continue;
        }
        door = z;
        z = z->next;
    }
    if (door == NULL) {
        return;
    }
    flmatGetTrans(a->pos, DOOR_MATRIX(door));

    switch (a->type) {
    case 0:
        if (D_0048BFC4[0] != 0) {
            flvecApplyMat33(offset, D_006D7600[door->type], DOOR_MATRIX(door));
            break;
        }
        a->doorModel = door->model;
        if (a->character == gGame.playerNo) {
            D_0048AFB2[gOptionsScenario[1]][0] |= (u16)(1 << door->id);
        }
        switch (door->state) {
        case 0:
            FlagWord_ClearTold(gOptionsScenario[1], door->id, 3);
            FlagWord_ClearTold(door->room2, door->id2, 3);
            if (IsFlagged(D_0048AFB4[gOptionsScenario[1]][0], 1 << door->id)) {
                a->reach = DOOR_REACH;
                a->motion = D_0023A8F0[door->shape] + 0x1F;
            } else if (opener == 5 && a->character == gGame.playerNo) {
                a->reach = DOOR_REACH;
                a->motion = D_0023A8F0[door->shape] + 0x1F;
            } else {
                a->motion = D_0023A8F0[door->shape] + 1;
                RoomCamera_SetOverride(2);
            }
            break;
        case 1:
            if (opener == 5 && a->character == gGame.playerNo) {
                a->reach = DOOR_REACH;
                a->motion = 0x2F;
            } else {
                a->reach = DOOR_REACH;
                a->motion = 0x1A;
                RoomCamera_SetOverride(2);
            }
            break;
        case 2:
            break;
        case 3:
            if (opener == 5 && a->character == gGame.playerNo) {
                a->reach = DOOR_REACH;
                a->motion = 0x30;
            } else {
                a->reach = DOOR_REACH;
                a->motion = 0x29;
                RoomCamera_SetOverride(2);
            }
            break;
        }
        if (a->motion == 0x1A || a->motion == 0x29) {
            flvecApplyMat33(offset, D_006D7630[door->shape], DOOR_MATRIX(door));
        } else {
            flvecApplyMat33(offset, D_006D7600[door->shape], DOOR_MATRIX(door));
        }
        break;
    case 1:
        a->doorModel = door->model;
        a->motion = D_0023A8F0[door->shape] + 1;
        flvecApplyMat33(offset, D_006D7600[door->shape], DOOR_MATRIX(door));
        break;
    case 2:
        if (a->character != 1 && a->character != 0x29 && a->character != 0x16 && a->character != 0x2B) {
            return;
        }
        a->doorModel = door->model;
        switch (door->state) {
        case 0:
            if (D_004747C1[door->id * 0x60] != 0 || opener == 5
                || IsFlagged(D_0048AFB4[gOptionsScenario[1]][0], 1 << door->id)) {
                a->motion = 7;
                a->reach = DOOR_REACH;
            } else {
                a->motion = D_0023A8F0[door->shape] + 1;
            }
            break;
        case 1:
            a->reach = DOOR_REACH;
            a->motion = 0x1A;
            break;
        case 2:
            break;
        case 3:
            a->reach = DOOR_REACH;
            a->motion = 0x29;
            break;
        }
        /* match: the offset call for D_006D76C0 is written in both branches, as the original has it twice */
        if (a->character == 0x2B) {
            if (a->motion == 0x1A || a->motion == 0x29) {
                flvecApplyMat33(offset, D_006D7630[door->shape], DOOR_MATRIX(door));
            } else {
                flvecApplyMat33(offset, D_006D76C0[door->shape], DOOR_MATRIX(door));
            }
        } else {
            flvecApplyMat33(offset, D_006D76C0[door->shape], DOOR_MATRIX(door));
        }
        break;
    }
    func_003404F0(a->pos, a->pos, offset);
    a->yaw = a->doorYaw = door->yaw;
    *(Vec3 *)a->startPos = *(Vec3 *)a->pos;
    a->atDoor = 1;
}
u16 random_number(s32 n);
extern u16 gOptionsScenario[];

/* A player character as the ready-weapon action sees it. */
typedef struct {
    u8 pad0[2];
    u8 type;                /* 0x002 */
    u8 pad3[5];
    u8 act[4];              /* 0x008: action, its step and sub-steps */
    u8 padC[0x10 - 0xC];
    s16 repeat;             /* 0x010: frames until the next repeat */
    u8 pad12[0x24 - 0x12];
    s32 target;             /* 0x024: the aim's target */
    u8 pad28[0xB98 - 0x28];
    u8 character;           /* 0xB98 */
    u8 padB99[2];
    u8 condition;           /* 0xB9B */
    u8 padB9C[0xBA4 - 0xB9C];
    s32 flags;              /* 0xBA4 */
    u8 padBA8[0xBCD - 0xBA8];
    u8 unkBCD;              /* 0xBCD */
    u8 padBCE[0xC7C - 0xBCE];
    u8 item;                /* 0xC7C: the item in hand (0: none) */
    u8 padC7D[0xCA8 - 0xC7D];
    u16 weapon;             /* 0xCA8: the held weapon's kind */
    u8 padCAA[0xCDC - 0xCAA];
    u8 aimSlot;             /* 0xCDC: 0xFF none */
    u8 padCDD[0xF78 - 0xCDD];
    Ctrl ctrl;              /* 0xF78 */
} ReadyActor;

/* A weapon kind's record (0x44 bytes). */
typedef struct {
    u32 flags;              /* 0x00 */
    u8 unk4;
    u8 kind;                /* 0x05: 0xC for the kind with no aim pose */
    u8 pad6[0x44 - 6];
} WeaponInfo;

extern WeaponInfo gWeapons[];
extern f32 D_006D5700[];
extern ItemSlot gRoomItems[];
extern u8 gOptionsHalfRate[];
s32 Char_CheckZonesAndIdle(ReadyActor *o);
void Char_SaveStart(ReadyActor *o);
void Char_TakeOutItem(ReadyActor *o, u8 item);
u16 Char_GetHeldWeaponKind(ReadyActor *o);
s32 Char_PickAimTarget(ReadyActor *o);
s32 enter_character_specific_secondary_action_fourteen_to_twentyseven(ReadyActor *o);
s32 select_resource_use_action_from_quantity_class_template_and_character_flags(ReadyActor *o);
void update_local_actor_resource_pose_pitch_candidate(ReadyActor *o, s32 aiming);

#define START_ACTION(o, step) \
    do { \
        (o)->act[0] = 2; \
        (o)->act[1] = (step); \
        (o)->act[2] = 0; \
        (o)->act[3] = 0; \
        Char_SaveStart(o); \
    } while (0)
/* The standing ready-weapon action of a player: takes the weapon out, starts the aim, the fire or the reload from
   the buttons, and counts down the repeat delay. Returns 1 when it started another action.
   A draft: 16 more instructions in the original (a nop after the step test and an explicit branch after the
   character test).
   File 1 only. */
#ifdef NON_MATCHING /* the first 0x16c bytes match; after that the original has 16 more words: a nop in the delay slot after the act[1] test and an explicit branch after the character == 0 test, which ours folds away */
s32 apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(ReadyActor *o) {
    s32 character;
    s32 item;
    WeaponInfo *weapon;

    if (o->act[1] == 1 && o->type == 0 && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    if (!(o->ctrl.cur & 0x440)) {
        START_ACTION(o, 7);
        return 1;
    }
    item = o->item;
    if (item != 0 && gRoomItems[(u8)item].active == 0) {
        Char_TakeOutItem(o, item);
        o->item = 0;
    }
    o->weapon = Char_GetHeldWeaponKind(o);
    if ((o->ctrl.pressed & 0x20) && select_resource_use_action_from_quantity_class_template_and_character_flags(o) != 0) {
        return 1;
    }
    if ((o->ctrl.pressed & 0x10) && enter_character_specific_secondary_action_fourteen_to_twentyseven(o) != 0) {
        return 1;
    }
    if (o->ctrl.pressed & 0x800) {
        o->target = Char_PickAimTarget(o);
        if (o->aimSlot != 0xFF) {
            START_ACTION(o, 0xA);
            return 1;
        }
    }

    character = o->character;
    if (o->act[1] == 1 && (character == 5 || character == 1 || character == 0)) {
        switch (o->act[2]) {
        case 0:
            o->repeat = gOptionsHalfRate[0] != 0 ? D_006D5700[character] / 2.0f : D_006D5700[character];
            break;
        case 0xB:
            if (character == 1) {
                if (o->unkBCD != 1 || !(gWeapons[o->weapon].flags & 0x10000)) {
                    break;
                }
            } else if (o->unkBCD != 1 || o->condition >= 2 || !(gWeapons[o->weapon].flags & 0x800)
                    || gRoomItems[o->item].count == 0) {
                break;
            }
            if (o->repeat > 0) {
                o->repeat--;
            } else if (!(o->flags & 0x800)) {
                o->act[2] = 0xC;
            }
            break;
        }
    }

    switch (o->ctrl.cur & 0xC) {
    case 8:
        START_ACTION(o, 5);
        return 1;
    case 4:
        START_ACTION(o, 6);
        return 1;
    default:
        weapon = &gWeapons[o->weapon];
        if (weapon->kind != 0xC) {
            update_local_actor_resource_pose_pitch_candidate(o, (weapon->flags & 2) ? 1 : 0);
        }
        return 0;
    }
}
#endif

/* A key of a move: the offset it reaches and the frame it is reached at (a negative frame ends the list). */
typedef struct {
    f32 offset;
    s32 frame;
} MoveKey;

/* A task that moves a bound model slot along keyframes, and the task that spawned it. */
typedef struct SlotTask SlotTask;
/* The two tasks a spawning task waits on. */
typedef struct {
    u8 pad0[0x14];
    SlotTask *tasks[2];     /* 0x74 of the owner */
} SlotChildren;
typedef struct {
    u8 pad0[0x60];
    SlotChildren children;  /* 0x60 */
    u8 pad7C;
    u8 done;                /* 0x7D: how many of its children have finished */
} SlotOwner;

struct SlotTask {
    u8 pad0[4];
    u8 moveIndex;           /* 0x04: its entry in D_0023B320 */
    u8 pad5;
    u8 slot;                /* 0x06: the model slot it moves */
    u8 pad7;
    u8 step;                /* 0x08: 0 start, 1 and 3 move, 2 wait, 4 and up clean up */
    u8 pad9[3];
    s16 time;               /* 0x0C: frames into the current key pair */
    s16 key;                /* 0x0E: the current key */
    u8 pad10[2];
    s16 delay;              /* 0x12: frames to wait in step 2 */
    u8 pad14[0x28 - 0x14];
    SlotOwner *owner;      /* 0x28 */
    u8 pad2C[4];
    f32 pose[16];           /* 0x30: the slot's matrix when it started; moved along x */
    u8 pad70[0x10];
    f32 angle;              /* 0x80: (the yaw task) its angle in degrees */
    f32 angleStep;          /* 0x84: degrees per frame */
};

extern u8 D_00470090[];
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);
void unbind_model_slot_and_clear_external_pose_pointer(s32 slot);
void request_bank2_sound_remapped(f32 *pos, s32 a);
extern u8 gOptionsHalfRate[];

/* match: a helper, not a plain sum: it gives the original's operand order
   File 1 only. */
static inline f32 Offset(f32 base, f32 by) {
    return base + by;
}

/* An attacker or victim as the contact value code reads it. */
typedef struct {
    u8 pad0[2];
    u8 type;                /* 0x002 */
    u8 kind;                /* 0x003 */
    u8 pad4[0x38 - 4];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0xB98 - 0x44];
    u8 character;           /* 0xB98 */
    u8 padB99[0xBC4 - 0xB99];
    f32 damageScale;        /* 0xBC4 */
} ContactActor;

/* One hit record: its kind code (200 and up carry their own power) and what class of reaction it asks for. */
typedef struct {
    u8 pad0[2];
    s16 power;              /* 0x02 */
    u8 pad4[0x11 - 4];
    u8 reaction;            /* 0x11 */
    u8 pad12;
    u8 code;                /* 0x13 */
} ContactRecord;

extern s16 *D_00707390[];       /* per attacker kind: its table by hit code and distance band (value, class) */
extern s16 D_00700090[];        /* per hit code: its base percentage */

/* Works out the damage of a hit `rec` from `attacker` on `victim` (scaled by `scale`) and the class of reaction it
   asks for (0 to 2, written to `reactionOut`).
   File 1 only. */
s32 Hit_ComputeDamage(ContactActor *attacker, ContactActor *victim,
                                                                ContactRecord *rec, u8 *reactionOut, f32 scale) {
    f32 dist;
    f32 value;
    s16 band;
    s16 percent;
    s16 damage;
    s32 result;
    s16 *entry;
    s16 *table;
    u8 code = rec->code;

    if (code >= 200) {
        *reactionOut = rec->reaction;
        return (s32)((f32)rec->power * victim->damageScale);
    }
    if (code > 0x7F) {
        *reactionOut = 0;
        return 0;
    }
    dist = flvecCalcDistance(attacker->pos, victim->pos);
    if (dist < 200.0f) {
        band = 0;
    } else if (dist < 600.0f) {
        band = 1;
    } else {
        band = 2;
    }
    table = D_00707390[attacker->kind];
    if (table != NULL) {
        entry = &table[(band + rec->code * 3) * 2];
        percent = entry[0];
        *reactionOut = entry[1];
    } else {
        *reactionOut = 0;
        percent = 100;
    }
    {
        s16 basePercent = D_00700090[rec->code];

        damage = basePercent * percent / 100;
    }
    if (victim->type == 0 && victim->character == 1) {
        u8 c = rec->code;
        switch (c) {
        case 0x22:
        case 0x23:
        case 0x26:
        case 0x27:
        case 0x29:
        case 0x2A:
        case 0x35:
        case 0x36:
        case 0x37:
            damage = 1.5f * damage;
            break;
        }
    }
    value = (f32)damage * victim->damageScale;
    value *= scale;
    value = value < (f32)-0x7FFF ? (f32)-0x7FFF : (value > (f32)0x7FFF ? (f32)0x7FFF : value);
    result = (s16)value;
    if (!(scale <= 1.0f) && *reactionOut < 2) {
        (*reactionOut)++;
    }
    return result;
}

/* A thrown pose effect (a pose work record) as its flight task sees it. */
typedef struct {
    u8 pad0[5];
    u8 unk5;                /* 0x005: which entry of D_006D5610 it follows */
    u8 pad6[2];
    u8 step;                /* 0x008: 0 start, 1 fly, 2 wait, 3 and up release */
    u8 pad9[3];
    s16 life;               /* 0x00C: frames left to fly */
    u8 padE[0x38 - 0xE];
    f32 pos[3];             /* 0x038 */
    f32 prevPos[3];         /* 0x044 */
    f32 mtx[16];            /* 0x050 */
    u8 pad90[0xF0 - 0x90];
    f32 speed;              /* 0x0F0 */
    u8 padF4[0x114 - 0xF4];
    u8 unk114[2];
    u8 flags115;            /* 0x115: bit 0 hides it */
    u8 unk116;              /* 0x116: 1 and 2 may make a sound */
    u8 unk117[4];           /* 0x117: all 0xFF when free */
    u8 pad11B[0x188 - 0x11B];
    u8 unk188;              /* 0x188 */
} PoseShot;

/* What a thrown effect becomes when it hits: per entry, the hit kind it answers to, the descriptor that replaces it and
   a packed sound. */
typedef struct {
    u8 match;
    u8 next;
    u8 sound;
} ShotReplacement;

extern ShotReplacement D_006D5610[6];
void construct_type1a_effect_copying_parent_matrix_candidate(PoseShot *o);
void route_packed_sound_byte(PoseShot *o, u8 sound);
void attach_contact_descriptor_from_three_banks_to_owner_packet(PoseShot *o, s32 descriptor, s32 mode);
void construct_dual_pool_white_transient_light_from_point_surface_query_candidate(f32 *pos);
void clear_pose_work_active_and_render_flags_then_return_pool_record(PoseShot *o);
/* Flies a thrown pose effect forward 50 units a frame; when its time runs out or it hits, it is replaced by the
   effect a table names (a white flash for 0x6B) or is released.
   A draft: 123 of the original's instructions differ (the loop's early exit and the vector zeroing).
   File 1 only. */
#ifdef NON_MATCHING /* REG-ONLY, 123 words off, confidence high: asm read in full; the loop's early exit and the vector zeroing are laid out differently; next: try a pointer walk over the replacement table */
void Shot_FlyStraightThenReplace(PoseShot *o) {
    f32 step[3] = { 0.0f, 0.0f, 0.0f };
    u8 i;

    switch (o->step) {
    case 0:
        o->speed = 50.0f;
        o->prevPos[0] = o->pos[0];
        o->prevPos[1] = o->pos[1];
        o->prevPos[2] = o->pos[2];
        o->step++;
        o->life = 0x3C;
        construct_type1a_effect_copying_parent_matrix_candidate(o);
        break;
    case 1:
        o->prevPos[0] = o->pos[0];
        o->prevPos[1] = o->pos[1];
        o->prevPos[2] = o->pos[2];
        step[2] = o->speed;
        flvecApplyMat33_2(step, o->mtx);
        o->pos[0] += step[0];
        o->pos[1] += step[1];
        o->pos[2] += step[2];
        o->life--;
        if (o->life <= 0) {
            o->step = 3;
            o->flags115 |= 1;
            break;
        }
        if (o->unk116 == 0) {
            break;
        }
        for (i = 0; i < 6; i++) {
            if (o->unk5 == D_006D5610[i].match) {
                if (o->unk117[0] == 0xFF && o->unk117[1] == 0xFF && o->unk117[2] == 0xFF && o->unk117[3] == 0xFF
                    && o->unk188 == 0 && (o->unk116 == 1 || o->unk116 == 2)) {
                    route_packed_sound_byte(o, D_006D5610[i].sound);
                }
                i = D_006D5610[i].next;
                break;
            }
        }
        if (i >= 0x64) {
            o->step = 2;
            o->flags115 &= ~1;
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, i, 0);
            if (i == 0x6B) {
                construct_dual_pool_white_transient_light_from_point_surface_query_candidate(o->pos);
            }
        } else {
            o->step = 3;
            o->flags115 |= 1;
        }
        break;
    case 2:
        o->step = 3;
        o->flags115 |= 1;
        break;
    default:
        clear_pose_work_active_and_render_flags_then_return_pool_record(o);
        break;
    }
}
#endif

/* A character or enemy standing in a door's trigger zone, as the zone code sets it up. */
typedef struct {
    u8 pad0[2];
    u8 type;                    /* 0x002 */
    u8 kind;                    /* 0x003 */
    u8 padAB8[0xAB8 - 4];
    u8 atDoor;                  /* 0xAB8 */
    u8 motion;                  /* 0xAB9 */
    u8 unkABA;                  /* 0xABA */
    u8 padABB;
    f32 startPos[3];            /* 0xABC */
    s32 doorYaw;                /* 0xAC8 */
    f32 reach;                  /* 0xACC */
    s8 doorId;                  /* 0xAD0 */
    s8 unkAD1;                  /* 0xAD1 */
    u8 padAD2[0xAEA - 0xAD2];
    s16 unkAEA;                 /* 0xAEA */
    u8 padAEC[0xB99 - 0xAEC];
    u8 unkB99;                  /* 0xB99 */
    u8 padB9A[0x102D - 0xB9A];
    s8 unk102D;                 /* 0x102D */
    u8 pad102E[0x115C - 0x102E];
    s8 unk115C;                 /* 0x115C */
} ZoneActor;

/* A door's trigger zone of kind 1 as the interaction code reads it. */
typedef struct {
    u8 pad0[0x34];
    ZoneActor *who;             /* 0x34 */
    u8 pad38[8];
    s32 id;                     /* 0x40 */
    s32 room2;                  /* 0x44 */
    s32 id2;                    /* 0x48 */
    u8 pad4C[0x5C - 0x4C];
    f32 pos[3];                 /* 0x5C */
    s32 yaw;                    /* 0x68 */
    u32 kind;                   /* 0x6C */
    u8 pad70[0x84 - 0x70];
    u16 flagRef;                /* 0x84: the session flag to raise (bits 12 to 15 its kind, low 9 its number) */
    s8 unk86;
    u8 pad87;
    s8 unk88;                   /* 0x88 */
} ProxyZone;

extern u8 D_006D6D70[];         /* per zone kind: its motion */
extern f32 D_006D7740[][3];
extern f32 D_006D7760[][3];
extern u16 gOptionsScenario[];
s32 is_locally_controlled_actor(void *o);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void set_missing_session_flag(s32 kind, s32 number);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
/* Hands the character standing in a door's zone its door: the door's id, motion, facing and where to start; for
   this machine's own character it also notes the room it goes to, and raises the zone's flag once.
   A draft: 42 of the original's instructions differ (the order of the door stores per case).
   File 1 only. */
#ifdef NON_MATCHING /* REG-ONLY, 42 words off, confidence high: asm and jump table read in full; the original writes the repeated door-actor stores per case in a different order; next: reorder the four stores of the first switch */
void Zone_StartDoorWalkFromKind1(ProxyZone *z) {
    ZoneActor *a = z->who;
    f32 mat[16];
    f32 offset[3];

    switch (a->type) {
    case 0:
        a->doorId = z->id + 0x10;
        a->unkAD1 = -1;
        a->atDoor = 1;
        a->motion = D_006D6D70[z->kind];
        a->unkABA = 1;
        if (is_locally_controlled_actor(a) != 0) {
            gGame.unk35 = z->id2;
            gGame.unk37 = 2;
            gOptionsScenario[3] = gOptionsScenario[0];
            gOptionsScenario[4] = z->room2;
        }
        break;
    case 1:
        a->doorId = z->id;
        a->unkAD1 = -1;
        a->atDoor = 1;
        a->motion = D_006D6D70[z->kind];
        a->unkABA = 1;
        a->unk102D = z->id2;
        a->unk115C = z->room2;
        break;
    case 2:
        a->doorId = z->id;
        a->unkAD1 = -1;
        a->atDoor = 1;
        a->motion = D_006D6D70[z->kind];
        a->unkABA = 1;
        break;
    }

    switch (z->kind) {
    case 0:
        a->unkAEA = 0;
        /* fall through */
    case 7:
        a->doorYaw = z->yaw;
        a->startPos[0] = z->pos[0];
        a->startPos[1] = z->pos[1];
        a->startPos[2] = z->pos[2];
        a->reach = 168.0f;
        break;
    case 8:
        a->unkAEA = 0;
        a->doorYaw = z->yaw;
        a->startPos[0] = z->pos[0];
        a->startPos[1] = z->pos[1];
        a->startPos[2] = z->pos[2];
        a->reach = 0.0f;
        break;
    case 1:
        a->doorYaw = z->yaw;
        func_00340310(0, z->yaw, 0, mat);
        flvecApplyMat33(offset, D_006D7740[a->unkB99], mat);
        func_003404F0(a->startPos, z->pos, offset);
        break;
    case 2:
    case 4:
    case 3:
    case 5:
        a->doorYaw = z->yaw;
        func_00340310(0, z->yaw, 0, mat);
        flvecApplyMat33(offset, D_006D7760[a->unkB99], mat);
        func_003404F0(a->startPos, z->pos, offset);
        a->reach = 168.0f;
        break;
    }

    if (a->type == 0 && a->kind == gGame.playerNo && z->unk88 == 1) {
        z->unk88 = -1;
        set_missing_session_flag((s32)(z->flagRef & 0xF000) >> 12, z->flagRef & 0x1FF);
    }
}
#endif

/* A door's definition as the zone code reads it. */
typedef struct {
    u8 pad0[0x40];
    s32 id;                     /* 0x40: the door's switch */
    s32 room2;                  /* 0x44: the room on the other side */
    s32 id2;                    /* 0x48: its switch there */
    s32 model;                  /* 0x4C: whose matrix */
    u8 pad50[0x58 - 0x50];
    s32 yaw;                    /* 0x58 */
    u8 pad5C[0x73 - 0x5C];
    s8 call;                    /* 0x73: 1 until its session flag is raised */
    u16 flagRef;                /* 0x74: the session flag to raise (bits 12 to 15 its kind, low 9 its number) */
} DoorDef;

/* A character or enemy standing in a kind 0 door zone, as the zone code sets it up. */
typedef struct {
    u8 pad0[2];
    u8 type;                    /* 0x002 */
    u8 kind;                    /* 0x003 */
    u8 pad4[0xAB8 - 4];
    u8 atDoor;                  /* 0xAB8 */
    u8 motion;                  /* 0xAB9 */
    u8 unkABA;                  /* 0xABA */
    s8 doorModel;               /* 0xABB */
    u8 padABC[0xAC8 - 0xABC];
    s32 doorYaw;                /* 0xAC8 */
    f32 reach;                  /* 0xACC */
    s8 doorId;                  /* 0xAD0 */
    u8 unkAD1;                  /* 0xAD1 */
} DoorZoneActor;

/* A door's trigger zone of kind 0 and the one standing in it. */
typedef struct {
    u8 pad0[0x34];
    DoorZoneActor *who;         /* 0x34 */
    u8 pad38[8];
    DoorDef *door;              /* 0x40 */
    u8 pad44[0x54 - 0x44];
    s32 shape;                  /* 0x54: its entry in D_0023A8F0 */
} DoorProxyZone;

/* Hands the character standing in a door's trigger zone the door's motion and facing; this machine's own character
   also marks the door as seen and notes the room it is going to. Other types do nothing.
   File 1 only. */
void DoorZone_TouchPrompt(DoorProxyZone *z) {
    DoorDef *door = z->door;
    DoorZoneActor *a = z->who;

    switch (a->type) {
    case 0:
        if (a->kind != gGame.playerNo) {
            return;
        }
        if (is_locally_controlled_actor(a) != 0) {
            gOptionsScenario[3] = gOptionsScenario[0];
            gOptionsScenario[4] = door->room2;
            gGame.unk35 = door->id2;
            gGame.unk37 = 5;
            D_0048AFB2[gOptionsScenario[1]][0] |= (u16)(1 << door->id);
        }
        a->reach = 168.0f;
        a->motion = D_0023A8F0[z->shape] + 0x1F;
        a->atDoor = 1;
        a->unkABA = 1;
        a->doorId = door->id;
        a->unkAD1 = 0xFF;
        break;
    case 1:
        return;
    case 2:
        a->motion = 7;
        a->atDoor = 1;
        a->reach = 168.0f;
        a->unkAD1 = 0xFF;
        break;
    }
    a->doorYaw = (u16)(door->yaw - 0x8000);
    a->doorModel = door->model;
    if (a->type == 0 && a->kind == gGame.playerNo && door->call == 1) {
        door->call = -1;
        set_missing_session_flag((door->flagRef & 0xF000) >> 12, door->flagRef & 0x1FF);
    }
}

extern u8 gNetMsg[];
extern u8 D_006DC780[];
extern EnemySet gEnemySets[];
s32 is_session_submode_1_or_2();
void encode_float_xyz(f32 *xyz, u8 *out, s32 a, u8 *b);
void Enemy_PublishNetMessage(Thing *t);

/* Records a change to an enemy's set entry (its new room, and for event 0x33 the position it was last at) in the
   shared message and tells the other players; only in an online game when the enemy is not scripted.
   File 1 only. */
void EnemySet_RecordRoomChangeAndTell(Thing *t, s32 room, s8 kind) {
    EnemySet *rec;
    f32 pos[3];
    u8 spare;

    if (is_session_submode_1_or_2() != 0 && t->scripted != 1) {
        gNetMsg[0] = kind;
        gNetMsg[1] = D_006DC780[kind];
        gNetMsg[3] = t->set;
        rec = &gEnemySets[t->set];
        pos[0] = rec->pos[0];
        pos[1] = rec->pos[1];
        pos[2] = rec->pos[2];
        switch (kind) {
        case 0x33:
            gNetMsg[4] = room;
            gNetMsg[5] = 0;
            spare = 0;
            encode_float_xyz(pos, &gNetMsg[6], 0, &spare);
            break;
        }
        rec->room = room;
        rec->unk23[1] = 0;
        rec->unk39 = 0;
        Enemy_PublishNetMessage(t);
    }
}

/* What sampling a piece's scene track gives: where it is, how big it is and how it is turned. */
typedef struct {
    f32 translation[3];
    f32 scale[3];
    s16 angle[4];
} PieceChannels;

/* A joint effect's program record, as the piece builder reads it. */
typedef struct {
    u8 pad0[4];
    u8 flags;               /* 0x004: bit 7 makes the piece follow its own angles instead of the camera */
    u8 pad5[0x10 - 5];
    s16 frame;              /* 0x010: the frame of the program's tracks */
    u8 pad12[0x44 - 0x12];
    f32 pos[3];             /* 0x044 */
    u8 pad50[0x80 - 0x50];
    f32 camOffset[3];       /* 0x080 */
    u8 pad8C[0x94 - 0x8C];
    s16 spin;               /* 0x094 */
    u8 pad96[0x1F0 - 0x96];
    f32 *matrix;            /* 0x1F0: the matrix its offset is rotated by (0: none) */
    u8 **tracks;            /* 0x1F4: its track data (a pointer to the data's base at 0x1C) */
    u8 pad1F8[0x206 - 0x1F8];
    u16 trackGroup;         /* 0x206 */
    f32 color[3];           /* 0x208 */
} JointProgram;

/* A piece the effect draws: its colour, position, angles and scale. */
typedef struct {
    u8 pad0[0xC];
    f32 color[3];           /* 0x0C */
    u8 pad18[0x24 - 0x18];
    f32 pos[3];             /* 0x24 */
    s16 angle[4];           /* 0x30 */
    f32 scale[3];           /* 0x38 */
} EffectPiece;

void Effect_SampleTrackPose(JointProgram *p, PieceChannels *out, u16 group, s32 index);
void Eff_SamplePieceChannels(JointProgram *p, EffectPiece *piece);
void Effect_SampleTextureOffsets(JointProgram *p, EffectPiece *piece, u16 group, s32 index);
void Effect_PushPartTowardCamera();
/* Fills a part of a joint effect from the effect's track at `index` (counted from 1): its position (with the
   effect's own offset), colour, angles and scale, pushed toward the camera unless the part follows its own angles.
   Returns 1 when it filled the part.
   A draft: 109 of the original's instructions differ (the original copies the offset as a doubleword and a word).
   File 1 only. */
#ifdef NON_MATCHING /* REG-ONLY, 109 words off, confidence high: asm read in full; the original keeps the piece and program pointers in saved registers and copies the vector as a doubleword and a word; next: copy the offset with a struct assignment */
s32 apply_joint_effect_piece_program_rgb_transform_and_optional_camera_offset_candidate(JointProgram *p, EffectPiece *piece, s32 index) {
    PieceChannels ch;
    f32 offset[3];
    s32 i;

    if (piece == NULL || index == 0) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        ch.translation[i] = 0.0f;
        ch.scale[i] = 1.0f;
    }
    for (i = 0; i < 4; i++) {
        ch.angle[i] = 0;
    }
    Effect_SampleTrackPose(p, &ch, p->trackGroup, index - 1);
    Eff_SamplePieceChannels(p, piece);
    Effect_SampleTextureOffsets(p, piece, p->trackGroup, index - 1);
    if (!(p->matrix != NULL)) {
        offset[0] = ch.translation[0];
        offset[1] = ch.translation[1];
        offset[2] = ch.translation[2];
    } else {
        flvecApplyMat33(offset, ch.translation, p->matrix);
    }
    piece->pos[0] = p->pos[0] + offset[0];
    piece->pos[1] = p->pos[1] + offset[1];
    piece->pos[2] = p->pos[2] + offset[2];
    piece->color[0] = p->color[0];
    piece->color[1] = p->color[1];
    piece->color[2] = p->color[2];
    if (!(p->flags & 0x80)) {
        piece->pos[0] += p->camOffset[0];
        piece->pos[1] += p->camOffset[1];
        piece->pos[2] += p->camOffset[2];
        Effect_PushPartTowardCamera(p, piece, 20.0f);
        piece->pos[0] -= p->camOffset[0];
        piece->pos[1] -= p->camOffset[1];
        piece->pos[2] -= p->camOffset[2];
    } else {
        ch.angle[2] += p->spin;
    }
    piece->angle[0] = ch.angle[0];
    piece->angle[1] = ch.angle[1];
    piece->angle[2] = ch.angle[2];
    piece->angle[3] = ch.angle[3];
    piece->scale[0] = ch.scale[0];
    piece->scale[1] = ch.scale[1];
    piece->scale[2] = ch.scale[2];
    return 1;
}
#endif

/* A task running the delayed ten-channel curve (its start fields). */
typedef struct {
    u8 pad0[4];
    u8 channelSet;          /* 0x04 */
    u8 pad5;
    u8 slot;                /* 0x06: the model slot it moves */
    u8 pad7[9];
    s16 delay;              /* 0x10 */
    u8 pad12[0x24 - 0x12];
    void *channels;         /* 0x24 */
    u8 pad28[0x30 - 0x28];
    f32 pose[16];           /* 0x30: its matrix; the translation (pose[12]) is where the task sounds from */
} CurveSpawn;

/* One room pair that opens a scene: the two rooms, the model it uses and a spare byte. */
typedef struct {
    s8 room;
    s8 other;
    s8 model;
    s8 pad;
} RoomPair;

/* The scene work memory D_003065F4 points to: its resident data and the table of model slots by scene model. */
typedef struct {
    u8 pad0[0x8000];
    u8 resident[4];         /* 0x8000: the scene's resident data starts here (curve key offsets count from it) */
    u8 *slotByModel;        /* 0x8004 */
} SceneWork;

extern SceneWork *D_003065F4[];
extern RoomPair D_006D5240[0x22];
extern u32 gGlobalFlags[];
extern void *D_0023A7A0[];      /* per kind: the curve channels */
void *create_callback_task(void *arg, void *fn);
void EvFlag_PutAsOurs(s32 id, s32 on);
void request_bank1_sound_no_owner(f32 *pos, s32 sound);
void tick_delayed_ten_channel_matrix_curve_task_and_conditional_commit_candidate(void *t);
/* The first time a player enters one of the listed room pairs, raises the pair's event flag and starts a task that
   moves a room model along a curve, with a sound; returns the kind it started (2 when the pair was already done, 0
   when it is not listed).
   @bug: when no task can be made the sound call still reads the task's pose through a NULL pointer.
   A draft: the table-scan loop is laid out differently (2 instructions more).
   File 1 only. */
#ifdef NON_MATCHING /* 123 words here against 121: logic and constants match, the table-scan loop does not. The original enters the loop with a jump to its test and keeps the index in a saved register (s2) with the kind in s3; here the compiler drops the first test and puts the index in a temporary, which shifts every register after it. */
s8 Room_StartPairCurveOnce(s8 room, s8 other) {
    CurveSpawn *task;
    u32 i;
    s8 model = -1;
    s32 bit;
    s8 kind;
    RoomPair *p = D_006D5240;

    for (i = 0; i < 34; i++, p++) {
        if (p->room == room && p->other == other) {
            model = p->model;
            kind = (((u32 *)&D_0048AC10)[((s32)i + 0x60) >> 5] & (1 << (((s32)i + 0x60) & 0x1F))) != 0;
            break;
        }
    }
    if (model == -1) {
        return kind;
    }
    bit = 1 << (((s32)i + 0x60) & 0x1F);
    if ((gGlobalFlags[((s32)i + 0x60) >> 5] & bit) || room != gOptionsScenario[1]) {
        return 2;
    }
    EvFlag_PutAsOurs((s32)i + 0x60, 1);
    gGlobalFlags[((s32)i + 0x60) / 32] |= bit;
    if (kind >= 2) {
        kind = 0;
    }
    task = create_callback_task(0, tick_delayed_ten_channel_matrix_curve_task_and_conditional_commit_candidate);
    if (task != NULL) {
        task->slot = D_003065F4[0]->slotByModel[model];
        task->channelSet = 0;
        bind_model_slot_to_external_pose_and_copy_current_pose(task->slot, task->pose);
        task->channels = D_0023A7A0[kind];
        task->delay = 0;
    }
    request_bank1_sound_no_owner(&task->pose[12], kind + 0x29);
    return kind;
}
#endif

/* A 4x4 matrix copied as one block. */
typedef struct {
    f32 m[16];
} Pose16;

extern MoveKey *D_0023B328[2];     /* by move index */
f32 truncate_float(f32 degrees);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);

/* Degrees to the 16-bit turn units, rounded.
   File 1 only. */
/* match: the constant in a local and the count in a second one give the original's order and registers. */
static inline s16 Turn16(u32 deg) {
    f32 turn = 65536.0f;
    u32 count = deg;

    return 0.5f + turn * count / 360.0f;
}

#pragma push
#pragma opt_loop_invariants off
/* Turns a bound room model about its vertical axis (10 degrees less each frame, starting from -12) and writes the
   matrix back to the model when the task is released.
   File 1 only. */
/* match: the original reads the step limit again on every pass, so loop-invariant motion is off. */
void Task_TurnRoomModelAboutY(SlotTask *t) {
    f32 rot[16];
    s8 i;
    u8 *base = D_00470090;
    f32 *angle = &t->angle;

    switch (t->step) {
    case 0:
        t->step++;
        angle[0] = -12.0f;
        angle[1] = -10.0f;
        *(Pose16 *)t->pose = *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20);
        bind_model_slot_to_external_pose_and_copy_current_pose(t->slot, t->pose);
        break;
    case 1:
        for (i = 0; i < gOptionsHalfRate[0] + 1; i++) {
            angle[0] += angle[1];
            func_00340310(0, (u16)Turn16((u32)truncate_float(angle[0]) & 0xFFFF), 0, rot);
            flmatMul33(t->pose, (f32 *)(base + (t->slot << 6) + 0xB20), rot);
            t->pose[12] = ((f32 *)(base + (t->slot << 6)))[0xB50 / 4];
            t->pose[13] = ((f32 *)(base + (t->slot << 6)))[0xB54 / 4];
            t->pose[14] = ((f32 *)(base + (t->slot << 6)))[0xB58 / 4];
            t->pose[15] = ((f32 *)(base + (t->slot << 6)))[0xB5C / 4];
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20) = *(Pose16 *)t->pose;
        Task_Free(t);
        break;
    }
}
#pragma pop

/* match: the sum as a call keeps the matrix height as the first operand.
   File 1 only. */
static inline f32 Raised(f32 height, f32 rise) {
    return height + rise;
}

#pragma push
#pragma opt_loop_invariants off
/* Lifts a bound room model along a curve of key frames picked by the task (up and down), ends the task at the last
   key and releases the model.
   File 1 only. */
/* match: the original reads the step limit again on every pass, so loop-invariant motion is off. */
void Task_LiftRoomModelByCurve(SlotTask *t) {
    u8 *base = D_00470090;
    MoveKey *key;
    f32 y;
    s8 i;
    MoveKey **curves;

    switch (t->step) {
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        *(Pose16 *)t->pose = *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20);
        bind_model_slot_to_external_pose_and_copy_current_pose(t->slot, t->pose);
        break;
    case 1:
        for (i = 0, curves = D_0023B328; i < gOptionsHalfRate[0] + 1; i++) {
            key = &curves[t->moveIndex][t->key];
            y = (key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            y += key[0].offset;
            t->time++;
            if (key[1].frame <= t->time) {
                key++;
                t->key++;
            }
            if (key[1].frame < 0) {
                t->step++;
            }
            t->pose[12] = ((f32 *)(base + (t->slot << 6)))[0xB50 / 4];
            t->pose[13] = Raised(((f32 *)(base + (t->slot << 6)))[0xB54 / 4], y);
            t->pose[14] = ((f32 *)(base + (t->slot << 6)))[0xB58 / 4];
            t->pose[15] = ((f32 *)(base + (t->slot << 6)))[0xB5C / 4];
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20) = *(Pose16 *)t->pose;
        Task_Free(t);
        break;
    }
}
#pragma pop

void *memset(void *p, s32 c, u32 n);

/* A four-digit entry task: which step it is in, the digit under the cursor and the four digits. */
typedef struct {
    u8 pad0[4];
    s8 step;                /* 0x04 */
    u8 pad5[0x12 - 5];
    s16 cursor;             /* 0x12 */
    s16 digit[4];           /* 0x14 */
} DigitEntry;

extern u32 D_003063F8[];        /* the buttons pressed this frame */
extern u32 gMenuPad[];        /* the buttons pressed, with repeat */
extern u32 D_0048C020[];        /* the confirm and cancel buttons */
extern u8 *D_0070E2A4[];
void play_bank_sound_default(s32 id, s32 bank);
void display_indexed_task_message_without_extra_parameter_candidate(s32 msg, u16 color);
void display_at_most_two_resource_pointer_lines_at_coordinates_candidate(u8 **lines, u16 color, u8 n, s32 x, s32 y);
void CodeEntry_RedrawLine(DigitEntry *j);
void CodeEntry_WriteGlyphs(DigitEntry *j);
#ifdef NON_MATCHING /* 106 against 104 instructions, about 68 words differ (the second function has its body written out): the original turns the digit-down and cursor-left tests into a set-less-than plus branch with the subtract in the delay slot, where this compiles a branch-on-greater-than with an empty delay slot (2 extra nops), and the digit address adds its operands in the other order (3 words) */
/* Reads the pad for a four-digit entry (up and down change the digit under the cursor, left and right move it, one
   button confirms and another cancels to step `cancelStep`), then redraws the digits with `redraw` and shows the
   message.
   A draft: 2 more instructions in the original (the digit-down and cursor-left tests).
   File 1 only. */
static void CodeEntry_EditDigitsWithRedraw(DigitEntry *j, s32 max, s32 cancelStep, s32 msg, void (*redraw)(DigitEntry *)) {
    s16 *digit;

    if (D_003063F8[0] & 0xF) {
        play_bank_sound_default(0xB, 0);
    }
    if (D_003063F8[0] & 1) {
        digit = &j->digit[j->cursor];
        *digit = *digit >= (s16)max ? 0 : *digit + 1;
    } else if (D_003063F8[0] & 2) {
        digit = &j->digit[j->cursor];
        *digit = *digit <= 0 ? (s16)max : *digit - 1;
    } else if (gMenuPad[0] & 4) {
        j->cursor = j->cursor <= 0 ? 0 : j->cursor - 1;
    } else if (gMenuPad[0] & 8) {
        j->cursor = j->cursor >= 3 ? 3 : j->cursor + 1;
    } else if (D_0048C020[0] & 0x20) {
        j->step++;
        play_bank_sound_default(0xC, 0);
        return;
    } else if (D_0048C020[0] & 0x10) {
        j->step = cancelStep;
    }
    redraw(j);
    display_indexed_task_message_without_extra_parameter_candidate(msg, 1);
    display_at_most_two_resource_pointer_lines_at_coordinates_candidate(D_0070E2A4, 1, 1, 0x50, 0x198);
}

/* The same as CodeEntry_EditDigitsWithRedraw, redrawing with CodeEntry_RedrawLine.
   File 1 only. */
void CodeEntry_EditDigitsAndRedrawLine(DigitEntry *j, s32 max, s32 cancelStep, s32 msg) {
    if (D_003063F8[0] & 0xF) {
        play_bank_sound_default(0xB, 0);
    }
    if (D_003063F8[0] & 1) {
        j->digit[j->cursor] = j->digit[j->cursor] >= (s16)max ? 0 : j->digit[j->cursor] + 1;
    } else if (D_003063F8[0] & 2) {
        j->digit[j->cursor] = j->digit[j->cursor] > 0 ? j->digit[j->cursor] - 1 : (s16)max;
    } else if (gMenuPad[0] & 4) {
        j->cursor = j->cursor <= 0 ? 0 : j->cursor - 1;
    } else if (gMenuPad[0] & 8) {
        j->cursor = j->cursor >= 3 ? 3 : j->cursor + 1;
    } else if (D_0048C020[0] & 0x20) {
        j->step++;
        play_bank_sound_default(0xC, 0);
        return;
    } else if (D_0048C020[0] & 0x10) {
        j->step = cancelStep;
    }
    CodeEntry_RedrawLine(j);
    display_indexed_task_message_without_extra_parameter_candidate(msg, 1);
    display_at_most_two_resource_pointer_lines_at_coordinates_candidate(D_0070E2A4, 1, 1, 0x50, 0x198);
}

/* The same as CodeEntry_EditDigitsWithRedraw, redrawing with CodeEntry_WriteGlyphs.
   File 1 only. */
void CodeEntry_EditDigitsAndWriteGlyphs(DigitEntry *j, s32 max, s32 cancelStep, s32 msg) {
    s16 *digit;

    if (D_003063F8[0] & 0xF) {
        play_bank_sound_default(0xB, 0);
    }
    if (D_003063F8[0] & 1) {
        digit = &j->digit[j->cursor];
        *digit = *digit >= (s16)max ? 0 : *digit + 1;
    } else if (D_003063F8[0] & 2) {
        digit = &j->digit[j->cursor];
        *digit = *digit <= 0 ? (s16)max : *digit - 1;
    } else if (gMenuPad[0] & 4) {
        j->cursor = j->cursor <= 0 ? 0 : j->cursor - 1;
    } else if (gMenuPad[0] & 8) {
        j->cursor = j->cursor >= 3 ? 3 : j->cursor + 1;
    } else if (D_0048C020[0] & 0x20) {
        j->step++;
        play_bank_sound_default(0xC, 0);
        return;
    } else if (D_0048C020[0] & 0x10) {
        j->step = cancelStep;
    }
    CodeEntry_WriteGlyphs(j);
    display_indexed_task_message_without_extra_parameter_candidate(msg, 1);
    display_at_most_two_resource_pointer_lines_at_coordinates_candidate(D_0070E2A4, 1, 1, 0x50, 0x198);
}
#endif
#undef MATS_SLOT
s32 func_00346C50(f32 *from, f32 *to);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);

extern MoveKey *D_0023B330;         /* the fixed lift keys */

#pragma push
#pragma opt_loop_invariants off
/* Lifts a bound room model along a fixed curve of key frames, sounds 170 at the start, ends the task at the last
   key and releases the model.
   File 1 only. */
/* match: the original reads the step limit again on every pass, so loop-invariant motion is off. */
void Task_LiftRoomModelWithSound(SlotTask *t) {
    u8 *base = D_00470090;
    MoveKey *key;
    f32 y;
    s8 i;

    switch (t->step) {
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        *(Pose16 *)t->pose = *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20);
        bind_model_slot_to_external_pose_and_copy_current_pose(t->slot, t->pose);
        request_bank2_sound_remapped(NULL, 0xAA);
        break;
    case 1:
        for (i = 0; i < gOptionsHalfRate[0] + 1; i++) {
            key = &D_0023B330[t->key];
            y = (key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            y += key[0].offset;
            t->time++;
            if (key[1].frame <= t->time) {
                key++;
                t->key++;
            }
            if (key[1].frame < 0) {
                t->step++;
            }
            t->pose[12] = ((f32 *)(base + (t->slot << 6)))[0xB50 / 4];
            t->pose[13] = Raised(((f32 *)(base + (t->slot << 6)))[0xB54 / 4], y);
            t->pose[14] = ((f32 *)(base + (t->slot << 6)))[0xB58 / 4];
            t->pose[15] = ((f32 *)(base + (t->slot << 6)))[0xB5C / 4];
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20) = *(Pose16 *)t->pose;
        Task_Free(t);
        break;
    }
}
#pragma pop

extern MoveKey *D_0023B334;        /* the radian yaw keys */
void EvFlag_PutAsOurs(s32 id, s32 on);

#pragma push
#pragma opt_loop_invariants off
/* Turns a bound room model about its vertical axis along a curve of key angles (in radians); at the start it sets
   event flag 134 and sounds 167, at the end it writes the matrix back to the model and releases the task.
   File 1 only. */
/* match: the original reads the step limit again on every pass, so loop-invariant motion is off. */
void Task_TurnRoomModelByCurve(SlotTask *t) {
    f32 rot[16];
    MoveKey *key;
    f32 yaw;
    s8 i;
    u8 *base = D_00470090;

    switch (t->step) {
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        t->moveIndex = 3;
        EvFlag_PutAsOurs(0x86, 1);
        request_bank2_sound_remapped(NULL, 0xA7);
        *(Pose16 *)t->pose = *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20);
        bind_model_slot_to_external_pose_and_copy_current_pose(t->slot, t->pose);
        break;
    case 1:
        for (i = 0; i < gOptionsHalfRate[0] + 1; i++) {
            key = &D_0023B334[t->key];
            yaw = (key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            yaw += key[0].offset;
            t->time++;
            if (key[1].frame <= t->time) {
                key++;
                t->key++;
            }
            if (key[1].frame < 0) {
                t->step++;
            }
            func_00340310(0, (u16)flConvertRtoS(yaw), 0, rot);
            flmatInit(t->pose);
            flmatMul33(t->pose, (f32 *)(base + (t->slot << 6) + 0xB20), rot);
            t->pose[12] = ((f32 *)(base + (t->slot << 6)))[0xB50 / 4];
            t->pose[13] = ((f32 *)(base + (t->slot << 6)))[0xB54 / 4];
            t->pose[14] = ((f32 *)(base + (t->slot << 6)))[0xB58 / 4];
            t->pose[15] = ((f32 *)(base + (t->slot << 6)))[0xB5C / 4];
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20) = *(Pose16 *)t->pose;
        Task_Free(t);
        break;
    }
}
#pragma pop

extern Vec3 D_006D6210;
extern Vec3 D_006D6220;
void func_00340310(s32 x, s32 y, s32 z, f32 *m);

/* Mirrors an enemy's heading across the horizontal line whose direction comes from the given vector.
   File 1 only. */
void Char_BounceHeadingOffWall(HitThing *t, f32 *vec);
/* Bounces a character's heading off a wall: the wall's direction is the cross product of up and the given normal
   vector, and the character's forward direction is mirrored across it to give its new heading. Does nothing when
   the vector is straight up.
   File 1 only. */
void Char_BounceHeadingOffWall(HitThing *t, f32 *vec) {
    Vec3 fwd = D_006D6210;
    f32 spare[3] = {0};
    Vec3 up = D_006D6220;
    f32 m[16];
    f32 side[3];
    f32 out[3];
    /* match: one declaration each, in this order: it gives the original's float registers */
    f32 a;
    f32 c;
    f32 d;
    f32 n;
    f32 k;
    f32 fx;
    f32 aa;
    f32 cc;
    f32 fz;
    f32 ac;

    func_00340310(0, t->yaw, 0, m);
    flvecApplyMat33_2(&fwd.x, m);
    flvecOuterProduct(side, &up.x, vec);
    if (side[0] == 0.0f && side[1] == 0.0f && side[2] == 0.0f) {
        return;
    }
    flvecNormalize(side);
    out[1] = 0.0f;
    a = side[0];
    c = side[2];
    fz = fwd.z;
    fx = fwd.x;
    cc = c * c;
    ac = a * c;
    aa = a * a;
    n = aa + cc;
    k = ac * -2.0f;
    d = aa - cc;
    out[0] = (k * fz - d * fx) / n;
    out[2] = (k * fx + d * fz) / n;
    t->yaw = func_00346C50(out, spare);
}

extern u8 gEnemyPool[][0xD90];
s8 Enemy_PickRoutePoint(f32 *out, s8 node, s8 scen);
void func_001AF000(s32 kind, u8 *buf, s32 a, s32 size);
void EnemySet_ApplyToEnemy(Thing *entity, EnemySet *rec);

/* Moves an enemy's set entry to a room and tells the other players where it is (event 0x33); then refreshes the
   enemy the entry is linked to. Only in an online game when the enemy is not scripted.
   File 1 only. */
void EnemySet_MoveToRoomOnline(EnemySet *rec, s32 room, s32 kind) {
    f32 pos[3];
    u8 spare;

    if (is_session_submode_1_or_2() != 0 && rec->scripted != 1) {
        if (Enemy_PickRoutePoint(pos, room, rec->room) < 0) {
            pos[0] = rec->pos[0];
            pos[1] = rec->pos[1];
            pos[2] = rec->pos[2];
        }
        gNetMsg[0] = 0x33;
        gNetMsg[1] = 0xE;
        gNetMsg[3] = rec->index;
        spare = 0;
        gNetMsg[4] = room;
        gNetMsg[5] = kind;
        encode_float_xyz(pos, &gNetMsg[6], 0, &spare);
        func_001AF000(8, gNetMsg, 0, 4);
        rec->pos[0] = pos[0];
        rec->pos[1] = pos[1];
        rec->pos[2] = pos[2];
        rec->room = room;
        rec->unk23[1] = kind;
        rec->unk39 = 0;
        if (rec->obj != 0xFF) {
            EnemySet_ApplyToEnemy((Thing *)gEnemyPool[rec->obj], rec);
        }
    }
}

/* The three-digit rotary lock task: the dial turns with the pad, each confirmed digit is compared with the
   combination, and three right digits open the lock. */
typedef struct {
    u8 pad0[0xC];
    u8 model;               /* 0x0C */
    u8 padD[3];
    s16 combo[8][3];        /* 0x10: the combinations, three digits each */
    s16 code[3];            /* 0x40: the chosen combination */
    u16 count;              /* 0x46: digits confirmed */
    u8 dial;                /* 0x48: the digit shown */
    u8 hits;                /* 0x49: digits that were right */
    u16 time;               /* 0x4A: frames left in the step */
    s32 slot;               /* 0x4C: the dial's model slot */
} RotaryState;

typedef struct {
    u8 pad0[4];
    s8 step;                /* 0x04 */
    u8 pad5[0x20 - 5];
    Mat44 mat;              /* 0x20: the dial's matrix */
    RotaryState st;         /* 0x60 */
    u8 padB0[0x100 - 0xB0];
    u8 player;              /* 0x100 */
} RotaryJob;

extern u8 gGamePlayerNo[];
#define SCENE_BITS ((u32 *)&D_0048AC10)
extern u32 D_0048ADCC[];
extern u32 D_00477970[][0x10E0 / 4];
extern u8 D_00470090[];
u8 resolve_resource_byte_id_table32(u8 id);
void display_at_most_two_indexed_resource(s32 a, s32 b, s32 c);
void initialize_confirmation_selection_and_register_draw_callback_candidate(void *j, s8 side);
s8 tick_confirmation_input_and_route_parent_task_phase_candidate(void *j, s8 yes, s8 no);
void display_indexed_task_message_and_two_confirmation_strings_candidate(s32 msg, u16 color);
s32 test_selected_control_lock_byte_or_player_BA0_mask80000_candidate(void);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void Job_Clear(void *j);
u16 random_number(s32 n);

#define HIDE_DIAL_MODEL(id) \
    j->slot = resolve_resource_byte_id_table32(id); \
    m[0x8A0 + j->slot] &= 0x7F;

/* The three-digit dial lock: picks one of eight codes, turns the dial on the model as the player steps through the
   digits against a time limit (9000 frames), and routes the job on success, failure or cancel.
   File 1 only. */
void Job_RunDialLock(RotaryJob *job) {
    RotaryState *j = &job->st;
    u8 *m = D_00470090;
    f32 rot[16];
    s16 mode;
    u16 left;
    u8 digit;
    s32 bits;
    s32 *src;
    s32 *dst;
    s32 n;

    if ((D_00477970[gGamePlayerNo[0]][0] & 0x20000)
            || test_selected_control_lock_byte_or_player_BA0_mask80000_candidate()) {
        job->step = 6;
    }
    switch (job->step) {
    case 0:
        job->step = 1;
        j->combo[0][0] = 3;
        j->combo[0][1] = 2;
        j->combo[0][2] = 7;
        j->combo[1][0] = 3;
        j->combo[1][1] = 2;
        j->combo[1][2] = 7;
        j->combo[2][0] = 9;
        j->combo[2][1] = 8;
        j->combo[2][2] = 0;
        j->combo[3][0] = 9;
        j->combo[3][1] = 8;
        j->combo[3][2] = 0;
        j->combo[4][0] = 1;
        j->combo[4][1] = 0;
        j->combo[4][2] = 4;
        j->combo[5][0] = 1;
        j->combo[5][1] = 0;
        j->combo[5][2] = 4;
        j->combo[6][0] = 6;
        j->combo[6][1] = 6;
        j->combo[6][2] = 5;
        j->combo[7][0] = 6;
        j->combo[7][1] = 6;
        j->combo[7][2] = 5;
        j->dial = 0;
        return;
    case 1:
        if (SCENE_BITS[2] & 0x40) {
            job->step = 3;
        }
        break;
    case 3:
        job->step = 4;
        bits = SCENE_BITS[1];
        if (bits & 1) {
            mode = 0;
        }
        if (bits & 2) {
            mode = 2;
        }
        if (bits & 4) {
            mode = 4;
        }
        if (bits & 8) {
            mode = 6;
        }
        {
            s32 pick = (s16)(mode + (random_number(0) & 1));

            j->code[0] = j->combo[pick][0];
            j->code[1] = j->combo[pick][1];
            j->code[2] = j->combo[pick][2];
        }
        j->dial = 0;
        j->time = 9000;
        j->slot = resolve_resource_byte_id_table32(j->model);
        job->mat = ((Mat44 *)(m + 0xB20))[j->slot];
        bind_model_slot_to_external_pose_and_copy_current_pose((u8)j->slot, &job->mat);
        return;
    case 4:
        left = j->time - 1;
        j->time = left;
        if (left <= 0) {
            job->step = 6;
            return;
        }
        if (D_0048ADCC[0] & 0x4000) {
            job->step = 7;
            j->time = 0x3C;
            request_bank2_sound_remapped(0, 0x9B);
            return;
        }
        if (j->count == 3) {
            if (j->hits == 3) {
                job->step = 7;
                j->time = 0x3C;
                request_bank2_sound_remapped(0, 0x9B);
                return;
            }
            job->step = 6;
            display_at_most_two_indexed_resource(0x21, 0x28, 4);
            return;
        }
        if (gMenuPad[0] & 4) {
            digit = j->dial - 1;
            j->dial = digit;
            if (digit >= 10) {
                j->dial = 9;
            }
            request_bank2_sound_remapped(0, 0xBA);
        } else if (gMenuPad[0] & 8) {
            digit = j->dial + 1;
            j->dial = digit;
            if (digit >= 10) {
                j->dial = 0;
            }
            request_bank2_sound_remapped(0, 0xBA);
        }
        if (D_0048C020[0] & 0x20) {
            job->step = 8;
            j->time = 0x28;
            if (j->code[j->count] == j->dial) {
                j->hits++;
            }
            j->count++;
            request_bank2_sound_remapped(0, 0xBB);
        }
        if (D_0048C020[0] & 0x10) {
            job->step = 5;
            initialize_confirmation_selection_and_register_draw_callback_candidate(job, 1);
        }
        func_00340310(0, 0, (u16)Turn16((u16)(j->dial * 0x24)), rot);
        flmatMul33(job->mat.m[0], (f32 *)(m + 0xB20 + (j->slot << 6)), rot);
        job->mat.m[3][0] = ((f32 *)(u8 *)((j->slot << 6) + (s32)m))[0xB50 / 4];
        job->mat.m[3][1] = ((f32 *)(u8 *)((j->slot << 6) + (s32)m))[0xB54 / 4];
        job->mat.m[3][2] = ((f32 *)(u8 *)((j->slot << 6) + (s32)m))[0xB58 / 4];
        job->mat.m[3][3] = ((f32 *)(u8 *)((j->slot << 6) + (s32)m))[0xB5C / 4];
        return;
    case 5:
        tick_confirmation_input_and_route_parent_task_phase_candidate(job, 6, 4);
        display_indexed_task_message_and_two_confirmation_strings_candidate(0x1F, 1);
        return;
    case 6:
        job->step = 0;
        j->count = 0;
        j->hits = 0;
        HIDE_DIAL_MODEL(1);
        HIDE_DIAL_MODEL(2);
        HIDE_DIAL_MODEL(3);
        HIDE_DIAL_MODEL(4);
        HIDE_DIAL_MODEL(5);
        HIDE_DIAL_MODEL(6);
        HIDE_DIAL_MODEL(7);
        HIDE_DIAL_MODEL(8);
        HIDE_DIAL_MODEL(9);
        HIDE_DIAL_MODEL(10);
        if (SCENE_BITS[2] & 0x40) {
            PlayerFlag_Put(0x46, 0, job->player);
            PlayerFlag_Put(0x47, 1, job->player);
        }
        break;
    case 7:
        left = j->time - 1;
        j->time = left;
        if (left <= 0) {
            job->step = 9;
            EvFlag_PutAsOurs(0x1EE, 1);
            PlayerFlag_Put(0x6E, 1, job->player);
        }
        break;
    case 8:
        j->time--;
        if (j->time == 0) {
            job->step = 4;
            m[0x8AD] &= 0x7F;
            return;
        }
        if (j->time < 0x28 && j->time > 0) {
            m[0x8AD] |= 0x80;
            if (j->time == 0x25) {
                m[0x8A2 + j->dial] |= 0x80;
            }
            if (j->time == 3) {
                m[0x8A2 + j->dial] &= 0x7F;
            }
        }
        break;
    case 9:
        Job_Clear(job);
        break;
    }
}

/* The sixteen-light grid task: the pad moves a cursor over a 4x4 grid of lights, the confirm button flips the lights
   under the cursor's pattern, and the lock opens when all the lights are on. */
typedef struct {
    s16 sol[8];             /* 0x00: the starting patterns, two per mode */
    u16 mask[16];           /* 0x10: the lights a cursor cell flips */
    u8 cell[4][4];          /* 0x30: the light number under each cursor cell */
    s16 unk40;              /* 0x40 */
    u16 lights;             /* 0x42: the lights that are on */
    u16 before;             /* 0x44: the lights before the last flip */
    u16 cursor;             /* 0x46: the lights the cursor cell flips */
    u16 unk48;              /* 0x48 */
    u8 pad4A[2];
    u8 model;               /* 0x4C */
    u8 pad4D[3];
    s32 slot;               /* 0x50: the grid's model slot */
    u16 time;               /* 0x54: frames left in the step */
} GridState;

typedef struct {
    u8 pad0[3];
    s8 kind;                /* 0x03 */
    s8 step;                /* 0x04 */
    u8 pad5[3];
    s8 tick;                /* 0x08 */
    s8 col;                 /* 0x09 */
    s8 row;                 /* 0x0A */
    u8 padB[0x20 - 0xB];
    Mat44 mat;              /* 0x20: the grid's matrix */
    GridState st;           /* 0x60 */
    u8 padB8[0x100 - 0xB8];
    u8 player;              /* 0x100 */
} GridJob;

void set_remapped_model_slot_style_word(u8 slot, s32 word);
void reset_all_128_model_slot_style_words_to_minus_one(void);
extern u8 gGameDifficulty[];

void Job_RunLightPuzzleB(GridJob *job);
/* The 4 by 4 light puzzle of Job_RunLightPuzzle with other start patterns, other toggle masks and other event
   flags (0x1EF and 0x11C when solved). Pad presses move a cursor and flip the lights around it; all 16 lit solves
   it.
   File 1 only. */
void Job_RunLightPuzzleB(GridJob *job) {
    GridState *j = &job->st;
    u8 *m = D_00470090;
    u16 a;
    u16 b;
    u16 left;
    s8 n;
    f32 dy;
    f32 dz;
    u16 t;
    s16 i;

    if (D_00477970[gGamePlayerNo[0]][0] & 0x20000) {
        job->step = 7;
    }
    if (SCENE_BITS[0x6F] & 0x8000) {
        job->step = 0xC;
    }
    switch (job->step) {
    case 0:
        job->step = 1;
        job->kind = 0xD;
        j->sol[0] = 0;
        j->sol[1] = 0;
        j->sol[2] = -0x6FF7;
        j->sol[3] = 0x6996;
        j->sol[4] = -0x7DBF;
        j->sol[5] = -0xFF1;
        j->sol[6] = 0x6FF6;
        j->sol[7] = -0x661;
        j->mask[0] = 0x13;
        j->mask[1] = 0x27;
        j->mask[2] = 0x4E;
        j->mask[3] = 0x8C;
        j->mask[4] = 0x131;
        j->mask[5] = 0x272;
        j->mask[6] = 0x4E4;
        j->mask[7] = 0x8C8;
        j->mask[8] = 0x1310;
        j->mask[9] = 0x2720;
        j->mask[10] = 0x4E40;
        j->mask[11] = 0x8C80;
        j->mask[12] = 0x3100;
        j->mask[13] = 0x7200;
        j->mask[14] = 0xE400;
        j->mask[15] = 0xC800;
        j->cell[0][0] = 0;
        j->cell[0][1] = 1;
        j->cell[0][2] = 2;
        j->cell[0][3] = 3;
        j->cell[1][0] = 4;
        j->cell[1][1] = 5;
        j->cell[1][2] = 6;
        j->cell[1][3] = 7;
        j->cell[2][0] = 8;
        j->cell[2][1] = 9;
        j->cell[2][2] = 10;
        j->cell[2][3] = 11;
        j->cell[3][0] = 12;
        j->cell[3][1] = 13;
        j->cell[3][2] = 14;
        j->cell[3][3] = 15;
        reset_all_128_model_slot_style_words_to_minus_one();
        set_remapped_model_slot_style_word(1, -1);
        set_remapped_model_slot_style_word(2, 0x88888888);
        return;
    case 1:
        job->step = 2;
        for (i = 0; i < 16; i++) {
            set_remapped_model_slot_style_word(i + 3, 0x88888888);
        }
        return;
    case 2:
        if (SCENE_BITS[2] & 0x4000) {
            job->step = 3;
            job->tick = 0;
        }
        break;
    case 3:
        i = gGameDifficulty[0] * 2;
        j->lights = j->sol[(s16)(i + (random_number(0) & 1))];
        a = j->lights;
        if (++job->tick < 0xF) {
            for (i = 0; i < 16; i++) {
                t = a;
                if ((t & 1) == 1) {
                    set_remapped_model_slot_style_word(i + 3, job->tick * 0x1111111111111111LL + 0x1111111111111111LL);
                } else {
                    set_remapped_model_slot_style_word(i + 3, 0x88888888);
                }
                a = t >> 1;
            }
            return;
        }
        job->step = 4;
        break;
    case 4:
        job->step = 5;
        j->unk40 = 0;
        j->lights = 0;
        j->before = 0;
        j->cursor = j->mask[j->cell[job->row][job->col]];
        i = gGameDifficulty[0] * 2;
        j->lights = j->sol[(s16)(i +(random_number(0) & 1))];
        j->unk48 = j->cursor;
        j->time = 0x384;
        a = j->lights;
        for (i = 0; i < 16; i++) {
            t = a;
            if ((t & 1) == 1) {
                set_remapped_model_slot_style_word(i + 3, -1);
            } else {
                set_remapped_model_slot_style_word(i + 3, 0x88888888);
            }
            a = t >> 1;
        }
        j->slot = resolve_resource_byte_id_table32(j->model);
        job->mat = ((Mat44 *)(m + 0xB20))[j->slot];
        bind_model_slot_to_external_pose_and_copy_current_pose((u8)j->slot, &job->mat);
        return;
    case 5:
        left = j->time - 1;
        j->time = left;
        if (left <= 0) {
            job->step = 0xB;
            request_bank2_sound_remapped(0, 0xCE);
            display_indexed_task_message_without_extra_parameter_candidate(0x20, 0x28);
            j->time = 0x3C;
            return;
        }
        if (D_0048ADCC[0] & 0x8000) {
            job->step = 8;
            set_remapped_model_slot_style_word(1, 0x88888888);
            set_remapped_model_slot_style_word(2, -1);
            j->time = 0x3C;
            request_bank2_sound_remapped(0, 0x9E);
        }
        if (j->lights == 0xFFFF) {
            job->step = 8;
            set_remapped_model_slot_style_word(1, 0x88888888);
            set_remapped_model_slot_style_word(2, -1);
            j->time = 0x3C;
            request_bank2_sound_remapped(0, 0x9E);
            return;
        }
        if (gMenuPad[0] & 1) {
            n = job->row - 1;
            job->row = n;
            if (n <= -1) {
                job->row = 0;
            } else {
                play_bank_sound_default(0xB, 0);
            }
            j->cursor = j->mask[j->cell[job->row][job->col]];
        } else if (gMenuPad[0] & 2) {
            n = job->row + 1;
            job->row = n;
            if (n >= 4) {
                job->row = 3;
            } else {
                play_bank_sound_default(0xB, 0);
            }
            j->cursor = j->mask[j->cell[job->row][job->col]];
        } else if (gMenuPad[0] & 4) {
            n = job->col - 1;
            job->col = n;
            if (n <= -1) {
                job->col = 0;
            } else {
                play_bank_sound_default(0xB, 0);
            }
            j->cursor = j->mask[j->cell[job->row][job->col]];
        } else if (gMenuPad[0] & 8) {
            n = job->col + 1;
            job->col = n;
            if (n >= 4) {
                job->col = 3;
            } else {
                play_bank_sound_default(0xB, 0);
            }
            j->cursor = j->mask[j->cell[job->row][job->col]];
        }
        if (D_0048C020[0] & 0x20) {
            job->step = 9;
            job->tick = 0;
            j->before = j->lights;
            j->lights = j->lights ^ j->cursor;
            request_bank2_sound_remapped(0, 0x9D);
        }
        if (D_0048C020[0] & 0x10) {
            job->step = 6;
            initialize_confirmation_selection_and_register_draw_callback_candidate(job, 1);
        }
        dy = job->row * 8;
        dz = job->col * 12;
        job->mat.m[3][0] = ((f32 *)((j->slot << 6) + (u32)m))[0xB50 / 4];
        job->mat.m[3][1] = ((f32 *)((j->slot << 6) + (u32)m))[0xB54 / 4] - dy;
        job->mat.m[3][2] = Offset(((f32 *)((j->slot << 6) + (u32)m))[0xB58 / 4], dz);
        job->mat.m[3][3] = ((f32 *)((j->slot << 6) + (u32)m))[0xB5C / 4];
        return;
    case 6:
        tick_confirmation_input_and_route_parent_task_phase_candidate(job, 7, 5);
        display_indexed_task_message_and_two_confirmation_strings_candidate(9, 1);
        return;
    case 7:
        job->step = 0;
        job->tick = 0;
        job->col = 0;
        job->row = 0;
        if (SCENE_BITS[2] & 0x4000) {
            PlayerFlag_Put(0x4E, 0, job->player);
            PlayerFlag_Put(0x4F, 1, job->player);
        }
        j->slot = resolve_resource_byte_id_table32(j->model);
        job->mat = ((Mat44 *)(m + 0xB20))[j->slot];
        bind_model_slot_to_external_pose_and_copy_current_pose((u8)j->slot, &job->mat);
        return;
    case 8:
        left = j->time - 1;
        j->time = left;
        if (left <= 0) {
            job->step = 0xA;
            play_bank_sound_default(0x9E, 0);
            EvFlag_PutAsOurs(0x1EF, 1);
            EvFlag_PutAsOurs(0x11C, 1);
            return;
        }
        break;
    case 9:
        if (++job->tick < 8) {
            /* match: copies of their own, as wide as the original keeps them in this step */
            s32 bits;
            s32 before;
            a = j->lights;
            b = j->before;
            for (i = 0; i < 16; i++) {
                bits = a;
                if ((bits & 1) == 1) {
                    before = b;
                    if ((before & 1) == 1) {
                        set_remapped_model_slot_style_word(i + 3, -1);
                    } else {
                        set_remapped_model_slot_style_word(i + 3, job->tick * 0x1111111111111111LL + 0x8888888888888888ULL);
                    }
                } else if (((before = b) & 1) == 1) {
                    set_remapped_model_slot_style_word(i + 3, 0xFFFFFFFFFFFFFFFFULL - job->tick * 0x1111111111111111LL);
                } else {
                    set_remapped_model_slot_style_word(i + 3, 0x88888888);
                }
                a = bits >> 1;
                b = before >> 1;
            }
            return;
        }
        job->step = 5;
        break;
    case 10:
        Job_Clear(job);
        break;
    case 11:
        left = j->time - 1;
        j->time = left;
        if (left <= 0) {
            job->step = 7;
        }
        break;
    case 12:
        job->step = 0xA;
        reset_all_128_model_slot_style_words_to_minus_one();
        set_remapped_model_slot_style_word(1, 0x88888888);
        set_remapped_model_slot_style_word(2, -1);
        for (i = 0; i < 16; i++) {
            set_remapped_model_slot_style_word(i + 3, -1);
        }
        break;
    case 13:
        job->step = 7;
        break;
    }
}

extern u16 gOptionsRoom[];
void clear_entity_control_and_assign_category_reset_code_candidate(Thing *t);
/* Loads an enemy set entry's state into its enemy when the entry is in the current room (health, posture and the
   action its type starts in); otherwise hides the enemy and sets its reset code.
   File 1 only. */
void EnemySet_ApplyToEnemy(Thing *t, EnemySet *rec) {
    if (t != NULL) {
        if (rec->room == gOptionsRoom[0]) {
            t->visible = 0;
            t->hp = rec->hp;
            t->posture = rec->posture;
            memset(&t->act[0], 0, 4);
            memset(&t->unkC[0], 0, 8);
            switch (t->kind) {
            case 1:
                t->act[0] = 7;
                if (rec->unk23[1] >= 0x10) {
                    t->act[1] = 5;
                } else {
                    t->act[1] = 4;
                }
                break;
            case 22:
                t->act[0] = 7;
                if (rec->unk23[1] >= 0x10) {
                    t->act[1] = 1;
                } else {
                    t->act[1] = 0;
                }
                break;
            case 27:
                t->unkC2B = 2;
                break;
            case 32:
                t->unkC2B = 5;
                break;
            case 33:
                t->unkC2B = 1;
                break;
            case 41:
                t->unkC2B = 1;
                break;
            case 43:
                t->unkC2B = 2;
                break;
            case 45:
                if (rec->unk23[1] >= 0x10) {
                    t->unkC2B = 3;
                } else {
                    t->unkC2B = 2;
                }
                break;
            }
        } else {
            clear_entity_control_and_assign_category_reset_code_candidate(t);
        }
    }
}
