/* FILE 2 ONLY | game > rooms > door_slot_motion_f2.c */
/* Door slot motion, File 2.

   File 2's side of the door slots described in door_slot_motion_f1.c. It matches the swinging task and the function
   that starts the sliding task; the sliding task itself and the rest of the door code are still assembly. The drafts
   show what they do:
   - start_door_slide_along_z_task starts the task that slides a door's model along its own z;
   - the draft that sets a slot's pose from the first segment of its curve;
   - the draft that picks a slot's program from the door zone;
   - the task that swings the door (it matches). */

#include "common.h"
#include "character.h"
#include "gamedecl.h"
#include "room.h"
#include "vu0.h"
#include "door_slot_tasks.h"

typedef struct {
    f32 offset;
    s32 frame;
} VariantYawKeyF2;

VariantYawKeyF2 D_0072F830[24] = {
    { 0.00993900001f, 0 },
    { 0.00651200023f, 9 },
    { -0.03314f, 13 },
    { -0.0691509992f, 15 },
    { -0.0952659994f, 16 },
    { -0.128502995f, 17 },
    { -0.171422005f, 18 },
    { -0.224115998f, 19 },
    { -0.349162996f, 21 },
    { -0.484315991f, 23 },
    { -0.557810009f, 24 },
    { -0.721849024f, 26 },
    { -0.935541987f, 29 },
    { -1.05935895f, 31 },
    { -1.10982597f, 32 },
    { -1.23318601f, 35 },
    { -1.64128494f, 47 },
    { -2.47088099f, 75 },
    { -2.61637402f, 81 },
    { -2.70977497f, 86 },
    { -2.76145101f, 90 },
    { -2.78893089f, 94 },
    { -2.79252696f, 96 },
    { 0.0f, -1 },
};

VariantYawKeyF2 D_0072F8F0[24] = {
    { 0.00473600021f, 0 },
    { 0.00651200023f, 9 },
    { -0.03314f, 13 },
    { -0.0691509992f, 15 },
    { -0.0952659994f, 16 },
    { -0.128502995f, 17 },
    { -0.171422005f, 18 },
    { -0.224115998f, 19 },
    { -0.349162996f, 21 },
    { -0.484315991f, 23 },
    { -0.557810009f, 24 },
    { -0.721849024f, 26 },
    { -0.935541987f, 29 },
    { -1.05935895f, 31 },
    { -1.10982597f, 32 },
    { -1.23318601f, 35 },
    { -1.55351198f, 44 },
    { -2.47088099f, 75 },
    { -2.61637402f, 81 },
    { -2.70977497f, 86 },
    { -2.76145101f, 90 },
    { -2.78893089f, 94 },
    { -2.79252696f, 96 },
    { 0.0f, -1 },
};

VariantYawKeyF2 D_0072F9B0[14] = {
    { -9.99999997e-07f, 0 },
    { -9.99999997e-07f, 3 },
    { -9.99999997e-07f, 8 },
    { -0.000379000005f, 14 },
    { -0.128502995f, 21 },
    { -0.484315991f, 27 },
    { -0.797308981f, 31 },
    { -1.10982597f, 36 },
    { -1.43355298f, 45 },
    { -1.60020804f, 54 },
    { -1.63199794f, 57 },
    { -1.64808905f, 60 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

VariantYawKeyF2 D_0072FA20[4] = {
    { -9.99999997e-07f, 0 },
    { -9.99999997e-07f, 8 },
    { -1.48353004f, 52 },
    { 0.0f, -1 },
};

VariantYawKeyF2 D_0072FA40[4] = {
    { -1.57079601f, 0 },
    { -1.57079601f, 1 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

VariantYawKeyF2 D_0072FA60[4] = {
    { -1.48353004f, 0 },
    { -1.48353004f, 1 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

VariantYawKeyF2 D_0072FA80[16] = {
    { -1.57079601f, 0 },
    { -1.57079601f, 8 },
    { -1.57079601f, 19 },
    { -1.57079601f, 23 },
    { -1.57079601f, 29 },
    { -1.51777804f, 36 },
    { -1.35140002f, 48 },
    { -1.21298397f, 57 },
    { -0.834281981f, 67 },
    { -0.436859012f, 74 },
    { -0.298927993f, 77 },
    { -0.0234529991f, 82 },
    { -0.000410000008f, 86 },
    { 0.0f, 90 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

VariantYawKeyF2 D_0072FB00[6] = {
    { -1.48353004f, 0 },
    { -1.500983f, 41 },
    { -1.500983f, 49 },
    { 0.0f, 105 },
    { 0.0f, 108 },
    { 0.0f, -1 },
};

VariantYawKeyF2 D_0072FB30[12] = {
    { -1.57079601f, 0 },
    { -1.53240597f, 2 },
    { -1.36932302f, 15 },
    { -1.10982597f, 24 },
    { -0.762997985f, 29 },
    { -0.484315991f, 33 },
    { -0.199119002f, 39 },
    { -0.000379000005f, 46 },
    { -9.99999997e-07f, 52 },
    { 0.0f, 80 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

VariantYawKeyF2 D_0072FB90[20] = {
    { -1.48353004f, 0 },
    { -1.48160398f, 1 },
    { -1.475927f, 2 },
    { -1.46664906f, 3 },
    { -1.45391905f, 4 },
    { -1.43788803f, 5 },
    { -1.41870606f, 6 },
    { -1.37148798f, 8 },
    { -1.31346595f, 10 },
    { -1.24584103f, 12 },
    { -1.16981304f, 14 },
    { -1.08658195f, 16 },
    { -0.95085597f, 19 },
    { -0.305489987f, 32 },
    { -0.166162997f, 35 },
    { -0.0797810033f, 37 },
    { -9.99999997e-07f, 39 },
    { 0.0f, 70 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

VariantYawKeyF2 D_0072FC30[28] = {
    { -1.99999999e-06f, 0 },
    { 2.49999994e-05f, 12 },
    { 2.7e-05f, 13 },
    { -0.0144950002f, 16 },
    { -0.27888599f, 23 },
    { -0.700793028f, 29 },
    { -0.868779004f, 32 },
    { -1.35134006f, 43 },
    { -1.50372803f, 51 },
    { -1.57584202f, 58 },
    { -1.59636605f, 61 },
    { -1.61817205f, 65 },
    { -1.63475204f, 71 },
    { -1.63719702f, 74 },
    { -1.64604294f, 85 },
    { -1.64891505f, 91 },
    { -1.64909303f, 95 },
    { -1.641554f, 98 },
    { -1.63451397f, 101 },
    { -1.616436f, 105 },
    { -1.60295796f, 109 },
    { -1.41658103f, 120 },
    { -0.986404002f, 127 },
    { -0.675813019f, 131 },
    { -0.0927240029f, 142 },
    { 3.60000013e-05f, 150 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

VariantYawKeyF2 D_0072FD10[10] = {
    { 0.0f, 0 },
    { 0.0f, 22 },
    { -1.25197101f, 45 },
    { -1.70898104f, 72 },
    { -1.61997795f, 114 },
    { -1.446118f, 120 },
    { -1.24542499f, 126 },
    { -0.222290993f, 142 },
    { 0.0f, 160 },
    { 0.0f, -1 },
};

VariantYawKeyF2 D_0072FD60[6] = {
    { 0.0f, 0 },
    { 0.0f, 22 },
    { -1.25197101f, 45 },
    { -1.70898104f, 72 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

DoorCurveKey *D_006EED60[16] = {
    (DoorCurveKey *)D_0072F830, (DoorCurveKey *)D_0072F8F0, (DoorCurveKey *)D_0072F9B0, (DoorCurveKey *)D_0072FA20,
    (DoorCurveKey *)D_0072FA40, (DoorCurveKey *)D_0072FA60, (DoorCurveKey *)D_0072FB30, (DoorCurveKey *)D_0072FB90,
    (DoorCurveKey *)D_0072FA80, (DoorCurveKey *)D_0072FB00, (DoorCurveKey *)D_0072FC30, (DoorCurveKey *)D_0072FD10,
    (DoorCurveKey *)D_0072FD60, (DoorCurveKey *)D_0072FD60, NULL, NULL,
};

extern u32 D_0072FE90[];

u32 D_0072FDD0[4] = {
    0x00000029U, 0x00000012U, 0x00000000U, 0xFFFFFFFFU,
};

u32 D_0072FDE0[4] = {
    0x00000029U, 0x00000000U, 0x00000000U, 0xFFFFFFFFU,
};

u32 D_0072FDF0[4] = {
    0x0000002AU, 0x00000050U, 0x00000000U, 0xFFFFFFFFU,
};

u32 D_0072FE00[8] = {
    0x00000029U, 0x00000000U, 0x0000002AU, 0x00000096U, 0x00000000U, 0xFFFFFFFFU, 0x00000000U, 0x00000000U,
};

u32 D_0072FE20[8] = {
    0x00000029U, 0x00000000U, 0x0000002AU, 0x000000A0U, 0x00000000U, 0xFFFFFFFFU, 0x00000000U, 0x00000000U,
};

u32 D_0072FE40[4] = {
    0x0000002AU, 0x00000069U, 0x00000000U, 0xFFFFFFFFU,
};

u32 D_0072FE50[4] = {
    0x0000002AU, 0x00000032U, 0x00000000U, 0xFFFFFFFFU,
};

u32 D_0072FE60[12] = {
    0x0000002AU, 0x00000032U, 0x00000000U, 0xFFFFFFFFU, 0x000000D8U, 0x00000012U, 0x00000000U, 0xFFFFFFFFU,
    0x00000067U, 0x00000012U, 0x00000000U, 0xFFFFFFFFU,
};

u32 D_0072FE90[28] = {
    (u32)D_0072FDD0, (u32)D_0072FDD0, (u32)D_0072FDE0, (u32)D_0072FDE0, 0x00000000U, 0x00000000U,
    (u32)D_0072FE60, (u32)D_0072FE50, (u32)D_0072FDF0, (u32)D_0072FE40, (u32)D_0072FE00, (u32)D_0072FE20,
    (u32)D_0072FDD0, (u32)D_0072FDD0, (u32)D_0072FE90, 0x00249F40U, 0x00249F48U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000021U, 0x3DE10300U, 0x00000022U, 0x3EDAD8C3U,
    0x00000023U,
};

/* For a player (type 0), starts the task that slides door model `model` along its own z; `set` picks the curve.

extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0xA0]; DoorCurveKey *v[1]; } f_D_006ED8D0;
} D_006ED840;
#undef D_006ED8D0
#define D_006ED8D0 (D_006ED840.f_D_006ED8D0.v)
   File 2 only. */
void start_door_slide_along_z_task(Character *o, u8 model, u8 set) {
    DoorCurveTask *t;

    if (o->type == 0 &&
        (t = create_callback_task(
             0, task_slide_door_slot_along_z)) != NULL) {
        bind_model_slot_to_external_pose_and_copy_current_pose(model, (Mat44 *)t->pose);
        t->slot = model;
        t->set = set;
        t->owner = o;
    }
}

/* Sets a door slot's pose from the first segment of its curve at the slot's time, without stepping the slot: the model
   slot's matrix is turned, slid or lifted by the curve's value, as the slot's mode says.
   File 2 only. */
static inline f32 Offset(f32 base, f32 by) {
    return base + by;
}

void set_door_slot_pose_from_first_key(DoorSlot *t) {
    Room *matrices = &D_00470090;
    DoorCurveKey *key;
    f32 v;
    f32 rot[16];
    f32 local[3];
    f32 out[3];

    *(Mat44 *)t->pose = matrices->partMtx[t->model];
    key = D_006ED8D0[t->curve];
    v = (key[1].value - key[0].value) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
    v += key[0].value;
    switch (t->mode) {
    case 0:
        func_00340310(0, (u16)flConvertRtoS(v), 0, (Mat44 *)rot);
        flmatInit(t->pose);
        flmatMul33(t->pose, rot, matrices->partMtx[t->model].m);
        t->pose[12] = matrices->partMtx[t->model].m[3][0];
        t->pose[13] = matrices->partMtx[t->model].m[3][1];
        t->pose[14] = matrices->partMtx[t->model].m[3][2];
        t->pose[15] = matrices->partMtx[t->model].m[3][3];
        break;
    case 1:
        *(Mat44 *)t->pose = matrices->partMtx[t->model];
        local[0] = v;
        local[2] = 0.0f;
        local[1] = 0.0f;
        flvecApplyMat33(out, local, t->pose);
        t->pose[12] = Offset(matrices->partMtx[t->model].m[3][0], out[0]);
        t->pose[14] = Offset(matrices->partMtx[t->model].m[3][2], out[2]);
        break;
    case 2:
        *(Mat44 *)t->pose = matrices->partMtx[t->model];
        t->pose[13] = matrices->partMtx[t->model].m[3][1] + v;
        break;
    case 3:
        *(Mat44 *)t->pose = matrices->partMtx[t->model];
        local[2] = v;
        local[1] = 0.0f;
        local[0] = 0.0f;
        flvecApplyMat33(out, local, t->pose);
        t->pose[12] = Offset(matrices->partMtx[t->model].m[3][0], out[0]);
        t->pose[14] = Offset(matrices->partMtx[t->model].m[3][2], out[2]);
        break;
    }
}

/* Claims the slot of a door model and starts the program its door zone asks for: takes the model and the program set
   from the zone (kinds 0 and 2), picks the program from the set, binds the model's pose and starts the first move.
   Unlike the File 1 draft it takes no character: the zone alone decides.
   @bug: for any other kind of zone the original does not stop; it goes on with whatever the model and set registers
   held (this draft returns instead).
   File 2 only. */

/* Swings the door's model about the vertical axis by the curve of the character's motion group, asking for the
   curve's sounds as the frames pass. The swing ends when the last key passes or, for set 1, when the character's
   status asks for it (bit 0x04000000); the task then lets go of the slot. match: the character's motion group is read
   as an unsigned byte; the rotation is built in a plain f32 array that is passed as a Mat44; the room's matrices are
   read through a Room pointer in the last step.
   File 2 only. */
void task_swing_door_slot(DoorCurveTask *t) {
    DoorSoundCue **schedules;
    DoorSoundCue *sounds;
    DoorCurveKey *key;
    DoorSoundCue *due;
    RoomDoorTables *tables = (RoomDoorTables *)&D_00470090;
    Room *room = (Room *)tables;
    Character *owner = t->owner;
    f32 rot[16];
    s32 i;
    s32 count;
    f32 yaw;

    if (t->set == 1 && (owner->status & 0x04000000)) {
        t->step = 2;
    }
    switch (t->step) {
    case 0:
        t->time = 0;
        t->key = 0;
        t->cue = 0;
        t->step++;
        *(Mat44 *)t->pose = tables->homeMtx[t->slot];
        /* fall through */
    case 1:
        count = gOptionsHalfRate[0] ? 2 : 1;
        schedules = D_006EEE98[D_00472F10[t->slot]];
        for (i = 0; i < count; i++) {
            key = &D_006EED60[(u8)owner->motionGroup + t->set * 2][t->key];
            yaw = (key[1].value - key[0].value) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            yaw += key[0].value;
            func_00340310(0, (u16)flConvertRtoS(yaw), 0, (Mat44 *)rot);
            flmatInit(t->pose);
            flmatMul33(t->pose, rot, tables->homeMtx[t->slot].m);
            t->pose[12] = ((f32 *)tables->homeMtx[t->slot].m)[12];
            t->pose[13] = ((f32 *)tables->homeMtx[t->slot].m)[13];
            t->pose[14] = ((f32 *)tables->homeMtx[t->slot].m)[14];
            t->pose[15] = ((f32 *)tables->homeMtx[t->slot].m)[15];
            t->time++;
            sounds = schedules[(u8)owner->motionGroup + t->set * 2];
            if (sounds != NULL && t->cue != -1 && (due = &sounds[t->cue])->frame < t->time) {
                request_bank2_sound_remapped(&t->pose[12], due->sound);
                if (due[1].frame == -1) {
                    t->cue = -1;
                } else {
                    t->cue++;
                }
            }
            if (key[1].frame < t->time) {
                t->key++;
                if (key[2].frame == -1) {
                    if (t->set == 1) {
                        t->step = 3;
                        return;
                    }
                    t->step++;
                    return;
                }
            }
        }
        break;
    case 3:
        if (D_00472D10[t->slot] != t->pose) {
            Task_Free(t);
        }
        break;
    case 2:
        if (t->set == 0 || t->set == 6) {
            room->partMtx[t->slot] = *(Mat44 *)t->pose;
        }
        if (D_00472D10[t->slot] == t->pose) {
            unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        }
        Task_Free(t);
        break;
    }
}
