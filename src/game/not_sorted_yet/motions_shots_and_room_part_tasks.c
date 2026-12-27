// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > not sorted yet > motions_shots_and_room_part_tasks.c */
/* How characters start and read motions, shots, and the tasks that move room parts. A catch-all file whose subjects
 * are not split yet.
 *
 * Motions: Char_StartMotion starts a motion by id, Char_StartMotionRef by reference; Char_ApplyMotionRef does the
 * work; Char_GetMotionRef, Char_GetMotionSet, Char_GetMotionEndFrame, Char_GetMotionLoopFrame and
 * Char_MapFrameToMotion read the motion tables.
 *
 * Shots: Shot_Fire starts one; Shot_Update runs one a frame and calls one function per kind (0 to 22 and 100 to 104;
 * File 1 has fewer kinds).
 *
 * Tasks that move room parts: Task_ShakeRoomPartByCounter, Task_TurnRoomPartByCounter, Task_MoveFourRoomParts; the
 * code lock Task_RunCodeEntry (with CodeEntry_RedrawLine) and the special item's text update_item_text_task. */

#include "common.h"
#include "motion_ref.h"
#include "game.h"
#include "object.h"
#include "options.h"
#include "gamedecl.h"
#include "ver.h"
#include "motion.h"
#include "model.h"
#include "shot.h"
#include "room.h"
#include "thing.h"
#include "vu0.h"

extern u8 D_00386650[0x100];

void *memset(void *p, s32 c, u32 n);
void func_00550220(u8 opener, s32 doorId, DrawObjFull *o);
void Zone_PlaceActorAtKind1Pose(s32 id, DrawObjFull *o);
void Zone_PlaceActorAtLift(s32 id, DrawObjFull *o);
s32 Zone_FindEnemyTargetPose(u8 id, DrawObjFull *o, f32 *pos, s32 *angle);
s32 find_fixed_interaction_pose(u8 id, DrawObjFull *o, f32 *pos, s32 *angle);
#ifdef VERSION_F2
void clear_push_walls(void);
#endif
void clear_push_walls(void);

/* (0x44 bytes each, by DrawObjFull.unkCA8) */
typedef struct {
    u8 heavy;           /* 0x00: (1) a weapon with its own walk */
    u8 unk1[0x43];
} WeaponMot;

/* The motion state that a temporary start must not change (0x204-0x223). */
typedef struct {
    u32 w[8];
} MotState;

/* A motion reference unpacked (Char_UnpackMotionRef). */
typedef struct {
    s8 set;             /* 0x0: which of the character's motion sets */
    u8 unk1;
    s8 unk2;            /* 0x2: (nonzero) Char_OrMotionTrackEvents */
    s8 unk3;            /* 0x3: its D_006E7C30 entry */
    s8 unk4;            /* 0x4: its D_006E7C50 entry (the move per frame) */
    u8 unk5;            /* 0x5 */
    u8 unk6;            /* 0x6 */
    u8 pad7;
    s16 frame1;         /* 0x8: layer 1's (and 2-4's) motion */
    s16 frame0;         /* 0xA: layer 0's */
} MotInfo;              /* 0xC */

/* A move: its distance and its length in frames. */
typedef struct {
    f32 v[4];
    s32 frames;         /* 0x10 */
} MotMove;

typedef struct {
    f32 v[4];
} Vec4;

/* A character's motion layer (0x20 bytes from 0x1E4; cf. objmot_f2.c's ObjLayer). */
typedef struct {
    f32 frame;          /* 0x00 */
    f32 end;            /* 0x04: the frame it ends on */
    f32 begin;          /* 0x08: the frame it began on */
    u8 unkC[0x20 - 0xC];
} MotLayer;

/* The fields Char_TakeStepMove reads: layer 0's play state and the move per frame. */
typedef struct {
    u8 unk0[0x1E4];
    f32 pos;            /* 0x1E4: layer 0's frame */
    f32 unk1E8;
    f32 end;            /* 0x1EC: its last frame */
    u8 unk1F0;
    s8 flags;           /* 0x1F1 */
    u16 motion;         /* 0x1F2 */
    u8 unk1F4[0x4EC - 0x1F4];
    f32 move;           /* 0x4EC */
    u8 unk4F0[CHR_VER(0xCE4, 0xCEC) - 0x4F0];
    f32 start;          /* 0xCE4 / 0xCEC */
} StepView;

typedef struct {
    s16 v[4];
} Rot4;

/* Fields of the room's items (0x3C bytes, gRoomItems) and the weapons (0x44, gWeapons) read through their own
   symbols. */
typedef struct {
    u8 *obj;            /* the item's thing (its muzzle at 0x200, its matrix at 0x1C0) */
    u8 pad[0x3C - 4];
} ItemObjRef;

typedef struct {
    u8 v;               /* 0x06: the sound it fires with */
    u8 pad[0x44 - 1];
} WeaponSound;

extern WeaponMot D_006E5944[];
extern MotRef D_006F2780[];     /* the motions */
extern u16 D_006F26D0[];        /* ids 0x1nnn: one motion each */
extern u16 *D_006F1980[];       /* ids 0x2nnn: per weapon kind, four (by condition) each */
extern u16 D_006F2250[][4];     /* ids 0x3nnn: four (by condition) each */
extern s32 *D_006E7C30[];       /* per character */
extern MotMove **D_006E7C50[];  /* per character */
extern f32 D_0023A8E0;
extern u8 gWeapons[];         /* (WeaponMot entries, flags first) */
extern ItemObjRef D_003967EC[];
extern WeaponSound D_006E5946[];

s32 Char_StartOverrideMotion(DrawObjFull *o);
void Char_ApplyMotionRef(DrawObjFull *o, MotRef *m, f32 a, f32 b);
void Char_OrMotionTrackEvents(DrawObjFull *o, s32 a);
s32 configure_actor_animation_track_candidate(DrawObjFull *o, void *ms, s32 motion, f32 start, f32 blend, s32 layer);
DrawObjFull *Char_Get(u8 a, u8 b);
void Char_CopyMotionTrackBones(DrawObjFull *o, u16 layer);
void attach_contact_descriptor_from_three_banks_to_owner_packet(DrawObjFull *o, u8 a, s32 b);
void Shot_Fire(DrawObjFull *o, Mat44 *m, f32 *pos, u8 item);
void func_00341EB0(void);       /* (SUBMAIN.BIN) the shot's draw */
Shot *Shot_Alloc(s32 last);
u32 *ItemSlot_GetInfo(u8 i);    /* (an ItemInfo: its flags first) */
void Shot_Update(Shot *s);
void clear_pose_work_active_and_render_flags_then_return_pool_record(Shot *s);
void Shot_ShowOnFirstFrame(Shot *s);
void replace_resource_pose_descriptor_after_initial_visible_phase_or_end_contact_effect(Shot *s);
void Effect_FollowHeldItemMuzzle(Shot *s);
void Pose_FallForward(Shot *s);
void Pose_LaunchArc(Shot *s);
void tick_falling_pose_work(Shot *s);
void func_00553300(Shot *s);
void tick_upward_falling_pose_work(Shot *s);
void PoseWork_TickThrownArc(Shot *s);
void func_00553990(Shot *s);
void PoseWork_TickThrownHeldItem(Shot *s);
void Shot_ReleaseWhenDone(Shot *s);
void tick_rising_pose_work(Shot *s);
void Shot_FlyStraightThenReplace(Shot *s);
void Shot_StepDropBelowFloor(Shot *s);
void spawn_effect55_and_scene_position_response_then_count_down_hidden_pose_work(Shot *s);
void Effect_WalkOnFloorWithFollower(Shot *s);

#ifdef VERSION_F2
s32 func_005A4AB0(DrawObjFull *o);
void func_005A5000(DrawObjFull *o, MotRef *m, s32 slot, f32 a, f32 b); /* File 2's Char_ApplyMotionRef */
#define APPLY_MOTION(o, m, a, b) func_005A5000(o, m, 0xFF, a, b)
#else
#define APPLY_MOTION(o, m, a, b) Char_ApplyMotionRef(o, m, a, b)
#endif

/* Motion f's first slot in set's anims (the original adds index's offset to the set itself; File 2 also
   masks the slot to 15 bits). */
#ifdef VERSION_F2
#define MOT_SLOT(set, f) (*(u16 *)((u8 *)(set) + 0xFA4 + ((f) & 0x7FFF) * 2) & 0x7FFF)
#else
#define MOT_SLOT(set, f) (*(u16 *)((u8 *)(set) + 0xFA4 + ((f) & 0x7FFF) * 2))
#endif

/* One character cell of the code line: a style and a two-byte character code. */
typedef struct CodeCell {
    u8 style;           /* 0x00: 0x31 selected, 0x37 not */
    u8 unk1;
    u8 hi;              /* 0x02 */
    u8 lo;              /* 0x03 */
    u8 unk4[2];
} CodeCell;

typedef struct CodeLine {
    u8 unk0[8];
    CodeCell cell[4];   /* 0x08 */
} CodeLine;

typedef struct ChildModes {
    u8 mode[4];
} ChildModes;

/* A child task this one starts (the pose children also carry a copy of the model's pose from 0x30). */
typedef struct WatchChild {
    u8 unk0[4];
    u8 unk4;            /* 0x04 */
    u8 unk5;
    u8 slot;            /* 0x06: the model slot */
    u8 unk7;
    u8 unk8;            /* 0x08 */
    u8 unk9[2];
    u8 unkB;            /* 0x0B */
    s16 unkC;           /* 0x0C */
    s16 unkE;           /* 0x0E */
    s16 unk10;          /* 0x10 */
    s16 unk12;          /* 0x12 */
    u8 unk14[0x1C];
    Mat44 pose;         /* 0x30 */
} WatchChild;

/* What the task watches: the halfword gRoomCounters[row][col]. */
typedef struct WatchData {
    s32 flag;           /* 0x00: the event flag set when it ends */
    s32 last;           /* 0x04: the value last seen */
    u8 childId;         /* 0x08 */
    u8 unk9[3];
    s32 row;            /* 0x0C */
    s32 col;            /* 0x10 */
    u8 unk14[4];
    WatchChild *child;  /* 0x18 */
    u8 unk1C[0xC];
    u8 unk28;           /* 0x28 */
    u8 unk29;           /* 0x29 */
} WatchData;

typedef struct WatchTask {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5;
    s8 unk6;            /* 0x06 */
    u8 unk7[0x59];
    WatchData data;     /* 0x60 */
} WatchTask;

typedef struct HandshakeChild {
    u8 unk0[4];
    u8 unk4;            /* 0x04 */
    u8 unk5;
    u8 unk6;            /* 0x06 */
    u8 unk7[0xB];
    s16 unk12;          /* 0x12 */
} HandshakeChild;

typedef struct HandshakeData {
    s32 flag;           /* 0x00: the event flag set when it ends */
    u8 unk4[4];
    s32 base;           /* 0x08: the first of the four resource ids */
    u8 unkC[0xC];
    HandshakeChild *kids[4]; /* 0x18 */
    u8 started;         /* 0x28: children started */
    u8 acked;           /* 0x29: acknowledgements counted */
} HandshakeData;

typedef struct HandshakeTask {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5[4];
    s8 timer;           /* 0x09 */
    u8 unkA[0x56];
    HandshakeData data; /* 0x60 */
} HandshakeTask;

typedef struct CodeEntryTask {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5[7];
    s16 timer;          /* 0x0C */
    u8 unkE[4];
    s16 cursor;         /* 0x12 */
    s16 digits[4];      /* 0x14 */
    u8 unk1C[0x44];
    s32 flag;           /* 0x60: the player flag cleared when it ends */
    s32 solved;         /* 0x64: the event flag set when the code is right */
    s32 unk68;
    s32 camera;         /* 0x6C: the camera it starts */
    s32 text;           /* 0x70: the message in use, then 0 or 1 */
    u8 unk74[0x100 - 0x74];
    u8 player;          /* 0x100 */
} CodeEntryTask;

/* The item whose text is shown. */
typedef struct ItemTextTarget {
    u8 unk0[0x3C];
    u8 unk3C;           /* 0x3C */
} ItemTextTarget;

typedef struct ItemTextData {
    s32 itemId;         /* 0x00 */
    ItemTextTarget *target; /* 0x04 */
} ItemTextData;

typedef struct ItemTextTask {
    u8 unk0[3];
    u8 unk3;            /* 0x03 */
    s8 step;            /* 0x04 */
    u8 unk5[0x5B];
    ItemTextData data;  /* 0x60 */
} ItemTextTask;

extern s16 gRoomCounters[0x80][0x18];
extern u32 gEventFlags[];        /* the event flags, a bit each */
extern DrawObjFull gPlayers[];
extern u8 D_0048C019[];
extern u32 D_0048AC14[];        /* flags 0x20 and up of D_0048AC10 */
extern u8 gRoomCamerasCurrent[];
extern CodeLine *D_0070E2A4[];
extern u8 D_0023A820;
extern u8 D_0023A821;
extern u8 D_006D5CC0[][4];
extern u8 gOptionsHalfRate[];
extern u8 D_0048C01D[];
extern u16 D_0048BE02[];
extern u8 D_00709CB0[];
extern ChildModes D_0023A81C;     /* 0, 1, 1, 0 */

void CodeEntry_EditDigitsAndRedrawLine(struct CodeEntryTask *task, s32 max, s32 cancelStep, s32 msg);
s32 resolve_resource_byte_id_table32(u8 id);
void EvFlag_PutAsOurs(s32 id, s32 on);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void Job_Clear(void *j);
void ModelSlot_TurnXByCurve(void);
void RoomPart_TurnXOnSignal(void);
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);
void RoomPart_SlideZWithAcks(void);
s32 test_selected_control_lock_byte_or_player_BA0_mask80000_candidate(void);
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 id, u16 duration);
void initialize_confirmation_selection_and_register_draw_callback_candidate(void *task, s8 side);
void display_indexed_task_message_and_two_confirmation_strings_candidate(s32 message, u16 color);
void display_indexed_task_message_without_extra_parameter_candidate(s32 index, s32 a);
void display_at_most_two_resource_pointer_lines_at_coordinates_candidate(void *lines, s32 a, s32 b, s32 x, s32 y);
s8 tick_confirmation_input_and_route_parent_task_phase_candidate(void *task, s8 yes, s8 no);
s32 compare_four_task_digit_bytes_against_code(void *task, u8 *code);
void RoomCamera_ReleaseForced(void);
s32 TimedText_ShowMode0(u16 id, s32 frames);
void CameraJob_Finish(void *task);
void Actor_QueueReaction(void *o, u8 code);
extern int sprintf(char *, const char *, ...);
s32 set_callback_cancel_phase(u8 *j, u8 v, s32 mode);
void display_two_cached_confirmation_strings(u16 color);
char *func_006AB9D0(s32 id);
char *get_interaction_prompt_string(s32 id);
void create_text_message_unless_suppressed(s32 a, s32 b, s32 c, s32 d, s32 e, char *f);
void TimedText_ShowMode2WithPriority(s32 text, s32 life, s32 prio);
extern u8 D_006D7E00[];
void *Effect_SpawnStandard(Mat44 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags);
void Eff_StepFacingParts(void);
void *Effect_Spawn(void *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void CodeEntry_RedrawLine(CodeEntryTask *task);
void CharRequest_ClearQueue(void);

/* Finds where character o stands and which way it faces for pose id: from 16 on a fixed pose, below that the pose
   of another table. Returns 0 when there is none.
   Both games. */
s32 resolve_interaction_pose_through_two_id_banks_candidate(u8 id, DrawObjFull *o, f32 *pos, s32 *angle) {
    if (id >= 0x10) {
        return find_fixed_interaction_pose(id - 0x10, o, pos, angle);
    }
    return Zone_FindEnemyTargetPose(id, o, pos, angle);
}

/* Starts a character on a door or pose by kind: 1 and 5 walk through the door, 2 and 4 use their own starts, 0 and
   3 do nothing.
   Both games. */
void dispatch_interaction_update_mode_zero_through_five_adapter_candidate(u8 mode, s32 id, DrawObjFull *o) {
    switch (mode) {
    case 0:
    case 3:
        break;
    case 1:
    case 5:
        func_00550220(mode, id, o);
        break;
    case 2:
        Zone_PlaceActorAtKind1Pose(id, o);
        break;
    case 4:
        Zone_PlaceActorAtLift(id, o);
        break;
    }
}

/* Finds where a room model number is in the room data's table of 16 and returns its index; 0xFF when it is not
   there.
   Both games. */
u8 Room_FindModelIndex(u8 v) {
    u32 i;
    u8 *list = FIELD(gOptions.script, u8 *, 0x8000);

    for (i = 0; i < 16; i++) {
        if (v == list[i]) {
            return i;
        }
    }
    return 0xFF;
}

/* A character fires its held weapon: starts a shot from the muzzle matrix and position (or from the weapon's own
   model for weapons that need it), with the weapon's sound. Only for characters in the room on screen.
   Both games. */
void Shot_Fire(DrawObjFull *o, Mat44 *m, f32 *pos, u8 item) {
    Shot *s;
    s8 w = func_00584800(item);
    ItemObjRef *h;
    u32 f;

    if (o->room != gOptions.room) {
        return;
    }
    if (item == 0) {
        return;
    }
    h = &D_003967EC[item];
    if (h->obj == NULL) {
        return;
    }
    if ((s = Shot_Alloc(1)) == NULL) {
        return;
    }
    s->active = 1;
    s->type = 9;
    s->item = item;
    s->kind = 0;
    s->unk30 = 0xFF;
    s->update = Shot_Update;
    s->draw = func_00341EB0;
    s->owner = o;
    s->unk31 = 0x40 - gFreeShotCount;
    s->life = 1;
    s->unkC4 = 0;
    s->unkC0 = 0;
    s->unkC8 = 0;
    o->unkF4[0x115 - 0xF4] &= ~1;
    if (*ItemSlot_GetInfo(item) & 0x1000000) {
        s->kind = 9;
        s->life = -1;
        *(Vec3 *)s->pos = *(Vec3 *)(h->obj + 0x200);
        s->mtx = *(Mat44 *)(h->obj + 0x1C0);
        *(Rot4 *)s->rot = *(Rot4 *)&o->unk90;
        attach_contact_descriptor_from_three_banks_to_owner_packet((DrawObjFull *)s, D_006E5946[w].v, 0);
        return;
    }
    f = *(u32 *)(gWeapons + w * 0x44);   /* 0x10: three frames, 0x10400: from the item, 0x100000: kind 0xF */
    if (f & 0x10400) {
        s->kind = 2;
        s->life = -1;
        *(Vec3 *)s->pos = *(Vec3 *)(h->obj + 0x200);
        s->mtx = *(Mat44 *)(h->obj + 0x1C0);
        attach_contact_descriptor_from_three_banks_to_owner_packet((DrawObjFull *)s, D_006E5946[w].v, 0);
        return;
    }
    if (f & 0x10) {
        s->kind = 1;
        s->life = 3;
    }
    *(Vec3 *)s->pos = *(Vec3 *)pos;
    s->mtx = *m;
    if (f & 0x100000) {
        s->kind = 0xF;
        s->weapon = w;
        s->life = -1;
    }
    attach_contact_descriptor_from_three_banks_to_owner_packet((DrawObjFull *)s, D_006E5946[w].v, 0);
}

/* A shot's frame: it ends when its life runs out, else it flies by its kind. File 2 drops kind 10 and adds 21, 22
   and 101-104 (its own functions).
   File 1 only. */
#ifdef VERSION_F2
void Char_ShowAtActionStart(Shot *s);

void Effect_FollowHeldItemMuzzleF2(Shot *s);

void func_00553460(Shot *s);

void func_00553F40(Shot *s);

void func_00553FE0(Shot *s);

void func_005540D0(Shot *s);

void func_005541A0(Shot *s);

void func_00554250(Shot *s);

void func_005542A0(Shot *s);

/* Runs one frame of a shot: counts its life down, gives it back to its pool at 0, then runs the function for its
   kind. File 2 has more kinds than File 1.
   File 2 only. */
void Shot_Update(Shot *s) {
    if (--s->life == 0) {
        clear_pose_work_active_and_render_flags_then_return_pool_record(s);
        return;
    }
    switch (s->kind) {
    case 0:
        Char_ShowAtActionStart(s);
        break;
    case 1:
        replace_resource_pose_descriptor_after_initial_visible_phase_or_end_contact_effect(s);
        break;
    case 2:
        Effect_FollowHeldItemMuzzleF2(s);
        break;
    case 3:
        Char_ShowAtActionStart(s);
        break;
    case 4:
        Char_ShowAtActionStart(s);
        break;
    case 5:
        Char_ShowAtActionStart(s);
        break;
    case 6:
        Pose_FallForward(s);
        break;
    case 7:
        break;
    case 8:
        break;
    case 9:
        func_00553460(s);
        break;
    case 11:
        tick_rising_pose_work(s);
        break;
    case 12:
        Pose_LaunchArc(s);
        break;
    case 13:
        tick_falling_pose_work(s);
        break;
    case 14:
        func_00553300(s);
        break;
    case 15:
        Shot_FlyStraightThenReplace(s);
        break;
    case 16:
        tick_upward_falling_pose_work(s);
        break;
    case 17:
        PoseWork_TickThrownArc(s);
        break;
    case 18:
        Shot_StepDropBelowFloor(s);
        break;
    case 19:
        func_00553990(s);
        break;
    case 20:
        spawn_effect55_and_scene_position_response_then_count_down_hidden_pose_work(s);
        break;
    case 21:
        func_00553F40(s);
        break;
    case 22:
        func_00553FE0(s);
        break;
    case 100:
        break;
    case 101:
        func_005540D0(s);
        break;
    case 102:
        func_005541A0(s);
        break;
    case 103:
        func_00554250(s);
        break;
    case 104:
        func_005542A0(s);
        break;
    }
}
#else
void Shot_Update(Shot *s) {
    if (--s->life == 0) {
        clear_pose_work_active_and_render_flags_then_return_pool_record(s);

        return;
    }

    switch (s->kind) {
    case 0:
        Shot_ShowOnFirstFrame(s);

        break;

    case 1:
        replace_resource_pose_descriptor_after_initial_visible_phase_or_end_contact_effect(s);

        break;

    case 2:
        Effect_FollowHeldItemMuzzle(s);

        break;

    case 3:
        Shot_ShowOnFirstFrame(s);

        break;

    case 4:
        Shot_ShowOnFirstFrame(s);

        break;

    case 5:
        Shot_ShowOnFirstFrame(s);

        break;

    case 6:
        Pose_FallForward(s);

        break;

    case 7:
        break;

    case 8:
        break;

    case 9:
        PoseWork_TickThrownHeldItem(s);

        break;

    case 10:
        Shot_ReleaseWhenDone(s);

        break;

    case 11:
        tick_rising_pose_work(s);

        break;

    case 12:
        Pose_LaunchArc(s);

        break;

    case 13:
        tick_falling_pose_work(s);

        break;

    case 14:
        func_00553300(s);

        break;

    case 15:
        Shot_FlyStraightThenReplace(s);

        break;

    case 16:
        tick_upward_falling_pose_work(s);

        break;

    case 17:
        PoseWork_TickThrownArc(s);

        break;

    case 18:
        Shot_StepDropBelowFloor(s);

        break;

    case 19:
        func_00553990(s);

        break;

    case 20:
        spawn_effect55_and_scene_position_response_then_count_down_hidden_pose_work(s);

        break;

    case 100:
        Effect_WalkOnFloorWithFollower(s);

        break;
    }
}
#endif

/* Follows one of the room's counters with a child that shakes a room part: the child starts again from the part's
   pose when the counter drops to 0 or changes, and now and then (1 in 128) while it holds. 34 frames after the
   counter is gone it sets an event flag.
   File 1 only. */
void Task_ShakeRoomPartByCounter(WatchTask *task) {
    Room *room = &D_00470090;
    WatchData *d = &task->data;
    WatchChild *child;
    s32 value;

    switch (task->step) {
    case 0:
        task->step++;
        d->unk28 = 0;
        d->unk29 = 0;
        d->last = gRoomCounters[d->row][d->col];
        task->unk6 = 0x22;
        if ((child = create_callback_task(task, RoomPart_TurnXOnSignal)) != NULL) {
            child->slot = resolve_resource_byte_id_table32(d->childId);
            child->unk4 = 2;
            d->child = child;
        } else {
            Job_Clear(task);
        }
        break;
    case 1:
        value = gRoomCounters[d->row][d->col];
        child = d->child;
        if (value <= 0) {
            task->step++;
            child->unkC = 0;
            child->unkE = 0;
            child->pose = room->partMtx[child->slot];
            bind_model_slot_to_external_pose_and_copy_current_pose(child->slot, &child->pose);
            child->unk4 = 1;
            child->unk8 = 1;
            child->unkB = 1;
            request_bank2_sound_remapped(NULL, 0x16 + (random_number(1) & 1));
        } else if (d->last != value) {
            child->unkC = 0;
            child->unkE = 0;
            child->pose = room->partMtx[child->slot];
            bind_model_slot_to_external_pose_and_copy_current_pose(child->slot, &child->pose);
            child->unk4 = 0;
            child->unkB = 1;
            request_bank2_sound_remapped(NULL, 0x16 + (random_number(1) & 1));
        } else if (child->unkB == 0 && child->unk4 == 3) {
            if ((s16)(random_number(1) % 0x80) == 1) {
                child->unkC = 0;
                child->unkE = 0;
                child->pose = room->partMtx[child->slot];
                bind_model_slot_to_external_pose_and_copy_current_pose(child->slot, &child->pose);
                child->unk4 = 2;
                *(u8 *)&child->unkC = 1;
                request_bank2_sound_remapped(NULL, 0x7E + (random_number(1) & 1));
            } else {
                child->unk4 = 3;
            }
        }
        d->last = gRoomCounters[d->row][d->col];
        break;
    case 2:
        task->unk6--;
        if (task->unk6 == 0) {
            EvFlag_PutAsOurs(d->flag, 1);
            Job_Clear(task);
        }
        break;
    }
}

/* Follows one of the room's counters (two event flags can clear it): starts a child that turns a room part, tells
   it each time the counter changes (with a sound), and sets an event flag once the counter is gone and the child
   has finished.
   File 1 only. */
void Task_TurnRoomPartByCounter(WatchTask *task) {
    WatchData *d = &task->data;
    WatchChild *child;
    u32 flags;
    s32 value;

    switch (task->step) {
    case 0:
        task->step++;
        d->unk28 = 0;
        d->unk29 = 0;
        d->last = gRoomCounters[d->row][d->col];
        if ((child = create_callback_task(
                 task, ModelSlot_TurnXByCurve)) != NULL) {
            child->slot = resolve_resource_byte_id_table32(d->childId);
            child->unk4 = 0;
            d->child = child;
            d->unk28++;
        }
        break;
    case 1:
        flags = gEventFlags[0];
        if (flags & 0x1000) {
            gRoomCounters[d->row][d->col] = 0;
        }
        if (flags & 0x2000) {
            gRoomCounters[d->row][d->col] = 0;
        }
        value = gRoomCounters[d->row][d->col];
        if (value <= 0) {
            task->step++;
        } else {
            if (d->last != value) {
                child = d->child;
                child->unk10 = 1;
                child->unk12 = 1;
                request_bank2_sound_remapped(NULL, 0x13);
            }
            d->last = gRoomCounters[d->row][d->col];
        }
        break;
    case 2:
        if (d->child->unk12 == 0 && task->unk6 == 0) {
            EvFlag_PutAsOurs(d->flag, 1);
            Job_Clear(task);
        }
        break;
    }
}

/* Starts four children that each slide a room part, steps through their three acknowledgements (with a sound after
   the first and the second), waits, then sets its event flag.
   File 1 only. */
void Task_MoveFourRoomParts(HandshakeTask *task) {
    ChildModes modes = D_0023A81C;
    s16 i;
    s16 delay;
    HandshakeChild *child;
    HandshakeData *d = &task->data;

    switch (task->step) {
    case 0:
        task->step++;
        d->started = 0;
        d->acked = 0;
        delay = gOptionsHalfRate[0] ? 0x78 : 0xF0;
        for (i = 0; i < 4; i++) {
            if ((child = create_callback_task(
                     task, RoomPart_SlideZWithAcks)) != NULL) {
                child->unk6 = resolve_resource_byte_id_table32((u8)(d->base + i));
                child->unk4 = modes.mode[i];
                child->unk12 = delay;
                d->kids[i] = child;
                d->started++;
            }
        }
        request_bank2_sound_remapped(NULL, 0x19);
        break;
    case 1:
        if (d->acked == d->started) {
            task->step++;
            for (i = 0; i < 4; i++) {
                if (d->kids[i] == NULL) {
                    d->acked++;
                }
            }
        }
        break;
    case 2:
        if (d->acked == d->started * 2) {
            task->step++;
            request_bank2_sound_remapped(NULL, 0x1A);
            for (i = 0; i < 4; i++) {
                if (d->kids[i] == NULL) {
                    d->acked++;
                }
            }
        }
        break;
    case 3:
        if (d->acked >= d->started * 3) {
            task->step++;
            task->timer = gOptionsHalfRate[0] ? 0x258 : 0x4B0;
        }
        break;
    case 4:
        if (task->timer == 0) {
            task->step++;
            d->flag = 0x78;
            EvFlag_PutAsOurs(d->flag, 1);
        }
        task->timer--;
        break;
    case 5:
        Job_Clear(task);
        break;
    }
}

extern ChildModes D_0023A810;
extern u32 D_003938E8[];

/* Task_MoveFourRoomParts with the modes D_0023A810, which also holds a player flag while it runs, and sets its room
   grid's bit (D_003938E8, bit col + 28) between the first and the second acknowledgement. At the end it clears the
   player flag and, for a task of kind 2, its event flag.
   File 1 only. */
void Task_MoveFourRoomPartsWithGridBit(HandshakeTask *task) {
    ChildModes modes = D_0023A810;
    s16 i;
    s16 delay;
    HandshakeChild *child;
    HandshakeData *d = &task->data;

    switch (task->step) {
    case 0:
        task->step++;
        d->started = 0;
        d->acked = 0;
        delay = gOptionsHalfRate[0] ? 0x78 : 0xF0;
        for (i = 0; i < 4; i++) {
            if ((child = create_callback_task(
                     task, RoomPart_SlideZWithAcks)) != NULL) {
                child->unk6 = resolve_resource_byte_id_table32((u8)(d->base + i));
                child->unk4 = modes.mode[i];
                child->unk12 = delay;
                d->kids[i] = child;
                d->started++;
            }
        }
        PlayerFlag_Put(FIELD(d, s32, 4), 1, FIELD(task, u8, 0x100));
        request_bank2_sound_remapped(NULL, 0x19);
        break;
    case 1:
        if (d->acked == d->started) {
            task->step++;
            D_003938E8[0] |= 0x1000 << (FIELD(d, s32, 0xC) + 0x10);
            for (i = 0; i < 4; i++) {
                if (d->kids[i] == NULL) {
                    d->acked++;
                }
            }
        }
        break;
    case 2:
        if (d->acked == d->started * 2) {
            task->step++;
            D_003938E8[0] &= ~(0x1000 << (FIELD(d, s32, 0xC) + 0x10));
            request_bank2_sound_remapped(NULL, 0x1A);
            for (i = 0; i < 4; i++) {
                if (d->kids[i] == NULL) {
                    d->acked++;
                }
            }
        }
        break;
    case 3:
        if (d->acked >= d->started * 3) {
            task->step++;
            task->timer = gOptionsHalfRate[0] ? 0x258 : 0x4B0;
        }
        break;
    case 4:
        if (task->timer == 0) {
            task->step++;
            d->flag = 0x78;
            EvFlag_PutAsOurs(d->flag, 1);
        }
        task->timer--;
        break;
    case 5:
        PlayerFlag_Put(FIELD(d, s32, 4), 0, FIELD(task, u8, 0x100));
        if (FIELD(task, u8, 2) == 2) {
            EvFlag_PutAsOurs(d->flag, 0);
        }
        Job_Clear(task);
        break;
    }
}

/* Runs the four-digit code lock: asks first, lets the player enter the digits, then compares them with one of four
   codes chosen by room flags. The right code sets an event flag; a wrong one or the player being busy ends the
   task.
   File 1 only. */
void Task_RunCodeEntry(CodeEntryTask *task) {
    s32 sel;
    s16 n;

    if ((gPlayers[gGamePlayerNo[0]].status & 0x20000) ||
        test_selected_control_lock_byte_or_player_BA0_mask80000_candidate()) {
        task->step = 6;
    }
    switch (task->step) {
    case 0:
        task->step++;
        task->camera = 0x17;
        publish_selected_notification_ID_duration_and_active_record_candidate(task->camera, 0xFFFF);
        initialize_confirmation_selection_and_register_draw_callback_candidate(task, 1);
        task->cursor = task->digits[0] = task->digits[1] = task->digits[2] = task->digits[3] = 0;
        CodeEntry_RedrawLine(task);
        display_indexed_task_message_and_two_confirmation_strings_candidate(task->text, 1);
        break;
    case 1:
        if (tick_confirmation_input_and_route_parent_task_phase_candidate(task, 2, 6) == 2) {
            display_indexed_task_message_without_extra_parameter_candidate(task->text + 1, 1);
            display_at_most_two_resource_pointer_lines_at_coordinates_candidate(D_0070E2A4, 1, 1, 0x50, 0x198);
        } else {
            display_indexed_task_message_and_two_confirmation_strings_candidate(task->text, 1);
        }
        break;
    case 2:
        CodeEntry_EditDigitsAndRedrawLine(task, 9, 6, task->text + 1);
        break;
    case 3:
        D_0048C019[0] = 3;
        sel = 0;
        if (D_0048AC14[0] & 2) {
            sel = 1;
        }
        if (D_0048AC14[0] & 4) {
            sel = 2;
        }
        if (D_0048AC14[0] & 8) {
            sel = 3;
        }
        if (compare_four_task_digit_bytes_against_code(task, D_006D5CC0[sel]) == 1) {
            EvFlag_PutAsOurs(task->solved, 1);
            RoomCamera_ReleaseForced();
            task->step = 4;
            task->timer = 0x78;
            request_bank2_sound_remapped(NULL, 0x4F);
            task->text = 1;
            request_bank2_sound_remapped(NULL, 0xB9);
            TimedText_ShowMode0(task->text, 0x3C);
        } else {
            task->step = 5;
            task->text = 0;
            TimedText_ShowMode0(task->text, 0x3C);
        }
        break;
    case 4:
        D_0048C019[0] = 3;
        n = task->timer - 1;
        task->timer = n;
        if (n < 0) {
            CameraJob_Finish(task);
        }
        break;
    case 5:
    case 6:
        if (gRoomCamerasCurrent[0] == 0x17) {
            RoomCamera_ReleaseForced();
        }
        Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 0);
        PlayerFlag_Put(task->flag, 0, task->player);
        Job_Clear(task);
        break;
    }
}

extern u32 D_003063F8[];
extern u32 gMenuPad[];
extern u32 D_0048C020[];
void play_bank_sound_default(s32 id, s32 bank);

/* One frame of entering the code: a click on any arrow key; up and down turn the digit under the cursor (0 to max,
   wrapping round), left and right move the cursor (0 to 3, stopping at the ends), the confirm button goes on to the
   next step and the cancel button goes to cancelStep. Then it redraws the code line and shows message msg.
   File 1 only. */
void CodeEntry_EditDigitsAndRedrawLine(struct CodeEntryTask *task, s32 max, s32 cancelStep, s32 msg) {
    if (D_003063F8[0] & 0xF) {
        play_bank_sound_default(0xB, 0);
    }
    if (D_003063F8[0] & 1) {
        task->digits[task->cursor] = ((s16)max <= task->digits[task->cursor]) ? 0 : task->digits[task->cursor] + 1;
    } else if (D_003063F8[0] & 2) {
        task->digits[task->cursor] = (0 >= task->digits[task->cursor]) ? (s16)max : task->digits[task->cursor] - 1;
    } else if (gMenuPad[0] & 4) {
        task->cursor = (0 >= task->cursor) ? 0 : task->cursor - 1;
    } else if (gMenuPad[0] & 8) {
        task->cursor = (task->cursor >= 3) ? 3 : task->cursor + 1;
    } else if (D_0048C020[0] & 0x20) {
        task->step++;
        play_bank_sound_default(0xC, 0);
        return;
    } else if (D_0048C020[0] & 0x10) {
        task->step = cancelStep;
    }
    CodeEntry_RedrawLine(task);
    display_indexed_task_message_without_extra_parameter_candidate(msg, 1);
    display_at_most_two_resource_pointer_lines_at_coordinates_candidate(D_0070E2A4, 1, 1, 0x50, 0x198);
}

/* Redraws the four-digit code line: the digit under the cursor in the selected style, each digit as its character.
   File 1 only. */
void CodeEntry_RedrawLine(CodeEntryTask *task) {
    u16 code;
    u16 base;
    s32 i;
    CodeLine *line = D_0070E2A4[0];

    for (i = 0; i < 4; i++) {
        line->cell[i].style = i == task->cursor ? 0x31 : 0x37;
        base = (u16)(D_0023A820 << 8) | D_0023A821;
        code = base + (u8)task->digits[i];

        line->cell[i].hi = code >> 8;
        line->cell[i].lo = code;
    }
}

/* Runs the text of a special item: asks for confirmation with the item's name and prompts shown; on yes it notes
   the item among those collected and deactivates it.
   File 1 only. */
void update_item_text_task(ItemTextTask *task) {
    ItemTextData *d = &task->data;
    char text[0x100];
    DrawObjFull *player;
    char *name;

    set_callback_cancel_phase((u8 *)task, 3, 1);
    if (D_0048C01D[0] != 0) {
        task->step = 3;
    }
    task->unk3 = 3;
    player = &gPlayers[gGamePlayerNo[0]];
    switch (task->step) {
    case 0:
        task->step = 1;
        initialize_confirmation_selection_and_register_draw_callback_candidate(task, 1);
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(task, 2, 3);
        display_two_cached_confirmation_strings(1);
        name = func_006AB9D0(d->itemId);
        if (name != NULL) {
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
            /* SLES_515.89 puts the prompt before the name. */
            sprintf(text, (char *)D_00709CB0, get_interaction_prompt_string(0x1D), name);
#else
            sprintf(text, (char *)D_00709CB0, name, get_interaction_prompt_string(0x1D));
#endif
        }
        create_text_message_unless_suppressed(0, 0x50, 0x17C, 1, 0x18, text);
        create_text_message_unless_suppressed(0, 0x50, 0x198, 1, 0x18, get_interaction_prompt_string(0x1E));
        Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 5);
        gPlayers[gGamePlayerNo[0]].reactionPending = 2;
        break;
    case 2:
        D_0048BE02[D_0048AEA9[0]] = d->itemId;
        D_0048AEA9[0]++;
        d->target->unk3C = 0;
        task->step = 3;
        TimedText_ShowMode2WithPriority(0x1F, 0x3C, 2);
        break;
    case 3:
        Actor_QueueReaction(player, 0);
        Job_Clear(task);
        break;
    }
}

#pragma push

#pragma optimization_level 4

/* Copies the local matrices and scales of o's bones that motion layer layer moves into the
   second skeleton (model unk4). */

/* Copies the bones that one motion track moves from a character's first skeleton to its second.
   Both games. */
void Char_CopyMotionTrackBones(DrawObjFull *o, u16 layer) {
    u8 i;
    Slot1468 *m;
    FlBone **src;
    FlBone **dst;

    m = (Slot1468 *)o->model;
    dst = (FlBone **)m->unk4;
    src = (FlBone **)m->blocks;
    if (*dst == NULL) {
        return;
    }
    for (i = 0; i < m->nblocks; i++) {
        if (layer == src[i]->layer) {
            flmatCopy(dst[i]->local[0], src[i]->local[0]);
            dst[i]->cur[0][0] = src[i]->cur[0][0];
            dst[i]->cur[0][1] = src[i]->cur[0][1];
            dst[i]->cur[0][2] = src[i]->cur[0][2];
        }
    }
}

#pragma pop

/* Notes which motion set a motion comes from: the shared set or the character's own, the character's number
   (players) or 10 (NPCs), or another character's (the one it follows or the one that hit it).
   Both games. */
void Char_NoteMotionSource(DrawObjFull *o, u8 set) {
    u8 a = 0;
    u8 b = 0;
    DrawObjFull *p;

    switch (set) {
    case 0:
    case 1:
        b = (u8)o->motionGroup != 0;
        break;
    case 2:
        switch (o->type) {
        case 0:
            b = o->character + 2;
            break;
        case 1:
            b = 10;
            break;
        }
        break;
    case 3:
    case 4:
    case 5:
        break;
    case 6:
    case 7:
    case 8:
        p = FIELD(o, DrawObjFull *, CHR_VER(0xB24, 0xB3C));
        if (p != NULL) {
            b = p->kind;
            a = 0xFF;
        }
        break;
    case 9:
    case 10:
    case 11:
        p = Char_Get(o->hitterType, o->hitterIndex);
        if (p != NULL) {
            b = p->kind;
            a = 0xFF;
        }
        break;
    case 12:
    case 13:
    case 14:
        p = Char_Get(o->hitterOwnerType, o->hitterOwnerIndex);
        if (p != NULL) {
            b = p->kind;
            a = 0xFF;
        }
        break;
    }
    o->motionSource = a;
    o->motionSourceArg = b;
}

/* Unpacks motion reference m (set 0xF: the character's own entry, m's last number on).
   Both games. */
void Char_UnpackMotionRef(DrawObjFull *o, MotInfo *info, MotRef *m) {
    info->set = (((u8 *)m)[0] & 0xF0) >> 4;
    if (info->set == 0xF) {
        switch (o->type) {
        case 0:
            m = &D_006F2780[(u16)m->v[3] + o->character];
            info->set = (((u8 *)m)[0] & 0xF0) >> 4;
            break;
        case 1:
            m = &D_006F2780[(u16)m->v[3] + o->unk4[0]];
            break;
        }
    }
    if (o->type == 1) {
        switch (info->set) {
        case 2:
        case 0xF:
            info->set = 1;
            break;
        }
    }
    info->unk3 = (((u8 *)m)[2] & 0xF0) >> 4;
    info->unk4 = ((u8 *)m)[2] & 0xF;
    info->unk2 = ((u8 *)m)[0] & 0xF;
    info->unk5 = (((u16)m->v[2] & 0xF000) >> 8) | (((u16)m->v[3] & 0xF000) >> 12);
    info->frame1 = (u16)m->v[2] & 0xFFF;
    info->frame0 = (u16)m->v[3] & 0xFFF;
    info->unk6 = ((u8 *)m)[3];
    info->unk2 = ((info->unk2 & 0xC) << 3) | ((info->unk2 & 3) << 1);
}

/* Returns the motion reference for a motion id: ids from 0x1000 are plain, from 0x2000 depend on the held weapon
   and the character's condition, from 0x3000 on its condition alone. Poison or bleeding counts as condition 3 and
   one status flag as condition 0 (the flag numbers differ in the two games).
   Both games. */
MotRef *Char_GetMotionRef(DrawObjFull *o, s32 id) {
    u16 n;
    u8 cond = o->condition;
    u16 *tbl;
    u16 x;

    if (o->status & VER(0x18, 0x8)) {
        cond = 3;
    }
    if (o->status & VER(0x20, 0x40)) {
        cond = 0;
    }
    x = id;
    n = x & 0xFFF;
    switch ((u16)((x & 0xF000) >> 12)) {
    default:
        return D_006F2780;
    case 1:
        return &D_006F2780[D_006F26D0[n]];
    case 2:
        if ((u16)o->weaponKind != 0) {
            tbl = D_006F1980[D_006E5944[(u16)o->weaponKind].heavy];
        } else {
            tbl = D_006F1980[0];
        }
        return &D_006F2780[tbl[n * 4 + cond]];
    case 3:
        return &D_006F2780[D_006F2250[n][cond]];
    }
}

/* Returns the motion file for a motion set number: the character's own three sets, or those of another character
   (the one it follows or the one that hit it).
   Both games. */
void *Char_GetMotionSet(DrawObjFull *o, s8 set) {
    void *r;
    DrawObjFull *p;

    Char_NoteMotionSource(o, set);
    switch (set) {
    case 0:
    case 1:
    case 2:
        r = o->motions[set];
        if (o->type == 1) {
            r = o->motions[1];
        }
        break;
    case 3:
    case 4:
    case 5:
        r = o->motions[(u32)(set - 3)];
        break;
    case 6:
    case 7:
    case 8:
        p = FIELD(o, DrawObjFull *, CHR_VER(0xB24, 0xB3C));
        if (p == NULL) {
            return NULL;
        }
        r = p->motions[(u32)(set - 6)];
        break;
    case 9:
    case 10:
    case 11:
        p = Char_Get(o->hitterType, o->hitterIndex);
        if (p == NULL) {
            return NULL;
        }
        r = p->motions[(u32)(set - 9)];
        break;
    case 12:
    case 13:
    case 14:
        p = Char_Get(o->hitterOwnerType, o->hitterOwnerIndex);
        if (p == NULL) {
            return NULL;
        }
        r = p->motions[(u32)(set - 12)];
        break;
    }
    return r;
}

/* The length in frames of motion id's first motion track (which 0) or second one (1).
   Both games. */
f32 Char_GetMotionEndFrame(DrawObjFull *o, s32 id, u16 which) {
    MotInfo info;
    MotRef m;
    u16 f;
    MotionSet *set;

    m = *Char_GetMotionRef(o, id);
    Char_UnpackMotionRef(o, &info, &m);
    switch (which) {
    case 0:
        f = info.frame0;
        break;
    case 1:
        f = info.frame1;
        break;
    }
    set = Char_GetMotionSet(o, info.set);
    if (set == NULL) {
        return 0.0f;
    }
    return flGetMotionSetTime(set->anims[MOT_SLOT(set, f) + which]);
}

/* The frame that motion id's first motion track (which 0) or second one (1) loops back to; 0 when it does not loop.
   Both games. */
f32 Char_GetMotionLoopFrame(DrawObjFull *o, s32 id, u16 which) {
    MotInfo info;
    MotRef m;
    f32 len = 0.0f;
    u16 f;
    MotionSet *set;

    m = *Char_GetMotionRef(o, id);
    Char_UnpackMotionRef(o, &info, &m);
    switch (which) {
    case 0:
        f = info.frame0;
        break;
    case 1:
        f = info.frame1;
        break;
    }
    set = Char_GetMotionSet(o, info.set);
    if (set == NULL) {
        return 0.0f;
    }
    flGetMotionSetLoopInfo(set->anims[MOT_SLOT(set, f) + which], &len);
    if (len < 0.0f) {
        len = 0.0f;
    }
    return len;
}

/* Where a motion track is in motion id, mapped from the frames of the motion it is playing onto the frames of
   motion id (from its loop frame to its end frame).
   Both games. */
f32 Char_MapFrameToMotion(DrawObjFull *o, s32 id, u16 which) {
    s32 off;
    f32 end;
    f32 a;
    f32 t;
    f32 begin = ((MotLayer *)((u8 *)o + 0x1E4))[which].begin;
    f32 b;

    off = which << 5;
    if ((*(MotLayer *)(off + (s32)o + 0x1E4)).frame < begin) {
        t = 0.0f;
    } else {
        t = (*(MotLayer *)(off + (s32)o + 0x1E4)).frame - begin;
    }
    end = (*(MotLayer *)((which << 5) + (s32)o + 0x1E4)).end;
    a = Char_GetMotionLoopFrame(o, id, which);
    b = Char_GetMotionEndFrame(o, id, which);
    if (end - begin <= 0.0f) {
        return 0.0f;
    }
    return a + t * (b - a) / (end - begin);
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/motions_shots_and_room_part_tasks_port_f2.c. */
/* Starts motion id on a character from the start frame a, blending over b frames; some weapon, condition and
   character cases start a different motion first.
   File 1 only. */
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b) {
    MotState save;
    MotRef m;
    s16 alt;
    s32 flags = o->flags;

#ifdef VERSION_F2
    if ((o->status & 0x20) && func_005A4AB0(o) != 0) {
#else
    if ((o->status & 0x80) && Char_StartOverrideMotion(o) != 0) {
#endif
        return;
    }
    o->prevCondition = o->condition;
    if (o->status & 8) {
        o->prevCondition = 3;
    }
    o->motion = id;
    switch (id) {
    case 0x2050:
    case 0x2051:
        if (D_006E5944[(u16)o->weaponKind].heavy == 1 && o->condition < 2) {
            m = *Char_GetMotionRef(o, (u16)id);
            APPLY_MOTION(o, &m, a, b);
            if (flags & 2) {
                o->flags |= 2;
            }
            Char_StartMotion(o, 0x2002, 0.0f, 10.0f);
            o->unk204[0xC] = 1;
            o->motion = id;
            return;
        }
        if (o->condition == 1) {
            save = *(MotState *)o->unk204;
            o->condition = 0;
            alt = id == 0x2050 ? 0x200C : 0x200D;
            m = *Char_GetMotionRef(o, (u16)alt);
            APPLY_MOTION(o, &m, a, b);
            o->condition = 1;
            if (((u16 *)&save)[7] == 0x82) {
                *(MotState *)o->unk204 = save;
                return;
            }
            m = *Char_GetMotionRef(o, (u16)id);
            if (flags & 2) {
                o->flags |= 2;
            }
            APPLY_MOTION(o, &m, a, b);
            return;
        }
        m = *Char_GetMotionRef(o, (u16)id);
        APPLY_MOTION(o, &m, a, b);
        return;
    case 0x2003:
        if (o->character == 5 && a < 1.0f && D_006E5944[(u16)o->weaponKind].heavy == 1 && o->condition < 2) {
            m = *Char_GetMotionRef(o, (u16)id);
            APPLY_MOTION(o, &m, 62.0f, b);
            return;
        }
        break;
    }
    m = *Char_GetMotionRef(o, (u16)id);
    APPLY_MOTION(o, &m, a, b);
}

/* Starts motion reference m on a character and records its id (the reference's last number) as the character's
   current motion.
   Both games. */
void Char_StartMotionRef(DrawObjFull *o, MotRef *m, f32 a, f32 b) {
    o->motion = ((u16 *)m->v)[3];
    APPLY_MOTION(o, m, a, b);
}

#ifndef VERSION_F2
typedef struct {
    f32 frame;
    f32 end;
    f32 begin;
    u8 unkC;
    s8 flags;
    u16 motion;
    u8 unk10[0x20 - 0x10];
} ApplyTrackView;

typedef struct {
    u8 pad0[2];
    u8 type;
    u8 kind;
    u8 unk4[0x34 - 4];
    void *model;
    u8 pad38[0x1A8 - 0x38];
    s32 unk1A8;
    f32 unk1AC[4];
    u8 pad1BC[0x1E4 - 0x1BC];
    ApplyTrackView tracks[5];
    u8 pad284[CHR(0xB98) - 0x284];
    u8 character;
    u8 motionGroup;
    u8 padB9A[CHR(0xBA4) - (CHR(0xB98) + 2)];
    u32 flags;
    u8 padBA8[CHR(0xCB2) - (CHR(0xBA4) + 4)];
    u8 unkCB2;
    u8 padCB3[0xCB8 - 0xCB3];
    MotMove *unkCB8;
    u8 padCBC[0xCC8 - 0xCBC];
    f32 unkCC8[3];
    u8 padCD4[0xCE2 - 0xCD4];
    u8 motionPassed;
    u8 motionMark;
} ApplyMotView;

/* Starts motion reference m on a character: sets its move per frame and the motions of its tracks.
   File 1 only. */
#pragma push
#pragma optimization_level 4 /* match: -O4,s hoists info.frame0/frame1 addresses into $s1/$s2 before the loop */
#pragma optimize_for_size on
void Char_ApplyMotionRef(DrawObjFull *obj, MotRef *m, f32 a, f32 b) {
    ApplyMotView *o = (ApplyMotView *)obj;
    MotInfo info;
    s32 *t30;
    MotMove **t50;
    void *set;
    u32 i;
    s8 *p;

    Char_UnpackMotionRef(obj, &info, m);
    switch (o->type) {
    case 0:
        t30 = D_006E7C30[o->character];
        t50 = D_006E7C50[o->character];
        break;
    case 1:
        t30 = D_006E7C30[o->unk4[0]];
        t50 = D_006E7C50[o->unk4[0]];
        break;
    }
    o->unk1A8 = (s32)&t30[info.unk3];
    o->unkCB8 = t50[info.unk4];
    o->unkCC8[0] = o->unkCB8->v[0] - o->unk1AC[0];
    FIELD(o, f32, CHR(0xCCC)) = o->unkCB8->v[1] - o->unk1AC[1];
    FIELD(o, f32, CHR(0xCD0)) = o->unkCB8->v[2] - o->unk1AC[2];
    o->unkCB2 = t50[info.unk4]->frames;
    if (o->unkCB2 != 0) {
        o->unkCC8[0] /= (u32)o->unkCB2;
        FIELD(o, f32, CHR(0xCCC)) /= (u32)o->unkCB2;
        FIELD(o, f32, CHR(0xCD0)) /= (u32)o->unkCB2;
    } else {
        *(Vec4 *)o->unk1AC = *(Vec4 *)o->unkCB8->v;
    }
    for (i = 0; i < 2; i++) {
        p = &o->tracks[i].flags;
        if (*p & 0x80) {
            *p &= 0x7F;
        } else {
            switch (i) {
            case 0:
                if (info.frame0 != 0) {
                    *p = 0;
                }
                break;
            case 1:
                if (info.frame1 != 0) {
                    *p = 0;
                }
                break;
            default:
                *p = 0;
                break;
            }
        }
    }
    if (info.unk2 != 0) {
        Char_OrMotionTrackEvents(obj, info.unk2);
    }
    set = Char_GetMotionSet(obj, info.set);
    if (set == NULL) {
        return;
    }
    if (o->type == 0 && (o->motionPassed & 0x20)) {
        b += D_0023A8E0;
    }
    if (o->flags & 2) {
        o->flags &= ~2;
        b = 0.0f;
    }
    configure_actor_animation_track_candidate(
        obj, set, info.frame1, info.frame1 != 0 ? a : o->tracks[1].frame, b, 1);
    configure_actor_animation_track_candidate(
        obj, set, info.frame0, info.frame0 != 0 ? a : o->tracks[0].frame, b, 0);
    o->tracks[1].motion = info.frame1;
    o->tracks[0].motion = info.frame0;
    find_and_clear_animation_track_links(FIELD(o->model, void *, 0x820), 2);
    find_and_clear_animation_track_links(FIELD(o->model, void *, 0x820), 3);
    find_and_clear_animation_track_links(FIELD(o->model, void *, 0x820), 4);
    memset(&o->tracks[2], 0, 0x20);
    memset(&o->tracks[3], 0, 0x20);
    memset(&o->tracks[4], 0, 0x20);
    configure_actor_animation_track_candidate(obj, set, info.frame1, a, b, 2);
    configure_actor_animation_track_candidate(obj, set, info.frame1, a, b, 3);
    configure_actor_animation_track_candidate(obj, set, info.frame1, a, b, 4);
    if (o->type == 0) {
        o->motionMark = o->motionGroup != 0 ? info.unk6 : info.unk5;
        o->motionPassed = 0;
    }
}
#pragma pop
#endif

/* Takes the root bone's forward move out of the step motions into the character's own step distance (0 to 10), for
   motion 0x67 while it runs; other characters get 10. File 2 keeps the bone's last travel at 0xCEC.
   Both games. */
void Char_TakeStepMove(DrawObjFull *o) {
    StepView *v = (StepView *)o;
    FlBone *root = (FlBone *)o->model->unk828;
    f32 z = root->local[3][2];
    f32 *t = root->local[3];

    if (o->character != 0) {
        if (!(v->move < 10.0f)) {
            v->move = 10.0f;
        }
        return;
    }
    switch (v->motion) {
    case 0x65:
        break;
    case 0x67:
        if (v->flags & 0x20) {
            break;
        }
        if (!(v->pos <= v->end)) {
            break;
        }
        if (v->pos < 3.0f - (gOptions.halfRate != 0 ? 1 : 2)) {
            v->start = z;
        }
        if (v->flags & 2) {
            break;
        }
        z -= v->start;
        v->start = t[2];
        t[2] = 0.0f;
        v->move += z;
        if (!(v->move < 10.0f)) {
            v->move = 10.0f;
        }
        if (v->move < 0.0f) {
            v->move = 0.0f;
        }
        break;
    }
}

/* Clears the queue of character requests and the push walls.
   Both games. */
void Char_ClearRequestsAndPushWalls(void) {
    CharRequest_ClearQueue();
#ifdef VERSION_F2
    clear_push_walls();
#else
    clear_push_walls();
#endif
}

/* Clears the queue of character requests.
   Both games. */
void CharRequest_ClearQueue(void) {
    D_0023BD94 = 0;
    memset(D_00386650, 0, sizeof(D_00386650));
}

/* Makes effect 84 at an offset on a matrix (at its origin when the offset is NULL).
   Both games. */
void Effect_Spawn54AtOffset(void *m, f32 *ofs) {
    f32 v[3] = {0.0f, 0.0f, 0.0f};

    if (ofs != NULL) {
        *(Vec3 *)v = *(Vec3 *)ofs;
    }
    Effect_Spawn(m, v, 0, 0x54, 0, 0x1A193, Eff_StepFacingParts);
}

/* Every fifth or sixth call, makes effect 128 within 25 units of a randomly picked one of ten parts of an enemy's
   model.
   Both games. */
void Enemy_SpawnEffect80OnBody(Thing *t) {
    f32 v[3];
    u8 **node;

    s32 n = (u8)(t->hasGoal + 1);

    t->hasGoal = n;
    if (((u16)random_number(1) & 1) + 4 < n) {
        t->hasGoal = 0;
        node = (u8 **)((u8 *)t->model + 0x820);
        node += D_006D7E00[random_number(1) % 10];
        v[0] = *(f32 *)(*node + 0x30) + ((s32)(random_number(1) % 50) - 25.0f);
        v[1] = *(f32 *)(*node + 0x34) + ((s32)(random_number(1) % 50) - 25.0f);
        v[2] = *(f32 *)(*node + 0x38) + ((s32)(random_number(1) % 50) - 25.0f);
        Effect_SpawnStandard(NULL, v, 0, 0x80, 0, 0x1A193);
    }
}

/* Tells whether the floor found 200 units above a character is of kind 0x81 and the character is at or below its
   height.
   Both games. */
s32 test_actor_below_surface_type81_query(DrawObjFull *o) {
    f32 p[3];
    u8 kind;

    p[0] = o->pos[0];
    p[1] = 200.0f + o->pos[1];
    p[2] = o->pos[2];
    p[1] = Coll_GetFloorHeight(p, &kind, 0x81);
    if (kind == 0x81) {
        if (o->pos[1] <= p[1]) {
            return 1;
        }
    }
    return 0;
}
