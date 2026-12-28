// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > rooms > door_slot_motion_f1.c */
/* Door slot motion, File 1.

   When a character goes through a door, the door's model slot gets a DoorSlot record and plays a short program of
   moves: turn, slide sideways, lift or slide forward, each along a keyframed curve. The functions here start a slot's
   program for a character, step the swinging and sliding tasks frame by frame with their sound cues, and set a slot's
   pose from the first segment of its curve. */

#include "common.h"
#include "character.h"
#include "game.h"
#include "gamedecl.h"
#include "room.h"
#include "vu0.h"
#include "door_slot_tasks.h"

typedef struct {
    f32 offset;
    s32 frame;
} VariantYawKeyF1;

extern u32 D_006EEE60[];

VariantYawKeyF1 D_006EE800[24] = {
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

VariantYawKeyF1 D_006EE8C0[24] = {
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

VariantYawKeyF1 D_006EE980[14] = {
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

VariantYawKeyF1 D_006EE9F0[4] = {
    { -9.99999997e-07f, 0 },
    { -9.99999997e-07f, 8 },
    { -1.48353004f, 52 },
    { 0.0f, -1 },
};

VariantYawKeyF1 D_006EEA10[4] = {
    { -1.57079601f, 0 },
    { -1.57079601f, 1 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

VariantYawKeyF1 D_006EEA30[4] = {
    { -1.48353004f, 0 },
    { -1.48353004f, 1 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

VariantYawKeyF1 D_006EEA50[16] = {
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

VariantYawKeyF1 D_006EEAD0[6] = {
    { -1.48353004f, 0 },
    { -1.500983f, 41 },
    { -1.500983f, 49 },
    { 0.0f, 105 },
    { 0.0f, 108 },
    { 0.0f, -1 },
};

VariantYawKeyF1 D_006EEB00[12] = {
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

VariantYawKeyF1 D_006EEB60[20] = {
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

VariantYawKeyF1 D_006EEC00[28] = {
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

VariantYawKeyF1 D_006EECE0[10] = {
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

VariantYawKeyF1 D_006EED30[6] = {
    { 0.0f, 0 },
    { 0.0f, 22 },
    { -1.25197101f, 45 },
    { -1.70898104f, 72 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

DoorCurveKey *D_006EED60[16] = {
    (DoorCurveKey *)D_006EE800, (DoorCurveKey *)D_006EE8C0, (DoorCurveKey *)D_006EE980, (DoorCurveKey *)D_006EE9F0,
    (DoorCurveKey *)D_006EEA10, (DoorCurveKey *)D_006EEA30, (DoorCurveKey *)D_006EEB00, (DoorCurveKey *)D_006EEB60,
    (DoorCurveKey *)D_006EEA50, (DoorCurveKey *)D_006EEAD0, (DoorCurveKey *)D_006EEC00, (DoorCurveKey *)D_006EECE0,
    (DoorCurveKey *)D_006EED30, (DoorCurveKey *)D_006EED30, NULL, NULL,
};

u32 D_006EEDA0[4] = {
    0x00000007U, 0x00000012U, 0x00000000U, 0xFFFFFFFFU,
};

u32 D_006EEDB0[4] = {
    0x00000007U, 0x00000000U, 0x00000000U, 0xFFFFFFFFU,
};

u32 D_006EEDC0[4] = {
    0x00000008U, 0x00000050U, 0x00000000U, 0xFFFFFFFFU,
};

u32 D_006EEDD0[8] = {
    0x00000007U, 0x00000000U, 0x00000008U, 0x00000096U, 0x00000000U, 0xFFFFFFFFU, 0x00000000U, 0x00000000U,
};

u32 D_006EEDF0[8] = {
    0x00000007U, 0x00000000U, 0x00000008U, 0x000000A0U, 0x00000000U, 0xFFFFFFFFU, 0x00000000U, 0x00000000U,
};

u32 D_006EEE10[4] = {
    0x00000008U, 0x00000069U, 0x00000000U, 0xFFFFFFFFU,
};

u32 D_006EEE20[4] = {
    0x00000008U, 0x00000032U, 0x00000000U, 0xFFFFFFFFU,
};

u32 D_006EEE30[12] = {
    0x00000008U, 0x00000032U, 0x00000000U, 0xFFFFFFFFU, 0x00000009U, 0x00000012U, 0x00000000U, 0xFFFFFFFFU,
    0x0000009CU, 0x00000012U, 0x00000000U, 0xFFFFFFFFU,
};

u32 D_006EEE60[128] = {
    (u32)D_006EEDA0, (u32)D_006EEDA0, (u32)D_006EEDB0, (u32)D_006EEDB0, 0x00000000U, 0x00000000U,
    (u32)D_006EEE30, (u32)D_006EEE20, (u32)D_006EEDC0, (u32)D_006EEE10, (u32)D_006EEDD0, (u32)D_006EEDF0,
    (u32)D_006EEDA0, (u32)D_006EEDA0, (u32)D_006EEE60, 0x0023AF70U, 0x0023AF78U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000021U, 0x3DE10300U, 0x00000022U, 0x3EDAD8C3U,
    0x00000023U, 0x3F6F4470U, 0x00000024U, 0x3FCE847BU, 0x00000025U, 0x401C868CU, 0x00000026U, 0x405A7629U,
    0x00000027U, 0x408FF492U, 0x00000028U, 0x40B5DBD1U, 0x00000029U, 0x40DE5CD7U, 0x0000002AU, 0x411A6E38U,
    0x0000002CU, 0x4173D198U, 0x00000030U, 0x41848A82U, 0x00000031U, 0x418EAAC3U, 0x00000032U, 0x41982494U,
    0x00000033U, 0x41A0D2F2U, 0x00000034U, 0x41A890E5U, 0x00000035U, 0x41AF3972U, 0x00000036U, 0x41B4A796U,
    0x00000037U, 0x41B8B655U, 0x00000038U, 0x41BB40B8U, 0x00000039U, 0x41BC21B6U, 0x0000003AU, 0x00000000U,
    0xFFFFFFFFU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000021U, 0x3DE10300U, 0x00000022U, 0x3EDAD8C3U,
    0x00000023U, 0x3F6F4470U, 0x00000024U, 0x3FCE847BU, 0x00000025U, 0x401C868CU, 0x00000026U, 0x405A7629U,
    0x00000027U, 0x408FF492U, 0x00000028U, 0x40B5DBD1U, 0x00000029U, 0x40DE5CD7U, 0x0000002AU, 0x411A6E38U,
    0x0000002CU, 0x4173D198U, 0x00000030U, 0x41848A82U, 0x00000031U, 0x418EAAC3U, 0x00000032U, 0x41982494U,
    0x00000033U, 0x41A0D2F2U, 0x00000034U, 0x41A890E5U, 0x00000035U, 0x41AF3972U, 0x00000036U, 0x41B4A796U,
    0x00000037U, 0x41B8B655U, 0x00000038U, 0x41BB40B8U, 0x00000039U, 0x41BC21B6U, 0x0000003AU, 0x00000000U,
    0xFFFFFFFFU, 0x0000000DU, 0x00000028U, 0x00000000U, 0xFFFFFFFFU, 0x00000052U, 0x00000028U, 0x00000000U,
    0xFFFFFFFFU, 0x00000054U, 0x00000028U, 0x00000000U, 0xFFFFFFFFU,
};

DoorSoundCue **D_006EF060[4] = {
    (DoorSoundCue **)0x23af88, (DoorSoundCue **)0x23af90, (DoorSoundCue **)0x23af98, NULL,
};

/* match: a helper, not a plain sum: it gives the original's operand order
   File 1 only. */
static inline f32 Offset(f32 base, f32 by) {
    return base + by;
}

#pragma push
#pragma opt_propagation off
/* Claims the slot of the door model for the character going through it and starts the program the character's door
   action asks for. It does nothing when the room's state bit for this door is set (what that bit means is not known)
   or when the slot is busy; a player takes a busy slot over when it is this machine's own player.
   @bug: a door action that no case lists leaves the slot's program as it was and the script then runs from it; the
   switch has no default in the assembly.
   match: opt_propagation off keeps the character copy, slot pointer and model index in $s0, $s1 and $s2.
   File 1 only. */
void start_door_slot_program_for_character(Character *chr, s32 model) {
    DoorSlot *slot;
    Character *o = chr;
    u8 *script;
    u16 room;
    u8 id;
    s32 mask;

    id = Room_FindModelIndex(model);
    room = gOptionsScenario[1];
    mask = gRoomState[room][2];
    if (mask & (1 << id)) {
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
            slot->curve = (u8)o->motionGroup + script[slot->cursor] * 4;
        } else {
            slot->curve = (u8)o->motionGroup + (script[slot->cursor] * 4 + 2);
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
#pragma pop

/* Does nothing in File 1; File 2 starts the program of the door's slot from the same place.
   File 1 only. */
void func_00683D40(Character *o, u8 model) {
}

/* Slides the door's model along its own z by the curve of the character's motion group, asking for the curve's sounds
   as the frames pass; at the end the task lets go of the slot.
   match: local[1], local[2] and step[2] are accessed through element pointers and Offset gives the z sum's operand
   order.
   File 1 only. */
void task_slide_door_slot_along_z(DoorCurveTask *t) {
    DoorSoundCue **schedules;
    DoorSoundCue *sounds;
    DoorCurveKey *key;
    DoorSoundCue *due;
    RoomDoorTables *tables = (RoomDoorTables *)&D_00470090;
    Room *room = (Room *)tables;
    Character *owner = t->owner;
    f32 step[3];
    f32 local[3];
    f32 *localY;
    f32 *localZ;
    f32 *stepZ;
    s32 i;
    s32 count;
    f32 z;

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
        schedules = D_006EF060[D_00472F10[t->slot]];
        for (i = 0, localY = &local[1]; i < count; i++) {
            key = &D_0023AF80[(u8)owner->motionGroup + t->set * 2][t->key];
            z = (key[1].value - key[0].value) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            z += key[0].value;
            *(Mat44 *)t->pose = tables->homeMtx[t->slot];
            *localY = 0.0f;
            localZ = &local[2];
            local[0] = 0.0f;
            *localZ = z;
            flvecApplyMat33(step, local, t->pose);
            stepZ = &step[2];
            t->pose[12] += step[0];
            t->pose[14] = Offset(t->pose[14], *stepZ);
            sounds = schedules[(u8)owner->motionGroup + t->set * 2];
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
            room->partMtx[t->slot] = *(Mat44 *)t->pose;
        }
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        Task_Free(t);
        break;
    }
}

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
