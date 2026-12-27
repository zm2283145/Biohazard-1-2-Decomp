/* BOTH GAMES | game > not sorted yet > char_blend_two_motions.c */
/* Not sorted yet. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "item.h"
#include "effect.h"
#include "sprite2d.h"
#include "job.h"
#include "vu0.h"
#include "model.h"
#include "actor_step.h"

u16 random_number(s32 n);

typedef struct {
    s16 v[4];
} MotRefCopy;

typedef struct {
    s8 set;
    u8 pad1[7];
    s16 frame1;
    s16 frame0;
} MotInfoCopy;
void Char_UnpackMotionRef(DrawObjFull *o, MotInfoCopy *info, MotRefCopy *m);
void *Char_GetMotionSet(DrawObjFull *o, s8 set);
void initialize_actor_animation_channel_in_selected_node_bank_candidate(f32 z, DrawObjFull *o, void *set, s32 frame, s32 layer, s32 d);
void blend_actor_primary_and_secondary_channel_nodes_candidate(DrawObjFull *o, u16 layer, f32 w, f32 inv);

Obj250L *Effect_Spawn(void *m, f32 *ofs, s32 a, s32 id, s32 variant, s32 flags, void *update);

void Char_ApplyMotionRef(DrawObjFull *o, void *ref, f32 a, f32 b);

#ifdef VERSION_F2
void func_005A5000(DrawObjFull *o, void *ref, s32 a, f32 b, f32 c);
#endif

#ifdef VERSION_F2
Vec3 D_00719BA0[16] = {
    { 1.0f, -0.5f, 15.0f },
    { 2.0f, -0.3f, 14.0f },
    { -2.0f, -0.3f, 14.0f },
    { -1.0f, -0.5f, 15.0f },
    { 2.5f, 0.0f, 9.0f },
    { -2.5f, 0.0f, 9.0f },
    { 4.0f, 0.0f, 6.0f },
    { -4.0f, 0.0f, 6.0f },
    { 3.0f, 0.0f, 12.0f },
    { 2.0f, 0.0f, 10.0f },
    { 3.0f, 0.0f, 12.0f },
    { 2.0f, 0.0f, 14.0f },
    { 2.5f, -1.5f, 11.0f },
    { -2.5f, -1.3f, 10.0f },
    { 4.0f, -1.3f, 9.0f },
    { -4.0f, -1.5f, 10.0f },
};

s16 D_00719C60[16] = {
    0, 0, 0, 0, 0, 0, 15360, -15360, 0, 0, 0, 0, 0, 0, 15360, -15360,
};
#else
Vec3 D_006D7C60[12] = {
    { 1.0f, -0.5f, 15.0f },
    { 2.0f, -0.3f, 14.0f },
    { -2.0f, -0.3f, 14.0f },
    { -1.0f, -0.5f, 15.0f },
    { 2.5f, 0.0f, 9.0f },
    { -2.5f, 0.0f, 9.0f },
    { 4.0f, 0.0f, 6.0f },
    { -4.0f, 0.0f, 6.0f },
    { 3.0f, 0.0f, 12.0f },
    { 2.0f, 0.0f, 10.0f },
    { 3.0f, 0.0f, 12.0f },
    { 2.0f, 0.0f, 14.0f },
};

s16 D_006D7CF0[24] = {
    0, 0, 0, 0, 0, 0, 15360, -15360, 0, 0, 0, 0, 96, 199, 80, 144, 70, -1, 0, 0, 0, 0, 0, 0,
};
#endif

/* Applies motion ref1 on the primary channel, unpacks ref2 across the secondary channels, and blends both by w.
   File 2 applies ref1 with its own routine, passing 0xFF as well.
   Both games. */
void Char_BlendTwoMotions(DrawObjFull *o, void *ref1, void *ref2, f32 w) {
    MotInfoCopy info;
    void *set;
    f32 inv;

#ifdef VERSION_F2
    func_005A5000(o, ref1, 0xFF, 0.0f, 0.0f);   /* File 2's version takes one more argument */
#else
    Char_ApplyMotionRef(o, ref1, 0.0f, 0.0f);
#endif
    o->unk4E4[0] = 0;
    o->unk4E4[1] = 0;
    o->unk4E4[2] = 0;
    Char_UnpackMotionRef(o, &info, ref2);
    set = Char_GetMotionSet(o, info.set);
    if (set != NULL) {
        initialize_actor_animation_channel_in_selected_node_bank_candidate(0.0f, o, set, info.frame1, 1, 1);
        initialize_actor_animation_channel_in_selected_node_bank_candidate(0.0f, o, set, info.frame0, 0, 1);
        o->unk1F8 = w;
        inv = 1.0f - w;
        o->unk218 = w;
        blend_actor_primary_and_secondary_channel_nodes_candidate(o, 1, w, inv);
        blend_actor_primary_and_secondary_channel_nodes_candidate(o, 0, w, inv);
    }
}

#ifdef VERSION_F2
typedef struct {
    u8 bone;
    u8 first;
    u8 dur;
    u8 wait;
} BloodDripDefF2;
extern BloodDripDefF2 D_00719C80[];
extern Vec3 D_00719BA0[];
extern s16 D_00719C60[];

void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(Thing *o, u8 *counter) {
    s8 *cnt = (s8 *)counter;
    s32 kind;
    u32 bone;
    u16 idx;
    Obj250L *e;

    if (*cnt < 0) {
        switch (o->kind) {
        case 0:
            kind = 0;
            break;
        case 2:
            kind = 1;
            break;
        case 0x16:
            kind = 2;
            break;
        case 0x21:
            kind = 3;
            break;
        default:
            return;
        }
        bone = D_00719C80[kind].bone;
        idx = D_00719C80[kind].first + (random_number(1) & 3);
        e = Effect_Spawn(NULL, &D_00719BA0[idx].x, 0xFFFE, 0x69, 0, 0x1A593, Effect_RunStepByType);
        if (e != NULL) {
            u32 bones = (u32)((Slot1468 *)o->model)->blockTable;
            e->visible = 0;
            e->unk4 = idx;
            e->timer3 = D_00719C80[kind].dur;
            e->target = *(void **)(bones + bone * 4);
            *(Thing **)e->unk28 = o;
            e->unk5 = bone;
            e->unk92 = D_00719C60[e->unk4];
            e->owner = (DrawObjFull *)o;
        }
        *cnt = (random_number(1) % 85) + D_00719C80[kind].wait;
    } else {
        (*cnt)--;
    }
}
#else
/* Counts down a signed byte timer on enemy o and spawns blood-drip effect 0x69 on one of its bones when negative.
   File 1 only. */
void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(Thing *o, u8 *counter) {
    s8 *cnt = (s8 *)counter;
    s32 bone;
    u16 idx;
    s32 dur;
    Obj250L *e;

    if (*cnt < 0) {
        switch (o->kind) {
        case 0:
            bone = 0x11;
            idx = random_number(1) & 3;
            dur = 0x10;
            break;
        case 2:
            bone = 0x12;
            idx = (random_number(1) & 3) + 4;
            dur = bone;
            break;
        case 0x16:
            bone = 0x18;
            idx = (random_number(1) & 3) + 8;
            dur = 0xE;
            break;
        default:
            return;
        }
        e = Effect_Spawn(
            NULL, &D_006D7C60[idx].x, 0xFFFE, 0x69, 0, 0x1A593, Effect_RunStepByType);
        if (e != NULL) {
            u32 bones = (u32)((Slot1468 *)o->model)->blockTable;
            e->visible = 0;
            e->unk4 = idx;
            e->timer3 = dur;
            e->target = *(void **)(bones + bone * 4);
            *(Thing **)e->unk28 = o;
            e->unk5 = bone;
            e->unk92 = D_006D7CF0[e->unk4];
        }
        *cnt = (random_number(1) % 85) + 5;
    } else {
        (*cnt)--;
    }
}
#endif

#ifdef VERSION_F2
BloodDripDefF2 D_00719C80[4] = {
    { 0x11, 0, 0x10, 5 },
    { 0x12, 4, 0x12, 0x0F },
    { 0x18, 8, 0x0E, 0x19 },
    { 0x14, 0x0C, 0, 0x2B },
};
#endif
