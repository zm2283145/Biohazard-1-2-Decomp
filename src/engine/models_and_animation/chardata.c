/* BOTH GAMES | engine > models and animation > chardata.c */
/* SUBMAIN.BIN: each character's 0x1324-byte data block (D_0023BCD0: players 0-3, NPCs 4, enemy
   types from 5), loaded from the files D_00358310 names and pointed to by the character's model. */
#include "common.h"
#include "options.h"
#include "object.h"
#include "model.h"
#include "enemy.h"
#include "vu0.h"

/* The enemy's variant (File 1's unkBBA). object.h's File 2 layout puts unkBBA at 0xBCE, but File 2's
   code reads the variant two u16 further on, at 0xBD2. */
#ifdef VERSION_F2
#define OBJ_VARIANT(o) ((&(o)->virusHold3)[2])
#else
#define OBJ_VARIANT(o) ((o)->virusHold3)
#endif

#define CHAR_DATA_SIZE 0x1324
#define CHAR_DATA_NPC 4         /* the block index of the NPCs' data (players take 0-3) */
#define CHAR_DATA_ENEMY 5       /* the block index of the first enemy type's data */

extern u8 *D_0023BCD0;
extern f32 kTwoPi;          /* pi * 2 (gp) */
extern f32 gCameraPos[3];       /* the camera */
extern f32 gCameraTarget[3];       /* what it looks at */
extern char **D_00358310[];
Vec3 D_00358BB8 = { 0.0f, 0.0f, 1.0f };

s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
void flMemcpy(void *dst, const void *src, s32 n);
void attach_char_data_block(DrawObjFull *o, s32 i);
f32 flFraction(f32 x);
u32 get_yaw_between_points(const f32 *a, const f32 *b);
u32 get_pitch_between_points(const f32 *a, const f32 *b);

extern char*D_003581D0[];
extern char*D_003581F0[];
extern char*D_00358210[];

char **D_00358310[3] = { D_003581D0, D_003581F0, D_00358210 };

/* Moves pos by dist along angle (0x10000 per turn) around y, from the direction D_00358BB8.
   Both games. */
void move_pos_by_angle(f32 *pos, s32 angle, f32 dist) {
    Vec3 v = D_00358BB8;

    flvecRotY(&v, kTwoPi * (s32)(u16)angle / 65536.0f);
    v.x *= dist;
    v.y *= dist;
    v.z *= dist;
    pos[0] += v.x;
    pos[1] += v.y;
    pos[2] += v.z;
}

/* Looks up the character data blocks' address and keeps it in D_0023BCD0. Static: Character_LoadDataBlock relies on it
   leaving
   a1 alone.
   Both games. */
static u8 *get_char_data_base(void) {
    D_0023BCD0 = gOptions.charData;
    return D_0023BCD0;
}

/* Loads o's data block (players by character, NPCs, enemies whose type has one); other types:
   just file D_00358310[table][index]. Returns the size read.
   Both games. */
s32 Character_LoadDataBlock(DrawObjFull *o, s8 table, s32 index) {
    ThingDef *def;

    if (D_0023BCD0 == NULL && get_char_data_base() == NULL) {
        return 0;
    }
    /* match: the model is cast at every use; a local pointer to it changes the code. */
    switch (o->type) {
    case 0: {
        s32 n;

        index = o->kind;
        ((Slot1468 *)o->model)->unk1460 = NULL;
        ((Slot1468 *)o->model)->unk1464 = NULL;
        n = gfx_decode_image_dispatch(D_00358310[0][o->character], (void *)gOptions.workMemory, 1, 0);
        if (n > 0) {
            flMemcpy(D_0023BCD0 + index * CHAR_DATA_SIZE, (void *)gOptions.workMemory, CHAR_DATA_SIZE);
            attach_char_data_block(o, index);
        }
        return n;
    }
    case 1: {
        s32 n;

        ((Slot1468 *)o->model)->unk1460 = NULL;
        ((Slot1468 *)o->model)->unk1464 = NULL;
        n = gfx_decode_image_dispatch(D_00358310[0][0], (void *)gOptions.workMemory, 1, 0);
        if (n > 0) {
            flMemcpy(D_0023BCD0 + CHAR_DATA_NPC * CHAR_DATA_SIZE, (void *)gOptions.workMemory, CHAR_DATA_SIZE);
            attach_char_data_block(o, CHAR_DATA_NPC);
        }
        return n;
    }
    case 2: {
        s32 n;

        ((Slot1468 *)o->model)->unk1460 = NULL;
        ((Slot1468 *)o->model)->unk1464 = NULL;
        /* match: the offset added before the table's base (the plain index form adds them the other way round). */
        def = (ThingDef *)(OBJ_VARIANT(o) * (s32)sizeof(ThingDef) + (s32)gThingKinds[o->kind].defs);
        if (def->hasData == 0) {
            return 0;
        }
        index = def->data;
        n = gfx_decode_image_dispatch(D_00358310[0][index], (void *)gOptions.workMemory, 1, 0);
        if (n > 0) {
            flMemcpy(D_0023BCD0 + (index + CHAR_DATA_ENEMY) * CHAR_DATA_SIZE, (void *)gOptions.workMemory,
                    CHAR_DATA_SIZE);
            attach_char_data_block(o, index + CHAR_DATA_ENEMY);
        }
        return n;
    }
    default:
        return gfx_decode_image_dispatch(D_00358310[table][index], (void *)gOptions.workMemory, 1, 0);
    }
}

/* An empty function in the original.
   File 1 only. */
void func_00347580(void) {
}

/* Points o's model at data block i.
   Both games. */
void attach_char_data_block(DrawObjFull *o, s32 i) {
    ((Slot1468 *)o->model)->unk1460 = D_0023BCD0 + i * CHAR_DATA_SIZE;
    ((Slot1468 *)o->model)->unk1464 = D_0023BCD0 + i * CHAR_DATA_SIZE + 0x74;
}

/* How far v sits off the camera's view, as two shares (sideways and up) of a turn, each
   scaled by x / y, fractional part kept.
   Both games. */
void func_00347040(f32 x, f32 y, f32 *v, f32 *outA, f32 *outB) {
    f32 viewPitch;
    f32 viewYaw;
    f32 pointYaw;
    f32 pointPitch;

    viewYaw = (f32)(get_yaw_between_points(gCameraTarget, gCameraPos) & 0xFFFF) / 65536.0f;
    viewPitch = (f32)(get_pitch_between_points(gCameraTarget, gCameraPos) & 0xFFFF) / 65536.0f;
    pointYaw = (f32)((0x10000 - get_yaw_between_points(v, gCameraPos)) & 0xFFFF) / 65536.0f;
    pointPitch = (f32)(get_pitch_between_points(v, gCameraPos) & 0xFFFF) / 65536.0f;
    *outA = flFraction(x * (viewYaw + pointYaw));
    *outB = flFraction(y * (viewPitch + pointPitch));
}
