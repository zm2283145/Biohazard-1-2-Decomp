/* FILE 2 ONLY | game > not sorted yet > not_sorted_yet_37_f2.c */
/* Not sorted yet. */

#include "common.h"
#include "motionm.h"
#include "options.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "ver.h"
#include "sce.h"
#include "actor_f2.h"
#include "vu0.h"

/* A falling-pose effect (a body part or an item that tumbles forward and lands). */
typedef struct FallingPose {
    u8 pad00;
    s8 visible; /* 0x001 */
    u8 pad02[0x8 - 0x2];
    u8 step; /* 0x008 */
    u8 pad09[0x28 - 0x9];
    void *owner; /* 0x028: the actor it came from */
    u8 pad2C[0x38 - 0x2C];
    f32 pos[3]; /* 0x038 */
    u8 pad44[0x90 - 0x44];
    s16 angle[3]; /* 0x090 */
    u8 pad96[0xC4 - 0x96];
    f32 fallSpeed; /* 0x0C4 */
    u8 padC8[0xD0 - 0xC8];
    f32 gravity; /* 0x0D0 */
    u8 padD4[0x115 - 0xD4];
    u8 flags115; /* 0x115 */
    u8 pad116[0x170 - 0x116];
    f32 floorY; /* 0x170 */
} FallingPose;

/* The smoothing block of a positional sound task: gain and pan move from their old value to a new one over four
   updates. */
typedef struct SoundSmoothing {
    s16 gainFrames; /* 0x00: updates left for the gain */
    s16 panFrames; /* 0x02 */
    s32 gain; /* 0x04: the value sent to the sound */
    s32 pan; /* 0x08 */
    s32 gainTarget; /* 0x0C */
    s32 panTarget; /* 0x10 */
    f32 gainStep; /* 0x14 */
    f32 panStep; /* 0x18 */
    s16 id; /* 0x1C: the sound */
    u8 option; /* 0x1E: the sound option the sound was started with */
    u8 pad1F;
} SoundSmoothing;

typedef struct PositionalSoundTask {
    u8 pad00[8];
    u8 step; /* 0x08 */
    u8 pad09[0xC - 0x9];
    s16 id; /* 0x0C */
    u8 pad0E[0x70 - 0xE];
    f32 pos[3]; /* 0x70: where the sound is */
    u8 pad7C[0x80 - 0x7C];
    SoundSmoothing smooth; /* 0x80 */
} PositionalSoundTask;

extern s32 D_0021C954[];
extern f32 D_0024917C; /* the fall acceleration */
void attach_contact_descriptor_from_three_banks_to_owner_packet(void *o, s32 a, s32 b);
void request_actor_bone_offset_child_resource64_with_callback580230_candidate(void *o);
void construct_actor_bone_offset_resource65_with_callback57fd50_candidate(void *o);
void clear_pose_work_active_and_render_flags_then_return_pool_record(void *o);
void request_spatial_actor_sound_bank12(void *owner, s32 sound, s32 a);
s32 compute_placed_sound_volume_pan(f32 *pos, s32 a, s32 *out1, s32 *out2);
s32 request_linked_sound_descriptor_events(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2, s32 flag);
void change_linked_sound_descriptor_events(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void activate_actor_animation_track_banks(void *t);
void Char_SaveStart(DrawObjFull *t);
void Char_StartMotion(DrawObjFull *t, s32 id, f32 start, f32 blend);

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);   /* > 0: the motion has ended */
void func_0057CC60(Thing *t, s16 motion, f32 start, f32 blend);
void func_006F1F50(Thing *t, s32 a);

extern u8 D_0023BF7C;
void func_0057CB50(Thing *t, s16 motion, f32 start, f32 blend);
extern void (*D_00750340[])(ActorF2 *);
void func_0070AB80(ActorF2 *a);

/* The actor's rotation and position, copied whole. */
typedef struct Rot4 {
    s16 v[4];
} Rot4;
typedef struct Pos3 {
    f32 v[3];
} Pos3;

/* Per-frame task of a falling-pose effect: the first step starts the fall (speed -2 and the floor height under it);
   the second moves it forward by 1.5 times its facing, drops it by the fall speed and, when it reaches the floor,
   lands it, marks it done, frees its pose work and plays the landing sound of its owner. */
void advance_forward_falling_pose_effect_and_request_owner_sound_on_floor_contact(FallingPose *e) {
    f32 rot[16];
    f32 moved[3];
    f32 forward[3];
    u8 kind;

    flmatInit(rot);
    switch (e->step) {
    case 0:
        e->step++;
        e->visible = 1;
        e->fallSpeed = -2.0f;
        e->gravity = D_0024917C;
        e->floorY = Coll_GetFloorHeight(e->pos, &kind, 0xFF);
        attach_contact_descriptor_from_three_banks_to_owner_packet(e, 3, 1);
        request_actor_bone_offset_child_resource64_with_callback580230_candidate(e);
        construct_actor_bone_offset_resource65_with_callback57fd50_candidate(e);
        break;
    case 1:
        func_00340210(e->angle[0], e->angle[1], e->angle[2], rot);
        forward[0] = 0.0f;
        forward[1] = 0.0f;
        forward[2] = 1.0f;
        flvecApplyMat33(moved, forward, rot);
        e->pos[0] += (f32)(1.5 * moved[0]);
        e->pos[2] += (f32)(1.5 * moved[2]);
        e->pos[1] += e->fallSpeed;
        if (e->pos[1] > e->floorY) {
            e->fallSpeed += e->gravity;
            break;
        }
        e->step++;
        e->pos[1] = e->floorY;
        e->flags115 |= 1;
        clear_pose_work_active_and_render_flags_then_return_pool_record(e);
        request_spatial_actor_sound_bank12(e->owner, 7, 0);
        break;
    }
}

/* Puts the actor in action 1, substate 0 and starts motion 0x2050. */
void func_0059E430(DrawObjFull *t) {
    t->unk31[1] = 0xFF;
    t->unk54F = 0;
    t->unk548 &= ~1;
    t->act[0] = 1;
    t->act[1] = 0;
    t->act[2] = 1;
    t->act[3] = 0;
    Char_SaveStart(t);
    Char_StartMotion(t, 0x2050, 0.0f, 10.0f);
    activate_actor_animation_track_banks(t);
}

/* Per-frame task of a sound that follows a position: the first call starts the sound at the volume and pan the
   listener's position gives; later calls restart it when the sound option changes, otherwise they ease the volume
   and pan to a new target over four updates. */
void request_positional_sound_and_smooth_gain_pan_changes_over_four_updates_candidate(PositionalSoundTask *t) {
    SoundSmoothing *s = &t->smooth;
    s32 gain;
    s32 pan;
    s32 optionChanged;
    s32 update;

    switch (t->step) {
    case 0:
        t->step++;
        s->option = D_00306590.sound;
        s->id = t->id;
        compute_placed_sound_volume_pan(t->pos, D_0021C954[0], &s->gainTarget, &s->panTarget);
        s->gain = s->gainTarget;
        s->pan = s->panTarget;
        request_linked_sound_descriptor_events(2, (u16)s->id, 0, s->gainTarget, s->panTarget, -1, 0);
        change_linked_sound_descriptor_events(2, (u16)s->id, 0, s->gainTarget, s->panTarget, 0x2000);
        t->id = 4;
        /* fall through */
    case 1:
        optionChanged = 0;
        if (s->option != D_00306590.sound) {
            s->option = D_00306590.sound;
            optionChanged = 1;
        }
        compute_placed_sound_volume_pan(t->pos, D_0021C954[0], &gain, &pan);
        if (!optionChanged) {
            if (s->gainTarget != gain) {
                s->gain = s->gainTarget;
                s->gainTarget = gain;
                s->gainFrames = 4;
                s->gainStep = (f32)(s->gainTarget - s->gain) / 4.0f;
            }
            if (s->panTarget != pan) {
                s->pan = s->panTarget;
                s->panTarget = pan;
                s->panFrames = 4;
                s->panStep = (f32)(s->panTarget - s->pan) / 4.0f;
            }
            update = 0;
            if (s->gainFrames != 0) {
                if (--s->gainFrames == 0) {
                    s->gain = s->gainTarget;
                } else {
                    s->gain = (f32)s->gain + s->gainStep;
                }
                update = 1;
            }
            if (s->panFrames != 0) {
                if (--s->panFrames == 0) {
                    s->pan = s->panTarget;
                } else {
                    s->pan = (f32)s->pan + s->panStep;
                }
                update = 1;
            }
        } else {
            update = 1;
            s->gainTarget = gain;
            s->gain = s->gainTarget;
            s->panTarget = pan;
            s->pan = s->panTarget;
        }
        if (update != 0) {
            change_linked_sound_descriptor_events(2, (u16)s->id, 0, s->gain, s->pan, 0x2000);
        }
        return;
    }
}

/* Starts motion from frame start, blending over 10 frames in action 1; the same motion just
   runs on. */
void select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (t->act[0] == 1) {
            blend = 10.0f;
        }
        func_0057CC60(t, motion, start, blend);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* Starts a step in its first phase and steps the animation in its second. */
void func_006F1A40(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006F1F50(t, 2);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Starts the given motion (with a blend unless the actor is in action 0) or ticks it when it is already playing. */
void func_006F1F50(Thing *t, s32 motion) {
    f32 blend = 10.0f * (f32)D_0023BF7C;

    if (t->unk520 != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        }
        func_0057CB50(t, motion, 0.0f, blend);
        return;
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Saves the actor's previous position and rotation, then runs its action handler. */
void func_0070A0A0(ActorF2 *a) {
    a->unk546 = 0x17;
    a->unk32 = 0xFF;
    a->unkBBD = 1;
    *(Pos3 *)a->prevPos = *(Pos3 *)a->pos;
    *(Rot4 *)a->prevRot = *(Rot4 *)a->rot;
    D_00750340[a->act[0]](a);
    func_0070AB80(a);
}
