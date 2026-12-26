#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > shadow_volume.h */
#ifndef SHADOW_VOLUME_H
#define SHADOW_VOLUME_H

/* What the drop shadow's volume drawer (Shadow_DrawStripVolume in engine/drawing/ingame.c) works with: the table of
   outlines, its point lists (24 points each), and the VU0 maths calls it makes. */

#include "common.h"

/* The edges and caps of one shadow strip's silhouette, for each of the 16 ways its four side faces can face the
   light (bit 3 - i set: side face i faces the light). */
typedef struct {
    u32 count;          /* 0x0: points on the silhouette */
    s8 *lit;            /* 0x4: their numbers in the strip, when the strip's centre faces the light */
    s8 *unlit;          /* 0x8: the same, when it does not */
    s8 *caps;           /* 0xC: the number of cap triangles, then three point numbers per triangle */
} ShadowSilhouette;

extern ShadowSilhouette D_00358D80[16]; /* the silhouettes */
extern f32 D_0035C840[4][4];    /* the strip's four side normals, then turned by the bone */
extern f32 D_0035C9D0[24][4];   /* the silhouette points dropped onto the floor */
extern f32 D_0035CB50[24][4];   /* the silhouette points in the world */
extern s32 D_0035CCD0[24][4];   /* the dropped points on the screen */
extern f32 D_0035CE50[24][4];   /* the dropped points in view space */
extern s32 D_0035CFD0[24][4];   /* the points on the screen */

f32 sceVu0InnerProduct(f32 *v0, f32 *v1);
void sceVu0ApplyMatrix(f32 *v0, f32 (*m0)[4], f32 *v1);
void sceVu0MulMatrix(f32 (*m0)[4], f32 (*m1)[4], f32 (*m2)[4]);
void sceVu0RotTransPers(s32 *v0, f32 (*m0)[4], f32 *v1, s32 mode);

#endif

#else
/* BOTH GAMES | include > shadow_volume.h */
#ifndef SHADOW_VOLUME_H
#define SHADOW_VOLUME_H

/* What the drop shadow's volume drawer (func_00347D60 in engine/drawing/ingame.c) works with: the table of
   silhouettes, its point buffers (24 points each), and the libvu0 calls it makes. */

#include "common.h"

/* The edges and caps of one shadow strip's silhouette, for each of the 16 ways its four side faces can face the
   light (bit 3 - i set: side face i faces the light). */
typedef struct {
    u32 count;          /* 0x0: points on the silhouette */
    s8 *lit;            /* 0x4: their numbers in the strip, when the strip's centre faces the light */
    s8 *unlit;          /* 0x8: the same, when it does not */
    s8 *caps;           /* 0xC: the number of cap triangles, then three point numbers per triangle */
} ShadowSilhouette;

extern ShadowSilhouette D_00358D80[16]; /* the silhouettes */
extern f32 D_0035C840[4][4];    /* the strip's four side normals, then turned by the bone */
extern f32 D_0035C9D0[24][4];   /* the silhouette points dropped onto the floor */
extern f32 D_0035CB50[24][4];   /* the silhouette points in the world */
extern s32 D_0035CCD0[24][4];   /* the dropped points on the screen */
extern f32 D_0035CE50[24][4];   /* the dropped points in view space */
extern s32 D_0035CFD0[24][4];   /* the points on the screen */

f32 sceVu0InnerProduct(f32 *v0, f32 *v1);
void sceVu0ApplyMatrix(f32 *v0, f32 (*m0)[4], f32 *v1);
void sceVu0MulMatrix(f32 (*m0)[4], f32 (*m1)[4], f32 (*m2)[4]);
void sceVu0RotTransPers(s32 *v0, f32 (*m0)[4], f32 *v1, s32 mode);

#endif

#endif
