#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > door_slot_tasks.h */
#ifndef DOOR_SLOT_TASKS_H
#define DOOR_SLOT_TASKS_H

/* The door slots: the records and tasks that move a door's model when a character goes through it.
   Used by src/game/rooms/door_slot_motion_f1.c and door_slot_motion_f2.c. */

#include "common.h"
#include "character.h"
#include "room.h"
#include "ver.h"

/* One key of a door slot's move: the value it reaches (a distance, or an angle in radians) at a frame. A key whose
   frame is -1 ends the list. */
typedef struct {
    f32 value;
    s32 frame;
} DoorCurveKey;

/* A sound to request from the door's matrix once its task is past the frame. A frame of -1 ends the list. */
typedef struct {
    s32 sound;
    s32 frame;
} DoorSoundCue;

/* A door slot: the room keeps 16 of them. A character who goes through a door claims the slot of the door's model; the
   slot then plays a short program (a list of moves) that turns the door or slides it. */
typedef struct {
    u8 pad0;
    u8 unk1;        /* 0x01: D_006ED780 row of the program's current move */
    u8 pad2;
    u8 unk3;        /* 0x03: set to 1 when a program starts */
    u8 busy;        /* 0x04: 1 while a program has the slot */
    u8 pad5;
    u8 model;       /* 0x06: the door's model slot */
    u8 program;     /* 0x07: which program (D_006ED840) it plays */
    u8 cursor;      /* 0x08: its place in the program */
    u8 curve;       /* 0x09: which curve (D_006ED8D0) the current move follows */
    u8 mode;        /* 0x0A: 0 turn, 1 slide sideways, 2 lift, 3 slide forward */
    u8 padB;
    s16 time;       /* 0x0C: frames into the current move */
    u8 padE[0x20 - 0xE];
    f32 pose[16];   /* 0x20: the matrix it moves the model with */
} DoorSlot;         /* 0x60 */

/* The end of the room record (D_00470090) beyond what room.h declares: the door slots and, for each model slot, the
   matrix the tasks start from. File 2's room record is 0x810 bytes longer before these. */
typedef struct {
    u8 pad0[VER(0x4730, 0x4F40)];
    DoorSlot doorSlot[16];
    Mat44 homeMtx[128];
} RoomDoorTables;

/* A task that moves a door's model slot along curves: the model slot's matrix it works on, the character who started
   it, and where it is in its curve. Steps 0 and 1 move; the later ones put the matrix back and end the task. */
typedef struct {
    u8 pad0[4];
    u8 set;             /* 0x04: 0 or 1; picks the curve of the character's motion group */
    u8 pad5;
    u8 slot;            /* 0x06: the model slot */
    u8 pad7;
    u8 step;            /* 0x08 */
    u8 pad9[3];
    s16 time;           /* 0x0C: frames into the current key pair */
    s16 key;            /* 0x0E: the current key */
    s16 cue;            /* 0x10: the next sound cue (-1: none left) */
    u8 pad12[0x28 - 0x12];
    Character *owner;   /* 0x28: the character the door is for */
    u8 pad2C[4];
    f32 pose[16];       /* 0x30 */
} DoorCurveTask;

/* The task that slides a door in two moves. Its parent (a task that started two of them) counts how many have
   finished. */
typedef struct DoorSlideTask DoorSlideTask;
typedef struct {
    u8 pad0[0x14];
    DoorSlideTask *tasks[2];    /* 0x74 of the parent */
} DoorSlideChildren;
typedef struct {
    u8 pad0[0x60];
    DoorSlideChildren children; /* 0x60 */
    u8 pad7C;
    u8 done;                    /* 0x7D: how many of its two doors have finished */
} DoorSlideParent;

struct DoorSlideTask {
    u8 pad0[4];
    u8 move;            /* 0x04: its entry in D_0023B198 (which pair of curves) */
    u8 pad5;
    u8 slot;            /* 0x06: the model slot it moves */
    u8 pad7;
    u8 step;            /* 0x08: 0 start, 1 and 3 move, 2 wait, 4 and up clean up */
    u8 pad9[3];
    s16 time;           /* 0x0C: frames into the current key pair */
    s16 key;            /* 0x0E: the current key */
    u8 pad10[2];
    s16 delay;          /* 0x12: frames to wait in step 2 */
    u8 pad14[0x28 - 0x14];
    DoorSlideParent *parent;    /* 0x28 */
    u8 pad2C[4];
    f32 pose[16];       /* 0x30: the matrix it moves along x */
};

/* The door zone Zone_FindDoor returns, for the two kinds of zone that are doors (0 and 2): the door's model and the
   motion set its program is picked from. Named by what the program-choosing code reads (zone.h's Zone leaves these
   unnamed). */
typedef struct {
    u8 pad00[0x30];
    u8 kind;        /* 0x30: 0 or 2 for a door */
    u8 pad31[0x44 - 0x31];
    u8 modelB;      /* 0x44: the door's model (kind 2) */
    u8 pad45[0x4C - 0x45];
    u8 modelA;      /* 0x4C: the door's model (kind 0) */
    u8 pad4D[0x58 - 0x4D];
    u8 motionSetB;  /* 0x58: which program set (kind 2) */
    u8 pad59[0x60 - 0x59];
    u8 motionSetA;  /* 0x60: which program set (kind 0) */
} DoorSlotZone;

/* The model slots a door task binds to a matrix of its own, and lets go of again. */
void bind_model_slot_to_external_pose_and_copy_current_pose(u8 slot, Mat44 *pose);
void unbind_model_slot_and_clear_external_pose_pointer(u8 slot);
void *Zone_FindDoor(u8 id);
u8 Room_FindModelIndex(u8 model);
/* Builds the rotation matrix of three angles (a door only turns about the vertical axis). */
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);

/* Tables of the door slot code (File 1's addresses; File 2's names are the same). */
extern DoorCurveKey *D_0023B198[2];     /* per move: the curve of the sliding task */
extern DoorCurveKey *D_0023AF80[];      /* per motion group and set: the curve that slides along z */
extern DoorSoundCue **D_006EF060[];     /* per model: the sound cues of those curves, by motion group and set */
extern DoorCurveKey *D_006EED60[];      /* per motion group and set: the swing curve (radians) */
extern DoorSoundCue **D_006EEE98[];     /* per model: the sound cues of the swing curves */
extern void *D_00472D10[];              /* per model slot: the external pose it is bound to */
extern u8 D_00472F10[];                 /* per model slot: its model */
extern DoorCurveKey *D_006ED8D0[];      /* per curve: its keys */
extern u8 *D_006ED840[];                /* per program: its list of moves */
extern u8 D_006ED780[];                 /* per move: a value the slot keeps (DoorSlot.unk1) */

/* The door slot functions. */
void start_door_slide_along_z_task(Character *o, u8 model, u8 set);
void Door_EmptySlotStartHook(Character *o, u8 model);
void task_swing_door_slot(DoorCurveTask *t);
void task_slide_door_slot_along_z(DoorCurveTask *t);
void task_slide_door_slot_along_z(DoorCurveTask *t);
void task_slide_door_slot_in_two_moves(DoorSlideTask *t);
void set_door_slot_pose_from_first_key(DoorSlot *t);
void start_door_slot_program_for_character(Character *o, s8 model);
void start_door_slot_program_from_zone(u8 id);

#endif

#else
#ifndef DOOR_SLOT_TASKS_H
#define DOOR_SLOT_TASKS_H

/* The door slots: the records and tasks that move a door's model when a character goes through it.
   Used by src/game/rooms/door_slot_motion_f1.c and door_slot_motion_f2.c. */

#include "common.h"
#include "character.h"
#include "room.h"
#include "ver.h"

/* One key of a door slot's move: the value it reaches (a distance, or an angle in radians) at a frame. A key whose
   frame is -1 ends the list. */
typedef struct {
    f32 value;
    s32 frame;
} DoorCurveKey;

/* A sound to request from the door's matrix once its task is past the frame. A frame of -1 ends the list. */
typedef struct {
    s32 sound;
    s32 frame;
} DoorSoundCue;

/* A door slot: the room keeps 16 of them. A character who goes through a door claims the slot of the door's model; the
   slot then plays a short program (a list of moves) that turns the door or slides it. */
typedef struct {
    u8 pad0;
    u8 unk1;        /* 0x01: D_006ED780 row of the program's current move */
    u8 pad2;
    u8 unk3;        /* 0x03: set to 1 when a program starts */
    u8 busy;        /* 0x04: 1 while a program has the slot */
    u8 pad5;
    u8 model;       /* 0x06: the door's model slot */
    u8 program;     /* 0x07: which program (D_006ED840) it plays */
    u8 cursor;      /* 0x08: its place in the program */
    u8 curve;       /* 0x09: which curve (D_006ED8D0) the current move follows */
    u8 mode;        /* 0x0A: 0 turn, 1 slide sideways, 2 lift, 3 slide forward */
    u8 padB;
    s16 time;       /* 0x0C: frames into the current move */
    u8 padE[0x20 - 0xE];
    f32 pose[16];   /* 0x20: the matrix it moves the model with */
} DoorSlot;         /* 0x60 */

/* The end of the room record (D_00470090) beyond what room.h declares: the door slots and, for each model slot, the
   matrix the tasks start from. File 2's room record is 0x810 bytes longer before these. */
typedef struct {
    u8 pad0[VER(0x4730, 0x4F40)];
    DoorSlot doorSlot[16];
    Mat44 homeMtx[128];
} RoomDoorTables;

/* A task that moves a door's model slot along curves: the model slot's matrix it works on, the character who started
   it, and where it is in its curve. Steps 0 and 1 move; the later ones put the matrix back and end the task. */
typedef struct {
    u8 pad0[4];
    u8 set;             /* 0x04: 0 or 1; picks the curve of the character's motion group */
    u8 pad5;
    u8 slot;            /* 0x06: the model slot */
    u8 pad7;
    u8 step;            /* 0x08 */
    u8 pad9[3];
    s16 time;           /* 0x0C: frames into the current key pair */
    s16 key;            /* 0x0E: the current key */
    s16 cue;            /* 0x10: the next sound cue (-1: none left) */
    u8 pad12[0x28 - 0x12];
    Character *owner;   /* 0x28: the character the door is for */
    u8 pad2C[4];
    f32 pose[16];       /* 0x30 */
} DoorCurveTask;

/* The task that slides a door in two moves. Its parent (a task that started two of them) counts how many have
   finished. */
typedef struct DoorSlideTask DoorSlideTask;
typedef struct {
    u8 pad0[0x14];
    DoorSlideTask *tasks[2];    /* 0x74 of the parent */
} DoorSlideChildren;
typedef struct {
    u8 pad0[0x60];
    DoorSlideChildren children; /* 0x60 */
    u8 pad7C;
    u8 done;                    /* 0x7D: how many of its two doors have finished */
} DoorSlideParent;

struct DoorSlideTask {
    u8 pad0[4];
    u8 move;            /* 0x04: its entry in D_0023B198 (which pair of curves) */
    u8 pad5;
    u8 slot;            /* 0x06: the model slot it moves */
    u8 pad7;
    u8 step;            /* 0x08: 0 start, 1 and 3 move, 2 wait, 4 and up clean up */
    u8 pad9[3];
    s16 time;           /* 0x0C: frames into the current key pair */
    s16 key;            /* 0x0E: the current key */
    u8 pad10[2];
    s16 delay;          /* 0x12: frames to wait in step 2 */
    u8 pad14[0x28 - 0x14];
    DoorSlideParent *parent;    /* 0x28 */
    u8 pad2C[4];
    f32 pose[16];       /* 0x30: the matrix it moves along x */
};

/* The door zone Zone_FindDoor returns, for the two kinds of zone that are doors (0 and 2): the door's model and the
   motion set its program is picked from. Named by what the program-choosing code reads (zone.h's Zone leaves these
   unnamed). */
typedef struct {
    u8 pad00[0x30];
    u8 kind;        /* 0x30: 0 or 2 for a door */
    u8 pad31[0x44 - 0x31];
    u8 modelB;      /* 0x44: the door's model (kind 2) */
    u8 pad45[0x4C - 0x45];
    u8 modelA;      /* 0x4C: the door's model (kind 0) */
    u8 pad4D[0x58 - 0x4D];
    u8 motionSetB;  /* 0x58: which program set (kind 2) */
    u8 pad59[0x60 - 0x59];
    u8 motionSetA;  /* 0x60: which program set (kind 0) */
} DoorSlotZone;

/* The model slots a door task binds to a matrix of its own, and lets go of again. */
#ifdef VERSION_F1
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, Mat44 *pose);
s32 Room_FindModelIndex(s32 model);
#else
void bind_model_slot_to_external_pose_and_copy_current_pose(u8 slot, Mat44 *pose);
u8 Room_FindModelIndex(u8 model);
#endif
void unbind_model_slot_and_clear_external_pose_pointer(u8 slot);
void *Zone_FindDoor(u8 id);
/* Builds the rotation matrix of three angles (a door only turns about the vertical axis). */
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);

/* Tables of the door slot code (File 1's addresses; File 2's names are the same). */
extern DoorCurveKey *D_0023B198[2];     /* per move: the curve of the sliding task */
extern DoorCurveKey *D_0023AF80[2];      /* per motion group and set: the curve that slides along z */
extern DoorSoundCue **D_006EF060[];     /* per model: the sound cues of those curves, by motion group and set */
extern DoorCurveKey *D_006EED60[];      /* per motion group and set: the swing curve (radians) */
extern DoorSoundCue **D_006EEE98[];     /* per model: the sound cues of the swing curves */
extern void *D_00472D10[];              /* per model slot: the external pose it is bound to */
extern u8 D_00472F10[];                 /* per model slot: its model */
extern DoorCurveKey *D_006ED8D0[];      /* per curve: its keys */
extern u8 *D_006ED840[];                /* per program: its list of moves */
extern u8 D_006ED780[];                 /* per move: a value the slot keeps (DoorSlot.unk1) */

/* The door slot functions. */
void start_door_slide_along_z_task(Character *o, u8 model, u8 set);
void func_00683D40(Character *o, u8 model);
void task_swing_door_slot(DoorCurveTask *t);
void task_slide_door_slot_along_z(DoorCurveTask *t);
void task_slide_door_slot_in_two_moves(DoorSlideTask *t);
void set_door_slot_pose_from_first_key(DoorSlot *t);
void start_door_slot_program_for_character(Character *o, s32 model);
void start_door_slot_program_from_zone(u8 id);

#endif

#endif
