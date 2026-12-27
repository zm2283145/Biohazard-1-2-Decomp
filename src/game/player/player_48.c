/* BOTH GAMES | game > player > player_48.c */
/* Player. */

#include "common.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "thing.h"
#include "ver.h"
#include "gamedecl.h"
#include "vu0.h"
#include "camera.h"

extern ItemSlot gRoomItems[];

s16 Char_GetHeldWeaponKind(void *o);
void Char_SaveStart(DrawObjFull *o);
s32 classify_ordered_resource_pair_deferred_action_and_reorder_id_bytes_candidate(DrawObjFull *o, u8 *first, u8 *second);
s8 Item_Combine(u8 a, u8 b);
s16 Item_GetCombineKind(u8 a, u8 b);
void remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *o, s32 id);

extern u8 D_0048CD00[];
extern u8 D_0048D990[];

void activate_actor_animation_track_banks(DrawObjFull *o);
#include "motion_layout_decls.h"
s32 configure_actor_animation_track_candidate(DrawObjFull *o, void *ms, s32 motion, u16 layer, f32 start, f32 blend);

/* The animation speed factor (1, or 0.5 when the actor's flag is set) and the blend length factor (1 or 2). */
f32 select_scripted_animation_tick_factor_one_or_half_from_b40(DrawObjFull *o);
f32 select_scripted_blend_duration_factor_one_or_two_from_b40(DrawObjFull *o);

/* The NPC cycle record at 0x10A4 of an NPC (npcs.c). */
typedef struct NpcCycle NpcCycle;

void Char_StepFaceMotions(void);
void tick_actor_saved_transform_restore_sequence_candidate(Npc *n);
void tick_actor_route_endpoint_and_room_transfer_sequence_candidate(Npc *n);
void poll_actor_command_transition_and_route_primary_state_candidate(Npc *n);
void tick_actor_related_record_retry_sequence_candidate(Npc *n, NpcCycle *c);

/* An actor as the motion dispatchers read it: its motion layers and the few members their conditions test. */
typedef struct {
    u8 pad0[0x2 - 0x0];
    u8 unk2;                    /* 0x2 */
    u8 pad3[0x8 - 0x3];
    u8 unk8;                    /* 0x8 */
    u8 pad9[0x92 - 0x9];
    s16 unk92;                  /* 0x92 */
    u8 pad94[0x148 - 0x94];
    u8 unk148;                  /* 0x148 */
    u8 pad149[0x1E4 - 0x149];
    ThingLayer layers[4];       /* 0x1E4 */
    u8 pad264[0x520 - 0x264];
    s16 unk520;                 /* 0x520 */
    u8 pad522[0x54F - 0x522];
    u8 unk54F;                  /* 0x54F */
    u8 pad550[CHR(0xCA8) - CHR(0x550)];
    u16 unkCA8;                 /* 0xCA8: the weapon in hand */
} MotionActor;
void Enemy_PlaySoundAtFrame(s32 frame, MotionActor *t, s32 sound, s32 range, f32 speed);

/* The slot update message: the slot, whether it is set, and how often it was set. */
typedef struct {
    s8 kind;
    s8 size;
    s8 pad2;
    s8 type;
    s8 slot;
    s8 set;
    s16 count;
    u8 tail[0x28];
} ClaimMsg;

extern u8 gClaimHolders[];
extern s16 gClaimTimes[];
extern s16 gClaimCounts[];
s32 is_session_submode_1_or_2(void);
void func_001AF000(s32 type, void *msg, s32 a, s32 b);

/* The table of an effect's parts: their ids and the parts themselves. */
typedef struct {
    s16 ids[16];
    void *parts[16];
} PartTable;
void func_00340310(s32 x, s32 y, s32 z, f32 *m);
void Effect_ReleaseParts(Obj250L *e);
s32 Effect_Free(Obj250L *p);
s8 Effect_PlaceChildPartFromTrack(Obj250L *e, struct PlacedPart *p, s32 id, s32 arg);
extern Thing *D_0023BE00;
extern Thing *gNpcList;
extern Thing *D_00386BA0[];

typedef struct {
    u8 pad0[0x22];
    u16 flags;
    u8 pad24[0x78 - 0x24];
} Actor78F;

typedef struct {
    u8 pad[CHR(0x1124)];
    Vec3 goal;
} GoalView;

extern Actor78F D_003614F0[];
extern Vec3 D_006FB840;

void Npc_WalkTo(Npc *n, f32 *pos);
f32 Char_GetDistance(void *a, void *b);
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Npc *n, u8 kind);
void advance_class64_script_phase(Npc *n);
void Npc_FindWantedTarget(Npc *n);

typedef struct {
    Vec3 v[5];
} Pos5;

extern Pos5 D_006FB800;

#ifndef VERSION_F2
Pos5 D_006FB800 = {
    {
        { 10190.0f, 0.0f, 14150.0f },
        { 10560.0f, 0.0f, 13930.0f },
        { 10710.0f, 0.0f, 13980.0f },
        { 10990.0f, 0.0f, 14042.0f },
        { 11310.0f, 0.0f, 14090.0f },
    },
};

Vec3 D_006FB840 = {
    11498.0f, 95.0f, 11264.0f,
};

Vec3 D_006FB850 = {
    11498.0f, 95.0f, 11264.0f,
};

Vec3 D_006FB860 = {
    11550.0f, 268.0f, 11105.0f,
};
#endif

#ifdef VERSION_F1
/* Combines two held items: a recipe that applies at once is done on the spot, anything else starts the combine action
   on the actor. Returns 1 when nothing further is waiting, 0 when the action started.
   File 1 only. */
s32 combine_items(DrawObjFull *o, u8 first, u8 second) {
    s32 kind;
    u8 pending;

    if (gRoomItems[first].active == 0) {
        return 1;
    }
    if (gRoomItems[second].active == 0) {
        return 1;
    }
    kind = Item_GetCombineKind(first, second) & 0xFF;
    switch (kind) {
    case 7:
    case 8:
    case 0x16:
    case 0x17:
        switch (Item_Combine(first, second)) {
        case 3:
            remove_actor_inventory_reference_and_detach_selected_instances_candidate(o, second);
            break;
        }
        o->weaponKind = Char_GetHeldWeaponKind(o);
        return 1;
    }
    pending = classify_ordered_resource_pair_deferred_action_and_reorder_id_bytes_candidate(o, &first, &second);
    switch (pending) {
    case 0:
    case 0xFF:
        return 1;
    }

    o->motionKind = 0x1C;
    o->act[0] = 1;
    o->act[1] = 0x40;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    o->unkCAA[0] = first;
    o->unkCAA[1] = second;
    o->act[3] = pending;
    return 0;
}

/* (empty)
   File 1 only. */
void func_0064A660(void) {
}

/* Calls Char_StepFaceMotions.
   File 1 only. */
void func_0064A6E0(void) {
    Char_StepFaceMotions();
}

/* Plays the sounds of the primary motions of the 67d440 actor family as their listed frames pass.
   File 1 only. */
void request_sound_crossings_for_primary_clip67d440_family_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x68:
        Enemy_PlaySoundAtFrame(0, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 8, 2, speed);
        break;
    case 0x69:
        Enemy_PlaySoundAtFrame(0x46, t, 8, 2, speed);
        break;
    case 0x96:
        Enemy_PlaySoundAtFrame(0xA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3A, t, 0, 2, speed);
        break;
    case 0x97:
        Enemy_PlaySoundAtFrame(0x14, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x36, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x50, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5C, t, 0, 2, speed);
        break;
    case 0x98:
    case 0x99:
        Enemy_PlaySoundAtFrame(8, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 0, 2, speed);
        break;
    case 0x9A:
        Enemy_PlaySoundAtFrame(0xA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 0, 2, speed);
        break;
    case 0x9B:
    case 0x9C:
        Enemy_PlaySoundAtFrame(6, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xC, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x18, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 2, speed);
        break;
    case 0x9E:
        Enemy_PlaySoundAtFrame(4, t, 2, 0, speed);
        break;
    case 0x9D:
    case 0x9F:
    case 0xA0:
    case 0xA1:
        Enemy_PlaySoundAtFrame(2, t, 3, 0, speed);
        break;
    case 0xA2:
    case 0xA5:
    case 0xA7:
    case 0xA9:
        Enemy_PlaySoundAtFrame(0, t, 0xE, 0, speed);
        break;
    case 0xA4:
        Enemy_PlaySoundAtFrame(0, t, 2, 0, speed);
        break;
    case 0xAB:
    case 0xAC:
    case 0xAD:
        Enemy_PlaySoundAtFrame(0x14, t, 2, 0, speed);
        break;
    case 0xAE:
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x30, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x42, t, 0, 2, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(0xA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x18, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x24, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3A, t, 0, 2, speed);
        break;
    case 0xC9:
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x24, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 0, 2, speed);
        break;
    case 0xFA:
        Enemy_PlaySoundAtFrame(6, t, 0xA, 0, speed);
        break;
    case 0xFC:
        Enemy_PlaySoundAtFrame(0x38, t, 2, 0, speed);
        break;
    case 0xFD:
        Enemy_PlaySoundAtFrame(0x28, t, 0xC, 0, speed);
        break;
    case 0x136:
    case 0x141:
        Enemy_PlaySoundAtFrame(4, t, 4, 0, speed);
        break;
    case 0x137:
        Enemy_PlaySoundAtFrame(0x1A, t, 2, 0, speed);
        break;
    case 0x138:
        Enemy_PlaySoundAtFrame(0x22, t, 4, 0, speed);
        break;
    case 0x139:
        Enemy_PlaySoundAtFrame(0x14, t, 2, 0, speed);
        break;
    case 0x13B:
        Enemy_PlaySoundAtFrame(0xA, t, 7, 0, speed);
        break;
    case 0x13C:
        Enemy_PlaySoundAtFrame(0x46, t, 7, 0, speed);
        break;
    case 0x192:
        Enemy_PlaySoundAtFrame(0x32, t, 0xC, 0, speed);
        break;
    case 0x196:
        Enemy_PlaySoundAtFrame(4, t, 0xA, 0, speed);
        break;
    case 0x1F6:
        Enemy_PlaySoundAtFrame(0x1E, t, 0xC, 0, speed);
        break;
    case 0x1FE:
        Enemy_PlaySoundAtFrame(0, t, 0xA, 0, speed);
        break;
    }
}

/* Claims or releases a player's timed slot and, in a running session, sends the new state to the other players.
   File 1 only. */
void claim_timed_slot(s32 slot, s32 set, s16 time, u8 owner) {
    ClaimMsg msg;
    u8 *claimed;
    u8 held;

    if (is_session_submode_1_or_2() == 1 && is_session_offline() == 0) {
        if (set != 0) {
            held = gClaimHolders[slot];
            if (held != 0xFF && held != gGamePlayerNo[0]) {
                gClaimTimes[slot] = 0;
            }
            gClaimTimes[slot] = time;
            gClaimCounts[slot]++;
        } else {
            gClaimTimes[slot] = time;
        }
        msg.slot = slot;
        msg.kind = 2;
        msg.size = 8;
        msg.type = 3;
        msg.set = set;
        msg.count = gClaimCounts[slot];
        func_001AF000(5, &msg, 1, 4);
        return;
    }
    if (set != 0) {
        claimed = &gClaimHolders[slot];
        held = *claimed;
        if (held != 0xFF && held != owner) {
            gClaimTimes[slot] = 0;
            return;
        }
        *claimed = owner;
        return;
    }
    gClaimHolders[slot] = 0xFF;
}

/* Tick of an effect that follows a matrix and carries parts: copies the followed matrix, applies the offset, restarts
   when asked and evaluates the parts' scalar tracks until its lifetime (counted down by two) runs out.
   File 1 only. */
void tick_follow_effect(Obj250L *e) {
    Mat44 m;
    PartTable *pt;
    s32 i;

    if (e->act[0] == 0) {
        e->act[0] = 1;
        e->visible = 1;
    }
    if (e->unk23C & 1) {
        e->mtxCopy = *(Mat44 *)e->target;
        if (e->unk23C & 8) {
            flmatInit((f32 *)&m);
            func_00340310(*(s16 *)e->unk90, e->unk92, *(s16 *)e->unk94, (f32 *)&m);
            flmatMul33_2((f32 *)&e->mtxCopy, (f32 *)&m);
        }
        flvecApplyMat33(e->ofs, (f32 *)&e->unkC0[0x18], (f32 *)&e->mtxCopy);
    }
    if (e->timer1 < 0 && (e->unk23C & 2)) {
        e->timer1 = e->unk240;
        e->timer2 = 0;
    }
    pt = (PartTable *)e->partIds;
    if (e->timer1 < 0) {
        if (!(e->unk23C & 4)) {
            Effect_ReleaseParts(e);
            Effect_Free(e);
        }
    } else {
        for (i = 0; i < e->nparts; i++) {
            s32 id = pt->ids[i];   /* match: an int local keeps the argument loads in the original's order */

            e->unkF4[i] = Effect_PlaceChildPartFromTrack(
                e, pt->parts[i], id, e->unk23E);
        }
        e->timer1 -= 2;
        e->timer2 += 2;
    }
}

/* The four angles of a part. */
typedef struct {
    s16 x, y, z, w;
} PartAngles;

/* The scale, translation and angles the scene track gives a part. */
typedef struct {
    Vec3 trans;
    Vec3 scale;
    PartAngles rot;
} PartSample;

/* The members of an effect's child part this places: its colour, two cleared words, position, angles, scale and the
   fade of each of its channels. */
typedef struct PlacedPart {
    u8 pad0[1];
    u8 row;             /* 0x01 */
    u16 block;          /* 0x02 */
    u8 pad4[0xC - 4];
    f32 color[3];       /* 0x0C */
    u8 pad18[0x1C - 0x18];
    s32 unk1C;          /* 0x1C */
    s32 unk20;          /* 0x20 */
    f32 pos[3];         /* 0x24 */
    PartAngles rot;     /* 0x30 */
    Vec3 scale;         /* 0x38 */
    u8 pad44[0x50 - 0x44];
    f32 fade[1];        /* 0x50: one for each channel */
} PlacedPart;

/* One channel of a part: where its keys are, how many and what it drives. */
typedef struct {
    s32 keys;           /* 0x0 */
    s16 count;          /* 0x4 */
    s16 type;           /* 0x6 */
} PartChannel;

/* The channels of a part (its count at 0x4). */
typedef struct {
    u8 pad0[4];
    u32 count;          /* 0x4 */
    s32 channel[1];     /* 0x8 */
} PartChannelList;

/* The effect's two scene tables (at 0x18 and 0x1C of its unk1F4). */
typedef struct {
    u8 pad0[0x18];
    u8 *a;              /* 0x18: the channel lists (0x808) and the list index of each part (0x1024) */
    u8 *b;              /* 0x1C: the channels (from 0x4) and their keys */
} PartTables;

void Effect_SampleTrackPose(Obj250L *e, PartSample *x, u16 group, s32 id);
void Effect_SampleTextureOffsets(Obj250L *e, PlacedPart *p, u16 group, s32 id);
f32 Key_Interpolate(void *keys, s32 frame, s32 n);
void Effect_PushPartTowardCamera(Obj250L *e, PlacedPart *p, f32 s);

/* Places a child part of an effect from the effect's track number id (counted from 1): its translation (turned by the
   matrix the effect follows), angles and scale, the fade of each of its type 11 channels and, with flag 0x200 of
   unk23C, its texture offsets; with flag 0x400 it is pushed toward the camera. Returns 1, or 0 when there is no
   part or no id.
   File 1 only. */
s8 Effect_PlaceChildPartFromTrack(Obj250L *e, struct PlacedPart *p, s32 id,
                                                                                s32 arg) {
    PartSample x;
    Vec3 out;
    PartTables *t;
    u32 i;
    u8 *a;
    u8 *b;
    s32 off;

    if (id != 0 && p != NULL) {
        x.trans.x = x.trans.y = x.trans.z = 0.0f;
        x.scale.x = x.scale.y = x.scale.z = 1.0f;
        x.rot.x = x.rot.y = x.rot.z = 0;
        Effect_SampleTrackPose(e, &x, e->unk206, id - 1);
        t = e->unk1F4;
        i = 0;
        a = t->a;
        b = t->b;
        off = ((s16 (*)[16])(a + 0x1024))[p->block][p->row] * 0x98;
        for (; i < ((PartChannelList *)(off + *(s32 *)(a + 0x808)))->count; i++) {
            PartChannelList *l = (PartChannelList *)(off + *(s32 *)(a + 0x808));
            PartChannel *c;
            void *keys;

            c = (PartChannel *)(b + *(s32 *)(b + 4));
            c += l->channel[i];
            keys = b + c->keys;
            switch (c->type) { /* match: a switch, so the other types branch back to the loop's test */
            case 11:
                p->fade[i] = 1.0f - Key_Interpolate(keys, e->timer2, c->count) / 16.0f;
                break;
            }
        }
        if (e->unk23C & 0x200) {
            Effect_SampleTextureOffsets(e, p, e->unk206, id - 1);
        } else {
            p->unk20 = 0;
            p->unk1C = 0;
        }
        if (e->mtx != NULL) {
            flvecApplyMat33((f32 *)&out, (f32 *)&x.trans, (f32 *)e->mtx);
        } else {
            out = x.trans;
        }
        p->pos[0] = e->ofs[0] + out.x;
        p->pos[1] = e->ofs[1] + out.y;
        p->pos[2] = e->ofs[2] + out.z;
        p->rot = x.rot;
        p->scale = x.scale;
        p->color[0] = p->color[1] = p->color[2] = 1.0f;
        if (e->unk23C & 0x400) {
            p->pos[0] += e->mtxCopy.m[3][0];
            p->pos[1] += e->mtxCopy.m[3][1];
            p->pos[2] += e->mtxCopy.m[3][2];
            Effect_PushPartTowardCamera(e, p, e->timer3);
            p->pos[0] -= e->mtxCopy.m[3][0];
            p->pos[1] -= e->mtxCopy.m[3][1];
            p->pos[2] -= e->mtxCopy.m[3][2];
        }
        return 1;
    }
    return 0;
}

/* Tick of an effect that faces the camera: its offset is turned by a basis built from the camera's view direction and
   up vector and placed at the camera, and its parts' scalar tracks are evaluated until its lifetime (counted down by
   two) runs out. A twin of tick_follow_effect.
   File 1 only. */
void Effect_TickFacingCamera(Obj250L *e) {
    Mat44 m;
    Vec3 dir;
    PartTable *pt;
    s32 i;

    flmatInit(&m);
    if (e->act[0] == 0) {
        e->act[0] = 1;
        e->visible = 1;
        e->mtxCopy = m;
        e->mtx = NULL;
        e->pos = *(Vec3 *)e->ofs;
    }
    dir.x = -(gCamera.target.x - gCamera.pos.x);
    dir.y = -(gCamera.target.y - gCamera.pos.y);
    dir.z = -(gCamera.target.z - gCamera.pos.z);
    Mat_MakeBasisZAxisZY(&m, &dir, &gCamera.up);
    flvecApplyMat33(e->ofs, (f32 *)&e->pos, (f32 *)&m);
    e->mtxCopy = m;
    e->mtx = &e->mtxCopy;
    e->ofs[0] += gCamera.pos.x;
    e->ofs[1] += gCamera.pos.y;
    e->ofs[2] += gCamera.pos.z;
    pt = (PartTable *)e->partIds;
    if (e->timer1 < 0) {
        if (!(e->unk23C & 4)) {
            Effect_ReleaseParts(e);
            Effect_Free(e);
        }
    } else {
        for (i = 0; i < e->nparts; i++) {
            s32 id = pt->ids[i];   /* match: as in tick_follow_effect */

            e->unkF4[i] = Effect_PlaceChildPartFromTrack(
                e, pt->parts[i], id, 0);
        }
        e->timer1 -= 2;
        e->timer2 += 2;
    }
}

/* Takes one thing out of the room's thing list, queues it in D_00386BA0 (up to 10) and clears its 0x1170 bytes,
   keeping its kind. Returns 0 when the queue is full.
   File 1 only. */
s32 func_006511E0(Thing *t) {
    u8 kind;

    if (D_0023BDFC == 0xA) {
        return 0;
    }
    kind = t->kind;
    D_00386BA0[D_0023BDFC] = t;
    D_0023BDFC++;
    if (gNpcList == t) {
        if (t->next == NULL) {
            D_0023BE00 = NULL;
            gNpcList = NULL;
        } else {
            t->next->prev = NULL;
            gNpcList = t->next;
        }
        memset(t, 0, NPC_SIZE);
        t->kind = kind;
        return 1;
    } else if (D_0023BE00 == t) {
        if (t->prev == NULL) {
            D_0023BE00 = NULL;
            gNpcList = NULL;
        } else {
            t->prev->next = NULL;
            D_0023BE00 = t->prev;
        }
        memset(t, 0, NPC_SIZE);
        t->kind = kind;
        return 1;
    } else {
        t->prev->next = t->next;
        t->next->prev = t->prev;
        memset(t, 0, NPC_SIZE);
        t->kind = kind;
        return 1;
    }
}

/* Marks the actor's record (D_003614F0) with flags 9, clears the action bytes and the held state, and selects the
   script start from the byte-0x1040 word: 0x28 for 9, 0x14 for 6, 0 otherwise.
   File 1 only. */
void initialize_command_state_one(Npc *n) {
    Actor78F *a;

    a = &D_003614F0[n->slot];
    a->flags |= 9;
    n->scriptStep[3] = 0;
    n->scriptStep[2] = 0;
    n->scriptStep[1] = 0;
    n->scriptStep[0] = 0;
    n->act[0] = 0;
    n->act[1] = 0;
    n->act[2] = 0;
    n->act[3] = 0;
    n->wayStep[0] = 0;
    n->way = 0;
    n->state = 1;
    if (!(n->status & 0x80000)) {
        if (n->way != 0) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->wayStep[0] = 0;
        }
        n->way = 0;
        n->visible = 1;
    }
    switch (n->unk1040[0]) {
    case 3:
    default:
        n->phase = 0;
        break;
    case 6:
        n->phase = 0x14;
        break;
    case 9:
        n->phase = 0x28;
        break;
    }
}

/* Sets the NPC's command state to 2, shows it and runs its related record retry sequence.
   File 1 only. */
void enter_command_state_two(Npc *n) {
    n->state = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + CHR(0x10A4)));
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments.
   File 1 only. */
void tail_enter_command_625930_without(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* Calls tick_actor_route_endpoint_and_room_transfer_sequence_candidate with its arguments.
   File 1 only. */
void tail_enter_command_625c50_from_6bda50(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments.
   File 1 only. */
void tail_enter_command_625670_from_6bda50(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Runs the NPC's related record retry sequence.
   File 1 only. */
void tail_route_actor_motion_10a4_from_6bda50(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + CHR(0x10A4)));
}

/* (empty)
   File 1 only. */
void actor_6bda50_command_state_four_noop(Npc *n) {
}

/* Moves an NPC's script on one phase and clears its sub-phase state.
   File 1 only. */
void advance_class64_script_phase(Npc *n) {
    n->scriptStep[0] = 0;
    n->phase++;
    n->scriptStep[2] = 0;
    n->scriptStep[3] = 0;
}

/* Puts the actor in action 2, mode 9 and, when its partner is within 300 units, tells the others and moves the
   script on.
   File 1 only. */
void select_motion_nine(Npc *n) {
    DrawObjFull *p;

    switch (n->scriptStep[2]) {
    case 0:
        if (n->way != 9) {
            n->act[0] = 2;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->wayStep[0] = 0;
        }
        n->visible = 1;
        n->way = 9;
        n->findKind = 8;
        n->scriptStep[2]++;
    case 1:
        Npc_FindWantedTarget(n);
        p = n->found;
        if (p != NULL && !(300.0f <= Char_GetDistance(n, p->pos))) {
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 1);
            advance_class64_script_phase(n);
        }
        break;
    }
}

/* Walks to one of five fixed script positions chosen by idx; when within 100 units, publishes the
   transition message and advances the class 64 script phase.
   File 1 only. */
void steer_motion_seven(Npc *n, s32 idx) {
    Pos5 p = D_006FB800;
    GoalView *g = (GoalView *)n;
    f32 d;
    f32 y;
    f32 z;

    g->goal.x = p.v[idx].x;
    g->goal.y = p.v[idx].y;
    g->goal.z = p.v[idx].z;
    Npc_WalkTo(n, (f32 *)&p.v[idx]);
    if (!(n->status & 0x80000)) {
        if (n->way != 7) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->wayStep[0] = 0;
        }
        n->way = 7;
        n->visible = 1;
    }
    /* match: the guard is written `100.0f > distance` (c.le.s with the constant first, branch over the calls);
       `distance < 100.0f` makes c.lt.s/bc1f. */
    if (100.0f > Char_GetDistance(n, &g->goal)) {
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 1);
        advance_class64_script_phase(n);
        return;
    }
}

/* Walks to the fixed script position (D_006FB840); within 100 units it publishes the transition message and advances
   the class 64 script phase.
   File 1 only. */
void steer_motion_two(Npc *n) {
    Vec3 p = D_006FB840;
    GoalView *g = (GoalView *)n;
    f32 d;
    f32 y;
    f32 z;

    n->visible |= 1;
    g->goal.x = p.x;
    g->goal.y = p.y;
    g->goal.z = p.z;
    Npc_WalkTo(n, (f32 *)&p);
    if (!(n->status & 0x80000)) {
        if (n->way != 2) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->wayStep[0] = 0;
        }
        n->way = 2;
        n->visible = 1;
    }
    if (100.0f > Char_GetDistance(n, &g->goal)) {
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 1);
        advance_class64_script_phase(n);
        return;
    }
}

extern Vec3 D_006FB850;
extern Vec3 D_006FB860;

/* Walks to the fixed script position (D_006FB850) while more than 50 units away. Once there it starts way 0xE (in
   action 2), stores the second position (D_006FB860) as its walk goal, and publishes the transition message when
   the script kind is clear.
   File 1 only. */
void recompute_near_fixed_position_motion_e_state_and_stage_second_point_candidate(Npc *n) {
    Vec3 p = D_006FB850;
    Vec3 q = D_006FB860;
    GoalView *g = (GoalView *)n;
    f32 d;
    f32 y;
    f32 z;

    g->goal.x = p.x;
    g->goal.y = y = p.y;
    g->goal.z = z = p.z;
    d = Char_GetDistance(n, &g->goal);
    n->scriptStep[2] = 0;
    if (!(50.0f <= d)) {
        n->scriptStep[2] = 1;
    }
    switch (n->scriptStep[2]) {
    case 0:
        if (!(n->status & 0x80000)) {
            if (n->way != 2) {
                n->act[0] = 0;
                n->act[1] = 0;
                n->act[2] = 0;
                n->act[3] = 0;
                n->wayStep[0] = 0;
            }
            n->way = 2;
            n->visible = 1;
        }
        g->goal.x = p.x;
        g->goal.y = y;
        g->goal.z = z;
        Npc_WalkTo(n, (f32 *)&g->goal);
        break;
    case 1:
        n->scriptStep[2]++;
        n->scriptKind = 1;
        if (n->way != 0xE) {
            n->act[0] = 2;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->wayStep[0] = 0;
        }
        n->visible = 1;
        n->way = 0xE;
        if (n->way != 0xE) {
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 1);
        }
    case 2:
        *(Vec3 *)n->walkGoal = q;
        if (n->scriptKind == 0) {
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 1);
        }
        break;
    }
}
/* Returns 0.
   File 1 only. */
s32 return_zero_o2_terminal_adapter(void) {
    return 0;
}
#endif

extern u8 D_0023B3E8[8];
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s32 id, f32 start, f32 blend);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
void or_primary_animation_track_flags_82(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void set_resource_instance_high_flag(u8 a, s32 b);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

/* The last entry of the player's scripted action table: walks to the door spot (standPos, standHeading), plays motion
   D_0023B3E8 with the top flag of the item in hand's object set, then clears the flag and stands (motion 0x2050,
   action 1). A motion change from outside also sends it back to standing.
   File 2 keeps the start spot 0x10 further on, and blends the item motion in from 16 frames back for character
   type 2 and 8 for the others.
   Both games. */
void Char_UseHandItemAtDoorSpot(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x43;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        FIELD(o, f32, CHR(VER(0xC34, 0xC44))) = o->standPos[0];
        FIELD(o, f32, CHR(VER(0xC3C, 0xC4C))) = o->standPos[2];
        FIELD(o, f32, CHR(VER(0xC38, 0xC48))) = o->pos[1];
        FIELD(o, s16, CHR(VER(0xC4C, 0xC5C))) = o->standHeading;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        o->motionKind = 0x43;
        o->motionSpeed = 1.0f;
        or_primary_animation_track_flags_82(o);
#ifdef VERSION_F2
        /* File 2 blends in from 16 frames back for character type 2 (byte 0xBB2), 8 for the others */
        Char_StartMotionRef(o, 0.0f, *((u8 *)o + 0xBB2) == 2 ? -16.0f : -8.0f, D_0023B3E8);
#else
        Char_StartMotionRef(o, 0.0f, 20.0f, D_0023B3E8);
#endif
        set_resource_instance_high_flag(o->handItem, 0);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->act[2]++;
        }
        break;
    case 3:
        set_resource_instance_high_flag(o->handItem, 1);
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}
