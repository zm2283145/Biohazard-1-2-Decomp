#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > door_slide_along_z_f2.h */
#ifndef DOOR_SLIDE_ALONG_Z_F2_H
#define DOOR_SLIDE_ALONG_Z_F2_H

#include "common.h"
#include "vu0.h"

/* The place and turn of a door. */
typedef struct {
    f32 m[4][4];
} DoorMatrix;

/* How far the door is at a time. */
typedef struct {
    f32 v0;
    s32 f0;
} DoorSlideKey;

/* A sound of the door and when it comes. */
typedef struct {
    s32 snd;
    s32 frame;
} DoorSlideCue;

/* The character that opens the door, as far as its kind of motions. */
typedef struct {
    u8 unk0[0xBB1];
    u8 group;
} DoorOpener;

/* The room, as far as where its doors are. */
typedef struct {
    u8 unk0[0xB20];
    DoorMatrix rest[1];         /* 0xB40 */
    u8 unkB80[0x5540-0xB20-64];
    DoorMatrix start[1];        /* 0x5580 */
} DoorMatrices;

/* The task that slides a door. */
typedef struct {
    u8 unk0[4];
    u8 set;             /* 0x04 */
    u8 unk5;
    u8 id;              /* 0x06 */
    u8 unk7;
    u8 step;            /* 0x08 */
    u8 unk9[3];
    s16 frame;          /* 0x0C */
    s16 key;            /* 0x0E */
    s16 cue;            /* 0x10 */
    u8 unk12[0x28-0x12];
    DoorOpener *owner;         /* 0x28 */
    s32 unk2C;
    f32 m[4][4];        /* 0x30 */
} DoorSlider;

extern DoorMatrices D_00470090;
extern u8 D_00472F10[];
extern u8 D_003137AC[];
extern DoorSlideKey *D_249F50[2];
extern DoorSlideCue **D_249F60[2];

void request_bank2_sound_remapped(f32 *, s32);
void Model_ClearSlotFlag(u8);
s32 Task_Free();

void task_slide_door_slot_along_z(DoorSlider *t);

#endif
#endif
