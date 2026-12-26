/* FILE 2 ONLY | game > not sorted yet > motions_shots_and_room_part_tasks_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* GAME.BIN: how characters start and read their motions (animations), the shots their weapons fire, and the room
 * jobs that move room parts. A catch-all file whose subjects are not split yet.
 *
 * Motions: Char_StartMotion starts a motion by id, Char_StartMotionRef by reference; Char_ApplyMotionRef does the
 * work; Char_GetMotionRef, Char_GetMotionSet, Char_GetMotionEndFrame, Char_GetMotionLoopFrame and
 * Char_MapFrameToMotion read the motion tables.
 *
 * Shots: Shot_Fire starts one; Shot_Update runs one a frame and calls one function per kind (0 to 22 and 100 to 104;
 * File 1 has fewer kinds).
 *
 * Tasks that move room parts: Task_ShakeRoomPartByCounter, Task_TurnRoomPartByCounter, Task_MoveFourRoomParts; the
 * code lock Task_RunCodeEntry (with CodeEntry_RedrawLine) and the special item's text update_item_text_task.
 *
 * Games: Both games.
 * Versions: Japanese. */

#include "common.h"
#include "motion_ref.h"
MotRef *Char_GetMotionRef(void *o, s32 id);
#include "world_state.h"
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
#include "model_slot_curve.h"
#include "actord.h"
#include "actor_motion_step.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "collection_f2.h"
#include "crow_actions.h"
#include "effect_parts.h"
#include "lift_zone.h"
#include "game_effects_pool_decls.h"
#include "game_flow_flags_and_messages_decls.h"
#include "game_setup.h"
#include "sliding_model.h"
#include "game_partner_ai_decls.h"
#include "game_talk_speech_decls.h"
#include "game_player_decls.h"
#include "game_not_sorted_yet_decls.h"
#include "shots_and_room_part_tasks_decls.h"
#include "enums/condition.h"
#include "enums/character.h"
#include "enums/actor_type.h"
#include "motions_shots_decls.h"

extern u8 D_00386650[0x100];

void func_00550220(u8 opener, s32 doorId, DrawObjFull *o);
void Actor_PlaceAtSwitch();
s32 find_fixed_interaction_pose(u8 id, DrawObjFull *o, f32 *pos, s32 *angle);
#ifdef VERSION_F2
void clear_push_walls(void);
#endif

/* (0x44 bytes each, by DrawObjFull.unkCA8) */
typedef struct {
    u8 heavy;           /* 0x00: (1) a weapon with its own walk */
    u8 unk1[0x43];
} WeaponMot;

/* The motion state that a temporary start must not change (0x204-0x223). */
typedef struct {
    u32 w[8];
} MotState;

/* A move: its distance and its length in frames. */
typedef struct {
    f32 v[4];
    s32 frames;         /* 0x10 */
} MotMove;

typedef struct {
    f32 v[4];
} Vec4;

/* A character's motion layer (0x20 bytes from 0x1E4; cf. objmot_f2.c's ActorMotionTrack). */
typedef struct {
    f32 frame;          /* 0x00 */
    f32 end;            /* 0x04: the frame it ends on */
    f32 begin;          /* 0x08: the frame it began on */
    u8 unkC[0x20 - 0xC];
} CharMotionTrack;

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
    u8 unk4F0[0xCE4 - 0x4F0];
    f32 start;          /* 0xCE4 */
} StepView;


/* Fields of the room's items (0x3C bytes, gRoomItems) and the weapons (0x44, gWeapons) read through their own
   symbols. */
typedef struct {
    u8 *obj;            /* the item's thing (its muzzle at 0x200, its matrix at 0x1C0) */
    u8 pad[0x3C - 4];
} ItemActorRef;

typedef struct {
    u8 v;               /* 0x06: the sound it fires with */
    u8 pad[0x44 - 1];
} WeaponSound;

extern WeaponMot D_006E5944[];
extern u16 *D_006F1980[];       /* ids 0x2nnn: per weapon kind, four (by condition) each */
extern s32 *D_006E7C30[];       /* per character */
extern MotMove **D_006E7C50[];  /* per character */
extern u8 gWeapons[];         /* (WeaponMot entries, flags first) */
extern ItemActorRef D_003967EC[];
extern WeaponSound D_006E5946[];

s32 Char_StartOverrideMotion(DrawObjFull *o);
void Char_ApplyMotionRef(DrawObjFull *o, MotRef *m, f32 a, f32 b);
s32 configure_actor_animation_track_candidate(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend);
void Char_CopyMotionTrackBones(DrawObjFull *o, u16 layer);
void attach_contact_descriptor_from_three_banks_to_owner_packet(DrawObjFull *o, u8 a, s32 b);
void Shot_Fire(DrawObjFull *o, Mat44 *m, f32 *pos, u8 item);
void func_00341EB0(void*);       /* (SUBMAIN.BIN) the shot's draw */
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
void func_00553990(Shot *s);
void Shot_FreeWhenHit(Shot *s);
void tick_rising_pose_work(Shot *s);
void Shot_FlyStraightThenReplace(Shot *s);
void Shot_StepDropBelowFloor(Shot *s);
void spawn_effect55_and_scene_position_response_then_count_down_hidden_pose_work(Shot *s);
void Effect_WalkOnFloorWithFollower(Shot *s);

#ifdef VERSION_F2
s32 Char_StartMotionGroup20();
void func_005A5000(DrawObjFull *o, MotRef *m, f32 a, f32 b, s32 slot); /* File 2's Char_ApplyMotionRef */
#define APPLY_MOTION(o, m, a, b) func_005A5000(o, m, a, b, 0xFF)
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
extern u8 D_0048C019[];
extern u8 gRoomCamerasCurrent[];
extern CodeLine *D_0070E2A4[];
extern ChildModes D_0023A81C;     /* 0, 1, 1, 0 */

void CodeEntry_EditDigitsAndRedrawLine(void *task, s32 limit, s32 value, s32 messageIndex);
u8 resolve_resource_byte_id_table32(u8 id);
void Job_Clear(void *j);
s32 Player_IsBusy(void);
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 id, u16 duration);
void initialize_confirmation_selection_and_register_draw_callback_candidate(void *task, s8 side);
void display_indexed_task_message_and_two_confirmation_strings_candidate(s32 message, u16 color);
void display_indexed_task_message_without_extra_parameter_candidate(s32 msg, u16 color);
void display_at_most_two_resource_pointer_lines_at_coordinates_candidate(void *lines, s32 a, s32 b, s32 x, s32 y);
s8 tick_confirmation_input_and_route_parent_task_phase_candidate(void *task, s8 yes, s8 no);
s32 compare_four_task_digit_bytes_against_code(void *task, u8 *code);
s32 TimedText_ShowMode0(u16 id, s32 frames);
void CameraJob_Finish(void *task);
s32 set_callback_cancel_phase(u8 *j, u8 v, s32 mode);
void display_two_cached_confirmation_strings(u16 color);
char *SpecialItem_CopyName(s32 id);
void create_text_message_unless_suppressed(s32 a, s32 b, s32 c, s32 d, s32 e, char *f);
typedef struct Obj250L Obj250L;
void CodeEntry_RedrawLine(CodeEntryTask *task);
void CharRequest_ClearQueue(void);

/* Finds where a character must stand, and which way it must face, to use door or stand place number `id` (a "pose"
   here is a fixed place and heading a character takes up, such as in front of a door): numbers from 0x10 on are
   fixed places (find_fixed_interaction_pose), lower ones are the room's doors (Zone_FindEnemyTargetPose, not named yet).
   Answers 0 when there is no such place. Enemies call it when they walk to a door or come through one
   (Thanatos_WalkToDoorStep, AlphaHunter_ComeThroughDoor and others).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
#if 0
s32 resolve_interaction_pose_through_two_id_banks_candidate(u8 id, DrawObjFull *o, f32 *pos, s32 *angle) {
    if (id >= 0x10) {
        return find_fixed_interaction_pose(id - 0x10, o, pos, angle);
    }
    return Zone_FindEnemyTargetPose(id, o, pos, angle);
}
#endif

/* Starts a character at a door or a stand place, by `mode`: 1 and 5 walk it through door `id` (func_00550220,
   not named yet), 2 puts it at stand place `id` (Actor_PlaceAtSwitch), 4 places it at lift `id`
   (Zone_PlaceActorAtLift), 0 and 3 do nothing. Enemies call it when they appear at a door or a stored place
   (AlphaHunter_StepDoor, AlphaHunter_AppearAtStoredPlace and others); the player sees the enemy come in.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
#if 0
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
        Actor_PlaceAtSwitch(id, o);
        break;
    case 4:
        Zone_PlaceActorAtLift(id, o);
        break;
    }
}
#endif

/* Looks up one of the room's 3D models (a door, a shelf; by its model number `v`) in the room's list of 16 parts that
   scripts can move (the list sits at 0x8000 in the room script's data) and answers its place in the list, or 0xFF
   when it is not there. Called when a door light or a door's own animation starts (Task_PlaceDoorLight,
   start_door_slot_program_for_character) and by RoomCamera_RunItemOrDoorView.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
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
#endif

/* A character fires or swings its held weapon (`item`): a shot (the short-lived object that carries the attack)
   starts and the weapon's sound plays. Runs on the attack frame of a firing or swinging animation (MotEvent_Attack),
   so you see the flash and hear the shot. Only a character in the room on screen fires, and only when a shot is free
   (64 in the pool). The kind of shot comes from the item's and the weapon's marks (which weapons carry which marks is
   not listed here):
   - item mark 0x1000000: kind 9, at the item's own muzzle, until it ends itself;
   - weapon mark 0x10000 or 0x400: kind 2, at the item's muzzle, following it (Effect_FollowHeldItemMuzzle), until it
     ends itself;
   - weapon mark 0x10: kind 1, a swing (replace_resource_pose_descriptor_after_initial_visible_phase_or_end_contact_effect), for 3 frames (a tenth of a second);
   - weapon mark 0x100000: kind 0xF, a shot that flies straight (Shot_FlyStraightThenReplace), keeping the weapon's
     number, until it ends itself;
   - any other: kind 0 at `pos`, turned by `m`, for 1 frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void Shot_Fire(DrawObjFull *o, Mat44 *m, f32 *pos, u8 item) {
    s8 w = func_00584800(item);
    Shot *s;
    ItemActorRef *h;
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
    o->unkF4[0x115 - 0xF4] &= ~1; /* the character's byte 0x115, mark 1 off (what it does is not known yet) */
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
#endif

#ifdef VERSION_F2
/* Makes a shot for a character in the room on screen, mostly an enemy's spit or thrown attack (Caterpillar_SpitShot,
   GiantSpider_SpitSlowStep, Enemy_FireShotAtFrame and others): it starts at `pos`, facing by the angles `rot` and the
   turn `matrix`, and lasts 180 frames (6 seconds) unless it ends sooner. `item` (0 to 10) picks a row of the enemy
   shot table D_006D56A0: its kind, a second number kept at 0x30 (what it does is not known yet) and its sound;
   `weapon` is kept in it. Does nothing for a character in another room, an item past 10, or when no shot is free.
   File 1's copy is in effect_and_shot_tasks_f1.c.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Shot_Create(DrawObjFull *owner, f32 *matrix, f32 *pos, s16 *rot, s32 item, s32 weapon) {
    Shot *s;

    if (owner->room == gOptions.room && (u8)item < 11 && (s = Shot_Alloc(1)) != NULL) {
        s->active = 1;
        s->type = 9;
        s->item = item;
        s->kind = D_006D56A0[(u8)item][0];
        s->weapon = weapon;
        s->unk30 = D_006D56A1[(u8)item][0];
        s->update = Shot_Update;
        s->draw = func_00341EB0;
        s->owner = owner;
        s->owner2 = owner;
        s->unk31 = 0x40 - gFreeShotCount;
        s->life = 0xB4;
        *(Vec3 *)s->pos = *(Vec3 *)pos;
        *(Rot4 *)s->rot = *(Rot4 *)rot;
        s->mtx = *(Mat44 *)matrix;
        s->unkC4 = 0;
        s->unkC0 = 0;
        s->unkC8 = 0;
        attach_contact_descriptor_from_three_banks_to_owner_packet((DrawObjFull *)s, D_006D56A2[(u8)item][0], 1);
    }
}
#endif

/* Shot_Create without the sound: the G-mutant's cues use it (GMutant_RunPendingCues). The shot lasts 180 frames (6
   seconds). The code is shared in form with File 1's copy: the VER() test picks File 2's item test (item 0 to 10),
   and the line marked "File 1 only" below is left out of this File 2 build, so File 2 keeps the table's kind as it is.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Shot_CreateSilent(DrawObjFull *owner, f32 *matrix, f32 *pos, s16 *rot, s32 item, s32 weapon) {
    Shot *s;

    if (owner->room == gOptionsRoom[0] && VER_LABEL(1, (u8)item < 11)) {   /* File 2 also checks the item */
        if ((s = Shot_Alloc(1)) != NULL) {
            s->active = 1;
            s->type = 9;
            s->item = item;
            s->kind = D_006D56A0[(u8)item][0];
#ifndef VERSION_F2
            s->kind += 6;   /* File 1 only: never built in this File 2 file */
#endif
            s->weapon = weapon;
            s->unk30 = D_006D56A1[(u8)item][0];
            s->update = Shot_Update;
            s->draw = func_00341EB0;   /* File 2's, at its own address */
            s->owner = owner;
            s->owner2 = owner;
            s->unk31 = 0x40 - gFreeShotCount;
            s->life = 180;
            *(Vec3 *)s->pos = *(Vec3 *)pos;
            *(Rot4 *)s->rot = *(Rot4 *)rot;
            s->mtx = *(Mat44 *)matrix;
            s->unkC4 = 0;
            s->unkC0 = 0;
            s->unkC8 = 0;
        }
    }
}
#endif
#endif


#ifdef VERSION_F2
void Char_ShowAtActionStart(Shot *s);

void Effect_FollowHeldItemMuzzleF2(Shot *s);

void func_00553460(Shot *s);

void Shot_LinkEffectUntilHit();

void func_00553FE0(Shot *s);

void func_005540D0(Shot *s);

void func_005541A0(Shot *s);

void func_00554250(Shot *s);

void func_005542A0(Shot *s);

/* One frame of a shot, every frame while it is live (its update hook, set by Shot_Fire, Shot_Create and the other
   shot makers): counts its life (in frames, 30 a second) down and gives the shot back to the pool when it reaches
   0; otherwise runs the function for its kind (s->kind), which moves and draws it. A life of -1 never runs out in
   play: such shots end themselves.
   The kinds: 0 and 3 to 5 show it as its owner's action starts (Char_ShowAtActionStart); 1 a melee swing
   (replace_resource_pose_descriptor_after_initial_visible_phase_or_end_contact_effect); 2 a shot that follows the held item's muzzle; 6 a falling pose (a body part or item that
   tumbles); 9, 17, 21, 22 and 101 to 104 not named yet; 11, 13 and 16 rising and falling poses; 12 a pose thrown in an
   arc; 14 hold, then end; 15 fly straight, then become another shot; 18 drop below the floor; 19 move back, then count
   down; 20 the orange light; 7, 8 and 100 do nothing.
   Name: worked out from what it does.
   How the games differ: File 2's kinds 0 and 3 to 5 use Char_ShowAtActionStart and kind 9 func_00553460; File 2
   drops kind 10 and adds 21, 22 and 101 to 104. File 1's copy is the next definition.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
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
        Shot_LinkEffectUntilHit(s);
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
#endif
#else
/* File 1's copy of Shot_Update: one frame of a shot, every frame while it is live. Counts its life (frames, 30 a
   second) down and frees the shot at 0, else runs the function for its kind: kinds 0 and 3 to 5 show it on its
   first frame (Shot_ShowOnFirstFrame), 10 frees it when it hits, 100 walks it along the floor; 7 and 8 do nothing.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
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
        func_005539F0(s);

        break;

    case 10:
        Shot_FreeWhenHit(s);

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
#endif

/* A room part that shakes while one of the room's counters (gRoomCounters[row][col]) is above 0: you see it jolt,
   with a sound, each time the counter changes, and, while it is still, now and then on its own (a 1 in 128 chance
   each frame). When the counter drops to 0 the part settles; 34 frames later (about a second at 30 a second) the
   task sets its event flag (`flag`) and ends. A room script starts it as a job of Outbreak or Hellfire (kind 3 of
   their job table D_006D5CD0, run by dispatch_scenario_task_by_session_owner); it then runs every frame until it clears itself.
   The child task (RoomPart_TurnXOnSignal) moves the part; this task tells it what to do through its mode (byte 4: 0
   jolt, 1 settle, 2 a small jolt, 3 keep still) and its busy mark (byte 0xB).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Task_ShakeRoomPartByCounter(WatchTask *task) {
    Room *room = &D_00470090;
    WatchData *d = &task->data;
    WatchChild *child;
    s32 value;

    switch (task->step) {
    /* Step 0: note the counter and start the child that shakes the part (no child: end). */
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
    /* Step 1: the counter at 0 settles the part; a change jolts it; otherwise a 1 in 128 chance of a small jolt. */
    case 1:
        value = gRoomCounters[d->row][d->col];
        child = d->child;
        if (value <= 0) {
            task->step++;
            child->unkC = 0;
            child->unkE = 0;
            child->pose = room->partMtx[child->slot];
            bind_model_slot_to_external_pose_and_copy_current_pose(child->slot, &child->pose);
            child->unk4 = 1; /* mode: settle */
            child->unk8 = 1; /* (what this does is not known yet) */
            child->unkB = 1; /* busy */
            request_bank2_sound_remapped(NULL, 0x16 + (random_number(1) & 1));
        } else if (d->last != value) {
            child->unkC = 0;
            child->unkE = 0;
            child->pose = room->partMtx[child->slot];
            bind_model_slot_to_external_pose_and_copy_current_pose(child->slot, &child->pose);
            child->unk4 = 0; /* mode: jolt */
            child->unkB = 1; /* busy */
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
    /* Step 2: wait 34 frames, set the event flag, end. */
    case 2:
        task->unk6--;
        if (task->unk6 == 0) {
            EvFlag_PutAsOurs(d->flag, 1);
            Job_Clear(task);
        }
        break;
    }
}
#endif

/* A room part that turns once each time one of the room's counters (gRoomCounters[row][col]) changes, with sound
   0x13. Event flags 0xC and 0xD (bank 6, bits 0x1000 and 0x2000 of its first word) force the counter to 0. When the
   counter is 0 and the part has stopped, the task sets its event flag (`flag`) and ends. A room script starts it as
   a job of Outbreak or Hellfire (kind 4 of their job table D_006D5CD0, run by dispatch_scenario_task_by_session_owner); it then runs every
   frame until it clears itself.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Task_TurnRoomPartByCounter(WatchTask *task) {
    WatchData *d = &task->data;
    WatchChild *child;
    u32 flags;
    s32 value;

    switch (task->step) {
    /* Step 0: note the counter and start the child that turns the part. */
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
    /* Step 1: the two event flags clear the counter; each change tells the child to turn once. */
    case 1:
        flags = D_0048AC10.flagBanks[6][0];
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
                child->unk10 = 1; /* turn once */
                child->unk12 = 1; /* busy until the turn is done */
                request_bank2_sound_remapped(NULL, 0x13);
            }
            d->last = gRoomCounters[d->row][d->col];
        }
        break;
    /* Step 2: once the child has stopped, set the event flag and end. */
    case 2:
        if (d->child->unk12 == 0 && task->unk6 == 0) {
            EvFlag_PutAsOurs(d->flag, 1);
            Job_Clear(task);
        }
        break;
    }
}
#endif

/* Four room parts slide in turn (RoomPart_SlideZWithAcks, one child task each), with sound 0x19 at the start and
   0x1A after the first two moves; 20 seconds after they finish it sets event flag 0x78 (120) and ends. Each child
   answers ("acknowledges") three times as it moves; the task counts the answers. The parts are the room's movable
   models with numbers `base` to `base` + 3; how each moves comes from D_0023A81C (0, 1, 1, 0: two move one way, the
   middle two the other; not confirmed). Which room and parts these are is not known yet. A room script starts it as a
   job of Outbreak or Hellfire (kind 13 of their job table D_006D5CD0, run by dispatch_scenario_task_by_session_owner); it then runs every
   frame until it clears itself.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Task_MoveFourRoomParts(HandshakeTask *task) {
    ChildModes modes = D_0023A81C;
    s16 i;
    s16 delay;
    HandshakeChild *child;
    HandshakeData *d = &task->data;

    switch (task->step) {
    /* Step 0: start the four children (each waits 4 seconds, 120 frames at 30 a second). */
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
    /* Steps 1 to 3: wait for each round of answers; a missing child counts as answered. */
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
    /* Step 4: after 20 seconds (600 frames) set event flag 0x78; step 5 ends. */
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
#endif

extern ChildModes D_0023A810;
extern u32 D_003938E8[];

/* Task_MoveFourRoomParts with the moves D_0023A810, which also holds a player flag while it runs and, between the
   first and second answers, turns on bit col + 28 of the room grid word D_003938E8 (the room's walk-grid marks; by
   its use, a part in the way blocks that square, not confirmed). At the end it clears the player flag and, for a job
   of kind 2, clears its event flag (0x78) again. A room script starts it as a job of Outbreak or Hellfire (kind 1 or
   2 of their job table D_006D5CD0, run by dispatch_scenario_task_by_session_owner); it then runs every frame until it clears itself.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Task_MoveFourRoomPartsWithGridBit(HandshakeTask *task) {
    ChildModes modes = D_0023A810;
    s16 i;
    s16 delay;
    HandshakeChild *child;
    HandshakeData *d = &task->data;

    switch (task->step) {
    /* Step 0: start the four children and hold the player flag. */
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
    /* Steps 1 to 3: wait for each round of answers; the grid bit is on between the first and second. */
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
    /* Step 4: after 20 seconds (600 frames) set event flag 0x78. */
    case 4:
        if (task->timer == 0) {
            task->step++;
            d->flag = 0x78;
            EvFlag_PutAsOurs(d->flag, 1);
        }
        task->timer--;
        break;
    /* Step 5: let the player go and end. */
    case 5:
        PlayerFlag_Put(FIELD(d, s32, 4), 0, FIELD(task, u8, 0x100));
        if (FIELD(task, u8, 2) == 2) {
            EvFlag_PutAsOurs(d->flag, 0);
        }
        Job_Clear(task);
        break;
    }
}
#endif

/* The four-digit code lock: the camera cuts to room camera 23 (0x17) and a yes/no question shows; on yes you pick four
   digits (0 to 9) with up/down and left/right. The right code sets the event flag `solved`, plays two sounds, lets
   the camera go at once and shows text 1 for 60 frames (2 seconds at 30 a second); the job itself waits 120 frames (4
   seconds) more, then ends (CameraJob_Finish frees the player). A wrong code shows text 0 for 2 seconds and ends.
   The code is one of four in D_006D5CC0, picked by world flags 0x21, 0x22 and 0x23 (bits 2, 4 and 8 of
   D_0048AC10.flags[1]; the last one set wins). The lock ends at once if our player is hit or busy (status bit
   0x20000, Player_IsBusy). While it checks and waits it sets gGame's map lock byte (0xB9, seen here as D_0048C019)
   to 3. A room script starts it as a job of Outbreak or Hellfire (kind 14 of their job table D_006D5CD0, run by
   dispatch_scenario_task_by_session_owner); it then runs every frame until it clears itself.
   Steps: 0 cut the camera and ask; 1 wait for yes (2) or no (6); 2 edit the digits; 3 check the code; 4 right code:
   wait, then end the camera job; 5 wrong code and 6 cancelled: let the camera go, free the player, end.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Task_RunCodeEntry(CodeEntryTask *task) {
    s32 sel;
    s16 n;

    /* Our player hit or busy: go straight to the end step. */
    if ((gPlayers[gGamePlayerNo[0]].status & 0x20000) ||
        Player_IsBusy()) {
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
    /* Pick the code for this game from the world flags, then compare the digits. */
    case 3:
        D_0048C019[0] = 3; /* gGame's map lock byte: 3 */
        sel = 0;
        if (D_0048AC10.flags[1] & 2) {
            sel = 1;
        }
        if (D_0048AC10.flags[1] & 4) {
            sel = 2;
        }
        if (D_0048AC10.flags[1] & 8) {
            sel = 3;
        }
        if (compare_four_task_digit_bytes_against_code(task, D_006D5CC0[sel]) == 1) {
            EvFlag_PutAsOurs(task->solved, 1);
            RoomCamera_ReleaseForced(); /* the camera goes back at once */
            task->step = 4;
            task->timer = 0x78; /* the job waits 120 frames (4 seconds) */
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
        D_0048C019[0] = 3; /* gGame's map lock byte: 3 */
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
#endif

/* Redraws the code lock's line of four digits: the digit under the cursor in the selected style (0x31), the others
   plain (0x37), each as the character for its digit: the font's code for the first digit (made from the two bytes
   D_0023A820 and D_0023A821) plus the digit. Task_RunCodeEntry and the digit editor call it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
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
#endif

/* Picking up a special item (a file): you are asked to confirm, with the item's name and the yes/no prompts; on yes
   the item joins the files you have collected (D_0048AC10.files), its pick-up point goes away, and text 0x1F shows
   for 60 frames (2 seconds at 30 a second). While the player is busy it waits (set_callback_cancel_phase); it ends early
   when the game's hold-everything mark is on (gGame's byte 0xBD, seen here as D_0048C01D). It holds the player still
   (reaction 5) while it asks. It starts when you touch a zone whose flag has mark 0x4000 (trigger_zones.c, while
   fewer than 8 are held); it runs every frame until it clears itself.
   Steps: 0 open the question; 1 wait for the answer (2 yes, 3 no); 2 keep the item; 3 free the player and end.
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2's twin is Item_RunTextTask (enemy_frames_and_small_tasks_f2.c), which files the
   item as a fact (D_00491166) in place of D_0048AC10.files.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void update_item_text_task(ItemTextTask *task) {
    ItemTextData *d = &task->data;
    char text[256];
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
        name = SpecialItem_CopyName(d->itemId);
        if (name != NULL) {
            sprintf(text, (char *)D_00709CB0, name, get_interaction_prompt_string(0x1D));
        }
        create_text_message_unless_suppressed(0, 0x50, 0x17C, 1, 0x18, text);
        create_text_message_unless_suppressed(0, 0x50, 0x198, 1, 0x18, get_interaction_prompt_string(0x1E));
        Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 5);
        /* 2: still waiting, but dropped if the player goes into another room (1 would not be) */
        gPlayers[gGamePlayerNo[0]].reactionPending = 2;
        break;
    case 2:
        D_0048AC10.files[D_0048AC10.fileCount] = d->itemId;
        D_0048AC10.fileCount++;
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
#endif

/* match: (kept this way to rebuild the original exactly) the next function is built with the compiler's level 4 of
   speed work (the #pragma lines), as the original was; without it 7 of its 57 words differ. */
#pragma push

#pragma optimization_level 4

/* Copies the bones that one animation layer moves (their turn and place) from a character's first skeleton to its
   second one (why a model keeps two is not known yet). Called when a character's animation moves its root bone (the
   bone the whole body hangs from): play_paired_related_actor_motion, and the viewers' Viewer_TakeRootDelta and
   consume_model_root_translation_delta.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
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
#endif

#pragma pop

/* Notes in the character where an animation set comes from, as two numbers (motionSource and motionSourceArg), so the
   game knows whose animations it is playing. Sets 0 and 1: only whether the character has an animation group (1 yes,
   0 no). Set 2: the shared set's number, the character's number + 2 for a player, 10 for a non-player character. Sets
   3 to 5: nothing (0, 0). Sets 6 to 8: the paired character, and sets 9 to 11 the one that hit it, 12 to 14 that one's
   owner: the other's kind, with 0xFF in the first number to mark "another character". Char_GetMotionSet calls it each
   time it picks a set.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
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
        case ACTOR_TYPE_PLAYER:
            b = o->character + 2;
            break;
        case ACTOR_TYPE_NPC:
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
        p = FIELD(o, DrawObjFull *, VER(0xB24, 0xB3C));
        if (p != NULL) {
            b = p->kind;
            a = 0xFF;
        }
        break;
    case 9:
    case 10:
    case 11:
        p = Char_Get(o->hitterType, o->hitterIndex); /* who did it, from its hit record */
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
#endif

/* Unpacks motion reference `m` (four two-byte numbers that describe one move) into `info`. Every animation start and
   length question calls it.
   - Its animation set (the high half of the first byte). Set 0xF points on to the character's own entry (m's last
     number plus the player's character number, or the NPC's model number).
   - A non-player character's set 2 or 0xF becomes set 1.
   - Its two layers' animation numbers (frame0, frame1: the low 12 bits of the last two numbers).
   - Its move entries (unk3 and unk4, from the third byte: which row of the character's move tables gives its
     movement), its event marks (unk2, from the first byte, spread into the layers' event bits), a mark from the top
     bits of the last two numbers (unk5) and the fourth byte (unk6); Char_ApplyMotionRef puts the last two into the
     player's motion mark.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void Char_UnpackMotionRef(DrawObjFull *o, MotInfo *info, MotRef *m) {
    info->set = (((u8 *)m)[0] & 0xF0) >> 4;
    if (info->set == 0xF) {
        switch (o->type) {
        case ACTOR_TYPE_PLAYER:
            m = &D_006F2780[(u16)m->v[3] + o->character];
            info->set = (((u8 *)m)[0] & 0xF0) >> 4;
            break;
        case ACTOR_TYPE_NPC:
            m = &D_006F2780[(u16)m->v[3] + o->unk4[0]];
            break;
        }
    }
    if (o->type == ACTOR_TYPE_NPC) {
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
#endif

/* Answers the motion reference (the record that says which animation to play) for motion id: ids 0x1nnn are the same
   for everyone, 0x2nnn depend on the held weapon's kind and the character's condition, 0x3nnn on the condition alone.
   Poison or bleeding counts as condition 3 (the fourth column, not named yet); one status mark (see below) counts as
   fine. Every motion start calls it.
   Name: worked out from what it does.
   How the games differ: The status bits differ: poison or bleeding is 0x18 in File 1 and 0x8 in File 2; the "count
   as fine" bit is 0x20 in File 1 and 0x40 in File 2 (what sets it is not known yet).
   Games: Both games.
   Versions: Japanese. */
#if 0
MotRef *Char_GetMotionRef(DrawObjFull *o, s32 id) {
    u16 n;
    u8 cond = o->condition;
    u16 *tbl;
    u16 x;

    if (o->status & VER(0x18, 0x8)) {
        cond = 3;
    }
    if (o->status & VER(0x20, 0x40)) {
        cond = CONDITION_FINE;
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
#endif

/* Answers the animation file (the set of animations) for set number `set`, or nothing (NULL) when that other
   character is gone. It notes the source first (Char_NoteMotionSource).
   - Sets 0 to 2: the character's own first to third set; a non-player character always gets its second.
   - Sets 3 to 5: the character's own first to third set, for any character.
   - Sets 6 to 8: the first to third set of the character it is paired with.
   - Sets 9 to 11: of the one that hit it; 12 to 14: of that one's owner.
   Name: worked out from what it does.
   How the games differ: the paired character's pointer sits at 0xB24 in File 1 and 0xB3C in File 2.
   Games: Both games.
   Versions: Japanese. */
#if 0
void *Char_GetMotionSet(DrawObjFull *o, s8 set) {
    void *r;
    DrawObjFull *p;

    Char_NoteMotionSource(o, set);
    switch (set) {
    case 0:
    case 1:
    case 2:
        r = o->motions[set];
        if (o->type == ACTOR_TYPE_NPC) {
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
        p = FIELD(o, DrawObjFull *, VER(0xB24, 0xB3C));
        if (p == NULL) {
            return NULL;
        }
        r = p->motions[(u32)(set - 6)];
        break;
    case 9:
    case 10:
    case 11:
        p = Char_Get(o->hitterType, o->hitterIndex); /* who did it, from its hit record */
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
#endif

/* Answers how long motion id's first layer (`which` 0) or second layer (1) is, in animation frames; 0 when its set is
   missing. Used to time strides (Char_GetStrideFrame) and by Char_MapFrameToMotion.
   Name: worked out from what it does.
   How the games differ: File 2 keeps only the low 15 bits of the animation's number (MOT_SLOT), since it uses the top
   bit for something else.
   Games: Both games.
   Versions: Japanese. */
#if 0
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
#endif

/* Answers the animation frame that motion id's first layer (`which` 0) or second layer (1) loops back to; 0 when it
   does not loop or its set is missing. Used by the turn and aim steps (Char_StepTurn, Char_StepAimTurnPos/Neg) and
   by Char_MapFrameToMotion.
   Name: worked out from what it does.
   How the games differ: File 2 keeps only the low 15 bits of the animation's number (MOT_SLOT).
   Games: Both games.
   Versions: Japanese. */
#if 0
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
#endif

/* Answers where an animation layer would be in motion id if it moved in step with what it plays now: how far through
   its current animation it is (as a share), placed on motion id between its loop frame and its end frame. A walk
   then starts at the matching point of its stride (Char_StartWalkMotion, Model_AdjustRootY), so the feet do not
   jump.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
f32 Char_MapFrameToMotion(DrawObjFull *o, s32 id, u16 which) {
    s32 off;
    f32 end;
    f32 a;
    f32 t;
    f32 begin = ((CharMotionTrack *)((u8 *)o + 0x1E4))[which].begin;
    f32 b;

    off = which << 5;
    if ((*(CharMotionTrack *)(off + (s32)o + 0x1E4)).frame < begin) {
        t = 0.0f;
    } else {
        t = (*(CharMotionTrack *)(off + (s32)o + 0x1E4)).frame - begin;
    }
    end = (*(CharMotionTrack *)((which << 5) + (s32)o + 0x1E4)).end;
    a = Char_GetMotionLoopFrame(o, id, which);
    b = Char_GetMotionEndFrame(o, id, which);
    if (end - begin <= 0.0f) {
        return 0.0f;
    }
    return a + t * (b - a) / (end - begin);
}
#endif

/* Starts motion id on a character from animation frame `a`, blending into it over `b` frames. Almost every character
   step calls it (over 200 places). First, when the character's status has bit 0x80 (File 2: 0x20), a replacement
   animation may take over and nothing else happens (Char_StartOverrideMotion; File 2 Char_StartMotionGroup20). Some
   ids first
   start another motion: motions 0x2050/0x2051 (standing) with a heavy weapon (below danger) go on into 0x2002,
   blended over 10 frames; in caution they first run 0x200C/0x200D as if fine; Alyssa's 0x2003 with a heavy weapon
   starts at frame 62.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese.
   File 2 only. */
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b) {
    MotState save;
    MotRef m;
    s16 alt;
    s32 flags = o->flags;

#ifdef VERSION_F2
    if ((o->status & 0x20) && Char_StartMotionGroup20(o) != 0) {
        return;
    }
#else
    if ((o->status & 0x80) && Char_StartOverrideMotion(o) != 0) {
        return;
    }
#endif
    /* Remember the condition the motion started in (poison counts as 3). */
    o->prevCondition = o->condition;
    if (o->status & 8) {
        o->prevCondition = 3;
    }
    o->motion = id;
    switch (id) {
    /* Motions 0x2050/0x2051: a heavy weapon below danger, or the caution condition, start something first. */
    case 0x2050:
    case 0x2051:
        if (D_006E5944[(u16)o->weaponKind].heavy == 1 && o->condition < CONDITION_DANGER) {
            m = *Char_GetMotionRef(o, (u16)id);
            APPLY_MOTION(o, &m, a, b);
            if (flags & 2) {
                o->flags |= 2;
            }
            Char_StartMotion(o, 0x2002, 0.0f, 10.0f);
            o->unk204[0xC] = 1; /* (what this mark does is not known yet) */
            o->motion = id;
            return;
        }
        if (o->condition == CONDITION_CAUTION) {
            save = *(MotState *)o->unk204;
            o->condition = CONDITION_FINE;
            alt = id == 0x2050 ? 0x200C : 0x200D;
            m = *Char_GetMotionRef(o, (u16)alt);
            APPLY_MOTION(o, &m, a, b);
            o->condition = CONDITION_CAUTION;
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
    /* Alyssa with a heavy weapon starts 0x2003 at frame 62. */
    case 0x2003:
        if (o->character == CHARACTER_ALYSSA && a < 1.0f && D_006E5944[(u16)o->weaponKind].heavy == 1 &&
            o->condition < CONDITION_DANGER) {
            m = *Char_GetMotionRef(o, (u16)id);
            APPLY_MOTION(o, &m, 62.0f, b);
            return;
        }
        break;
    }
    m = *Char_GetMotionRef(o, (u16)id);
    APPLY_MOTION(o, &m, a, b);
}

/* Starts motion reference `m` (the record that says which animation to play, as Char_GetMotionRef answers it) on a
   character from frame `a`, blending over `b` frames, and records its id (the reference's last number) as its current
   motion. Used where the reference is already known (the paired grabs, the enemies' steps).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void Char_StartMotionRef(DrawObjFull *o, f32 a, f32 b, MotRef *m) {
    o->motion = ((u16 *)m->v)[3];
    APPLY_MOTION(o, m, a, b);
}
#endif

/* Starts motion reference `m` on a character from animation frame `a`, blending over `b` frames. Every motion start
   ends here (Char_StartMotion, Char_StartMotionRef, Char_BlendTwoMotions).
   Steps: find the character's move tables (by character, or an NPC's model); take its move per frame (the distance
   in the move table, at 0xCB8, spread over the move's frames into 0xCC8 to 0xCD0); clear the two layers' restart
   marks; add its event marks; find its animation set; start layers 1 and 0 (a player whose last move passed mark
   0x20 blends a little longer, and flag 2 makes it start with no blend); undo the old links between layers 2 to 4 and
   clear their records (0x224 to 0x283); start layers 2 to 4 on the second animation; for a player, note its motion
   mark.
   A draft: it does not rebuild the original yet (180 of the original's 289 machine steps differ), so the game uses the
   original's code.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#ifdef NON_MATCHING /* first draft; 180 instructions differ (original: 289) */
#if 0
void Char_ApplyMotionRef(DrawObjFull *o, MotRef *m, f32 a, f32 b) {
    MotInfo info;
    s32 *t30;
    MotMove **t50;
    MotMove *mv;
    void *set;
    u32 i;
    s8 *p;

    Char_UnpackMotionRef(o, &info, m);
    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
        t50 = D_006E7C50[o->character];
        t30 = D_006E7C30[o->character];
        break;
    case ACTOR_TYPE_NPC:
        t30 = D_006E7C30[o->unk4[0]];
        t50 = D_006E7C50[o->unk4[0]];
        break;
    }
    o->unk1A8 = (s32)&t30[info.unk3];
    FIELD(o, MotMove *, 0xCB8) = t50[info.unk4];
    mv = FIELD(o, MotMove *, 0xCB8);
    FIELD(o, f32, 0xCC8) = mv->v[0] - o->unk1AC[0];
    FIELD(o, f32, 0xCCC) = FIELD(o, MotMove *, 0xCB8)->v[1] - o->unk1AC[1];
    FIELD(o, f32, 0xCD0) = FIELD(o, MotMove *, 0xCB8)->v[2] - o->unk1B4[0];
    o->sphereTime = t50[info.unk4]->frames;
    if (o->sphereTime != 0) {
        FIELD(o, f32, 0xCC8) /= (u32)o->sphereTime;
        FIELD(o, f32, 0xCCC) /= (u32)o->sphereTime;
        FIELD(o, f32, 0xCD0) /= (u32)o->sphereTime;
    } else {
        *(Vec4 *)o->unk1AC = *(Vec4 *)FIELD(o, MotMove *, 0xCB8)->v;
    }
    for (i = 0; i < 2; i++) {
        p = &FIELD(o, s8, 0x1F1 + i * 0x20);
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
        Char_OrMotionTrackEvents(o, info.unk2);
    }
    set = Char_GetMotionSet(o, info.set);
    if (set == NULL) {
        return;
    }
    if (o->type == ACTOR_TYPE_PLAYER && (o->motionPassed & 0x20)) {
        b += D_0023A8E0;
    }
    if (o->flags & 2) {
        o->flags &= ~2;
        b = 0.0f;
    }
    configure_actor_animation_track_candidate(o, set, info.frame1, 1, info.frame1 != 0 ? a : o->motionTracks[1].frame,
                                              b);
    configure_actor_animation_track_candidate(o, set, info.frame0, 0, info.frame0 != 0 ? a : o->unk1E4, b);
    o->motionTracks[1].motion = info.frame1;
    o->motionTracks[0].motion = info.frame0;
    find_and_clear_animation_track_links(FIELD(o->model, void *, 0x820), 2);
    find_and_clear_animation_track_links(FIELD(o->model, void *, 0x820), 3);
    find_and_clear_animation_track_links(FIELD(o->model, void *, 0x820), 4);
    memset(&FIELD(o, u8, 0x224), 0, 0x20);
    memset(&FIELD(o, u8, 0x244), 0, 0x20);
    memset(&FIELD(o, u8, 0x264), 0, 0x20);
    configure_actor_animation_track_candidate(o, set, info.frame1, 2, a, b);
    configure_actor_animation_track_candidate(o, set, info.frame1, 3, a, b);
    configure_actor_animation_track_candidate(o, set, info.frame1, 4, a, b);
    if (o->type == ACTOR_TYPE_PLAYER) {
        o->motionMark = o->motionGroup != 0 ? info.unk6 : info.unk5;
        o->motionPassed = 0;
    }
}
#endif
#endif

/* Kevin's step: while his motion 0x67 plays (which move that is is not known yet), takes the root bone's forward move
   (the root bone is the one the whole body hangs from) out of the animation and adds it to his own step distance
   (0x4EC, kept 0 to 10 game units), so he moves by it instead. In the animation's first frames (before frame 1 at 30
   a second, 2 at 60) it only notes where the root starts. Any other character's step distance is only capped at 10.
   Every frame of the run and walk steps (Char_StepRun, Char_StepWalk).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Char_TakeStepMove(DrawObjFull *o) {
    StepView *v = (StepView *)o;
    FlBone *root = (FlBone *)o->model->unk828;
    f32 z = root->local[3][2];
    f32 *t = root->local[3];

    /* Only Kevin takes the move from his animation; others just cap it. */
    if (o->character != CHARACTER_KEVIN) {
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
        if (v->pos < 3.0f - (gOptions.halfRate != 0 ? 1 : 2)) { /* its first frames: note where the root starts */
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
#endif

/* When a room is left or loaded (Room_ClearForLeaving, Room_FinishLoading, Msg_ReleaseForNext): empties the list of
   waiting character requests (messages characters leave for each other, such as "push me") and the push walls (the
   flat surfaces that push characters apart, clear_push_walls).
   Name: worked out from what it does.
   How the games differ: each game calls its own clear_push_walls.
   Games: Both games.
   Versions: Japanese. */
#if 0
void Char_ClearRequestsAndPushWalls(void) {
    CharRequest_ClearQueue();
#ifdef VERSION_F2
    clear_push_walls();
#else
    clear_push_walls();
#endif
}
#endif

/* Empties the list of waiting character requests (messages characters leave for each other, handled in order): its
   count (D_0023BD94) goes to 0 and its 256-byte list (D_00386650) is wiped. Called on a room change and by
   update_all_hit_shapes.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void CharRequest_ClearQueue(void) {
    D_0023BD94 = 0;
    memset(D_00386650, 0, sizeof(D_00386650));
}
#endif

/* Makes effect 0x54 (84; what it looks like is not known yet) at an offset from the place and turn `m`, or right at
   that place when `ofs` is NULL (none). Enemy60_AppearStep uses it when that enemy appears.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void Effect_Spawn54AtOffset(void *m, f32 *ofs) {
    f32 v[3] = {0.0f, 0.0f, 0.0f};

    if (ofs != NULL) {
        *(Vec3 *)v = *(Vec3 *)ofs;
    }
    Effect_Spawn(m, v, 0, 0x54, 0, 0x1A193, Eff_StepFacingParts);
}
#endif

/* Every fifth or sixth call (picked at random each time), makes effect 0x80 (128; what it looks like is not known
   yet) within 25 game units of one of ten parts of an enemy's model, picked at random (D_006D7E00). It counts the
   calls in the enemy's byte called hasGoal, which this enemy does not use for a goal. Nothing in the C code calls it,
   so which enemy uses it is not known yet.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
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
#endif

/* Answers 1 when the floor found from 200 game units above a character is water (floor kind 0x81) and the character is
   at or below it (under the water's surface), else 0. create_random_surface_mark asks it, so no floor mark is laid
   under water.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
#if 0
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
#endif
