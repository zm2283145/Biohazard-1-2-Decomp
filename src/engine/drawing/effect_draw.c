// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | engine > drawing > effect_draw.c */
/* The drawing of one effect. It stands in a file of its own because the original compiled it with no prototype for
   get_pitch_between_points and get_yaw_between_points in sight: Effect_Draw uses their results as plain ints, with no
   mask, while every caller that sees the prototypes masks the u16 they return. */
#include "common.h"
#include "world_state.h"
#include "options.h"
#include "camera.h"
#include "room.h"
#include "object.h"
#include "system.h"
#include "game.h"
#include "drawcb.h"
#include "vu0.h"
#include "effect.h"
#include "effect_draw.h"

extern u8 gMaterials[][0x4C];
extern f32 D_00470910[4];
extern f32 gCameraPos[3];
void select_cached_render_pipeline_mode(s32 mode);
void reset_texture_matrix(void);
void flSetRenderState(u32 id, u32 val);
void set_blend_mode(s32 a, s32 b);
void *memcpy(void *dst, const void *src, u32 n);
void bind_render_resource_in_arrays(s32 model, s32 i, s32 tex);
void add_matrix_translation_xyz(Mat44 *m, f32 x, f32 y, f32 z);
void flmatScaleVector33(f32 *m, const f32 *scale);
void route_global_light_publication(u8 a, s32 b);
s32 flExecuteClay(u32 n, s32 unused);
s32 get_pitch_between_points();
s32 get_yaw_between_points();

#pragma push
/* match: level 4 (it keeps 0.0f in a saved float register across the calls, as the original) */
#pragma optimization_level 4
/* Draws an effect: its model part (from its def's model, by frame unless flag 0x4000) with
   its colour, texture scroll (0x200) and matrix: its own or the one it follows, facing the
   camera for 0x800 (upright for 0x1000), in the room's space for 0x4000.
   Both games. */
void Effect_Draw(void *e0) {
    EffDraw *e = e0;
    EffDef *def;
    s16 k;
    s32 i;
    EffModel *md;
    s32 rx;
    s32 ry;
    s32 turn;           /* match: a local of its own for the second yaw (with rx or ry used again the three saved
                           registers of that block come out in another order) */
    s32 col;
    f32 p[3];
    f32 cam[3];
    f32 w[3];
    f32 d[3];
    f32 v[4];
    Mat44 m;
    Mat44 m2;
    Mat44 m3;
    EffMat mat;

    select_cached_render_pipeline_mode(1);
    reset_texture_matrix();
    def = e->def;
    md = (EffModel *)def->model;
    flmatInit(&m);
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, (u32)NULL);
    if (e->flags & 0x200) {
        flmatMakeTrans(&m3, e->uv[0] + e->uvOfs[0], e->uv[1] + e->uvOfs[1], 0.0f);
        flmatSetXYZ33(&m3, 0.0f, 0.0f, e->uvRot);
        flmatScaleFactor33(&m3, e->uvScale[0], e->uvScale[1], 1.0f);
    } else {
        flmatMakeTrans(&m3, 0.0f, 0.0f, 0.0f);
        flmatSetXYZ33(&m3, 0.0f, 0.0f, 0.0f);
    }
    flSetRenderState(0x19, (u32)&m3);
    if (e->flags & 0x400) {
        set_blend_mode(4, 1);
    } else {
        set_blend_mode(4, 5);
    }
    if (e->active != 0 && e->visible != 0 && (e->flags & 0x8000)) {
        if (e->flags & 0x4000) {
            k = e->part;
        } else {
            /* the frame's part numbers. match: the table is read through a cast at the point of use (plain
               indexing adds in another order) */
            k = ((s16 (*)[16])((EffModel *)def->model)->frameParts)[e->frame][e->part];
        }
        if (md->parts[k].model != -1 && md->parts[k].model != 0) {
            if ((e->flags & 0x4000) && (e->flags & 0x40)) {
                col = (u32)(255.0f * e->col[3]) << 24;
                col |= (u32)(255.0f * e->col[0]) << 16;
                col |= (u32)(255.0f * e->col[1]) << 8;
                col |= (u32)(255.0f * e->col[2]);
            } else {
                col = -1;
            }
            if (md->parts[k].unk88 != 0) {
                apply_part_render_state(&md->parts[k], &col);
            }
            for (i = 0; i < md->parts[k].nTex; i++) {
                memcpy(&mat, gMaterials[md->materialIds[md->parts[k].tex[i]]], 0x4C);
                if (e->flags & 0x80) {
                    mat.col[3] = e->col[3];
                }
                if (e->flags & 0x40) {
                    mat.col[0] = e->col[0];
                    mat.col[1] = e->col[1];
                    mat.col[2] = e->col[2];
                }
                flSetRenderState((u8)(i + 0x3A), (u32)&mat);
                if (mat.tex != 0) {
                    bind_render_resource_in_arrays(md->parts[k].model, i, mat.tex);
                }
            }
            p[0] = 0.0f;
            p[1] = 0.0f;
            p[2] = 0.0f;
            if (e->flags & 0x4000) {
                if (e->flags & 0x800) {
                    if (e->flags & 0x1000) {
                        flmatGetTrans(p, e->mtx);
                        flmatCopy(&m2, e->mtx);
                        flmatSetTrans(&m2, 0.0f, 0.0f, 0.0f);
                    } else {
                        if (e->mtx != NULL) {
                            flmatGetTrans(p, e->mtx);
                        }
                        flmatInit(&m2);
                        cam[0] = gCameraPos[0];
                        cam[1] = gCameraPos[1];
                        cam[2] = gCameraPos[2];
                        /* match: no prototype in sight for the two angle functions (see the top of the file), so their
                           results are ints here and the mask comes only where they are used */
                        rx = 0x10000 - get_pitch_between_points(p, cam);
                        ry = get_yaw_between_points(p, cam);
                        flmatRotX33(&m2, flConvertStoR((u16)rx));
                        flmatRotY33(&m2, flConvertStoR((u16)ry));
                    }
                } else if (e->mtx != NULL) {
                    flmatCopy(&m2, e->mtx);
                    flmatGetTrans(p, &m2);
                    flmatSetTrans(&m2, 0.0f, 0.0f, 0.0f);
                } else {
                    flmatInit(&m2);
                }
                flmatInit(&m);
                flmatScaleVector33((f32 *)&m, e->scale);
                Mtx_RotAngles(e->rot[0], e->rot[1], e->rot[2], &m);
                flmatMul33_2(&m, &m2);
                add_matrix_translation_xyz(&m, e->pos[0], e->pos[1], e->pos[2]);
                add_matrix_translation_xyz(&m, p[0], p[1], p[2]);
                if ((e->flags & 0x800) && (e->flags & 0x1000)) {
                    flmatInvert(&m3, &m);
                    flmatGetTrans(v, &m);
                    /* match: these three stores are not plain d[n] in the original: with plain d[n] the
                       compiler shares the addresses of d[1] and d[2] with the lines after the call, and the
                       original only starts sharing them there. Any other spelling gives the original's
                       code; the cast is the smallest one (the original's is not known: perhaps a vector
                       macro). */
                    ((f32 *)d)[0] = gCameraPos[0] - v[0];
                    ((f32 *)d)[1] = gCameraPos[1] - v[1];
                    ((f32 *)d)[2] = gCameraPos[2] - v[2];
                    flvecApplyMat33(w, d, (f32 *)&m3);
                    d[0] = d[1] = d[2] = 0.0f;     /* from the origin */
                    turn = get_yaw_between_points(d, w);
                    flmatInit(&m3);
                    flmatRotY33(&m3, flConvertStoR((u16)turn));
                    flmatGetTrans(d, &m);
                    flmatMul33_2(&m3, &m);
                    flmatCopy(&m, &m3);
                    flmatSetTrans(&m, d[0], d[1], d[2]);
                }
            } else {
                flmatInit(&m);
                if (e->flags & 0x800) {
                    flmatInvert(&m2, (Mat44 *)&gViewMatrix);
                    if (e->mtx != NULL) {
                        flmatGetTrans(p, e->mtx);
                    }
                } else if (e->mtx == NULL) {
                    flmatInit(&m2);
                } else {
                    flmatCopy(&m2, e->mtx);
                    flmatGetTrans(p, &m2);
                }
                flmatScaleVector33((f32 *)&m, e->scale);
                Mtx_RotAngles(e->rot[0], e->rot[1], e->rot[2], &m);
                flmatMul33_2(&m, &m2);
                add_matrix_translation_xyz(&m, e->pos[0], e->pos[1], e->pos[2]);
                add_matrix_translation_xyz(&m, p[0], p[1], p[2]);
            }
            if (e->flags & 0x4000) {
                flmatAddTrans2(&m, D_00470910);
            }
            flSetRenderState(0x1A, (u32)&m);
            if (md->parts[k].unk90[0] == 2) {
                route_global_light_publication(e->unk238, 1);
            } else {
                route_global_light_publication(e->unk238, 0);
            }
            if (!(e->flags & 0x4000)) {
                if (e->flags & 0x10000) {
                    flSetRenderState(0x6C, (u32)NULL);
                    flExecuteClay(md->parts[k].model, 0);
                    flSetRenderState(0x6C, 1);
                } else {
                    flSetRenderState(0x6C, 1);
                    flExecuteClay(md->parts[k].model, 0);
                }
            } else {
                flExecuteClay(md->parts[k].model, 0);
            }
        }
    }
}
#pragma pop
