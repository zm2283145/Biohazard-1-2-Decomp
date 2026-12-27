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
