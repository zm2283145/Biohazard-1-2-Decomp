/* FILE 2 ONLY | game > not sorted yet > not_sorted_yet_30_f2.c */
/* Not sorted yet. */

#include "common.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "thing.h"
#include "effect.h"
#include "gamedecl.h"
#include "job.h"
#include "actor_f2.h"
#include "actorm.h"
#include "item.h"
#include "options.h"
#include "talkcond.h"
#include "motionm.h"
#include "ver.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "actord.h"
#include "ctrl.h"
#include "script.h"
#include "vu0.h"

void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(DrawObjFull *o, s32 motion, f32 start,
                                                                           f32 blend);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id,
    s32 variant, s32 flags, void *update);
Obj250L *create_child_render_work_with_default_callback_tail_adapter_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id,
    s32 variant, s32 flags);
void publish_actor_pending_interaction_code_candidate(void *o, u8 code);

typedef struct {
    s32 unk0;
    Thing *unk4;
    s32 unk8[0x20];
} Unk3896D0;

extern Unk3896D0 D_3896D0;
extern u8 D_0071A05A[];     /* unk2A of the enemy sets (0x60 bytes each) */

/* The members of a callback task that func_00595390 fills in. */
typedef struct {
    u8 pad0[4];
    u8 unk4;            /* 0x04 */
    u8 pad5[0x10 - 5];
    s16 unk10;          /* 0x10 */
    s16 unk12;          /* 0x12 */
    u8 pad14[0x70 - 0x14];
    f32 unk70;          /* 0x70 */
} TaskArgs;

void func_005AAB90(void *task);

void func_00629910(void *fx);
extern u8 D_0071F5CB[];

extern f32 D_007518E0[][4];
extern s32 D_007518EC[][4];
extern u8 D_00751960[][2];

extern DrawObjFull D_00476DD0[];
extern u8 D_0047F4D0[];

extern f32 D_00239CCC;
void func_00628840(void *fx);

extern u8 D_0071F59F[];
void update_effect_with_random_yaw(Obj250L *e);

void func_0068C650(f32 *pos, f32 *ref, f32 *out);

/* A character touching a trigger zone, as the zone's callbacks read it. */
typedef struct {
    u8 pad0[0x34];
    DrawObjFull *who;   /* 0x34 */
    u8 pad38[0x3C - 0x38];
    s8 unk3C;           /* 0x3C */
    u8 pad3D[0x40 - 0x3D];
    s32 unk40;          /* 0x40 */
    u8 unk44;           /* 0x44 */
} ZoneTouch;
extern void (*D_00718824[])(void *job);
s32 is_locally_controlled_actor(DrawObjFull *o);
void clear_pose_work_active_and_render_flags_then_return_pool_record(ActorF2 *e);
void install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(
    s32 slot, s32 kind, void (*fn)(void *job), u8 player);
Obj250L *func_005B2910(void *owner, s32 a, f32 *pos, s32 b);
void Char_SaveStart(ActorF2 *a);
void serialize_actor_state_message_candidate(ActorF2 *a, s32 kind);
void route_matching_actor_event_record(void *a);
void func_00590760(void *a);
#ifdef NON_MATCHING
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
#endif

extern u8 D_00470090[];
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
#ifdef NON_MATCHING

extern u8 D_00470090[];
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);

/* The record of a room object being pushed against (File 2 layout), named by offset. */
typedef struct PushRecord {
    u8 pad00[0x34];
    struct PushActor *actor; /* 0x34 */
    u8 pad38[0x40 - 0x38];
    struct PushObject *object; /* 0x40 */
    u8 unk44; /* 0x44 */
} PushRecord;

typedef struct PushActor {
    u8 pad00[2];
    u8 type; /* 0x02 */
    u8 pad03[0x38 - 0x3];
    f32 pos[3]; /* 0x38 */
    u8 pad44[0x92 - 0x44];
    s16 yaw; /* 0x92 */
    u8 pad94[0xBD1 - 0x94];
    u8 unkBD1; /* 0xBD1 */
    u8 padBD2[0xCB8 - 0xBD2];
    s8 unkCB8; /* 0xCB8 */
    u8 padCB9[0xCC0 - 0xCB9];
    u8 unkCC0; /* 0xCC0 */
} PushActor;

typedef struct PushObject {
    u8 pad000[0x200];
    f32 pos[3]; /* 0x200 */
    u8 pad20C[0x240 - 0x20C];
    u8 unk240; /* 0x240 */
} PushObject;

extern f32 D_006D6DA0[3];
void func_00340410(f32 *out, const f32 *a, const f32 *b);
f32 func_00340100(s16 a);
s32 RoomObj_IsAtPushSide(PushActor *o, u8 item);

/* A collision proxy record (File 2 layout), named by offset. */
typedef struct ProxyRec {
    u8 pad00[0x24];
    s32 unk24; /* 0x24 */
    u8 pad28[0x30 - 0x28];
    s8 type; /* 0x30 */
    s8 value; /* 0x31 */
    u8 unk32; /* 0x32 */
    u8 pad33[0x3C - 0x33];
    s8 unk3C; /* 0x3C */
    s8 unk3D; /* 0x3D */
    u8 pad3E;
    s8 index; /* 0x3F: place in the list, from 1 */
    s32 unk40; /* 0x40 */
    s32 unk44; /* 0x44 */
    u8 pad48[0x4C - 0x48];
    s32 unk4C; /* 0x4C */
    u8 pad50[0x54 - 0x50];
    s32 unk54; /* 0x54 */
    s32 unk58; /* 0x58 */
    s32 unk5C; /* 0x5C */
    s32 unk60; /* 0x60 */
    u8 pad64[0x68 - 0x64];
    s32 unk68; /* 0x68 */
    s32 unk6C; /* 0x6C */
    u8 pad70[0x74 - 0x70];
    s32 unk74; /* 0x74 */
    s32 unk78; /* 0x78 */
    u8 pad7C[0x86 - 0x7C];
    s16 unk86; /* 0x86 */
} ProxyRec;

extern u8 D_00718E30[];
ProxyRec *func_00590BF0(s32 a);
ProxyRec *create_type84_proxy(ProxyRec *p);
ProxyRec *create_inactive_type85_proxy(ProxyRec *p);
void reset_collision_proxy_type_five_contact_status_fields_candidate(ProxyRec *p);
void reproject_only_proxy_corners_one(ProxyRec *p);

/* The effect source of a class-zero owner (File 2 layout), named by offset. */
typedef struct EffectSource {
    u8 pad00[0xD];
    u8 unkD; /* 0x0D */
    u8 pad0E[0x1B - 0xE];
    u8 unk1B; /* 0x1B: which basis to build */
    f32 pos[3]; /* 0x1C */
    u8 pad28[0x2C - 0x28];
    struct EffectOwner *owner; /* 0x2C */
} EffectSource;

typedef struct EffectOwner {
    u8 pad00[2];
    u8 type; /* 0x02 */
} EffectOwner;

void spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate(EffectOwner *o, f32 *m, f32 *pos, s32 a);
void spawn_table_selected_actor_effect_and_position_notification_candidate(EffectOwner *o, s32 a, f32 *pos, s32 b);

void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
#endif

void func_005B79C0(Thing *t);
void func_005B7A30(Thing *t);
void func_005B7B10(Thing *t);
void func_005B7C80(Thing *t);
void func_005B7EA0(Thing *t);
void func_005B7F70(Thing *t);
void activate_actor_animation_track_banks(Thing *t);
void func_005B9FC0(Thing *t, s32 motion, f32 start);
extern u8 D_24B1D0;
extern s8 D_006D8030[][3];

void rotate_variant_e_followup_state_using_category_cycle_candidate(Thing *t);
void func_005B9B90(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 a);
u8 func_005BCD40(Thing *t);

void func_0057CC60(Thing *t, s16 motion, f32 start, f32 blend);
void func_005B97A0(Thing *t);
extern f32 D_24925C;
s32 animation_event_crosses_frame_candidate_00543460(ActorD *a, u8 layer, f32 frame, f32 speed);
void func_005B0640(ActorD *a, s32 x, f32 v);

extern void (*jtbl_249DA8[2])(Thing *t);
extern void (*jtbl_249DC0[2])(Thing *t);
extern s32 D_0023A7F4[];
extern u8 D_0024B1D0;
extern void (*D_0073E780[])(ActorF2 *);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(ActorF2 *t, s32 a);
extern void (*jtbl_24A19C)(Thing *t);
extern void (*jtbl_24A1A0)(Thing *t);
extern u8 D_0023BF7C;
s32 func_006B37F0(void);
u8 func_006B3580(ActorF2 *a);
extern void (*jtbl_24A3E4[2])(Thing *);
extern void (*jtbl_24A3E8[2])(Thing *t);
extern void (*jtbl_0074E9E0[])(Thing *t);

extern f32 D_0074E948[];
extern u32 D_0048AD90[];
s32 func_00615C30(f32 *a, f32 *b, f32 dist);
void func_006F1D20(ActorF2 *a);
s16 func_00603480(u8 a, u8 b);
extern u8 D_0074FEE0[];
extern u8 D_0074FEEC[];

void func_005B1210(void *a, s32 b, s32 c, f32 d);
s32 func_0058EBD0(void);

/* Starts the motion on all tracks when the actor is not already in it, otherwise steps the animation. */
void func_00548E30(DrawObjFull *o, s32 motion) {
    if (o->unk1F2 != motion) {
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(o, motion, 0.0f, 10.0f);
    } else {
        tick_actor_animation_tracks_candidate(o, 1.0f);
    }
}

/* Puts in out where a character that moves from ref to pos ends up: pos, or what func_0068C650 makes of it when objects
   are placed in the room and ref is 50 to 250 units above the height at 0x397214. */
void func_0054B4F0(f32 *pos, f32 *ref, f32 *out) {
    f32 dy;

    if (D_0023BF4C == 0) {
        *(Vec3 *)out = *(Vec3 *)pos;
    } else {
        dy = ref[1] - *(f32 *)0x397214;
        if (dy >= 50.0f && dy <= 250.0f) {
            func_0068C650(pos, ref, out);
        } else {
            *(Vec3 *)out = *(Vec3 *)pos;
        }
    }
}

/* Puts the actor in action 1, step 0xDA, saves its start position and sends its state to the other players. */
void func_0054D5E0(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0xDA;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a);
    serialize_actor_state_message_candidate(a, 3);
}

/* Puts the actor in action 1, step 0xDC, saves its start position and sends its state to the other players. */
void func_0054D650(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0xDC;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a);
    serialize_actor_state_message_candidate(a, 3);
}

/* Returns 0. */
s32 func_0054D890(void) {
    return 0;
}

/* Counts down an effect's timer; when it runs out, or when byte 0x116 is set, gives the effect's pool record back. */
void func_00554250(ActorF2 *e) {
    if (e->unk116 != 0 || --e->unkC <= 0) {
        e->unk115 |= 1;
        clear_pose_work_active_and_render_flags_then_return_pool_record(e);
    }
}

/* Puts the actor in action 1, step 7. */
void func_00583B00(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 7;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Puts the actor in action 1, step 7. */
void func_0058DD90(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 7;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Whether our player has status 0x4000000 or 0x8000000, or byte 0x1E of the game state is set. */
s32 func_0058EB60(void) {
    DrawObjFull *player = &D_00476DD0[D_0048BF60.unk1D];

    if ((player->unkBA0 & 0x04000000) || func_0058EBD0() != 0) {
        return 1;
    }
    return 0;
}

/* Whether byte 0x1E of the game state is set or our player has status 0x8000000. */
s32 func_0058EBD0(void) {
    if (D_0048BF60.unk1E[0] != 0 || (D_00476DD0[D_0048BF60.unk1D].unkBA0 & 0x08000000)) {
        return 1;
    }
    return 0;
}

/* Steps byte unk2A of the enemy set of the enemy in D_3896D0 by one (dir 1 up, 0 down), unless it is unused (0xFF) or
   unkC7 of the game state is off. */
void func_0058FD10(u8 dir) {
    Unk3896D0 *slots = &D_3896D0;
    u8 *counter;

    if (D_0048BF60.unkC7[0] != 0) {
        counter = &D_0071A05A[slots->unk4->set * 0x60];
        if (*counter != 0xFF) {
            switch (dir) {
            case 0:
                (*counter)--;
                break;
            case 1:
                (*counter)++;
                break;
            }
        }
    }
}

/* Job: once, gives the character the place to stand and heading of entry args[0] and publishes that entry's interaction
   code. */
void func_0058FF80(Job *j, DrawObjFull *who) {
    if ((s8)j->unk5 == 0) {
        j->unk5 = 1;
        *(Vec3 *)who->unkABC = *(Vec3 *)D_007518E0[j->args[0]];
        who->unkAC8 = D_007518EC[j->args[0]][0];
        publish_actor_pending_interaction_code_candidate(who, D_00751960[j->args[0]][0]);
    }
}

/* Job: tells whether another player is in action 1, step 0xC5 or 0xC8, when args[0] has bit 0; otherwise 0. */
s32 f2_func_005902F0(Job *j, DrawObjFull *self) {
    DrawObjFull *p;

    if (j->args[0] & 1) {
        for (p = D_00476DD0; (u8 *)p < D_0047F4D0; p++) {
            if (p != self && p->active != 0 && p->act[0] == 1 && (p->act[1] == 0xC5 || p->act[1] == 0xC8)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Runs the step some rooms have of their own: the actor event record in room 0xF, func_00590760 in 0x1B, 0x1D and
   0x1E. */
void Room_RunSpecialStep(void *a) {
    switch (D_00306590.scenario) {
    case 0xF:
        route_matching_actor_event_record(a);
        break;
    case 0x1B:
    case 0x1D:
    case 0x1E:
        func_00590760(a);
        break;
    }
}

/* Starts the callback task that runs func_005AAB90 with the given arguments, flagging byte 0x3B31F7 while it exists. */
void func_00595390(s16 a, u8 b, f32 d, s16 c) {
    TaskArgs *task;

    *(u8 *)0x3B31F7 = 1;
    task = create_callback_task(NULL, func_005AAB90);
    if (task != NULL) {
        task->unk4 = b;
        task->unk10 = a;
        task->unk12 = c;
        task->unk70 = d;
    } else {
        *(u8 *)0x3B31F7 = 0;
    }
}
#ifdef NON_MATCHING

/* JUMP-TABLE | 145 words off (213 vs 224) | confidence high | next: the original tests the type through a 14-entry jump table whose cases 11 to 13 share one store with case 8; keep the switch dense.
   Creates a collision proxy for each record of a room's proxy list (kinds 0 to 10 set their own state, kinds 0 and 2 also build the
   model-side proxy), copying the record's three blocks into it. */
void load_relative_collision_proxy_records_and_type_specific_room_state_candidate(u8 *list) {
    u32 count = *(u32 *)(list + 4);
    u8 *table = *(u8 **)(*(u8 **)0x313814 + 0x8000);
    u32 i;

    for (i = 0; i < count; i++) {
        u8 *rec = list + ((u32 *)(list + 8))[i];
        ProxyRec *proxy = func_00590BF0(0);
        s32 kind = *(s32 *)rec;

        proxy->type = kind;
        proxy->value = *(s32 *)(rec + 4);
        proxy->unk3D = 0;
        proxy->index = i + 1;
        proxy->unk32 = D_00718E30[kind];
        memcpy(proxy, rec + 8, 0x20);
        memcpy((u8 *)proxy + 0x20, rec + 0x28, 8);
        memcpy((u8 *)proxy + 0x40, rec + 0x30, 0x80);
        switch (kind) {
        case 0:
            proxy->unk4C = table[proxy->unk40];
            D_00470090[proxy->unk4C + 0x2E80] = proxy->unk5C;
            *(s16 *)&proxy->unk68 = 0xFFFF;
            proxy->unk3C = 1;
            proxy->unk6C = -1;
            D_00470090[proxy->unk40 * 0x60 + 0x4F54] = *(s32 *)rec;
            create_type84_proxy(proxy);
            break;
        case 1:
            proxy->unk3C = 1;
            proxy->unk86 = 0xFFFF;
            if (proxy->unk6C == 8 || proxy->unk6C == 7 || proxy->unk6C == 0) {
                proxy->unk68 = (proxy->unk58 - 0x8000) & 0xFFFF;
            }
            break;
        case 2:
            proxy->unk44 = table[proxy->unk40];
            *(s16 *)&proxy->unk68 = 0xFFFF;
            D_00470090[proxy->unk44 + 0x2E80] = proxy->unk54;
            proxy->unk6C = -1;
            D_00470090[proxy->unk40 * 0x60 + 0x4F54] = *(s32 *)rec;
            create_inactive_type85_proxy(proxy);
            proxy->unk3C = 1;
            if (*(u16 *)0x3137BA == 1 && *(u16 *)0x3137BC == 1) {
                proxy->unk3C = 0;
            }
            break;
        case 3:
            proxy->unk3C = 0;
            *(u16 *)&proxy->unk58 = 0xFFFF;
            break;
        case 4:
            proxy->unk3C = 0;
            proxy->unk68 = -1;
            break;
        case 5:
            reset_collision_proxy_type_five_contact_status_fields_candidate(proxy);
            break;
        case 6:
            proxy->unk3C = 1;
            proxy->unk60 = table[proxy->unk40 + 0x20];
            reproject_only_proxy_corners_one(proxy);
            break;
        case 7:
            proxy->unk3C = 1;
            if (proxy->unk4C == 0x21) {
                proxy->unk78 = table[proxy->unk40];
            } else {
                proxy->unk78 = table[proxy->unk40 + 0x20];
            }
            if (proxy->unk4C == 0xD || proxy->unk4C == 0xE || proxy->unk4C == 4 || proxy->unk4C == 3 || proxy->unk4C == 2) {
                D_00470090[proxy->unk78 + 0x2E80] = proxy->unk74;
            }
            break;
        case 8:
        case 11:
        case 12:
        case 13:
            proxy->unk3C = 0;
            break;
        case 10:
            *(f32 *)0x47507C = proxy->unk24;
            proxy->unk3C = 0;
            break;
        }
    }
}
#endif

/* Zone callback: clears the zone's byte 0x3C. */
void func_0059BC20(ZoneTouch *z) {
    z->unk3C = 0;
}
#ifdef NON_MATCHING

/* REWRITE | 33 words off (71 vs 69) | confidence high | next: the original reads the facing constant into the stack with an 8-byte move then a word; keep the object pointer in s2.
   When the pushed object lies in front of the pushing actor (within the facing cone), is at its push side, adds one to the actor's push counter (capped at 0xFF) and
   stores the record's byte; type 2 actors get their flag at 0xCB8 set instead. */
void collision_proxy_publish_room_grid_contact_after_facing_admission_candidate(PushRecord *rec) {
    f32 forward[3];
    f32 toObject[3];
    f32 world[3];
    f32 rot[16];
    PushActor *actor;
    PushObject *object;
    f32 facing;

    forward[0] = D_006D6DA0[0];
    forward[1] = D_006D6DA0[1];
    forward[2] = D_006D6DA0[2];
    actor = rec->actor;
    switch (actor->type) {
    case 0:
        object = rec->object;
        func_00340410(toObject, object->pos, actor->pos);
        flvecNormalize(toObject);
        func_00340310(0, actor->yaw, 0, rot);
        flvecApplyMat33(world, forward, rot);
        facing = flvecInnerProduct(toObject, world);
        if (!(facing < func_00340100(0x2000)) && RoomObj_IsAtPushSide(actor, object->unk240) != 0) {
            if (actor->unkBD1 != 0xFF) {
                actor->unkBD1++;
            }
            actor->unkCC0 = rec->unk44;
        }
        break;
    case 2:
        actor->unkCB8 = 1;
        break;
    }
}
#endif

/* Zone callback: for a player we control, starts job 9 in slot 8 with the zone's byte 0x44 and word 0x40. */
void func_0059C0B0(ZoneTouch *z) {
    DrawObjFull *who = z->who;

    if (who->type == 0 && is_locally_controlled_actor(who) != 0) {
        install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(
            8, 9, D_00718824[0], who->kind);
        *(s32 *)0x3896D0 = z->unk44;
        *(s32 *)0x3896D4 = z->unk40;
    }
}
#ifdef NON_MATCHING

/* REWRITE | 59 words off (91 vs 90) | confidence high | next: the original stores the up vector and the cleared matrix translation as raw words (sw $zero); set them through s32 views.
   Spawns the contact effect of an owner of class zero with the orientation its source asks for: kind 1 builds the basis from the given direction
   and an up vector, kind 2 looks from the summed point at the contact point and, with both flag bits 0x81, spawns the table effect one unit above it. */
void dispatch_class_zero_owner_contact_effect_basis_by_scene_event_candidate(EffectSource *src, f32 *contact, f32 *dir, f32 *offset, u32 flags) {
    f32 m[16];
    f32 up[3];
    f32 eye[3];
    f32 point[3];

    if (src->owner == NULL || src->owner->type != 0) {
        return;
    }
    switch (src->unk1B) {
    case 1:
        up[0] = 0.0f;
        up[1] = 1.0f;
        up[2] = 0.0f;
        build_orthonormal_basis_from_zy_inputs_candidate(m, dir, up);
        m[12] = 0.0f;
        m[13] = 0.0f;
        m[14] = 0.0f;
        spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate(src->owner, m, src->pos, src->unkD);
        break;
    case 2:
        func_003404F0(eye, contact, offset);
        up[0] = 0.0f;
        up[1] = 0.0f;
        up[2] = 1.0f;
        flmatMakeLookAt(m, eye, contact, up);
        m[12] = 0.0f;
        m[13] = 0.0f;
        m[14] = 0.0f;
        if ((flags & 0xFF & 0x81) == 0x81) {
            point[0] = contact[0];
            point[1] = contact[1];
            point[2] = contact[2];
            point[1] += 1.0f;
            spawn_table_selected_actor_effect_and_position_notification_candidate(src->owner, 0, point, src->unkD);
        } else {
            spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate(src->owner, m, contact, src->unkD);
        }
        break;
    }
}
#endif

/* Starts the effect func_005B2910 makes and, when `scale` is not 1, gives it that scale. */
void func_005B27F0(void *owner, s32 a, f32 *pos, s32 b, f32 scale) {
    Obj250L *e = func_005B2910(owner, a, pos, b);

    if (e != NULL && scale != 1.0f) {
        e->unkB4[2] = scale;
        e->unkB4[1] = scale;
        e->unkB4[0] = scale;
        e->unk23E = 4;
    }
}

/* Spawns effect 7 at the point 3 above the floor under pos, lasting 0x5A. */
void func_005B2BF0(f32 *pos) {
    f32 at[3];
    u8 kind;
    Obj250L *fx;

    at[0] = pos[0];
    at[1] = Coll_GetFloorHeight(pos, &kind, 0xFF) + 3.0f;
    at[2] = pos[2];
    fx = create_child_render_work_and_optional_parent_matrix_candidate(NULL, at, -1, 7, -1, 0x1A193, func_00628840);
    if (fx != NULL) {
        fx->unk12 = 0x5A;
        fx->unkF0 = D_00239CCC;
    }
}

/* Starts effect 0x5F 424 units below o, with flag 0x10000 of its first part off. */
void func_005B3640(DrawObjFull *o) {
    f32 at[3];
    Obj250L *fx;
    u32 *part;

    at[0] = o->unk38[0];
    at[1] = o->unk38[1] - 424.0f;
    at[2] = o->unk38[2];
    fx = create_child_render_work_and_optional_parent_matrix_candidate(NULL, at, D_0071F59F[0], 0x5F, -1, 0x1A193,
        update_effect_with_random_yaw);
    if (fx != NULL && fx->parts[0] != NULL) {
        part = fx->parts[0];
        part[1] &= ~0x10000;
    }
}

/* Makes effect 0x24 or 0x25, at random, at other's point 0x200 and links it to other (its target) and to self. */
void f2_func_005B3B70(void *self, DrawObjFull *other) {
    Obj250L *fx;

    if (other != NULL && self != NULL) {
        fx = create_child_render_work_and_optional_parent_matrix_candidate(NULL, (f32 *)other->unk200, 0,
            0x24 + (random_number(1) & 1), 0, 0x1A193, func_00629910);
        if (fx != NULL) {
            FIELD(fx, void *, 0x28) = self;
            fx->target = other;
        }
    }
}

/* Makes effect 0x8B at self's position, turned to other's heading, and links it to self (its target) and other. */
void f2_func_005B3E00(DrawObjFull *self, DrawObjFull *other) {
    Mat44 m;
    Obj250L *fx;

    flmatInit((f32 *)&m);
    flmatRotY33((f32 *)&m, flConvertStoR((u16)other->unk92));
    fx = create_child_render_work_with_default_callback_tail_adapter_candidate(&m, self->unk38, D_0071F5CB[0], 0x8B, 0,
        0x1A193);
    if (fx != NULL) {
        fx->target = self;
        FIELD(fx, void *, 0x28) = other;
    }
}

/* Runs the handler for the actor's current step (six steps). */
void func_005B7920(Thing *t) {
    switch (t->act[2]) {
    case 0:
        func_005B79C0(t);
        break;
    case 1:
        func_005B7A30(t);
        break;
    case 2:
        func_005B7B10(t);
        break;
    case 3:
        func_005B7C80(t);
        break;
    case 4:
        func_005B7EA0(t);
        break;
    case 5:
        func_005B7F70(t);
        break;
    }
}

/* Moves to the next phase, clears the actor's tilt, sets a countdown and a speed and starts motion 9. */
void func_005B79C0(Thing *t) {
    t->act[2]++;
    t->rot[2] = 0;
    t->rot[0] = 0;
    t->unkE = 30 / D_24B1D0;
    t->unkD0 = 4.0f;
    func_005B9FC0(t, 9, 0.0f);
    activate_actor_animation_track_banks(t);
}

/* Runs the handler for the actor's current step (six steps). */
void func_005B80E0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        func_005B79C0(t);
        break;
    case 1:
        func_005B7A30(t);
        break;
    case 2:
        func_005B7B10(t);
        break;
    case 3:
        func_005B7C80(t);
        break;
    case 4:
        func_005B7EA0(t);
        break;
    case 5:
        func_005B7F70(t);
        break;
    }
}

/* Picks the actor's next substate by cycling through its table at random and puts it in action 1. */
void rotate_variant_e_followup_state_using_category_cycle_candidate(Thing *t) {
    s8 i;

    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[1] < 7) {
        switch ((u8)t->unkB9F & 3) {
        case 0:
        case 1:
        case 2:
        case 3:
            for (i = 0; i < 3; i++) {
                if (t->act[1] == D_006D8030[(u8)t->unkB9F & 3][i]) {
                    break;
                }
            }
            if (i >= 3) {
                i = 2;
            }
            t->unkBA0 = D_006D8030[(u8)t->unkB9F & 3][(s8)((i + (random_number(1) & 1) + 1) % 3)];
            break;
        }
    } else {
        t->unkBA0 = 9;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_005B9B90(t);
    t->unkC36 = 1;
}

/* When the actor has a target, saves its state and picks a route action from a table, or sends it to action 1,
   substate 7. */
void func_005B9910(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    if (t->unk12 == 0 && t->unkBF8[(u8)t->unkC25][t->unkC26] <= 249) {
        func_005B97A0(t);
        return;
    }
    t->unkBA0 = 7;
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    t->act[3] = 0;
    t->act[2] = 0;
    func_005B9B90(t);
    t->unkC36 = 1;
}

/* Saves the actor's action and substate, enters a new action and substate and sets its control value (0x20 in
   action 10, 1 otherwise). */
void func_005B9AF0(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_005B9B90(t);
    if ((u8)act == 10) {
        t->unkC36 = 0x20;
    } else {
        t->unkC36 = 1;
    }
}

/* Puts the actor in action 1, step 0xD. */
void func_005BA600(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0xD;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Starts motion 0xB from frame 50 in action 4, otherwise motion 0. */
void reset_variant_f_base_motion_with_action4_special_case_candidate(Thing *t) {
    if (t->act[0] == 4) {
        func_0057CC60(t, 0xB, 50.0f, 0.0f);
    } else {
        func_0057CC60(t, 0, 0.0f, 0.0f);
        activate_actor_animation_track_banks(t);
    }
}

/* Picks the actor's target and checks its contact; returns 1 when either finds something. */
u8 refresh_variant_f_contact_and_priority_target_returning_boolean_candidate(Thing *t) {
    u8 a = Thing_PickTarget(t, 0xFA);
    u8 b = func_005BCD40(t);

    return a || b;
}

/* Puts the actor in action 1, step 7. */
void func_005BD6A0(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 7;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Puts the actor in action 1, step 0x12. */
void func_005DAA80(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0x12;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Puts the actor in action 1, step 8. */
void func_005DFD30(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 8;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Puts the actor in action 1, step 8. */
void func_005E4B40(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 8;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Runs func_005B0640 with 5 and the constant at gp-0x7E94 once the actor's animation event crosses `frame`. */
void func_005F6260(s32 frame, ActorD *a, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(a, 0, (f32)frame, speed)) {
        func_005B0640(a, 5, D_24925C);
    }
}

/* Puts the actor in action 1, step 0xF. */
void func_005FFBC0(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0xF;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Sets flag 0x1000 of the actor. */
void func_00601A00(ActorF2 *a) {
    a->unkBB8 |= 0x1000;
}

/* Sets flag 0x1000 of the actor and its byte at 0xBE8. */
void func_00601B90(ActorF2 *a) {
    a->unkBB8 |= 0x1000;
    ((ActorAltF2 *)a)->unkBE8 = 1;
}

/* Runs the handler for the actor's current phase. */
void func_006783D0(Thing *t) {
    jtbl_249DA8[t->act[2]](t);
}

/* Runs the handler for the actor's current phase. */
void func_00679160(Thing *t) {
    jtbl_249DC0[t->act[2]](t);
}

/* Moves the actor to its next sub-step and sets its timer at 0x10 to a second. */
void func_006794E0(ActorF2 *a) {
    a->act[2]++;
    a->unk10 = 60 / D_0024B1D0;
    a->unkC9E = 1;
}

/* Puts the actor in action 1, step 8. */
void func_006B18B0(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 8;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Sets the actor's flags, runs the handler of its current action and sends the action it chose (0xC54). */
void func_006B2E80(ActorF2 *a) {
    a->unk546 = 0x17;
    a->unkC54 = 0;
    a->unkCB0 |= 0x201;
    a->unk32 = 0xFF;
    a->unkCB0 |= 2;
    a->unkBBD = 1;
    D_0073E780[a->act[0]](a);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(a, (s8)a->unkC54);
}

/* Puts the actor, hidden and with a health of 1, in action 1; its timer runs out after one update. */
void func_006B2F00(ActorF2 *a) {
    a->act[0] = 1;
    a->visible = 0;
    a->unk540 = 1;
    a->unkC = 1;
    a->unk1D8 = D_0023A7F4[0];
}

/* Runs the handler for the actor's current substate. */
void func_006B2F30(Thing *t) {
    (&jtbl_24A19C)[t->act[1]](t);
}

/* While the room check passes and the action step is 0, counts down the wait; when it ends, picks a target slot: with
   one found it starts action 2, otherwise it waits again for 180 frames scaled by the frame rate. */
void func_006B2F50(ActorF2 *a) {
    if (func_006B37F0() & 0xFF) {
        switch (a->act[2]) {
        case 0:
            if (--a->unkC <= 0) {
                a->unkC43 = func_006B3580(a);
                if (a->unkC43 != 0xFF) {
                    a->act[0] = 2;
                    a->act[1] = 0;
                    a->act[2] = 0;
                    a->act[3] = 0;
                    a->unk12 = 1;
                    a->unkC54 = 0x37;
                    return;
                }
                a->unkC = 0xB4 / D_0023BF7C;
            }
            break;
        }
    }
}

/* Runs the handler for the actor's current substate. */
void func_006B3010(Thing *t) {
    (&jtbl_24A1A0)[t->act[1]](t);
}

/* Flags the actor's slot and runs the handler for its current substate. */
void func_006F18C0(Thing *t) {
    D_0071A075[t->set * 0x60] |= 0x10;
    jtbl_24A3E4[t->act[1]](t);
}

/* Sets flags 0x209 on the actor and its byte 0x32 to 0xFF, then runs the handler for its current substate. */
void func_006F1A10(Thing *t) {
    t->unkC94 |= 0x209;
    t->unk32 = 0xFF;
    jtbl_24A3E8[t->act[1]](t);
}

/* Remembers the actor's action and step, then picks its new step: 2 once event flag 0x55 is up, 0 within 70 units of a
   fixed point, else 1, and starts action 1. */
void func_006F1C10(ActorF2 *a) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    if (D_0048AD90[2] & 0x200000) {
        a->act[1] = 2;
    } else if (func_00615C30(D_0074E948, a->pos, 70.0f) != 0) {
        a->act[1] = 0;
    } else {
        a->act[1] = 1;
    }
    a->act[0] = 1;
    a->act[2] = 0;
    a->act[3] = 0;
    func_006F1D20(a);
    a->unkC54 = 1;
}

/* Saves the actor's action and step, starts the given ones with their timers (func_006F1D20) and sets its message
   number (0xC54) to 1. */
void func_006F1CB0(ActorF2 *a, u8 act, u8 step) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[0] = act;
    a->act[1] = step;
    a->act[2] = 0;
    a->act[3] = 0;
    func_006F1D20(a);
    a->unkC54 = 1;
}

/* Does nothing for this kind except read the target and action bytes. */
static void func_006F1D00(ActorF2 *a) {
    if (a->target != NULL) {
        /* match: the unused read of the action byte is what the original leaf compiles to; volatile keeps it */
        (void)*(volatile u8 *)&a->act[2];
    }
}

/* Clears the actor's two counters at 0xC and 0xE, then in action 1 sets 0xE from func_00603480 (step 0) or to 90 (step
   1) and runs func_006F1D00. */
void func_006F1D20(ActorF2 *a) {
    a->unkE = 0;
    a->unkC = 0;
    switch (a->act[0]) {
    case 1:
        switch (a->act[1]) {
        case 0:
            a->unkE = func_00603480(1, a->act[0]);
            break;
        case 1:
            a->unkE = 0x5A;
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
    func_006F1D00(a);
}

/* Sets the actor's flags unk54A to 1 and unkC94 to 0x209, then runs the handler for its current action. */
void func_006F1FE0(Thing *t) {
    t->unk54A = 1;
    t->unkC94 = 0x209;
    jtbl_0074E9E0[t->act[0]](t);
}

/* Calls func_005B1210 with the 0x10-byte entry of D_0074FEE0 that byte 4 of its task picks, then ends with
   func_005436F0. */
void func_006FDD90(ActorF2 *a) {
    s32 off = a->unk4 * 0x10;

    func_005B1210(D_0074FEE0 + off, *(s16 *)(D_0074FEEC + off), 0x27, 2.0f);
    func_005436F0(a);
}

/* Hides the actor. */
void func_0070AB70(ActorF2 *a) {
    a->visible = 0;
}
