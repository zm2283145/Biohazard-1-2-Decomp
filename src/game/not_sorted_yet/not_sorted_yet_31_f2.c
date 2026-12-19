// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > not sorted yet > not_sorted_yet_31_f2.c */
/* File 2 code that has no folder of its own yet. It holds effect updates and starters, the motion-event functions of
 * the characters' motion sets 3, 4, 5, 6 and 8 (dispatch_ce_three... to dispatch_ce_eight..., called from
 * dispatch_actor_ce_effect for motion set 3 to 8), the NPC's walking way 1 (Npc_WayWalkTo), the door zone's touch
 * (DoorZone_TouchPrompt), the sweep of a contact point against the actors and the room and the room's difficulty cell
 * fill. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"
#include "options.h"
#include "game.h"
#include "enemy.h"
#include "gamedecl.h"
#include "model.h"
#include "vu0.h"

/* The effect's child records: their ids, then their parts. */
typedef struct {
    s16 id[16];         /* 0x114 */
    void *part[16];     /* 0x134 */
} PartList;

typedef struct {
    s8 active;          /* 0x000 */
    s8 visible;         /* 0x001 */
    u8 pad2[6];
    u8 state;           /* 0x008 */
    u8 pad9[3];
    s16 timer;          /* 0x00C */
    u8 padE[0x38 - 0xE];
    f32 pos[3];         /* 0x038 */
    f32 base[3];        /* 0x044 */
    u8 pad50[0x90 - 0x50];
    s16 rot[3];         /* 0x090 */
    u8 pad96[2];
    s16 rotVel[3];      /* 0x098 */
    u8 pad9E[0xC0 - 0x9E];
    f32 vel[3];         /* 0x0C0 */
    f32 acc[3];         /* 0x0CC */
    f32 off[3];         /* 0x0D8 */
    u8 padE4[0xF0 - 0xE4];
    f32 fade;           /* 0x0F0 */
    u8 padF4[0x214 - 0xF4];
    f32 opacity;        /* 0x214 */
    u8 pad218[0x234 - 0x218];
    s32 spin;           /* 0x234 */
} SpinFx;

typedef struct {
    u8 pad0[8];
    u8 state;           /* 0x008 */
    u8 pad9[0x24 - 9];
    Thing *target;      /* 0x024 */
    void *owner;        /* 0x028 */
    u8 pad2C[0x38 - 0x2C];
    f32 pos[3];         /* 0x038 */
    u8 pad44[0x50 - 0x44];
    f32 mtx[16];        /* 0x050 */
    s16 rot[3];         /* 0x090 */
    u8 pad96[0xC0 - 0x96];
    f32 vel[3];         /* 0x0C0 */
    f32 acc[3];         /* 0x0CC */
    u8 padD8[0x115 - 0xD8];
    u8 flags;           /* 0x115 */
    u8 pad116[0x170 - 0x116];
    f32 floor;          /* 0x170 */
} PoseFx;

extern f32 D_00239D5C;
extern f32 D_00239CCC;
extern f32 D_00476E08[];
s32 Effect_Free(Obj250L *p);
void Effect_ReleaseParts(Obj250L *e);
s32 Effect_SamplePartPose(Obj250L *e, void *part, s32 id);
void Effect_PushPartTowardCamera(f32 dist, Obj250L *e, void *part);
s32 query_grid_b_first_list_with_triangle_segment_hit_candidate(f32 *prev, f32 *cur, f32 *a, f32 *b, s32 c, s32 d,
    u8 *kind);
Obj250L *Effect_SpawnStandard(Mat44 *m, f32 *ofs, s32 mask, s16 id,
    s32 variant, s32 flags);
void request_actor_bank_twelve_sound_at_explicit_position_when_actor_tags_present(Thing *t, s32 a, f32 *pos);
Obj250L *Effect_SpawnSurfaceEffect(Thing *t, s32 kind, f32 *pos);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void build_render_work_matrix_from_short_angles_and_position_candidate(SpinFx *e);
void Geom_PitchAndHeadingTo(s16 *angle, f32 *from, f32 *to);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 id, u8 flag);
void func_00548520(void *owner, void *fx, s32 a, s32 b, s32 c);
void Shot_Create();
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void request_spatial_actor_sound_bank12(void *owner, s32 a, s32 b);
void add_rotated_local_velocity_to_pose_work_xyz(Obj250L *t);
void clear_pose_work_active_and_render_flags_then_return_pool_record(void *w);

/* match: IdU32 is an identity inline; it makes the model pointer load after the node shift.
   File 2 only. */
static inline u32 IdU32(u32 v) {
    return v;
}

/* A thing in the room's pool: 0xDB0 bytes, 4 more than Thing has for File 2. */
typedef struct {
    s8 active;          /* 0x000 */
    u8 pad1[2];
    u8 kind;            /* 0x003 */
    u8 pad4[8];
    s16 delay;          /* 0x00C */
    u8 padE[0xDB0 - 0xE];
} DelaySlot;

typedef struct {
    u8 pad0[8];
    u16 fill;           /* 0x08 */
    u8 pad0A[0x20 - 0x0A];
} FillRow;

extern struct {
    u8 pad0[0x2F00];
    u16 cell[0x80][0x20];   /* 0x2F00 */
} D_00470090;
extern FillRow D_007253B0[];
typedef struct {
    s8 active;          /* 0x000 */
    s8 visible;         /* 0x001 */
    u8 pad2[6];
    u8 state;           /* 0x008 */
    u8 pad9[3];
    s16 index;          /* 0x00C */
    s16 wait;           /* 0x00E */
    u8 pad10[0x115 - 0x10];
    u8 flags;           /* 0x115 */
} FlagFx;
extern DelaySlot gEnemyPool[];
extern u32 gEventFlags[];        /* the event flags */
extern u8 gFrameStep;
extern u32 D_00718200[];
void EvFlag_PutAsOurs(s32 id, s32 on);

void MotEvent_Attack(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);
void create_class_two_actor_callback(s32 frame, DrawObjFull *o, f32 speed);
void emit_actor_1b8c70_event_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);
void Actor_SoundAtFrame(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);
void func_0056AC10(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);

typedef struct {
    void *anim;
    u8 *unk4;           /* 0x04: the root bone */
    u8 unk8[0x54 - 8];
    u8 *unk54;          /* 0x54: the head bone */
    u8 unk58[8];
    u8 *unk60;
    u8 unk64[4];
    u8 *unk68;
} ModelBones;
typedef struct {
    u8 unk0[8];
    f32 scale;          /* 0x08 */
    u8 unkC[8];
} NpcModelScale;
extern NpcModelScale gNpcModelTable[];
extern f32 D_00239E8C;
extern f32 D_00239E90;
u8 Char_GetStepToward(DrawObjFull *o, f32 *to, s16 tol);
f32 Char_GetFloorDistance(DrawObjFull *o, f32 *to);
void Char_TurnToward(DrawObjFull *o, s32 a);
void Char_RunKindStep(DrawObjFull *o);
s16 func_00346C50(f32 *from, f32 *to);

typedef struct {
    u8 pad0[0x40];
    s32 id;             /* 0x40: the door's switch */
    s32 room2;          /* 0x44: the room on the other side */
    s32 id2;            /* 0x48: its switch there */
    s32 model;          /* 0x4C */
    u8 pad50[8];
    s32 dir;            /* 0x58 */
    u8 pad5C[0x6A - 0x5C];
    u16 callArg;        /* 0x6A */
    u8 pad6C[0x73 - 0x6C];
    s8 call;            /* 0x73 */
} DoorEntry;

typedef struct {
    u8 pad0[0x34];
    DrawObjFull *who;   /* 0x34 */
    u8 pad38[0x40 - 0x38];
    DoorEntry *door;    /* 0x40 */
    u8 pad44[0x54 - 0x44];
    s32 type;           /* 0x54 */
} DoorTouch;

s32 is_locally_controlled_actor(DrawObjFull *o);
void set_missing_session_flag(s32 a, s32 b);

typedef struct {
    u8 pad0[0x34];
    DrawObjFull *who;   /* 0x34 */
    u8 pad38[0x44 - 0x38];
    u8 id;              /* 0x44 */
    u8 value;           /* 0x45 */
} Touch;

typedef struct {
    u8 pad0[0xC84];
    u8 unkC84;          /* 0xC84 */
    u8 unkC85;          /* 0xC85 */
    u8 unkC86;          /* 0xC86 */
    u8 padC87[0xCC0 - 0xC87];
    u8 unkCC0;          /* 0xCC0 */
} TouchedView;

s8 func_0068ABA0(u8 id, f32 *pos, u8 kind);

typedef struct {
    u8 unk0[0x14];
    u8 *info;           /* 0x14: byte 0x16 is a mask of the contact kinds that do nothing */
    u8 unk18;
    u8 flags;           /* 0x19: 0x50 */
    u8 unk1A;
    u8 hit;             /* 0x1B: 0 none, 1 actor grid, 2 scene grid */
    f32 hitPos[3];      /* 0x1C */
    u8 unk28;           /* 0x28: counts the frames with a hit */
    u8 unk29[2];
    u8 hasLast;         /* 0x2B */
    u8 unk2C[4];
    f32 last[3];        /* 0x30: where the point was last time */
} ContactRec;

typedef struct {
    f32 v[3];           /* 0x00 */
    u16 radius;         /* 0x0C */
    u16 bone;           /* 0x0E: 0xFFFF the actor's own */
} SweepPoint;

typedef struct {
    u8 unk0[4];
    SweepPoint *pt;     /* 0x04 */
} SweepRef;
s32 func_0054A860(f32 r, ContactRec *rec, f32 *prev, f32 *cur);
s32 query_grid_a_radius_contact_with_fixed_two_by_two_neighborhood_candidate(f32 r, f32 *prev, f32 *cur, f32 *hit,
    f32 *nrm, u32 mask, s32 b, u32 *flags);
void Eff_SpawnPlayerHitByFloor(ContactRec *rec, f32 *a, f32 *b, f32 *c,
    s32 kind);

extern u8 D_004747C1[];
extern s16 D_004776E0[][32];

/* File 2 only. */
static inline s32 IdS32(s32 v) {
    return v;
}

/* File 2 only. */
static inline f32 IdF32(f32 v) {
    return v;
}

/* Plays the effect's start sound once, then casts a short segment downward. On the first hit it marks the effect as
   landed and starts a splash effect there.
   File 2 only. */
void Effect_StartSplashOnFloorHit(Obj250L *e, f32 *pos) {
    s32 kind;
    Thing *actor = *(Thing **)e->unk28;
    Vec3 trans;
    Vec3 normal;
    Vec3 to;
    Vec3 from;
    Vec3 hit;

    if (e->timer2 == 0 && e->timer3 != 0) {
        request_actor_bank_twelve_sound_at_explicit_position_when_actor_tags_present(actor, e->timer3, pos);
    }
    if (e->act[3] == 0) {
        flmatGetTrans(&trans.x, (f32 *)&e->mtxCopy);
        to = *(Vec3 *)pos;
        from = *(Vec3 *)pos;
        to.y -= 30.0f;
        if (query_grid_b_first_list_with_triangle_segment_hit_candidate(&from.x, &to.x, &trans.x, &normal.x, 0, 0, (u8 *)&kind) != 0) {
            e->act[3] = 1;
            hit.x = pos[0];
            hit.y = 3.0f + trans.y;
            hit.z = pos[2];
            Effect_SpawnStandard(NULL, &hit.x, 0xFFFF, 0x6A, 0, 0x1A193);
            e->act[2] = 1;
        }
    }
}

/* Moves a spinning particle: its rotation, its offset (turned by the spin angle) around the base position, the offset's
   speed and its acceleration; once its delay has run out it fades out and ends.
   File 2 only. */
void Effect_UpdateSpinParticle(SpinFx *e) {
    f32 m[16];
    f32 rotated[3];
    s32 left;

    e->rot[0] += e->rotVel[0];
    e->rot[1] += e->rotVel[1];
    e->rot[2] += e->rotVel[2];
    flmatInit(m);
    func_00340310(0, e->spin, 0, m);
    flvecApplyMat33(rotated, e->off, m);
    e->pos[0] = e->base[0] + rotated[0];
    e->pos[1] = e->base[1] + rotated[1];
    e->pos[2] = e->base[2] + rotated[2];
    e->off[0] += e->vel[0];
    e->off[1] += e->vel[1];
    e->off[2] += e->vel[2];
    e->vel[0] += e->acc[0];
    e->vel[1] += e->acc[1];
    e->vel[2] += e->acc[2];
    build_render_work_matrix_from_short_angles_and_position_candidate(e);
    left = e->timer - 1;
    e->timer = left;
    if ((s16)left < 0) {
        e->opacity -= e->fade;
        if (e->opacity < 0.0f) {
            e->opacity = 0.0f;
            e->state = 2;
            e->visible = 0;
        }
    }
}

/* Updates an effect that has several parts: the first frame takes the owner's value; each frame it samples every
   part, pushes the ones that were sampled toward the camera, and frees the effect when its lifetime runs out.
   File 2 only. */
void update_camera_adjusted_effect(Obj250L *e) {
    PartList *list;
    s32 i;

    switch (e->act[0]) {
    case 0:
        e->act[0]++;
        e->visible = 1;
        e->flags |= 0x8000;
        e->unk1F8 = *(s32 *)((u8 *)e->unk1F4 + 0x18);
        e->pos.x = e->ofs[0];
        e->pos.y = e->ofs[1];
        e->pos.z = e->ofs[2];
        /* fall through */
    case 1:
        e->timer1 -= 2;
        list = (PartList *)e->partIds;
        if (e->timer1 < 0) {
            if (e->flags & 0x2000) {
                Effect_ReleaseParts(e);
            }
            Effect_Free(e);
            return;
        }
        for (i = 0; i < e->nparts; i++) {
            void *part = list->part[i];
            u8 sampled = Effect_SamplePartPose(e, part, list->id[i]);

            e->unkF4[i] = sampled;
            if (sampled != 0) {
                Effect_PushPartTowardCamera(15.0f, e, part);
            }
        }
        e->timer2 += 2;
        break;
    case 2:
        break;
    }
}

/* Keeps the enemy from being hit and counts its timer down. When the timer has passed zero it raises event flag
   0x2C as ours, unless that flag is up already.
   File 2 only. */
void Enemy_RaiseEventFlagWhenTimeUp(Thing *t) {
    s32 left;

    t->noHitTimer = 0xFF;
    left = t->timer2;
    left--;
    t->timer2 = left;
    if ((s16)left < 0 && !(gEventFlags[1] & 0x1000)) {
        EvFlag_PutAsOurs(0x2C, 1);
    }
}

/* Resets the delay of every active enemy of type 0xB or 0xE in the room's pool to one second.
   File 2 only. */
void Enemy_ResetKindBAndEDelays(void) {
    s32 i;
    DelaySlot *t = gEnemyPool;

    for (i = 0; i < 50; i++, t++) {
        if (t->active != 0 && (t->kind == 0xB || t->kind == 0xE)) {
            t->delay = 60 / gFrameStep;
        }
    }
}

/* An effect that is thrown in an arc toward the chosen target. Once it reaches the floor it plays a sound, makes
   four shots and ends.
   File 2 only. */
void launch_pose_arc_toward_selected_actor_then_emit_four_landing_children(PoseFx *e) {
    u8 kind;
    s16 angle[4];
    f32 m[16];
    s16 i;

    flmatInit(m);
    switch (e->state) {
    case 0:
        e->state++;
        e->vel[0] = 0;
        e->vel[1] = 15.0f;
        e->vel[2] = -9.0f;
        e->acc[0] = 0;
        e->acc[1] = D_00239D5C;
        e->acc[2] = D_00239CCC;
        Geom_PitchAndHeadingTo(angle, D_00476E08, e->pos);
        e->rot[1] = angle[1];
        e->rot[0] = 0;
        e->rot[2] = 0;
        attach_contact_descriptor_from_three_banks_to_owner_packet((Thing *)e, 0x1B, 1);
        func_00548520(e->owner, e, 0, 0, 0);
        func_00548520(e->owner, e, 1, 0, 0);
        break;
    case 1:
        add_rotated_local_velocity_to_pose_work_xyz((Obj250L *)e);
        e->vel[1] += e->acc[1];
        e->vel[2] += e->acc[2];
        if (e->vel[2] > 0.0f) {
            e->vel[2] = 0.0f;
            e->acc[2] = 0.0f;
        }
        e->floor = Coll_GetFloorHeight(e->pos, &kind, 0xFF);
        if (e->pos[1] <= e->floor) {
            e->state++;
            e->pos[1] = e->floor;
            request_spatial_actor_sound_bank12(e->owner, 7, 0);
            for (i = 0; i < 4; i++) {
                Shot_Create(e->target, e->mtx, e->pos, e->rot, 3, (u8)i);
            }
            e->flags |= 1;
            clear_pose_work_active_and_render_flags_then_return_pool_record(e);
        }
        break;
    }
}

/* A task that waits a number of frames and then ends as soon as its event flag is set.
   File 2 only. */
void func_005542A0(FlagFx *e) {
    switch (e->state) {
    case 0:
        e->state++;
        e->visible = 1;
        break;
    default:
        break;
    }
    if (e->wait != 0) {
        e->wait--;
        return;
    }
    if (((u32 *)D_0048AC10.unk0)[e->index >> 5] & (1 << (e->index & 0x1F))) {
        e->flags |= 1;
        clear_pose_work_active_and_render_flags_then_return_pool_record(e);
    }
}

/* Tells whether an enemy type may appear: its bit is set in the allowed table. In the three showdown scenarios only
   types 0x29 and 0x2B count.
   File 2 only. */
s32 Enemy_IsTypeAllowed(s32 id) {
    if (gOptions.scenario >= 0x15 && gOptions.scenario < 0x18) {
        if (id == 0x29 || id == 0x2B) {
            return 1;
        }
        return 0;
    }
    return ((1 << (id & 0x1F)) & D_00718200[id >> 5]) != 0;
}

/* Plays the sounds, footsteps, attacks and effects for the characters whose motion set is 3, as the frames of each
   motion pass: motions 0x65 to 0x68, 0x12C to 0x135, 0x172 and 0x174, and the footsteps of some second-layer
   motions.
   File 2 only. */
void dispatch_ce_three_motion_indexed_surface(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        Actor_SoundAtFrame(34, o, 0, 0, speed);
        Actor_SoundAtFrame(72, o, 0, 0, speed);
        Actor_SoundAtFrame(110, o, 0, 0, speed);
        MotEvent_Effect(34, o, 6, 129, 0, speed);
        MotEvent_Effect(72, o, 6, 130, 0, speed);
        MotEvent_Effect(110, o, 6, 129, 0, speed);
        break;
    case 0x66:
        Actor_SoundAtFrame(28, o, 0, 0, speed);
        Actor_SoundAtFrame(70, o, 0, 0, speed);
        Actor_SoundAtFrame(114, o, 0, 0, speed);
        Actor_SoundAtFrame(160, o, 0, 0, speed);
        MotEvent_Effect(28, o, 6, 65, 0, speed);
        MotEvent_Effect(70, o, 6, 66, 0, speed);
        MotEvent_Effect(114, o, 6, 65, 0, speed);
        MotEvent_Effect(160, o, 6, 66, 0, speed);
        break;
    case 0x67:
        Actor_SoundAtFrame(28, o, 1, 0, speed);
        Actor_SoundAtFrame(54, o, 1, 0, speed);
        MotEvent_Sound(58, o, 2, 8, speed);
        MotEvent_Effect(28, o, 6, 129, 0, speed);
        MotEvent_Effect(54, o, 6, 130, 0, speed);
        break;
    case 0x68:
        Actor_SoundAtFrame(8, o, 0, 0, speed);
        Actor_SoundAtFrame(24, o, 0, 0, speed);
        break;
    case 0x12C:
        MotEvent_Sound(4, o, 2, 8, speed);
        break;
    case 0x130:
        MotEvent_Sound(22, o, 2, 3, speed);
        MotEvent_Attack(30, o, 0, 122, speed);
        Actor_SoundAtFrame(48, o, 0, 0, speed);
        Actor_SoundAtFrame(96, o, 0, 0, speed);
        break;
    case 0x133:
        Actor_SoundAtFrame(38, o, 0, 0, speed);
        Actor_SoundAtFrame(70, o, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(18, o, 0, 1, speed);
        MotEvent_Sound(18, o, 2, 3, speed);
        MotEvent_Attack(12, o, 2, 0, speed);
        MotEvent_Attack(20, o, 3, 0, speed);
        break;
    case 0x134:
        Actor_SoundAtFrame(24, o, 0, 0, speed);
        Actor_SoundAtFrame(74, o, 0, 0, speed);
        Actor_SoundAtFrame(102, o, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(18, o, 0, 1, speed);
        MotEvent_Sound(18, o, 2, 3, speed);
        MotEvent_Attack(18, o, 2, 0, speed);
        MotEvent_Attack(38, o, 3, 0, speed);
        break;
    case 0x135:
        Actor_SoundAtFrame(28, o, 0, 0, speed);
        Actor_SoundAtFrame(30, o, 0, 0, speed);
        Actor_SoundAtFrame(82, o, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(30, o, 0, 1, speed);
        MotEvent_Sound(30, o, 2, 3, speed);
        MotEvent_Attack(28, o, 2, 0, speed);
        MotEvent_Attack(38, o, 3, 0, speed);
        break;
    case 0x172:
        Actor_SoundAtFrame(16, o, 0, 0, speed);
        Actor_SoundAtFrame(24, o, 0, 0, speed);
        break;
    case 0x174:
        Actor_SoundAtFrame(20, o, 0, 0, speed);
        break;
    }
    switch (o->unk1F2) {
    case 0x11F:
        func_0056AC10(28, o, 0, 0, speed);
        func_0056AC10(78, o, 0, 0, speed);
        break;
    case 0x120:
        func_0056AC10(28, o, 0, 0, speed);
        func_0056AC10(78, o, 0, 0, speed);
        break;
    case 0x17A:
        func_0056AC10(18, o, 0, 0, speed);
        func_0056AC10(32, o, 0, 0, speed);
        break;
    case 0x17B:
        func_0056AC10(16, o, 0, 0, speed);
        func_0056AC10(22, o, 0, 0, speed);
        break;
    }
}

/* Plays the sounds, footsteps, attacks and effects for the characters whose motion set is 4: motions 0x65 to 0x68,
   0x125 and 0x12C to 0x130. Motion 0x12C starts with one of two sounds at random.
   File 2 only. */
void dispatch_ce_four_motion_indexed_surface(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        Actor_SoundAtFrame(34, o, 0, 0, speed);
        Actor_SoundAtFrame(76, o, 0, 0, speed);
        MotEvent_Effect(34, o, 6, 129, 0, speed);
        MotEvent_Effect(76, o, 6, 130, 0, speed);
        break;
    case 0x66:
        Actor_SoundAtFrame(28, o, 0, 0, speed);
        Actor_SoundAtFrame(70, o, 0, 0, speed);
        Actor_SoundAtFrame(114, o, 0, 0, speed);
        Actor_SoundAtFrame(160, o, 0, 0, speed);
        MotEvent_Effect(28, o, 6, 65, 0, speed);
        MotEvent_Effect(70, o, 6, 66, 0, speed);
        MotEvent_Effect(114, o, 6, 65, 0, speed);
        MotEvent_Effect(160, o, 6, 66, 0, speed);
        break;
    case 0x67:
        Actor_SoundAtFrame(20, o, 1, 0, speed);
        Actor_SoundAtFrame(42, o, 1, 0, speed);
        MotEvent_Sound(54, o, 2, 8, speed);
        MotEvent_Effect(20, o, 6, 129, 0, speed);
        MotEvent_Effect(42, o, 6, 130, 0, speed);
        break;
    case 0x68:
        Actor_SoundAtFrame(8, o, 0, 0, speed);
        Actor_SoundAtFrame(24, o, 0, 0, speed);
        break;
    case 0x125:
        create_class_two_actor_callback(0, o, speed);
        MotEvent_Sound(94, o, 0, 16, speed);
        MotEvent_Sound(182, o, 0, 17, speed);
        break;
    case 0x12C:
        if (random_number(1) & 1) {
            MotEvent_Sound(0, o, 0, 18, speed);
        } else {
            MotEvent_Sound(0, o, 0, 19, speed);
        }
        Actor_SoundAtFrame(32, o, 2, 0, speed);
        break;
    case 0x12D:
        Actor_SoundAtFrame(40, o, 0, 0, speed);
        break;
    case 0x12E:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(30, o, 0, 1, speed);
        MotEvent_Sound(30, o, 2, 3, speed);
        MotEvent_Attack(26, o, 2, 0, speed);
        MotEvent_Attack(32, o, 3, 0, speed);
        break;
    case 0x12F:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(14, o, 0, 1, speed);
        MotEvent_Sound(8, o, 2, 3, speed);
        MotEvent_Attack(12, o, 2, 0, speed);
        MotEvent_Attack(20, o, 3, 0, speed);
        break;
    case 0x130:
        MotEvent_Attack(0, o, 3, 0, speed);
        MotEvent_Sound(14, o, 2, 10, speed);
        MotEvent_Sound(50, o, 2, 10, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
        break;
    }
}

/* Plays the sounds, footsteps, attacks and effects for the characters whose motion set is 5: motions 0x65 to 0x68
   and 0x12D. The attack depends on the action step.
   File 2 only. */
void dispatch_ce_five_motion_events(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        Actor_SoundAtFrame(24, o, 0, 0, speed);
        Actor_SoundAtFrame(70, o, 0, 0, speed);
        Actor_SoundAtFrame(116, o, 0, 0, speed);
        MotEvent_Effect(24, o, 6, 129, 0, speed);
        MotEvent_Effect(70, o, 6, 130, 0, speed);
        MotEvent_Effect(116, o, 6, 129, 0, speed);
        break;
    case 0x66:
        Actor_SoundAtFrame(26, o, 0, 0, speed);
        Actor_SoundAtFrame(72, o, 0, 0, speed);
        Actor_SoundAtFrame(118, o, 0, 0, speed);
        Actor_SoundAtFrame(162, o, 0, 0, speed);
        MotEvent_Effect(26, o, 6, 65, 0, speed);
        MotEvent_Effect(72, o, 6, 66, 0, speed);
        MotEvent_Effect(118, o, 6, 65, 0, speed);
        MotEvent_Effect(162, o, 6, 66, 0, speed);
        break;
    case 0x67:
        Actor_SoundAtFrame(30, o, 1, 0, speed);
        Actor_SoundAtFrame(54, o, 1, 0, speed);
        MotEvent_Sound(42, o, 2, 8, speed);
        MotEvent_Effect(30, o, 6, 129, 0, speed);
        MotEvent_Effect(54, o, 6, 130, 0, speed);
        break;
    case 0x68:
        Actor_SoundAtFrame(8, o, 0, 0, speed);
        Actor_SoundAtFrame(24, o, 0, 0, speed);
        break;
    case 0x12D:
        Actor_SoundAtFrame(22, o, 0, 0, speed);
        Actor_SoundAtFrame(68, o, 0, 0, speed);
        MotEvent_Sound(10, o, 2, 3, speed);
        if (o->act[1] == 15) {
            MotEvent_Attack(10, o, 0, 121, speed);
        } else {
            MotEvent_Attack(10, o, 0, 125, speed);
        }
        MotEvent_Attack(22, o, 3, 0, speed);
        break;
    }
}

/* Plays the sounds, footsteps, attacks and effects for the characters whose motion set is 6: motions 0x65 to 0x68,
   0x12C to 0x133, 0x172 and 0x174.
   File 2 only. */
void dispatch_ce_six_primary(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        Actor_SoundAtFrame(46, o, 0, 0, speed);
        Actor_SoundAtFrame(102, o, 0, 0, speed);
        MotEvent_Effect(46, o, 6, 129, 0, speed);
        MotEvent_Effect(102, o, 6, 130, 0, speed);
        break;
    case 0x66:
        Actor_SoundAtFrame(26, o, 0, 0, speed);
        Actor_SoundAtFrame(72, o, 0, 0, speed);
        Actor_SoundAtFrame(118, o, 0, 0, speed);
        Actor_SoundAtFrame(162, o, 0, 0, speed);
        MotEvent_Effect(26, o, 6, 65, 0, speed);
        MotEvent_Effect(72, o, 6, 66, 0, speed);
        MotEvent_Effect(118, o, 6, 65, 0, speed);
        MotEvent_Effect(162, o, 6, 66, 0, speed);
        break;
    case 0x67:
        Actor_SoundAtFrame(20, o, 1, 0, speed);
        Actor_SoundAtFrame(42, o, 1, 0, speed);
        MotEvent_Sound(46, o, 2, 8, speed);
        MotEvent_Effect(20, o, 6, 129, 0, speed);
        MotEvent_Effect(42, o, 6, 130, 0, speed);
        break;
    case 0x68:
        Actor_SoundAtFrame(8, o, 0, 0, speed);
        Actor_SoundAtFrame(24, o, 0, 0, speed);
        break;
    case 0x172:
        Actor_SoundAtFrame(20, o, 0, 0, speed);
        break;
    case 0x174:
        Actor_SoundAtFrame(16, o, 0, 0, speed);
        break;
    case 0x12C:
        Actor_SoundAtFrame(14, o, 0, 0, speed);
        MotEvent_Sound(16, o, 2, 3, speed);
        break;
    case 0x12D:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(14, o, 0, 1, speed);
        MotEvent_Sound(14, o, 2, 3, speed);
        MotEvent_Attack(10, o, 2, 0, speed);
        MotEvent_Attack(18, o, 3, 0, speed);
        break;
    case 0x12E:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(18, o, 0, 1, speed);
        MotEvent_Sound(18, o, 2, 3, speed);
        MotEvent_Attack(14, o, 2, 0, speed);
        MotEvent_Attack(22, o, 3, 0, speed);
        break;
    case 0x12F:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(10, o, 0, 1, speed);
        MotEvent_Sound(10, o, 2, 3, speed);
        MotEvent_Attack(6, o, 2, 0, speed);
        MotEvent_Attack(14, o, 3, 0, speed);
        break;
    case 0x130:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(30, o, 0, 1, speed);
        MotEvent_Sound(28, o, 2, 3, speed);
        MotEvent_Attack(32, o, 0, 129, speed);
        MotEvent_Attack(38, o, 3, 0, speed);
        MotEvent_Attack(40, o, 0, 129, speed);
        MotEvent_Attack(46, o, 3, 0, speed);
        Actor_SoundAtFrame(32, o, 0, 0, speed);
        Actor_SoundAtFrame(104, o, 0, 0, speed);
        Actor_SoundAtFrame(118, o, 0, 0, speed);
        break;
    case 0x131:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(24, o, 0, 1, speed);
        MotEvent_Sound(22, o, 2, 3, speed);
        MotEvent_Attack(18, o, 2, 0, speed);
        MotEvent_Attack(32, o, 3, 0, speed);
        break;
    case 0x132:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(18, o, 0, 1, speed);
        MotEvent_Sound(16, o, 2, 3, speed);
        MotEvent_Attack(10, o, 2, 0, speed);
        MotEvent_Attack(28, o, 3, 0, speed);
        Actor_SoundAtFrame(64, o, 0, 0, speed);
        break;
    case 0x133:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(34, o, 0, 1, speed);
        MotEvent_Sound(24, o, 2, 3, speed);
        MotEvent_Attack(26, o, 0, 130, speed);
        MotEvent_Attack(32, o, 3, 0, speed);
        break;
    }
    switch (o->unk1F2) {
    case 0x11F:
        func_0056AC10(28, o, 0, 0, speed);
        func_0056AC10(78, o, 0, 0, speed);
        break;
    case 0x120:
        func_0056AC10(28, o, 0, 0, speed);
        func_0056AC10(78, o, 0, 0, speed);
        break;
    case 0x121:
        func_0056AC10(36, o, 0, 0, speed);
        func_0056AC10(84, o, 0, 0, speed);
        break;
    case 0x122:
        func_0056AC10(48, o, 0, 0, speed);
        func_0056AC10(98, o, 0, 0, speed);
        break;
    case 0x17A:
        func_0056AC10(4, o, 0, 0, speed);
        func_0056AC10(26, o, 0, 0, speed);
        break;
    case 0x17B:
        func_0056AC10(20, o, 0, 0, speed);
        func_0056AC10(36, o, 0, 0, speed);
        break;
    }
}

/* Plays the sounds, footsteps, attacks and effects for the characters whose motion set is 8: motions 0x65 to 0x68
   and 0x12C to 0x131.
   File 2 only. */
void dispatch_ce_eight_motion_surface(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        Actor_SoundAtFrame(30, o, 0, 0, speed);
        Actor_SoundAtFrame(78, o, 0, 0, speed);
        MotEvent_Effect(30, o, 6, 129, 0, speed);
        MotEvent_Effect(78, o, 6, 130, 0, speed);
        break;
    case 0x66:
        Actor_SoundAtFrame(22, o, 0, 0, speed);
        Actor_SoundAtFrame(78, o, 0, 0, speed);
        Actor_SoundAtFrame(132, o, 0, 0, speed);
        Actor_SoundAtFrame(180, o, 0, 0, speed);
        MotEvent_Effect(22, o, 6, 65, 0, speed);
        MotEvent_Effect(78, o, 6, 66, 0, speed);
        MotEvent_Effect(132, o, 6, 65, 0, speed);
        MotEvent_Effect(180, o, 6, 66, 0, speed);
        break;
    case 0x67:
        Actor_SoundAtFrame(26, o, 1, 0, speed);
        Actor_SoundAtFrame(50, o, 1, 0, speed);
        Actor_SoundAtFrame(74, o, 1, 0, speed);
        MotEvent_Sound(52, o, 2, 8, speed);
        MotEvent_Effect(26, o, 6, 129, 0, speed);
        MotEvent_Effect(50, o, 6, 130, 0, speed);
        MotEvent_Effect(74, o, 6, 129, 0, speed);
        break;
    case 0x68:
        Actor_SoundAtFrame(8, o, 0, 0, speed);
        Actor_SoundAtFrame(24, o, 0, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
    case 0x125:
    case 0x173:
    case 0x177:
    case 0x179:
        break;
    case 0x12C:
        MotEvent_Sound(10, o, 0, 16, speed);
        Actor_SoundAtFrame(14, o, 0, 0, speed);
        Actor_SoundAtFrame(16, o, 0, 0, speed);
        Actor_SoundAtFrame(32, o, 4, 0, speed);
        break;
    case 0x12D:
        Actor_SoundAtFrame(4, o, 4, 0, speed);
        Actor_SoundAtFrame(8, o, 4, 0, speed);
        Actor_SoundAtFrame(22, o, 4, 0, speed);
        Actor_SoundAtFrame(36, o, 4, 0, speed);
        Actor_SoundAtFrame(48, o, 4, 0, speed);
        Actor_SoundAtFrame(62, o, 4, 0, speed);
        break;
    case 0x12E:
        Actor_SoundAtFrame(12, o, 0, 0, speed);
        Actor_SoundAtFrame(30, o, 0, 0, speed);
        Actor_SoundAtFrame(42, o, 0, 0, speed);
        break;
    case 0x12F:
        MotEvent_Sound(6, o, 2, 3, speed);
        Actor_SoundAtFrame(24, o, 0, 0, speed);
        Actor_SoundAtFrame(34, o, 0, 0, speed);
        MotEvent_Attack(8, o, 0, 127, speed);
        MotEvent_Attack(16, o, 3, 0, speed);
        break;
    case 0x130:
        MotEvent_Sound(28, o, 2, 3, speed);
        Actor_SoundAtFrame(46, o, 0, 0, speed);
        Actor_SoundAtFrame(62, o, 0, 0, speed);
        MotEvent_Attack(28, o, 0, 128, speed);
        MotEvent_Attack(40, o, 3, 0, speed);
        break;
    case 0x131:
        Actor_SoundAtFrame(8, o, 0, 0, speed);
        Actor_SoundAtFrame(26, o, 0, 0, speed);
        Actor_SoundAtFrame(46, o, 0, 0, speed);
        break;
    }
}

/* Turns the character toward its walk goal (mode 2: away from it), eased, by at most 0x400 a frame.
   File 2 only. */
void Char_TurnToward(DrawObjFull *o, s32 mode) {
    u16 step;
    u16 target;
    s16 ds;
    u16 d;

    switch (mode) {
    case 0:
        step = 0x400;
        target = func_00346C50(o->pos, &o->walkGoal[1]);
        break;
    case 1:
        step = 0x400;
        target = func_00346C50(o->pos, &o->walkGoal[1]);
        break;
    case 2:
        step = 0x400;
        target = func_00346C50(o->pos, &o->walkGoal[1]) + 0x8000;
        break;
    }
    d = (u32)((s16)((target - o->unk92) & 0xFFFF) *
              plFCVFcurveInterpolateHermite(flAbs((s16)(target - o->unk92)) / 32768.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
                                            0.0f));
    ds = d;
    if (flAbs(ds) < step) {
        o->unk92 += ds;
    } else if (d < 0x8000) {
        o->unk92 += (s16)step;
    } else {
        o->unk92 -= (s16)step;
    }
}

/* The NPC's walking way 1: walks to its walk goal (the step function picks walking on or turning) and stands once
   it is within 20 units.
   File 2 only. */
void Npc_WayWalkTo(DrawObjFull *o) {
    u8 old = o->act[1];

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = Char_GetStepToward(o, &o->walkGoal[1], 0x600);
        switch (o->act[1]) {
        case 3:
            o->wayStep = 4;
            break;
        case 1:
            o->wayStep = 2;
            break;
        case 2:
            o->wayStep = 2;
            break;
        case 0x15:
            o->wayStep = 3;
            break;
        }
        if (o->act[1] != old) {
            o->act[3] = 0;
            o->act[2] = 0;
            Char_RunKindStep(o);
        }
        break;
    case 2:
        Char_RunKindStep(o);
        o->act[0] = 1;
        o->act[1] = Char_GetStepToward(o, &o->walkGoal[1], 0x600);
        if (o->act[1] == 3) {
            o->wayStep = 4;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 3:
        Char_RunKindStep(o);
        if (o->act[1] != 0x15) {
            o->wayStep = 4;
            o->act[0] = 1;
            o->act[1] = 3;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 4:
        if (Char_GetFloorDistance(o, &o->walkGoal[1]) < 20.0f) {
            o->unkFCC = 0;
        }
        Char_TurnToward(o, 0);
        Char_RunKindStep(o);
        break;
    }
}

/* A character stands on a door's zone. By its type the character gets the door's prompt (message, heading and walk-
   on distance); for the player we control the zone also starts the room change and marks the door as seen. A door
   with a call flag reports it once to the session.
   File 2 only. */
void DoorZone_TouchPrompt(DoorTouch *z) {
    DoorEntry *door = z->door;
    DrawObjFull *who = z->who;

    switch (who->type) {
    case 0:
        if (who->kind != gGame.playerNo) {
            return;
        }
        if (is_locally_controlled_actor(who) != 0) {
            gOptions.unk20 = gOptions.scenario;
            gOptions.nextRoom = door->room2;
            gGame.unk35 = door->id2;
            gGame.unk37 = 5;
            gRoomState[gOptions.room][1] |= (u16)(1 << door->id);
        }
        who->walkOn = 140.0f;
        who->doorAction = D_0023A8F0[z->type] + 0x1F;
        who->doorPending = 1;
        who->atDoor = 1;
        who->doorId = door->id;
        who->unkAD1 = 0xFF;
        break;
    case 1:
        return;
    case 2:
        who->doorAction = 7;
        who->doorPending = 1;
        who->walkOn = 168.0f;
        who->unkAD1 = 0xFF;
        break;
    }
    who->standHeading = (door->dir - 0x8000) & 0xFFFF;
    who->doorModel = door->model;
    if (who->type == 0 && who->kind == gGame.playerNo && door->call == 1) {
        door->call = -1;
        set_missing_session_flag((door->callArg & 0xF000) >> 12, door->callArg & 0x1FF);
    }
}
#ifdef NON_MATCHING

/* Marks the character standing in a zone with the zone's id and value, unless it already holds that id with the
   zone flag set.
   File 2 only. */
/* match: the original keeps the zone and the character in swapped saved registers (s0 and s1); nine source forms did not reproduce that. */
void Zone_MarkTouchingCharacter(Touch *z) {
    DrawObjFull *who = z->who;

    if (func_0068ABA0(z->id, who->pos, who->kind) != 0) {
        if (!(who->status & 0x01000000) || ((TouchedView *)who)->unkCC0 != z->id) {
            ((TouchedView *)who)->unkC84 = 1;
            ((TouchedView *)who)->unkC85 = 1;
            ((TouchedView *)who)->unkC86 = z->value;
            ((TouchedView *)who)->unkCC0 = z->id;
        }
    }
}
#endif

/* While the head bone is higher above the feet than a limit, lowers the model's root bone by the excess, scaled by
   the character's size, so that tall poses stay on the floor.
   File 2 only. */
void adjust_model_root_y_from_reference_joint_height_and_actor_scale_parameter_candidate(DrawObjFull *o) {
    ModelBones *b;
    f32 h;
    f32 s;
    f32 v;

    if (gGame.unk28 && o->unkB40 == 1) {
        return;
    }
    b = (ModelBones *)&o->model->unk0[0x820];
    h = FIELD(b->unk54, f32, 0x34) - o->pos[1] - D_00239E8C;
    if (h <= 0.0f) {
        return;
    }
    switch (o->type) {
    case 0:
    case 1:
        s = o->gravity * (o->scale[1] / (o->npcModel ? gNpcModelTable[o->npcModel - 1].scale
                : gCharacterScales[o->character][0]));
        break;
    case 2:
        s = o->gravity;
        break;
    default:
        s = 0.0f;
        break;
    }
    v = h * s / D_00239E90;
    if (v < s) {
        v = s;
    }
    FIELD(b->unk4, f32, 0x74) = v;
}

/* Clears a 12-byte local buffer that nothing reads afterwards, so it does nothing the game can see.
   File 2 only. */
void Room_ClearUnusedScratch(void) {
    u8 buf[12];
    u8 *p = buf;
    u32 n = 12;

    if (p != NULL) {
        do {
            *p = 0;
            n--;
            p++;
        } while (n != 0);
    }
}

/* Fills the 128 by 32 cells of the room work area with the value the difficulty table gives for the current
   difficulty.
   File 2 only. */
void Room_FillCellsByDifficulty(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 128; i++) {
        for (j = 31; j >= 0; j--) {
            D_00470090.cell[i][j] = D_007253B0[gGame.difficulty].fill;
        }
    }
}

/* Sweeps a point on an actor's skeleton from where the contact record last saw it to where it is now, against the
   other actors and then the room. A hit is stored in the record; a hit on a type 9 actor tells it the position and
   normal. Returns 1 or 2 for hits on actors that the caller reacts to, otherwise 0.
   File 2 only. */
s32 query_cached_owner_point_sweep_with_radius_against_actors_and_scene_candidate(ContactRec *rec, DrawObjFull *a, SweepRef *ref, u32 *out, s32 *hit) {
    u8 kind;
    u32 flags;
    Vec3 prev;
    Vec3 cur;
    f32 nrm[3];
    f32 pa[3];
    f32 pb[3];
    u8 found;
    SweepPoint *p;
    f32 *m;
    s32 ret = 0;

    p = ref->pt;
    if (a->type == 2 && a->act[0] == 3) {
        return 0;
    }
    if (p->bone == 0xFFFF) {
        flvecApplyMat33(&cur.x, p->v, (f32 *)a->unk50);
        cur.x += IdF32(a->pos[0]);
        cur.y += a->pos[1];
        cur.z += a->pos[2];
    } else {
        m = *(f32 **)((s32)a->model + IdS32(p->bone << 2) + 0x820);
        flvecApplyMat33(&cur.x, p->v, m);
        cur.x += IdF32(m[12]);
        cur.y += m[13];
        cur.z += m[14];
    }
    if (rec->hasLast == 0) {
        prev = cur;
        rec->hasLast = 1;
    } else {
        prev = *(Vec3 *)rec->last;
    }
    *(Vec3 *)rec->last = cur;
    if (func_0054A860((f32)(u32)p->radius, rec, &prev.x, &cur.x) == 0) {
        if (rec->flags & 0x50) {
            found = 0;
            if (!(rec->info[22] & 8)) {
                if (query_grid_a_radius_contact_with_fixed_two_by_two_neighborhood_candidate((f32)(u32)p->radius, &prev.x, &cur.x, rec->hitPos, nrm, (u16)(rec->flags & 0x40 ? 0x4000 : 0x4002) + 0x20000, 0, &flags) == 1) {
                    *out = ((flags & 0xFFFF0000) >> 16 & 0xF00) >> 8;
                    if (flags & 2) {
                        if (D_004747C1[*out * 0x60] == 0) {
                            ret = 1;
                        }
                    } else {
                        ret = 2;
                        *out += 0x10;
                    }
                    rec->hit = 1;
                    *hit = 1;
                    if (a != NULL) {
                        if (flags & 0x4000) {
                            if (D_004776E0[gOptions.room][*out] != 0) {
                                a->unkF4[0x11B - 0xF4] |= 1;
                            }
                        }
                    }
                    if (a != NULL) {
                        if (a->type == 9) {
                            FIELD(a, Vec3, 0x154) = *(Vec3 *)rec->hitPos;
                            FIELD(a, Vec3, 0x160) = *(Vec3 *)nrm;
                        }
                    }
                    found = 1;
                }
            }
            if (!(found & 0xFF)) {
                if (query_grid_a_radius_contact_with_fixed_two_by_two_neighborhood_candidate((f32)(u32)p->radius, &prev.x, &cur.x, rec->hitPos, nrm, 0x2FFFF, 0x4002, &flags) == 1) {
                    rec->hit = 1;
                    *hit = 1;
                    if (a != NULL) {
                        if (a->type == 9) {
                            FIELD(a, Vec3, 0x154) = *(Vec3 *)rec->hitPos;
                            FIELD(a, Vec3, 0x160) = *(Vec3 *)nrm;
                        }
                    }
                }
            }
        }
        if (rec->hit == 0 && (rec->flags & 0x20)) {
            if (query_grid_b_first_list_with_triangle_segment_hit_candidate(&prev.x, &cur.x, pa, pb, 0, 0, &kind) == 1) {
                rec->hit = 2;
                *hit = 1;
                if (a->type == 9) {
                    if (kind == 0x81) {
                        a->inWater = 1;
                    }
                }
            }
        }
        if (rec->hit != 0) {
            if (!(rec->info[22] & (1 << rec->hit))) {
                Eff_SpawnPlayerHitByFloor(rec, pa, nrm, pb, kind);
            }
        }
    } else {
        *hit = 1;
    }
    if (*hit != 0) {
        rec->unk28++;
    }
    return ret;
}

/* Spawns the surface effect of an actor at a bone of its model, if the floor under that point is of kind 0x81 (or
   any kind in mode 1). A matrix, when given, turns the bone's offset first, and the scale is copied into the
   effect's speed.
   File 2 only. */
void Effect_SpawnSurfaceEffectAtBone(Thing *t, s32 node, f32 *mat, f32 *scale, s32 kind, s32 mode) {
    Vec3 pos;
    Vec3 rot;
    u8 surface;
    Obj250L *e;
    f32 **slot = (f32 **)((node << 2) + IdU32((s32)t->model) + 0x820);

    pos.x = (*slot)[12];
    pos.y = (*slot)[13];
    pos.z = (*slot)[14];
    if (mat != NULL) {
        flvecApplyMat33(&rot.x, *slot, mat);
        pos.x += rot.x;
        pos.y += rot.y;
        pos.z += rot.z;
    }
    if (mode == 0) {
        pos.y = Coll_GetFloorHeight(&pos.x, &surface, 0x81);
    } else {
        pos.y = Coll_GetFloorHeight(&pos.x, &surface, 0xFF);
    }
    if (surface == 0x81 || (mode == 1 && surface != 0xFF)) {
        e = Effect_SpawnSurfaceEffect(NULL, kind, &pos.x);
        if (scale != NULL) {
            *(Vec3 *)e->velocity = *(Vec3 *)scale;
            e->unk23E |= 4;
        }
    }
}
