// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | engine > drawing > ingame_f2.c */
#include "common.h"
#include "model.h"
#include "item.h"
#include "object.h"
#include "enemy.h"
#include "options.h"
typedef struct DrawObj {
    s8 active;          /* 0x00 */
    s8 visible;         /* 0x01 */
    u8 unk2[0x1C - 2];
    struct DrawObj *next; /* 0x1C */
} DrawObj;
#include "game.h"
#include "drawcb.h"
#include "vu0.h"

typedef struct { s32 bone; f32 v[3]; } PartXf;
typedef struct { s16 alpha, nalpha, env, nenv, glow, nglow; PartXf *alphaXf; PartXf *glowXf; } MotionEntry;
typedef struct { u16 id; s8 mat, n; } PictureSet;
typedef struct {
    u8 slot[0x820];
    Mat44 world[0x60][6];
    Mat44 pose[0x60][6];
    s16 nsets;
    u8 unk12822[2];
    s16 count[0x60];
    PictureSet sets[0x60];
    s32 mats[0x60][32];
} RoomObjModelF2;

#define OBJ_COLOR(o) ((o)->color[2] | ((o)->color[1] << 8 | ((o)->color[3] << 24 | (o)->color[0] << 16)))

f32 flConvertStoR(u32 angle);
f32 flSin(f32 x);
f32 flCos(f32 x);
void Effect_Draw(void *arg);
extern f32 D_00249150;
extern f32 D_00249134;
extern u8 D_0023BCC0;
extern u32 D_0023BCC4, D_0023BCC8;
extern DrawObj D_00470090;
extern s8 D_0048BF88[];
extern Enemy *gEnemyList;
extern Character *gNpcList;
extern Character gPlayers[8];
extern u8 *D_360104[];
extern MotionEntry D_003559A0[], D_00356BA0[];
extern MotionEntry *D_00357960[], *D_00353490[];
extern RoomObjModelF2 D_0039B740;
extern u8 gMaterials[][0x4C];

void *memset(void *p, s32 c, u32 n);
void begin_render_pass_once(void);
void select_cached_render_pipeline_mode(s32 mode);
void Camera_SendToRenderer(void);
s32 Render_GetState(s32 id);
void flSetRenderState(u32 id, u32 val);
s32 disabled_feature_query_zero(s32 slot);
void draw_object_shadow(void *obj);
void draw_enemy_shadow(void *obj);
void func_003479E0(void);
void set_model_render_defaults(void);
void draw_online_players_and_shadows(void);
void draw_character_and_held_item(void *obj);
void func_662600(void);
void func_695990(void);
void func_564CA0(void);
void func_5519E0(void);
void func_545970(void);
void func_626B80(void);
void DrawCb_RunFrame(void);
void func_00344AE0(void);
void draw_brightness_overlay(void);
void Backdrop_DrawBarsAndFade(void);
void select_top_two_eligible_lights(f32 *p, s32 group);
void func_68FD80(void *obj);
void Model_DrawParts(void *obj, u8 *shown, MotionEntry *anim, void (*extra)(void *, s32), u32 color);
void func_68F0A0(void);
void draw_actor_node_axes(void *obj);
void func_674430(Enemy *obj, u16 i, MotionEntry *anim);
void func_65B660(void *obj);
extern u8 D_5F1900[];
void func_674840(Enemy *obj, u16 i, MotionEntry *anim);
void draw_room_parts(void *obj);
void draw_own_model_object(void *obj);
s16 func_00345710(s16 id);
void reset_texture_matrix(void);
s32 flExecuteClay(u32 n, s32 unused);
void func_00345030(void *obj);
void func_00345770(void *obj);

/* sin of an angle in eighths of a turn (as Angle_SinEighthTurns).
   File 2 only. */
f32 Angle_SinEighthTurns(u8 a) {
    return flSin(D_00249150 * (f32)(u32)a);
}

/* sin of a 16-bit angle.
   File 2 only. */
f32 func_003430C0(u16 a) {
    return flSin(D_00249134 * (u32)a);
}

/* cos of a 16-bit angle (as func_00340100).
   File 2 only. */
f32 func_00343100(u16 a) {
    return flCos(D_00249134 * (u32)a);
}

/* Rotates m by three 16-bit angles (File 2's copy of Mtx_RotAnglesZYX).
   File 2 only. */
void Mtx_RotAnglesZYX(s32 rx, s32 ry, s32 rz, f32 *m) {
    f32 x = flConvertStoR((u16)rx);
    f32 y = flConvertStoR((u16)ry);

    flmatRotZYX33(m, x, y, flConvertStoR((u16)rz));
}

/* A rotation matrix from three 16-bit angles (File 2's copy of func_00340310).
   File 2 only. */
void func_00343310(s32 rx, s32 ry, s32 rz, f32 *m) {
    f32 x = flConvertStoR((u16)rx);
    f32 y = flConvertStoR((u16)ry);

    flmatSetXYZ33(m, x, y, flConvertStoR((u16)rz));
}

/* Render callback: runs Effect_Draw on the callback's argument.
   File 2 only. */
void func_003466B0(DrawCb *cb) {
    Effect_Draw(cb->arg);
}

void func_00344CB0(void) {
    s8 i;
    Enemy *enemy;
    Character *p;
    Character *npc;
    s32 area;

    begin_render_pass_once();
    area = gOptions.workMemory + 0x2BF000;
    D_0023BCC4 = (u32)((u8 *)area + 0x10000);
    D_0023BCC8 = 0;
    memset((void *)D_0023BCC4, 0, 0x6000);
    D_0023BCC0 = 0;
    select_cached_render_pipeline_mode(0);
    Camera_SendToRenderer();
    Render_GetState(0xE);
    select_cached_render_pipeline_mode(1);
    flSetRenderState(0x6C, 1);
    if (D_00470090.active != 0 && D_00470090.visible != 0 && disabled_feature_query_zero(0x1C) == 0) {
        func_00345030(&D_00470090);
    }
    flSetRenderState(0x5E, 0x32);
    flSetRenderState(0xD, 0);
    select_cached_render_pipeline_mode(2);
    flSetRenderState(0x6C, 1);
    if (D_0048BF88[0] == 0) {
        enemy = gEnemyList;
        npc = gNpcList;
        p = gPlayers;
        for (i = 0; i < 8; i++, p++) {
            if ((p->fadeColor & 0xFF000000) > 0x30000000) {
                draw_object_shadow(p);
            }
        }
        while (npc != NULL) {
            if ((npc->fadeColor & 0xFF000000) > 0x30000000) {
                draw_object_shadow(npc);
            }
            npc = (Character *)npc->next;
        }
        while (enemy != NULL) {
            if (enemy->color[3] > 0x30) {
                draw_enemy_shadow(enemy);
            }
            enemy = enemy->next;
        }
    }
    func_003479E0();
    flSetRenderState(0x63, 0);
    set_model_render_defaults();
    draw_online_players_and_shadows();
    for (i = 0; i < 8; i++) {
        draw_character_and_held_item(&gPlayers[i]);
    }
    flSetRenderState(0x6C, 1);
    func_662600();
    flSetRenderState(0x6C, 1);
    func_695990();
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    set_model_render_defaults();
    func_564CA0();
    Camera_SendToRenderer();
    func_5519E0();
    func_545970();
    flSetRenderState(0x6C, 1);
    if (D_0048BF88[0] != 0) {
        u8 *q = D_360104[0];

        if (q != NULL) {
            for (i = 0; i < 16; i++, q += 0x11A0) {
                if (((Character *)q)->active & ((Character *)q)->visible) {
                    func_00345030(q);
                }
            }
        }
    }
    flSetRenderState(0x6C, 1);
    flSetRenderState(0x5E, 0x32);
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    select_cached_render_pipeline_mode(1);
    func_626B80();
    DrawCb_RunFrame();
    func_00344AE0();
    if (gOptions.unk15 == 0) {
        draw_brightness_overlay();
    }
    set_model_render_defaults();
    Backdrop_DrawBarsAndFade();
    flSetRenderState(0x5E, 1);
}

void func_00345030(void *obj) {
    DrawObjFull *o = obj;
    f32 m[4];
    MotionEntry *anim = NULL;
    MotionEntry *tbl;

    switch (o->type) {
    case 0:
        flmatGetTrans(m, (void *)o->model->unk82C);
        select_top_two_eligible_lights(m, o->floorSubKind);
        if (o->form == 1) {
            anim = &D_003559A0[o->character];
        }
        func_68FD80(o);
        Model_DrawParts(o, o->unkF4, anim, NULL, o->fadeColor);
        func_68F0A0();
        break;
    case 1:
        flmatGetTrans(m, (void *)o->model->unk82C);
        select_top_two_eligible_lights(m, o->floorSubKind);
        if (o->form == 1) {
            anim = &D_00356BA0[o->npcModel];
        }
        Model_DrawParts(o, o->unkF4, anim, NULL, -1);
        break;
    case 2:
        flmatGetTrans(m, (void *)o->model->unk828);
        select_top_two_eligible_lights(m, o->floorSubKind);
        if (disabled_feature_query_zero(0x38) != 0) {
            draw_actor_node_axes(o);
        }
        if (o->form == 1) {
            tbl = D_00357960[o->kind];
        } else {
            tbl = D_00353490[o->kind];
        }
        anim = &tbl[((Enemy *)o)->def];
        switch (o->kind) {
        case 0x11:
            func_674430((Enemy *)o, ((Enemy *)o)->def, tbl);
            break;
        case 0x12:
            func_65B660(o);
            Model_DrawParts(o, o->unkF4, anim, NULL, OBJ_COLOR((Enemy *)o));
            break;
        case 0x16:
            Model_DrawParts(o, o->unkF4, anim, (void (*)(void *, s32))D_5F1900, OBJ_COLOR((Enemy *)o));
            break;
        case 0x25:
            func_674840((Enemy *)o, ((Enemy *)o)->def, tbl);
            break;
        default:
            Model_DrawParts(o, o->unkF4, anim, NULL, OBJ_COLOR((Enemy *)o));
            break;
        }
        break;
    case 4:
        draw_room_parts(o);
        break;
    case 10:
        draw_own_model_object(o);
        break;
    case 8:
        select_top_two_eligible_lights((f32 *)o->unk200, o->unk241);
        func_00345770(o);
        break;
    default: return;
    }
}

#pragma push
#pragma optimization_level 4
void func_00345770(void *obj) {
    ItemObj *o = obj;
    Slot1468 *t;
    s16 model = o->model;
    s16 i;
    s32 j;
    s16 n;
    s32 g;
    s16 root;
    f32 v[4];
    f32 w[4];
    Mat44 m;
    Mat44 b;

    if (model == -1) {
        return;
    }
    t = (Slot1468 *)&D_0039B740;
    n = D_0039B740.count[model];
    root = func_00345710((s16)o->id);
    flmatInit(&m);
    reset_texture_matrix();
    for (i = 0; i < n; i++) {
        flmatMul33((f32 *)&m, (f32 *)&o->parts[i], o->mat);
        flmatGetTrans(v, &o->parts[i]);
        v[0] -= o->unk218;
        flvecApplyMat33(w, v, o->mat);
        m.m[3][0] = o->pos[0] + w[0];
        m.m[3][1] = o->pos[1] + w[1];
        m.m[3][2] = o->pos[2] + w[2];
        flmatMul(&b, &D_0039B740.pose[model][i], &m);
        flSetRenderState((u8)(i + 0x1A), (u32)&b);
    }
    g = ((ModelPart *)t->buf)[model].group;
    if (g != -1 && g != 0) {
        if (D_0039B740.sets[root].n != 0) {
            for (j = 0; j < D_0039B740.sets[root].n; j++) {
                flSetRenderState((u8)(j + 0x3A), (u32)gMaterials[D_0039B740.mats[root][j]]);
            }
        } else {
            for (j = 0; j < ((ModelPart *)t->buf)[model].nmats; j++) {
                flSetRenderState((u8)(j + 0x3A), (u32)gMaterials[t->ids[((ModelPart *)t->buf)[model].mats[j]]]);
            }
        }
        flExecuteClay(((ModelPart *)t->buf)[model].group, 0);
    }
}
#pragma pop
