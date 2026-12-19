/* FILE 1 ONLY | game > rooms > door_slot_motion_f1.c */
/* Door slot motion, File 1.

   When a character goes through a door, the door's model slot gets a DoorSlot record and plays a short program of
   moves: turn, slide sideways, lift or slide forward, each along a keyframed curve. The functions here do that:
   - the start of a slot's program (a draft) and the hook File 2 starts it from (an empty function in File 1);
   - the tasks that carry a move out frame by frame (the swinging task, the sliding task, and the draft that slides
     along the model's own z), each asking for its sounds as the frames pass;
   - the draft that sets a slot's pose from the first segment of its curve. */

#include "common.h"
#include "character.h"
#include "game.h"
#include "gamedecl.h"
#include "room.h"
#include "vu0.h"
#include "door_slot_tasks.h"

/* match: a helper, not a plain sum: it gives the original's operand order
   File 1 only. */
static inline f32 Offset(f32 base, f32 by) {
    return base + by;
}

/* Claims the slot of the door model for the character going through it and starts the program the character's door
   action asks for. It does nothing when the room's state bit for this door is set (what that bit means is not known)
   or when the slot is busy; a player takes a busy slot over when it is this machine's own player.
   @bug: a door action that no case lists leaves the slot's program as it was and the script then runs from it; the
   draft's switch has no default, as the original's seems not to (not checked in the assembly).
   File 1 only. */
#ifdef NON_MATCHING   /* 258 instructions against 257: character, slot and model are in s2, s0, s1, not s0, s1, s2 */
void start_door_slot_program_for_character(Character *o, s8 model) {
    DoorSlot *slot;
    u8 *script;
    u16 room;
    u8 id;

    id = Room_FindModelIndex(model);
    room = gOptionsScenario[1];
    if (gRoomState[room][2] & (1 << id)) {
        return;
    }
    slot = &((RoomDoorTables *)&D_00470090)->doorSlot[id];
    if (o->type == 0) {
        if (gGame.playerNo != o->kind) {
            if (slot->busy != 0) {
                return;
            }
        }
    } else if (slot->busy != 0) {
        return;
    }
    bind_model_slot_to_external_pose_and_copy_current_pose(model, (Mat44 *)slot->pose);
    slot->model = model;
    slot->unk3 = 1;
    slot->busy = 1;
    switch (o->type) {
    case 0:
    case 1:
        switch (o->doorAction) {
        case 2: slot->program = 0; break;
        case 1: slot->program = 1; break;
        case 6: slot->program = 2; break;
        case 5: slot->program = 3; break;
        case 0x1A: slot->program = 4; break;
        case 0x29: slot->program = 0x16; break;
        case 0x1D: slot->program = 5; break;
        case 0x1E: slot->program = 6; break;
        case 0x20: slot->program = 7; break;
        case 0x1F: slot->program = 8; break;
        case 0x2E: slot->program = 0x23; break;
        case 0x2F: slot->program = 9; break;
        case 0x30: slot->program = 0x17; break;
        }
        script = D_006ED840[slot->program];
        slot->cursor = 0;
        slot->mode = script[slot->cursor];
        slot->cursor++;
        slot->unk1 = D_006ED780[script[slot->cursor] * 2];
        if (o->condition != 2) {
            slot->curve = o->motionGroup + script[slot->cursor] * 4;
        } else {
            slot->curve = o->motionGroup + (script[slot->cursor] * 4 + 2);
        }
        break;
    case 2:
        switch (o->doorAction) {
        case 2: slot->program = 0xA; break;
        case 1: slot->program = 0xB; break;
        case 6: slot->program = 2; break;
        case 5: slot->program = 3; break;
        case 0x1A: slot->program = 4; break;
        case 0x29: slot->program = 0x16; break;
        case 0x1D: slot->program = 5; break;
        case 0x1E: slot->program = 6; break;
        case 0x20: slot->program = 7; break;
        case 0x1F: slot->program = 8; break;
        }
        script = D_006ED840[slot->program];
        slot->cursor = 0;
        slot->mode = script[slot->cursor];
        slot->cursor++;
        slot->unk1 = D_006ED780[script[slot->cursor] * 2];
        slot->curve = script[slot->cursor] * 4;
        break;
    }
}
#endif

/* Does nothing in File 1; File 2 starts the program of the door's slot from the same place.
   File 1 only. */
void func_00683D40(Character *o, u8 model) {
}

/* Slides the door's model along its own z by the curve of the character's motion group, asking for the curve's sounds
   as the frames pass; at the end the task lets go of the slot.
   File 1 only. */
#ifdef NON_MATCHING   /* 208 instructions against 211: the original stores local[1], [2] and reads step[2] by address */
void task_slide_door_slot_along_z(DoorCurveTask *t) {
    s32 i;
    DoorSoundCue **schedules;
    Character *owner = t->owner;
    s32 count;
    DoorCurveKey *key;
    DoorSoundCue *sounds;
    RoomDoorTables *tables = (RoomDoorTables *)&D_00470090;

    switch (t->step) {
    case 0:
        t->time = 0;
        t->key = 0;
        t->cue = 0;
        t->step++;
        *(Mat44 *)t->pose = tables->homeMtx[t->slot];
        /* fall through */
    case 1:
        schedules = D_006EF060[D_00472F10[t->slot]];
        count = gOptionsHalfRate[0] ? 2 : 1;
        for (i = 0; i < count; i++) {
            f32 local[3];
            f32 step[3];
            f32 z;
            DoorSoundCue *due;

            key = &D_0023AF80[owner->motionGroup + t->set * 2][t->key];
            z = (key[1].value - key[0].value) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            z += key[0].value;
            *(Mat44 *)t->pose = tables->homeMtx[t->slot];
            local[1] = 0.0f;
            local[0] = 0.0f;
            local[2] = z;
            flvecApplyMat33(step, local, t->pose);
            t->pose[12] += step[0];
            t->pose[14] += step[2];
            sounds = schedules[owner->motionGroup + t->set * 2];
            if (sounds != NULL && t->cue != -1 && (due = &sounds[t->cue])->frame < t->time) {
                request_bank2_sound_remapped(&t->pose[12], due->sound);
                if (due[1].frame == -1) {
                    t->cue = -1;
                } else {
                    t->cue++;
                }
            }
            t->time++;
            if (key[1].frame < t->time) {
                t->key++;
                if (key[2].frame == -1) {
                    t->step++;
                    return;
                }
            }
        }
        break;
    case 2:
        if (t->set == 0) {
            D_00470090.partMtx[t->slot] = *(Mat44 *)t->pose;
        }
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        Task_Free(t);
        break;
    }
}
#endif

/* Swings the door's model about the vertical axis by the curve of the character's motion group, asking for the
   curve's sounds as the frames pass. The swing ends when the last key passes or, for set 1, when the character's
   status asks for it (bit 0x20000); the task then lets go of the slot. match: the character's motion group is read as
   an unsigned byte; the rotation is built in a plain f32 array that is passed as a Mat44; the room's matrices are
   read through a Room pointer in the last step.
   File 1 only. */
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

    if (t->set == 1 && (owner->status & 0x20000)) {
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

/* Sets a door slot's pose from the first segment of its curve at the slot's time, without stepping the slot: the model
   slot's matrix is turned, slid or lifted by the curve's value, as the slot's mode says.
   File 1 only. */
#ifdef NON_MATCHING   /* 206 instructions against 192: the original unrolls the matrix copies (try 8-byte moves) */
void set_door_slot_pose_from_first_key(DoorSlot *t) {
    DoorCurveKey *key;
    f32 v;
    Mat44 rot;
    f32 local[3];
    f32 out[3];
    s32 i;

    for (i = 0; i < 16; i++) {
        t->pose[i] = D_00470090.partMtx[t->model].m[0][i];
    }
    key = D_006ED8D0[t->curve];
    v = (key[1].value - key[0].value) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame) +
        key[0].value;
    switch (t->mode) {
    case 0:
        func_00340310(0, (u16)flConvertRtoS(v), 0, &rot);
        flmatInit(t->pose);
        flmatMul33(t->pose, D_00470090.partMtx[t->model].m, &rot);
        t->pose[12] = D_00470090.partMtx[t->model].m[3][0];
        t->pose[13] = D_00470090.partMtx[t->model].m[3][1];
        t->pose[14] = D_00470090.partMtx[t->model].m[3][2];
        t->pose[15] = D_00470090.partMtx[t->model].m[3][3];
        break;
    case 1:
        for (i = 0; i < 16; i++) {
            t->pose[i] = D_00470090.partMtx[t->model].m[0][i];
        }
        local[0] = v;
        local[1] = 0.0f;
        local[2] = 0.0f;
        flvecApplyMat33(out, local, t->pose);
        t->pose[12] = D_00470090.partMtx[t->model].m[3][0] + out[0];
        t->pose[14] = D_00470090.partMtx[t->model].m[3][2] + out[2];
        break;
    case 2:
        for (i = 0; i < 16; i++) {
            t->pose[i] = D_00470090.partMtx[t->model].m[0][i];
        }
        t->pose[13] = D_00470090.partMtx[t->model].m[3][1] + v;
        break;
    case 3:
        for (i = 0; i < 16; i++) {
            t->pose[i] = D_00470090.partMtx[t->model].m[0][i];
        }
        local[0] = 0.0f;
        local[1] = 0.0f;
        local[2] = v;
        flvecApplyMat33(out, local, t->pose);
        t->pose[12] = D_00470090.partMtx[t->model].m[3][0] + out[0];
        t->pose[14] = D_00470090.partMtx[t->model].m[3][2] + out[2];
        break;
    }
}
#endif

/* Slides the door's model along x by a keyframed curve (the second pair of the move lists), tells the task that started
   it when each part is done, and lets go of the slot at the end. File 1's sliding doors play sounds 0x19 and 0x1A at
   the start and between the two parts.
   File 1 only. */
void task_slide_door_slot_in_two_moves(DoorSlideTask *t) {
    /* match: i is an s8; the three pointers keep the addresses of local[2], local[1] and step[2] in registers. */
    s8 i;
    Room *matrices = &D_00470090;
    DoorCurveKey *key;
    f32 x;
    f32 local[3];
    f32 step[3];
    f32 *localZ;
    f32 *localY;
    f32 *stepZ;
    DoorSlideChildren *children;

    switch (t->step) {
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        *(Mat44 *)t->pose = matrices->partMtx[t->slot];
        bind_model_slot_to_external_pose_and_copy_current_pose(t->slot, (Mat44 *)t->pose);
        request_bank2_sound_remapped(&matrices->partMtx[t->slot].m[3][0], 0x19);
        break;
    case 1:
    case 3:
        for (i = 0, localZ = &local[2], localY = &local[1], stepZ = &step[2]; i < gOptionsHalfRate[0] + 1; i++) {
            key = &D_0023B198[t->move][t->key];
            x = (key[1].value - key[0].value) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            x += key[0].value;
            t->time++;
            if (key[1].frame <= t->time) {
                key++;
                t->key++;
            }
            if (key[1].frame < 0) {
                t->step++;
                if (t->parent != NULL) {
                    t->parent->done++;
                }
            }
            local[0] = x;
            *localZ = 0.0f;
            *localY = 0.0f;
            flvecApplyMat33(step, local, t->pose);
            t->pose[12] = Offset(matrices->partMtx[t->slot].m[3][0], step[0]);
            t->pose[14] = Offset(matrices->partMtx[t->slot].m[3][2], *stepZ);
        }
        break;
    case 2:
        if (--t->delay <= 0) {
            if (t->parent != NULL) {
                t->parent->done++;
            }
            request_bank2_sound_remapped(&matrices->partMtx[t->slot].m[3][0], 0x1A);
            t->step++;
            t->time = 0;
            t->key = 0;
            t->move++;
        }
        break;
    default:
        for (i = 0, children = &t->parent->children; i < 2; i++) {
            if (children->tasks[i] == t) {
                children->tasks[i] = NULL;
            }
        }
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        Task_Free(t);
        break;
    }
}
