/* FILE 1 ONLY | game > talk > speech > speech_5_f1.c */
/* GAME.BIN (File 1): guarded drafts, second set. Each sits under NON_MATCHING with one line on what differs; the
   original assembly still builds. */

#include "common.h"
#include "object.h"
#include "clearbytes.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "thing.h"
#include "vu0.h"
extern u8 D_00470090[];
extern u8 gOptionsHalfRate[];

/* A key of a move: the offset it reaches and the frame it is reached at (a negative frame ends the list). */
typedef struct {
    f32 offset;
    s32 frame;
} MoveKey;

/* A task that moves a bound model slot along keyframes, and the task that spawned it. */
typedef struct SlotTask SlotTask;
/* The two tasks a spawning task waits on. */
typedef struct {
    u8 pad0[0x14];
    SlotTask *tasks[2];     /* 0x74 of the owner */
} SlotChildren;
typedef struct {
    u8 pad0[0x60];
    SlotChildren children;  /* 0x60 */
    u8 pad7C;
    u8 done;                /* 0x7D: how many of its children have finished */
} SlotOwner;

struct SlotTask {
    u8 pad0[4];
    u8 moveIndex;           /* 0x04: its entry in D_0023B320 */
    u8 pad5;
    u8 slot;                /* 0x06: the model slot it moves */
    u8 pad7;
    u8 step;                /* 0x08: 0 start, 1 and 3 move, 2 wait, 4 and up clean up */
    u8 pad9[3];
    s16 time;               /* 0x0C: frames into the current key pair */
    s16 key;                /* 0x0E: the current key */
    u8 pad10[2];
    s16 delay;              /* 0x12: frames to wait in step 2 */
    u8 pad14[0x28 - 0x14];
    SlotOwner *owner;      /* 0x28 */
    u8 pad2C[4];
    f32 pose[16];           /* 0x30: the slot's matrix when it started; moved along x */
    u8 pad70[0x10];
    f32 angle;              /* 0x80: (the yaw task) its angle in degrees */
    f32 angleStep;          /* 0x84: degrees per frame */
};

extern u8 D_00470090[];
void unbind_model_slot_and_clear_external_pose_pointer(s32 slot);
void request_bank2_sound_remapped(f32 *pos, s32 a);
extern u8 gOptionsHalfRate[];
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);

/* The scene work memory D_003065F4 points to: its resident data and the table of model slots by scene model. */
typedef struct {
    u8 pad0[0x8000];
    u8 resident[4];         /* 0x8000: the scene's resident data starts here (curve key offsets count from it) */
    u8 *slotByModel;        /* 0x8004 */
} SceneWork;

extern SceneWork *D_003065F4[];

/* A 4x4 matrix copied as one block. */
typedef struct {
    f32 m[16];
} Pose16;
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);

typedef struct {
    f32 offset;
    s32 frame;
} TurnMoveKeyF1;

TurnMoveKeyF1 D_006EE120[20] = {
    { 0.0f, 0 },
    { 0.0f, 1 },
    { 0.0339390002f, 8 },
    { 0.134065002f, 13 },
    { 0.269517004f, 16 },
    { 0.583552003f, 29 },
    { 0.669090986f, 32 },
    { 0.825311005f, 37 },
    { 1.006037f, 44 },
    { 1.09913194f, 47 },
    { 1.12442005f, 48 },
    { 1.13965499f, 49 },
    { 1.24612105f, 55 },
    { 1.33188105f, 61 },
    { 1.40897202f, 68 },
    { 1.47762799f, 77 },
    { 1.53659499f, 92 },
    { 1.57079601f, 174 },
    { 0.0f, -1 },
    { 0.0f, 0 },
};

TurnMoveKeyF1 D_006EE1C0[100] = {
    { 0.0f, 0 },
    { 0.0f, 5 },
    { 0.132367f, 8 },
    { 0.172850996f, 9 },
    { 0.206967995f, 10 },
    { 0.261658996f, 12 },
    { 0.420329005f, 19 },
    { 1.01060402f, 42 },
    { 1.03381801f, 43 },
    { 1.05323601f, 44 },
    { 1.06692004f, 45 },
    { 1.07279396f, 46 },
    { 1.07214904f, 47 },
    { 1.063761f, 49 },
    { 1.05942297f, 56 },
    { 1.06522906f, 58 },
    { 1.08097196f, 60 },
    { 1.10753798f, 62 },
    { 1.14230299f, 64 },
    { 1.20691299f, 67 },
    { 1.28248703f, 70 },
    { 1.338485f, 71 },
    { 1.39921701f, 72 },
    { 1.42898905f, 73 },
    { 1.44881701f, 74 },
    { 1.47367501f, 76 },
    { 1.49030006f, 78 },
    { 1.49397302f, 79 },
    { 1.49340701f, 80 },
    { 1.48123896f, 82 },
    { 1.42998004f, 87 },
    { 1.41841996f, 89 },
    { 1.41784799f, 90 },
    { 1.422207f, 91 },
    { 1.43130302f, 92 },
    { 1.50417399f, 97 },
    { 1.51549602f, 98 },
    { 1.52282298f, 99 },
    { 1.52490795f, 100 },
    { 1.52227402f, 101 },
    { 1.50820696f, 103 },
    { 1.471578f, 106 },
    { 0.956193984f, 139 },
    { 0.905427992f, 143 },
    { 0.867964029f, 147 },
    { 0.849452019f, 150 },
    { 0.847176015f, 151 },
    { 0.853372991f, 153 },
    { 0.869515002f, 156 },
    { 0.871381998f, 157 },
    { 0.869265974f, 158 },
    { 0.861832976f, 159 },
    { 0.847747982f, 160 },
    { 0.805692017f, 162 },
    { 0.752981007f, 164 },
    { 0.465721011f, 173 },
    { 0.408933997f, 175 },
    { 0.361319989f, 177 },
    { 0.341904998f, 178 },
    { 0.325926989f, 179 },
    { 0.313767999f, 180 },
    { 0.308252007f, 181 },
    { 0.311113f, 182 },
    { 0.321092993f, 183 },
    { 0.336934f, 184 },
    { 0.357380986f, 185 },
    { 0.484665006f, 190 },
    { 0.506331027f, 191 },
    { 0.56823498f, 195 },
    { 0.59307301f, 197 },
    { 0.609230995f, 199 },
    { 0.614053011f, 202 },
    { 0.572125018f, 216 },
    { 0.571030021f, 219 },
    { 0.587125003f, 224 },
    { 0.704774976f, 240 },
    { 0.714375973f, 241 },
    { 0.727548003f, 242 },
    { 0.745356977f, 243 },
    { 0.768869996f, 244 },
    { 0.800549984f, 245 },
    { 0.918896019f, 248 },
    { 0.95104003f, 249 },
    { 0.971993983f, 250 },
    { 1.01336706f, 253 },
    { 1.02437997f, 254 },
    { 1.032318f, 255 },
    { 1.03617203f, 256 },
    { 1.03492904f, 257 },
    { 1.027578f, 258 },
    { 1.01311004f, 259 },
    { 0.990512013f, 260 },
    { 0.933229029f, 262 },
    { 0.83622402f, 265 },
    { 0.690338016f, 269 },
    { 0.0385069996f, 285 },
    { 0.0f, 286 },
    { 0.0991410017f, 291 },
    { 0.0f, 298 },
    { 0.0f, -1 },
};

TurnMoveKeyF1 D_006EE4E0[100] = {
    { 0.0f, 0 },
    { 0.0f, 5 },
    { 0.132367f, 8 },
    { 0.172850996f, 9 },
    { 0.206967995f, 10 },
    { 0.261658996f, 12 },
    { 0.420329005f, 19 },
    { 1.01060402f, 42 },
    { 1.03381801f, 43 },
    { 1.05323601f, 44 },
    { 1.06692004f, 45 },
    { 1.07279396f, 46 },
    { 1.07214904f, 47 },
    { 1.063761f, 49 },
    { 1.05942297f, 56 },
    { 1.06522906f, 58 },
    { 1.08097196f, 60 },
    { 1.10753798f, 62 },
    { 1.14230299f, 64 },
    { 1.20691299f, 67 },
    { 1.28248703f, 70 },
    { 1.338485f, 71 },
    { 1.39921701f, 72 },
    { 1.42898905f, 73 },
    { 1.44881701f, 74 },
    { 1.47367501f, 76 },
    { 1.49030006f, 78 },
    { 1.49397302f, 79 },
    { 1.49340701f, 80 },
    { 1.48123896f, 82 },
    { 1.42998004f, 87 },
    { 1.41841996f, 89 },
    { 1.41784799f, 90 },
    { 1.422207f, 91 },
    { 1.43130302f, 92 },
    { 1.50417399f, 97 },
    { 1.51549602f, 98 },
    { 1.52282298f, 99 },
    { 1.52490795f, 100 },
    { 1.52227402f, 101 },
    { 1.50820696f, 103 },
    { 1.471578f, 106 },
    { 0.956193984f, 139 },
    { 0.905427992f, 143 },
    { 0.867964029f, 147 },
    { 0.849452019f, 150 },
    { 0.847176015f, 151 },
    { 0.853372991f, 153 },
    { 0.869515002f, 156 },
    { 0.871381998f, 157 },
    { 0.869265974f, 158 },
    { 0.861832976f, 159 },
    { 0.847747982f, 160 },
    { 0.805692017f, 162 },
    { 0.752981007f, 164 },
    { 0.465721011f, 173 },
    { 0.408933997f, 175 },
    { 0.361319989f, 177 },
    { 0.341904998f, 178 },
    { 0.325926989f, 179 },
    { 0.313767999f, 180 },
    { 0.308252007f, 181 },
    { 0.311113f, 182 },
    { 0.321092993f, 183 },
    { 0.336934f, 184 },
    { 0.357380986f, 185 },
    { 0.484665006f, 190 },
    { 0.506331027f, 191 },
    { 0.56823498f, 195 },
    { 0.59307301f, 197 },
    { 0.609230995f, 199 },
    { 0.614053011f, 202 },
    { 0.572125018f, 216 },
    { 0.571030021f, 219 },
    { 0.587125003f, 224 },
    { 0.704774976f, 240 },
    { 0.714375973f, 241 },
    { 0.727548003f, 242 },
    { 0.745356977f, 243 },
    { 0.768869996f, 244 },
    { 0.800549984f, 245 },
    { 0.918896019f, 248 },
    { 0.95104003f, 249 },
    { 0.971993983f, 250 },
    { 1.01336706f, 253 },
    { 1.02437997f, 254 },
    { 1.032318f, 255 },
    { 1.03617203f, 256 },
    { 1.03492904f, 257 },
    { 1.027578f, 258 },
    { 1.01311004f, 259 },
    { 0.990512013f, 260 },
    { 0.933229029f, 262 },
    { 0.83622402f, 265 },
    { 0.690338016f, 269 },
    { 0.0385069996f, 285 },
    { 0.0f, 286 },
    { 0.0991410017f, 291 },
    { 0.0f, 298 },
    { 0.0f, -1 },
};

MoveKey *D_006EF070[4] = {
    (MoveKey *)D_006EE120, (MoveKey *)D_006EE1C0, (MoveKey *)D_006EE4E0, (MoveKey *)D_006EE120,
};

/* match: the sum as a call keeps the matrix height as the first operand.
   File 1 only. */
static inline f32 Raised(f32 height, f32 rise) {
    return height + rise;
}

/* One channel of the scene curve task: where its keys are (a byte offset from the scene's resident data, 0 when it has
   none) and, for channel 0, whether the matrix is written back at the end. */
typedef struct {
    s32 keysOffset;
    s32 commit;
} SceneChannel;

/* The scene curve task: ten channels of keys (three angles, three offsets, a sound) drive a model slot's matrix. */
typedef struct {
    u8 pad0[6];
    u8 slot;                /* 0x06 */
    u8 pad7;
    u8 step;                /* 0x08: 0 wait, 1 run, 2 clean up */
    u8 pad9[3];
    s16 time;               /* 0x0C */
    s16 key;                /* 0x0E */
    s16 delay;              /* 0x10 */
    u8 pad12[0x24 - 0x12];
    SceneChannel *channels; /* 0x24 */
    u8 pad28[0x30 - 0x28];
    f32 pose[16];           /* 0x30 */
} SceneCurveTask;

/* After a delay, steps ten keyframe channels one frame at a time to turn and move a model slot's matrix; when every
   channel is past its last key it ends, writing the matrix back to the slot if asked.
   File 1 only. */
void tick_ten_channel_scene_curve_matrix_task_and_release_bound_slot_candidate(SceneCurveTask *t) {
    u8 *base = D_00470090;
    f32 rot[16];
    f32 chan[10];
    SceneChannel *ch;
    MoveKey *k;
    s32 i;
    s8 finished;
    f32 *sound;

    switch (t->step) {
    case 0:
        if (--t->delay >= 0) {
            return;
        }
        t->time = 0;
        t->key = 0;
        t->delay = 0;
        t->step++;
        *(Pose16 *)t->pose = *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20);
        /* fall through */
    case 1:
        ch = t->channels;
        finished = 0;
        ClearBytes(chan, sizeof(chan));
        for (i = 0, sound = &chan[9]; i < 10; i++, ch++) {
            if (ch->keysOffset == 0) {
                finished++;
                continue;
            }
            k = (MoveKey *)(ch->keysOffset + (u32)D_003065F4[0]->resident);
            for (;;) {
                if (k[1].frame == -1) {
                    break;
                }
                if (k[1].frame > t->time) {
                    break;
                }
                k++;
            }
            if (k[1].frame == -1) {
                chan[i] = k->offset;
                finished++;
            } else {
                f32 y = (k[1].offset - k->offset) * (f32)(t->time - k->frame) / (f32)(k[1].frame - k->frame);

                y += k->offset;
                chan[i] = y;
            }
            if (i == 9 && t->time == k->frame) {
                request_bank2_sound_remapped(&t->pose[12], (s32)*sound);
            }
        }
        t->time++;
        flmatInit(rot);
        flmatSetYXZ33(rot, chan[0], chan[1], chan[2]);
        flmatInit(t->pose);
        flmatMul33(t->pose, rot, (f32 *)(base + (t->slot << 6) + 0xB20));
        t->pose[12] = Raised(((f32 *)((u8 *)((t->slot << 6) + (s32)base)))[0xB50 / 4], chan[3]);
        t->pose[13] = Raised(((f32 *)((u8 *)((t->slot << 6) + (s32)base)))[0xB54 / 4], chan[4]);
        t->pose[14] = Raised(((f32 *)((u8 *)((t->slot << 6) + (s32)base)))[0xB58 / 4], chan[5]);
        t->pose[15] = ((f32 *)((u8 *)((t->slot << 6) + (s32)base)))[0xB5C / 4];
        if (finished == 10) {
            t->step = 2;
        }
        break;
    case 2:
        if (t->channels[0].commit != 0) {
            *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20) = *(Pose16 *)t->pose;
        }
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        Task_Free(t);
        break;
    }
}

typedef struct {
    f32 m[16];
} Mat4;

extern MoveKey *D_006EF070[];      /* per mode: the keys of the turn (a key's frame may carry a sound in bits 16 to 30) */
extern u8 D_0023AFA0[4];           /* per mode: write the matrix back to the slot at the end */

/* The sound packed into a key's frame, 0 for none. */
#define PACKED_BITS(frame) ((frame) & 0x7FFF0000)
#define PACKED_SOUND(frame) ((u16)(PACKED_BITS(frame) >> 16))

/* Turns a bound model slot's matrix about the vertical axis (modes 0 and 3) or the sideways axis (the others) by the
   mode's keyframed angle, requesting the sound packed into a key when it is reached; at the end the matrix is written
   back to the slot if the mode asks for it and the task is released. */
#define MATS_SLOT(slot) ((f32 *)(mats + ((slot) << 6) + 0xB20))
void tick_four_mode_axis_rotation_curve_task_with_packed_sound_and_commit_candidate(SlotTask *t);
/* File 1 only. */
void tick_four_mode_axis_rotation_curve_task_with_packed_sound_and_commit_candidate(SlotTask *t) {
    f32 rot[16];
    u16 angle;
    f32 x;
    u8 *mats = D_00470090;
    s32 i;
    MoveKey *key;
    s32 count;

    switch (t->step) {
    case 0:
        t->time = 0;
        t->key = 0;
        t->step++;
        *(Mat4 *)t->pose = ((Mat4 *)(mats + 0xB20))[t->slot];
        key = &D_006EF070[t->moveIndex][0];
        if (PACKED_BITS(key->frame) != 0) {
            request_bank2_sound_remapped(&t->pose[12], PACKED_SOUND(key->frame));
        }
        /* fall through */
    case 1:
        count = gOptionsHalfRate[0] != 0 ? 2 : 1;
        for (i = 0; i < count; i++) {
            key = &D_006EF070[t->moveIndex][t->key];
            x = (key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            x += key[0].offset;
            angle = flConvertRtoS(x);
            if (t->moveIndex == 0 || t->moveIndex == 3) {
                func_00340310(0, angle, 0, rot);
            } else {
                func_00340310(angle, 0, 0, rot);
            }
            flmatInit(t->pose);
            flmatMul33(t->pose, rot, MATS_SLOT(t->slot));
            t->pose[12] = MATS_SLOT(t->slot)[12];
            t->pose[13] = MATS_SLOT(t->slot)[13];
            t->pose[14] = MATS_SLOT(t->slot)[14];
            t->pose[15] = MATS_SLOT(t->slot)[15];
            t->time++;
            if (key[1].frame < t->time) {
                t->key++;
                if (PACKED_BITS(key[1].frame) != 0) {
                    request_bank2_sound_remapped(&t->pose[12], PACKED_SOUND(key[1].frame));
                }
                if (key[2].frame == -1) {
                    t->step = 2;
                    return;
                }
            }
        }
        break;
    case 2:
        if (D_0023AFA0[t->moveIndex] != 0) {
            ((Mat4 *)(mats + 0xB20))[t->slot] = *(Mat4 *)t->pose;
        }
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        Task_Free(t);
        break;
    }
}

#undef MATS_SLOT
void func_00340310(s32 x, s32 y, s32 z, f32 *m);
extern u8 D_00470090[];
