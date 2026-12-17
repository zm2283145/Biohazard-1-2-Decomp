/* BOTH GAMES | game > not sorted yet > not_sorted_yet.c */
/* Not sorted yet. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "job.h"
#include "options.h"
#include "gamedecl.h"
#include "actor_step.h"
#include "actor_motion_step.h"
#include "vu0.h"
#include "task.h"
#include "camera.h"

/* An effect's part lists (Obj250L.partIds and parts).
   match: both are reached through one pointer; the members themselves are each addressed from the effect. */
typedef struct {
    s16 ids[16];
    void *parts[16];
} PartTab;

typedef struct {
    u8 pad0[0x34];
    s16 unk34;
} EffectPart;

typedef struct {
    u8 v;               /* 0x06: the sound it fires with */
    u8 pad[0x44 - 1];
} WeaponSoundByte;
extern WeaponSoundByte D_006E5946[];

void claim_timed_slot(s32 slot, s32 a, s32 b, s32 owner);
s32 classify_timed_claim_slot_with_explicit_owner_fallback(s32 slot, s32 owner);
void request_mode0_spk_text_with_explicit_lifetime_priority_and_zero_delay(u16 text, s32 life, s32 delay);
s32 apply_joint_effect_piece_program_rgb_transform_and_optional_camera_offset_candidate(Obj250L *e, void *part, s16 id);
void attach_contact_descriptor_from_three_banks_to_owner_packet(DrawObjFull *o, s32 a, s32 b);

extern void (*jtbl_006D4F10[])(Thing *t);
extern void (*jtbl_006D53C8[])(Thing *t);
extern void (*jtbl_006D5480[])(Thing *t);
extern void (*jtbl_006D5BD8[])(Thing *t);

void func_00548970(Thing *t);
extern f32 D_00239CBC;

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0
extern u16 D_003065AC[];
extern u32 D_00387F50[];
extern DrawObjFull D_00476DD0[];
extern void (*D_006D52D0[])(DrawObjFull *o);
extern void (*D_006D5300[])(DrawObjFull *o);
extern u8 D_006D54C0[];
extern u8 D_006D5FC8[];
extern void (*D_006D65A0[])(DrawObjFull *o);
extern void (*D_006D6600[])(DrawObjFull *o);
extern s32 D_006D67C4[];
#ifdef VERSION_F2
extern void (*D_0074DE40[])(DrawObjFull *o);
extern void (*D_0074DEA0[])(DrawObjFull *o);
#endif

s32 Char_CheckZonesAndIdle(DrawObjFull *o);
s32 Char_FindItemSlot(DrawObjFull *o, u16 id);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);
s32 Char_TakeMotionChange(DrawObjFull *o);
s32 Char_TakeOutItem(DrawObjFull *o, u8 slot);
void Char_TidyItems(DrawObjFull *o);
void EvFlag_PutAsOurs(s32 id, s32 on);
void Job_Clear(Job *j);
void activate_actor_animation_track_banks(DrawObjFull *o);
s32 apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(DrawObjFull *o);
void apply_x_displacement_to_bound_pose_and_linked_entity_candidate(DrawObjFull *o);
void destroy_first_matching_inventory_content(DrawObjFull *o, s32 content);
void func_001AF000(s32 kind, u8 *buf, s32 a, s32 size);
void func_00620530(Obj250L *p);
void install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(u8 slot, u8 kind, s32 fn,
                                                                                      u8 player);
void integrate_slider_velocity(DrawObjFull *o);
s32 is_locally_controlled_actor(DrawObjFull *o);
void or_primary_animation_track_flags_82(DrawObjFull *o);
s8 reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(DrawObjFull *o);
void release_render_work_child_matrix_records_candidate(Obj250L *p);
void request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(DrawObjFull *o, s32 a);
void set_actor_ba0_state_bit_and_initialize_mode_two_random_counters_candidate(DrawObjFull *o, s32 a);
s8 tick_actor_animation_tracks_candidate(void *o, f32 speed);   /* a DrawObjFull or a Thing */
void update_effect_subrecords_candidate(Obj250L *p);

/* A motion layer's play state (0x20 bytes from 0x1E4). */
typedef struct {
    f32 frame;          /* 0x00 */
    f32 end;            /* 0x04 */
    f32 loopStart;      /* 0x08 */
    s8 loop;            /* 0x0C */
    s8 flags;           /* 0x0D: 0x10 held */
    u8 unkE[0x20 - 0xE];
} MotLayer;
void dispatch_ce_three_motion_indexed_surface(DrawObjFull *o, f32 speed);
void dispatch_ce_nine_motion_indexed_surface(DrawObjFull *o, f32 speed);
void dispatch_twenty_three_active_entity_category_callbacks_candidate(DrawObjFull *o, f32 speed);

/* Item motions' timed events (sounds and effects at frames), by the motion (unk212) and the
   second motion (unk1F2). */
void MotEvent_Footstep(s32 frame, DrawObjFull *o, s32 se, f32 speed);

void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed);
void emit_actor_1b8c70_event_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 unused, s32 se, f32 speed);
void MotEvent_Attack(s32 frame, DrawObjFull *o, s32 what, s32 b, f32 speed);
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void dispatch_actor_ce_effect(DrawObjFull *o, f32 speed);

/* One channel group of a camera chunk: the channels in the mask share these keys. */
typedef struct CutEntry {
    u32 unk0;
    u32 mask;           /* 0x04: bit (5 + channel) per channel */
    u32 keyCount;       /* 0x08 */
    u32 size;           /* 0x0C: bytes to the next entry */
    CutKey keys[1];     /* 0x10 */
} CutEntry;

/* A camera chunk: the entries follow at 0x24. */
typedef struct CutChunk {
    u8 unk0[0x1C];
    u32 entryCount;     /* 0x1C */
    u32 unk20;
} CutChunk;

/* partIds and parts as one table. */
typedef struct EffectPartTable {
    s16 ids[16];
    void *parts[16];
} EffectPartTable;

/* The previous position of the target an effect follows is kept at 0x70. */
typedef struct EffectFollow {
    u8 unk0[0x70];
    Vec3 lastPos;       /* 0x70 */
} EffectFollow;
extern Obj250L *D_0023BDDC;
extern u16 D_0023A794[4];
extern u16 D_0023A798[4];
extern u8 D_00343030[];
u8 sample_child_transform_into_matrix_work_candidate(Obj250L *p, void *part, s32 id);
void adjust_child_position_relative_to_camera_candidate(Obj250L *p, void *part, f32 dist);
void initialize_render_work_child_matrix_records_candidate(Obj250L *p, void *def, void *parts, s32 mask);
void update_sampled_effect(Obj250L *p);

extern u8 *D_0030660C[];

typedef struct {
    s32 offset;
    s32 count;
} PackEntry;

void create_text_message_unless_suppressed(s32 a, s32 x, s32 y, s32 color, s32 size, u8 *text);
void apply_eight_text_bank_auxiliary_bit_commands_except_selector_two_candidate(s32 mode, s32 n);

/* Shows up to two text lines of the given message at fixed screen positions. */
void display_at_most_two_indexed_resource(s32 msg, u16 color, s32 mode);

/* match: the original builds the "no tags left" test as a value before branching on it. */
static inline s32 NoTagsLeft(s32 tags) {
    return !(tags != 0);
}

typedef struct {
    u8 kind;            /* 0x00 */
    u8 flags;           /* 0x01: 1 ..., 2 ..., 4 ..., 8 a blink, 0x10 its own matrix */
    u8 mtx;             /* 0x02: the room matrix it follows */
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 blink[2];        /* 0x05 */
    u8 unk7;            /* 0x07 */
    u16 unk8;           /* 0x08 */
    u16 unkA;           /* 0x0A */
    u8 unkC[0x1C - 0xC];
    s32 unk1C;          /* 0x1C */
    f32 unk20[2];       /* 0x20 */
    f32 range[2];       /* 0x28: (flag 0x20) its fade by distance (camera_halfspace_ramp) */
} RoomLight;            /* 0x30 */

typedef struct {
    u8 kind;            /* 0x0: 0xFF none; 0x80 a light of its own */
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s32 unk4;
} RoomFx;               /* 0x8 */

typedef struct {
    u8 unk0[2];
    s16 unk2;           /* 0x2 */
    f32 unk4[2];        /* 0x4 */
} RoomFx2;              /* 0xC */

/* A light effect as instantiate_scene_render_program_work sets it up (an Obj250L). */
typedef struct {
    s16 a;
    s16 b;
    s32 c;
} LightPart;

typedef struct {
    s32 first;
    s32 n;
} LightGroup;

typedef struct {
    s16 a;
    s16 b;              /* 0x2: (the last of a run) its frames */
} LightKey;

typedef struct {
    u8 unk0[8];
    LightGroup *groups; /* 0x08 */
    LightPart *parts;   /* 0x0C */
    LightKey *keys;     /* 0x10 */
    u8 unk14[0x18 - 0x14];
    s32 unk18;          /* 0x18 */
} LightDef;

typedef struct {
    s8 active;          /* 0x000 */
    s8 visible;         /* 0x001 */
    u8 unk2[2];
    u8 unk4;
    u8 index;           /* 0x005: its number among the room's lights */
    u8 unk6[2];
    u8 state;           /* 0x008 */
    u8 step;            /* 0x009 */
    u8 unkA[2];
    s16 timer;          /* 0x00C: the blink's */
    s16 period;         /* 0x00E */
    s16 blinkA;         /* 0x010 */
    s16 blinkB;         /* 0x012 */
    void *update;       /* 0x014 */
    void *draw;         /* 0x018 */
    u8 unk1C[0x24 - 0x1C];
    RoomLight *light;   /* 0x024 */
    u8 unk28[0x30 - 0x28];
    u8 mtxId;           /* 0x030 */
    u8 unk31;
    u8 group;           /* 0x032: its group in def + 1 (0: none) */
    u8 unk33[5];
    f32 pos[3];         /* 0x038 */
    f32 ofs[3];         /* 0x044 */
    Mat44 own;          /* 0x050 */
    s16 rot[3];         /* 0x090 */
    u8 unk96[0xB4 - 0x96];
    f32 scale[3];       /* 0x0B4 */
    f32 unkC0[3];       /* 0x0C0 */
    u8 unkCC[0xF0 - 0xCC];
    s16 frames[0x12];   /* 0x0F0: per channel (interpolate_one_eighteen_work_parameters) */
    u8 unk114[0x130 - 0x114];
    f32 stepA;          /* 0x130 */
    f32 stepB;          /* 0x134 */
    u8 countA;          /* 0x138 */
    u8 countB;          /* 0x139 */
    s8 blink;           /* 0x13A */
    u8 unk13B[0x18C - 0x13B];
    s32 delay;          /* 0x18C */
    u8 unk190[0x198 - 0x190];
    f32 unk198;         /* 0x198 */
    f32 unk19C;         /* 0x19C */
    u8 unk1A0[0x1F0 - 0x1A0];
    Mat44 *mtx;         /* 0x1F0 */
    LightDef *def;      /* 0x1F4 */
    s32 unk1F8;         /* 0x1F8 */
    u8 unk1FC[4];
    u32 flags;          /* 0x200 */
    u8 unk204[4];
    f32 col[4];         /* 0x208 */
    f32 unk218;         /* 0x218 */
    f32 unk21C;         /* 0x21C */
    f32 unk220;         /* 0x220 */
    f32 unk224;         /* 0x224 */
    f32 unk228;         /* 0x228 */
    f32 unk22C;         /* 0x22C */
    f32 unk230;         /* 0x230 */
    s32 unk234;         /* 0x234 */
    s16 kind;           /* 0x238 */
    s16 unk23A;         /* 0x23A: 1 ..., 0x10 its own matrix at the camera */
    s16 unk23C;         /* 0x23C */
    s16 unk23E;         /* 0x23E */
} LightFx;

extern RoomLight D_00363310[];
extern s32 D_003639A0[];        /* [0]: lights */
extern RoomFx D_00363910[];
extern s32 D_0036399C[];
extern u8 D_00389750[];
extern u8 D_004BEEF0[][0x4C];
extern RoomFx2 D_003632F0[];
extern s32 D_003639A4[];
extern s8 D_0048BF88[];

void tick_scene_render_program_channels_atlas(Obj250L *p);
Obj250L *func_00620280(Obj250L *at, u8 list, s8 where);
void instantiate_scene_render_program_work(s32 i);
Obj250L *create_render_work_with_callback_and_owner_candidate(Obj250L *at, void *update, u8 list, s8 where);
void func_00547530(Obj250L *p);
void func_003419F0(s32 a);
void func_00547680(Obj250L *p);
void set_work_visibility_from_selected_bit_of_global_effect_mask_candidate(Obj250L *p);
void interpolate_one_eighteen_work_parameters(LightFx *p, LightDef *d, s32 ch, s32 n, s32 k);
void func_00347040(f32 x, f32 y, f32 *v, f32 *a, f32 *b);
f32 camera_halfspace_ramp(f32 near, f32 far, f32 *pos);
void add_matrix_translation_xyz(f32 x, f32 y, f32 z, f32 *m);

/* i read through this goes second in first + i (as in the original). */
static inline s32 S32Val(s32 v) {
    return v;
}
/* GAME.BIN: showing lines of text. The names are from Monster Hunter's sound code, which compiles to the same bytes;
   here str_play_sub (a_more7.c) shows one or two lines of text.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/sys/adxs03.c. */

void str_play_sub(int ch, int file, int vol, int pause);
void initialize_scene_texture_frame_workers(void);
void instantiate_scene_global_color_program(void);

/* Moves an effect's parts one step of their program on, at the place its followed matrix gives; the frame count
   restarts when it runs out. */
void func_005426E0(Obj250L *e) {
    PartTab *t;
    s32 i;
    s32 id;

    e->unk50 = *e->mtx;
    flvecApplyMat33(e->ofs, (f32 *)&e->unkC0[0xD8 - 0xC0], (f32 *)e->mtx);
    if (e->unkE < 0) {
        e->unkE = e->unk240;
        e->unk10 = 0;
    }
    t = (PartTab *)e->partIds;
    for (i = 0; i < e->nparts; i++) {
        id = t->ids[i];
        e->unkF4[i] = apply_joint_effect_piece_program_rgb_transform_and_optional_camera_offset_candidate(
            e, t->parts[i], id);
    }
    e->unkE -= 2;
    e->unk10 += 2;
}

/* Runs the handler for the actor's action from jtbl_006D4F10. */
void func_00542D00(Thing *t) {
    jtbl_006D4F10[t->act[0]](t);
}

/* Updates an effect, waits out its delay, then fades it out and frees it. */
void tick_effect_fade_after_delay(Obj250L *p) {
    f32 fade;
    s16 delay;

    update_effect_subrecords_candidate(p);
    delay = p->unk12 - 1;
    p->unk12 = delay;
    if (delay < 0) {
        fade = FIELD(p, f32, 0x214) - FIELD(p, f32, 0xF0);
        FIELD(p, f32, 0x214) = fade;
        if (fade < 0.0f) {
            release_render_work_child_matrix_records_candidate(p);
            func_00620530(p);
        }
    }
}

/* As func_005426E0, staying where it is and turning each part by the effect's unk9C. */
/* match: s32 local for the s16 part id (loaded before the part pointer), declaration order from perm2. */
void update_effect_subrecords_candidate(Obj250L *e) {
    PartTab *t;
    s32 id;
    EffectPart *p;
    s32 i;

    if (e->unkE < 0) {
        e->unkE = e->unk240;
        e->unk10 = 0;
    }
    t = (PartTab *)e->partIds;
    for (i = 0; i < e->nparts; i++) {
        id = t->ids[i];
        p = t->parts[i];
        e->unkF4[i] = apply_joint_effect_piece_program_rgb_transform_and_optional_camera_offset_candidate(e, p, id);
        p->unk34 += e->unk9C;
    }
    e->unkE -= 2;
    e->unk10 += 2;
}

/* Returns 0. */
static s32 optional_handler_zero_stub_a(void *a, void *b) {
    return 0;
}

/* Returns 0. */
static s32 optional_handler_zero_stub_b(void *a, void *b) {
    return 0;
}

/* Runs the optional handler stub chosen by y (0: a, 1: b) when x is 0; both stubs do nothing and return 0.
   match: the stubs are static and take the two pointers, so the dispatcher keeps them live and masks y in its own register. */
s32 dispatch_optional_zero_stubs(void *a, void *b, u8 x, u8 y) {
    s32 r = 0;

    if (y == 0) {
        switch (x) {
        case 0:
            r = optional_handler_zero_stub_a(a, b);
            break;
        }
    }
    if (y == 1) {
        switch (x) {
        case 0:
            r = optional_handler_zero_stub_b(a, b);
            break;
        }
    }
    return r;
}

/* Before the motions advance: characters' and things' own step. */
void dispatch_actor_category_cleanup_candidate(DrawObjFull *o, f32 speed) {
    if (o->type == 0 || o->type == 1) {
        dispatch_actor_ce_effect(o, speed);
    } else if (o->type == 2) {
        dispatch_twenty_three_active_entity_category_callbacks_candidate(o, speed);
    }
}

/* Whether layer's motion passes frame in this step of speed (twice as fast when Options.unkC
   is 1), wrapping at the loop. */
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed) {
    MotLayer *l = (MotLayer *)((u8 *)o + layer * 0x20 + 0x1E4);

    if (l->flags & 0x10) {
        return 0;
    }
    if (D_00306590.unkC == 1) {
        speed *= 2.0f;
    }
    if (l->loop != 0) {
        if (l->end < l->frame + speed) {
            if (!(frame < l->frame) && frame <= l->end) {
                return 1;
            }
            if (!(frame < l->loopStart) && frame < l->loopStart + (l->frame + speed - l->end)) {
                return 1;
            }
        } else if (!(frame < l->frame) && frame < l->frame + speed) {
            return 1;
        }
    } else if (!(frame < l->frame) && frame < l->frame + speed) {
        return 1;
    }
    return 0;
}

/* Empty function. */
void effect_family_noop(void) {
}

/* Update of an effect that follows the first live effect whose type matches D_0023A794[unk4]; while the target is
   below height 0x45D it plays sound 0x2E or 0x2F (at random) at the target's world position every 60 frames. */
void update_periodic_sound_effect(Obj250L *p) {
    Obj250L *target;
    f32 pos[3];

    switch (p->unk8[0]) {
    case 0:
        for (target = D_0023BDDC; target != NULL; target = target->next) {
            if (target->unk0 != 0 && target->unk30 == D_0023A794[p->unk4]) {
                break;
            }
        }
        if (target == NULL) {
            p->unk8[0] = 2;
            break;
        }
        p->target = target;
        p->unkC = 0;
        p->unk8[0]++;
    case 1:
        target = p->target;
        flmatGetTrans(pos, (f32 *)target->mtx);
        pos[0] += target->pos.x;
        pos[1] += target->pos.y;
        pos[2] += target->pos.z;
        if (p->unkC == 0) {
            if (pos[1] < (f32)0x45D) {
                if (random_number(1) & 1) {
                    request_bank2_sound_remapped(pos, 0x2E);
                } else {
                    request_bank2_sound_remapped(pos, 0x2F);
                }
                p->unkC = 0x3C;
            }
        } else {
            p->unkC--;
        }
        break;
    case 2:
        func_005436F0(p);
        break;
    }
}

/* Update of an effect that follows the first live effect whose type matches D_0023A798[unk4]; plays sound 0x72 at
   the target's world position when the target crosses z = 0 going positive. */
void update_z_crossing_sound_effect(Obj250L *p) {
    Obj250L *target;
    f32 pos[3];

    switch (p->unk8[0]) {
    case 0:
        for (target = D_0023BDDC; target != NULL; target = target->next) {
            if (target->unk0 != 0 && target->unk30 == D_0023A798[p->unk4]) {
                break;
            }
        }
        if (target == NULL) {
            p->unk8[0] = 2;
            break;
        }
        p->target = target;
        p->unk8[0]++;
        ((EffectFollow *)p)->lastPos = target->pos;
    case 1:
        target = p->target;
        flmatGetTrans(pos, (f32 *)target->mtx);
        pos[0] += target->pos.x;
        pos[1] += target->pos.y;
        pos[2] += target->pos.z;
        if (target->pos.z > 0.0f && ((EffectFollow *)p)->lastPos.z <= 0.0f) {
            request_bank2_sound_remapped(pos, 0x72);
        }
        ((EffectFollow *)p)->lastPos = target->pos;
        break;
    case 2:
        func_005436F0(p);
        break;
    }
}

/* Runs the callback for the actor's class: one table when the game is idle and the actor is flagged, another
   otherwise. */
void dispatch_work_class_callback_through(DrawObjFull *o) {
    if (is_idle() == 1 && o->unkF4[0xC] != 0) {
        D_006D5300[o->type](o);
    } else {
        D_006D52D0[o->type](o);
    }
}

/* Rewrites the colour tags of a message so that the selected choice shows in one colour and the others in another.
   The message's first 64 bytes are searched. */
void patch_selected_color_markup(s32 msg, s32 sel, s32 tags) {
    s32 left = 0x40;
    u8 *pack = D_0030660C[0];
    s32 seen = 0;
    PackEntry *table = (PackEntry *)(pack + 4);
    PackEntry *e;
    s8 *p;

    if (table->offset != 0) {
        /* match: built in two steps for the original's operand order. */
        e = (PackEntry *)(msg * sizeof(PackEntry));
        e = (PackEntry *)((s32)e + (s32)table);
        if (e->count != 0) {
            p = (s8 *)(pack + *(s32 *)(pack + e->offset + 4));
            for (; !NoTagsLeft(tags) && left-- != 0; p++) {
                if (p[0] == '<' && p[1] == 'c' && p[3] == '>') {
                    if (sel == seen++) {
                        p[2] = '1';
                    } else {
                        p[2] = '7';
                    }
                    tags--;
                }
            }
        }
    }
}

/* Sets up the light effect for room light i. */
void instantiate_scene_render_program_work(s32 i) {
    LightFx *p;
    RoomLight *l;
    s32 k;
    u8 *blink;

    if (D_003639A0[0] == 0) {
        return;
    }
    if (i > D_003639A0[0]) {
        return;
    }
    l = &D_00363310[i];
    if ((p = (LightFx *)func_00620280(NULL, 1, 0)) == NULL) {
        return;
    }
    p->active = 1;
    p->update = tick_scene_render_program_channels_atlas;
    p->unk4 = 0;
    p->draw = func_00341EB0;
    p->ofs[0] = 0;
    p->ofs[1] = 0;
    p->ofs[2] = 0;
    p->timer = 0;
    p->period = 0;
    p->blinkA = 0;
    for (k = 0; k < 32; k++) {
        ((s16 *)p->frames)[k] = 0;
    }
    p->flags = 0xC3D3;
    if (l->flags & 1) {
        p->flags |= 0x800;
        if (l->flags & 2) {
            p->flags |= 0x1000;
        }
    }
    p->unk23A = 0;
    p->unk228 = 0;
    p->unk22C = 0;
    if (l->flags & 4) {
        p->unk23A = 1;
    }
    if (l->flags & 0x10) {
        p->unk23A = 0x10;
    }
    /* match: the original sets the flag through its address, formed before the test. */
    blink = (u8 *)&p->blink;
    *blink = 0;
    if (l->flags & 8) {
        p->stepA = 1.0f / l->blink[0];
        p->stepB = 1.0f / l->blink[1];
        p->countA = l->blink[0];
        p->countB = l->blink[1];
        *blink = 1;
        p->delay = l->unk1C;
        p->timer = l->unk7;
        p->period = l->unk7;
    }
    p->blinkA = 0;
    p->blinkB = 0;
    p->group = l->unk3 + 1;
    p->mtxId = l->mtx;
    p->kind = l->kind;
    p->unk23C = l->unk8;
    p->unk23E = l->unkA;
    p->def = (LightDef *)D_0036397C;
    p->unk198 = l->unk20[0];
    p->unk19C = l->unk20[1];
    p->light = l;
    if (!(p->unk23A & 0x10)) {
        p->mtx = (Mat44 *)(*(u8 **)((u8 *)&D_00306590 + VER(0x68, 0x78)) + (p->mtxId << 6));
    } else {
        flmatInit((f32 *)&p->own);
        p->mtx = &p->own;
        p->flags |= 0x10000;
    }
    p->index = i;
}

/* Starts the scene's texture, colour and render program workers. */
void initialize_scene_texture_color_and_render_program_workers_candidate(void) {
    s32 i;

    initialize_scene_texture_frame_workers();
    instantiate_scene_global_color_program();
    for (i = 0; i < D_003639A0[0]; i++) {
        instantiate_scene_render_program_work(i);
    }
    if (D_0023BB98 == 1 || D_0023BB94 != 0) {
        D_0048AE9C[0] = -1;
    }
}

/* Creates a render work item for each texture animation record of the scene, and hooks up the texture of the first
   plain one. */
void initialize_scene_texture_frame_workers(void) {
    s32 i;
    RoomFx *f;
    Obj250L *p;
    s32 done = 0;
    u16 tex;
    u8 *e;

    for (i = 0, f = D_00363910; i < D_0036399C[0]; i++, f++) {
        if (f->kind == 0xFF) {
            continue;
        }
        if (f->kind & 0x80) {
            if ((p = create_render_work_with_callback_and_owner_candidate(NULL, func_00547530, 0, 1)) != NULL) {
                u8 *q = (u8 *)p;

                q[0x13B] = f->kind & 0x7F;
                q[0x13F] = q[0x13D] = f->unk1;
                q[0x13E] = f->unk2;
                q[0x13C] = f->unk3;
                p->unk10 = f->unk4;
            }
        } else {
            func_003419F0(1);
            if (done == 0) {
                tex = *(u16 *)(D_00389750 + 0x502C + f->kind * 2);
                e = D_004BEEF0[tex];
                *(s32 *)(e + 0x44) = rescache_lookup_current(0xFF0);
                done++;
            }
        }
    }
}

/* Creates a render work item for each global colour record of the scene and fills in its start values. */
void instantiate_scene_global_color_program(void) {
    s32 i;
    RoomFx2 *f;
    Obj250L *p;
    s32 k;

    for (i = 0, f = D_003632F0; i < D_003639A4[0]; i++, f++) {
        p = create_render_work_with_callback_and_owner_candidate(NULL, func_00547680, 0, 1);
        if (p != NULL) {
            u8 *q = (u8 *)p;

            p->unk0 = 1;
            p->unk1 = 0;
            p->unkC = 0;
            p->unkE = 0;
            p->unk10 = 0;
            p->unk1FF = i;
            for (k = 0; k < 32; k++) {
                ((s16 *)(q + 0xF0))[k] = 0;
            }
            q[0x32] = f->unk2 + 1;
            p->unk1F4 = D_0036397C;
            *(f32 *)(q + 0x190) = f->unk4[0];
            *(f32 *)(q + 0x194) = f->unk4[1];
        }
    }
}

#pragma push

#pragma optimization_level 4

void tick_scene_render_program_channels_atlas(Obj250L *p0) {
    LightFx *p = (LightFx *)p0;
    s32 *dl;
    s32 i;
    LightDef *d = p->def;
    RoomLight *l;
    LightPart *e;
    f32 f;
    f32 a;
    f32 b;
    f32 v[3];
    f32 w[3];
    Mat44 m;

    if ((D_0048AE9C[0] & (1 << p->mtxId)) || D_0048BF88[0] != 0) {
        p->active = p->visible = 1;
    } else {
        p->active = p->visible = 0;
    }
    if (p->active == 0) {
        return;
    }
    switch (p->state) {
    case 0:
        p->state++;
        p->visible = 0;
        p->flags |= 0x8000;
        p->unk1F8 = p->def->unk18;
    case 1:
        break;
    default:
        goto end;
    }
    switch (p->step) {
    case 0:
        p->visible = 1;
        p->step++;
        p->pos[0] = p->ofs[0];
        p->pos[1] = p->ofs[1];
        p->pos[2] = p->ofs[2];
        p->scale[0] = 1.0f;
        p->scale[1] = 1.0f;
        p->scale[2] = 1.0f;
        p->rot[0] = 0;
        p->rot[1] = 0;
        p->rot[2] = 0;
        p->unk234 = 0;
        p->col[3] = 1.0f;
        p->col[0] = 1.0f;
        p->col[1] = 1.0f;
        p->col[2] = 1.0f;
        p->unk21C = 0.0f;
        p->unk218 = 0.0f;
        p->unk220 = 1.0f;
        p->unk224 = 1.0f;
        p->unkC0[0] = 0.0f;
        p->unkC0[1] = 0.0f;
        p->unkC0[2] = 0.0f;
        p->unk230 = 0.0f;
    case 1:
        break;
    default:
        goto end;
    }
    if (p->group != 0) {
        for (i = 0; i < d->groups[p->group - 1].n; i++) {
            e = &d->parts[d->groups[p->group - 1].first + S32Val(i)];
            interpolate_one_eighteen_work_parameters(p, d, e->c, e->b, e->a);
        }
    }
    p->col[3] *= p->unk198;
    p->col[0] *= p->unk19C;
    p->col[1] *= p->unk19C;
    p->col[2] *= p->unk19C;
    if (p->unk23A & 1) {
        v[2] = 0.0f;
        v[1] = 0.0f;
        v[0] = 0.0f;
        if (p->mtx != NULL) {
            flmatGetTrans(v, (f32 *)p->mtx);
        }
        v[0] += p->pos[0];
        v[1] += p->pos[1];
        v[2] += p->pos[2];
        func_00347040(p->unk23C / 16.0f, p->unk23E / 16.0f, v, &a, &b);
        p->unk228 = a;
        p->unk22C = b;
    }
    if (p->unk23A & 0x10) {
        p->pos[0] = 0.0f;
        p->pos[1] = 0.0f;
        p->pos[2] = 0.0f;
        flmatSetTrans((f32 *)&p->own, D_00306338[0], D_00306338[1], D_00306338[2]);
    }
    if (p->blink != 0) {
        if (*(dl = &p->delay) != 0) {
            (*dl)--;
            goto end;
        }
        if (p->timer <= 0) {
            p->timer = p->period;
            if (++p->blinkA >= p->countA) {
                p->unk228 = 0.0f;
                p->blinkA = 0;
                if (++p->blinkB >= p->countB) {
                    p->unk22C = 0.0f;
                    p->blinkB = 0;
                } else {
                    p->unk22C += p->stepB;
                }
            } else {
                p->unk228 += p->stepA;
            }
        }
        p->timer--;
    }
    l = p->light;
    if (l->flags & 0x20) {
        if (p->mtx != NULL) {
            flmatCopy((f32 *)&m, (f32 *)p->mtx);
            add_matrix_translation_xyz(p->pos[0], p->pos[1], p->pos[2], (f32 *)&m);
            w[0] = m.m[3][0];
            w[1] = m.m[3][1];
            w[2] = m.m[3][2];
        } else {
            w[0] = p->pos[0];
            w[1] = p->pos[1];
            w[2] = p->pos[2];
        }
        f = camera_halfspace_ramp(l->range[0], l->range[1], w);
        if (!f) {
            p->visible = 0;
            return;
        }
        p->visible = 1;
        p->col[3] *= f;
    }
end:
    set_work_visibility_from_selected_bit_of_global_effect_mask_candidate(p0);
}

#pragma pop

/* Runs the handler for the actor's action from jtbl_006D53C8. */
void func_00547F30(Thing *t) {
    jtbl_006D53C8[t->act[0]](t);
}

/* Runs the handler for the actor's action from jtbl_006D5480. */
void func_005488B0(Thing *t) {
    jtbl_006D5480[t->act[0]](t);
}

/* Starts the thing hidden in action 1, shrinks its value at 0xA8 by its number, seeds its random value and runs its
   first step. */
void func_005488D0(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0;
    t->act[2] = 0;
    t->visible = 0;
    FIELD(t, f32, 0xA8) *= 1.0f - D_00239CBC * (f32)(u32)t->unk5;
    FIELD(t, s32, 0x234) = random_number(1);
    func_00548970(t);
}

/* Puts the actor in action 1, substate 0xD7 and starts its random counters. */
void enter_actor_action_one_d7(DrawObjFull *o) {
    o->unkCDD = 0x7F;
    set_actor_ba0_state_bit_and_initialize_mode_two_random_counters_candidate(o, 1);
    o->unkC = 0x3C;
    ENTER_ACTION_ONE(o, 0xD7);
    Char_SaveStart(o);
}

/* Counts down a vibration timer and puts the actor in action 1, substate 0xD8 when its metric changes; returns 0. */
s32 tick_actor_cdd_metric_and_enter_d8(DrawObjFull *o) {
    u8 metric = o->unkCDD;

    if (o->unkC != 0) {
        o->unkC--;
    } else {
        request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(o, 6);
        o->unkC = 0x3C;
    }
    if (metric != reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o)) {
        ENTER_ACTION_ONE(o, 0xD8);
        Char_SaveStart(o);
    }
    return 0;
}

/* Counts down a vibration timer and, once the metric has run out and a flag is set, clears a player flag and puts
   the actor in substate 0xD9; returns 0. */
s32 tick_actor_cdd_metric_and_enter_d9(DrawObjFull *o) {
    if (o->unkC != 0) {
        o->unkC--;
    } else {
        request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(o, 6);
        o->unkC = 0x3C;
    }
    if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
        if (FIELD(o, s8, 0x1F1) & 0x40) {
            PlayerFlag_Put(0xF, 0, o->kind);
            ENTER_ACTION_ONE(o, 0xD9);
            Char_SaveStart(o);
        }
    }
    return 0;
}

/* Returns 0. */
s32 func_0054E960(void) {
    return 0;
}

/* Returns 0. */
s32 func_0054E970(void) {
    return 0;
}

/* Returns 0. */
s32 func_0054E980(void) {
    return 0;
}

/* As play_action2a_descriptor709268, for action 0x25 and the motion D_006D54C0. */
void actor_motion02fe_phase_sequence(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x25;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D54C0, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_31_f2.c. */
/* Update of an effect that samples its parts and shifts each one shown by 15 relative to the camera until its time
   (unkE, down by 2 a frame) is below 0, then frees it; the first call places it at its offset. */
void update_camera_adjusted_effect(Obj250L *p) {
    EffectPartTable *table;
    void *part;
    u8 r;
    s32 i;

    switch (p->unk8[0]) {
    case 0:
        p->unk8[0]++;
        p->unk1 = 1;
        p->flags |= 0x8000;
        p->unk1F8 = *(s32 *)((u8 *)p->unk1F4 + 0x18);
        p->pos.x = p->ofs[0];
        p->pos.y = p->ofs[1];
        p->pos.z = p->ofs[2];
    case 1:
        p->unkE -= 2;
        if (p->unkE < 0) {
            if (p->flags & 0x2000) {
                release_render_work_child_matrix_records_candidate(p);
            }
            func_00620530(p);
            break;
        }
        table = (EffectPartTable *)p->partIds;
        for (i = 0; i < p->nparts; i++) {
            part = table->parts[i];
            r = sample_child_transform_into_matrix_work_candidate(p, part, table->ids[i]);
            p->unkF4[i] = r;
            if (r != 0) {
                adjust_child_position_relative_to_camera_candidate(p, part, 15.0f);
            }
        }
        p->unk10 += 2;
        break;
    case 2:
        break;
    }
}

/* Shows a weapon's object at step 0; at step 1 plays the weapon's sound, or when a hit is recorded (0x116 to 0x11A)
   clears its mark and sets bit 0 of 0x115. */
/* match: the byte store at +0x116 goes through an integer address (a repeated FIELD() makes an address register). */
void replace_resource_pose_descriptor_after_initial_visible_phase_or_end_contact_effect(DrawObjFull *o) {
    s8 w = func_00584800(o->kind);

    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        o->visible = 1;
        break;
    case 1:
        o->act[0]++;
        if (FIELD(o, u8, 0x116) != 0 && ((FIELD(o, u8, 0x117) != 0xFF && FIELD(o, u8, 0x118) != 0xFF) ||
                                           (FIELD(o, u8, 0x119) != 0xFF && FIELD(o, u8, 0x11A) != 0xFF))) {
            *(u8 *)((s32)o + 0x116) = 0;
            FIELD(o, u8, 0x115) |= 1;
            FIELD(o, s16, 0x12) = 1;
        } else {
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, D_006E5946[w].v + 0x100, 0);
        }
        break;
    }
}

/* Returns 0. */
s32 actor_action_two_default_zero_stub(void) {
    return 0;
}

/* Tells whether the actor may break off its action: when it is idle in a zone, or when a control in mask 0xB3F is
   pressed and its policy allows it. */
s32 allow_broad_action_interrupt_only_when_ce2_bit80_and_control_mask_b3f(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    if (o->unkCE2 & 0x80) {
        if (o->ctrl.cur & 0xB3F) {
            if (apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Puts the actor in action 2, substate 1 when its resource and a control bit allow it (returns 1), else applies
   the control policy and returns 0. */
s32 enter_resource_state_one_on_low_control_bits_else_run_policy_but_return_zero(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    if ((u16)o->unkCA8 != 0 && (o->ctrl.cur & 3)) {
        o->act[0] = 2;
        o->act[1] = 1;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o);
    return 0;
}

/* Tells whether the actor may break off its action: when it is idle in a zone, or when a control in mask 0xB3F is
   pressed and its policy allows it. */
s32 allow_second_broad_action_interrupt_only_when_ce2_bit80_and_control_mask_b3f(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    if (o->unkCE2 & 0x80) {
        if (o->ctrl.cur & 0xB3F) {
            if (apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Returns 1 when the actor holds item 0x198 in an active slot; takes an inactive copy out of its inventory. */
s32 check_inventory_content_198_and_remove_inactive_first_match(DrawObjFull *o) {
    u8 slot = Char_FindItemSlot(o, 0x198);

    if (slot == 0) {
        return 0;
    }
    if (D_003967D0[slot].active == 0) {
        Char_TakeOutItem(o, slot);
        Char_TidyItems(o);
        return 0;
    }
    return 1;
}

/* Runs the handler for the actor's action from jtbl_006D5BD8. */
void func_0055F560(Thing *t) {
    jtbl_006D5BD8[t->act[0]](t);
}

/* Job step: claims the item's slot for o for 300 frames, then waits for the answer: step 3 when o got it, step 2
   (with a message for our player) when somebody else has it. */
/* match: the claim slot is read into a local before the first test (the original loads it in the branch delay slot). */
void func_00571820(Job *job, DrawObjFull *o) {
    s32 slot = job->args[2];

    if (*(s8 *)&job->unk5 == 0) {
        claim_timed_slot(slot, 1, 300, o->kind);
        (*(s8 *)&job->unk5)++;
        job->unk7[1] = 1;
        return;
    }
    switch (classify_timed_claim_slot_with_explicit_owner_fallback(slot, o->kind)) {
    case 0:
        job->step = 2;
        job->unk5 = 0;
        if (o->isNpc == 0 && job->args[0] == 10) {
            request_mode0_spk_text_with_explicit_lifetime_priority_and_zero_delay(job->args[4], 0x3C, 0);
        }
        break;
    case 1:
        job->step = 3;
        job->count = 1;
        break;
    case 2:
        break;
    }
}

/* Tells whether four digit bytes of a task match the given four-digit code. */
s32 compare_four_task_digit_bytes_against_code(u8 *task, u8 *code) {
    if (code[0] == task[0x14] && code[1] == task[0x16] && code[2] == task[0x18] && code[3] == task[0x1A]) {
        return 1;
    }
    return 0;
}

void display_at_most_two_indexed_resource(s32 msg, u16 color, s32 mode) {
    s32 *p;
    s32 n;

    if (((PackEntry *)(D_0030660C[0] + 4))->offset != 0) {
        /* match: one pointer holds the entry and then its line offsets, and the entry's address is built in two
           steps; this gives the original's registers and operand order. */
        p = (s32 *)(msg * sizeof(PackEntry));
        p = (s32 *)((s32)p + (s32)(D_0030660C[0] + 4));
        n = ((PackEntry *)p)->count;
        p = (s32 *)(D_0030660C[0] + ((PackEntry *)p)->offset);
        if (n--) {
            create_text_message_unless_suppressed(mode, 0x50, 0x17C, color, 0x18, D_0030660C[0] + p[0]);
            if (n != 0) {
                create_text_message_unless_suppressed(mode, 0x50, 0x198, color, 0x18, D_0030660C[0] + p[1]);
            }
        }
        apply_eight_text_bank_auxiliary_bit_commands_except_selector_two_candidate(0, msg);
    }
}

/* Shows vol lines of the text table ch, for file frames, with priority 0. */
// src: MH1 0x001009B0
void str_play_vol(int ch, int file, int vol) {
    str_play_sub(ch, file, vol, 0);
}

/* Counts down the actor's wait, then moves it to its next substate with the sliding contact flag set; until then
   slides it. */
void enable_sliding_contact_flag(DrawObjFull *o) {
    /* match: the s16 temporary gives the original's sign re-extension of the decremented halfword. */
    s16 t = o->unkC - 1;

    o->unkC = t;
    if (t < 0) {
        o->act[1] = 3;
        o->act[2] = 0;
        o->unkF4[0x21] |= 1;
    } else {
        integrate_slider_velocity(o);
        apply_x_displacement_to_bound_pose_and_linked_entity_candidate(o);
    }
}

/* Counts down a pause, then starts the actor's return along positive x with a sound and a 480-frame timer. */
void begin_positive_x_return_after_pause(DrawObjFull *o) {
    /* match: the s16 temporary gives the original's sign re-extension of the decremented halfword. */
    s16 t = o->unkC - 1;

    o->unkC = t;
    if (t < 0) {
        o->act[1]++;
        o->unkC0[0] = 5.75f;
        o->unkCC[0] = 0.0f;
        o->unkF0 = 5.75f;
        o->unkD8[0] = 0.0f;
        o->unkC = 0x1E0;
        request_bank2_sound_remapped(o->unk38, 0x7A);
    }
}

/* Moves the actor along x and, when it reaches its limit, snaps it to its home position and ends the move. */
void advance_positive_x_return_and_snap(DrawObjFull *o) {
    integrate_slider_velocity(o);
    apply_x_displacement_to_bound_pose_and_linked_entity_candidate(o);
    if (!(o->unk38[0] < FIELD(o, f32, 0x508))) {
        o->act[0] = 3;
        o->act[1] = 0;
        *(Vec3 *)o->unk38 = *(Vec3 *)D_006D5FC8;
    }
}

/* Sets byte 0x40 of an enemy set and, in an online session, sends it to the other players as message 0x39; online a set
   whose unk2B is 1 stays as it is. */
void write_record40_and_optionally_send_type39_event_candidate(EnemySet *rec, u8 value) {
    if (is_session_submode_1_or_2() == 1) {
        if (rec->unk2B == 1) {
            return;
        }
        D_0071A000[0] = 0x39;
        D_0071A001[0] = 6;
        D_0071A003[0] = rec->index;
        D_0071A004[0] = value;
        func_001AF000(8, D_0071A000, 0, 4);
    }
    rec->unk3B[5] = value;
}

/* Sets byte 0x39 of an enemy set the same way, with message 0x34. */
void write_record39_and_optionally_send(EnemySet *rec, u8 value) {
    if (is_session_submode_1_or_2() == 1) {
        if (rec->unk2B == 1) {
            return;
        }
        D_0071A000[0] = 0x34;
        D_0071A001[0] = 6;
        D_0071A003[0] = rec->index;
        D_0071A005[0] = value;
        func_001AF000(8, D_0071A000, 0, 4);
    }
    rec->unk39 = value;
}

/* Sets byte 0x2A of an enemy set the same way, with message 0x32. */
void write_record2a_and_optionally_send(EnemySet *rec, u8 value) {
    if (is_session_submode_1_or_2() == 1) {
        if (rec->unk2B == 1) {
            return;
        }
        D_0071A000[0] = 0x32;
        D_0071A001[0] = 6;
        D_0071A003[0] = rec->index;
        D_0071A005[0] = value;
        func_001AF000(8, D_0071A000, 0, 4);
    }
    rec->unk2A = value;
}

/* Runs the callback for the actor's class: one table when the game is idle and the actor is flagged, another
   otherwise. */
void dispatch_guest_callback_category(DrawObjFull *o) {
    if (is_idle() == 1 && o->unkF4[0xC] != 0) {
#ifdef VERSION_F2
        D_0074DEA0[o->type](o);
#else
        D_006D6600[o->type](o);
#endif
    } else {
#ifdef VERSION_F2
        D_0074DE40[o->type](o);
#else
        D_006D65A0[o->type](o);
#endif
    }
}

/* Tells whether four digit bytes of a task match the given four-digit code. */
s32 compare_four_task_digit_bytes_code(u8 *task, u8 *code) {
    if (code[0] == task[0x14] && code[1] == task[0x16] && code[2] == task[0x18] && code[3] == task[0x1A]) {
        return 1;
    }
    return 0;
}

/* Sets event flag 0x28 when the scenario is 0x23 and the room is 0x20. */
void set_flag28_only_for_scenario23(void) {
    if (D_003065AA[0] == 0x23) {
        if (D_003065AC[0] == 0x20) {
            EvFlag_PutAsOurs(0x28, 1);
        }
    }
}

/* Job: destroys the first item 0x34C2 its player carries and ends. */
void consume_inventory_content34C2(Job *j) {
    destroy_first_matching_inventory_content(&D_00476DD0[j->player], 0x34C2);
    Job_Clear(j);
}

/* Job: clears the player flag args[0] for the job's player and ends. */
void clear_flag60_for_record_owner(Job *j) {
    PlayerFlag_Put(j->args[0], 0, j->player);
    Job_Clear(j);
}

/* Job: sets the player flag args[0] for the job's player and ends. */
void set_flag60_for_record_owner(Job *j) {
    PlayerFlag_Put(j->args[0], 1, j->player);
    Job_Clear(j);
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_31_f2.c. */
void dispatch_ce_three_motion_indexed_surface(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x48, o, 0, speed);
        MotEvent_Footstep(0x6E, o, 0, speed);
        MotEvent_Effect(0x22, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x48, o, 6, 0x82, 0, speed);
        MotEvent_Effect(0x6E, o, 6, 0x81, 0, speed);
        break;
    case 0x66:
        MotEvent_Footstep(0x1C, o, 0, speed);
        MotEvent_Footstep(0x46, o, 0, speed);
        MotEvent_Footstep(0x72, o, 0, speed);
        MotEvent_Footstep(0xA0, o, 0, speed);
        MotEvent_Effect(0x1C, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0x46, o, 6, 0x42, 0, speed);
        MotEvent_Effect(0x72, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0xA0, o, 6, 0x42, 0, speed);
        break;
    case 0x67:
        MotEvent_Footstep(0x1C, o, 1, speed);
        MotEvent_Footstep(0x36, o, 1, speed);
        MotEvent_Sound(0x3A, o, 2, 8, speed);
        MotEvent_Effect(0x1C, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x36, o, 6, 0x82, 0, speed);
        break;
    case 0x68:
        MotEvent_Footstep(8, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
    case 0x173:
    case 0x175:
    case 0x176:
    case 0x177:
    case 0x178:
    case 0x179:
        break;
    case 0x130:
        MotEvent_Sound(0x16, o, 2, 3, speed);
        MotEvent_Attack(0x1E, o, 0, 0x7A, speed);
        MotEvent_Footstep(0x30, o, 0, speed);
        MotEvent_Footstep(0x60, o, 0, speed);
        break;
    case 0x133:
        MotEvent_Footstep(0x26, o, 0, speed);
        MotEvent_Footstep(0x46, o, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x12, o, 0, 1, speed);
        MotEvent_Sound(0x12, o, 2, 3, speed);
        MotEvent_Attack(0xC, o, 2, 0, speed);
        MotEvent_Attack(0x14, o, 3, 0, speed);
        break;
    case 0x172:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        break;
    case 0x174:
        MotEvent_Footstep(0x14, o, 0, speed);
        break;
    }
    switch (o->unk1F2) {
    case 0x17A:
        MotEvent_Footstep(0x12, o, 0, speed);
        MotEvent_Footstep(0x20, o, 0, speed);
        break;
    case 0x17B:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x16, o, 0, speed);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_41_f2.c. */
/* The same for another item's motions. */
void dispatch_ce_nine_motion_indexed_surface(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x46, o, 0, speed);
        MotEvent_Effect(0x1A, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x46, o, 6, 0x82, 0, speed);
        break;
    case 0x66:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x4E, o, 0, speed);
        MotEvent_Footstep(0x7E, o, 0, speed);
        MotEvent_Footstep(0xB1, o, 0, speed);
        MotEvent_Effect(0x1A, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0x4E, o, 6, 0x42, 0, speed);
        MotEvent_Effect(0x7E, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0xB1, o, 6, 0x42, 0, speed);
        break;
    case 0x67:
        MotEvent_Footstep(0x16, o, 1, speed);
        MotEvent_Footstep(0x30, o, 1, speed);
        MotEvent_Sound(0x34, o, 2, 8, speed);
        MotEvent_Effect(0x16, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x30, o, 6, 0x82, 0, speed);
        break;
    case 0x68:
        MotEvent_Footstep(8, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
        break;
    case 0x125:
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x3E, o, 0, speed);
        break;
    case 0x12C:
        MotEvent_Footstep(0xA, o, 0, speed);
        MotEvent_Sound(0xA, o, 2, 8, speed);
        break;
    }
}

/* Starts a message's camera cut from a chunk: each channel in an entry's mask (the first one set) gets the entry's
   keys, and the cut ends at the last time of channel 1. */
void install_camera_chunk_channels(u8 *data) {
    CutEntry *entry;
    u32 mask;
    u32 keyCount;
    u32 size;
    CutKey *keys;
    u32 i;
    u32 channel;
    u32 count;
    u32 n;

    D_0035FF60.time = 0.0f;
    D_0035FF60.on = 1;
    count = ((CutChunk *)data)->entryCount;
    data += 0x24;
    for (i = 0; i < 12; i++) {
        D_0035FF60.keys[i] = NULL;
    }
    for (n = 0; n < count; n++) {
        entry = (CutEntry *)data;
        mask = entry->mask;
        keys = entry->keys;
        keyCount = entry->keyCount;
        size = entry->size;
        for (channel = 0; channel < 12; channel++) {
            if (mask & (0x20 << channel)) {
                D_0035FF60.keys[channel] = keys;
                if (channel == 1) {
                    D_0035FF60.end = keys[keyCount - 1].time;
                }
                break;
            }
        }
        data += size & ~3;
    }
}

/* Empty function. */
void collision_proxy_type_ten_empty_original(void) {
}

/* For a collision proxy of a locally controlled class 0 actor, queues the actor's callback record and stores the
   proxy's value. */
void collision_proxy_request_class_zero_actor(DrawObjFull *proxy) {
    DrawObjFull *a = (DrawObjFull *)proxy->model;

    if (a->type == 0) {
        if (is_locally_controlled_actor(a)) {
            install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(8, 9, D_006D67C4[0],
                                                                                              a->kind);
            D_00387F50[0] = FIELD(proxy, u8, 0x40);
        }
    }
}

/* Sets the three floats at 4 of o's model's D_004BEEF0 entry. */
void set_three_model_instance_scale_fields(void *o, f32 x, f32 y, f32 z) {
    u8 *e = D_004BEEF0[FIELD(FIELD(o, void *, 0x34), u16, 0x8)];

    FIELD(e, f32, 0x4) = x;
    FIELD(e, f32, 0x8) = y;
    FIELD(e, f32, 0xC) = z;
}

/* Creates the effect of resource 1 at pos, following a copy of the matrix when one is given, with a variant number,
   and starts its parts. */
void create_delayed_sample_effect(Mat44 *basis, f32 *pos, u8 variant) {
    Obj250L *p;
    void *table[2];
    void *def;
    void *parts;

    if ((p = create_render_work_for_resolved_resource_candidate(1)) != NULL) {
        select_render_work_resource_variant_candidate(p, 1, -1);
        resolve_global_scene_track_header_and_relative_group_pointer((s32)p, table, (u16)p->unk206);
        def = table[0];
        parts = table[1];
        p->unk0 = 1;
        p->update = update_sampled_effect;
        p->unk4 = variant;
        p->draw = D_00343030;
        p->ofs[0] = pos[0];
        p->ofs[1] = pos[1];
        p->ofs[2] = pos[2];
        p->mtx = NULL;
        if (basis != NULL) {
            flmatCopy((f32 *)&p->unk50, (f32 *)basis);
            p->mtx = &p->unk50;
        }
        p->flags = 0x1A193;
        initialize_render_work_child_matrix_records_candidate(p, def, parts, -0xF);
    }
}

/* Builds a basis or look-at matrix for a player owner's contact hit and spawns its floor-dependent hit effect. */
void Eff_SpawnPlayerHitByFloor(ContactBasisHit *h, f32 *pos, f32 *nrm, f32 *vel, u8 floorKind) {
    f32 up[3];
    f32 eye[3];
    Mat44 m;

    if (h->owner != NULL && h->owner->kind == 0) {
        switch (h->basisKind) {
        case 1:
            up[0] = 0.0f;
            up[1] = 1.0f;
            up[2] = 0.0f;
            Mat_BuildBasisZY(&m, nrm, up);
            m.m[3][2] = 0.0f;
            m.m[3][1] = 0.0f;
            m.m[3][0] = 0.0f;
            spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate(
                (Character *)h->owner, (f32 *)&m, &h->pos, h->effectKind);
            break;
        case 2:
            func_003404F0(eye, pos, vel);
            up[0] = 0.0f;
            up[1] = 0.0f;
            up[2] = 1.0f;
            flmatMakeLookAt(&m, eye, pos, up);
            m.m[3][2] = 0.0f;
            m.m[3][1] = 0.0f;
            m.m[3][0] = 0.0f;
            if ((floorKind & 0x81) == 0x81) {
                *(Vec3 *)up = *(Vec3 *)pos;
                up[1] += 1.0f;
                spawn_table_selected_actor_effect_and_position_notification_candidate(
                    h->owner, 0, up, h->effectKind);
            } else {
                spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate(
                    (Character *)h->owner, (f32 *)&m, (Vec3 *)pos, h->effectKind);
            }
            break;
        }
    }
}

/* Counts down a particle's delay, then jitters its base position, randomizes its spin, and starts it. */
void Eff_StepSpinShrinkFade(Obj250L *p) {
    SpinFadeEffect *e = (SpinFadeEffect *)p;

    if (--e->timer <= 0) {
        e->visible = 1;
        e->step = 1;
        e->pos.x = (e->base.x + (f32)(random_number(1) & 0xF)) - 7.0f;
        e->pos.y = (e->base.y + (f32)(random_number(1) & 0xF)) - 7.0f;
        e->pos.z = (e->base.z + (f32)(random_number(1) & 0xF)) - 7.0f;
        e->base = e->pos;
        e->rot[0] = e->spinX = random_number(1);
        e->rot[1] = e->spinY = random_number(1);
        e->rot[2] = e->spinZ = random_number(1);
        build_render_work_matrix_from_short_angles_and_position_candidate((Enemy *)e);
        e->vel[0] = 0.0f;
        e->vel[1] = 5.0f + (f32)(random_number(1) & 0xF);
        e->vel[2] = (f32)(random_number(1) & 0x7F) / 10.0f;
        e->seed = random_number(1);
        e->acc[0] = 0.0f;
        e->acc[1] = D_00239D20;
        e->acc[2] = 0.0f;
        e->timer = 3;
        e->fade = D_00239D24;
    }
}

/* Interpolates chest breath bone y-offsets 24 and 26 toward, at, or back from the first keyframe over breathTimer. */
void Char_LerpBreathNodes(Character *o, s32 step, u8 phase) {
    BreathKey *k;
    BreathJointMat **joints;
    u32 dur;

    if (o->form == 0 && D_0048BF88[0] != 0) {
        if ((u8)o->motionGroup != 0) {
            k = D_006D75D0;
        } else {
            k = D_006D75A0;
        }
        joints = ((BreathModelView *)o->model)->joints;
        switch (phase) {
        case 0:
            dur = o->breathTimer;
            joints[24]->y = k[0].val + ((k[1].val - k[0].val) / (f32)dur) * ((f32)dur - (f32)step);
            break;
        case 1:
            joints[24]->y = k[1].val;
            break;
        case 2:
            dur = o->breathTimer;
            joints[24]->y = k[1].val + ((k[0].val - k[1].val) / (f32)dur) * ((f32)dur - (f32)step);
            break;
        }
        joints[26]->y = joints[24]->y;
    }
}

#ifndef VERSION_F2
/* Spawns effect resId at room item slot's table offset rotated into world space. */
void Eff_SpawnAtItemSlotOffset(ItemObj *item, s32 slot, s32 resId) {
    f32 world[3];
    Obj250L *e;

    if ((e = create_render_work_for_resolved_resource_candidate(resId)) != NULL) {
        select_render_work_resource_variant_candidate(e, resId, 0);
        e->unk0 = 1;
        e->unk1 = 0;
        e->update = func_0055F870;
        e->draw = func_00341EB0;
        e->kind = 0x1B;
        e->unk4 = slot;
        e->unk30 = 0;
        flmatInit(&e->unk50);
        flmatCopy33(&e->unk50, item->mat);
        flmatGetTrans(&e->unkC0[0x18], item->mat);
        flvecApplyMat33(world, &D_006D7DB0[slot].x, item->mat);
        func_003404F0((f32 *)&e->unkC0[0x18], (f32 *)&e->unkC0[0x18], world);
        e->mtx = &e->unk50;
        e->flags = 0x8193;
        e->unk1F4 = D_00363950;
    }
}

/* Sets one of four fixed stand positions, headings, and walk radii from job args[0] (0x30..0x34) once. */
void Job_InitFourTargetPoses(Job *j, Character *o) {
    if ((s8)j->unk5 == 0) {
        j->unk5 = 1;
        if (j->args[0] == 0x30) {
            o->standPos[0] = 10100;
            o->standPos[1] = 1100;
            o->standPos[2] = 10720;
            o->standHeading = 0x8000;
            o->walkOn = 200.0f;
            publish_actor_pending_interaction_code_candidate((DrawObjFull *)o, 0x18);
        }
        if (j->args[0] == 0x31) {
            o->standPos[0] = 10100;
            o->standPos[1] = 1100;
            o->standPos[2] = 10500;
            o->standHeading = 0;
            o->walkOn = 200.0f;
            publish_actor_pending_interaction_code_candidate((DrawObjFull *)o, 0x18);
        }
        if (j->args[0] == 0x33) {
            o->standPos[0] = 9416;
            o->standPos[1] = 300.0f;
            o->standPos[2] = 9469;
            o->standHeading = 0xB798;
            o->walkOn = 210.0f;
            publish_actor_pending_interaction_code_candidate((DrawObjFull *)o, 0x18);
        }
        if (j->args[0] == 0x34) {
            o->standPos[0] = 9228;
            o->standPos[1] = 300.0f;
            o->standPos[2] = 9432;
            o->standHeading = 0x391C;
            o->walkOn = 200.0f;
            publish_actor_pending_interaction_code_candidate((DrawObjFull *)o, 0x18);
        }
    }
}
#endif
