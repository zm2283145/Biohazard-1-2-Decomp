/* BOTH GAMES | game > player > char_bind_face_motion_slot.c */
/* Player. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "enemy_splash.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "actor_step.h"
#include "actor_motion_step.h"
#include "vu0.h"
#include "task.h"
#include "camera.h"
#include "ctrl.h"
#include "message.h"
#include "map_state.h"
#include "enemy.h"
#include "job.h"
#include "savedtarget.h"

/* The scalars this follow effect animates. */
typedef struct FollowFxScalars {
    u8 unk0[0x214];
    f32 unk214;         /* 0x214 */
    u8 unk218[4];
    f32 unk21C;         /* 0x21C */
    u8 unk220[0x230 - 0x220];
    f32 unk230;         /* 0x230 */
} FollowFxScalars;

/* The two key clocks of the effect (looped). */
typedef struct FollowClocks {
    u8 unk0[6];
    s16 frameA;         /* 0x06 */
    s16 frameB;         /* 0x08 */
} FollowClocks;
extern f32 D_00239D44;

void Effect_Free(Obj250L *p);
f32 Key_Interpolate(void *keys, s32 frame, s32 n);
void initialize_parentless_follow_work_render_fields_and_clear_twenty_two_byte_scratch(Obj250L *p, void *scratch);

extern s32 D_0023BF1C;
extern s32 D_0023BF18;
extern FaceMotionSlot D_0070F7B0[];
extern FaceMotionTarget D_0070F770[];
extern FaceMotionBank D_0070F670[];

u8 D_006D5A50[16] = {
    0, 0, 0, 0, 0x28, 0, 0x14, 0, 0x3C, 0, 0x23, 0, 0x64, 0, 0x37, 0,
};

u8 D_006D5A60[32] = {
    0, 0, 0, 0, 0x1E, 0, 0x22, 0, 0x64, 0, 0x44, 0, 0x46, 0, 0x84, 0, 0, 0, 0xB5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

#ifdef VERSION_F2
u8 D_006D5A80[48] = {
    0,    0,    0,    0,    0x14, 0,    0x22, 0,    0x32, 0,    0x44, 0,    0x14, 0, 0x84, 0, 0, 0, 0xB5, 0, 0, 0, 0, 0,
    0x14, 0x14, 0x16, 0x15, 0x14, 0x14, 0x14, 0x14, 0x17, 0x16, 0x1B, 0x15, 0x14, 0, 0,    0, 0, 0, 0,    0, 0, 0, 0, 0,
};
#else
u8 D_006D5A80[48] = {
    0,    0,    0,    0,    0x14, 0,    0x22, 0,    0x32, 0, 0x44, 0, 0x14, 0, 0x84, 0, 0, 0, 0xB5, 0, 0, 0, 0, 0,
    0x14, 0x14, 0x16, 0x15, 0x14, 0x14, 0x14, 0x14, 0x17, 0, 0,    0, 0,    0, 0,    0, 0, 0, 0,    0, 0, 0, 0, 0,
};
#endif

char D_0070B910[32] = "data\\rom\\motion\\face\\hp%02d.mat";

char D_0070B930[32] = "data\\rom\\motion\\face\\hn%02d.mat";

char D_0070B950[32] = "FACE MOT NUM OVER";

char D_0070B970[64] = "data\\rom\\motion\\face\\r%03d\\lip%02d_%02d_%01d.bin";

/* Claims a free face-motion slot for owner and binds its target index and five track pointers from the bank. */
/* match: optimization_level 4 keeps the scaled slot offset live across the inner target and bank loops. */
/* Ramps a follow effect's opacity and y-scale over 300 frames while stepping two looped key curves.
   Both games. */
void Eff_StepFollowCurveSix(Obj250L *p, void *clocksIn) {
    FollowFxScalars *fx = (FollowFxScalars *)p;
    FollowClocks *clocks = (FollowClocks *)clocksIn;
    s16 age;
    s16 life;

    switch (p->act[0]) {
    case 0:
        initialize_parentless_follow_work_render_fields_and_clear_twenty_two_byte_scratch(p, clocks);
        p->flags |= 0x240;
        p->timer1 = 300;
    case 1:
        life = p->timer1;
        age = p->timer0;
        if (age <= life - 1) {
            fx->unk214 = (32.0f + 32.0f * ((f32)age / (f32)(life - 1))) / 256.0f;
        } else if (age <= life * 2) {
            fx->unk214 = (64.0f + 191.0f * ((f32)(age - life) / (f32)life)) / 256.0f;
        } else {
            fx->unk214 = 1.0f;
        }
        life = p->timer1;
        age = p->timer0;
        if (age <= life / 3) {
            ((FollowFxScaleY *)p)->scaleY = D_00239D80 + D_00239CF0 * ((f32)age / ((f32)life / 3.0f));
        } else {
            ((FollowFxScaleY *)p)->scaleY = 1.0f;
        }
        if (p->timer0 < 1201) {
            p->timer0++;
        }
        fx->unk21C = Key_Interpolate(D_006D5A50, clocks->frameA, 4) / 100.0f;
        clocks->frameA++;
        if (clocks->frameA >= 55) {
            clocks->frameA = 0;
        }
        fx->unk230 = D_00239D44 * (Key_Interpolate(D_006D5A60, clocks->frameB, 5) / 100.0f);
        clocks->frameB++;
        if (clocks->frameB >= 181) {
            clocks->frameB = 0;
        }
        break;
    case 2:
        p->act[0]++;
        p->visible = 0;
        break;
    case 3:
    default:
        Effect_Free(p);
        break;
    }
}

/* Ramps a follow effect's opacity and y-scale up to 1.5 over 400 frames while stepping two looped key curves.
   Both games. */
void Eff_StepFollowCurveSeven(Obj250L *p, void *clocksIn) {
    FollowFxScalars *fx = (FollowFxScalars *)p;
    FollowClocks *clocks = (FollowClocks *)clocksIn;
    s16 age;
    s16 life;

    switch (p->act[0]) {
    case 0:
        initialize_parentless_follow_work_render_fields_and_clear_twenty_two_byte_scratch(p, clocks);
        p->flags |= 0x240;
        p->timer1 = 400;
    case 1:
        life = p->timer1;
        age = p->timer0;
        if (age <= life - 1) {
            fx->unk214 = 64.0f * ((f32)age / (f32)(life - 1)) / 256.0f;
        } else if (age <= life * 2) {
            fx->unk214 = (64.0f + 191.0f * ((f32)(age - life) / (f32)life)) / 256.0f;
        } else {
            fx->unk214 = 1.0f;
        }
        life = p->timer1;
        age = p->timer0;
        if (age <= life) {
            ((FollowFxScaleY *)p)->scaleY = kTinyX + 1.5f * ((f32)age / (f32)life);
        } else {
            ((FollowFxScaleY *)p)->scaleY = 1.5f;
        }
        if (p->timer0 < 1201) {
            p->timer0++;
        }
        fx->unk21C = Key_Interpolate(D_0023A800, clocks->frameA, 2) / 100.0f;
        clocks->frameA++;
        if (clocks->frameA >= 40) {
            clocks->frameA = 0;
        }
        fx->unk230 = D_00239D44 * (Key_Interpolate(D_006D5A80, clocks->frameB, 5) / 100.0f);
        clocks->frameB++;
        if (clocks->frameB >= 181) {
            clocks->frameB = 0;
        }
        break;
    case 2:
        p->act[0]++;
        p->visible = 0;
        break;
    case 3:
    default:
        Effect_Free(p);
        break;
    }
}

extern char D_0070F570[];
extern u8 *D_00306604[];
extern char D_0070B910[];
extern char D_0070B930[];
extern char D_0070B950[];
extern char D_0070B970[];
s32 sprintf(char *s, const char *fmt, ...);
void cScriptBase_sm_printf(const char *fmt, ...);

/* Loads the face motion of a message scene's character: its face matrix file (hpNN.mat by character for a player,
   hnNN.mat by its model for anyone else) into the next 0xC00-byte bank when no loaded one has this owner and kind
   (the test sets the flag when any entry differs), then the lip file of this scenario, room, cut and face into the
   next of the 32 motion banks, the next bank starting where this one ends. Only for characters with byte 0x54D set.
   File 2 reads the three fields at its own offsets.
   Both games. */
void Char_LoadFaceMotion(DrawObjFull *o, u16 room, u16 cut, u16 kind) {
    s32 face;
    u8 add = 0;
    s32 i;
    s32 size;
    s32 p;

    if (D_0023BF1C != 0) {
        for (i = 0; i < D_0023BF1C; i++) {
            if (D_0070F770[i].owner != o) {
                add = 1;
            } else if (kind != D_0070F770[i].kind) {
                add = 1;
            }
        }
    } else {
        add = 1;
    }
    switch (FIELD(o, u8, 2)) {
    case 0:
        if (FIELD(o, u8, VER(0x54D, 0x549)) != 1) {
            return;
        }
        face = FIELD(o, u8, VER(0xB98, 0xBB0)) + 1;
        sprintf(D_0070F570, D_0070B910, FIELD(o, u8, VER(0xB98, 0xBB0)));
        break;
    case 1:
        if (FIELD(o, u8, VER(0x54D, 0x549)) != 1) {
            return;
        }
        face = 0;
        sprintf(D_0070F570, D_0070B930, FIELD(o, u16, VER(0xBB4, 0xBC8)));
        break;
    default:
        return;
    }
    if (add) {
        gfx_decode_image_dispatch(D_0070F570, (u8 *)(D_0023BF1C * 0xC00 + (s32)D_00306604[0]), 0x20001, 0);
        D_0070F770[D_0023BF1C].owner = o;
        D_0070F770[D_0023BF1C].kind = kind;
        D_0023BF1C++;
    }
    if (D_0023BF18 >= 32) {
        cScriptBase_sm_printf(D_0070B950);
    }
    sprintf(D_0070F570, D_0070B970, gOptionsScenario[0], room, cut, face);
    size = gfx_decode_image_dispatch(D_0070F570, D_0070F670[D_0023BF18].offsets, 0x20001, 0);
    D_0070F670[D_0023BF18].group = room;
    D_0070F670[D_0023BF18].id = cut;
    p = (s32)D_0070F670[D_0023BF18].offsets + size;
    D_0023BF18++;
    if (D_0023BF18 < 32) {
        D_0070F670[D_0023BF18].offsets = (s32 *)p;
    }
}

#pragma push
#pragma optimization_level 4
/* Both games. */
void Char_BindFaceMotionSlot(void *owner, u16 kind, u16 group, u16 id) {
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < 8; i++) {
        if (D_0070F7B0[i].active == 0) {
            for (j = 0; j < D_0023BF1C; j++) {
                if (D_0070F770[j].owner == owner && D_0070F770[j].kind == kind) {
                    D_0070F7B0[i].targetIdx = j;
                    break;
                }
            }
            for (j = 0; j < D_0023BF18; j++) {
                if (D_0070F670[j].group == group && D_0070F670[j].id == id) {
                    s32 *base = D_0070F670[j].offsets;
                    for (k = 0; k < 5; k++) {
                        D_0070F7B0[i].tracks[k] = (u8 *)base + base[k];
                    }
                    break;
                }
            }
            D_0070F7B0[i].active = 1;
            D_0070F7B0[i].frame = 0;
            D_0070F7B0[i].owner = owner;
            break;
        }
    }
}
#pragma pop
