// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | engine > drawing > ingame.c */
#include "common.h"
#include "options.h"
#include "camera.h"
#include "room.h"
#include "object.h"
#include "system.h"
#include "game.h"
#include "drawcb.h"
#include "vu0.h"

/* SUBMAIN.BIN: setting up the in-game screen. */

extern u32 D_0023BCD4;           /* drop shadows queued this frame (D_0035C8D0) */

/* Clears the count of drop shadows queued this frame.
   Both games. */
void clear_shadow_queue(void) {
    D_0023BCD4 = 0;
}

extern f32 D_00239D9C;          /* 0.001 */
extern f32 D_00239D40;          /* 0.001 */
extern f32 D_00239D44;          /* pi / 180 */
extern f32 D_00239DA0;          /* 4 / 3 */
extern f32 D_00239D48;          /* 4 / 3 */

void flSetRenderState(s32 cmd, u32 arg);
void Camera_SendToRenderer(void);
void Mat_InvertRigid(Mat44 *m);

f32 flConvertStoR(u32 a);

void Mtx_RotAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
/* Rotates m by three 16-bit angles (x, then y, then z).
   Both games. */
void Mtx_RotAngles(s32 rx, s32 ry, s32 rz, Mat44 *m) {
    f32 x = flConvertStoR((u16)rx);
    f32 y = flConvertStoR((u16)ry);

    flmatRotXYZ33(m, x, y, flConvertStoR((u16)rz));
}


void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
/* A rotation matrix from three 16-bit angles.
   File 1 only. */
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m) {
    f32 x = flConvertStoR((u16)rx);
    f32 y = flConvertStoR((u16)ry);

    flmatSetXYZ33(m, x, y, flConvertStoR((u16)rz));
}


#ifndef VERSION_F2
/* Rotates m by three 16-bit angles (flmatRotZYX33's order).
   File 1 only. */
void Mtx_RotAnglesZYX(s32 rx, s32 ry, s32 rz, Mat44 *m) {
    f32 x = flConvertStoR((u16)rx);
    f32 y = flConvertStoR((u16)ry);

    flmatRotZYX33(m, x, y, flConvertStoR((u16)rz));
}
#endif


extern f32 D_00239E88;          /* (the least that counts) */

/* out = v with its tiny components set to 0.
   Both games. */
void Vec3_ZeroTinyParts(Vec3 *out, Vec3 *v) {
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    if (flAbs(v->x) < D_00239E88) {
        out->x = 0.0f;
    }
    if (flAbs(v->y) < D_00239E88) {
        out->y = 0.0f;
    }
    if (flAbs(v->z) < D_00239E88) {
        out->z = 0.0f;
    }
}

/* Moves the camera by unk30 turned by its angles (unk64, unk68), and puts what it looks at unk54
   ahead of it.
   File 1 only. */
void Camera_MoveAndAim(void) {
    Vec3 v;
    Mat44 m;

    flmatInit(&m);
    Mtx_RotAngles(gCamera.unk64, gCamera.unk68, 0, &m);
    flvecApplyMat33(&v.x, &gCamera.unk30.x, m.m[0]);
    gCamera.pos.x += v.x;
    gCamera.pos.y += v.y;
    gCamera.pos.z += v.z;
    v.x = v.y = 0.0f;
    v.z = -gCamera.unk54;
    flvecApplyMat33(&gCamera.target.x, &v.x, m.m[0]);
    gCamera.target.x += gCamera.pos.x;
    gCamera.target.y += gCamera.pos.y;
    gCamera.target.z += gCamera.pos.z;
    Camera_SendToRenderer();
}

/* The view matrix from the camera.
   Both games. */
void build_view_matrix(void) {
    Vec3 dir;
    Mat44 look;
    Mat44 rot;

    flmatInit(&rot);
    Mtx_RotAngles(0, 0, gCamera.roll, &rot);
    dir.x = -(gCamera.target.x - gCamera.pos.x);
    dir.y = -(gCamera.target.y - gCamera.pos.y);
    dir.z = -(gCamera.target.z - gCamera.pos.z);
    Mat_MakeBasisZAxisZY(&look, &dir, &gCamera.up);
    look.m[3][3] = 1.0f;
    look.m[3][0] = gCamera.pos.x;
    look.m[3][1] = gCamera.pos.y;
    look.m[3][2] = gCamera.pos.z;
    flmatMul(&gViewMatrix, &rot, &look);
    Mat_InvertRigid(&gViewMatrix);
}

/* Hands the camera to the renderer.
   Both games. */
void Camera_SendToRenderer(void) {
    if (gCamera.fov == 0.0f) {
        gCamera.fov = D_00239D40;
    }
    if (gOptions.unkF != 0) {
        gCamera.width = 0x200;
    } else {
        gCamera.width = 0x280;
    }
    flmatrMakeProjection(0x20, gCamera.far, gCamera.near, D_00239D44 * gCamera.fov, D_00239D48);
    flSetRenderState(0x18, (u32)&gCamera);
    build_view_matrix();
    flSetRenderState(0x16, (u32)&gViewMatrix);
}

/* The camera's defaults.
   match: the lens values (fov, far) and the height are written after the vectors.
   Both games. */
void Camera_SetDefaults(void) {
    gCamera.target.z = 0;
    gCamera.target.y = 0;
    gCamera.target.x = 0;
    gCamera.unk54 = 500.0f;
    gCamera.pos.z = 500.0f;
    gCamera.pos.y = 0;
    gCamera.pos.x = 0;
    gCamera.unk30.z = 0;
    gCamera.unk30.y = 0;
    gCamera.unk30.x = 0;
    gCamera.roll = 0;
    gCamera.unk68 = 0;
    gCamera.unk64 = 0;
    gCamera.unk48.x = 0;
    gCamera.unk48.y = 1.0f;
    gCamera.unk48.z = 0;
    gCamera.up.x = 0;
    gCamera.up.y = 1.0f;
    gCamera.up.z = 0;
    gCamera.fov = 27.0f;
    gCamera.far = 50000;
    gCamera.near = 1.0f;
    gCamera.unk14 = 1.0f;
    gCamera.unk0 = 0;
    gCamera.unk4 = 0;
    gCamera.unk10 = 0;
    gCamera.height = 0x1C0;
    if (gOptions.unkF != 0) {
        gCamera.width = 0x200;
    } else {
        gCamera.width = 0x280;
    }
    if (gCamera.fov == 0.0f) {
        gCamera.fov = D_00239D9C;
    }
    flmatrMakeProjection(0x20, gCamera.far, gCamera.near, D_00239D44 * gCamera.fov, D_00239DA0);
    flSetRenderState(0x18, (u32)&gCamera);
    Camera_SendToRenderer();
}

void clear_frame_callbacks(void);
void register_unique_render_callback_up(void (*fn)(void));
void start_message_queue(void);
void func_00341B80(void);

/* Clears the effect work and starts the in-game screen's per-frame work: registers its render callbacks and resets the
   user interface.
   File 1 only. */
void AdxDelete__Fv(void) {
    clear_frame_callbacks();
    clear_shadow_queue();
    register_unique_render_callback_up(func_00341B80);
    start_message_queue();
    Camera_SetDefaults();
}

/* Once a frame while in game: everything is drawn from here. */

typedef struct DrawObj {
    s8 active;          /* 0x00 */
    s8 visible;         /* 0x01 */
    u8 unk2[0x1C - 2];
    struct DrawObj *next; /* 0x1C */
} DrawObj;

extern u32 D_0023BCC4;          /* this frame's scratch area */
extern s32 D_0023BCC8;
extern u8 D_0023BCC0;            /* the glow pass (0-7) */
extern DrawObj *gEnemyList;     /* (GAME.BIN) objects of 0xD90 bytes in use */
extern DrawObj *gNpcList;     /* (GAME.BIN) objects of 0x1170 bytes in use */
extern u8 gPlayers[8][0x10E0];
extern s8 D_0048BF88[];
extern u8 *D_00360104[];        /* [0]: 16 objects of 0x11A0 bytes */

void begin_render_pass_once(void);
void select_cached_render_pipeline_mode(s32 a);
s32 Render_GetState(u8 cmd);
s32 disabled_feature_query_zero(s32 slot);
void func_00341EB0(void *obj);
void draw_object_shadow(void *obj);
void draw_enemy_shadow(void *obj);
void func_003479E0(void);
void set_model_render_defaults(void);
void draw_online_players_and_shadows(void);
void draw_character_and_held_item(void *obj);
void draw_visible_auxiliary_actor_callbacks(void);
void walk_actor_list_tail_to_head(void);
void render_or_enqueue_active_resource(void);
void func_552030(void);
void Actor_DrawSecondaryList(void);
void Effect_QueueBothLists(void);
void DrawCb_RunFrame(void);
void func_003419D0(void);
void Brightness_DrawTint(void);
void Backdrop_DrawBarsAndFade(void);

void func_00341B80(void) {
    s8 i;
    DrawObj *enemy;
    u8 *p;
    DrawObj *npc;
    s32 area;

    begin_render_pass_once();
    /* match: the second offset is added to a byte pointer, so the two constants are not folded into one */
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
        func_00341EB0(&D_00470090);
    }
    flSetRenderState(0x5E, 0x32);
    flSetRenderState(0xD, 0);
    select_cached_render_pipeline_mode(2);
    flSetRenderState(0x6C, 1);
    if (D_0048BF88[0] == 0) {
        enemy = gEnemyList;
        npc = gNpcList;
        p = gPlayers[0];
        for (i = 0; i < 8; i++, p += 0x10E0) {
            draw_object_shadow(p);
        }
        while (npc != NULL) {
            draw_object_shadow(npc);
            npc = npc->next;
        }
        while (enemy != NULL) {
            draw_enemy_shadow(enemy);
            enemy = enemy->next;
        }
    }
    func_003479E0();
    set_model_render_defaults();
    draw_online_players_and_shadows();
    for (i = 0; i < 8; i++) {
        draw_character_and_held_item(gPlayers[i]);
    }
    flSetRenderState(0x6C, 1);
    draw_visible_auxiliary_actor_callbacks();
    flSetRenderState(0x6C, 1);
    walk_actor_list_tail_to_head();
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    set_model_render_defaults();
    render_or_enqueue_active_resource();
    Camera_SendToRenderer();
    func_552030();
    Actor_DrawSecondaryList();
    flSetRenderState(0x6C, 1);
    if (D_0048BF88[0] != 0) {
        p = D_00360104[0];
        if (p != NULL) {
            for (i = 0; i < 16; i++, p += 0x11A0) {
                if (((DrawObj *)p)->active & ((DrawObj *)p)->visible) {
                    func_00341EB0(p);
                }
            }
        }
    }
    flSetRenderState(0x6C, 1);
    flSetRenderState(0x5E, 0x32);
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    select_cached_render_pipeline_mode(1);
    Effect_QueueBothLists();
    DrawCb_RunFrame();
    func_003419D0();
    if (gOptions.unk15 == 0) {
        Brightness_DrawTint();
    }
    Backdrop_DrawBarsAndFade();
    flSetRenderState(0x5E, 1);
}

/* Drawing one object by its type (the player, enemies, the room...). */

#include "model.h"

/* A part's own placement: its bone and the offset from it. */
typedef struct {
    s32 bone;           /* 0x0: index into the model's bones (Slot1468.unk0) */
    f32 v[3];           /* 0x4 */
} PartXf;

/* Which of a model's parts need special drawing (by character / enemy variant). */
typedef struct {
    s16 alpha;          /* 0x00: these are drawn sorted, with their own matrix (alphaXf) */
    s16 nalpha;         /* 0x02 */
    s16 env;            /* 0x04: these are environment mapped */
    s16 nenv;           /* 0x06 */
    s16 glow;           /* 0x08: these are drawn sorted, glowing (glowXf) */
    s16 nglow;          /* 0x0A */
    PartXf *alphaXf;    /* 0x0C: per alpha part */
    PartXf *glowXf;     /* 0x10: per glow part */
} AnimEntry;            /* 0x14 */

/* A part queued for sorted drawing (0x60 bytes, D_0023BCC4, D_0023BCC8 of them). */
typedef struct {
    void *obj;          /* 0x00 */
    Slot1468 *model;    /* 0x04 */
    s32 part;           /* 0x08 */
    u8 env;             /* 0x0C: environment mapped */
    u8 glow;            /* 0x0D: the glow pass (D_0023BCC0) */
    u8 padE[2];
    Mat44 m;            /* 0x10 */
    f32 envU;           /* 0x50 */
    f32 envV;           /* 0x54 */
    s32 unk58;          /* 0x58 */
    u8 pad5C[4];
} SortedPart;

#define SORTED (((SortedPart *)D_0023BCC4)[D_0023BCC8])

extern AnimEntry D_003559A0[];
extern AnimEntry D_00355A40[];
extern AnimEntry *D_00356850[];
extern AnimEntry *D_0034F680[];
extern u8 D_005E4800[];         /* (GAME.BIN) */
extern u8 D_005A04C0[];         /* (GAME.BIN) */

void select_top_two_eligible_lights(f32 *p, s32 group);
void draw_actor_node_axes(void *obj);
void Model_DrawParts(void *obj, u8 *shown, AnimEntry *anim, void (*extra)(void *, s32), u32 color);
void CrowdProp_DrawSwayGroup(void *obj, u16 i, AnimEntry *anim);
void LowZombie_DrawCrowd(void *obj, u16 i, AnimEntry *anim);
void draw_room_parts(void *obj);
void draw_own_model_object(void *obj);
void func_003424B0(void *obj);
#include "item.h"
extern RoomObjModel D_0039A3D0;
extern u8 gMaterials[][0x4C];
s32 flExecuteClay(u32 n, s32 unused);
void reset_texture_matrix(void);

/* Draws an item thing: its bones (into world matrices from the room's object model's poses),
   then its model part.
   File 1 only. */
#pragma push
#pragma optimization_level 4
void func_003424B0(void *obj) {
    ItemObj *o = obj;
    Slot1468 *t;
    s16 model = o->model;
    s16 i;
    s32 j;
    s16 n;
    s32 g;
    f32 v[4];
    f32 w[4];
    Mat44 m;
    Mat44 b;

    if (model == -1) {
        return;
    }
    t = (Slot1468 *)&D_0039A3D0;
    n = D_0039A3D0.count[model];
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
        flmatMul(&b, &D_0039A3D0.pose[model][i], &m);
        flSetRenderState((u8)(i + 0x1A), (u32)&b);
    }
    g = ((ModelPart *)t->buf)[model].group;
    if (g != -1 && g != 0) {
        for (j = 0; j < ((ModelPart *)t->buf)[model].nmats; j++) {
            flSetRenderState((u8)(j + 0x3A), (u32)gMaterials[t->ids[((ModelPart *)t->buf)[model].mats[j]]]);
        }
        flExecuteClay(((ModelPart *)t->buf)[model].group, 0);
    }
}
#pragma pop

void apply_part_render_state(RoomPart *p, s32 *a);
/* The glow pass n's 8 KiB of the work area (0xFF: the current pass); 0 past 8.
   Both games. */
s32 Model_GetSkinWorkArea(u8 n);
s32 Model_GetSkinWorkArea(u8 n) {
    n = n == 0xFF ? D_0023BCC0 : n;
    if (n >= 8) {
        return 0;
    }
    return gOptions.workMemory + 0x2BF000 + (n << 13);
}

void set_model_render_defaults(void);
void get_env_map_offsets(f32 *pos, s16 *rot, f32 *m, f32 *u, f32 *v);
void set_env_map_texture_matrix_at(f32 *pos, s16 *rot, f32 *m);
void reset_texture_matrix(void);
void flSetSkinTransMatrixList(s32 h, u32 a);
void flSetSkinTrans(FlBone *b);
void flSetMatrixList();

extern f32 D_00239CEC;
extern f32 D_00239D38;
extern f32 D_00358B90[3];       /* the fixed camera's eye */
extern f32 D_00358B9C[3];       /* its target */
extern f32 D_00358BA8[3];       /* its up */

/* A fixed camera (D_00358B90 looking at D_00358B9C).
   Both games. */
void Camera_SetFixedView(void) {
    Mat44 m;

    flmatrMakeProjection(0x20, (f32)50000, 1.0f, D_00239CEC, D_00239D38);
    flmatMakeLookAt(&m, D_00358B90, D_00358B9C, D_00358BA8);
    flSetRenderState(0x16, (u32)&m);
}
s32 DrawCb_AddByCameraDistance(void *fn, void *arg, f32 *pos);
s32 flExecuteClay(u32 n, s32 unused);
extern u8 gMaterials[][0x4C];
void draw_sorted_part(DrawCb *cb);
void draw_sorted_skinned_part(DrawCb *cb);

/* Draws a model: each shown part with its materials and render state, or queued for sorted
   drawing (anim's alpha and glow parts), the env-mapped ones with their matrix; extra(obj, part)
   after each.
   Both games. */
#pragma push
/* match: level 4 (the file's level 3 gives other code throughout) */
#pragma optimization_level 4
/* Draws a model: each shown part with its materials and render state, or queued for sorted
   drawing (anim's alpha and glow parts), the env-mapped ones with their matrix; extra(obj, part)
   after each.
   Both games. */
void Model_DrawParts(void *obj, u8 *shown, AnimEntry *anim, void (*extra)(void *, s32), u32 color) {
    DrawObjFull *o = obj;
    s32 i;
    AnimEntry *an = anim;     /* match: the sorted-part data through a local copy, declared here, puts the
                                   object in s4 and this in s2 as the original; with anim itself they swap */
    Slot1468 *model = (Slot1468 *)o->model;
    Mat44 m;
    f32 pos[4];
    s32 h;
    u8 glowed;
    s32 k;
    FlBone *b;
    PartXf *xf;

    flmatMakeTrans(&m, 0.0f, 0.0f, 0.0f);
    flmatSetXYZ33(&m, 0.0f, 0.0f, 0.0f);
    flSetRenderState(0x19, (u32)&m);
    flSetRenderState(0x5E, 0x32);
    glowed = 0;
    h = Model_GetSkinWorkArea(0xFF);
    if (model->unk818 != NULL) {
        flSetSkinTransMatrixList(h, *model->blocks);
    } else {
        flSetSkinTrans((FlBone *)*model->blocks);
    }
    for (i = 0; i < model->nparts; i++) {
        if (((ModelPart *)model->buf)[i].group == -1) {
            continue;
        }
        if (((ModelPart *)model->buf)[i].group == 0 || shown[i] == 0) {
            continue;
        }
        if (an != NULL && an->alpha <= i && i < an->alpha + an->nalpha) {
            if (D_0023BCC8 >= 0x100) {
                continue;
            }
            SORTED.obj = o;
            SORTED.model = model;
            SORTED.part = i;
            xf = an->alphaXf;
            SORTED.m = *(Mat44 *)((FlBone **)model->blocks)[xf[i - an->alpha].bone];
            flvecApplyMat33(pos, xf[i - an->alpha].v, (f32 *)&SORTED.m);
            pos[0] += SORTED.m.m[3][0];
            pos[1] += SORTED.m.m[3][1];
            pos[2] += SORTED.m.m[3][2];
            SORTED.m.m[3][0] = pos[0];
            SORTED.m.m[3][1] = pos[1];
            SORTED.m.m[3][2] = pos[2];
            pos[3] = 1.0f;
            if (an->env <= i && i < an->env + an->nenv) {
                SORTED.env = 1;
                get_env_map_offsets(o->pos, &o->unk90, ((FlBone **)model->blocks)[3]->local[0], &SORTED.envU,
                              &SORTED.envV);
            } else {
                SORTED.env = 0;
                SORTED.unk58 = 0;
                SORTED.envV = 0;
                SORTED.envU = 0;
            }
            DrawCb_AddByCameraDistance(draw_sorted_part, &SORTED, pos);
            D_0023BCC8++;
            continue;
        }
        if (an != NULL && an->glow <= i && i < an->glow + an->nglow) {
            if (D_0023BCC8 >= 0x100) {
                continue;
            }
            SORTED.obj = o;
            SORTED.model = model;
            SORTED.part = i;
            b = ((FlBone **)model->blocks)[an->glowXf[i - an->glow].bone];
            flvecApplyMat33(pos, an->glowXf[i - an->glow].v, b->world[0]);
            pos[0] += b->world[3][0];
            pos[1] += b->world[3][1];
            pos[2] += b->world[3][2];
            pos[3] = 1.0f;
            SORTED.glow = D_0023BCC0;
            glowed = 1;
            if (an->env <= i && i < an->env + an->nenv) {
                SORTED.env = 1;
                get_env_map_offsets(o->pos, &o->unk90, ((FlBone **)model->blocks)[3]->local[0], &SORTED.envU,
                              &SORTED.envV);
            } else {
                SORTED.env = 0;
                SORTED.unk58 = 0;
                SORTED.envV = 0;
                SORTED.envU = 0;
            }
            DrawCb_AddByCameraDistance(draw_sorted_skinned_part, &SORTED, pos);
            D_0023BCC8++;
            continue;
        }
        for (k = 0; k < ((ModelPart *)model->buf)[i].nmats; k++) {
            flSetRenderState((u8)(k + 0x3A), (u32)gMaterials[model->ids[((ModelPart *)model->buf)[i].mats[k]]]);
        }
        if (*(u8 *)&((ModelPart *)model->buf)[i].lit) {
            apply_part_render_state((RoomPart *)&((ModelPart *)model->buf)[i], (s32 *)&color);
        } else {
            set_model_render_defaults();
        }
        flSetRenderState(0x67, (u32)color);
        if (an != NULL && an->nenv != 0) {
            if (an->env == i) {
                set_env_map_texture_matrix_at(o->pos, &o->unk90, ((FlBone **)model->blocks)[3]->local[0]);
                flSetRenderState(0x5E, 0x12);
            }
            if (i == an->env + an->nenv) {
                reset_texture_matrix();
                flSetRenderState(0x5E, 0x32);
            }
        }
        if (extra != NULL) {
            extra(o, i);
        }
        if (model->unk818 != NULL) {
            flSetMatrixList(model->unk818 + i * 0x42, h);
        }
        flExecuteClay(((ModelPart *)model->buf)[i].group, 0);
    }
    if (glowed) {
        D_0023BCC0++;
    }
}
#pragma pop

#pragma push
#pragma optimization_level 4
/* Queues what a character holds (held + 4) for sorted drawing: each part with a packet group, placed by the
   bone of the character that anim->alphaXf names for it.
   match: needs `optimization_level 4` to reproduce the original's code.
   Both games. */
void Character_QueueHeldItemParts(s8 *held, void *tbl, void *obj) {
    DrawObjFull *o = obj;
    Slot1468 *model = (Slot1468 *)(held + 4);
    Slot1468 *body = (Slot1468 *)o->model;
    PartXf *xf;
    AnimEntry *anim = tbl;
    ModelPart *part;
    f32 pos[4];
    s32 i;

    for (i = 0; i < model->nparts; i++) {
        part = &((ModelPart *)model->buf)[i];
        if (part->group == -1) {
            continue;
        }
        if (part->group == 0) {
            continue;
        }
        if (D_0023BCC8 < 0x100) {
            SORTED.obj = o;
            SORTED.model = model;
            SORTED.part = i;
            xf = &anim->alphaXf[i];
            SORTED.m = *(Mat44 *)((FlBone **)body->blocks)[xf->bone];
            flvecApplyMat33(pos, xf->v, (f32 *)&SORTED.m);
            pos[0] += SORTED.m.m[3][0];
            pos[1] += SORTED.m.m[3][1];
            pos[2] += SORTED.m.m[3][2];
            SORTED.m.m[3][0] = pos[0];
            SORTED.m.m[3][1] = pos[1];
            SORTED.m.m[3][2] = pos[2];
            pos[3] = 1.0f;
            if (anim->env <= i && i < anim->env + anim->nenv) {
                SORTED.env = 1;
                get_env_map_offsets(o->pos, &o->unk90, ((FlBone **)body->blocks)[3]->local[0], &SORTED.envU,
                              &SORTED.envV);
            } else {
                SORTED.env = 0;
                SORTED.unk58 = 0;
                SORTED.envV = 0;
                SORTED.envU = 0;
            }
            DrawCb_AddByCameraDistance(draw_sorted_part, &SORTED, pos);
            D_0023BCC8++;
        }
    }
}
#pragma pop

#define OBJ_COLOR(o) ((o)->color[2] | ((o)->color[1] << 8 | ((o)->color[3] << 24 | (o)->color[0] << 16)))

/* Draws one object by its kind: players, NPCs and enemies through their model parts (with their lights), the
   room and items through their own routines, and objects with their own model (type 10) through
   draw_own_model_object.
   File 1 only. */
void func_00341EB0(void *obj) {
    DrawObjFull *o = obj;
    f32 m[4];
    AnimEntry *anim = NULL;
    AnimEntry *tbl;

    switch (o->type) {
    case 0:
        flmatGetTrans(m, (void *)o->model->unk82C);
        select_top_two_eligible_lights(m, o->floorSubKind);
        if (o->form == 1) {
            anim = &D_003559A0[o->character];
        }
        Model_DrawParts(o, o->unkF4, anim, NULL, o->fadeColor);
        break;
    case 1:
        flmatGetTrans(m, (void *)o->model->unk82C);
        select_top_two_eligible_lights(m, o->floorSubKind);
        if (o->form == 1) {
            anim = &D_00355A40[o->npcModel];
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
            tbl = D_00356850[o->kind];
        } else {
            tbl = D_0034F680[o->kind];
        }
        anim = &tbl[o->virusHold3];
        switch (o->kind) {
        case 0x11:
            CrowdProp_DrawSwayGroup(o, o->virusHold3, anim);
            break;
        case 0x16:
            Model_DrawParts(o, o->unkF4, anim, (void (*)(void *, s32))D_005E4800, OBJ_COLOR(o));
            break;
        case 0x1B:
            Model_DrawParts(o, o->unkF4, anim, (void (*)(void *, s32))D_005A04C0, OBJ_COLOR(o));
            break;
        case 0x25:
            LowZombie_DrawCrowd(o, o->virusHold3, anim);
            break;
        default:
            Model_DrawParts(o, o->unkF4, anim, NULL, OBJ_COLOR(o));
            break;
        }
        break;
    case 3:
        return;
    case 4:
        draw_room_parts(o);
        break;
    case 5:
        return;
    case 6:
        return;
    case 10:
        draw_own_model_object(o);
        break;
    case 8:
        select_top_two_eligible_lights((f32 *)o->unk200, o->unk241);
        func_003424B0(o);
        break;
    case 13:
        return;
    }
}

/* Drawing the room: every shown part of every group with its matrix and textures. */

extern Mat44 D_0035C7D0;

/* Resets the texture matrix (render state 0x19) to the identity. The world matrix is state 0x1A.
   Both games. */
void reset_texture_matrix(void) {
    flmatInit(&D_0035C7D0);
    flSetRenderState(0x19, (u32)&D_0035C7D0);
}
void scan_sixty_four_auxiliary_lights(f32 *v, s32 group);
/* Sets the render states a room part is drawn with: its blend, fog and lighting values, and a's value as the tint
   (-1 without a).
   Both games. */
void apply_part_render_state(RoomPart *p, s32 *a) {
    flSetRenderState(0x5E, (u32)(p->unk89 | (p->unk8A << 4)));
    flSetRenderState(0xD, (u32)(p->unk8B << 10));
    if (p->unk8D) {
        flSetRenderState(0x5F, 2);
        flSetRenderState(0x60, 0xFF);
    } else {
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
    }
    if (a != NULL) {
        flSetRenderState(0x67, (u32)*a);
    } else {
        flSetRenderState(0x67, (u32)-1);
    }
    flSetRenderState(0x63, (u32)(p->unk8C << 16));
    flSetRenderState(0x6C, (u32)p->unk8F);
}

/* A room's model slot (at 0x60 in Room): texture slots and parts, as in Slot1468. */
typedef struct {
    u8 unk0[8];
    u16 texId[0x400];   /* 0x008 */
    RoomPart *parts;    /* 0x808 */
} RoomModel;

/* Draws a room's shown parts, group by group, each lit at its group's place, with its textures and
   through its own matrix (or the override pointer's), moved by the room's offset.
   Both games. */
void draw_room_parts(void *obj) {
    Room *r = obj;
    RoomModel *model;
    s32 g;
    s32 j;
    s32 k;
    s32 part;
    u8 *first;
    u8 *count;
    RoomPart *p;
    Mat44 m;

    if (r->visible == 0) {
        return;
    }
    model = (RoomModel *)&r->unk20[0x40];
    reset_texture_matrix();
    for (g = 0; g < r->nGroups; g++) {
        scan_sixty_four_auxiliary_lights((f32 *)&D_00470090.groupPos[g], D_00470090.groupArg[g]);
        first = &r->groupFirst[g];
        count = &r->groupCount[g];
        for (j = 0; j < *count; j++) {
            part = *first + j;
            if (!(r->partFlags[part] & 1) || (r->partFlags[part] & 0x80)) {
                continue;
            }
            p = &model->parts[part];
            if (p->model == -1 || p->model == 0) {
                continue;
            }
            if ((r->mtxOverride[part >> 5] & (1 << (part & 0x1F))) && r->partMtxPtr[part] != NULL) {
                m = *r->partMtxPtr[part];
            } else {
                m = r->partMtx[part];
            }
            flmatAddTrans2(&m, D_00470090.offset);
            flSetRenderState(0x1A, (u32)&m);
            if (model->parts[part].unk88 != 0) {
                apply_part_render_state(&model->parts[part], &r->unk920[part]);
            }
            for (k = 0; k < model->parts[part].nTex; k++) {
                flSetRenderState((u8)(k + 0x3A), (u32)gMaterials[model->texId[model->parts[part].tex[k]]]);
            }
            flExecuteClay(model->parts[part].model, 0);
        }
    }
}

extern u8 D_003AEF74[];         /* (GAME.BIN) */
extern u8 D_0048AEA0[];
extern u8 D_0048AEA1[];
extern u8 D_0048AEA3[];
#ifdef PLATFORM_PC
s8 func_005902F0(f32 *pos, s8 range);
#else
s32 func_005902F0(f32 *pos, s8 range);  /* as the original declared it here (s8 in GAME.BIN) */
#endif
void choose_actor_auxiliary_geometry(DrawObjFull *o);
#ifdef VERSION_F2
s32 Camera_IsPointInRangeLongReach(f32 *pos, s8 range, s32 alive);  /* (File 2, GAME.BIN) */
#endif

/* An object's shadow, unless a debug switch or the camera says otherwise.
   Both games. */
void draw_object_shadow(void *obj) {
    DrawObjFull *o = obj;

    if (!(o->active & o->visible) || o->castsShadow == 0) {
        goto end;
    }
    if (disabled_feature_query_zero(0x14) != 0 && o->kind == 0) {
        goto end;
    }
    if (disabled_feature_query_zero(0x15) != 0 && o->kind == 1) {
        goto end;
    }
    if (disabled_feature_query_zero(0x19) != 0 && o->kind == 2) {
        goto end;
    }
    if (disabled_feature_query_zero(0x1A) != 0 && o->kind == 3) {
        goto end;
    }
    if (o->type == 0) {
        if (o->kind == D_003AEF74[0]) {
            if (D_0048AEA0[0] != 0) {
                goto end;
            }
        } else {
            if (D_0048AEA1[0] != 0) {
                goto end;
            }
            if (func_005902F0(o->pos, 1) != 0) {
                goto end;
            }
        }
    } else if (D_0048AEA3[0] != 0 || func_005902F0(o->pos, 1) != 0) {
        goto end;
    }
    choose_actor_auxiliary_geometry(o);
end:
    return;
}

#include "enemy.h"
extern u8 D_0048AEA2[];         /* the enemies' shadows are off */

/* An enemy's shadow, unless switched off or out of its draw distance.
   Both games. */
void draw_enemy_shadow(void *obj) {
    DrawObjFull *o = obj;

    if (o != NULL && o->active != 0 && o->visible != 0 && o->castsShadow != 0 && D_0048AEA2[0] == 0 &&
#ifdef VERSION_F2
        Camera_IsPointInRangeLongReach(o->pos, gThingKinds[o->kind].defs[o->form].unkC, o->hp > 0) == 0) {
#else
        func_005902F0(o->pos, gThingKinds[o->kind].defs[o->form].unkC) == 0) {
#endif
        choose_actor_auxiliary_geometry(o);
    }
}

#include "effect.h"

void set_blend_mode(s32 a, s32 b);
extern f32 gCameraPos[3];       /* the camera */

void build_zyx_rotation_matrix(s32 rx, s32 ry, s32 rz, Mat44 *m);
extern Mat44 gViewMatrix;        /* the camera's view matrix */

#pragma push
#pragma optimize_for_size on
/* Turns n points about center by the three angles (0x10000 per turn); with camera set, relative to the
   view.
   match: needs `optimize_for_size on` to reproduce the original's code.
   Both games. */
void Points_RotateAboutCenter(Vec3 *pts, const Vec3 *center, s32 n, const f32 *angles, s32 camera) {
    f32 out[4];
    f32 d[4];
    Mat44 rot;
    Mat44 base;
    s32 i;

    if (camera != 0) {
        flmatInvert(&base, &gViewMatrix);
    } else {
        flmatInit(&base);
    }
    flmatInit(&rot);
    build_zyx_rotation_matrix((u16)(u32)angles[0], (u16)(u32)angles[1], (u16)(u32)angles[2], &rot);
    flmatMul2(&rot, &base);
    for (i = 0; i < n; i++, pts++) {
        d[0] = pts->x - center->x;
        d[1] = pts->y - center->y;
        d[2] = pts->z - center->z;
        flvecApplyMat33(out, d, (f32 *)&rot);
        pts->x = out[0] + center->x;
        pts->y = out[1] + center->y;
        pts->z = out[2] + center->z;
    }
}
#pragma pop

void emit_float_screen_sprite(void *p);
void emit_float_textured_sprite(void *p);
void project_and_emit_flat_sprite(void *p);
void project_and_emit_textured_sprite(void *p);
void project_textured_triangle_packet(void *p);
void func_003419E0(void *p);
void SetFilterMode(s32 mode);
s32 rescache_lookup_current(s32 id);
s32 flReloadTexture(s32 n, s32 *handles);

/* Draws the picture p, textured with resource tex when its kind is 2 or 3.
   Both games. */
void draw_picture_with_texture(u8 *p, s32 tex) {
    s32 h[1];

    SetFilterMode((p[0] & 0x20) / 32);
    if (p[1] != 0) {
        set_blend_mode(4, 1);
    } else {
        set_blend_mode(4, 5);
    }
    if (p[0] & 4) {
        func_003419E0(p);
        project_textured_triangle_packet(p + 8);
        return;
    }
    switch (p[0] & 3) {
    case 0:
        emit_float_screen_sprite(p + 8);
        break;
    case 1:
        project_and_emit_flat_sprite(p + 8);
        break;
    case 2:
        h[0] = rescache_lookup_current(tex);
        if (h[0] != 0) {
            flReloadTexture(1, h);
            flSetRenderState(4, h[0]);
            emit_float_textured_sprite(p + 8);
        }
        break;
    case 3:
        h[0] = rescache_lookup_current(tex);
        if (h[0] != 0) {
            flReloadTexture(1, h);
            flSetRenderState(4, h[0]);
            if (p[0] & 0x10) {
                project_textured_triangle_packet(p + 8);
            } else {
                project_and_emit_textured_sprite(p + 8);
            }
        }
        break;
    }
}

void func_00345E50(DrawCb *cb);
void Points_RotateAboutCenter(Vec3 *pts, const Vec3 *center, s32 n, const f32 *angles, s32 world);
f32 truncate_float(f32 x);
void *memcpy(void *dst, const void *src, u32 n);
void set_blend_mode(s32 a, s32 b);
s32 DrawCb_AddByDistance(void *fn, void *arg, f32 dist);
void PointToPoint(f32 *out, const f32 *a, const f32 *b);
void Vec3_AddScaledDirection(f32 s, const f32 *dir, const f32 *p, f32 *out);

/* Queues a light or shadow object's drawing (func_00345E50) unless flag 0x8000: flat ones by depth, the
   others by place, with flag 0x800 pushed out toward the camera by unk234.
   Both games. */
void Effect_QueuePictureDraw(Obj250L *o) {
    f32 dir[3];
    f32 pos[4];

    if (o->flags & 0x8000) {
        return;
    }
    switch (o->flags & 3) {
    case 0:
    case 2:
        o->unk1E4[0] = o->pos.x;
        o->unk1E4[1] = o->pos.y;
        o->unk1E4[2] = o->pos.z;
        DrawCb_AddByDistance(func_00345E50, o, o->pos.z);
        break;
    case 1:
    case 3:
        if (o->flags & 0x800) {
            PointToPoint(dir, gCameraPos, &o->pos.x);
            Vec3_AddScaledDirection((f32)(u32)o->unk234, dir, &o->pos.x, o->unk1E4);
            pos[0] = o->unk1E4[0];
            pos[1] = o->unk1E4[1];
            pos[2] = o->unk1E4[2];
        } else {
            pos[0] = o->unk1E4[0] = o->pos.x;
            pos[1] = o->unk1E4[1] = o->pos.y;
            pos[2] = o->unk1E4[2] = o->pos.z;
        }
        pos[3] = 1.0f;
        DrawCb_AddByCameraDistance(func_00345E50, o, pos);
        break;
    }
}

/* One frame of a picture effect's strip: its texture, size in pixels and texture corners. */
typedef struct PictureFrame {
    s32 tex;            /* 0x00 */
    s32 w;              /* 0x04 */
    s32 h;              /* 0x08 */
    f32 u0;             /* 0x0C */
    f32 v0;             /* 0x10 */
    f32 u1;             /* 0x14 */
    f32 v1;             /* 0x18 */
    u32 flags;          /* 0x1C: bits 0-1 anchor across, 2-3 anchor down, 0x10 mirrored, 0x20 upside down */
} PictureFrame;

/* What draw_picture_with_texture draws: a kind byte, then the corners in the form that kind wants. */
typedef struct PicturePacket {
    u8 kind;            /* 0x00 */
    u8 blend;           /* 0x01 */
    u16 tex;            /* 0x02 */
    f32 depth;          /* 0x04 */
    union PictureBody {
        struct {
            f32 v[8];
            u32 colour;
            f32 uv[4];
        } screen;
        struct {
            Vec3 a;
            Vec3 b;
            u32 colour;
            f32 uv[4];
        } world;
        struct {
            Vec3 p[3];
            u32 colour[3];
            f32 uv[6];
        } tri;
        u8 pad[0x48];
    } u;
} PicturePacket;

void func_00345E50(DrawCb *cb) {
    Vec3 a;
    Vec3 b;
    Vec3 center;
    f32 angles[3];
    Mat44 m;
    PicturePacket buf[2];
    Vec3 pts[4];
    PicturePacket *pic;
    union PictureBody *body;
    PictureFrame *fr;
    u32 colour;
    s32 n;
    s32 i;
    Obj250L *o;
    u32 frFlags;
    u32 flags;
    f32 flip;
    f32 sx;
    f32 sy;
    f32 r;
    f32 g;
    f32 bl;
    f32 al;
    s32 turned;
    s32 world;
    u8 kind;

    pic = buf;
    o = cb->arg;
    fr = (PictureFrame *)o->unk1F8;
    fr += o->unk30;
    buf[0].tex = fr->tex;
    buf[0].depth = o->pos.z;
    buf[0].kind = o->flags & 0x1F;
    buf[0].kind |= 0x20;
    n = 1;
    if (o->flags & 0x400) {
        pic->blend = 1;
    } else {
        pic->blend = 0;
    }
    kind = pic->kind;
    if ((kind & 1) == 0) {
        flip = 1.0f;
    } else {
        flip = -1.0f;
    }
    flags = o->flags;
    if (flags & 0x100) {
        sx = o->velocity[0];
        sy = o->velocity[1];
    } else {
        sy = sx = 1.0f;
    }
    frFlags = fr->flags;
    switch (frFlags & 3) {
    case 0:
    case 1:
        if (frFlags & 0x10) {
            a.x = o->unk1E4[0] - (f32)fr->w * sx;
            b.x = o->unk1E4[0];
        } else {
            a.x = o->unk1E4[0];
            b.x = a.x + (f32)fr->w * sx;
        }
        break;
    case 2: {
        f32 w = (f32)fr->w * sx;

        a.x = o->unk1E4[0] - w / 2.0f;
        b.x = a.x + w;
        break;
    }
    case 3:
        if (frFlags & 0x10) {
            a.x = o->unk1E4[0];
            b.x = a.x + (f32)fr->w * sx;
        } else {
            a.x = o->unk1E4[0] - (f32)fr->w * sx;
            b.x = o->unk1E4[0];
        }
        break;
    }
    switch ((s32)(frFlags & 0xC) >> 2) {
    case 0:
    case 1:
        if (frFlags & 0x20) {
            a.y = o->unk1E4[1] + flip * (-1.0f * ((f32)fr->h * sy));
            b.y = o->unk1E4[1];
        } else {
            a.y = o->unk1E4[1];
            b.y = a.y + flip * ((f32)fr->h * sy);
        }
        break;
    case 2: {
        f32 h = (f32)fr->h * sy;

        a.y = o->unk1E4[1] + flip * (-1.0f * (h / 2.0f));
        b.y = a.y + flip * h;
        break;
    }
    case 3:
        if (frFlags & 0x20) {
            a.y = o->unk1E4[1];
            b.y = a.y + flip * ((f32)fr->h * sy);
        } else {
            a.y = o->unk1E4[1] + flip * (-1.0f * ((f32)fr->h * sy));
            b.y = o->unk1E4[1];
        }
        break;
    }
    a.z = b.z = o->unk1E4[2];
    if (flags & 0x40) {
        r = o->unk_208;
        g = o->unk20C;
        bl = o->unk210;
    } else {
        bl = g = r = 1.0f;
    }
    if (flags & 0x80) {
        al = o->unk214;
    } else {
        al = 1.0f;
    }
    colour = ((u32)(255.0f * al) << 24) | ((((u32)(255.0f * r) << 16) | ((u32)(255.0f * g) << 8)) | (u32)(255.0f * bl));
    switch (kind & 3) {
    case 0: {
        union PictureBody *q = &pic->u;

        q->screen.v[0] = truncate_float(a.x);
        q->screen.v[1] = truncate_float(a.y);
        q->screen.v[2] = a.z;
        q->screen.v[3] = 1.0f;
        q->screen.v[4] = truncate_float(b.x);
        q->screen.v[5] = truncate_float(b.y);
        q->screen.v[6] = b.z;
        q->screen.v[7] = 1.0f;
        q->screen.colour = colour;
        break;
    }
    case 1:
        pic->u.world.a = a;
        pic->u.world.b = b;
        pic->u.world.colour = colour;
        break;
    case 2: {
        union PictureBody *q = &pic->u;
        f32 u0;
        f32 u1;
        f32 v0;
        f32 v1;

        q->screen.v[0] = truncate_float(a.x);
        q->screen.v[1] = truncate_float(a.y);
        q->screen.v[2] = a.z;
        q->screen.v[3] = 1.0f;
        q->screen.v[4] = truncate_float(b.x);
        q->screen.v[5] = truncate_float(b.y);
        q->screen.v[6] = b.z;
        q->screen.v[7] = 1.0f;
        q->screen.colour = colour;
        if (fr->flags & 0x10) {
            u0 = fr->u1;
            u1 = fr->u0;
        } else {
            u0 = fr->u0;
            u1 = fr->u1;
        }
        if (fr->flags & 0x20) {
            v0 = fr->v1;
            v1 = fr->v0;
        } else {
            v0 = fr->v0;
            v1 = fr->v1;
        }
        q->screen.uv[0] = u0;
        q->screen.uv[1] = v0;
        q->screen.uv[2] = u1;
        q->screen.uv[3] = v1;
        break;
    }
    case 3: {
        f32 u0;
        f32 u1;
        f32 v0;
        f32 v1;

        if (frFlags & 0x10) {
            u0 = fr->u1;
            u1 = fr->u0;
        } else {
            u0 = fr->u0;
            u1 = fr->u1;
        }
        if (frFlags & 0x20) {
            v0 = fr->v1;
            v1 = fr->v0;
        } else {
            v0 = fr->v0;
            v1 = fr->v1;
        }
        if (flags & 0x200) {
            u0 += ((f32 *)o->unk218)[0];
            u1 += ((f32 *)o->unk218)[0];
            v0 += ((f32 *)o->unk218)[1];
            v1 += ((f32 *)o->unk218)[1];
        }
        turned = 0;
        if ((flags & 0x800) && !(flags & 0x10)) {
            o->flags |= 0x10;
            turned = 1;
            o->unk_94 = 0;
            o->unk92 = 0;
            *(s16 *)o->unk90 = 0;
        }
        if ((o->flags & 0x10) || turned) {
            body = &pic->u;
            center.x = o->unk1E4[0];
            center.y = o->unk1E4[1];
            center.z = o->unk1E4[2];
            pts[0] = a;
            pts[1] = b;
            pts[1].y = a.y;
            pts[2] = a;
            pts[2].y = b.y;
            pts[3] = b;
            world = o->flags & 0x800;
            angles[0] = *(s16 *)o->unk90;
            angles[1] = o->unk92;
            angles[2] = o->unk_94;
            Points_RotateAboutCenter(pts, &center, 4, angles, world);
            body->tri.p[0] = pts[0];
            body->tri.p[1] = pts[1];
            body->tri.p[2] = pts[2];
            body->tri.colour[0] = body->tri.colour[1] = body->tri.colour[2] = colour;
            body->tri.uv[0] = u0;
            body->tri.uv[1] = v0;
            body->tri.uv[2] = u1;
            body->tri.uv[3] = v0;
            body->tri.uv[4] = u0;
            body->tri.uv[5] = v1;
            memcpy(pic + 1, pic, sizeof(PicturePacket));
            pic++;
            n++;
            pic->u.tri.p[0] = pts[1];
            pic->u.tri.p[1] = pts[2];
            pic->u.tri.p[2] = pts[3];
            pic->u.tri.uv[0] = u1;
            pic->u.tri.uv[1] = v0;
            pic->u.tri.uv[2] = u0;
            pic->u.tri.uv[3] = v1;
            pic->u.tri.uv[4] = u1;
            pic->u.tri.uv[5] = v1;
        } else {
            pic->u.world.a = a;
            pic->u.world.b = b;
            pic->u.world.colour = colour;
            pic->u.world.uv[0] = u0;
            pic->u.world.uv[1] = v0;
            pic->u.world.uv[2] = u1;
            pic->u.world.uv[3] = v1;
        }
        break;
    }
    }
    flmatInit(&m);
    flSetRenderState(0x1A, (u32)&m);
    for (i = 0; i < n; i++) {
        draw_picture_with_texture((u8 *)&buf[i], pic->tex);
    }
    set_blend_mode(4, 5);
    SetFilterMode(1);
}

/* Screen effects: a GS packet built in the frame's scratch area and sent straight to the GS. */

typedef struct {
    s32 obj;
    f32 x;
    f32 y;
    f32 z;
} EffectReq;

extern s16 D_0023BCE0;
extern s16 D_0023BCE4;
extern s16 D_0023BCE8;
extern s16 D_0023BCEC;
extern u32 D_0023BCF0;
extern u32 D_0023BCF4;          /* the packet's start */
extern u32 D_0023BCF8;          /* where the packet ends so far */
extern EffectReq D_0035C8D0[];
extern f32 D_0035C8C0[4];
extern u32 flSystemRenderOperation;

void open_shadow_packet(void);
s32 draw_drop_shadow(DrawObjFull *o);
void func_00348880(u32 a);
s32 flPS2DmaAddQueue(u32 entry, DmaQueue *q);
s32 flPS2SendRenderState_ALPHA(s32 flags, s32 ctx);
extern u16 D_003062CC[];          /* (Scene) */

void compute_shadow_normals(void *obj);
extern f32 D_003062C0[3];       /* (Scene) */

#ifndef VERSION_F2
/* Makes obj's shadow normals, then queues its shadow at D_003062C0 (func_003479E0 draws the frame's); 0 when 0x10
   are queued.
   File 1 only. */
s32 queue_drop_shadow(void *obj) {
    compute_shadow_normals(obj);
    if (D_0023BCD4 < 0x10) {
        D_0035C8D0[D_0023BCD4].obj = (s32)obj;
        D_0035C8D0[D_0023BCD4].x = D_003062C0[0];
        D_0035C8D0[D_0023BCD4].y = D_003062C0[1];
        D_0035C8D0[D_0023BCD4].z = D_003062C0[2];
        D_0023BCD4++;
        return 1;
    }
    return 0;
}
#endif

/* The drop shadows queued this frame, each drawn for its object at its point. */
#define DRAW_EFFECT_REQS()                          \
    for (i = 0; i < D_0023BCD4; i++) {              \
        e = &D_0035C8D0[i];                         \
        obj = e->obj;                               \
        if (obj != 0) {                             \
            e->obj = 0;                             \
            D_0035C8C0[0] = e->x;                   \
            D_0035C8C0[1] = e->y;                   \
            D_0035C8C0[2] = e->z;                   \
            D_0035C8C0[3] = 1.0f;                   \
            draw_drop_shadow((DrawObjFull *)obj);      \
        }                                           \
    }

/* Ends the packet begun at start (a DMA tag, VIF NOPs and a GIF tag over what was added) and queues it. */
#define SEND_EFFECT_PACKET()                                                            \
    if (D_0023BCF4 < D_0023BCF8) {                                                      \
        n = (s32)(D_0023BCF8 - D_0023BCF4) / 16 - 1;                                    \
        ((u64 *)D_0023BCF4)[0] = (u32)((n + 0x70000000) | 0x80000000);                  \
        ((u32 *)D_0023BCF4)[2] = 0x13000000;                                            \
        ((u32 *)D_0023BCF4)[3] = n | 0x50000000;                                        \
        ((u64 *)D_0023BCF4)[2] = (u32)(n - 1) | (0x8000 | ((u64)0x10000000 << 32));     \
        ((u64 *)D_0023BCF4)[3] = 0xE;                                                   \
        flPS2DmaAddQueue(start & 0x0FFFFFFF, &flPs2VIF1Control);                        \
        flPS2SendRenderState_ALPHA(flSystemRenderOperation, 2);                         \
    }

#ifdef VERSION_F2
extern s32 D_002821A4[];        /* (nonzero: nothing is drawn) */
extern s32 D_0024B004;          /* which of File 2's two packet areas this frame builds in */
void func_003479A0(void);

/* Once a frame: draws the queued drop shadows into a packet of their own and queues it. File 2 builds it in one
   of two areas in turn, and in in-game state 2 draws with nothing queued too.
   File 2 only. */
void func_003479E0(void) {
    s16 i;
    u32 start;
    EffectReq *e;
    s32 obj;
    s32 n;

    if (gOptions.unk45 == 1 && D_002821A4[0] == 0) {
        if (gOptions.unk10[2] != 0) {
            D_0024B004 = 0;
            func_003479A0();
            return;
        }
        if (gGame.state == 2 || D_0023BCD4 != 0) {
            if (gGame.state != 4 || (u32)gGame.step > 1) {
                flSetRenderState(0x63, 0x10000);
                D_0023BCE8 = 0x1C0;
                D_0023BCE4 = 0;
                D_0023BCE0 = 0;
                D_0023BCEC = flPs2State.width;
                D_0023BCF8 = D_0023BCF0 = D_0023BCF4 = gOptions.workMemory + ((u32)D_0024B004 << 18);
                start = D_0023BCF4;
                if (D_0023BCD4 != 0) {
                    open_shadow_packet();
                    DRAW_EFFECT_REQS();
                    D_0023BCD4 = 0;
                    func_00348880(D_003062CC[0]);
                } else if (gGame.state == 2) {
                    open_shadow_packet();
                    func_00348880(D_003062CC[0]);
                }
                SEND_EFFECT_PACKET();
            }
            D_0024B004 ^= 1;
            D_0023BCD4 = 0;
        }
    }
}
#else
/* Once a frame: draws the queued drop shadows into a packet of their own and queues it.
   File 1 only. */
void func_003479E0(void) {
    s16 i;
    u32 start;
    EffectReq *e;
    s32 obj;
    s32 n;

    if (gOptions.unk45 != 1) {
        return;
    }
    flSetRenderState(0x63, 0x10000);
    D_0023BCE8 = 0x1C0;
    D_0023BCE4 = 0;
    D_0023BCE0 = 0;
    D_0023BCEC = flPs2State.width;
    /* match: the shift unsigned, so unk4C is loaded first */
    D_0023BCF8 = D_0023BCF0 = D_0023BCF4 = gOptions.workMemory + ((u32)flPs2State.dispBuffer << 18);
    start = D_0023BCF4;
    if (D_0023BCD4 != 0) {
        open_shadow_packet();
        DRAW_EFFECT_REQS();
        D_0023BCD4 = 0;
        func_00348880(D_003062CC[0]);
    }
    SEND_EFFECT_PACKET();
}
#endif

extern u16 D_003065E6[];        /* a GS buffer's address (movie.c) */

/* Writes one GS register (A+D data, then its number) at the end of the packet.
   Both games. */
static inline void PutGsReg(u64 data, u64 reg) {
    ((u64 *)D_0023BCF8)[0] = data;
    ((u64 *)D_0023BCF8)[1] = reg;
    D_0023BCF8 += 0x10;
}

/* Opens the shadow packet (its two tags are filled by SEND_EFFECT_PACKET): draws into the buffer at
   D_003065E6 and clears it with a full screen sprite.
   Both games. */
void open_shadow_packet(void) {
    s32 w;
    s32 x0;
    s32 x1;

#ifdef VERSION_F2
    /* match: File 2 tests the buffer through gOptions (+0x66 is D_003065E6), so it is loaded again below. */
    if (((u16 *)&gOptions)[0x66 / 2] == 0) {
        return;
    }
#endif
    w = flPs2State.width;
    D_0023BCF8 += 0x20;
    PutGsReg(0, 0x45);                  /* DTHE */
    PutGsReg(1, 0x46);                  /* COLCLAMP */
    PutGsReg((u64)((u32)D_003065E6[0] >> 5) | ((u64)(w / 64) << 16) | (0xA << 24), 0x4C);  /* FRAME_1 */
    PutGsReg((u64)(flPs2State.zbp >> 5) | (0x30 << 24) | ((u64)1 << 32), 0x4E);            /* ZBUF_1 */
    PutGsReg(0x30000, 0x47);            /* TEST_1 */
    PutGsReg(6, 0);                     /* PRIM: a sprite */
    PutGsReg(0x80808080 | ((u64)0x80 << 32), 1);                                           /* RGBAQ */
    x0 = (0x800 - w / 2) * 16;
    x1 = (0x800 + w / 2) * 16;
    PutGsReg(x0 | (((u64)0x7200 << 16) | ((u64)0x80000000 << 32)), 4);                     /* XYZF2 */
    PutGsReg(x1 | (((u64)0x8E00 << 16) | ((u64)0x80000000 << 32)), 4);
    PutGsReg(0x70000, 0x47);            /* TEST_1 */
}

/* Lays the frame's shadow buffer over the picture: draws two grey sprites over the shadow area (one blend each way),
   then draws the shadow buffer (the texture at D_003065E6) as a sprite over the frame buffer on screen, blended
   by alpha, with dithering in 16-bit modes; then puts the Z buffer and the depth test back.
   Both games. */
void func_00348880(u32 alpha) {
    s32 w;
    s32 psm;
    s32 tw;
    s32 half;
    u64 xy1;
    u32 fbp;
    u64 xy0;
    s32 y0;
    s32 y1;
    s32 x1;
    s64 tbw;

#ifdef VERSION_F2
    if (((u16 *)&gOptions)[0x66 / 2] == 0) {
        return;
    }
#endif
    w = flPs2State.width;
    tw = 10;
    if (w == 512) {
        tw = 9;
        psm = 0;
    } else {
        psm = 10;
    }
    PutGsReg(0x30000, 0x47);            /* TEST_1 */
    PutGsReg(0x46, 0);                  /* PRIM: a blended sprite */
    PutGsReg(1, 0x46);                  /* COLCLAMP */
    PutGsReg(0x68 | ((u64)0x80 << 32), 0x42);   /* ALPHA_1 */
    PutGsReg(0x404040, 1);              /* RGBAQ */
    half = w / 2;
    xy0 = ((u64)(((y0 = D_0023BCE8) + 0x720) * 16) << 16) | ((0x800 - half + D_0023BCEC) * 16)
          | ((u64)0x80000000 << 32);
    PutGsReg(xy0, 4);                   /* XYZF2 */
    x1 = D_0023BCE4;
    y1 = D_0023BCE0;
    xy1 = ((0x800 - (half - 1) + x1) * 16) | ((u64)((y1 + 0x721) * 16) << 16) | ((u64)0x80000000 << 32);
    PutGsReg(xy1, 4);
    PutGsReg(0xA1 | ((u64)0x80 << 32), 0x42);
    PutGsReg(0xC0C0C0, 1);
    PutGsReg(xy0, 4);
    PutGsReg(xy1, 4);
    if (flPs2State.dispBuffer == 0) {
        fbp = flPs2State.fbp[0];
    } else {
        fbp = flPs2State.fbp[1];
    }
    tbw = w / 64;
    PutGsReg((fbp >> 5) | (tbw << 16) | ((u64)psm << 24), 0x4C);     /* FRAME_1 */
    PutGsReg(0x156, 0);                 /* PRIM: a textured, blended sprite */
    PutGsReg((u64)D_003065E6[0] | (tbw << 14) | ((u64)10 << 20) | ((u64)tw << 26) | ((u64)9 << 30)
             | ((u64)1 << 34) | ((u64)1 << 35), 6);
    PutGsReg(0, 0x14);                  /* TEX1_1 */
    PutGsReg(0, 0x3F);                  /* TEXFLUSH */
    if (psm == 10) {
        PutGsReg(1, 0x45);              /* DTHE */
    }
    PutGsReg(0x62 | ((u64)alpha << 32), 0x42);  /* ALPHA_1 */
    PutGsReg((D_0023BCEC * 16 + 8) | ((u64)(y0 * 16 + 8) << 16), 3); /* UV */
    PutGsReg(xy0, 4);
    PutGsReg((x1 * 16 + 8) | ((u64)(y1 * 16 + 8) << 16), 3);
    PutGsReg(((0x800 - w / 2 + x1) * 16 + 8) | ((u64)((y1 + 0x720) * 16 + 8) << 16) | ((u64)0x80000000 << 32), 4);
    if (psm == 10) {
        PutGsReg(1, 0x45);
    }
    PutGsReg((u64)(flPs2State.zbp >> 5) | 0x30000000, 0x4E);    /* ZBUF_1 */
    PutGsReg(0x7000F, 0x47);            /* TEST_1 */
}

/* One of a model's 19 drop shadow parts: its bone, and its strips of 13 points in the model's table. */
typedef struct {
    u16 bone;           /* 0x0 */
    u16 nstrips;        /* 0x2 */
    u16 first;          /* 0x4 */
} ShadowPart;

/* A point of a shadow strip. */
typedef struct {
    f32 v[3];
} ShadowPoint;

/* A model, as far as its drop shadow reads it. */
typedef struct {
    u8 unk0[0x820];
    FlBone *bone[(0x1460 - 0x820) / 4];     /* 0x0820 */
    ShadowPart *parts;                      /* 0x1460 */
    ShadowPoint *points;                    /* 0x1464 */
} ShadowModel;

extern f32 D_0035D150[4];       /* the face's normal */
extern f32 D_0035D160[4];       /* its edges */
extern f32 D_0035D170[4];
extern f32 D_0035D2D0[4];       /* its corners */
extern f32 D_0035D2E0[4];
extern f32 D_0035D2F0[4];
void sceVu0OuterProduct(f32 *d, f32 *a, f32 *b);
void sceVu0Normalize(f32 *d, f32 *s);

/* The drop shadow's normals: at each of a strip's first four points, the normal of the face from it to the
   point 4 on and the next of the four, stored 8 points on.
   Both games. */
void compute_shadow_normals(void *obj) {
    DrawObjFull *o = obj;
    s32 i;              /* match: this declaration order. */
    ShadowPart *parts;
    s32 j;
    s32 k;
    s32 n;
    s32 base;
    u16 *nstrips;
    ShadowPoint *points;
    ShadowPoint *a;
    ShadowPoint *b;

    parts = (*(ShadowModel **)&o->model)->parts;
    points = (*(ShadowModel **)&o->model)->points;
#ifdef VERSION_F2
    if (parts == NULL || points == NULL) {
        return;
    }
#endif
    for (i = 0; i < 19; i++) {
        nstrips = &parts[i].nstrips;
        if (*nstrips != 0) {
            base = parts[i].first;
            for (j = 0; j < *nstrips; base += 0xD, j++) {
                n = 0;
                for (k = 0; k < 4; k++) {
                    n++;
                    if (n == 4) {
                        n = 0;
                    }
                    a = &points[base + k];
                    b = &points[base + n];
                    D_0035D2D0[0] = a->v[0];
                    D_0035D2D0[1] = a->v[1];
                    D_0035D2D0[2] = a->v[2];
                    D_0035D2E0[0] = a[4].v[0];
                    D_0035D2E0[1] = a[4].v[1];
                    D_0035D2E0[2] = a[4].v[2];
                    D_0035D2F0[0] = b->v[0];
                    D_0035D2F0[1] = b->v[1];
                    D_0035D2F0[2] = b->v[2];
                    D_0035D160[0] = D_0035D2E0[0] - D_0035D2D0[0];
                    D_0035D160[1] = D_0035D2E0[1] - D_0035D2D0[1];
                    D_0035D160[2] = D_0035D2E0[2] - D_0035D2D0[2];
                    D_0035D170[0] = D_0035D2F0[0] - D_0035D2E0[0];
                    D_0035D170[1] = D_0035D2F0[1] - D_0035D2E0[1];
                    D_0035D170[2] = D_0035D2F0[2] - D_0035D2E0[2];
                    D_0035D160[3] = 1.0f;
                    D_0035D170[3] = 1.0f;
                    sceVu0OuterProduct(D_0035D150, D_0035D160, D_0035D170);
                    sceVu0Normalize(D_0035D150, D_0035D150);
                    a[8].v[0] = D_0035D150[0];
                    a[8].v[1] = D_0035D150[1];
                    a[8].v[2] = D_0035D150[2];
                }
            }
        }
    }
}


extern u8 *D_0023BD00;
extern u8 *D_0023BD10;
extern u8 D_0023BCD8[4];
extern f32 D_0023BCDC;
extern f32 D_00239E0C;          /* what a zero height counts as */
extern u8 flPS2VIEWPROJ[];
extern f32 D_0035C880[4][4];    /* the shadow matrix */
extern f32 D_0035D310[4][4];    /* the part's bone */
s32 func_00347D60(ShadowPoint *p);
void sceVu0DropShadowMatrix(f32 sm[4][4], f32 lv[4], f32 a, f32 b, f32 c, s32 mode);

/* Draws o's drop shadow from its model's parts; always 1.
   Both games. */
s32 draw_drop_shadow(DrawObjFull *o) {
    s32 i;
    s32 j;
    s32 k;
    ShadowPart *parts;
    f32 h;
    ShadowPoint *points;
    ShadowModel **model;

    parts = (*(ShadowModel **)&o->model)->parts;
    points = (*(ShadowModel **)&o->model)->points;
#ifdef VERSION_F2
    if (parts == NULL || points == NULL) {
        return 1;
    }
#endif
    D_0023BD10 = (u8 *)0x70003F40;
    D_0023BD00 = flPS2VIEWPROJ;
    D_0023BCD8[0] = 1;
    ((u64 *)D_0023BCF8)[0] = 0x68 | ((u64)0x80 << 32);
    ((u64 *)D_0023BCF8)[1] = 0x42;
    D_0023BCF8 += 0x10;
    ((u64 *)D_0023BCF8)[0] = 0x383838;
    ((u64 *)D_0023BCF8)[1] = 1;
    D_0023BCF8 += 0x10;
    h = (*(ShadowModel **)&o->model)->bone[0]->world[3][1] - 200.0f;
    model = (ShadowModel **)&o->model;
    if (h == 0.0f) {
        h = D_00239E0C;
    }
    D_0023BCDC = 1.0f / h;
    sceVu0DropShadowMatrix(D_0035C880, D_0035C8C0, 0.0f, D_0023BCDC, 0.0f, 0);
    for (i = 0; i < 19; i++) {
        u16 *n = &parts[i].nstrips;

        if (*n != 0) {
            k = parts[i].first;
            flmatCopy((Mat44 *)D_0035D310, (Mat44 *)(*model)->bone[parts[i].bone]);
            for (j = 0; j < *n; j++) {
                func_00347D60(&points[k]);
                k += 13;
            }
        }
    }
    return 1;
}

#include "shadow_volume.h"

#pragma push
/* match: built at optimization level 4 (the file is at level 3). */
#pragma optimization_level 4
/* Draws the shadow volume of one strip of 13 points (four on the bottom ring, four on the top ring, four side
   normals, the centre): picks the silhouette from the sides that face the light, drops each of its points onto the
   floor with the shadow matrix, and returns 0 (drawing nothing) when a point is behind the camera or off the screen.
   Else it sends the volume's sides as triangle strips and the caps as triangles, switching the blend between the
   front and back faces, and returns 1.
   match: built at optimization level 4 (the file is at level 3). The blend flag is an array (only [0] is used; the
   size is a guess): the compiler then reads it again after its store, as the original does. The first edge of the
   facing test (dx, dy) is in two locals that both loops use; written inside the sum, or in locals of one loop
   only, the compiler gives three of the points' addresses other registers. The strips' sum is worked out before
   the PRIM write and compared inside the test. The last screen test is two ifs.
   Both games. */
s32 func_00347D60(ShadowPoint *p) {
    s32 i;
    s32 bits;
    s32 v[4][4];
    u32 n;
    s8 *list;
    s8 *caps;
    s32 far;
    s8 k;
    u8 back;
    s32 d;
    s32 dx;
    s32 dy;

    far = -2;
    for (i = 0; i < 4; i++) {
        D_0035C840[i][0] = p[i + 8].v[0];
        D_0035C840[i][1] = p[i + 8].v[1];
        D_0035C840[i][2] = p[i + 8].v[2];
        D_0035C840[i][3] = 0.0f;
    }
    D_0035D2D0[0] = p[12].v[0];
    D_0035D2D0[1] = p[12].v[1];
    D_0035D2D0[2] = p[12].v[2];
    D_0035D2D0[3] = 0.0f;
    sceVu0MulMatrix(D_0035C840, D_0035D310, D_0035C840);
    sceVu0ApplyMatrix(D_0035D2D0, D_0035D310, D_0035D2D0);
    bits = 0;
    for (i = 0; i < 4; i++) {
        bits *= 2;
        if (sceVu0InnerProduct(D_0035C840[3 - i], D_0035C8C0) > 0.0f) {
            bits++;
        }
    }
    if (sceVu0InnerProduct(D_0035D2D0, D_0035C8C0) > 0.0f) {
        list = D_00358D80[bits].lit;
    } else {
        list = D_00358D80[bits].unlit;
    }
    caps = D_00358D80[bits].caps;
    n = D_00358D80[bits].count;
    for (i = 0; i < n; i++) {
        D_0035D2E0[0] = p[*list].v[0];
        D_0035D2E0[1] = p[*list].v[1];
        D_0035D2E0[2] = p[*list++].v[2];
        D_0035D2E0[3] = 1.0f;
        sceVu0ApplyMatrix(D_0035CB50[i], D_0035D310, D_0035D2E0);
        sceVu0ApplyMatrix(D_0035C9D0[i], D_0035C880, D_0035CB50[i]);
        sceVu0ApplyMatrix(((f32 (*)[4])D_0035D150)[i], (f32 (*)[4])D_0023BD10, D_0035CB50[i]);
        sceVu0ApplyMatrix(D_0035CE50[i], (f32 (*)[4])D_0023BD10, D_0035C9D0[i]);
        if (far < ((f32 (*)[4])D_0035D150)[i][2]) {
            far = ((f32 (*)[4])D_0035D150)[i][2];
        }
        if (far < D_0035CE50[i][2]) {
            far = D_0035CE50[i][2];
        }
    }
    if (far > -2.0f) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        sceVu0RotTransPers(D_0035CFD0[i], (f32 (*)[4])D_0023BD00, ((f32 (*)[4])D_0035D150)[i], 1);
        sceVu0RotTransPers(D_0035CCD0[i], (f32 (*)[4])D_0023BD00, D_0035CE50[i], 1);
        if (D_0035CFD0[i][0] < 0 || D_0035CFD0[i][0] > 0xFFFF) {
            return 0;
        }
        if (D_0035CFD0[i][1] < 0 || D_0035CFD0[i][1] > 0xFFFF) {
            return 0;
        }
        if (D_0035CCD0[i][0] < 0 || D_0035CCD0[i][0] > 0xFFFF) {
            return 0;
        }
        if (D_0035CCD0[i][1] < 0) {
            return 0;
        }
        if (D_0035CCD0[i][1] > 0xFFFF) {
            return 0;
        }
    }
    for (i = 0; i < n; i += 2) {
        v[0][0] = D_0035CFD0[i][0];
        v[0][1] = D_0035CFD0[i][1];
        v[0][2] = D_0035CFD0[i][2];
        v[0][3] = D_0035CFD0[i][3];
        v[1][0] = D_0035CCD0[i][0];
        v[1][1] = D_0035CCD0[i][1];
        v[1][2] = D_0035CCD0[i][2];
        v[1][3] = D_0035CCD0[i][3];
        v[2][0] = D_0035CFD0[i + 1][0];
        v[2][1] = D_0035CFD0[i + 1][1];
        v[2][2] = D_0035CFD0[i + 1][2];
        v[2][3] = D_0035CFD0[i + 1][3];
        v[3][0] = D_0035CCD0[i + 1][0];
        v[3][1] = D_0035CCD0[i + 1][1];
        v[3][2] = D_0035CCD0[i + 1][2];
        v[3][3] = D_0035CCD0[i + 1][3];
        dx = v[0][0] - v[1][0];
        dy = v[0][1] - v[1][1];
        d = dx * (v[0][1] - v[2][1]) - dy * (v[0][0] - v[2][0]);
        PutGsReg(0x44, 0);                  /* PRIM: triangle strip */
        if (D_0023BCD8[0] != (back = d < 0)) {
            D_0023BCD8[0] = back;
            if (D_0023BCD8[0] != 0) {
                PutGsReg(0x68 | ((u64)0x80 << 32), 0x42);   /* ALPHA_1 */
                PutGsReg(0x383838, 1);                      /* RGBAQ */
            } else {
                PutGsReg(0xA1 | ((u64)0x80 << 32), 0x42);
                PutGsReg(0x383838, 1);
            }
        }
        PutGsReg(v[0][0] | ((u64)v[0][1] << 16) | ((u64)v[0][2] << 32) | ((u64)0x80000000 << 32), 4); /* XYZF2 */
        PutGsReg(v[1][0] | ((u64)v[1][1] << 16) | ((u64)v[1][2] << 32) | ((u64)0x80000000 << 32), 4);
        PutGsReg(v[2][0] | ((u64)v[2][1] << 16) | ((u64)v[2][2] << 32) | ((u64)0x80000000 << 32), 4);
        PutGsReg(v[3][0] | ((u64)v[3][1] << 16) | ((u64)v[3][2] << 32) | ((u64)0x80000000 << 32), 4);
    }
    PutGsReg(0x43, 0);                      /* PRIM: triangles */
    n = *caps++;
    for (i = 0; i < n; i++) {
        for (k = 0; k < 3; k++) {
            v[k][0] = D_0035CFD0[*caps][0];
            v[k][1] = D_0035CFD0[*caps][1];
            v[k][2] = D_0035CFD0[*caps++][2];
        }
        dx = v[0][0] - v[1][0];
        dy = v[0][1] - v[1][1];
        back = dx * (v[0][1] - v[2][1]) - dy * (v[0][0] - v[2][0]) < 0;
        if (D_0023BCD8[0] != back) {
            D_0023BCD8[0] = back;
            if (D_0023BCD8[0] != 0) {
                PutGsReg(0x68 | ((u64)0x80 << 32), 0x42);
                PutGsReg(0x383838, 1);
            } else {
                PutGsReg(0xA1 | ((u64)0x80 << 32), 0x42);
                PutGsReg(0x383838, 1);
            }
        }
        for (k = 0; k < 3; k++) {
            PutGsReg(v[k][0] | ((u64)v[k][1] << 16) | ((u64)v[k][2] << 32) | ((u64)0x80000000 << 32), 4);
        }
    }
    return 1;
}
#pragma pop


/* The renderer's defaults for models.
   Both games. */
void set_model_render_defaults(void) {
    flSetRenderState(0x5E, 0x32);
    flSetRenderState(0xD, 0);
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    flSetRenderState(0x67, (u32)-1);
    flSetRenderState(0x63, 0);
    flSetRenderState(0x6C, 1);
}

extern u8 D_0023BCBC;
extern u8 *D_00360100[];        /* [0]: 8 objects of 0x10E0 bytes (online: the other players) */

/* Draws the shadows of the players, NPCs and enemies, sends the shadow packet, then draws the online players.
   Both games. */
void draw_online_players_and_shadows(void) {
    s32 i;
    u8 *p;
    DrawObj *o;

    if (D_0048BF88[0] != 0 && D_0023BCBC == 0) {
    p = D_00360100[0];
    if (p != NULL) {
        for (i = 0; i < 8; i++, p += sizeof(DrawObjFull)) {
            draw_object_shadow(p);
        }
    }
    for (o = gNpcList; o != NULL; o = o->next) {
        draw_object_shadow(o);
    }
    for (o = gEnemyList; o != NULL; o = o->next) {
        draw_enemy_shadow(o);
    }
    func_003479E0();
    p = D_00360100[0];
    if (p != NULL) {
        for (i = 0; i < 8; i++, p += sizeof(DrawObjFull)) {
            draw_character_and_held_item(p);
        }
    }
    }
}

extern s8 D_003BB520[][0x824];  /* (GAME.BIN) per character: what they hold */
void Character_QueueHeldItemParts(s8 *held, void *tbl, void *obj);

/* Draws a character (its own draw function), then what it holds.
   Both games. */
void draw_character_and_held_item(void *obj) {
    DrawObjFull *o = obj;
    s8 *held;

    flSetRenderState(0x63, 0);
    o->drawn = 0;
    if (!(o->active & o->visible)) {
        goto end;
    }
    if (disabled_feature_query_zero(0x14) != 0 && o->kind == 0) {
        goto end;
    }
    if (disabled_feature_query_zero(0x15) != 0 && o->kind == 1) {
        goto end;
    }
    if (disabled_feature_query_zero(0x19) != 0 && o->kind == 2) {
        goto end;
    }
    if (disabled_feature_query_zero(0x1A) != 0 && o->kind == 3) {
        goto end;
    }
    if (o->kind == D_003AEF74[0]) {
        if (D_0048AEA0[0] != 0) {
            goto end;
        }
    } else if (D_0048AEA1[0] != 0 || func_005902F0(o->pos, 1) != 0) {
        goto end;
    }
    o->draw(o);
    o->drawn = 1;
    held = D_003BB520[o->kind];
    if (held[0] != 0) {
        Character_QueueHeldItemParts(held, &D_003559A0[o->character], o);
    }
end:
    return;
}

void func_001CF590(void);

/* Runs func_001CF590, which is empty in the release.
   File 1 only. */
void func_003419D0(void) {
    func_001CF590();
}

void func_001CF5A0(void);


/* sqrt that's 0 for 0.
   Both games. */
f32 Math_SafeSqrt(f32 x) {
    if (x == 0.0f) {
        return 0.0f;
    }
    return flSqrt(x);
}


/* sqrt of |x|, 0 for 0.
   Both games. */
f32 sqrt_abs(f32 x) {
    if (x == 0.0f) {
        return 0.0f;
    }
    return flAbsSqrt(x);
}

#include "drawcb.h"
extern Slot1468 D_00389750;     /* the shadow model */
extern s16 D_0038A774[][16];    /* (0x20 bytes each) [0]: the model part */
extern f32 D_00239D14;          /* the shadow's least size */
void set_shadow_from_shadow_def(DrawObjFull *o);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
s16 Effect_FindModelIndex(s16 id);

void Effect_Draw(void *e);

/* Draws an effect (a draw callback).
   File 1 only. */
void func_00343330(DrawCb *cb) {
    Effect_Draw(cb->arg);
}

/* Draws a character's blob shadow (a draw callback): the shadow model's part scaled to the
   shadow's size and length, turned its way, on the floor under its shadow point.
   Both games. */
void Character_DrawBlobShadow(DrawCb *cb) {
    DrawObjFull *o = cb->arg;
    Mat44 m;
    f32 p[3];
    u8 kind;
    s16 size;
    s16 id;
    Slot1468 *t;
    s32 k;
    f32 a;
    f32 b;

    set_shadow_from_shadow_def(o);
    p[0] = o->shadowX;
    p[2] = o->shadowZ;
    p[1] = 50.0f + o->pos[1];
    p[1] = 3.0f + Coll_GetFloorHeight(p, &kind, 0xFF);
    flmatInit(&m);
    size = ((s16 *)o->unk1A8)[1];
    a = 2.0f * (f32)size / 100.0f;
    b = (u32)o->shadowLength;
    b = (b + 2.0f * size) / 100.0f;
    a += 0.4f;
    b += 0.4f;
    flmatScaleFactor33(&m, a, 1.0f, b);
    Mtx_RotAngles(0, (u16)o->shadowHeading, 0, &m);
    m.m[3][0] = p[0];
    m.m[3][1] = p[1];
    m.m[3][2] = p[2];
    reset_texture_matrix();
    t = &D_00389750;
    id = D_0038A774[Effect_FindModelIndex(5)][0];
    flSetRenderState(0x1A, (u32)&m);
    if (((ModelPart *)D_00389750.buf)[id].group != -1 && ((ModelPart *)t->buf)[id].group != 0) {
        for (k = 0; k < ((ModelPart *)t->buf)[id].nmats; k++) {
            flSetRenderState((u8)(k + 0x3A), (u32)gMaterials[t->ids[((ModelPart *)t->buf)[id].mats[k]]]);
        }
        if ((u8)((ModelPart *)t->buf)[id].lit != 0) {
            apply_part_render_state((RoomPart *)&((ModelPart *)t->buf)[id], NULL);
        } else {
            set_model_render_defaults();
        }
        flSetRenderState(0x6C, 0);
        flExecuteClay(((ModelPart *)t->buf)[id].group, 0);
        flSetRenderState(0x6C, 1);
    }
}

/* Draws an effect: its model part (from its def's model, by frame unless flag 0x4000) with
   its colour, texture scroll (0x200) and matrix: its own or the one it follows, facing the
   camera for 0x800 (upright for 0x1000), in the room's space for 0x4000. */
#include "effect.h"
#include "effect_draw.h"

extern f32 D_00470910[4];
extern f32 gCameraPos[3];
void add_matrix_translation_xyz(Mat44 *m, f32 x, f32 y, f32 z);
void flmatScaleVector33(f32 *m, const f32 *scale);
u16 get_yaw_between_points(const f32 *a, const f32 *b);
u16 get_pitch_between_points(const f32 *a, const f32 *b);
void *memcpy(void *dst, const void *src, u32 n);
void set_blend_mode(s32 a, s32 b);
void bind_render_resource_in_arrays(s32 model, s32 i, s32 tex);
void route_global_light_publication(u8 a, s32 b);

/* One part of an effect queued for sorted drawing (a DrawCb's arg). */
typedef struct {
    u8 unk0;
    u8 part;            /* 0x01: its part within the frame */
    u16 frame;          /* 0x02 */
    u32 flags;          /* 0x04 */
    EffDraw *eff;       /* 0x08 */
    f32 col[3];         /* 0x0C */
    u8 unk18[4];
    f32 uv[2];          /* 0x1C */
    u8 unk24[0x50 - 0x24];
    f32 alpha[0x20];    /* 0x50: per material */
} EffPart;

void Effect_BuildPartMatrix(EffDraw *e, EffPart *p, u32 flags, Mat44 *m);

/* Draws one queued part of an effect: its scroll, materials and matrix.
   Both games. */
void Effect_DrawQueuedPart(DrawCb *cb) {
    EffDraw *e;
    EffPart *p;
    EffDef *def;
    u8 *md;
    s16 k;
    s32 i;
    Mat44 m;
    Mat44 m2;
    Mat44 m3;
    EffMat mat;

    select_cached_render_pipeline_mode(1);
    p = cb->arg;
    e = p->eff;
    reset_texture_matrix();
    def = e->def;
    md = def->model;
    flmatInit(&m);
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, (u32)NULL);
    flmatMakeTrans(&m3, p->uv[0], p->uv[1], 0.0f);
    flSetRenderState(0x19, (u32)&m3);
    if (p->flags & 0x400) {
        set_blend_mode(4, 1);
    } else {
        set_blend_mode(4, 5);
    }
    if (e->active != 0 && e->visible != 0 && (p->flags & 0x8000)) {
        k = ((s16 (*)[16])(def->model + 0x1024))[p->frame][p->part];    /* the frame's part numbers */
        if ((*(RoomPart **)(md + 0x808))[k].model != -1 && (*(RoomPart **)(md + 0x808))[k].model != 0) {
            if ((*(RoomPart **)(md + 0x808))[k].unk88 != 0) {
                apply_part_render_state(&(*(RoomPart **)(md + 0x808))[k], NULL);
            }
            for (i = 0; i < (*(RoomPart **)(md + 0x808))[k].nTex; i++) {
                memcpy(&mat, gMaterials[*(u16 *)(md + 8 + (*(RoomPart **)(md + 0x808))[k].tex[i] * 2)], 0x4C);
                if (p->flags & 0x80) {
                    mat.col[3] = p->alpha[i];
                }
                if (p->flags & 0x40) {
                    mat.col[0] = p->col[0];
                    mat.col[1] = p->col[1];
                    mat.col[2] = p->col[2];
                }
                flSetRenderState((u8)(i + 0x3A), (u32)&mat);
            }
            Effect_BuildPartMatrix(e, p, p->flags, &m2);
            flSetRenderState(0x1A, (u32)&m2);
            if ((*(RoomPart **)(md + 0x808))[k].unk90[0] == 2) {
                route_global_light_publication(e->unk238, 1);
            } else {
                route_global_light_publication(e->unk238, 0);
            }
            if (p->flags & 0x10000) {
                flSetRenderState(0x6C, (u32)NULL);
                flExecuteClay((*(RoomPart **)(md + 0x808))[k].model, 0);
                flSetRenderState(0x6C, 1);
            } else {
                flSetRenderState(0x6C, 1);
                flExecuteClay((*(RoomPart **)(md + 0x808))[k].model, 0);
            }
        }
    }
}

void release_effect_movie(void);

/* Lets go of the movie playing (release_effect_movie).
   File 1 only. */
void func_003419C0(void) {
    release_effect_movie();
}


/* A rotation matrix from three 16-bit angles, applied z, y, x (func_00340310 with flmatSetZYX33).
   Both games. */
void build_zyx_rotation_matrix(s32 rx, s32 ry, s32 rz, Mat44 *m) {
    f32 x = flConvertStoR((u16)rx);
    f32 y = flConvertStoR((u16)ry);

    flmatSetZYX33(m, x, y, flConvertStoR((u16)rz));
}

/* Sets the texture matrix (render state 0x19) to a translation to pos.
   Both games. */
void set_texture_matrix_translation(f32 *pos) {
    Mat44 m;

    flmatMakeTrans(&m, pos[0], pos[1], pos[2]);
    flmatSetXYZ33(&m, 0.0f, 0.0f, 0.0f);
    flSetRenderState(0x19, (u32)&m);
}

u16 get_matrix_yaw(const f32 *m);
f32 flFraction(f32 x);
extern f32 gCameraTarget[3];       /* the camera's target */

/* The texture offsets (u, v) for an environment map seen on a surface at pos with normal angles rot
   (0x10000 per turn).
   Both games. */
void get_env_map_offsets(f32 *pos, s16 *rot, f32 *mat, f32 *u, f32 *v) {
    u16 a;
    f32 x;
    f32 y;
    f32 c;
    f32 d;
    f32 ofs;

    a = get_matrix_yaw(mat);
    x = (f32)(u32)(u16)(0x10000 - rot[1]) / 65536.0f;
    y = (f32)(u32)(u16)(0x10000 - rot[0]) / 65536.0f;
    c = (f32)(u32)get_yaw_between_points(gCameraTarget, gCameraPos) / 65536.0f;
    d = (f32)(u32)get_pitch_between_points(gCameraTarget, gCameraPos) / 65536.0f;
    get_yaw_between_points(pos, gCameraPos);
    get_pitch_between_points(pos, gCameraPos);
    ofs = (f32)(s32)(u16)((0x10000 - a) << 2) / 65536.0f;
    *u = flFraction(ofs + (x + c));
    ofs = 0.0f;
    *v = flFraction(ofs + (y + d));
}

/* Sets the texture matrix (render state 0x19) to the environment map offsets for angles rot seen from the camera,
   each multiplied by 5.
   Both games. */
void set_env_map_texture_matrix(f32 *pos, s16 *rot) {
    f32 x;
    f32 c;
    f32 y;
    f32 d;
    f32 u;
    Mat44 m;

    x = (f32)(u32)(u16)(0x10000 - rot[1]) / 65536.0f;
    y = (f32)(u32)(u16)(0x10000 - rot[0]) / 65536.0f;
    c = (f32)(u32)get_yaw_between_points(gCameraTarget, gCameraPos) / 65536.0f;
    d = (f32)(u32)get_pitch_between_points(gCameraTarget, gCameraPos) / 65536.0f;
    x *= 5.0f;
    c *= 5.0f;
    y *= 5.0f;
    d *= 5.0f;
    u = flFraction(x + c);
    flmatMakeTrans(&m, u, flFraction(y + d), 0.0f);
    flmatSetXYZ33(&m, 0.0f, 0.0f, 0.0f);
    flSetRenderState(0x19, (u32)&m);
}

/* Sets the texture matrix (render state 0x19) to a translation to the two offsets get_env_map_offsets gives for pos,
   rot and mat.
   Both games. */
void set_env_map_texture_matrix_at(f32 *pos, s16 *rot, f32 *mat) {
    Mat44 m;
    f32 u;
    f32 v;

    get_env_map_offsets(pos, rot, mat, &u, &v);
    flmatMakeTrans(&m, u, v, 0.0f);
    flmatSetXYZ33(&m, 0.0f, 0.0f, 0.0f);
    flSetRenderState(0x19, (u32)&m);
}

#pragma push
#pragma optimization_level 4
/* A sorted part's drawing (a draw callback): lit by where its object is (players and enemies by a bone,
   things by 100 above their place), then its materials, through its own matrix.
   match: needs `optimization_level 4` to reproduce the original's code.
   Both games. */
void draw_sorted_part(DrawCb *cb) {
    Slot1468 *model;
    SortedPart *s;
    DrawObjFull *o;
    ModelPart *part;
    s32 off;
    f32 pos[4];
    s32 i;

    select_cached_render_pipeline_mode(2);
    s = cb->arg;
    o = s->obj;
    model = s->model;
    switch (o->type) {
    case 0:
    case 1:
        flmatGetTrans(pos, (void *)o->model->unk82C);
        select_top_two_eligible_lights(pos, o->floorSubKind);
        break;
    case 2:
        *(Vec3 *)pos = *(Vec3 *)o->pos;
        pos[1] += 100.0f;
        select_top_two_eligible_lights(pos, o->floorSubKind);
        break;
    }
    /* match: the part's offset is a named local, which the compiler puts first in the sum */
    /* match: as in draw_sorted_part */
    off = s->part * sizeof(ModelPart);
    part = (ModelPart *)model->buf;
    part = (ModelPart *)(off + (s32)part);
    if ((u8)part->lit != 0) {
        apply_part_render_state((RoomPart *)part, NULL);
    } else {
        set_model_render_defaults();
    }
    flSetRenderState(0x67, -1);
    if (s->env != 0) {
        flSetRenderState(0x5E, 0x12);
    } else {
        flSetRenderState(0x5E, 0x32);
    }
    set_texture_matrix_translation(&s->envU);
    for (i = 0; i < ((ModelPart *)model->buf)[s->part].nmats; i++) {
        flSetRenderState((u8)(i + 0x3A), (u32)gMaterials[model->ids[((ModelPart *)model->buf)[s->part].mats[i]]]);
    }
    flSetRenderState(0x1A, (u32)&s->m);
    flSetRenderState(0x6C, 1);
    flExecuteClay(((ModelPart *)model->buf)[s->part].group, 0);
}
#pragma pop

#pragma push
#pragma optimization_level 4
/* As draw_sorted_part, for a skinned part: it hands the part's glow work area over instead of a matrix.
   match: needs `optimization_level 4` to reproduce the original's code.
   Both games. */
void draw_sorted_skinned_part(DrawCb *cb) {
    Slot1468 *model;
    SortedPart *s;
    DrawObjFull *o;
    ModelPart *part;
    s32 off;
    f32 pos[4];
    s32 i;

    select_cached_render_pipeline_mode(2);
    s = cb->arg;
    o = s->obj;
    model = s->model;
    switch (o->type) {
    case 0:
    case 1:
        flmatGetTrans(pos, (void *)o->model->unk82C);
        select_top_two_eligible_lights(pos, o->floorSubKind);
        break;
    case 2:
        *(Vec3 *)pos = *(Vec3 *)o->pos;
        pos[1] += 100.0f;
        select_top_two_eligible_lights(pos, o->floorSubKind);
        break;
    }
    off = s->part * sizeof(ModelPart);
    part = (ModelPart *)model->buf;
    part = (ModelPart *)(off + (s32)part);
    if ((u8)part->lit != 0) {
        apply_part_render_state((RoomPart *)part, NULL);
    } else {
        set_model_render_defaults();
    }
    flSetRenderState(0x67, -1);
    if (s->env != 0) {
        flSetRenderState(0x5E, 0x12);
    } else {
        flSetRenderState(0x5E, 0x32);
    }
    set_texture_matrix_translation(&s->envU);
    for (i = 0; i < ((ModelPart *)model->buf)[s->part].nmats; i++) {
        flSetRenderState((u8)(i + 0x3A), (u32)gMaterials[model->ids[((ModelPart *)model->buf)[s->part].mats[i]]]);
    }
    flSetMatrixList(model->unk818 + s->part * 0x42, Model_GetSkinWorkArea(s->glow));
    flExecuteClay(((ModelPart *)model->buf)[s->part].group, 0);
}
#pragma pop

typedef struct {
    s16 v[4];
} Quad16;

/* An object drawn from a model of its own, kept inside it. */
typedef struct {
    u8 unk0;
    s8 active;          /* 0x01 */
    u8 unk2[6];
    u8 shown[0x10];     /* 0x08: per part */
    s16 rot[4];         /* 0x18: the angles its surfaces face (for the environment map) */
    f32 pos[3];         /* 0x20 */
    u8 unk2C[0x70 - 0x2C];
    u8 slot[0x820];     /* 0x70: a model slot's header (Slot1468) */
    FlBone *bones[4];   /* 0x890: its skeleton blocks (Slot1468.unk820) */
} OwnModelObj;

void draw_object_model_cb(DrawCb *cb);
void draw_object_model(void *obj);
s32 DrawCb_AddByCameraDistance(void *fn, void *arg, f32 *pos);

void sample_position_sector(f32 *pos);
void flSetSkinTransMatrixList(s32 h, u32 a);

/* Draws an object that has its own model (type 10): sorted (by its third block's place, or its own) when a
   shown part has a render block.
   Both games. */
void draw_own_model_object(void *obj) {
    OwnModelObj *o = obj;
    f32 pos[3];
    ModelPart *part;
    Slot1468 *m;
    s32 sorted;
    s32 i;

    if (o->active == 0) {
        return;
    }
    m = (Slot1468 *)o->slot;
    sorted = 0;
    for (i = 0; i < ((Slot1468 *)o->slot)->nparts; i++) {
        part = &((ModelPart *)m->buf)[i];
        if (part->group != -1 && part->group != 0 && o->shown[i] != 0 && (u8)part->lit != 0) {
            sorted = 1;
        }
    }
    if (sorted) {
        if (o->bones[0]->nbones >= 2) {
            flmatGetTrans(pos, o->bones[2]);
        } else {
            *(Vec3 *)pos = *(Vec3 *)o->pos;
        }
        DrawCb_AddByCameraDistance(draw_object_model_cb, o, pos);
    } else {
        draw_object_model(o);
    }
}

/* Draws an object's own model with its skin matrices, the parts with a render block environment mapped.
   Both games. */
void draw_object_model(void *obj) {
    OwnModelObj *o = obj;
    ModelPart *part;
    Slot1468 *m;
    s16 rot[4];
    f32 pos[3];
    Mat44 mat;
    s32 i;
    s32 h;
    s32 j;

    select_cached_render_pipeline_mode(2);
    m = (Slot1468 *)o->slot;
    if (o->bones[0]->nbones >= 2) {
        flmatGetTrans(pos, o->bones[2]);
    } else {
        *(Vec3 *)pos = *(Vec3 *)o->pos;
    }
    sample_position_sector(pos);
    flmatMakeTrans(&mat, 0.0f, 0.0f, 0.0f);
    flmatSetXYZ33(&mat, 0.0f, 0.0f, 0.0f);
    flSetRenderState(0x19, (u32)&mat);
    flSetRenderState(0x5E, 0x32);
    flSetRenderState(0x67, -1);
    h = Model_GetSkinWorkArea(0xFF);
    flSetSkinTransMatrixList(h, *m->blocks);
    *(Quad16 *)rot = *(Quad16 *)o->rot;
    rot[1] = get_matrix_yaw((f32 *)o->bones[2]);
    for (i = 0; i < m->nparts; i++) {
        part = &((ModelPart *)m->buf)[i];
        if (part->group != -1 && part->group != 0 && o->shown[i] != 0) {
            for (j = 0; j < ((ModelPart *)m->buf)[i].nmats; j++) {
                flSetRenderState((u8)(j + 0x3A), (u32)gMaterials[m->ids[((ModelPart *)m->buf)[i].mats[j]]]);
            }
            if ((u8)((ModelPart *)m->buf)[i].lit != 0) {
                apply_part_render_state((RoomPart *)&((ModelPart *)m->buf)[i], NULL);
            } else {
                set_model_render_defaults();
            }
            flSetMatrixList(m->unk818 + i * 0x42, h);
            if ((u8)((ModelPart *)m->buf)[i].lit != 0) {
                flmatGetTrans(pos, o->bones[2]);
                set_env_map_texture_matrix(pos, rot);
            }
            flExecuteClay(((ModelPart *)m->buf)[i].group, 0);
        }
    }
}

/* draw_object_model_cb: draw object model callback.
   A drawing callback's wrapper for draw_object_model.
   Both games. */
void draw_object_model_cb(DrawCb *cb) {
    draw_object_model(cb->arg);
}
