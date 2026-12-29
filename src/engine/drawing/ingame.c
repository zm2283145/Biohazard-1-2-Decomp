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
#ifdef VERSION_F1_PAL
#define PLAYER_SIZE 0x10F0
#else
#define PLAYER_SIZE 0x10E0
#endif
extern u8 gPlayers[8][PLAYER_SIZE];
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

/* Where the skinning work area starts in the options' work memory. PAL File 1 has it 1 MB higher. */
#ifdef VERSION_F1_PAL
#define SKIN_WORK_AREA 0x3BF000
#else
#define SKIN_WORK_AREA 0x2BF000
#endif

void func_00341B80(void) {
    s8 i;
    DrawObj *enemy;
    u8 *p;
    DrawObj *npc;
    s32 area;

    begin_render_pass_once();
    /* match: the second offset is added to a byte pointer, so the two constants are not folded into one */
    area = gOptions.workMemory + SKIN_WORK_AREA;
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
        for (i = 0; i < 8; i++, p += PLAYER_SIZE) {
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
    return gOptions.workMemory + SKIN_WORK_AREA + (n << 13);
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
extern f32 D_00358B90[];       /* the fixed camera's eye */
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
            xf = anim->alphaXf;
            SORTED.m = *(Mat44 *)((FlBone **)body->blocks)[xf[i].bone];
            flvecApplyMat33(pos, xf[i].v, (f32 *)&SORTED.m);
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

#ifdef VERSION_F1_PAL       /* the colour sits 8 bytes further on */
#define COLOR(o) ((o)->color + 8)
#else
#define COLOR(o) ((o)->color)
#endif
#define OBJ_COLOR(o) (COLOR(o)[2] | (COLOR(o)[1] << 8 | (COLOR(o)[3] << 24 | COLOR(o)[0] << 16)))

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
#ifdef VERSION_F2_PAL
        for (j = 0; j < r->groupCount[g]; j++) {
            part = r->groupFirst[g] + j;
#else
        first = &r->groupFirst[g];
        count = &r->groupCount[g];
        for (j = 0; j < *count; j++) {
            part = *first + j;
#endif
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
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
    D_0023BCF8 = D_0023BCF4 = D_0023BCF0 = gOptions.workMemory + ((u32)flPs2State.dispBuffer << 18);
#else
    D_0023BCF8 = D_0023BCF0 = D_0023BCF4 = gOptions.workMemory + ((u32)flPs2State.dispBuffer << 18);
#endif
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
#ifdef VERSION_F2_PAL
extern u8 D_0034363E[];     /* not 0: the picture is always drawn into the second buffer */
#endif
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
#ifdef VERSION_F2_PAL
    if (D_0034363E[0] == 0) {
        if (flPs2State.dispBuffer == 0) {
            fbp = flPs2State.fbp[0];
        } else {
            fbp = flPs2State.fbp[1];
        }
    } else {
        fbp = flPs2State.fbp[1];
    }
#else
    if (flPs2State.dispBuffer == 0) {
        fbp = flPs2State.fbp[0];
    } else {
        fbp = flPs2State.fbp[1];
    }
#endif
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
#ifdef VERSION_F2_PAL
    ShadowPoint *points;
    ShadowPart *part;
#else
    u16 *nstrips;
    ShadowPoint *points;
#endif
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
#ifdef VERSION_F2_PAL
        part = &parts[i];
        if (part->nstrips != 0) {
            base = part->first;
            for (j = 0; j < part->nstrips; base += 0xD, j++) {
#else
        nstrips = &parts[i].nstrips;
        if (*nstrips != 0) {
            base = parts[i].first;
            for (j = 0; j < *nstrips; base += 0xD, j++) {
#endif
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
#ifdef VERSION_F2_PAL
    ShadowPart *part;
#endif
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
#ifdef VERSION_F2_PAL
        part = &parts[i];
        if (part->nstrips != 0) {
            k = part->first;
            flmatCopy((Mat44 *)D_0035D310, (Mat44 *)(*model)->bone[part->bone]);
            for (j = 0; j < part->nstrips; j++) {
#else
        u16 *n = &parts[i].nstrips;

        if (*n != 0) {
            k = parts[i].first;
            flmatCopy((Mat44 *)D_0035D310, (Mat44 *)(*model)->bone[parts[i].bone]);
            for (j = 0; j < *n; j++) {
#endif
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

#ifndef VERSION_F2
typedef struct {
    s32 frame;
    f32 x;
    f32 y;
    f32 z;
} F1HeldCurveKey;

typedef struct {
    s32 flags;
    s32 bone;
    u16 count0;
    u16 count1;
    F1HeldCurveKey *keys0;
    F1HeldCurveKey *keys1;
} F1HeldCurveEntry;
#endif

#ifndef VERSION_F2
extern u8 D_0035BD00[];
extern u8 D_0035C4D0[];
extern u8 D_0035C4F0[];
extern u8 D_0035C540[];
extern u8 D_0035C560[];
#endif

#ifndef VERSION_F2
F1HeldCurveKey D_0034F400[4] = {
    { 10, -8.990622f, -67.36888f, -13.075842f },
    { 10, -8.990622f, -67.36888f, -13.075842f },
    { 20, 8.99062f, -67.36889f, -13.07588f },
    { 20, 8.99062f, -67.36889f, -13.07588f },
};

F1HeldCurveKey D_0034F440[23] = {
    { 29, 7.898259f, 1.937195f, -37.38634f },
    { 29, 16.841206f, 3.200096f, -28.158758f },
    { 4, 3.824953f, -2.138231f, -0.891013f },
    { 31, 15.391262f, 6.605861f, -5.805011f },
    { 31, -0.330245f, 4.963192f, -8.11005f },
    { 7, 3.780591f, -0.642937f, 0.940991f },
    { 10, 4.334412f, 0.15767f, -0.52111f },
    { 33, -7.898268f, 1.937233f, -37.386307f },
    { 33, -16.84121f, 3.200135f, -28.158722f },
    { 13, -3.824954f, -2.138231f, -0.891033f },
    { 35, 0.330228f, 4.963209f, -8.110028f },
    { 35, -15.391279f, 6.605879f, -5.804989f },
    { 16, -3.780586f, -0.642965f, 0.940945f },
    { 19, -4.334444f, 0.157646f, -0.521074f },
    { 3, 0.0f, 4.155556f, 35.357323f },
    { 3, 0.0f, 12.696806f, 11.843665f },
    { 25, 0.0f, -8.39629f, -20.175642f },
    { 26, 0.0f, -2.235706f, 0.148318f },
    { 26, 0.0f, -4.779484f, -13.982545f },
    { 26, 0.0f, -8.6826f, -30.849588f },
    { 27, 0.0f, 2.929011f, -1.790049f },
    { 27, 0.0f, 3.650321f, -15.545771f },
    { 27, 0.0f, -1.537825f, -26.360025f },
};

F1HeldCurveEntry D_0034F5B0[2] = {
    { 0, 65537, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
};

F1HeldCurveEntry D_0034F5E0[1] = {
    { 262145, 0, 0, 0, D_0034F400, NULL },
};

F1HeldCurveEntry D_0034F600[1] = {
    { 1572866, 0, 0, 0, D_0034F440, NULL },
};

F1HeldCurveEntry D_0034F620[1] = {
    { 0, 131074, 0, 0, NULL, NULL },
};

F1HeldCurveEntry D_0034F640[1] = {
    { 0, 65537, 0, 0, NULL, NULL },
};

F1HeldCurveEntry D_0034F660[1] = {
    { 0, 65542, 0, 0, NULL, NULL },
};

AnimEntry *D_0034F680[100] = {
    (AnimEntry *)D_0034F5B0, (AnimEntry *)D_0035BD00, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0,
    (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0034F5E0, (AnimEntry *)D_0035C4D0,
    (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0034F600, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0,
    (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0,
    (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0034F620,
    (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0034F640,
    (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0,
    (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0034F660, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0,
    (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0,
    (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0,
    (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0,
    (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0,
    (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0,
    (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0,
    (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0,
    (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0,
    (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0,
    (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0,
    (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0,
    (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0,
    (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0,
    (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0,
    (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0,
    (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0,
    (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0, (AnimEntry *)D_0035C4D0,
};

F1HeldCurveKey D_0034F810[29] = {
    { 21, 4.74062014f, 7.91164017f, 10.4608603f },
    { 21, 3.18969011f, 9.48184967f, 11.4088202f },
    { 21, -4.50129986f, 8.54582977f, 9.70355034f },
    { 21, -3.06131005f, 7.49267006f, 10.7030802f },
    { 21, -2.3851099f, 10.1542902f, 10.8872604f },
    { 21, 3.93823004f, -2.10452008f, -6.0508399f },
    { 21, 9.23349953f, 6.49391985f, -1.29903996f },
    { 21, 7.65030003f, 4.11181021f, -2.52844f },
    { 21, 6.46025991f, 1.36651003f, -3.70479012f },
    { 21, 5.08878994f, 4.08952999f, -6.49150991f },
    { 21, 1.50134003f, 1.47645998f, -7.37615013f },
    { 21, -1.56411004f, 1.53698003f, -7.50654984f },
    { 21, -4.87396002f, 4.08954f, -6.49150991f },
    { 21, -6.51954985f, 0.997150004f, -3.72318006f },
    { 21, -7.89634991f, 4.58784008f, -2.91236997f },
    { 21, -10.1451502f, 5.64265013f, -1.42185998f },
    { 21, -7.51648998f, 2.77049994f, 1.88100004f },
    { 21, -8.07586956f, 5.38649988f, 3.81715989f },
    { 21, 7.04094982f, 7.99643993f, 8.56474972f },
    { 21, 6.46089983f, -0.0812800005f, -0.301019996f },
    { 21, -7.12596989f, 7.65465021f, 7.91048002f },
    { 21, -6.77588987f, -0.0389100015f, -0.342420012f },
    { 21, 8.70602989f, 5.11323023f, 4.78033018f },
    { 21, 7.48359013f, 3.10791993f, 2.69790006f },
    { 21, 6.80601978f, -1.94520998f, -3.2511301f },
    { 21, 1.36951005f, -2.56408f, -7.48666f },
    { 21, -1.36833f, -2.32505989f, -6.8895402f },
    { 21, -3.88778996f, -2.19007993f, -6.33002996f },
    { 21, -6.22123003f, -2.18267012f, -3.85360003f },
};

F1HeldCurveKey D_0034F9E0[8] = {
    { 68, 0.623960018f, -0.518169999f, 1.07473004f },
    { 68, -0.365850002f, -0.528789997f, 1.21276999f },
    { 68, -0.431879997f, -0.0510299988f, 1.32455003f },
    { 68, 0.739660025f, -0.202099994f, 1.17472994f },
    { 69, -0.539780021f, -0.52007997f, 1.07473004f },
    { 69, 0.450029999f, -0.530709982f, 1.21276999f },
    { 69, 0.516059995f, -0.0529499985f, 1.32455003f },
    { 69, -0.655480027f, -0.204019994f, 1.17472994f },
};

F1HeldCurveKey D_0034FA60[8] = {
    { 68, -0.541872978f, -0.0911360011f, 1.38128603f },
    { 68, 0.881281972f, -0.103519f, 0.94877398f },
    { 68, 0.766094983f, -0.385836989f, 0.822182f },
    { 68, -0.482268006f, -0.525057971f, 1.07879901f },
    { 69, -0.767952025f, -0.385836989f, 0.822182f },
    { 69, -0.841145992f, -0.103519f, 0.94877398f },
    { 69, 0.540014982f, -0.0911360011f, 1.38128603f },
    { 69, 0.48041001f, -0.525057971f, 1.07879901f },
};

F1HeldCurveKey D_0034FAE0[8] = {
    { 68, 0.80340302f, -0.040174f, 1.198771f },
    { 68, -0.851558983f, 0.0364629999f, 1.43246901f },
    { 68, -0.57971102f, -0.684919f, 1.17348695f },
    { 68, 0.729552984f, -0.585820973f, 0.998604f },
    { 69, -0.800535977f, 0.0117739998f, 1.16516495f },
    { 69, 0.878880024f, -0.00619299989f, 1.415627f },
    { 69, 0.577005982f, -0.665830016f, 1.16675794f },
    { 69, -0.803454995f, -0.536237001f, 0.890730023f },
};

F1HeldCurveKey D_0034FB60[22] = {
    { 21, 2.54248405f, 16.1060925f, 9.94679642f },
    { 21, -0.110706002f, 15.1854391f, 11.0106239f },
    { 21, 2.59001303f, 13.5052099f, 10.5355139f },
    { 21, -6.08104086f, 11.1909323f, 7.25679684f },
    { 21, -6.55623913f, 13.4809484f, 8.119977f },
    { 21, -0.944620013f, 15.6747646f, 10.3135824f },
    { 21, -5.54713488f, 12.9600668f, 8.28393173f },
    { 21, 2.94123006f, 13.2885485f, 9.0852623f },
    { 21, 1.84751296f, 13.5140829f, 10.4506378f },
    { 21, -5.85057592f, 15.2860479f, 5.98741388f },
    { 21, -1.64647698f, 17.4087505f, 8.43421364f },
    { 21, -0.772650003f, 17.1689968f, 9.42942047f },
    { 21, -5.6304822f, 15.0022192f, 7.6872921f },
    { 21, 4.64808083f, 13.5751247f, 8.27993584f },
    { 21, 6.42703485f, 12.3653316f, 6.19324589f },
    { 21, 7.03084803f, 4.72121f, -1.96506202f },
    { 21, 5.1835041f, 1.13313603f, -3.57707191f },
    { 21, 2.61177993f, 0.593599975f, -5.83131218f },
    { 21, 0.601575017f, 0.736499012f, -6.49584484f },
    { 21, -1.97818601f, 0.451128989f, -5.79763412f },
    { 21, -4.57020998f, 0.406787008f, -4.42857885f },
    { 21, -6.2922368f, 3.21107793f, -2.20661306f },
};

F1HeldCurveKey D_0034FCC0[8] = {
    { 68, -0.633485019f, 0.0887710005f, 1.16411698f },
    { 68, 0.687403977f, -0.0501220003f, 0.929378986f },
    { 68, 0.998444974f, -0.663067997f, 0.819756985f },
    { 68, -0.465216994f, -0.664570987f, 1.088256f },
    { 69, -1.11192703f, -0.716022015f, 0.793147027f },
    { 69, 0.305967987f, -0.665606976f, 1.12070799f },
    { 69, -0.839640975f, -0.0571709983f, 0.934674978f },
    { 69, 0.481247991f, 0.123722002f, 1.18778801f },
};

F1HeldCurveKey D_0034FD40[29] = {
    { 21, 6.83614302f, 2.79310489f, -0.624924004f },
    { 21, 7.18805695f, 4.83409023f, 2.49891806f },
    { 21, 6.62292719f, 8.35581112f, 4.84815979f },
    { 21, -7.05501795f, 2.21941996f, -0.770637989f },
    { 21, -7.48708582f, 5.47030497f, 3.25265694f },
    { 21, -6.77366114f, 8.35581112f, 5.24279785f },
    { 21, 3.70139098f, 1.32768905f, -4.34937477f },
    { 21, -4.00223589f, 1.28323197f, -4.25513887f },
    { 21, -6.83582211f, 5.13547421f, -1.22928405f },
    { 21, 6.85628414f, 5.04662991f, -1.167009f },
    { 21, 4.18200588f, 8.49782372f, 10.7120724f },
    { 21, 3.89491606f, 8.51083183f, 10.8602009f },
    { 21, -2.98655605f, -3.40183401f, -11.917757f },
    { 21, 6.22345877f, 6.81842709f, 8.27311039f },
    { 21, 5.38949013f, 7.51860714f, 8.9255991f },
    { 21, 6.59414196f, 6.91673183f, 7.58746576f },
    { 21, 7.11730289f, 8.62939262f, 6.63098907f },
    { 21, -3.71159291f, 7.47785091f, 11.3175249f },
    { 21, -3.95413399f, 7.58687496f, 11.2607689f },
    { 21, -6.18385315f, 5.88434505f, 8.14390945f },
    { 21, -6.49672699f, 6.29215097f, 7.3904562f },
    { 21, -2.1442101f, -2.93753195f, -14.4207287f },
    { 21, 1.90602803f, -2.73003507f, -13.1143847f },
    { 21, -0.823364973f, -4.62012577f, -14.1147261f },
    { 21, -0.859341025f, -3.41476607f, -14.2279491f },
    { 21, -0.154489994f, -4.70803213f, -14.1003408f },
    { 21, 0.491331011f, -3.9365859f, -14.0888691f },
    { 21, 0.282696009f, -3.24658298f, -14.3205109f },
    { 21, -0.398355991f, -3.23443007f, -14.4710407f },
};

F1HeldCurveKey D_0034FF10[8] = {
    { 68, -0.642691016f, 0.110105999f, 1.61170697f },
    { 68, 1.06144297f, 0.200628996f, 1.08983898f },
    { 68, -0.507354021f, -0.457100987f, 1.35878396f },
    { 68, 0.786216021f, -0.383332998f, 1.12320697f },
    { 69, 0.604906976f, 0.108130001f, 1.61964703f },
    { 69, -1.097785f, 0.201848999f, 1.09777796f },
    { 69, 0.502457023f, -0.458519995f, 1.35878503f },
    { 69, -0.821177006f, -0.385064989f, 1.12320495f },
};

F1HeldCurveKey D_0034FF90[28] = {
    { 21, 5.9484458f, -0.714074016f, 6.78034687f },
    { 21, 1.97682095f, 9.10107327f, 11.860898f },
    { 21, 5.65475082f, 5.24355984f, 9.23898983f },
    { 21, 6.70516682f, -0.235985994f, 4.19027805f },
    { 21, 7.52430582f, -2.48776388f, 2.06368709f },
    { 21, 5.33796501f, -2.89913297f, -4.66107178f },
    { 21, 2.05183911f, -3.00984311f, -6.66841793f },
    { 21, -0.646224022f, -3.50882101f, -6.71346903f },
    { 21, -3.089329f, -2.98843503f, -5.4709239f },
    { 21, -6.20553017f, -2.43601394f, -3.64559102f },
    { 21, -7.55653906f, -1.41279697f, -0.644546986f },
    { 21, -7.28840208f, -1.243554f, 2.73545003f },
    { 21, -7.63518381f, 0.925444007f, 5.62715387f },
    { 21, -6.42122793f, 3.01479197f, 7.20526218f },
    { 21, -5.40796995f, 4.94190884f, 9.68179703f },
    { 21, -3.34166694f, 6.37689781f, 11.2977018f },
    { 21, -1.00020504f, 6.7596879f, 12.3728247f },
    { 21, 6.8016572f, -3.12365794f, -1.15738404f },
    { 21, -6.32075882f, -1.60006797f, 2.48597193f },
    { 21, -1.55189705f, -3.63630795f, -5.38033199f },
    { 21, 1.55189705f, -3.63630795f, -5.38033104f },
    { 21, -3.95179391f, -3.19194889f, -4.51627111f },
    { 21, -5.46602678f, -2.61752391f, -2.62742305f },
    { 21, 3.95179391f, -3.19194198f, -4.51627016f },
    { 21, 5.46602678f, -2.61753201f, -2.62742305f },
    { 21, 6.32347202f, -1.86809695f, 0.0624370016f },
    { 21, 6.32075787f, -1.60006797f, 2.48597097f },
    { 21, -6.32347298f, -1.86810398f, 0.062438f },
};

F1HeldCurveKey D_00350150[8] = {
    { 68, -0.727617025f, 0.32684499f, 1.75348604f },
    { 68, 0.990778029f, 0.413926989f, 1.35954201f },
    { 68, 0.942781985f, -0.519895017f, 1.22245002f },
    { 68, -0.73705399f, -0.606007993f, 1.59153998f },
    { 69, 0.729160011f, 0.336382002f, 1.75348604f },
    { 69, -0.969751f, 0.423464f, 1.35954201f },
    { 69, -0.941240013f, -0.525442004f, 1.22245002f },
    { 69, 0.738596022f, -0.61155498f, 1.59153998f },
};

F1HeldCurveKey D_003501D0[20] = {
    { 21, 7.37524223f, 6.97590923f, 0.447398007f },
    { 21, 8.72832584f, 8.34302044f, 0.0769890025f },
    { 21, 6.96626806f, 5.16277599f, 0.21367f },
    { 21, 7.90045977f, 3.75789905f, -0.0183179993f },
    { 21, 6.54073095f, 2.76143909f, -1.037081f },
    { 21, 7.33658695f, 5.2822752f, -1.78115904f },
    { 21, 5.65600777f, 4.72018719f, -4.47945786f },
    { 21, 3.90425992f, 4.02534819f, -5.71531677f },
    { 21, -7.3752408f, 6.97590923f, 0.447398007f },
    { 21, -8.72832584f, 8.34302044f, 0.0769890025f },
    { 21, -6.96626806f, 5.16276121f, 0.21367f },
    { 21, -6.54073191f, 2.76143909f, -1.037081f },
    { 21, -7.90045977f, 3.75789905f, -0.0183179993f },
    { 21, -7.33658695f, 5.2822752f, -1.78115904f },
    { 21, -5.65600777f, 4.72018719f, -4.47945881f },
    { 21, -3.90425992f, 4.02534819f, -5.71531582f },
    { 21, -0.224939004f, 4.21312189f, -7.36673784f },
    { 21, -0.0f, 4.09912395f, -6.70738506f },
    { 21, 4.66869497f, 12.7457304f, 3.75649405f },
    { 21, -4.53952694f, 13.2825499f, 4.143013f },
};

F1HeldCurveKey D_00350310[25] = {
    { 21, 1.70721602f, 12.6346464f, 11.117897f },
    { 21, 3.37294698f, 11.4377851f, 9.47008514f },
    { 21, -2.00543404f, 12.2028151f, 10.6784601f },
    { 21, -4.13801289f, 11.6149549f, 8.42373276f },
    { 21, 3.02944803f, 12.1688557f, 10.58531f },
    { 21, 3.59039497f, 12.4434767f, 8.27931404f },
    { 21, 4.067873f, 12.6157331f, 6.34504223f },
    { 21, -2.50451303f, 12.2205296f, 10.8373318f },
    { 21, -3.47273898f, 12.4295683f, 8.87323093f },
    { 21, -3.96839404f, 12.9503736f, 6.55165386f },
    { 21, 8.67090988f, 4.58225489f, 1.68674397f },
    { 21, 7.37049723f, 4.10537195f, -1.95548999f },
    { 21, 5.48692179f, 3.79223895f, -5.34807301f },
    { 21, -8.35888004f, 4.58225489f, 1.57155097f },
    { 21, -7.37049723f, 4.10537195f, -1.95548999f },
    { 21, -5.48692179f, 3.79223895f, -5.34807301f },
    { 21, 0.0f, 3.1172359f, -7.77577209f },
    { 68, -0.752276003f, 0.0265549999f, 1.49313605f },
    { 68, 0.907298028f, -0.0132400002f, 1.01031697f },
    { 68, 0.756762981f, -0.843020022f, 0.803758979f },
    { 68, -0.52503401f, -0.809871018f, 1.10087705f },
    { 69, 0.75227201f, 0.0262080003f, 1.49313903f },
    { 69, -0.907302976f, -0.0135869998f, 1.01031995f },
    { 69, -0.756767988f, -0.843367994f, 0.803762972f },
    { 69, 0.525029004f, -0.810217977f, 1.10088098f },
};

F1HeldCurveKey D_003504A0[12] = {
    { 21, -4.81492805f, 12.2391157f, 8.92795563f },
    { 21, -6.51989985f, 4.15812206f, 6.72448015f },
    { 21, -0.451871991f, 14.6426716f, 10.7054052f },
    { 21, -7.57083511f, 6.19188976f, 5.34141397f },
    { 21, 3.17060995f, 10.7661076f, 10.7419834f },
    { 21, 5.34213877f, 2.21139002f, 10.2206373f },
    { 21, 4.31788206f, 10.258853f, 9.49326038f },
    { 21, 6.50251579f, 2.70350194f, 8.33563042f },
    { 21, 5.67555714f, 1.64472497f, 9.14277554f },
    { 21, 8.45698547f, 8.9680357f, 1.15985203f },
    { 21, 7.21150494f, 6.7159071f, 6.13137007f },
    { 21, 8.48908138f, 8.28781414f, 1.37664402f },
};

F1HeldCurveKey D_00350560[18] = {
    { 74, -1.98764706f, -5.48533821f, 2.15554905f },
    { 74, -2.85915208f, -6.49776602f, 0.725561023f },
    { 74, -0.411610007f, -6.13647604f, 2.55043006f },
    { 74, -1.70915604f, -6.65362692f, -1.25149095f },
    { 74, 2.3587451f, -5.31383705f, -1.39148605f },
    { 74, -0.0100840004f, -7.46224403f, -2.04802394f },
    { 74, 1.02131903f, -7.51033878f, 2.00287008f },
    { 74, 1.815359f, -7.38182211f, 1.35047197f },
    { 74, 1.219365f, -6.45681906f, -2.30185294f },
    { 74, 2.72418594f, -5.9677372f, -0.0752179995f },
    { 68, -0.402586013f, -0.694296002f, 1.21772599f },
    { 68, 1.02757704f, -0.617856979f, 0.850090027f },
    { 68, 1.20859504f, 0.274019003f, 1.01798105f },
    { 68, -0.253636986f, 0.376444012f, 1.42063797f },
    { 69, -1.02289295f, 0.253603011f, 1.050717f },
    { 69, 0.499083012f, 0.394547999f, 1.46473801f },
    { 69, 0.584457994f, -0.676230013f, 1.19514799f },
    { 69, -0.869934976f, -0.59979099f, 0.822673023f },
};

F1HeldCurveKey D_00350680[26] = {
    { 21, 0.264479995f, 16.9842091f, 9.45530987f },
    { 21, 1.43473005f, 18.4374809f, 4.82622004f },
    { 21, 1.21085f, 18.1931095f, -2.53038001f },
    { 21, 0.483740002f, 19.1564999f, 2.24865007f },
    { 21, 3.76754999f, 18.1178493f, 0.85108f },
    { 21, 5.96618986f, 16.5510406f, -1.56342995f },
    { 21, 4.8404398f, 13.6599798f, -5.88948011f },
    { 21, 2.83983994f, 16.4162807f, -5.24518013f },
    { 21, 3.37844992f, 10.8526402f, -7.30986023f },
    { 21, -0.175799996f, 9.27322006f, -7.77476978f },
    { 21, -0.243870005f, 13.13132f, -7.29086018f },
    { 21, 6.89366007f, 12.0043097f, -4.85574007f },
    { 21, 6.80556011f, 16.2238808f, 3.59749007f },
    { 21, 4.24161005f, 17.0116901f, 7.8240099f },
    { 21, -6.80980015f, 16.2640591f, 3.59699988f },
    { 21, -2.83983994f, 16.4162807f, -5.24518013f },
    { 21, -3.37844992f, 10.6631403f, -7.30986023f },
    { 21, 7.51881981f, 14.0625296f, -2.96985006f },
    { 21, -4.8404398f, 13.6599798f, -5.88948011f },
    { 21, -7.75613022f, 14.57444f, -3.10718989f },
    { 21, -6.9238801f, 12.1234703f, -5.11900997f },
    { 21, -1.89839005f, 18.3911591f, 5.15606022f },
    { 21, -1.21085f, 18.1931095f, -2.53038001f },
    { 21, -3.76754999f, 18.1178493f, 0.85108f },
    { 21, -6.0318799f, 16.5901909f, -1.58239996f },
    { 21, -3.3269701f, 17.0169201f, 8.09971046f },
};

F1HeldCurveKey D_00350820[8] = {
    { 68, -0.456970006f, 0.231619999f, 1.43893003f },
    { 68, 1.08348f, 0.166720003f, 1.08986998f },
    { 68, -0.560699999f, -0.477710009f, 1.30637002f },
    { 68, 0.830420017f, -0.462309986f, 1.07289004f },
    { 69, 0.458719999f, 0.219610006f, 1.43893003f },
    { 69, -1.08171999f, 0.154709995f, 1.08986998f },
    { 69, 0.562460005f, -0.489719987f, 1.30637002f },
    { 69, -0.828670025f, -0.474319994f, 1.07289004f },
};

F1HeldCurveKey D_003508A0[13] = {
    { 21, -2.22363305f, 14.3567724f, 9.25113106f },
    { 21, -4.37473392f, 14.2531338f, 7.91768217f },
    { 21, -5.30897188f, 13.9060278f, 7.3846488f },
    { 21, 1.87456703f, 14.3567724f, 9.25113106f },
    { 21, 4.37473392f, 14.2531338f, 7.91768217f },
    { 21, 5.30897188f, 13.8965063f, 7.29367018f },
    { 21, 7.23999405f, -0.148309007f, -2.1312449f },
    { 21, 5.3568368f, -0.87629801f, -4.79688406f },
    { 21, 2.60772491f, -1.35472202f, -6.57865906f },
    { 21, -0.021683f, -1.83106399f, -6.94956923f },
    { 21, -7.23999405f, -0.148309007f, -2.1312449f },
    { 21, -5.3568368f, -0.87629801f, -4.79688406f },
    { 21, -2.60772491f, -1.354707f, -6.57865906f },
};

F1HeldCurveKey D_00350970[9] = {
    { 68, -0.809078991f, 0.155348003f, 1.49482799f },
    { 68, 0.421914995f, 0.247114003f, 1.262272f },
    { 68, -0.0423679985f, -1.91919506f, 2.26976395f },
    { 68, -1.06571996f, -2.02133703f, 2.46137404f },
    { 69, 0.598453999f, 0.155348003f, 1.49482799f },
    { 69, -0.632539988f, 0.247114003f, 1.262272f },
    { 69, -0.168257996f, -1.91919506f, 2.26976395f },
    { 69, 0.855094016f, -2.02133703f, 2.46137404f },
    { 21, 0.0f, 7.32687998f, 10.004056f },
};

F1HeldCurveKey D_00350A00[2] = {
    { 21, 3.54018998f, 6.78135014f, 12.4484501f },
    { 21, -3.53900003f, 6.78100014f, 12.448f },
};

F1HeldCurveKey D_00350A20[12] = {
    { 21, -4.12710524f, 11.3284979f, 5.06115723f },
    { 21, -3.63838601f, 3.78767991f, -3.59938002f },
    { 21, 3.74193096f, 4.46886301f, -4.17679977f },
    { 21, 3.5288651f, 11.7025671f, 4.18222904f },
    { 68, -0.774564981f, -0.625437975f, 1.36816299f },
    { 68, -0.779285014f, 0.156719998f, 1.43552804f },
    { 68, 0.588271976f, 0.178005993f, 1.68262696f },
    { 68, 0.471554995f, -0.697260976f, 1.67438805f },
    { 69, -0.630034983f, -0.74219799f, 1.62722695f },
    { 69, -0.723689973f, 0.195050001f, 1.70127296f },
    { 69, 0.680917978f, 0.164967f, 1.453866f },
    { 69, 0.698916018f, -0.670368016f, 1.36536801f },
};

F1HeldCurveKey D_00350AE0[24] = {
    { 21, -5.82565117f, 12.8608541f, 7.4511528f },
    { 21, -3.30271101f, 12.1970129f, 10.3178473f },
    { 21, 9.03351593f, 7.71224117f, 1.37254703f },
    { 21, -7.41944981f, 7.65062618f, 3.2376101f },
    { 21, 8.50098705f, 7.55626583f, -0.0706430003f },
    { 21, 8.00658417f, 2.98084092f, -2.21735811f },
    { 21, -6.27473783f, 2.63031602f, -6.02448416f },
    { 21, -2.61552405f, 2.47868991f, -8.2952013f },
    { 21, -7.64588118f, 6.50981808f, -0.616770983f },
    { 21, -7.07998323f, 2.66857004f, -1.40362f },
    { 21, -8.50995064f, 9.65207481f, -1.07181597f },
    { 21, -8.5632906f, 2.84176493f, -3.39385509f },
    { 21, -2.63432789f, 15.9275885f, 9.64514923f },
    { 21, 7.14634514f, 9.28031826f, 3.35414004f },
    { 21, -0.776934028f, 11.4977713f, 11.506815f },
    { 21, 2.28462601f, 11.7495556f, 11.428731f },
    { 21, 4.57706213f, 12.0589972f, 10.3539906f },
    { 21, 6.26375198f, 11.607749f, 8.33628464f },
    { 21, 2.12051511f, 2.7590549f, -8.49890137f },
    { 21, 4.97149992f, 2.35517001f, -7.01012087f },
    { 21, 8.30411625f, 2.94135189f, -3.23916698f },
    { 21, 8.19058514f, 3.09192491f, -4.91862488f },
    { 21, -8.39161968f, 11.7414608f, 3.79506707f },
    { 21, -9.2109251f, 10.0887671f, -1.85833502f },
};

F1HeldCurveKey D_00350C60[8] = {
    { 68, -0.510429978f, 0.00557200005f, 1.645432f },
    { 68, 0.824344993f, -0.0220079999f, 1.39495206f },
    { 68, 0.857897997f, -0.458287001f, 1.09817302f },
    { 68, -0.375714004f, -0.541081011f, 1.36686802f },
    { 69, 0.489311993f, 0.00557200005f, 1.645432f },
    { 69, -0.845462978f, -0.0220079999f, 1.39495206f },
    { 69, -0.879015982f, -0.458287001f, 1.09817302f },
    { 69, 0.354595989f, -0.541081011f, 1.36686802f },
};

F1HeldCurveKey D_00350CE0[15] = {
    { 3, -20.9622822f, -1.58176506f, 2.37037492f },
    { 3, -21.2903671f, 5.85419798f, 12.5390892f },
    { 3, -20.7453938f, 7.60385084f, 11.1071939f },
    { 3, -7.43318987f, 7.62627697f, 4.2737031f },
    { 3, -15.6171865f, 6.57735014f, 14.9443684f },
    { 3, -20.803791f, -0.979076982f, 0.507339001f },
    { 3, -7.06409121f, 5.31209517f, 6.98888683f },
    { 3, -7.5983572f, 7.17196989f, 6.16675711f },
    { 3, -9.32698154f, 9.54161835f, 7.5252738f },
    { 3, -22.5109119f, 3.21272612f, 10.6080942f },
    { 3, -22.8095455f, 0.60303098f, 7.9752121f },
    { 3, -10.565815f, 8.5551939f, 11.4046049f },
    { 3, -12.7122622f, 8.75168228f, 12.629714f },
    { 3, -15.2417116f, 1.89171898f, 15.7381086f },
    { 3, -6.888556f, 1.41209698f, 9.28367329f },
};

F1HeldCurveKey D_00350DD0[8] = {
    { 68, -0.60364598f, 0.142133996f, 2.12646794f },
    { 68, 1.10810304f, 0.0695929974f, 1.57225096f },
    { 68, 1.03788102f, -0.381478995f, 1.46463501f },
    { 68, -0.405167013f, -0.298554987f, 1.955531f },
    { 69, -1.05152404f, -0.385892004f, 1.46463501f },
    { 69, 0.391523987f, -0.302967995f, 1.955531f },
    { 69, 0.590003014f, 0.137721002f, 2.12646794f },
    { 69, -1.12174594f, 0.065181002f, 1.57225096f },
};

F1HeldCurveKey D_00350E50[8] = {
    { 21, 2.85992599f, 15.5369482f, 7.58349514f },
    { 21, 1.73193002f, 15.7954168f, 8.13300896f },
    { 21, 0.886078f, 16.0106564f, 8.45393276f },
    { 21, -5.26051521f, 15.100234f, 5.30063581f },
    { 21, -2.85992599f, 15.5369482f, 7.58349514f },
    { 21, -1.73193002f, 15.7954168f, 8.13300896f },
    { 21, -0.886078f, 16.0106564f, 8.45393276f },
    { 21, 5.26051521f, 15.100234f, 5.30063581f },
};

F1HeldCurveKey D_00350ED0[8] = {
    { 68, -0.410672009f, 0.104982004f, 1.484864f },
    { 68, 0.782667994f, 0.0576950014f, 1.11210704f },
    { 68, 0.826798975f, -0.420462012f, 1.08294296f },
    { 68, -0.410773009f, -0.479063004f, 1.46440101f },
    { 69, 0.420677006f, 0.104982004f, 1.484864f },
    { 69, -0.772662997f, 0.0576950014f, 1.11210704f },
    { 69, -0.816793978f, -0.420462012f, 1.08294296f },
    { 69, 0.420778006f, -0.479063004f, 1.46440101f },
};

F1HeldCurveKey D_00350F50[20] = {
    { 21, 5.80255795f, 2.73340511f, -4.67013216f },
    { 21, 1.11061502f, 2.11135697f, -6.77559805f },
    { 21, 3.91308999f, 2.59767795f, -5.84898281f },
    { 21, 2.06377506f, 1.93812394f, -6.89070797f },
    { 21, 5.93147707f, 2.76280904f, -3.86185694f },
    { 21, 7.24567795f, 2.94702005f, -2.96854901f },
    { 21, -5.80255795f, 2.73340511f, -4.67013216f },
    { 21, -1.11061502f, 2.11135697f, -6.77559805f },
    { 21, -3.91308999f, 2.59767795f, -5.84898281f },
    { 21, -2.06377602f, 1.93813205f, -6.89070797f },
    { 21, -5.93147707f, 2.76280904f, -3.86185694f },
    { 21, -7.24567795f, 2.94702005f, -2.96854901f },
    { 68, -0.455274999f, -0.38666001f, 1.31948495f },
    { 68, 0.673115015f, -0.542002022f, 1.22918904f },
    { 68, 0.718311012f, -0.991097987f, 1.07557499f },
    { 68, -0.548085988f, -0.830500007f, 1.19186699f },
    { 69, 0.468387991f, -0.391072005f, 1.31948495f },
    { 69, -0.660003006f, -0.546414018f, 1.16925097f },
    { 69, -0.705199003f, -0.995518982f, 1.07557404f },
    { 69, 0.561197996f, -0.834919989f, 1.19186604f },
};

F1HeldCurveKey D_00351090[14] = {
    { 21, -4.76823711f, 8.15151119f, 8.114645f },
    { 21, -6.08320379f, 8.15515041f, 5.94115591f },
    { 21, -1.61714697f, 9.70835781f, 10.4335947f },
    { 21, 1.96031499f, 11.569663f, 8.85863495f },
    { 21, 0.721760988f, 11.8281775f, 9.72092438f },
    { 21, -3.02277493f, 10.5771008f, 9.90056705f },
    { 68, -0.466203988f, 0.269522995f, 1.86701703f },
    { 68, -0.456057996f, -0.33595401f, 1.791821f },
    { 68, 0.695900977f, -0.261895001f, 1.63151896f },
    { 68, 0.659610987f, 0.275947005f, 1.70651495f },
    { 69, 0.444063008f, 0.269522995f, 1.86910701f },
    { 69, 0.453595012f, -0.335961014f, 1.79391003f },
    { 69, -0.678124011f, -0.261902988f, 1.65554905f },
    { 69, -0.652038991f, 0.275938988f, 1.73054504f },
};

F1HeldCurveKey D_00351170[14] = {
    { 21, -4.76823711f, 8.15151119f, 8.114645f },
    { 21, -6.08320379f, 8.15515041f, 5.94115591f },
    { 21, -1.61714697f, 9.70835781f, 10.4335947f },
    { 21, 1.96031499f, 11.569663f, 8.85863495f },
    { 21, 0.721760988f, 11.8281775f, 9.72092438f },
    { 21, -3.02277493f, 10.5771008f, 9.90056705f },
    { 68, -0.466203988f, 0.269522995f, 1.86701703f },
    { 68, -0.456057996f, -0.33595401f, 1.791821f },
    { 68, 0.695900977f, -0.261895001f, 1.63151896f },
    { 68, 0.659610987f, 0.275947005f, 1.70651495f },
    { 69, 0.444063008f, 0.269522995f, 1.86910701f },
    { 69, 0.453595012f, -0.335961014f, 1.79391003f },
    { 69, -0.678124011f, -0.261902988f, 1.65554905f },
    { 69, -0.652038991f, 0.275938988f, 1.73054504f },
};

F1HeldCurveKey D_00351250[20] = {
    { 21, -4.76823711f, 8.15151119f, 8.114645f },
    { 21, -6.08320379f, 8.15515041f, 5.94115591f },
    { 21, -1.61714697f, 9.70835781f, 10.4335947f },
    { 21, 1.96031499f, 11.569663f, 8.85863495f },
    { 21, 0.721760988f, 11.8281775f, 9.72092438f },
    { 21, -3.02277493f, 10.5771008f, 9.90056705f },
    { 68, -0.466203988f, 0.269522995f, 1.86701703f },
    { 68, -0.456057996f, -0.33595401f, 1.791821f },
    { 68, 0.695900977f, -0.261895001f, 1.63151896f },
    { 68, 0.659610987f, 0.275947005f, 1.70651495f },
    { 69, 0.444063008f, 0.269522995f, 1.86910701f },
    { 69, 0.453595012f, -0.335961014f, 1.79391003f },
    { 69, -0.678124011f, -0.261902988f, 1.65554905f },
    { 69, -0.652038991f, 0.275938988f, 1.73054504f },
    { 21, -6.83073187f, -4.42738295f, 12.9494286f },
    { 21, -13.276926f, -3.59175491f, 11.4953632f },
    { 21, -15.8602314f, -2.21328712f, 5.53163624f },
    { 21, 10.0420666f, -2.39403892f, -12.251173f },
    { 21, 3.93534207f, -3.32838798f, -13.567565f },
    { 21, -3.5907619f, -3.38814497f, -13.3934069f },
};

F1HeldCurveKey D_00351390[8] = {
    { 68, -0.527032971f, -0.0523249991f, 1.43476403f },
    { 68, 0.69698298f, -0.104197003f, 1.162305f },
    { 68, 0.646211028f, -0.439532012f, 0.883036971f },
    { 68, -0.613870978f, -0.44581899f, 1.12375295f },
    { 69, 0.520711005f, -0.0523249991f, 1.43476403f },
    { 69, -0.703305006f, -0.104197003f, 1.162305f },
    { 69, 0.607549012f, -0.44581899f, 1.12082696f },
    { 69, -0.652531981f, -0.439532012f, 0.883036971f },
};

F1HeldCurveKey D_00351410[24] = {
    { 21, 2.68787193f, 15.2474117f, 9.52143478f },
    { 21, -2.65857697f, 15.0297527f, 9.45157146f },
    { 21, 0.455377996f, 16.5001736f, 11.0997705f },
    { 21, 5.52447701f, 15.0563107f, 7.6140089f },
    { 21, 5.95831108f, 15.5189962f, 6.20977592f },
    { 21, 6.61117315f, 15.7404699f, 4.07733107f },
    { 21, 6.68982601f, 16.2193737f, 1.86344194f },
    { 21, 5.47539091f, 13.4162741f, -5.13309813f },
    { 21, 6.094275f, 14.9595404f, -3.39584494f },
    { 21, 6.80638504f, 15.5515347f, -0.165695995f },
    { 21, 6.41519499f, 15.1126699f, -1.88918996f },
    { 21, 5.45242977f, 16.0065441f, 7.7162838f },
    { 21, -5.34797192f, 15.2485418f, 7.92174816f },
    { 21, -6.52866983f, 15.0076427f, -2.205971f },
    { 21, -6.154531f, 14.2837887f, -3.548347f },
    { 21, -6.67160892f, 15.5286398f, -0.322035998f },
    { 21, -6.79665709f, 15.7997961f, 1.44718599f },
    { 21, -6.48436022f, 15.6625118f, 4.35904884f },
    { 21, -5.92390108f, 15.3539801f, 6.79770994f },
    { 21, -1.51601601f, 15.7044048f, 10.9496241f },
    { 21, -3.404814f, 16.6777554f, 9.68609524f },
    { 21, 1.61961198f, 16.2970791f, 10.9926796f },
    { 21, 3.404814f, 16.9998608f, 9.69944859f },
    { 21, -0.0327299982f, 17.8927364f, -2.46148992f },
};

F1HeldCurveKey D_00351590[8] = {
    { 68, -0.625072002f, 0.0445629992f, 1.26245701f },
    { 68, 0.892431021f, -0.0898820013f, 0.880083978f },
    { 68, 0.857900023f, -0.564002991f, 0.668923974f },
    { 68, -0.525186002f, -0.612708986f, 1.07427895f },
    { 69, 0.618749976f, 0.0445710011f, 1.26245797f },
    { 69, -0.898752987f, -0.0898820013f, 0.880083978f },
    { 69, -0.858491004f, -0.564002991f, 0.672064006f },
    { 69, 0.524186015f, -0.612708986f, 1.07741904f },
};

F1HeldCurveKey D_00351610[16] = {
    { 21, 0.0f, 1.88004696f, -20.5760918f },
    { 21, 3.36176205f, 2.05778193f, -19.3983631f },
    { 21, 4.99843597f, 4.60201693f, -18.8807144f },
    { 21, 1.75405896f, 3.17071891f, -20.6174564f },
    { 21, -1.75775301f, 3.15374398f, -20.6142864f },
    { 21, 6.70935583f, 6.27865982f, -16.3831463f },
    { 21, -6.70935488f, 6.27865982f, -16.3831463f },
    { 21, 5.67567921f, 13.7701225f, -18.6309719f },
    { 21, 5.43888903f, 16.2547569f, -14.7095089f },
    { 21, 2.48431206f, 17.0107002f, -9.23163319f },
    { 21, 0.0473800004f, 16.9588909f, -7.59251595f },
    { 21, -5.43888903f, 16.2547569f, -14.7095089f },
    { 21, -5.67567921f, 13.7701225f, -18.6309719f },
    { 21, -2.48431206f, 17.0107002f, -9.23163319f },
    { 21, -3.36176205f, 2.05778193f, -19.3983631f },
    { 21, -4.99843597f, 4.60201693f, -18.8807144f },
};

F1HeldCurveKey D_00351710[15] = {
    { 21, 1.56271195f, -0.416355014f, -6.26514482f },
    { 21, -1.56271195f, -0.416361988f, -6.26514482f },
    { 21, 0.00456700008f, -2.81458592f, -6.1432972f },
    { 21, 0.0f, -4.93759489f, -6.5494709f },
    { 21, -1.781394f, -4.98433208f, -6.89154005f },
    { 21, 0.0f, -4.97766399f, -6.20683098f },
    { 21, 1.781394f, -4.98433208f, -6.89154005f },
    { 21, -1.11654401f, 0.375084013f, -11.363986f },
    { 21, 0.404098988f, 0.385138988f, -11.8309908f },
    { 21, 0.467409015f, 0.049637001f, -12.1590385f },
    { 21, -0.800956011f, -0.0822449997f, -11.5376654f },
    { 21, 0.905919015f, 0.375084013f, -11.363987f },
    { 21, -0.61472398f, 0.385138988f, -11.8309908f },
    { 21, -0.678034008f, 0.049637001f, -12.1590385f },
    { 21, 0.590330005f, -0.0822449997f, -11.5376644f },
};

F1HeldCurveKey D_00351800[8] = {
    { 68, -0.740666986f, -0.0853310004f, 1.54592299f },
    { 68, 0.719002008f, -0.132374004f, 1.27056599f },
    { 68, 0.781781018f, -0.525807023f, 1.014889f },
    { 68, -0.56821698f, -0.613537014f, 1.27984798f },
    { 69, 0.751498997f, -0.07993f, 1.54592299f },
    { 69, -0.718429029f, -0.135242999f, 1.27079105f },
    { 69, -0.781984985f, -0.534373999f, 1.01511395f },
    { 69, 0.567290008f, -0.614811003f, 1.27984798f },
};

F1HeldCurveKey D_00351880[5] = {
    { 21, -3.84029508f, 15.8931341f, 7.39391279f },
    { 21, -5.07645321f, 14.4274426f, 4.42538214f },
    { 21, 1.08407795f, 15.3994045f, 8.93459702f },
    { 21, 3.37340307f, 14.2866583f, 4.50981522f },
    { 21, 4.46106386f, 14.8190908f, 8.4643116f },
};

F1HeldCurveKey D_003518D0[8] = {
    { 21, -2.1766789f, 7.98206997f, 10.2317905f },
    { 21, -3.48940492f, 8.0060339f, 10.0341101f },
    { 21, -3.34722304f, 7.65397501f, 9.97807312f },
    { 21, -2.29284906f, 7.58912516f, 10.1572638f },
    { 21, 2.1766789f, 7.98206997f, 10.2317905f },
    { 21, 3.48940492f, 8.00602627f, 10.0341101f },
    { 21, 3.34722304f, 7.65397501f, 9.97807312f },
    { 21, 2.29284906f, 7.58913279f, 10.1572638f },
};

F1HeldCurveKey D_00351950[8] = {
    { 68, -0.598304987f, -0.219937995f, 1.53632998f },
    { 68, 0.569400012f, -0.128171995f, 1.30350494f },
    { 68, 0.543739974f, -0.521275997f, 1.04646301f },
    { 68, -0.59799701f, -0.659901977f, 1.32191896f },
    { 69, 0.554159999f, -0.659726977f, 1.32191896f },
    { 69, -0.587309003f, -0.521275997f, 1.04646301f },
    { 69, -0.612969995f, -0.128171995f, 1.303774f },
    { 69, 0.554735005f, -0.219937995f, 1.53632998f },
};

F1HeldCurveKey D_003519D0[8] = {
    { 68, -0.750424027f, -0.156636998f, 1.15235102f },
    { 68, 0.519061983f, -0.111607999f, 1.02194297f },
    { 68, 0.518348992f, -0.612913013f, 0.801531971f },
    { 68, -0.690509021f, -0.718846977f, 0.996939003f },
    { 69, 0.569598019f, -0.718846977f, 0.996939003f },
    { 69, -0.639261007f, -0.634869993f, 0.839336991f },
    { 69, -0.626060009f, -0.237737f, 1.06690502f },
    { 69, 0.629512012f, -0.224744007f, 1.15235102f },
};

F1HeldCurveKey D_00351A50[30] = {
    { 21, 7.3621068f, 10.0072012f, 2.69795203f },
    { 21, 3.98927593f, 16.3874111f, 8.49160767f },
    { 21, 1.42999494f, 16.8609848f, 9.68962193f },
    { 21, 6.75572014f, 13.1936789f, 4.92062616f },
    { 21, 5.93951607f, 15.558547f, 6.940763f },
    { 21, 2.74329591f, 17.9858398f, 7.4255681f },
    { 21, -6.66749001f, 14.1877432f, 4.56093884f },
    { 21, 6.66749001f, 14.1877432f, 4.56093884f },
    { 21, -1.42999494f, 16.8609848f, 9.68962193f },
    { 21, -3.98927593f, 16.3874111f, 8.49160767f },
    { 21, -5.89956188f, 15.558547f, 6.940763f },
    { 21, -6.75572014f, 13.1733541f, 4.88028479f },
    { 21, -7.3621068f, 10.0072012f, 2.69795203f },
    { 21, -2.74329591f, 17.9858398f, 7.4255681f },
    { 21, 7.48738194f, 9.5479269f, 2.76152611f },
    { 21, 3.95112705f, 16.2893581f, 8.68452835f },
    { 21, 1.42999494f, 16.6446667f, 9.78860474f },
    { 21, 7.06802082f, 13.125701f, 4.80995417f },
    { 21, 5.92994595f, 15.555625f, 7.09033918f },
    { 21, 2.70974493f, 17.7695217f, 7.51739216f },
    { 21, 6.64472818f, 16.0458202f, 5.04885292f },
    { 21, 7.86556005f, 12.9102774f, 2.80040312f },
    { 21, -7.39923477f, 9.5479269f, 2.76152611f },
    { 21, -3.95112705f, 16.3262997f, 8.67561913f },
    { 21, -1.42999494f, 16.6446667f, 9.78860474f },
    { 21, -6.97742319f, 13.142333f, 4.78431797f },
    { 21, -5.89567518f, 15.5793829f, 7.09112501f },
    { 21, -2.70974493f, 17.7695217f, 7.51739216f },
    { 21, -6.48687601f, 16.0461254f, 5.04964018f },
    { 21, -7.77741289f, 12.9102774f, 2.75511408f },
};

F1HeldCurveKey D_00351C30[8] = {
    { 68, -0.536759973f, 0.104643002f, 1.38806498f },
    { 68, 0.676739991f, 0.164190993f, 1.233796f },
    { 68, 0.631896019f, -0.376549989f, 1.23119402f },
    { 68, -0.375268996f, -0.48160699f, 1.39407206f },
    { 69, 0.539892972f, 0.104447998f, 1.38806498f },
    { 69, -0.673608005f, 0.163995996f, 1.233796f },
    { 69, -0.628763974f, -0.376744986f, 1.20452499f },
    { 69, 0.378401011f, -0.481801987f, 1.36740899f },
};

F1HeldCurveKey D_00351CB0[10] = {
    { 21, 6.14775801f, 3.73252702f, -1.757375f },
    { 21, -6.14775801f, 3.73252702f, -1.757375f },
    { 21, 4.35930109f, 2.34144497f, -3.96914506f },
    { 21, -4.35930014f, 2.34144497f, -3.96914506f },
    { 21, 2.03168702f, 1.90202999f, -5.97324181f },
    { 21, -2.03168702f, 1.90202999f, -5.97324181f },
    { 21, 0.928762972f, 6.58772898f, 11.6292696f },
    { 21, -0.928762972f, 6.58772898f, 11.6292696f },
    { 21, 2.98179197f, 7.05832481f, 11.6533346f },
    { 21, -2.98179197f, 7.05832481f, 11.6533346f },
};

F1HeldCurveKey D_00351D50[8] = {
    { 69, -0.95660001f, 0.220816001f, 1.58481801f },
    { 69, 0.485368013f, 0.0764520019f, 1.78812003f },
    { 69, 0.40962401f, -0.414835006f, 1.549734f },
    { 69, -0.931096017f, -0.388018012f, 1.40923405f },
    { 68, -0.411013991f, -0.414835006f, 1.549734f },
    { 68, 0.929705977f, -0.388018012f, 1.40923405f },
    { 68, 0.95520997f, 0.220816001f, 1.58481801f },
    { 68, -0.486757994f, 0.0764520019f, 1.78812003f },
};

F1HeldCurveKey D_00351DD0[6] = {
    { 21, -7.04909611f, 6.57503414f, 5.54613686f },
    { 21, 6.75005102f, 7.845366f, 5.5740819f },
    { 21, -3.53942108f, 4.60568905f, 12.5089216f },
    { 21, 2.60921407f, 6.4394598f, 12.5089216f },
    { 21, -1.59354901f, 4.80014706f, 12.7391758f },
    { 21, 1.12022102f, 5.42772579f, 12.7397842f },
};

F1HeldCurveKey D_00351E30[8] = {
    { 69, 0.423725992f, -0.424827009f, 1.09055102f },
    { 69, -0.858564973f, -0.363669991f, 0.86491102f },
    { 69, -0.837018013f, 0.162476003f, 0.978366971f },
    { 69, 0.596085012f, 0.177223995f, 1.232867f },
    { 68, -0.439388007f, -0.412093014f, 1.094769f },
    { 68, 0.827400029f, -0.387984991f, 0.753148973f },
    { 68, 0.82941097f, 0.199112996f, 0.959553003f },
    { 68, -0.634536982f, 0.199212f, 1.21280301f },
};

F1HeldCurveKey D_00351EB0[6] = {
    { 21, -6.86924124f, 7.68127298f, 5.51713324f },
    { 21, 6.82878923f, 7.46391201f, 5.54507685f },
    { 21, -3.1397779f, 5.73197794f, 12.4509106f },
    { 21, 3.02568889f, 5.73196983f, 12.4509106f },
    { 21, -1.21945298f, 5.41866922f, 12.6849499f },
    { 21, 1.203035f, 5.33486795f, 12.6566162f },
};

F1HeldCurveKey D_00351F10[8] = {
    { 68, 0.423725992f, -0.424827009f, 1.09055102f },
    { 68, -0.858564973f, -0.363669991f, 0.86491102f },
    { 68, -0.837018013f, 0.162476003f, 0.978366971f },
    { 68, 0.596085012f, 0.177223995f, 1.232867f },
    { 69, -0.439388007f, -0.412093014f, 1.094769f },
    { 69, 0.827400029f, -0.387984991f, 0.753148973f },
    { 69, 0.82941097f, 0.199112996f, 0.959553003f },
    { 69, -0.634536982f, 0.199212f, 1.21280301f },
};

F1HeldCurveKey D_00351F90[31] = {
    { 21, 5.68240213f, 15.0040646f, 6.07463503f },
    { 21, 7.61547184f, 16.1199398f, 2.99882507f },
    { 21, 2.93365192f, 19.1296444f, 4.77617407f },
    { 21, 2.04148412f, 16.7033901f, 7.65863419f },
    { 21, 7.50454378f, 13.5452719f, 2.98802495f },
    { 21, 9.13284206f, 13.5084438f, -1.47386599f },
    { 21, 9.26437759f, 6.83821678f, -0.712827027f },
    { 21, 8.17871571f, 8.45149231f, 2.66612506f },
    { 21, 7.66964006f, 15.2147408f, -0.0302450005f },
    { 21, 7.75116682f, 15.3233366f, -3.24530411f },
    { 21, 8.6432457f, 9.24907875f, -0.593900979f },
    { 21, 7.87176323f, 7.04317808f, -4.93305111f },
    { 21, 8.63453293f, 8.53137779f, -2.94851089f },
    { 21, 2.23434806f, 19.5792618f, -0.655726016f },
    { 21, 2.47727704f, 18.8372269f, 3.31882405f },
    { 21, 9.14496517f, 8.63099003f, 2.77028394f },
    { 21, -6.07111311f, 14.4757452f, 5.95744801f },
    { 21, -7.53385592f, 15.9863501f, 2.83408093f },
    { 21, -3.96731496f, 19.0895939f, 4.42858505f },
    { 21, -2.51045203f, 16.6284542f, 7.5109129f },
    { 21, -7.90549278f, 13.5190039f, 2.98802495f },
    { 21, -9.13284302f, 13.5084438f, -1.47386599f },
    { 21, -9.85804558f, 6.70154381f, -0.832916975f },
    { 21, -8.4740963f, 8.12178707f, 2.57365108f },
    { 21, -7.37963915f, 15.1533651f, 0.611680984f },
    { 21, -7.77944994f, 15.544837f, -3.15365791f },
    { 21, -8.80682182f, 8.97594261f, -0.583705008f },
    { 21, -8.08872128f, 6.74830294f, -4.79674387f },
    { 21, -8.32794094f, 8.53137779f, -2.94851089f },
    { 21, -3.34298706f, 19.7313938f, -0.790184975f },
    { 21, -2.35735989f, 18.8613644f, 3.36455297f },
};

F1HeldCurveKey D_00352180[16] = {
    { 21, -6.07588816f, 12.1473446f, 4.34833288f },
    { 21, -2.84850502f, 14.878355f, 6.85299492f },
    { 21, 2.99269795f, 14.5034618f, 6.85299492f },
    { 21, 5.72982693f, 11.9454603f, 4.34833193f },
    { 21, 6.44739008f, 1.69307601f, -1.15841699f },
    { 21, 2.88562989f, 1.13944101f, -4.9000349f },
    { 21, -6.44739008f, 1.69308305f, -1.15841699f },
    { 21, -2.88562989f, 1.13943398f, -4.9000349f },
    { 69, 0.516686976f, -0.598416984f, 1.48847198f },
    { 69, -0.632435977f, -0.57071501f, 1.30001199f },
    { 69, -0.704299986f, -0.0189570002f, 1.30538499f },
    { 69, 0.669030011f, -0.00230999989f, 1.502069f },
    { 68, -0.682301998f, 0.00577000016f, 1.51193595f },
    { 68, 0.726584017f, 0.0368059985f, 1.30864704f },
    { 68, -0.538240016f, -0.598424971f, 1.430264f },
    { 68, 0.630595982f, -0.553587019f, 1.34317803f },
};

F1HeldCurveKey D_00352280[13] = {
    { 21, 9.36166954f, 12.0824604f, 4.31060982f },
    { 21, 7.89584017f, 13.4277096f, 9.83026028f },
    { 21, 6.40341997f, 13.8869495f, 12.7753096f },
    { 21, -2.58351994f, 16.8295498f, 12.7723598f },
    { 21, -5.58580017f, 15.0589104f, 11.3384104f },
    { 21, -7.84103012f, 13.3582697f, 8.81472969f },
    { 21, -9.36166954f, 12.0683899f, 4.31060982f },
    { 21, 1.66851997f, -0.756640017f, -6.78303003f },
    { 21, 4.78291988f, 0.235550001f, -6.00247002f },
    { 21, 7.61839008f, 2.16356993f, -4.43355989f },
    { 21, -1.66851997f, -0.756640017f, -6.78303003f },
    { 21, -4.78291988f, 0.235550001f, -6.00247002f },
    { 21, -7.61839008f, 2.16356993f, -4.43355989f },
};

F1HeldCurveKey D_00352350[16] = {
    { 80, -1.73945999f, 0.428820014f, 0.537f },
    { 80, 1.44437003f, -1.32822001f, -0.537410021f },
    { 80, -0.269499987f, -0.389109999f, -2.16978002f },
    { 80, 0.969799995f, -0.590330005f, 1.93744004f },
    { 87, 1.77855003f, 0.428820014f, 0.537f },
    { 87, -1.40526998f, -1.32822001f, -0.537410021f },
    { 87, 0.308589995f, -0.389109999f, -2.16978002f },
    { 87, -0.930710018f, -0.590330005f, 1.93744004f },
    { 68, 1.68559003f, 0.292140007f, 1.45176995f },
    { 68, -0.307469994f, 0.211349994f, 2.04812002f },
    { 68, 1.20477998f, -0.838980019f, 1.40945995f },
    { 68, -0.36045f, -1.12784004f, 1.89219999f },
    { 69, -1.68109f, 0.287730008f, 1.45176995f },
    { 69, -1.20027995f, -0.843389988f, 1.40945995f },
    { 69, 0.364950001f, -1.13224995f, 1.89219999f },
    { 69, 0.311969995f, 0.206939995f, 2.04812002f },
};

F1HeldCurveKey D_00352450[32] = {
    { 21, 8.50479221f, 4.73792219f, 2.71117902f },
    { 21, -7.89361477f, 5.37213087f, 2.82009506f },
    { 21, 2.2108171f, 12.1504364f, 11.0471373f },
    { 21, 3.44437408f, 11.8983002f, 8.62577534f },
    { 21, 5.23338604f, -0.990952015f, -4.33580017f },
    { 21, -3.13905501f, 7.34491682f, 10.3176661f },
    { 21, 9.25776386f, 2.35234809f, 0.0295589995f },
    { 21, 0.760213017f, 15.9593964f, 6.15787888f },
    { 21, 3.5704031f, 10.3675299f, 10.328949f },
    { 21, -7.13278723f, 3.61482906f, 3.33283806f },
    { 21, 4.43604422f, 10.8710318f, 5.83554983f },
    { 21, 1.398808f, 16.2349625f, 6.87991095f },
    { 21, -8.33683395f, 6.20546722f, 2.0704751f },
    { 21, 0.312234014f, 15.442687f, 8.2315836f },
    { 21, -7.64459991f, 4.00515699f, 3.27935195f },
    { 21, 1.25109899f, 15.9578695f, 6.08766222f },
    { 21, 6.01827383f, 1.72922504f, -2.899683f },
    { 21, 6.93632793f, 4.28589582f, -4.08360195f },
    { 21, -4.31099892f, 12.8067617f, 6.09856081f },
    { 21, -6.48541021f, 0.0114280004f, -2.55319691f },
    { 21, -6.58428097f, 4.2009201f, -3.35424995f },
    { 21, -5.55065918f, 2.80150509f, -3.71996999f },
    { 21, -5.95991087f, 2.15691304f, -3.85679007f },
    { 21, 6.37760878f, 0.631873012f, -3.23043609f },
    { 21, 3.7461369f, 0.537222981f, -6.7038331f },
    { 21, 2.38424492f, -1.52494895f, -11.4026394f },
    { 21, 1.10867906f, 1.50801003f, -12.0764074f },
    { 21, 0.362309009f, 0.432043999f, -11.7977571f },
    { 21, 3.17736101f, 0.0061639999f, -9.60493565f },
    { 21, -0.0217279997f, 0.80311501f, -9.20065784f },
    { 21, -0.423913002f, -1.85521805f, -11.8017416f },
    { 21, 1.70611f, 0.0923530012f, -12.7662134f },
};

F1HeldCurveKey D_00352650[11] = {
    { 21, -3.39203811f, 12.1327887f, 8.38239479f },
    { 21, -3.17043495f, 12.5744934f, 10.3466854f },
    { 21, 4.44514608f, 10.3018494f, 7.93896294f },
    { 68, -1.05470395f, -0.324108988f, 2.12528396f },
    { 68, 0.496021003f, -0.448911011f, 1.787642f },
    { 68, 0.263520986f, -1.04285097f, 1.53116703f },
    { 68, -1.00312603f, -1.12682796f, 1.74812603f },
    { 69, 0.844078004f, -0.0587860011f, 1.71934605f },
    { 69, -0.765248001f, 0.0246559996f, 1.33863401f },
    { 69, 0.792500019f, -0.861504972f, 1.29911804f },
    { 69, -0.474146992f, -0.814432025f, 1.08215904f },
};

F1HeldCurveKey D_00352700[16] = {
    { 21, 2.86706495f, 13.5185919f, 8.04591942f },
    { 21, 5.92847109f, 10.3961716f, 7.8061142f },
    { 21, 4.21851921f, 13.6136541f, 8.4137764f },
    { 21, 5.8570528f, 7.40186882f, 5.05830288f },
    { 21, -4.10942221f, 14.1893301f, 7.73282719f },
    { 21, -5.51670885f, 9.45718956f, 7.00743818f },
    { 21, 2.32010603f, -2.99631596f, -4.98273611f },
    { 21, -0.113715f, -3.48195791f, -5.2607131f },
    { 21, 3.35679412f, -1.40902495f, -1.37152696f },
    { 21, -1.89174104f, -3.16810703f, -4.72732592f },
    { 21, -3.11828804f, -1.60009098f, -1.31863105f },
    { 21, 1.80015099f, -3.08176494f, -4.84745121f },
    { 21, 1.60270703f, 14.1798391f, 7.658144f },
    { 21, -2.84335303f, 15.2262793f, 6.35055208f },
    { 21, -1.626266f, 13.2964392f, 9.6578989f },
    { 21, -2.83772111f, 14.2909079f, 8.68300629f },
};

F1HeldCurveKey D_00352800[12] = {
    { 21, 2.00276089f, -4.49858093f, -0.239182994f },
    { 21, -2.00276089f, -4.49858904f, -0.239182994f },
    { 21, 0.0f, -4.5762558f, 1.03447497f },
    { 21, -0.0f, -4.46326494f, -2.08455205f },
    { 69, -0.880856991f, -0.218209997f, 1.16101599f },
    { 69, 0.463263005f, -0.391930997f, 1.463884f },
    { 69, 0.500259995f, 0.303510994f, 1.64001405f },
    { 69, -0.929978013f, 0.425444007f, 1.34846401f },
    { 68, 0.794999003f, -0.239610001f, 1.03810298f },
    { 68, -0.460913986f, -0.413331985f, 1.34097099f },
    { 68, -0.469808996f, 0.252240986f, 1.58475196f },
    { 68, 0.943892002f, 0.410299987f, 1.26414502f },
};

F1HeldCurveKey D_003528C0[26] = {
    { 21, 6.35863686f, 7.64902401f, 4.118999f },
    { 21, 5.74817181f, 1.90411997f, -1.60817897f },
    { 21, 6.46620178f, 7.17563486f, 3.4635191f },
    { 21, -1.55479097f, 13.9703283f, 7.43420887f },
    { 21, 2.68569803f, 11.5162258f, -7.36009216f },
    { 21, -2.39660311f, 11.820487f, -7.51729202f },
    { 21, 3.33238792f, 10.8313131f, -7.8444829f },
    { 21, -2.9683671f, 10.7256689f, -7.74313593f },
    { 21, -2.96045899f, 2.35671091f, -6.90140104f },
    { 21, 3.27852798f, 2.73050594f, -7.66439676f },
    { 21, 6.8006072f, 7.41277218f, -3.14504099f },
    { 21, 2.1527369f, 0.391988993f, -6.23884487f },
    { 21, -4.10785007f, 2.73343492f, -5.89857578f },
    { 21, 4.02592611f, 1.24670994f, -5.90368891f },
    { 21, -7.17825413f, 5.08920908f, -3.0959971f },
    { 21, -0.355055004f, 4.70206308f, -10.4463968f },
    { 21, 0.963185012f, 5.28714609f, -10.1992464f },
    { 21, 0.188096002f, 13.4668798f, 9.21035576f },
    { 21, 4.76274395f, 11.4265347f, 6.975945f },
    { 21, -5.75656986f, 1.91759396f, -1.62188399f },
    { 21, 1.84944499f, 11.2438259f, -9.03005409f },
    { 21, -1.81663501f, 11.2179251f, -9.23251343f },
    { 21, 1.28887105f, 12.2092314f, -9.04779911f },
    { 21, -1.030617f, 12.2092161f, -9.09520817f },
    { 21, 1.88649499f, 10.3391247f, -9.65798664f },
    { 21, -1.85046601f, 10.3365393f, -9.6119976f },
};

F1HeldCurveKey D_00352A60[14] = {
    { 81, 0.861415029f, -1.51081896f, 0.243830994f },
    { 76, 0.410277009f, -0.794228971f, -0.826116025f },
    { 85, -0.0507740006f, -0.536561012f, -0.724888027f },
    { 21, 3.70013309f, -2.05381107f, -3.36486101f },
    { 21, 0.0045210002f, -3.0156641f, -4.47994423f },
    { 21, -3.33954597f, -2.74095297f, -3.27867007f },
    { 68, -0.402200997f, -0.554149985f, 1.57327402f },
    { 68, 0.875548005f, -0.444249004f, 1.36606598f },
    { 68, 0.890881002f, 0.38153401f, 1.36709201f },
    { 68, -0.319788992f, 0.435160995f, 1.75418699f },
    { 69, 0.393276989f, -0.554813027f, 1.57327402f },
    { 69, -0.884472013f, -0.444911003f, 1.36606598f },
    { 69, -0.899805009f, 0.380872011f, 1.36709201f },
    { 69, 0.310864002f, 0.434498996f, 1.75810897f },
};

F1HeldCurveKey D_00352B40[12] = {
    { 68, -0.374045014f, 0.0841370001f, 1.05797195f },
    { 68, 0.98101902f, 0.00540200016f, 0.59366101f },
    { 68, 0.746996999f, -0.540679991f, 0.487827003f },
    { 68, -0.377258003f, -0.627312005f, 0.853694022f },
    { 69, 0.374045014f, 0.0841370001f, 1.057971f },
    { 69, -0.98101902f, 0.00540200016f, 0.593659997f },
    { 69, -0.746996999f, -0.523154974f, 0.48782599f },
    { 69, 0.377258003f, -0.627312005f, 0.853694022f },
    { 3, 19.3338737f, -12.7775421f, 15.9675989f },
    { 3, 22.7776489f, -14.4995117f, 15.4897776f },
    { 3, 25.1217155f, -16.8561974f, 14.3336201f },
    { 3, 24.4049072f, -18.0641098f, 12.3283291f },
};

F1HeldCurveKey D_00352C00[13] = {
    { 21, 0.0f, 10.3710928f, 15.2225876f },
    { 68, -0.374045014f, 0.0841370001f, 1.05797195f },
    { 68, 0.98101902f, 0.00540200016f, 0.59366101f },
    { 68, 0.746996999f, -0.540679991f, 0.487827003f },
    { 68, -0.377258003f, -0.627312005f, 0.853694022f },
    { 69, 0.374045014f, 0.0841370001f, 1.057971f },
    { 69, -0.98101902f, 0.00540200016f, 0.593659997f },
    { 69, -0.746996999f, -0.523154974f, 0.48782599f },
    { 69, 0.377258003f, -0.627312005f, 0.853694022f },
    { 21, -4.30285215f, 3.22040391f, 9.2353611f },
    { 21, -2.58314991f, 3.03006601f, 11.7559433f },
    { 21, 2.58314991f, 3.03006601f, 11.7559423f },
    { 21, 4.30285215f, 3.22041988f, 9.23536205f },
};

F1HeldCurveKey D_00352CD0[8] = {
    { 68, -0.683920026f, 0.0503199995f, 1.42103004f },
    { 68, 0.746439993f, 0.0788699985f, 1.24728f },
    { 68, -0.547379971f, -0.551159978f, 1.28745997f },
    { 68, 0.768599987f, -0.467579991f, 1.20409f },
    { 69, 0.685069978f, 0.0503199995f, 1.42103004f },
    { 69, -0.745280027f, 0.0788699985f, 1.24728f },
    { 69, 0.548539996f, -0.551159978f, 1.28745997f },
    { 69, -0.768869996f, -0.470910013f, 1.18262994f },
};

F1HeldCurveKey D_00352D50[11] = {
    { 21, -6.93692017f, 2.06050992f, 1.03008997f },
    { 21, -6.92540979f, 1.81505001f, 0.565150023f },
    { 21, -4.61385012f, 8.34521961f, 8.89288998f },
    { 68, -0.38617f, -0.0736899972f, 1.01277995f },
    { 68, 0.892849982f, -0.123800002f, 0.796079993f },
    { 68, 0.613709986f, -0.544009984f, 0.755850017f },
    { 68, -0.500530005f, -0.616020024f, 0.965020001f },
    { 69, -0.605610013f, -0.541320026f, 0.755850017f },
    { 69, 0.508629978f, -0.613330007f, 0.965020001f },
    { 69, 0.394270003f, -0.0709900036f, 1.01277995f },
    { 69, -0.884750009f, -0.121100001f, 0.796079993f },
};

F1HeldCurveKey D_00352E00[8] = {
    { 68, -0.512921989f, -0.0195540003f, 1.22275198f },
    { 68, 0.729547977f, -0.138840005f, 0.885058999f },
    { 68, 0.768522978f, -0.634377003f, 0.713442981f },
    { 68, -0.529150009f, -0.624419987f, 0.984012008f },
    { 69, 0.506600022f, -0.0195540003f, 1.22275198f },
    { 69, -0.735870004f, -0.138840005f, 0.885058999f },
    { 69, -0.774105012f, -0.634377003f, 0.715460002f },
    { 69, 0.523567975f, -0.624419987f, 0.986029029f },
};

F1HeldCurveKey D_00352E80[8] = {
    { 68, -0.512921989f, -0.0195540003f, 1.22275198f },
    { 68, 0.729547977f, -0.138840005f, 0.885058999f },
    { 68, 0.768522978f, -0.634377003f, 0.713442981f },
    { 68, -0.529150009f, -0.624419987f, 0.984012008f },
    { 69, 0.506600022f, -0.0195540003f, 1.22275198f },
    { 69, -0.735870004f, -0.138840005f, 0.885058999f },
    { 69, -0.774105012f, -0.634377003f, 0.715460002f },
    { 69, 0.523567975f, -0.624419987f, 0.986029029f },
};

F1HeldCurveKey D_00352F00[27] = {
    { 21, -0.684325993f, 13.6565924f, 10.2474356f },
    { 21, -4.38302183f, 12.6829748f, 8.99742699f },
    { 21, -6.08207083f, 11.5344534f, 7.20297003f },
    { 21, 4.4136529f, -0.995697975f, -6.48296309f },
    { 21, -4.59218597f, -0.780595005f, -6.68376684f },
    { 21, 2.56851196f, -0.30873999f, -6.98740387f },
    { 21, -2.58903909f, -0.402040005f, -7.46488905f },
    { 21, -2.90493298f, 13.7735434f, 9.88775539f },
    { 21, -7.68476915f, 5.04575205f, 3.42249799f },
    { 21, 7.77541399f, 5.14132595f, 3.42912507f },
    { 21, 5.08631802f, 12.9430761f, -12.7172394f },
    { 21, 4.72887278f, 8.16411495f, -11.6194544f },
    { 21, 8.34898376f, 9.35537624f, 2.7504921f },
    { 21, -5.10855103f, 11.1598797f, -13.1504631f },
    { 21, -4.60944414f, 8.24603081f, -11.8145971f },
    { 21, 1.45557702f, 12.5545177f, -13.2524557f },
    { 21, -1.45557702f, 9.39275169f, -13.252449f },
    { 21, 1.94803405f, 6.49046183f, -10.9648018f },
    { 21, -1.99222195f, 6.5571661f, -10.7147903f },
    { 21, -0.654402018f, 15.0833273f, -12.6924753f },
    { 21, -4.61449194f, 13.7847052f, 8.19277287f },
    { 21, -8.37218189f, 13.159934f, 4.44955492f },
    { 21, 2.39932489f, 17.9634762f, -11.0492125f },
    { 21, -2.3993299f, 17.5110455f, -11.0492134f },
    { 21, -7.7321682f, 7.61397409f, 5.70414877f },
    { 21, -5.74463606f, 15.1948919f, 7.96053791f },
    { 21, 0.0f, 14.0001669f, -10.2975864f },
};

F1HeldCurveKey D_003530B0[8] = {
    { 68, -0.802587986f, -0.136210993f, 1.52503097f },
    { 68, 0.555580974f, -0.0884130001f, 1.38526797f },
    { 68, 0.600992024f, -0.685054004f, 1.04053199f },
    { 68, -0.738844991f, -0.800890982f, 1.24977398f },
    { 69, 0.60947001f, -0.800890982f, 1.24977398f },
    { 69, -0.717108011f, -0.701952994f, 1.04068804f },
    { 69, -0.669884026f, -0.075786002f, 1.38734102f },
    { 69, 0.673578024f, -0.147586003f, 1.52373004f },
};

F1HeldCurveKey D_00353130[27] = {
    { 21, -0.684325993f, 13.6565924f, 10.2474356f },
    { 21, -4.38302183f, 12.6829748f, 8.99742699f },
    { 21, -6.08207083f, 11.5344534f, 7.20297003f },
    { 21, 4.4136529f, -0.995697975f, -6.48296309f },
    { 21, -4.59218597f, -0.780595005f, -6.68376684f },
    { 21, 2.56851196f, -0.30873999f, -6.98740387f },
    { 21, -2.58903909f, -0.402040005f, -7.46488905f },
    { 21, -2.90493298f, 13.7735434f, 9.88775539f },
    { 21, -7.68476915f, 5.04575205f, 3.42249799f },
    { 21, 7.77541399f, 5.14132595f, 3.42912507f },
    { 21, 5.08631802f, 12.9430761f, -12.7172394f },
    { 21, 4.72887278f, 8.16411495f, -11.6194544f },
    { 21, 8.34898376f, 9.35537624f, 2.7504921f },
    { 21, -5.10855103f, 11.1598797f, -13.1504631f },
    { 21, -4.60944414f, 8.24603081f, -11.8145971f },
    { 21, 1.45557702f, 12.5545177f, -13.2524557f },
    { 21, -1.45557702f, 9.39275169f, -13.252449f },
    { 21, 1.94803405f, 6.49046183f, -10.9648018f },
    { 21, -1.99222195f, 6.5571661f, -10.7147903f },
    { 21, -0.654402018f, 15.0833273f, -12.6924753f },
    { 21, -4.61449194f, 13.7847052f, 8.19277287f },
    { 21, -8.37218189f, 13.159934f, 4.44955492f },
    { 21, 2.39932489f, 17.9634762f, -11.0492125f },
    { 21, -2.3993299f, 17.5110455f, -11.0492134f },
    { 21, -7.7321682f, 7.61397409f, 5.70414877f },
    { 21, -5.74463606f, 15.1948919f, 7.96053791f },
    { 21, 0.0f, 14.0001669f, -10.2975864f },
};

F1HeldCurveKey D_003532E0[8] = {
    { 68, -0.802587986f, -0.136210993f, 1.52503097f },
    { 68, 0.555580974f, -0.0884130001f, 1.38526797f },
    { 68, 0.600992024f, -0.685054004f, 1.04053199f },
    { 68, -0.738844991f, -0.800890982f, 1.24977398f },
    { 69, 0.60947001f, -0.800890982f, 1.24977398f },
    { 69, -0.717108011f, -0.701952994f, 1.04068804f },
    { 69, -0.669884026f, -0.075786002f, 1.38734102f },
    { 69, 0.673578024f, -0.147586003f, 1.52373004f },
};

F1HeldCurveKey D_00353360[8] = {
    { 68, 1.29456997f, 0.369929999f, 1.67317998f },
    { 68, -0.848290026f, 0.270810008f, 2.13188004f },
    { 68, -0.821319997f, -1.03527999f, 1.88115001f },
    { 68, 1.05453002f, -0.958829999f, 1.33867002f },
    { 69, -1.28580999f, 0.36552f, 1.67317998f },
    { 69, 0.857050002f, 0.266400009f, 2.13188004f },
    { 69, 0.830079973f, -1.03970003f, 1.88115001f },
    { 69, -1.04577005f, -0.963240027f, 1.33867002f },
};

F1HeldCurveKey D_003533E0[5] = {
    { 21, -6.22867393f, 12.8608541f, 6.85229588f },
    { 21, -3.30271101f, 12.1970129f, 10.3178473f },
    { 21, -7.01727295f, 9.53849888f, 3.27581692f },
    { 21, -0.776934028f, 11.4977713f, 11.506815f },
    { 21, 3.54018593f, 8.01952171f, 12.4484539f },
};

F1HeldCurveKey D_00353430[4] = {
    { 69, 0.489311993f, 0.00557200005f, 1.645432f },
    { 69, -0.845462978f, -0.0220079999f, 1.39495206f },
    { 69, -0.879015982f, -0.485882998f, 1.16509402f },
    { 69, 0.354595989f, -0.568677008f, 1.43378997f },
};

F1HeldCurveKey D_00353470[7] = {
    { 21, -2.42838693f, 15.4266825f, 7.02358913f },
    { 21, 2.02075505f, 15.5315742f, 7.04325819f },
    { 21, 1.18440497f, 15.4704094f, 6.75310898f },
    { 21, -1.13107395f, 15.4965448f, 6.98459387f },
    { 21, 0.00173599995f, 4.96925497f, -6.66968298f },
    { 21, 2.61562395f, 5.14408588f, -5.93561983f },
    { 21, -2.63794994f, 5.30665016f, -6.00493813f },
};

F1HeldCurveKey D_003534E0[8] = {
    { 68, -0.538802028f, -0.0930259973f, 1.07495403f },
    { 68, 0.664429009f, -0.0497439988f, 0.899366021f },
    { 68, 0.71766299f, -0.438057005f, 0.707597971f },
    { 68, -0.468804002f, -0.597687006f, 0.90050602f },
    { 69, 0.567000985f, -0.0309529994f, 1.19971097f },
    { 69, -0.724662006f, -0.0244679991f, 0.900602996f },
    { 69, -0.757417023f, -0.441552013f, 0.658697009f },
    { 69, 0.416038007f, -0.583541989f, 0.881389976f },
};

F1HeldCurveKey D_00353560[10] = {
    { 21, 4.6879468f, 15.3928595f, 7.62416792f },
    { 21, -2.46425605f, 15.39643f, 7.90100813f },
    { 68, -0.802191019f, 0.120687999f, 1.43853796f },
    { 68, 0.523310006f, 0.179502994f, 1.27592397f },
    { 68, 0.727090001f, -0.367951006f, 1.13114297f },
    { 68, -0.43246901f, -0.408639014f, 1.31055796f },
    { 69, 0.793464005f, 0.120704003f, 1.438537f },
    { 69, -0.53203702f, 0.179510996f, 1.27592397f },
    { 69, -0.735817015f, -0.367944002f, 1.13114297f },
    { 69, 0.423741996f, -0.408630997f, 1.31055701f },
};

F1HeldCurveKey D_00353600[10] = {
    { 21, 4.6879468f, 15.3928595f, 7.62416792f },
    { 21, -2.46425605f, 15.39643f, 7.90100813f },
    { 68, -0.802191019f, 0.120687999f, 1.43853796f },
    { 68, 0.523310006f, 0.179502994f, 1.27592397f },
    { 68, 0.727090001f, -0.367951006f, 1.13114297f },
    { 68, -0.43246901f, -0.408639014f, 1.31055796f },
    { 69, 0.793464005f, 0.120704003f, 1.438537f },
    { 69, -0.53203702f, 0.179510996f, 1.27592397f },
    { 69, -0.735817015f, -0.367944002f, 1.13114297f },
    { 69, 0.423741996f, -0.408630997f, 1.31055701f },
};

F1HeldCurveKey D_003536A0[6] = {
    { 21, 6.88394308f, 13.6717215f, 1.93004501f },
    { 21, -1.40620601f, 18.3540173f, 1.84667397f },
    { 21, -7.22188807f, 13.5224056f, 1.61787796f },
    { 21, 6.59532213f, 12.6103201f, 5.40560722f },
    { 21, -1.980093f, 16.9306774f, 6.61767006f },
    { 21, -6.43555689f, 12.165267f, 5.70885181f },
};

F1HeldCurveKey D_00353700[8] = {
    { 69, 0.467034996f, -0.522473991f, 1.38697696f },
    { 69, -0.717432976f, -0.567816019f, 1.343894f },
    { 69, -0.704299986f, -0.0884990022f, 1.31015503f },
    { 69, 0.619484007f, -0.0343529992f, 1.48383605f },
    { 68, -0.642436981f, -0.0250610001f, 1.44064498f },
    { 68, 0.686442971f, -0.00280599995f, 1.28516805f },
    { 68, -0.469283015f, -0.502759993f, 1.31500995f },
    { 68, 0.708369017f, -0.503316998f, 1.33141196f },
};

F1HeldCurveKey D_00353780[21] = {
    { 21, -6.70666504f, 6.36486721f, 7.13460112f },
    { 21, 7.15941477f, 6.33545589f, 6.39182997f },
    { 21, -0.903711021f, 11.1021719f, 10.6798296f },
    { 21, -1.58410203f, 7.72689676f, 11.065527f },
    { 21, -2.94489193f, 7.53038692f, 10.8557014f },
    { 21, -2.092556f, 11.5979748f, 10.9460144f },
    { 21, -3.54428196f, 12.0265865f, 10.4085197f },
    { 21, -4.47491884f, 7.25356913f, 10.1460533f },
    { 21, 4.49637079f, 7.76124382f, 9.45929909f },
    { 21, 4.58174181f, 10.6873922f, 9.14632511f },
    { 21, 5.18281412f, 7.4876771f, 9.27429104f },
    { 21, 5.30669689f, 11.0280218f, 9.16732597f },
    { 21, 5.98803091f, 11.5076742f, 8.67287731f },
    { 21, 5.88738585f, 7.32618618f, 8.7719202f },
    { 21, 3.01071191f, 13.2704458f, 9.3149786f },
    { 21, 3.85821891f, 11.0989828f, 9.59738159f },
    { 21, 3.60521007f, 7.38996792f, 9.97288895f },
    { 21, 0.185903996f, 11.5272131f, 10.5905447f },
    { 21, 1.426952f, 13.4204998f, 9.69475269f },
    { 21, -0.0281380005f, 8.03013515f, 11.1862707f },
    { 11, 0.0582219996f, 16.7954273f, 6.99527884f },
};

F1HeldCurveKey D_003538D0[14] = {
    { 21, 5.88588476f, -0.790894985f, -2.0265491f },
    { 21, 7.0428772f, 2.69327402f, 1.36363602f },
    { 21, 3.11831689f, -0.881334007f, -6.10053778f },
    { 21, -3.00419497f, -0.774034023f, -6.10053587f },
    { 21, -5.71201611f, -0.670709014f, -2.14733505f },
    { 21, -7.1187458f, 2.8240571f, 1.43669605f },
    { 68, 1.63627195f, -0.501044989f, 1.45976996f },
    { 68, 0.335914999f, -0.658721983f, 1.954265f },
    { 68, -0.240972996f, 0.393608004f, 2.16900396f },
    { 68, 1.23490298f, 0.305137992f, 1.70740604f },
    { 69, -0.26927501f, -0.653268993f, 1.954265f },
    { 69, -1.56963098f, -0.495591998f, 1.45976996f },
    { 69, -1.168262f, 0.310591012f, 1.70740497f },
    { 69, 0.307613999f, 0.399060994f, 2.16900396f },
};

F1HeldCurveKey D_003539B0[17] = {
    { 11, 0.0f, 15.1744709f, 1.29593503f },
    { 21, 0.892454028f, 14.5580282f, 7.5589838f },
    { 21, -3.83148289f, 12.4505224f, 8.02332592f },
    { 21, -7.12925005f, 8.48504543f, 5.71352577f },
    { 21, 1.21838403f, 12.421195f, 9.34360409f },
    { 21, -3.42300797f, 10.7410803f, 8.7921524f },
    { 21, -5.78266811f, 7.25514889f, 6.10662603f },
    { 21, 1.91800106f, 12.1649923f, 9.65177727f },
    { 21, -1.77318501f, 10.7107458f, 10.3457928f },
    { 68, -0.192732006f, 0.360532999f, 1.55404305f },
    { 68, 0.959104002f, 0.265448004f, 1.04783595f },
    { 68, 0.796700001f, -0.575577974f, 1.00908005f },
    { 68, -0.472445011f, -0.643128991f, 1.22746301f },
    { 69, 0.207277f, 0.360532999f, 1.50866306f },
    { 69, -0.944558024f, 0.265448004f, 1.04783595f },
    { 69, -0.782154977f, -0.575577974f, 1.00908005f },
    { 69, 0.486990005f, -0.643128991f, 1.22746205f },
};

F1HeldCurveKey D_00353AC0[13] = {
    { 21, -5.10122585f, 10.3911648f, 7.93184519f },
    { 21, 2.86706495f, 13.5185843f, 8.04591942f },
    { 21, 5.77325487f, 10.1491842f, 8.80736256f },
    { 21, 4.35016584f, 13.6136541f, 8.45537281f },
    { 21, 6.03056288f, 6.96961117f, 6.11154985f },
    { 21, -1.59973204f, 14.5360546f, 6.35055304f },
    { 21, -2.52849197f, 13.7245092f, 8.74333572f },
    { 21, 2.09555507f, -3.08495498f, -4.3229022f },
    { 21, -0.113715f, -3.65796804f, -4.98958778f },
    { 21, 3.35679412f, -1.62627494f, -2.20586205f },
    { 21, -1.96883094f, -3.09542203f, -4.3987689f },
    { 21, -3.35679412f, -1.62627494f, -2.20586205f },
    { 21, 1.80015194f, -3.15293193f, -4.69823503f },
};

F1HeldCurveKey D_00353B90[12] = {
    { 74, 2.00276089f, -4.49858093f, -0.239182994f },
    { 74, -2.00276089f, -4.49858904f, -0.239182994f },
    { 74, 0.0f, -4.5762558f, 1.03447497f },
    { 74, -0.0f, -4.46326494f, -2.08455205f },
    { 68, -6.91496181f, -0.218209997f, 1.16101599f },
    { 68, -5.57084179f, -0.391930997f, 1.463884f },
    { 68, -5.53384399f, 0.303510994f, 1.64001405f },
    { 68, -6.96408319f, 0.425444007f, 1.34846401f },
    { 69, 6.82910395f, -0.239610001f, 1.03810298f },
    { 69, 5.57319117f, -0.413331985f, 1.34097099f },
    { 69, 5.56429482f, 0.252240986f, 1.58475196f },
    { 69, 6.97799587f, 0.388235003f, 1.26414502f },
};

F1HeldCurveKey D_00353C50[24] = {
    { 21, 2.68640804f, 15.0968256f, -5.7040472f },
    { 21, 4.07488489f, 15.5803089f, -1.33276296f },
    { 21, 4.07488489f, 15.1529627f, 4.97363997f },
    { 21, 2.85986996f, 6.49416494f, -6.30632114f },
    { 21, 6.75482607f, 7.07315207f, -3.92980003f },
    { 21, 8.02930927f, 9.02535439f, 1.68856597f },
    { 21, 2.24860811f, 15.6295176f, 7.93813086f },
    { 21, 5.84655714f, 13.8320103f, 6.36339283f },
    { 21, 6.89734793f, 9.10463905f, 5.49152613f },
    { 21, 6.02895498f, 11.2652073f, 6.73679304f },
    { 21, 4.63703489f, 14.5794468f, 7.37677813f },
    { 21, -5.84655714f, 13.8320103f, 6.36339283f },
    { 21, -6.89734793f, 9.10463905f, 5.49152613f },
    { 21, -2.68640804f, 15.0968256f, -5.7040472f },
    { 21, -4.07488489f, 15.5803089f, -1.33276296f },
    { 21, -4.07488489f, 15.1529627f, 4.97363997f },
    { 21, -6.02895594f, 11.2652073f, 6.73679304f },
    { 21, -4.63703489f, 14.5794468f, 7.37677813f },
    { 21, -3.95871592f, 12.1222401f, 8.54002953f },
    { 21, -1.73475504f, 14.9466038f, 8.67984772f },
    { 21, -2.85987091f, 6.49416494f, -6.30632114f },
    { 21, -6.75482512f, 7.07315207f, -3.92980003f },
    { 21, -8.02931023f, 9.02535439f, 1.68856597f },
    { 21, -2.24860811f, 15.6295176f, 7.93813086f },
};

F1HeldCurveKey D_00353DD0[25] = {
    { 21, 0.067400001f, 16.9973106f, 8.46599007f },
    { 21, 5.98520994f, 12.5366297f, -2.67469001f },
    { 21, 6.44615984f, 14.2191f, 0.267179996f },
    { 21, 4.25789022f, 16.5487804f, 4.45909023f },
    { 21, 1.29023004f, 19.3224907f, 5.37007999f },
    { 21, 1.21085f, 19.1562595f, -2.53038001f },
    { 21, 0.503130019f, 19.525631f, 2.80999994f },
    { 21, 3.42930007f, 19.1116791f, 0.85108f },
    { 21, 5.5202198f, 16.7933903f, -1.44219005f },
    { 21, 4.8404398f, 14.066f, -5.88948011f },
    { 21, 2.83983994f, 17.62924f, -5.24518013f },
    { 21, 3.10911012f, 11.0382299f, -7.33295012f },
    { 21, -0.277460009f, 9.27322006f, -7.77476978f },
    { 21, -0.243870005f, 13.13132f, -7.29086018f },
    { 21, -5.98520994f, 12.5366297f, -2.67469001f },
    { 21, -6.44615984f, 14.2191f, 0.267179996f },
    { 21, -4.25789022f, 16.5487804f, 4.44750023f },
    { 21, -1.29023004f, 19.3224907f, 5.37007999f },
    { 21, -1.27666998f, 19.2522297f, -2.88937998f },
    { 21, -0.643949986f, 19.2741909f, 2.38674998f },
    { 21, -3.42930007f, 19.1116791f, 0.85108f },
    { 21, -5.5202198f, 16.7933903f, -1.44219005f },
    { 21, -4.8404398f, 14.066f, -5.88948011f },
    { 21, -2.83983994f, 17.62924f, -5.24518013f },
    { 21, -3.11400008f, 11.0382404f, -7.33184004f },
};

F1HeldCurveKey D_00353F60[8] = {
    { 68, -0.311459988f, 0.0819299966f, 1.45641994f },
    { 68, 1.06357002f, -0.0123399999f, 1.07758999f },
    { 68, 1.06296003f, -0.595459998f, 0.974759996f },
    { 68, -0.258509994f, -0.662f, 1.28164005f },
    { 69, -1.05931997f, -0.599870026f, 0.974759996f },
    { 69, 0.262140006f, -0.666410029f, 1.28164005f },
    { 69, 0.315100014f, 0.077519998f, 1.45641994f },
    { 69, -1.05993998f, -0.0167599991f, 1.07758999f },
};

F1HeldCurveKey D_00353FE0[20] = {
    { 21, -3.80544901f, 4.39574289f, -3.45575404f },
    { 21, 3.73834801f, 4.39309597f, -3.50092101f },
    { 21, -1.12048399f, 14.9601727f, 8.57343197f },
    { 21, -6.95343399f, 10.3711758f, 7.07129622f },
    { 21, -5.18243599f, 12.2030697f, 8.72026157f },
    { 21, 0.557458997f, 15.4407263f, 9.58102989f },
    { 21, -1.60970902f, 15.2603903f, 7.58729315f },
    { 21, -7.8094511f, 10.3925076f, 1.82274103f },
    { 21, 7.77656603f, 9.50780392f, 1.70247495f },
    { 21, 5.7350831f, 13.0579443f, 6.23274517f },
    { 21, 7.1620698f, 9.55489159f, 6.04478407f },
    { 21, 5.36783409f, 14.2878714f, 7.25156403f },
    { 21, -2.27097702f, 12.3222723f, 11.576313f },
    { 21, 1.58797801f, 15.3461752f, 9.77629089f },
    { 21, -6.83660603f, 7.20832682f, 5.33396101f },
    { 21, 6.91333199f, 7.09443521f, 5.38920689f },
    { 21, -3.18877101f, 6.90275383f, 11.9205217f },
    { 21, 3.09357595f, 6.92429209f, 11.920311f },
    { 21, -1.21945298f, 6.4610281f, 12.2227297f },
    { 21, 1.203035f, 6.37329006f, 12.2059269f },
};

F1HeldCurveKey D_00354120[8] = {
    { 68, -0.469305009f, -0.535152018f, 1.69753397f },
    { 68, 0.935654998f, -0.427141994f, 1.46857095f },
    { 68, 0.819688976f, 0.294750988f, 1.46097398f },
    { 68, -0.589612007f, 0.419606f, 1.72854805f },
    { 69, 0.440315992f, -0.535152018f, 1.69753397f },
    { 69, -0.981316984f, -0.427141994f, 1.46857095f },
    { 69, -0.848679006f, 0.294750988f, 1.46097398f },
    { 69, 0.56062299f, 0.419606f, 1.72854805f },
};

F1HeldCurveKey D_003541A0[30] = {
    { 21, 6.92286015f, 11.8938131f, -0.251352012f },
    { 21, 8.54497242f, 6.631598f, 1.43633401f },
    { 21, 7.34586191f, 4.41782999f, -2.4518311f },
    { 21, 5.07139587f, -2.67343998f, -3.22659707f },
    { 21, 7.48267221f, 7.55943203f, -4.88767099f },
    { 21, 6.53713799f, 1.13281095f, -5.89222097f },
    { 21, 6.05758286f, 11.8293829f, -5.87905502f },
    { 21, 7.76633787f, 5.86695004f, -7.68946695f },
    { 21, 4.6043992f, 5.80589199f, -7.78726912f },
    { 21, 2.65821695f, -3.49245596f, -8.89517117f },
    { 21, 1.776088f, 14.5453482f, -6.00343323f },
    { 21, 2.4653821f, 11.4186306f, -8.82471561f },
    { 21, 4.04214716f, 7.84345102f, -9.70239162f },
    { 21, 0.529935002f, 4.28077602f, -9.5276432f },
    { 21, 0.0885479972f, -0.94154501f, -10.3034077f },
    { 21, -1.669469f, 7.71256113f, -9.83827877f },
    { 21, -3.68794608f, 2.4951241f, -10.6446228f },
    { 21, -5.1863842f, 12.9650564f, -5.72919893f },
    { 21, -5.67041397f, 8.26775169f, -6.76850796f },
    { 21, -5.70571423f, 4.1941061f, -5.24079418f },
    { 21, -3.92725205f, -2.79608297f, -5.47964811f },
    { 21, -7.94180298f, 4.73238182f, -2.38834691f },
    { 21, -8.28385353f, -1.80378103f, -3.22659707f },
    { 21, -6.86118698f, 11.2279119f, -0.475127995f },
    { 21, -8.40479183f, 5.29851389f, 1.02007306f },
    { 21, -2.34594798f, 15.9970999f, 2.45811605f },
    { 21, -5.68261623f, 13.3838873f, 0.942824006f },
    { 21, -8.49284172f, 9.95034695f, -1.752895f },
    { 21, -0.982873023f, 12.8556433f, -6.94416094f },
    { 21, -4.16366911f, 0.640540004f, -6.95238209f },
};

F1HeldCurveKey D_00354380[5] = {
    { 11, 0.0f, 15.1744709f, -0.214720994f },
    { 21, 7.77655411f, 6.76967478f, 6.374506f },
    { 21, 5.99153519f, 11.9643164f, 3.6394279f },
    { 21, -7.81039095f, 0.987258017f, 4.12228918f },
    { 21, -7.51237822f, 5.74181986f, 3.21887708f },
};

F1HeldCurveKey D_003543D0[27] = {
    { 21, 9.35568714f, 7.33807993f, -2.2624011f },
    { 21, 1.42977703f, -2.11541891f, -7.32040691f },
    { 21, 3.80041099f, -1.97516799f, -6.25939512f },
    { 21, 1.44969797f, 2.90991092f, -9.1512413f },
    { 21, 3.86791205f, 2.8702991f, -8.34636784f },
    { 21, 6.06376982f, -1.25825596f, -4.39103699f },
    { 21, -9.20297909f, 9.21214199f, 0.0939619988f },
    { 21, -8.82289791f, 9.55676079f, -3.61177897f },
    { 21, -6.81349993f, 14.1448116f, 6.46459818f },
    { 21, -6.80297279f, 11.8221731f, 6.60480595f },
    { 21, -6.98825693f, 8.59220028f, 5.6891098f },
    { 21, -9.05285263f, 11.322608f, -0.868671f },
    { 21, -7.81577492f, 1.30780697f, -4.13432503f },
    { 21, -7.31707478f, 2.84538889f, -6.26251507f },
    { 21, -8.90388393f, 4.30322886f, -3.6706481f },
    { 21, -6.2229681f, 2.78465891f, -6.71426821f },
    { 21, -6.50332403f, -0.781090975f, -4.40284395f },
    { 21, -6.640306f, -1.00640202f, -1.48517704f },
    { 21, -1.943205f, 0.0057359999f, -8.40188789f },
    { 21, -4.87451601f, -0.257645994f, -6.94199514f },
    { 21, -7.40883017f, 2.93271494f, 0.0702750012f },
    { 21, -9.52193832f, 7.3532238f, -2.2624011f },
    { 21, -1.36877704f, -2.11541891f, -7.32040691f },
    { 21, -3.73940992f, -1.97516799f, -6.25939512f },
    { 21, -1.38869703f, 2.90991092f, -9.1512413f },
    { 21, -3.80691099f, 2.8702991f, -8.34636784f },
    { 21, -6.00276995f, -1.25824904f, -4.39103699f },
};

F1HeldCurveKey D_00354580[23] = {
    { 21, 9.06994534f, 9.21214199f, 0.217233002f },
    { 21, 8.88389778f, 9.55676937f, -3.61177897f },
    { 21, 6.87450123f, 14.1448116f, 6.46459818f },
    { 21, 6.86397409f, 11.8221731f, 6.60480595f },
    { 21, 7.15162706f, 8.59220028f, 5.6891098f },
    { 21, 8.91981888f, 11.4861593f, -0.868671f },
    { 21, 7.87677479f, 1.04186106f, -4.13432503f },
    { 21, 7.37807512f, 2.845397f, -6.26251507f },
    { 21, 8.96488476f, 4.30322886f, -3.6706481f },
    { 21, 6.28396797f, 2.78465891f, -6.71426821f },
    { 21, 6.54707003f, -0.969865024f, -4.76790094f },
    { 21, 6.65707493f, -1.00640202f, -1.48517704f },
    { 21, 1.95499098f, -0.0301300008f, -8.40188789f },
    { 21, 4.95959187f, -0.381287992f, -7.02839184f },
    { 21, 7.46983099f, 2.93271494f, 0.0702750012f },
    { 68, -0.336403996f, 0.029693f, 1.50713205f },
    { 68, 0.895524979f, 0.0436239988f, 1.12409103f },
    { 68, 0.914902985f, -0.420662999f, 1.02253997f },
    { 68, -0.320477009f, -0.524751008f, 1.40546f },
    { 69, 0.295109987f, 0.10266f, 1.50253105f },
    { 69, -0.957009017f, 0.0901779979f, 1.12659299f },
    { 69, -0.932730973f, -0.412369996f, 1.08454895f },
    { 69, 0.281910986f, -0.516466022f, 1.46746802f },
};

F1HeldCurveKey D_003546F0[8] = {
    { 68, -1.06287599f, 0.0397519991f, 1.67704999f },
    { 68, 0.452740014f, 0.0476710014f, 1.31322002f },
    { 68, 0.429333001f, -0.527683973f, 1.09369099f },
    { 68, -1.05671501f, -0.584271014f, 1.43755901f },
    { 69, 0.852250993f, 0.0397519991f, 1.67704999f },
    { 69, -0.66336602f, 0.0476710014f, 1.31322002f },
    { 69, -0.639958978f, -0.527683973f, 1.09369099f },
    { 69, 0.846090019f, -0.584271014f, 1.43755901f },
};

F1HeldCurveKey D_00354770[8] = {
    { 68, -1.18081999f, 0.207491994f, 1.74153495f },
    { 68, 0.124986999f, 0.145044997f, 1.46959901f },
    { 68, 0.127937004f, -0.247936994f, 1.29188895f },
    { 68, -1.19720304f, -0.299329013f, 1.59933603f },
    { 69, 0.970193982f, 0.207491994f, 1.74153602f },
    { 69, -0.335611999f, 0.145044997f, 1.46959996f },
    { 69, -0.338562995f, -0.247936994f, 1.29188895f },
    { 69, 0.986576974f, -0.299329013f, 1.59933698f },
};

F1HeldCurveKey D_003547F0[12] = {
    { 21, 3.35612202f, 14.2844906f, 9.01853466f },
    { 21, 2.931849f, 14.9835348f, 9.33139706f },
    { 21, -0.366324008f, 16.0442181f, 8.54581833f },
    { 21, -0.836789012f, 15.8340816f, 9.1149292f },
    { 68, -0.402772993f, -0.107440002f, 1.20483196f },
    { 68, 0.927752972f, -0.291949004f, 0.953460991f },
    { 68, 0.810572028f, -0.441141993f, 0.819921017f },
    { 68, -0.280227005f, -0.553736985f, 1.05787396f },
    { 69, 0.415885001f, -0.0922679976f, 1.20483196f },
    { 69, -0.914641023f, -0.276776999f, 0.953460991f },
    { 69, -0.900669992f, -0.585668981f, 0.775570989f },
    { 69, 0.293339014f, -0.591908991f, 1.05787396f },
};

F1HeldCurveKey D_003548B0[10] = {
    { 21, -2.00833607f, 15.0067739f, 9.67158699f },
    { 21, -4.69332409f, 15.0807333f, 7.25103998f },
    { 21, -0.066790998f, 16.3668957f, 8.71741676f },
    { 21, 2.19134998f, 16.0636425f, 8.20899963f },
    { 21, -2.6393249f, 16.2102947f, 7.94813204f },
    { 21, -6.36256504f, 14.2840872f, 0.437730014f },
    { 21, 6.505826f, 13.8092184f, 2.11822701f },
    { 21, 7.10795212f, 9.80674553f, -1.48787796f },
    { 21, 1.07909f, 14.9533978f, 9.83838177f },
    { 21, 3.74242997f, 14.8587627f, 7.98830223f },
};

F1HeldCurveKey D_00354950[3] = {
    { 21, 0.0f, 6.77036905f, 5.54607582f },
    { 21, -3.55708003f, 15.3580313f, 9.27232647f },
    { 21, 3.55708098f, 15.3580313f, 9.27232456f },
};

F1HeldCurveKey D_00354980[14] = {
    { 21, 9.68562984f, 4.27872992f, -1.13048995f },
    { 21, 8.35494995f, 3.07024002f, 1.82658005f },
    { 21, 7.59701014f, -0.461109996f, -2.40807009f },
    { 21, 7.5483098f, 1.56478f, -3.45913005f },
    { 21, 6.19961023f, 0.812290013f, -4.31980991f },
    { 21, 2.34648991f, 0.0895700008f, -6.4358902f },
    { 21, -2.30352998f, 0.0895600021f, -6.4358902f },
    { 21, -6.19961023f, 0.812290013f, -4.31980991f },
    { 21, -7.59701014f, 0.185509995f, -2.40807009f },
    { 21, -8.35494995f, 3.17787004f, 1.82658005f },
    { 21, -7.5483098f, 1.56475997f, -3.45913005f },
    { 21, -9.68585968f, 4.30948019f, -0.996259987f },
    { 68, -6.12738991f, -0.529820025f, 3.18908f },
    { 69, 6.09541988f, -0.534229994f, 3.18908f },
};

F1HeldCurveKey D_00354A60[8] = {
    { 68, -0.177139997f, 0.0837699994f, 1.52954996f },
    { 68, 1.21252f, 0.0794200003f, 1.08360004f },
    { 68, 0.808669984f, -0.26583001f, 1.09755003f },
    { 68, -0.226689994f, -0.363550007f, 1.35250998f },
    { 69, -0.840640008f, -0.270249993f, 1.09755003f },
    { 69, 0.194710001f, -0.367960006f, 1.35250998f },
    { 69, 0.145160004f, 0.0793600008f, 1.52954996f },
    { 69, -1.24449003f, 0.0750100017f, 1.08360004f },
};

F1HeldCurveKey D_00354AE0[11] = {
    { 21, 2.96211004f, 13.2263298f, 10.4222202f },
    { 21, 5.37882996f, 11.3196898f, 5.07367992f },
    { 21, 4.98677015f, 12.1226301f, -0.879199982f },
    { 21, 3.51654005f, 11.2510595f, -2.09360003f },
    { 21, -4.41478014f, 9.75629044f, -3.76581001f },
    { 21, -5.95381021f, 11.1387997f, 1.80198002f },
    { 21, -5.75443983f, 14.3787003f, 10.0884104f },
    { 21, -6.11858988f, 20.6584091f, 3.55293012f },
    { 21, 4.71005011f, 15.8822498f, 3.23333001f },
    { 21, -6.10105991f, 13.8504696f, -1.39898002f },
    { 21, 5.05128002f, 21.3294392f, -1.55691004f },
};

F1HeldCurveKey D_00354B90[18] = {
    { 21, -6.95141983f, 11.6170998f, 6.01702976f },
    { 21, 5.81420994f, 12.3083f, 10.3673897f },
    { 21, -6.24631977f, 12.8947601f, -0.00741000008f },
    { 21, 3.80658007f, 19.0384998f, -0.344850004f },
    { 21, 4.17732f, 17.2803001f, 5.7981801f },
    { 21, 6.44458008f, 11.6014795f, 6.31828022f },
    { 21, 0.963320017f, 20.5241299f, 3.3757f },
    { 21, -5.5696702f, 19.1697102f, 4.97221994f },
    { 21, 1.04259002f, 11.63661f, -5.06221008f },
    { 21, 5.64700985f, 13.5165796f, -0.58405f },
    { 21, -4.37757015f, 9.49913025f, -5.33538008f },
    { 21, -3.07593989f, 18.3675499f, -4.43571997f },
    { 21, -7.53387022f, 10.0587902f, 1.19753003f },
    { 21, 8.15170956f, 12.1799402f, 1.20826995f },
    { 21, -6.13238001f, 17.1306496f, 8.96839046f },
    { 21, -5.53852987f, 8.96405983f, 7.31674004f },
    { 21, 1.19349003f, 12.2140703f, 11.6708202f },
    { 21, -3.92738008f, 10.0837002f, 12.1510096f },
};

F1HeldCurveKey D_00354CB0[16] = {
    { 21, 6.43400002f, 15.9460402f, 4.09564018f },
    { 21, 5.39324999f, 18.7683201f, 1.04961002f },
    { 21, -3.62624002f, 13.0581102f, 6.18849993f },
    { 21, -2.14580011f, 17.18013f, 10.3096704f },
    { 21, -1.82897997f, 12.7751398f, -3.1148901f },
    { 21, -3.43588996f, 12.7453804f, 2.50934005f },
    { 21, -2.34553003f, 19.1125393f, 2.22809005f },
    { 21, -0.332049996f, 8.07057953f, -4.14840984f },
    { 21, -2.67437005f, 10.6807604f, -1.06663001f },
    { 21, 3.08477998f, 9.68562031f, -2.19054008f },
    { 21, 5.10059977f, 9.55385971f, -1.92242002f },
    { 21, -4.78907013f, 14.9554396f, 7.84773016f },
    { 21, 5.67679977f, 15.2518797f, 6.44033003f },
    { 21, 6.84401989f, 12.2526197f, 5.56403017f },
    { 21, 5.60091019f, 12.8498697f, 4.59695005f },
    { 21, 5.68229008f, 11.8348999f, 1.24852002f },
};

F1HeldCurveKey D_00354DB0[19] = {
    { 21, 0.0938299969f, 19.2788391f, 9.42714977f },
    { 21, 2.17447996f, 20.6076698f, 2.06555009f },
    { 21, -1.83974004f, 20.9260406f, 1.89468002f },
    { 21, 2.78597999f, 17.5331306f, -4.42148018f },
    { 21, -2.78326011f, 17.4303799f, -4.52113008f },
    { 21, 5.21852016f, 18.6075306f, -1.32992995f },
    { 21, -5.17261982f, 19.0029202f, -1.32992995f },
    { 21, 0.0f, 12.4905596f, -7.55659008f },
    { 21, 5.07520008f, 19.1107292f, 2.32877994f },
    { 21, -5.07520008f, 19.1107292f, 2.33888006f },
    { 21, -6.54629993f, 17.0851402f, 2.2234199f },
    { 21, 6.78419018f, 17.0027504f, 2.2234199f },
    { 21, 7.01154995f, 12.7171898f, -2.14108992f },
    { 21, -6.4488802f, 12.97894f, -2.96749997f },
    { 21, -5.01898003f, 14.6740103f, -3.93032002f },
    { 21, 5.01398993f, 14.0338402f, -3.88976002f },
    { 21, -3.49427009f, 19.0554695f, 7.17447996f },
    { 21, 3.39627004f, 19.0813293f, 7.18225002f },
    { 21, 0.0f, 19.7507591f, 7.19118023f },
};

F1HeldCurveKey D_00354EE0[15] = {
    { 21, 2.38461995f, 16.5038109f, 9.28528023f },
    { 21, -0.535409987f, 15.5212402f, 12.1567698f },
    { 21, -5.97659016f, 11.5810404f, 0.282099992f },
    { 21, 0.726589978f, 17.4188709f, -0.921450019f },
    { 21, 2.32571006f, 17.1105194f, 3.36350012f },
    { 21, 1.86928999f, 17.72258f, 7.64561987f },
    { 21, -1.21450996f, 20.3763008f, 3.81901002f },
    { 21, -6.78766012f, 16.8264694f, 5.4523201f },
    { 21, -0.703540027f, 12.4659204f, -5.27096987f },
    { 21, 0.906430006f, 13.2478304f, -3.65764999f },
    { 21, -3.40478992f, 10.3499203f, -3.50110006f },
    { 21, -5.79262018f, 17.2641392f, -0.16279f },
    { 21, 1.90906f, 13.2833796f, -0.918380022f },
    { 21, 0.864040017f, 19.2811394f, 7.13676977f },
    { 21, -7.18857002f, 15.0047598f, 6.8835001f },
};

F1HeldCurveKey D_00354FD0[24] = {
    { 21, 5.56820917f, 16.2075958f, 9.89668941f },
    { 21, 2.84154701f, 19.2503643f, 10.1150398f },
    { 21, 3.37733698f, 19.5584393f, 8.31219101f },
    { 21, 3.68291712f, 16.9183025f, 11.1252813f },
    { 21, 6.95823097f, 17.8267422f, 4.31202602f },
    { 21, 0.564944029f, 19.9238186f, 10.0329447f },
    { 21, 7.22125912f, 16.8984356f, 6.13545513f },
    { 21, 6.95350313f, 16.6828918f, 7.69159222f },
    { 21, -2.83280206f, 20.6839218f, 5.58864307f },
    { 21, -4.16780186f, 16.4995098f, 10.9646025f },
    { 21, -2.21834993f, 16.9372845f, 12.3397579f },
    { 21, -2.10526609f, 18.9154034f, 10.5525646f },
    { 21, -1.03257799f, 20.5302258f, 8.17073727f },
    { 21, 0.923484981f, 16.3828564f, 11.6515856f },
    { 21, -5.43451691f, 16.9124966f, 9.16615868f },
    { 21, -7.05802298f, 15.6756201f, 6.96013403f },
    { 21, -7.93037224f, 15.7055187f, 4.66769791f },
    { 21, 2.685781f, 17.1914577f, 11.3919077f },
    { 21, -1.43783998f, 18.4611187f, 11.4867487f },
    { 21, 2.10495591f, 20.1124706f, 8.42875385f },
    { 21, -3.94075799f, 19.5199642f, 8.9273386f },
    { 21, 0.452219009f, 21.1875286f, 5.43846703f },
    { 21, -3.34042811f, 16.1103668f, 11.7765446f },
    { 21, -1.25515199f, 16.2865829f, 11.9449587f },
};

F1HeldCurveKey D_00355150[19] = {
    { 21, -2.5620501f, 12.7841997f, 11.5439596f },
    { 21, 2.51410007f, 12.7455997f, 12.0347404f },
    { 21, 8.10797024f, 13.6049604f, 2.37853003f },
    { 21, 7.09107018f, 15.7784901f, -1.24371004f },
    { 21, -7.16282988f, 12.94736f, 5.95180988f },
    { 21, 5.70898008f, 15.3353205f, 7.79609013f },
    { 21, -4.57960987f, 15.0172195f, 9.44777012f },
    { 21, -3.8722899f, 20.4273109f, -0.443569988f },
    { 21, 2.10007f, 21.0495605f, 5.04889011f },
    { 21, -7.30537987f, 14.8084402f, -1.13246f },
    { 21, 4.83163023f, 9.20170975f, -4.57432985f },
    { 21, -1.82936001f, 20.1188393f, 8.66637993f },
    { 21, 6.17050982f, 19.3842506f, 0.07271f },
    { 21, 2.82582998f, 13.9175901f, 11.6458797f },
    { 21, -5.96364021f, 18.8960705f, 1.83982003f },
    { 21, -0.0766500011f, 17.3449402f, -4.52892017f },
    { 21, 4.2575202f, 14.1112099f, 10.3767595f },
    { 21, -4.83163023f, 9.20170975f, -4.57432985f },
    { 21, 1.11205006f, 11.1536703f, -7.03630018f },
};

F1HeldCurveKey D_00355280[16] = {
    { 21, 8.58533955f, 7.84951019f, 3.17077994f },
    { 21, 6.35562992f, 10.34303f, 8.89173031f },
    { 21, -3.0773499f, 11.4116001f, 5.98261023f },
    { 21, 0.389310002f, 11.7396297f, 11.5820103f },
    { 21, 3.99945998f, 9.25156021f, 12.2838602f },
    { 21, 9.21428013f, 7.5627799f, 4.77923012f },
    { 21, 8.21724033f, 15.3637505f, 6.00467014f },
    { 21, 5.98900986f, 16.8806305f, 1.66435003f },
    { 21, -1.97906005f, 16.2441597f, 4.56196022f },
    { 21, -3.16981006f, 13.0963402f, 7.48698997f },
    { 21, 4.68556976f, 13.9228497f, 10.98668f },
    { 21, -0.787940025f, 13.9852104f, -1.32562006f },
    { 21, -4.3833499f, 7.48920012f, 2.4876399f },
    { 21, -3.64025998f, 11.8296299f, 1.66296005f },
    { 21, 5.46528006f, 9.07207966f, 1.81672001f },
    { 21, -0.989669979f, 9.07320023f, -1.10949004f },
};

F1HeldCurveKey D_00355380[19] = {
    { 21, 6.36352015f, 10.0433302f, 8.46033955f },
    { 21, -5.47805023f, 16.5858002f, 7.71249008f },
    { 21, -0.00724999979f, 11.2552605f, 14.7845201f },
    { 21, 4.98550987f, 11.2108002f, 2.59506989f },
    { 21, -2.96223998f, 13.5686998f, 0.907360017f },
    { 21, -4.80439997f, 15.5728798f, 8.24666023f },
    { 21, 0.405860007f, 8.28816986f, -1.89779997f },
    { 21, -1.55121005f, 18.0257301f, 5.82418013f },
    { 21, 4.99311018f, 17.1520805f, 7.42069006f },
    { 21, -1.35733998f, 10.0216799f, -1.74715996f },
    { 21, -6.23491001f, 11.8091497f, 1.86442006f },
    { 21, 3.26638007f, 7.83855009f, -2.33727002f },
    { 21, 2.48803997f, 16.6601295f, -1.98724997f },
    { 21, 6.98900986f, 8.55916977f, 3.82325006f },
    { 21, -8.73960972f, 10.4725103f, 3.65674996f },
    { 21, 3.61641002f, 9.00697994f, 12.8218699f },
    { 21, 5.54448986f, 15.4232302f, 11.4168596f },
    { 21, 4.95063019f, 7.25662994f, 9.76521969f },
    { 21, 1.34020996f, 8.36999989f, 14.8692398f },
};

F1HeldCurveKey D_003554B0[17] = {
    { 21, -2.32729006f, 9.736022f, 10.3989258f },
    { 21, -4.19804716f, 8.2797842f, 10.6008377f },
    { 21, 0.945523977f, 10.3985958f, 10.9269562f },
    { 21, -1.27388096f, 10.8743811f, 11.317256f },
    { 21, -1.64331305f, 10.2641363f, 11.4690256f },
    { 21, 6.34450102f, 10.4865856f, 8.95427322f },
    { 21, -7.39686584f, 8.93391323f, 7.25544024f },
    { 21, -6.88859701f, 3.58118296f, 8.81356812f },
    { 21, 2.54792809f, 9.08264828f, 11.679141f },
    { 21, 0.160413995f, 3.84522891f, -8.22482491f },
    { 21, -7.31678486f, 3.95248294f, -5.35184479f },
    { 21, 7.20072412f, 3.70294809f, -5.14581394f },
    { 21, -8.19011974f, 3.7885201f, -0.641523004f },
    { 21, 8.45954323f, 3.47599697f, -0.469292015f },
    { 21, 5.31882191f, 7.00038815f, 9.52524281f },
    { 21, -8.10521793f, 3.57985592f, 4.84291887f },
    { 21, 7.48657179f, 2.8041749f, 4.77356911f },
};

F1HeldCurveKey D_003555C0[23] = {
    { 21, 3.9328301f, 10.3421698f, 9.03913021f },
    { 21, 0.347539991f, 10.8238201f, 10.3250599f },
    { 21, 6.71746016f, 12.3998604f, 5.91191006f },
    { 21, -8.21156979f, 13.6747198f, 1.13863003f },
    { 21, -2.22678995f, 18.9602509f, -0.162740007f },
    { 21, 8.93377972f, 11.6428604f, -0.537029982f },
    { 21, 4.96832991f, 17.0672798f, 3.7007401f },
    { 21, -5.69983006f, 16.5564804f, 4.53150988f },
    { 21, -7.79510021f, 10.9506903f, 5.48626995f },
    { 21, 0.352169991f, 17.8892708f, 5.67465019f },
    { 21, 4.63044024f, 1.37504005f, -3.18031001f },
    { 21, -4.91571999f, 1.37504005f, -3.18031001f },
    { 21, -8.15948009f, 6.84470987f, 2.77697992f },
    { 21, -7.70231009f, 6.9176898f, 4.97840023f },
    { 21, -6.37100983f, 7.19465017f, 6.60371017f },
    { 21, -5.78431988f, 10.6567898f, 8.54504967f },
    { 21, -4.66324997f, 10.3809299f, 9.26123047f },
    { 21, -2.94296002f, 11.3186398f, 10.0466299f },
    { 21, -2.96374989f, 0.379860014f, -5.50603008f },
    { 21, 2.57264996f, 0.393240005f, -5.50664997f },
    { 21, 7.34560013f, 6.19529009f, 2.32663012f },
    { 21, 6.26713991f, 7.27134991f, 6.1792798f },
    { 21, 7.05335999f, 6.24745989f, 4.11139011f },
};

F1HeldCurveKey D_00355730[16] = {
    { 10, 45.291073f, 1.173417f, 16.142853f },
    { 10, 33.36678f, 0.910123f, -2.15159f },
    { 20, -45.291077f, 1.173414f, 16.142815f },
    { 20, -33.366783f, 0.91012f, -2.151628f },
    { 24, 3.174791f, 0.298031f, 9.550762f },
    { 24, 2.176509f, 0.650154f, 9.574982f },
    { 24, 2.139006f, 3.380624f, 8.312292f },
    { 24, 6.491759f, 3.895362f, 4.844816f },
    { 24, 2.862326f, 4.863141f, 5.999416f },
    { 24, 0.0f, 4.902415f, 3.484739f },
    { 24, -3.174791f, 0.298031f, 9.550764f },
    { 24, -2.176509f, 0.650154f, 9.574983f },
    { 24, -2.139006f, 3.380624f, 8.31229f },
    { 24, -6.491759f, 3.895362f, 4.844816f },
    { 24, -2.862326f, 4.863141f, 5.999416f },
    { 24, -0.0f, 4.902415f, 3.241104f },
};

F1HeldCurveKey D_00355830[23] = {
    { 29, 7.898259f, 1.937195f, -37.38634f },
    { 29, 16.841206f, 3.200096f, -28.158758f },
    { 4, 3.824953f, -2.138231f, -0.891013f },
    { 31, 15.391262f, 6.605861f, -5.805011f },
    { 31, -0.330245f, 4.963192f, -8.11005f },
    { 7, 3.780591f, -0.642937f, 0.940991f },
    { 10, 4.334412f, 0.15767f, -0.52111f },
    { 33, -7.898268f, 1.937233f, -37.386307f },
    { 33, -16.84121f, 3.200135f, -28.158722f },
    { 13, -3.824954f, -2.138231f, -0.891033f },
    { 35, 0.330228f, 4.963209f, -8.110028f },
    { 35, -15.391279f, 6.605879f, -5.804989f },
    { 16, -3.780586f, -0.642965f, 0.940945f },
    { 19, -4.334444f, 0.157646f, -0.521074f },
    { 3, 0.0f, 4.155556f, 35.357323f },
    { 3, 0.0f, 12.696806f, 11.843665f },
    { 25, 0.0f, -8.39629f, -20.175642f },
    { 26, 0.0f, -2.235706f, 0.148318f },
    { 26, 0.0f, -4.779484f, -13.982545f },
    { 26, 0.0f, -8.6826f, -30.849588f },
    { 27, 0.0f, 2.929011f, -1.790049f },
    { 27, 0.0f, 3.650321f, -15.545771f },
    { 27, 0.0f, -1.537825f, -26.360025f },
};

AnimEntry D_003559A0[8] = {
    { 0, 0, 0, 0, 8, 8, (PartXf *)D_0034F810, (PartXf *)D_0034F9E0 },
    { 0, 0, 0, 0, 8, 8, NULL, (PartXf *)D_0034FA60 },
    { 0, 0, 0, 0, 12, 8, NULL, (PartXf *)D_0034FAE0 },
    { 0, 0, 0, 0, 7, 8, (PartXf *)D_0034FB60, (PartXf *)D_0034FCC0 },
    { 0, 0, 0, 0, 8, 8, (PartXf *)D_0034FD40, (PartXf *)D_0034FF10 },
    { 0, 0, 0, 0, 9, 8, (PartXf *)D_0034FF90, (PartXf *)D_00350150 },
    { 0, 0, 0, 0, 7, 25, (PartXf *)D_003501D0, (PartXf *)D_00350310 },
    { 0, 0, 0, 0, 9, 18, (PartXf *)D_003504A0, (PartXf *)D_00350560 },
};

AnimEntry D_00355A40[110] = {
    { 0, 0, 0, 0, 9, 8, (PartXf *)D_00350680, (PartXf *)D_00350820 },
    { 0, 0, 0, 0, 9, 9, (PartXf *)D_003508A0, (PartXf *)D_00350970 },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, (PartXf *)D_00350A00, NULL },
    { 0, 0, 0, 0, 8, 12, NULL, (PartXf *)D_00350A20 },
    { 0, 0, 0, 0, 11, 8, (PartXf *)D_00350AE0, (PartXf *)D_00350C60 },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 4, 15, NULL, (PartXf *)D_00350CE0 },
    { 0, 0, 0, 0, 7, 8, NULL, (PartXf *)D_00350DD0 },
    { 0, 0, 0, 0, 7, 8, (PartXf *)D_00350E50, (PartXf *)D_00350ED0 },
    { 0, 0, 0, 0, 7, 1, NULL, (PartXf *)D_00350F50 },
    { 0, 0, 0, 0, 9, 14, NULL, (PartXf *)D_00351090 },
    { 0, 0, 0, 0, 9, 14, NULL, (PartXf *)D_00351170 },
    { 0, 0, 0, 0, 7, 20, NULL, (PartXf *)D_00351250 },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 8, 8, NULL, (PartXf *)D_00351390 },
    { 0, 0, 0, 0, 8, 8, (PartXf *)D_00351410, (PartXf *)D_00351590 },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 9, 14, (PartXf *)D_00351610, (PartXf *)D_00351710 },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 8, 8, NULL, (PartXf *)D_00351800 },
    { 0, 0, 0, 0, 9, 8, (PartXf *)D_00351880, (PartXf *)D_003518D0 },
    { 0, 0, 0, 0, 9, 8, NULL, (PartXf *)D_00351950 },
    { 0, 0, 0, 0, 7, 8, NULL, (PartXf *)D_003519D0 },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 7, 8, (PartXf *)D_00351A50, (PartXf *)D_00351C30 },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 8, 8, (PartXf *)D_00351CB0, (PartXf *)D_00351D50 },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 8, 8, (PartXf *)D_00351DD0, (PartXf *)D_00351E30 },
    { 0, 0, 0, 0, 8, 8, (PartXf *)D_00351EB0, (PartXf *)D_00351F10 },
    { 0, 0, 0, 0, 8, 16, (PartXf *)D_00351F90, (PartXf *)D_00352180 },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 10, 16, (PartXf *)D_00352280, (PartXf *)D_00352350 },
    { 0, 0, 0, 0, 8, 11, (PartXf *)D_00352450, (PartXf *)D_00352650 },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 10, 12, (PartXf *)D_00352700, (PartXf *)D_00352800 },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 10, 12, (PartXf *)D_00352700, (PartXf *)D_00352800 },
    { 0, 0, 0, 0, 7, 14, (PartXf *)D_003528C0, (PartXf *)D_00352A60 },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 16, 4, 8, 12, NULL, (PartXf *)D_00352B40 },
    { 0, 0, 18, 4, 9, 13, NULL, (PartXf *)D_00352C00 },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 7, 8, NULL, (PartXf *)D_00352CD0 },
    { 0, 0, 0, 0, 8, 11, NULL, (PartXf *)D_00352D50 },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 7, 8, NULL, (PartXf *)D_00352E00 },
    { 0, 0, 0, 0, 7, 8, NULL, (PartXf *)D_00352E80 },
    { 0, 0, 0, 0, 12, 8, (PartXf *)D_00352F00, (PartXf *)D_003530B0 },
    { 0, 0, 0, 0, 12, 8, (PartXf *)D_00353130, (PartXf *)D_003532E0 },
    { 0, 0, 0, 0, 7, 8, NULL, (PartXf *)D_00353360 },
    { 0, 0, 0, 0, 6, 4, (PartXf *)D_003533E0, (PartXf *)D_00353430 },
    { 0, 0, 0, 0, 8, 8, (PartXf *)D_00353470, (PartXf *)D_003534E0 },
    { 0, 0, 0, 0, 7, 10, NULL, (PartXf *)D_00353560 },
    { 0, 0, 0, 0, 7, 10, NULL, (PartXf *)D_00353600 },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 7, 8, (PartXf *)D_003536A0, (PartXf *)D_00353700 },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 9, 14, (PartXf *)D_00353780, (PartXf *)D_003538D0 },
    { 0, 0, 0, 0, 7, 17, NULL, (PartXf *)D_003539B0 },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 8, 12, (PartXf *)D_00353AC0, (PartXf *)D_00353B90 },
    { 0, 0, 0, 0, 0, 0, (PartXf *)D_00353C50, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 8, 8, (PartXf *)D_00353DD0, (PartXf *)D_00353F60 },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 8, 8, (PartXf *)D_00353FE0, (PartXf *)D_00354120 },
    { 0, 0, 0, 0, 6, 5, (PartXf *)D_003541A0, (PartXf *)D_00354380 },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 9, 23, (PartXf *)D_003543D0, (PartXf *)D_00354580 },
    { 0, 0, 0, 0, 9, 8, NULL, (PartXf *)D_003546F0 },
    { 0, 0, 0, 0, 8, 8, NULL, (PartXf *)D_00354770 },
    { 0, 0, 0, 0, 8, 12, NULL, (PartXf *)D_003547F0 },
    { 0, 0, 0, 0, 0, 0, (PartXf *)D_003548B0, NULL },
    { 0, 0, 0, 0, 0, 0, (PartXf *)D_00354950, NULL },
    { 0, 0, 0, 0, 9, 8, (PartXf *)D_00354980, (PartXf *)D_00354A60 },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, 0, 0, NULL, NULL },
};

F1HeldCurveEntry D_003562E0[1] = {
    { 0, 458759, 0, 0, NULL, NULL },
};

F1HeldCurveEntry D_00356300[61] = {
    { 720904, 0, 0, 0, D_00354AE0, NULL },
    { 1179654, 0, 0, 0, D_00354B90, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 1048583, 0, 0, 0, D_00354CB0, NULL },
    { 1245191, 0, 0, 0, D_00354DB0, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 983047, 0, 0, 0, D_00354EE0, NULL },
    { 1638406, 0, 0, 0, D_00354FD0, NULL },
    { 1245191, 0, 0, 0, D_00355150, NULL },
    { 1048583, 0, 0, 0, D_00355280, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 1245190, 0, 0, 0, D_00355380, NULL },
    { 1114121, 0, 0, 0, D_003554B0, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 1507336, 0, 0, 0, D_003555C0, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
    { 0, 0, 0, 0, NULL, NULL },
};

F1HeldCurveEntry D_003567D0[1] = {
    { 1048578, 0, 0, 0, D_00355730, NULL },
};

F1HeldCurveEntry D_003567F0[1] = {
    { 1572866, 0, 0, 0, D_00355830, NULL },
};

F1HeldCurveEntry D_00356810[1] = {
    { 0, 262150, 0, 0, NULL, NULL },
};

F1HeldCurveEntry D_00356830[1] = {
    { 0, 65543, 0, 0, NULL, NULL },
};

AnimEntry *D_00356850[52] = {
    (AnimEntry *)D_003562E0, (AnimEntry *)D_00356300, (AnimEntry *)D_0035C4F0, (AnimEntry *)D_0035C4F0,
    (AnimEntry *)D_0035C4F0, (AnimEntry *)D_0035C4F0, (AnimEntry *)D_003567D0, (AnimEntry *)D_0035C4F0,
    (AnimEntry *)D_0035C4F0, (AnimEntry *)D_003567F0, (AnimEntry *)D_0035C4F0, (AnimEntry *)D_0035C4F0,
    (AnimEntry *)D_0035C4F0, (AnimEntry *)D_0035C4F0, (AnimEntry *)D_0035C4F0, (AnimEntry *)D_0035C4F0,
    (AnimEntry *)D_0035C4F0, (AnimEntry *)D_0035C4F0, (AnimEntry *)D_0035C4F0, (AnimEntry *)D_0035C4F0,
    (AnimEntry *)D_0035C4F0, (AnimEntry *)D_0035C4F0, (AnimEntry *)D_0035C540, (AnimEntry *)D_00356810,
    (AnimEntry *)D_0035C4F0, (AnimEntry *)D_0035C4F0, (AnimEntry *)D_0035C4F0, (AnimEntry *)D_0035C4F0,
    (AnimEntry *)D_0035C4F0, (AnimEntry *)D_00356830, (AnimEntry *)D_0035C4F0, (AnimEntry *)D_0035C4F0,
    (AnimEntry *)D_0035C4F0, (AnimEntry *)D_0035C4F0, (AnimEntry *)D_0035C4F0, (AnimEntry *)D_0035C4F0,
    (AnimEntry *)D_0035C560, (AnimEntry *)D_0035C4F0, (AnimEntry *)D_0035C4F0, (AnimEntry *)D_0035C4F0,
    (AnimEntry *)D_0035C4F0, (AnimEntry *)D_0035C4F0, (AnimEntry *)D_0035C4F0, (AnimEntry *)D_0035C4F0,
    (AnimEntry *)D_0035C4F0, (AnimEntry *)D_0035C4F0, (AnimEntry *)D_0035C560, (AnimEntry *)D_0035C4F0,
    (AnimEntry *)D_0035C4F0, (AnimEntry *)D_0035C4F0, NULL, NULL,
};
#endif

f32 D_00358B90[10] = {
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f, 0.0f,
};

/* Triangle count followed by three vertex indices per triangle. */
s8 D_00358BC8[] = { 4,  0, 2, 6,  4, 6, 2,  6, 8, 0,  10, 0, 8 };

s8 D_00358BD8[] = { 4,  0, 2, 4,  4, 6, 0,  10, 0, 6,  6, 8, 10 };

s8 D_00358BE8[] = { 4,  0, 2, 10,  4, 10, 2,  4, 6, 10,  8, 10, 6 };

u32 D_00358BF8[3] = {
    0x03020201U, 0x04000003U, 0x01050504U,
};

u32 D_00358C08[3] = {
    0x06070704U, 0x01050506U, 0x04000001U,
};

u32 D_00358C18[3] = {
    0x00030302U, 0x05010100U, 0x02060605U,
};

u32 D_00358C28[3] = {
    0x07040405U, 0x02060607U, 0x05010102U,
};

u32 D_00358C38[3] = {
    0x00030302U, 0x05040400U, 0x02060605U,
};

u32 D_00358C48[3] = {
    0x06070704U, 0x01020206U, 0x04000001U,
};

u32 D_00358C58[3] = {
    0x01000003U, 0x06020201U, 0x03070706U,
};

u32 D_00358C68[3] = {
    0x04050506U, 0x03070704U, 0x06020203U,
};

u32 D_00358C78[3] = {
    0x01000003U, 0x06050501U, 0x03070706U,
};

u32 D_00358C88[3] = {
    0x07040405U, 0x02030307U, 0x05010102U,
};

#ifndef VERSION_F2
u32 D_00358C98[3] = {
    0x04000003U, 0x06050504U, 0x03070706U,
};

u32 D_00358CA8[3] = {
    0x03070704U, 0x01020203U, 0x04000001U,
};

u32 D_00358CB8[3] = {
    0x02010100U, 0x07030302U, 0x00040407U,
};

u32 D_00358CC8[3] = {
    0x05060607U, 0x00040405U, 0x07030300U,
};

u32 D_00358CD8[3] = {
    0x03020201U, 0x04070703U, 0x01050504U,
};

u32 D_00358CE8[3] = {
    0x05060607U, 0x00010105U, 0x07030300U,
};

u32 D_00358CF8[3] = {
    0x07030302U, 0x05040407U, 0x02060605U,
};

u32 D_00358D08[3] = {
    0x02060607U, 0x00010102U, 0x07030300U,
};
#endif

u32 D_00358D18[3] = {
    0x02010100U, 0x07060602U, 0x00040407U,
};

u32 D_00358D28[3] = {
    0x04050506U, 0x03000004U, 0x06020203U,
};

u32 D_00358D38[3] = {
    0x06020201U, 0x04070706U, 0x01050504U,
};

u32 D_00358D48[3] = {
    0x01050506U, 0x03000001U, 0x06020203U,
};

u32 D_00358D58[3] = {
    0x05010100U, 0x07060605U, 0x00040407U,
};

u32 D_00358D68[3] = {
    0x00040405U, 0x02030300U, 0x05010102U,
};

#ifdef VERSION_F2
u32 f2_D_00359E08[3] = {
    0x04000003U, 0x06050504U, 0x03070706U,
};

u32 f2_D_00359E18[3] = {
    0x03070704U, 0x01020203U, 0x04000001U,
};

u32 f2_D_00359E28[3] = {
    0x02010100U, 0x07030302U, 0x00040407U,
};

u32 f2_D_00359E38[3] = {
    0x05060607U, 0x00040405U, 0x07030300U,
};

u32 f2_D_00359E48[3] = {
    0x03020201U, 0x04070703U, 0x01050504U,
};

u32 f2_D_00359E58[3] = {
    0x05060607U, 0x00010105U, 0x07030300U,
};

u32 f2_D_00359E68[3] = {
    0x07030302U, 0x05040407U, 0x02060605U,
};

u32 f2_D_00359E78[3] = {
    0x02060607U, 0x00010102U, 0x07030300U,
};

ShadowSilhouette D_00358D80[16] = {
    { 8, (s8 *)0x249650, (s8 *)0x249658, (s8 *)0x249648 },
    { 12, (s8 *)D_00358BF8, (s8 *)D_00358C08, (s8 *)D_00358BC8 },
    { 12, (s8 *)D_00358C18, (s8 *)D_00358C28, (s8 *)D_00358BC8 },
    { 12, (s8 *)D_00358C38, (s8 *)D_00358C48, (s8 *)D_00358BD8 },
    { 12, (s8 *)D_00358C58, (s8 *)D_00358C68, (s8 *)D_00358BC8 },
    { 8, (s8 *)0x249660, (s8 *)0x249668, (s8 *)0x249648 },
    { 12, (s8 *)D_00358C78, (s8 *)D_00358C88, (s8 *)D_00358BD8 },
    { 12, (s8 *)f2_D_00359E08, (s8 *)f2_D_00359E18, (s8 *)D_00358BE8 },
    { 12, (s8 *)f2_D_00359E28, (s8 *)f2_D_00359E38, (s8 *)D_00358BC8 },
    { 12, (s8 *)f2_D_00359E48, (s8 *)f2_D_00359E58, (s8 *)D_00358BD8 },
    { 8, (s8 *)0x249670, (s8 *)0x249678, (s8 *)0x249648 },
    { 12, (s8 *)f2_D_00359E68, (s8 *)f2_D_00359E78, (s8 *)D_00358BE8 },
    { 12, (s8 *)D_00358D18, (s8 *)D_00358D28, (s8 *)D_00358BD8 },
    { 12, (s8 *)D_00358D38, (s8 *)D_00358D48, (s8 *)D_00358BE8 },
    { 12, (s8 *)D_00358D58, (s8 *)D_00358D68, (s8 *)D_00358BE8 },
    { 8, (s8 *)0x249680, (s8 *)0x249688, (s8 *)0x249648 },
};
#else
ShadowSilhouette D_00358D80[16] = {
    { 8, (s8 *)0x23a108, (s8 *)0x23a110, (s8 *)0x23a100 },
    { 12, (s8 *)D_00358BF8, (s8 *)D_00358C08, (s8 *)D_00358BC8 },
    { 12, (s8 *)D_00358C18, (s8 *)D_00358C28, (s8 *)D_00358BC8 },
    { 12, (s8 *)D_00358C38, (s8 *)D_00358C48, (s8 *)D_00358BD8 },
    { 12, (s8 *)D_00358C58, (s8 *)D_00358C68, (s8 *)D_00358BC8 },
    { 8, (s8 *)0x23a118, (s8 *)0x23a120, (s8 *)0x23a100 },
    { 12, (s8 *)D_00358C78, (s8 *)D_00358C88, (s8 *)D_00358BD8 },
    { 12, (s8 *)D_00358C98, (s8 *)D_00358CA8, (s8 *)D_00358BE8 },
    { 12, (s8 *)D_00358CB8, (s8 *)D_00358CC8, (s8 *)D_00358BC8 },
    { 12, (s8 *)D_00358CD8, (s8 *)D_00358CE8, (s8 *)D_00358BD8 },
    { 8, (s8 *)0x23a128, (s8 *)0x23a130, (s8 *)0x23a100 },
    { 12, (s8 *)D_00358CF8, (s8 *)D_00358D08, (s8 *)D_00358BE8 },
    { 12, (s8 *)D_00358D18, (s8 *)D_00358D28, (s8 *)D_00358BD8 },
    { 12, (s8 *)D_00358D38, (s8 *)D_00358D48, (s8 *)D_00358BE8 },
    { 12, (s8 *)D_00358D58, (s8 *)D_00358D68, (s8 *)D_00358BE8 },
    { 8, (s8 *)0x23a138, (s8 *)0x23a140, (s8 *)0x23a100 },
};
#endif

#ifndef VERSION_F2
ThingDef D_00356920[2] = {
    { 0, 0, 0, 2, 0, 0, 0, 1, 1.0f, 1, 0, 0 },
    { 1, 1, 0, 2, 0, 0, 0, 1, 1.0f, 1, 0, 0 },
};
ThingDef D_00356940[100] = {
    { 2, 2, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 3, 3, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 4, 4, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 5, 5, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 6, 6, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 7, 7, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 8, 8, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 9, 9, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 10, 10, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 11, 11, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 12, 12, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 13, 13, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 14, 14, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 15, 15, 1, 2, 0, 0, 1, 3, 1.02999997f, 1, 1, 0 },
    { 16, 16, 1, 2, 0, 0, 1, 3, 1.02999997f, 1, 1, 0 },
    { 17, 17, 1, 2, 0, 0, 1, 3, 1.02999997f, 1, 1, 0 },
    { 18, 18, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 19, 19, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 20, 20, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 21, 21, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 22, 22, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 23, 23, 1, 2, 0, 0, 1, 3, 1.02999997f, 1, 1, 0 },
    { 24, 24, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 25, 25, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 26, 26, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 27, 27, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 28, 28, 1, 2, 0, 0, 1, 3, 1.02999997f, 1, 1, 0 },
    { 29, 29, 1, 2, 0, 0, 1, 3, 1.02999997f, 1, 1, 0 },
    { 30, 30, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 31, 31, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 32, 32, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 33, 33, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 34, 34, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 35, 35, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 36, 36, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 37, 37, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 38, 38, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 39, 39, 1, 2, 0, 1, 0, 2, 1.02999997f, 1, 0, 0 },
    { 40, 40, 1, 2, 0, 1, 0, 2, 1.02999997f, 1, 0, 0 },
    { 41, 41, 1, 2, 0, 1, 0, 2, 1.02999997f, 1, 0, 0 },
    { 42, 42, 1, 2, 0, 1, 0, 2, 1.02999997f, 1, 0, 0 },
    { 43, 43, 1, 2, 0, 1, 0, 2, 1.02999997f, 1, 0, 0 },
    { 44, 44, 1, 2, 0, 1, 0, 2, 1.02999997f, 1, 0, 0 },
    { 45, 45, 1, 2, 0, 1, 1, 3, 1.02999997f, 1, 0, 0 },
    { 46, 46, 1, 2, 0, 1, 0, 2, 1.02999997f, 1, 0, 0 },
    { 47, 47, 1, 2, 0, 1, 0, 0, 1.02999997f, 1, 0, 0 },
    { 48, 48, 1, 2, 0, 1, 0, 0, 1.02999997f, 1, 0, 0 },
    { 49, 49, 1, 2, 0, 1, 0, 2, 1.02999997f, 1, 0, 0 },
    { 50, 50, 1, 2, 0, 1, 0, 2, 1.02999997f, 1, 0, 0 },
    { 51, 51, 1, 2, 0, 1, 0, 2, 1.02999997f, 1, 0, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 0, 1.02999997f, 1, 1, 0 },
    { 53, 53, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 0, 1.02999997f, 1, 1, 0 },
    { 55, 55, 1, 2, 0, 0, 0, 0, 1.02999997f, 1, 1, 0 },
    { 56, 56, 1, 2, 0, 1, 0, 2, 1.02999997f, 1, 0, 0 },
    { 57, 57, 1, 2, 0, 1, 0, 2, 1.02999997f, 1, 0, 0 },
    { 58, 58, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 59, 59, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 0, 1.02999997f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 0, 1.02999997f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 0, 1.02999997f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 0, 1.02999997f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 0, 1.02999997f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 0, 1.02999997f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 0, 1.02999997f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 0, 1.02999997f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 0, 1.02999997f, 1, 1, 0 },
    { 60, 60, 1, 2, 0, 0, 0, 2, 1.04999995f, 1, 1, 0 },
    { 61, 61, 1, 2, 0, 0, 0, 2, 1.10000002f, 1, 1, 0 },
    { 62, 62, 1, 2, 0, 0, 0, 2, 1.00999999f, 1, 1, 0 },
    { 63, 63, 1, 2, 0, 0, 0, 2, 1.01999998f, 1, 1, 0 },
    { 64, 64, 1, 2, 0, 0, 0, 2, 1.05999994f, 1, 1, 0 },
    { 65, 65, 1, 2, 0, 0, 1, 3, 1.01999998f, 1, 1, 0 },
    { 66, 66, 1, 2, 0, 0, 1, 3, 0.949999988f, 1, 1, 0 },
    { 67, 67, 1, 2, 0, 0, 1, 3, 1.00999999f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 0, 1.02999997f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 0, 1.02999997f, 1, 1, 0 },
    { 68, 68, 1, 2, 0, 0, 0, 2, 1.0f, 1, 1, 0 },
    { 69, 69, 1, 2, 0, 0, 0, 2, 1.04999995f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 0, 1.02999997f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 0, 1.02999997f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 0, 1.02999997f, 1, 1, 0 },
    { 70, 70, 1, 2, 0, 0, 0, 2, 1.02999997f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 0, 1.02999997f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 0, 1.02999997f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 0, 1.02999997f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 0, 1.02999997f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 0, 1.02999997f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 0, 1.02999997f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 0, 1.02999997f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 0, 1.02999997f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 0, 1.02999997f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 0, 1.02999997f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 0, 1.02999997f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 0, 1.02999997f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 0, 1.02999997f, 1, 1, 0 },
    { 2, 2, 1, 2, 0, 0, 0, 0, 1.02999997f, 1, 1, 0 },
};
ThingDef D_00356F80[5] = {
    { 71, 71, 2, 1, 0, 0, 0, 58, 1.39999998f, 1, 0, 0 },
    { 72, 72, 2, 1, 0, 0, 0, 59, 1.05999994f, 1, 0, 0 },
    { 73, 73, 2, 1, 0, 0, 0, 60, 1.05999994f, 1, 0, 0 },
    { 74, 74, 2, 1, 0, 0, 0, 61, 1.05999994f, 1, 0, 0 },
    { 75, 75, 2, 1, 0, 0, 0, 62, 1.05999994f, 1, 0, 0 },
};
ThingDef D_00356FD0[2] = {
    { 76, 76, 3, 1, 0, 0, 0, 63, 1.20000005f, 1, 0, 0 },
    { 77, 76, 255, 1, 0, 0, 0, 64, 1.20000005f, 1, 0, 0 },
};
ThingDef D_00356FF0[1] = {
    { 78, 77, 4, 1, 0, 0, 0, 65, 1.20000005f, 1, 0, 0 },
};
ThingDef D_00357000[1] = {
    { 79, 78, 5, 1, 0, 0, 0, 67, 1.04999995f, 1, 0, 0 },
};
ThingDef D_00357010[1] = {
    { 80, 79, 6, 1, 0, 0, 0, 68, 1.0f, 1, 0, 0 },
};
#endif

#ifndef VERSION_F2
ThingDef D_00357020[1] = {
    { 81, 80, 7, 1, 0, 0, 0, 69, 0.800000012f, 1, 0, 0 },
};

ThingDef D_00357030[1] = {
    { 82, 81, 8, 1, 0, 0, 0, 70, 1.0f, 1, 0, 0 },
};

ThingDef D_00357040[1] = {
    { 83, 82, 9, 1, 0, 0, 0, 71, 1.0f, 1, 0, 0 },
};

ThingDef D_00357050[1] = {
    { 84, 83, 10, 1, 0, 0, 0, 72, 1.0f, 1, 0, 0 },
};

ThingDef D_00357060[1] = {
    { 85, 84, 11, 1, 0, 0, 0, 73, 1.0f, 1, 0, 0 },
};

ThingDef D_00357070[1] = {
    { 86, 85, 12, 1, 0, 0, 0, 74, 1.0f, 1, 0, 0 },
};

ThingDef D_00357080[1] = {
    { 87, 86, 13, 1, 0, 0, 0, 75, 1.0f, 1, 0, 0 },
};

ThingDef D_00357090[1] = {
    { 88, 87, 14, 1, 0, 0, 0, 76, 1.0f, 1, 0, 0 },
};

ThingDef D_003570A0[2] = {
    { 89, 88, 15, 1, 0, 0, 0, 78, 0.800000012f, 1, 0, 0 },
    { 90, 89, 15, 1, 0, 0, 0, 78, 0.800000012f, 1, 0, 0 },
};

ThingDef D_003570C0[3] = {
    { 91, 90, 255, 1, 1, 0, 0, 2, 1.0f, 1, 0, 0 },
    { 92, 90, 255, 1, 1, 0, 0, 2, 1.0f, 1, 0, 0 },
    { 93, 91, 255, 1, 1, 0, 0, 2, 1.0f, 1, 0, 0 },
};

ThingDef D_003570F0[3] = {
    { 94, 92, 16, 1, 0, 0, 0, 80, 0.699999988f, 1, 0, 0 },
    { 94, 92, 16, 1, 0, 0, 0, 80, 1.5f, 1, 0, 0 },
    { 94, 92, 16, 1, 0, 0, 0, 80, 2.0f, 1, 0, 0 },
};

ThingDef D_00357120[1] = {
    { 95, 93, 17, 11, 0, 0, 0, 81, 1.0f, 2, 0, 0 },
};

ThingDef D_00357130[1] = {
    { 96, 94, 18, 2, 0, 0, 0, 82, 1.29999995f, 1, 0, 0 },
};

ThingDef D_00357140[1] = {
    { 97, 95, 19, 1, 0, 0, 0, 83, 1.0f, 1, 0, 0 },
};

ThingDef D_00357150[2] = {
    { 98, 96, 20, 2, 0, 0, 0, 84, 1.10000002f, 1, 0, 0 },
    { 99, 97, 20, 2, 0, 0, 0, 84, 1.10000002f, 1, 0, 0 },
};

ThingDef D_00357170[1] = {
    { 100, 98, 21, 1, 0, 0, 0, 85, 1.20000005f, 1, 0, 0 },
};

ThingDef D_00357180[1] = {
    { 101, 92, 255, 1, 0, 0, 0, 86, 1.0f, 1, 0, 0 },
};

ThingDef D_00357190[1] = {
    { 102, 99, 22, 3, 0, 0, 0, 87, 1.0f, 1, 0, 0 },
};

ThingDef D_003571A0[1] = {
    { 103, 100, 23, 1, 0, 0, 0, 88, 1.0f, 1, 0, 0 },
};

ThingDef D_003571B0[10] = {
    { 104, 101, 24, 3, 0, 0, 0, 89, 1.04999995f, 1, 0, 0 },
    { 105, 102, 24, 3, 0, 0, 0, 89, 1.10000002f, 1, 0, 0 },
    { 106, 103, 24, 3, 0, 0, 0, 89, 1.00999999f, 1, 0, 0 },
    { 107, 104, 24, 3, 0, 0, 0, 89, 1.01999998f, 1, 0, 0 },
    { 108, 105, 24, 3, 0, 0, 0, 89, 1.05999994f, 1, 0, 0 },
    { 109, 106, 24, 3, 0, 0, 0, 89, 1.01999998f, 1, 0, 0 },
    { 110, 107, 24, 3, 0, 0, 0, 89, 0.949999988f, 1, 0, 0 },
    { 111, 108, 24, 3, 0, 0, 0, 89, 1.00999999f, 1, 0, 0 },
    { 112, 109, 24, 3, 0, 0, 0, 89, 1.05999994f, 1, 0, 0 },
    { 113, 110, 24, 3, 0, 0, 0, 89, 1.20000005f, 1, 0, 0 },
};

ThingDef D_00357250[1] = {
    { 114, 111, 25, 6, 0, 0, 0, 91, 1.04999995f, 1, 0, 0 },
};

ThingDef D_00357260[2] = {
    { 115, 112, 26, 5, 0, 0, 0, 92, 1.0f, 2, 0, 0 },
    { 117, 113, 255, 1, 0, 0, 0, 94, 1.0f, 1, 0, 0 },
};

ThingDef D_00357280[1] = {
    { 116, 113, 27, 1, 0, 0, 0, 93, 1.0f, 1, 0, 0 },
};

ThingDef D_00357290[1] = {
    { 118, 114, 28, 1, 0, 0, 0, 93, 3.5f, 1, 0, 0 },
};

ThingDef D_003572A0[1] = {
    { 119, 115, 29, 3, 0, 0, 0, 97, 1.35000002f, 1, 0, 0 },
};

ThingDef D_003572B0[2] = {
    { 120, 116, 30, 1, 0, 0, 0, 98, 1.0f, 1, 0, 0 },
    { 121, 117, 30, 1, 0, 0, 0, 98, 1.0f, 1, 0, 0 },
};

ThingDef D_003572D0[1] = {
    { 122, 118, 31, 1, 0, 0, 0, 99, 1.0f, 1, 0, 0 },
};

ThingDef D_003572E0[1] = {
    { 123, 119, 32, 1, 0, 0, 0, 100, 1.0f, 1, 0, 0 },
};

ThingDef D_003572F0[3] = {
    { 124, 120, 33, 3, 0, 0, 0, 101, 1.5f, 1, 0, 0 },
    { 125, 121, 33, 3, 0, 0, 0, 101, 1.20000005f, 1, 0, 0 },
    { 124, 120, 33, 3, 0, 0, 0, 101, 3.0f, 1, 0, 0 },
};

ThingDef D_00357320[2] = {
    { 126, 39, 255, 1, 1, 0, 0, 2, 1.0f, 1, 0, 0 },
    { 127, 40, 255, 1, 1, 0, 0, 2, 1.0f, 1, 0, 0 },
};

ThingDef D_00357340[1] = {
    { 128, 122, 34, 3, 0, 0, 0, 0, 1.0f, 1, 0, 0 },
};

ThingDef D_00357350[1] = {
    { 129, 123, 35, 1, 0, 0, 0, 0, 1.0f, 1, 0, 0 },
};

ThingDef D_00357360[1] = {
    { 130, 124, 36, 5, 0, 0, 0, 103, 1.10000002f, 1, 0, 0 },
};

ThingDef D_00357370[1] = {
    { 131, 125, 37, 5, 0, 0, 0, 104, 0.970000029f, 1, 0, 0 },
};

ThingDef D_00357380[1] = {
    { 132, 126, 38, 5, 0, 0, 0, 105, 1.10000002f, 1, 0, 0 },
};

ThingDef D_00357390[2] = {
    { 133, 127, 39, 5, 0, 0, 0, 106, 1.04999995f, 2, 0, 0 },
    { 134, 128, 39, 5, 0, 0, 0, 106, 1.35000002f, 2, 0, 0 },
};

ThingDef D_003573B0[1] = {
    { 135, 129, 40, 5, 0, 0, 0, 108, 1.10000002f, 1, 0, 0 },
};

ThingDef D_003573C0[3] = {
    { 136, 130, 255, 1, 0, 0, 0, 0, 1.0f, 1, 0, 0 },
    { 137, 130, 255, 1, 0, 0, 0, 0, 1.0f, 1, 0, 0 },
    { 138, 130, 255, 1, 0, 0, 0, 0, 1.0f, 1, 0, 0 },
};

ThingDef D_003573F0[2] = {
    { 139, 131, 255, 1, 0, 0, 0, 0, 1.0f, 1, 0, 0 },
    { 140, 131, 255, 1, 0, 0, 0, 0, 1.0f, 1, 0, 0 },
};

ThingDef D_00357410[1] = {
    { 141, 132, 255, 1, 0, 0, 0, 0, 1.0f, 1, 0, 0 },
};

ThingDef D_00357420[1] = {
    { 142, 133, 255, 1, 0, 0, 0, 0, 1.0f, 1, 0, 0 },
};

ThingDef D_00357430[1] = {
    { 143, 134, 42, 1, 1, 0, 0, 109, 1.0f, 1, 0, 0 },
};

ThingDef D_00357440[1] = {
    { 255, 255, 255, 1, 1, 0, 0, 0, 1.0f, 1, 0, 0 },
};

ThingDef D_00357450[1] = {
    { 255, 255, 255, 1, 1, 0, 0, 0, 1.0f, 1, 0, 0 },
};

ThingDef D_00357460[1] = {
    { 144, 135, 255, 1, 1, 0, 0, 0, 1.0f, 1, 0, 0 },
};

ThingDef D_00357470[1] = {
    { 145, 136, 255, 1, 1, 0, 0, 0, 1.0f, 1, 0, 0 },
};

ThingDef D_00357480[1] = {
    { 146, 137, 43, 1, 0, 0, 0, 90, 1.0f, 0, 0, 0 },
};

ThingDef D_00357490[1] = {
    { 147, 138, 44, 1, 0, 0, 0, 0, 1.0f, 0, 0, 0 },
};

ThingDef D_003574A0[2] = {
    { 148, 139, 255, 1, 1, 0, 0, 0, 1.0f, 0, 0, 0 },
    { 149, 140, 255, 1, 1, 0, 0, 0, 1.0f, 0, 0, 0 },
};

ThingDef D_003574C0[1] = {
    { 150, 141, 45, 1, 0, 0, 0, 122, 1.0f, 0, 0, 0 },
};

ThingDef D_003574D0[1] = {
    { 255, 255, 255, 1, 1, 0, 0, 0, 1.0f, 1, 0, 0 },
};

ThingDef D_003574E0[2] = {
    { 151, 142, 255, 1, 1, 0, 0, 0, 1.0f, 0, 0, 0 },
    { 152, 143, 255, 1, 1, 0, 0, 0, 1.0f, 0, 0, 0 },
};

ThingKind gThingKinds[62] = {
    { D_00356920, 2 },
    { D_00356940, 100 },
    { D_00356F80, 5 },
    { D_00356FD0, 2 },
    { D_00356FF0, 1 },
    { D_00357000, 1 },
    { D_00357010, 1 },
    { D_00357020, 1 },
    { D_00357030, 1 },
    { D_00357040, 1 },
    { D_00357050, 1 },
    { D_00357060, 1 },
    { D_00357070, 1 },
    { D_00357080, 1 },
    { D_00357090, 1 },
    { D_00356920, 0 },
    { D_003570A0, 2 },
    { D_003570C0, 3 },
    { D_003570F0, 3 },
    { D_00357120, 1 },
    { D_00357130, 1 },
    { D_00357140, 1 },
    { D_00357150, 2 },
    { D_00357170, 1 },
    { D_00357180, 1 },
    { D_00357190, 1 },
    { D_003571A0, 1 },
    { D_003571B0, 10 },
    { D_00357250, 1 },
    { D_00357260, 2 },
    { D_00357280, 1 },
    { D_00357290, 1 },
    { D_003572A0, 1 },
    { D_003572B0, 2 },
    { D_003572D0, 1 },
    { D_003572E0, 1 },
    { D_003572F0, 3 },
    { D_00357320, 2 },
    { D_00357340, 1 },
    { D_00357350, 1 },
    { D_00357360, 1 },
    { D_00357370, 1 },
    { D_00357380, 1 },
    { D_00357390, 2 },
    { D_00356920, 0 },
    { D_003573B0, 1 },
    { D_003573C0, 3 },
    { D_003573F0, 2 },
    { D_00357410, 1 },
    { D_00357420, 1 },
    { D_00357430, 1 },
    { D_00357440, 1 },
    { D_00357450, 1 },
    { D_00357460, 1 },
    { D_00357470, 1 },
    { D_00357480, 1 },
    { D_00357490, 1 },
    { D_00356920, 0 },
    { D_003574A0, 2 },
    { D_003574C0, 1 },
    { D_003574D0, 1 },
    { D_003574E0, 2 },
};
#endif
