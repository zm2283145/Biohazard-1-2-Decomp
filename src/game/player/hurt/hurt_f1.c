// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | game > player > hurt > hurt_f1.c */
/* GAME.BIN (File 1): character action states written from their assembly. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "gamedecl.h"
#include "options.h"
#include "thing.h"
#include "vu0.h"

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);
void Char_DropHeldItems(DrawObjFull *o, s32 a);
void Char_KnockDown(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);
void or_primary_animation_track_flags_82(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void request_random_actor_sound_variant(DrawObjFull *o);
void Effect_RecordHeight(DrawObjFull *o);
void request_class0_actor_sound(DrawObjFull *o, s32 a);
void play_footstep_sound(DrawObjFull *o, s8 kind);
void Eff_SpawnWaterSplash(DrawObjFull *o, s32 a);
void spawn_effect41_at_actor_node_xz_and_actor_height_candidate(DrawObjFull *o);

/* The model's root part, whose offset the sinking sequence moves. */
typedef struct {
    u8 pad0[0x70];
    f32 offset[3];          /* 0x70 */
} ModelRoot;

extern u8 D_006DC208[];

Vec3 D_006D6F00 = {
    -72.0f,
    -200.0f,
    0.0f,
};

u8 D_006DC210[16] = {
    16, 0, 0, 0, 162, 3, 162, 3, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* Runs a character's drop onto a surface: it looks at the floor under it to choose a fall, a landing or a sinking
   motion, plays it, and ends with the character knocked down.
   File 1 only. */
void tick_secondary_three_surface_selected_fall_land_or_model_sink_sequence_candidate(DrawObjFull *o) {
    u8 floor = 0;

    o->moveFlags |= 0x1E;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x31;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->act[2]++;
        *(f32 *)&o->unk4E4[0] = 0.0f;
        *(f32 *)&o->unk4E4[1] = 0.0f;
        *(f32 *)&o->unk4E4[2] = 0.0f;
        if (o->inWater) {
            Vec3 spot = D_006D6F00;
            flvecRotY(&spot.x, D_00239D30 * (s32)(u16)o->unk92 / 65536.0f);
            spot.x += o->pos[0];
            spot.y += o->pos[1];
            spot.z += o->pos[2];
            Coll_GetFloorHeight(&spot.x, &floor, 0x81);
            o->act[3] = floor != 0x81;
            o->act[2] = 10;
        } else {
            Vec3 spot = *(Vec3 *)o->pos;
            spot.y -= 200.0f;
            Coll_GetFloorHeight(&spot.x, &floor, 0xFF);
            if (floor != 0xFF) {
                o->act[2] = 20;
            } else {
                o->act[2] = 30;
            }
        }
        request_random_actor_sound_variant(o);
        Effect_RecordHeight(o);
        or_primary_animation_track_flags_82(o);
        switch (o->act[2]) {
        case 10:
            Char_StartMotionRef(o, D_006DC208, 0.0f, 0.0f);
            break;
        case 20:
            Char_StartMotionRef(o, D_006DC210, 0.0f, 0.0f);
            break;
        case 30:
            Char_StartMotionRef(o, D_006DC208, 0.0f, 0.0f);
            request_class0_actor_sound(o, 5);
            break;
        }
        activate_actor_animation_track_banks(o);
        break;
    case 10:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) == 1) {
            o->act[2]++;
        }
        if (o->act[3] != 0) {
            *(f32 *)&o->unk4E4[0] = 0.0f;
        }
        break;
    case 11:
        o->act[2]++;
        *(f32 *)&o->unk4E4[0] = 0.0f;
        *(f32 *)&o->unk4E4[1] = -18.0f / (gOptions.halfRate ? 1 : 2);
        *(f32 *)&o->unk4E4[2] = 0.0f;
        break;
    case 12:
        *(f32 *)&o->unk4E4[1] += -5.0f / (gOptions.halfRate ? 1 : 2);
        if (o->pos[1] + *(f32 *)&o->unk4E4[1] <= o->waterY) {
            *(f32 *)&o->unk4E4[0] = 0.0f;
            *(f32 *)&o->unk4E4[1] = 0.0f;
            *(f32 *)&o->unk4E4[2] = 0.0f;
            o->pos[1] = o->waterY;
            o->act[2]++;
            play_footstep_sound(o, 2);
        }
        break;
    case 13:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x1019, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        Eff_SpawnWaterSplash(o, 1);
        break;
    case 14:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) == 1) {
            o->act[2]++;
        }
        break;
    case 15:
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
        break;
    case 20:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed)) {
            o->act[2]++;
        }
        break;
    case 21:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x1042, 2.0f, 0.0f);
        spawn_effect41_at_actor_node_xz_and_actor_height_candidate(o);
        o->moveFlags &= ~2;
        break;
    case 22:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        o->moveFlags &= ~2;
        break;
    case 23:
        Char_KnockDown(o);
        o->moveFlags &= ~2;
        break;
    case 30:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            ModelRoot *root;
            o->act[2]++;
            o->timer0 = gOptions.halfRate ? 60 : 120;
            o->accel[0] = 0.0f;
            o->accel[1] = -8.0f / (gOptions.halfRate ? 1 : 2);
            o->accel[2] = 0.0f;
            root = (ModelRoot *)o->model->unk828;
            root->offset[0] += o->accel[0];
            root->offset[1] += o->accel[1];
            root->offset[2] += o->accel[2];
            o->accel[1] += -2.0f / (gOptions.halfRate ? 1 : 2);
        }
        break;
    case 31:
        if (--o->timer0 != 0) {
            ModelRoot *root = (ModelRoot *)o->model->unk828;
            root->offset[0] += o->accel[0];
            root->offset[1] += o->accel[1];
            root->offset[2] += o->accel[2];
            o->accel[1] += -2.0f / (gOptions.halfRate ? 1 : 2);
        } else {
            *(f32 *)&o->unk4E4[0] = 0.0f;
            *(f32 *)&o->unk4E4[1] = 0.0f;
            *(f32 *)&o->unk4E4[2] = 0.0f;
            o->status |= 0x120;
            o->hp = 0;
            Char_DropHeldItems(o, 0);
            o->motionKind = 0xA0;
            o->act[0] = 4;
            o->act[1] = 5;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            o->status |= 0x1000;
            serialize_actor_state_message_candidate(o, 1);
        }
        break;
    }
}
