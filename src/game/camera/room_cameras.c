// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | game > camera > room_cameras.c */
/* GAME.BIN: the room's cameras (as script ops 0x11-0x16 treat them), set up from the room data.
   Cameras of type 8 chain (prev/next) into paths. */

#include "common.h"
#include "game.h"
#include "room.h"
#include "object.h"
#include "camera.h"
#include "vu0.h"
#include "message.h"
#include "options.h"
#include "gamedecl.h"

/* A camera as the room data gives it. */
typedef struct {
    s32 type;           /* 0x000: 1-9 (0: none) */
    s32 unk4;
    s32 unk8;           /* 0x008 */
    s32 unkC[4];        /* 0x00C */
    f32 unk1C;          /* 0x01C */
    f32 unk20;          /* 0x020 */
    s32 unk24[8][3];    /* 0x024 */
    s32 pts[4][2][3];   /* 0x084: four pairs of points */
    u8 unkE4[0x10];     /* 0x0E4 */
    s32 unkF4;          /* 0x0F4 */
    s32 unkF8;          /* 0x0F8 */
    s32 prev;           /* 0x0FC */
    s32 next;           /* 0x100 */
    f32 unk104[3];      /* 0x104 */
    f32 unk110[3];      /* 0x110 */
    u8 unk11C[8];       /* 0x11C */
    s32 unk124;         /* 0x124 */
    s32 unk128;         /* 0x128 */
    s32 unk12C;         /* 0x12C */
} RoomCamDef;

typedef struct RoomCam {
    u8 on;              /* 0x000: taken into the choice (script ops 0x10-0x12) */
    u8 type;            /* 0x001 */
    u8 unk2;
    u8 unk3;            /* 0x003 */
    s32 unk4[4];        /* 0x004 */
    f32 unk14;          /* 0x014 */
    f32 unk18;          /* 0x018 */
    f32 unk1C[3];       /* 0x01C */
    s32 unk28[8][3];    /* 0x028 */
    s32 pts[4][2][3];   /* 0x088 */
    f32 len0;           /* 0x0E8: between the first pair */
    f32 len3;           /* 0x0EC: between the last */
    s32 unkF0;          /* 0x0F0: which corners make the two ends (low and high half) */
    f32 ends[2][2][3];  /* 0x0F4: each end's first and last corner */
    f32 dirs[4][3];     /* 0x124: each end's two edge directions */
    s32 unk154[4];      /* 0x154 */
    u8 unk164;          /* 0x164 */
    u8 prev;            /* 0x165: 0xFF: none */
    u8 next;            /* 0x166 */
    u8 unk167;          /* 0x167 */
    f32 unk168[3];      /* 0x168 */
    f32 unk174[3];      /* 0x174 */
    f32 pathPos;        /* 0x180 */
    struct RoomCam *head; /* 0x184: its path's first */
    u8 unk188[8];       /* 0x188 */
    s32 unk190;         /* 0x190 */
    s32 unk194;         /* 0x194 */
} RoomCam;              /* 0x198 */

typedef struct {
    s8 unk0;            /* 0x00 */
    s8 count;           /* 0x01 */
    u8 unk2;            /* 0x02 */
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 cur;             /* 0x05 */
    u16 unk6;           /* 0x06 */
    f32 unk8;           /* 0x08: the camera's place along its path (eased toward unk10) */
    f32 unkC;           /* 0x0C: its target's (toward unk14) */
    f32 unk10;          /* 0x10 */
    f32 unk14;          /* 0x14 */
    struct RoomCam *unk18; /* 0x18: the camera last set */
    u8 unk1C[8];
    u8 unk24;           /* 0x24: our player */
    u8 unk25;           /* 0x25 */
    u8 unk26;           /* 0x26 */
    u8 unk27;
    f32 unk28;          /* 0x28 */
#ifdef VERSION_F2
    u8 unk2C[4];        /* (File 2 has 4 bytes fewer here: its cams start at 0x30) */
#else
    u8 unk2C[8];
#endif
    RoomCam cams[32];   /* 0x34 */
} RoomCams;             /* 0x3334 */

typedef struct {
    u8 unk0[4];
    u16 count;          /* 0x4 */
    u8 unk6[2];
    s32 offs[1];        /* 0x8: each camera's, from here */
} RoomCamFile;

typedef struct {
    f32 v[3];
} CamVec;

/* One face (corners a, b, c of camera c's zone) of RoomCam_IsPlayerInside's test. */
#define CAM_FACE(k, a, b, c_, ydst, pyexpr)                                                 \
    t[0].x = c->unk28[a][0];                                                                \
    (ydst) = c->unk28[a][1];                                                                \
    t[0].z = c->unk28[a][2];                                                                \
    t[1].x = c->unk28[b][0];                                                                \
    t[1].y = c->unk28[b][1];                                                                \
    t[1].z = c->unk28[b][2];                                                                \
    t[2].x = c->unk28[c_][0];                                                               \
    t[2].y = c->unk28[c_][1];                                                               \
    t[2].z = c->unk28[c_][2];                                                               \
    if (UnitNormalVectorCCW(&t[0].x, &t[1].x, &t[2].x, n[k]) == 0) {                        \
        return 0;                                                                           \
    }                                                                                       \
    q[k] = t[0];                                                                            \
    pt = *(CamVec *)p->pos;                                                                 \
    (pyexpr) += 10.0f

/* A message's camera: keys for the eye and for the target (0x38 bytes an entry; the time of the
   one after is 0xFFFF at the end). */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    Vec3 pos;           /* 0x04 */
    u8 unk10[4];
    f32 fov;            /* 0x14 */
    s32 roll;           /* 0x18 */
    f32 tan[3];         /* 0x1C: (for the curve to the next key) */
    u8 unk28[8];
    f32 rollEase;       /* 0x30: not 0: the roll eases (Math_EaseBetween) */
    f32 fovEase;        /* 0x34: the same for the field of view */
} CamKey;

typedef union {
    struct {
        Mat44 view;
        Camera cam;
    } v;
    u128 q[11];
} ViewCam;              /* gViewMatrix and gCamera together (copied by 16 bytes) */


extern RoomCams gRoomCameras;
extern u8 D_006D6CD0[4][4];     /* the corners of end 0, by unkF0 & 3 */
extern u8 D_006D6CE0[4][4];     /* end 1, by (unkF0 >> 16) & 3 */
extern u8 D_0048AC10[];         /* (0x290-0x293: the camera's four switches) */
extern DrawObjFull gPlayers[];
extern CamKey *D_0023BD48;      /* the eye's key now */
extern CamKey *D_0023BD4C;      /* the target's */
extern f32 D_00239EAC;

void *memset(void *p, s32 c, u32 n);
void *memcpy(void *d, const void *s, u32 n);
void RoomCam_SetUp(RoomCamFile *f);
void RoomCam_CalcEnd(RoomCam *c, s32 which);
void find_nearest_point_on_line_3d(f32 *a, f32 *b, f32 *c, f32 *out);
void PointToPoint(f32 *out, const f32 *a, const f32 *b);
s8 VER_LABEL(RoomCam_IsPlayerInside, func_00595EB0)(u16 i, RoomCam *c);
f32 RoomCam_PointRatio(f32 *ends, s32 which, f32 x, f32 z);
f32 flFraction(f32 x);
void bezier_point_xyz(Vec3 *from, f32 *tan, Vec3 *to, Vec3 *out, f32 t);
void RoomCam_SetPath(RoomCam *c);
f32 Math_EaseBetween(f32 from, f32 to, f32 t, f32 ease);
f32 func_00590AE0(f32 lens);

u8 D_006D6CD0[4][4] = {
    { 0, 7, 1, 6 },
    { 0, 5, 3, 6 },
    { 1, 6, 0, 7 },
    { 3, 6, 0, 5 },
};

u8 D_006D6CE0[4][4] = {
    { 0, 5, 3, 6 },
    { 1, 6, 0, 7 },
    { 3, 6, 0, 5 },
    { 0, 7, 1, 6 },
};

/* Sets the room's cameras up from f.
   Both games. */
void RoomCam_SetUp(RoomCamFile *f) {
    u16 n;
    u16 i;
    RoomCams *t = &gRoomCameras;
    s32 *off;
    RoomCamDef *d;
    f32 v[2][3];
    s8 j;
    s8 k;
    u8 at;
    RoomCam *c;
    RoomCam *head;
    RoomCam *p;

    memset(t, 0, sizeof(RoomCams));
    n = f->count;
    gRoomCameras.unk0 = 1;
    gRoomCameras.unk24 = gGame.playerNo;
    gRoomCameras.unk2 = 0;
    gRoomCameras.count = n;
    gRoomCameras.unk3 = 0xFF;
    gRoomCameras.unk28 = 80.0f;
#ifdef VERSION_F2
    gRoomCameras.cur = 0xFF;
#endif
    gRoomCameras.unk26 = 0;
    gRoomCameras.unk18 = 0;
    gRoomCameras.unk10 = 0;
    gRoomCameras.unk8 = 0;
    gRoomCameras.unk14 = 0;
    gRoomCameras.unkC = 0;
    gRoomCameras.unk6 = 0;
    gRoomCameras.unk25 = 0;
    for (off = f->offs, i = 0; i < n; i++, off++) {
        d = (RoomCamDef *)((u8 *)f + *off);
        switch (d->type) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            t->cams[i].on = 0;
            t->cams[i].type = d->type;
            t->cams[i].unk4[0] = d->unkC[0];
            t->cams[i].unk4[1] = d->unkC[1];
            t->cams[i].unk4[2] = d->unkC[2];
            t->cams[i].unk4[3] = d->unkC[3];
            t->cams[i].unk14 = d->unk1C;
            t->cams[i].unk18 = d->unk20;
            t->cams[i].unkF0 = d->unk8;
            t->cams[i].unk3 = d->unkF4;
            t->cams[i].unk167 = d->unk12C;
            memcpy(t->cams[i].unk154, d->unkE4, 0x10);
            memcpy(t->cams[i].unk188, d->unk11C, 8);
            t->cams[i].unk190 = d->unk124;
            t->cams[i].unk194 = d->unk128;
            for (j = 0; j < 8; j++) {
                for (k = 0; k < 3; k++) {
                    t->cams[i].unk28[j][k] = d->unk24[j][k];
                }
            }
            for (j = 0; j < 4; j++) {
                for (k = 0; k < 3; k++) {
                    t->cams[i].pts[j][0][k] = d->pts[j][0][k];
                    t->cams[i].pts[j][1][k] = d->pts[j][1][k];
                }
            }
            t->cams[i].unk1C[0] = d->pts[1][0][0];
            t->cams[i].unk1C[1] = d->pts[1][0][1];
            t->cams[i].unk1C[2] = d->pts[1][0][2];
            for (j = 0; j < 2; j++) {
                v[j][0] = d->pts[0][j][0];
                v[j][1] = d->pts[0][j][1];
                v[j][2] = d->pts[0][j][2];
            }
            t->cams[i].len0 = flvecCalcDistance(v[0], v[1]);
            RoomCam_CalcEnd(&t->cams[i], 0);
            for (j = 0; j < 2; j++) {
                v[j][0] = d->pts[3][j][0];
                v[j][1] = d->pts[3][j][1];
                v[j][2] = d->pts[3][j][2];
            }
            t->cams[i].len3 = flvecCalcDistance(v[0], v[1]);
            RoomCam_CalcEnd(&t->cams[i], 1);
            t->cams[i].unk164 = d->unkF8;
            t->cams[i].prev = d->prev;
            t->cams[i].next = d->next;
            for (j = 0; j < 3; j++) {
                t->cams[i].unk168[j] = d->unk104[j];
                t->cams[i].unk174[j] = d->unk110[j];
            }
            break;
        }
    }
    /* Link the paths: each type 8 camera with no prev starts one. */
    for (i = 0; i < t->count; i++) {
        if (t->cams[i].type != 8 || t->cams[i].prev != 0xFF) {
            continue;
        }
        p = &t->cams[i];
        p->pathPos = 0.0f;
        p->head = p;
        at = i;
        head = p;
        while (p->next != 0xFF) {
            if (t->cams[p->next].type != 8 || t->cams[p->next].prev != at) {
                break;
            }
            c = &t->cams[p->next];
            at = t->cams[c->prev].next;
            t->cams[p->next].head = head;
            c->pathPos = c->unk164;
            p = c;
        }
    }
}

/* Works out end which of c: its four corners (on the ground), and from them the edges.
   Both games. */
void RoomCam_CalcEnd(RoomCam *c, s32 which) {
    f32 *q;
    f32 n[4];
    f32 p[4][3];

    if (which == 0) {
        p[0][0] = c->unk28[D_006D6CD0[c->unkF0 & 3][0]][0];
        p[0][2] = c->unk28[D_006D6CD0[c->unkF0 & 3][0]][2];
        p[1][0] = c->unk28[D_006D6CD0[c->unkF0 & 3][1] - 4][0];
        p[1][2] = c->unk28[D_006D6CD0[c->unkF0 & 3][1] - 4][2];
        p[2][0] = c->unk28[D_006D6CD0[c->unkF0 & 3][2]][0];
        p[2][2] = c->unk28[D_006D6CD0[c->unkF0 & 3][2]][2];
        p[3][0] = c->unk28[D_006D6CD0[c->unkF0 & 3][3] - 4][0];
        p[3][2] = c->unk28[D_006D6CD0[c->unkF0 & 3][3] - 4][2];
    } else {
        p[0][0] = c->unk28[D_006D6CE0[(c->unkF0 >> 16) & 3][0]][0];
        p[0][2] = c->unk28[D_006D6CE0[(c->unkF0 >> 16) & 3][0]][2];
        p[1][0] = c->unk28[D_006D6CE0[(c->unkF0 >> 16) & 3][1] - 4][0];
        p[1][2] = c->unk28[D_006D6CE0[(c->unkF0 >> 16) & 3][1] - 4][2];
        p[2][0] = c->unk28[D_006D6CE0[(c->unkF0 >> 16) & 3][2]][0];
        p[2][2] = c->unk28[D_006D6CE0[(c->unkF0 >> 16) & 3][2]][2];
        p[3][0] = c->unk28[D_006D6CE0[(c->unkF0 >> 16) & 3][3] - 4][0];
        p[3][2] = c->unk28[D_006D6CE0[(c->unkF0 >> 16) & 3][3] - 4][2];
    }
    p[0][1] = 0.0f;
    p[1][1] = 0.0f;
    p[2][1] = 0.0f;
    p[3][1] = 0.0f;
    *(Vec3 *)((u8 *)c->ends + which * 24) = *(Vec3 *)p[0];
    *(Vec3 *)((u8 *)c->ends + which * 24 + 12) = *(Vec3 *)p[3];
    find_nearest_point_on_line_3d(p[0], p[1], p[2], n);
    q = p[2];
    PointToPoint(c->dirs[which * 2], q, n);
    flvecNormalize(c->dirs[which * 2]);
    find_nearest_point_on_line_3d(q, p[3], p[0], n);
    PointToPoint(c->dirs[which * 2 + 1], p[0], n);
    flvecNormalize(c->dirs[which * 2 + 1]);
}

void RoomCam_SetFixed(RoomCam *c);
void RoomCam_SetRail(RoomCam *c);
void RoomCam_SetPath(RoomCam *c);
void Camera_SendToRenderer(void);
void RoomLight_SetCurrent(u8 id);

/* Picks the room camera for our player's place (highest rank, keeping the current one on a tie or for 8
   frames when it ranks below the old one), then gets its lights, the room parts it shows and its
   switches, and starts by its type.
   Both games. */
void RoomCam_Choose(void) {
    u16 i;
    RoomCams *t = &gRoomCameras;
    u16 k;
    u8 sel;
    u8 best;
    Room *r;
    s32 idx;

    gRoomCameras.unk4 = 0;
    if (gRoomCameras.unk0 == 0) {
        return;
    }
    sel = 0xFF;
    if (gRoomCameras.unk6 != 0) {
        sel = gRoomCameras.cur;
    } else {
        for (i = 0, best = sel; i < t->count; i++) {
            if (t->cams[i].on == 0 || VER_LABEL(RoomCam_IsPlayerInside, func_00595EB0)(i, &t->cams[i]) != 1) {
                continue;
            }
            if (best == 0xFF) {
                best = t->cams[i].unk167;
                sel = i;
            } else if (best == t->cams[i].unk167) {
                if (t->unk3 == i) {
                    sel = i;
                }
            } else if (best < t->cams[i].unk167) {
                best = t->cams[i].unk167;
                sel = i;
            }
        }
    }
    if (sel == 0xFF) {
        if (t->unk3 == 0xFF) {
            sel = 0;
        } else {
            Camera_SendToRenderer();
            return;
        }
    }
    if (t->unk3 == sel) {
        if (t->unk26 < 0xFF) {
            t->unk26++;
        }
    } else {
        if (t->unk3 != 0xFF) {
            if (t->cams[t->unk3].unk167 > t->cams[sel].unk167 && t->unk26 < 8) {
                t->unk26++;
                Camera_SendToRenderer();
                return;
            }
            t->unk4 = 1;
        }
        t->unk3 = sel;
        t->unk26 = 0;
        RoomLight_SetCurrent(t->cams[sel].unk3);
        r = &D_00470090;
        for (k = 0; k < r->nParts; k++) {
            idx = k;
            r->partFlags[idx] &= ~1;
            if (t->cams[sel].unk154[(u32)idx >> 5] & (1 << (k % 32))) {
                r->partFlags[idx] |= 1;
            }
        }
        memcpy(gRoomCameras.unk1C, t->cams[sel].unk188, 8);
    }
    for (k = 0; k < 4; k++) {
        idx = k;
        if (t->cams[sel].unk190 & (1 << idx)) {
            D_0048AC10[0x290 + idx] = 1;
        } else {
            D_0048AC10[0x290 + idx] = 0;
        }
    }
#ifdef VERSION_F2
    *(u16 *)gRoomCameras.unk2C = (u32)t->cams[sel].unk194 >> 16;
#endif
    switch (t->cams[sel].type) {
    case 1:
        gRoomCameras.unk18 = &t->cams[sel];
        RoomCam_SetFixed(&t->cams[sel]);
        break;
    case 8:
        RoomCam_SetPath(&t->cams[sel]);
        break;
    default:
        RoomCam_SetRail(&t->cams[sel]);
        break;
    }
    Camera_SendToRenderer();
}

/* The unit normal of triangle b a p (as SUBMAIN's func_00340630).
   Both games. */
// src: MH1-SYM 0x001208D0
s32 UnitNormalVectorCCW(const f32 *a, const f32 *b, const f32 *p, f32 *out) {
    f32 u[4];
    f32 w[4];

    PointToPoint(u, a, b);
    PointToPoint(w, p, b);
    flvecOuterProduct(out, w, u);
    flvecNormalize(out);
    return flvecCalcLength(out) != 0.0f;
}

/* Whether p is in front of the plane through q with normal n.
   File 1 only. */
#ifdef VERSION_F2
s32 Plane_IsPointInFrontF2(f32 *p, f32 *q, f32 *n);
#else
s32 Plane_IsInFront(f32 *p, f32 *q, f32 *n) {
    f32 w[4];

    PointToPoint(w, p, q);
    return flvecInnerProduct(w, n) > 0.0f;
}

#endif

/* Whether our player (10 up) is inside camera c's zone (eight corners).
   File 1 only. */
/* Whether our player (+10 along y) lies on the inside of all six faces of camera c's zone.
   match: t0y and py hold &t[0].y and &pt.v[1] so those addresses take s3 and s2 ahead of &t[1] and &t[2].
   Both games. */
s8 VER_LABEL(RoomCam_IsPlayerInside, func_00595EB0)(u16 i, RoomCam *c) {
    DrawObjFull *p = &gPlayers[gRoomCameras.unk24];
    CamVec pt;
    f32 n[6][3];
    Vec3 q[6];
    Vec3 t[3];
    f32 *t0y;
    f32 *py;

    CAM_FACE(0, 0, 3, 1, *(t0y = &t[0].y), *(py = &pt.v[1]));
    if (VER_LABEL(Plane_IsInFront, Plane_IsPointInFrontF2)(pt.v, &q[0].x, n[0])) {
        return 0;
    }
    CAM_FACE(1, 0, 1, 4, *t0y, *py);
    if (VER_LABEL(Plane_IsInFront, Plane_IsPointInFrontF2)(pt.v, &q[1].x, n[1])) {
        return 0;
    }
    CAM_FACE(2, 0, 4, 3, *t0y, *py);
    if (VER_LABEL(Plane_IsInFront, Plane_IsPointInFrontF2)(pt.v, &q[2].x, n[2])) {
        return 0;
    }
    CAM_FACE(3, 6, 7, 5, *t0y, *py);
    if (VER_LABEL(Plane_IsInFront, Plane_IsPointInFrontF2)(pt.v, &q[3].x, n[3])) {
        return 0;
    }
    CAM_FACE(4, 6, 2, 7, *t0y, *py);
    if (VER_LABEL(Plane_IsInFront, Plane_IsPointInFrontF2)(pt.v, &q[4].x, n[4])) {
        return 0;
    }
    CAM_FACE(5, 6, 5, 2, *t0y, *py);
    return !VER_LABEL(Plane_IsInFront, Plane_IsPointInFrontF2)(pt.v, &q[5].x, n[5]);
}

/* Sets the camera for a fixed room camera c (type 1): its eye at the second pair's first point, its
   angles, roll and field of view, and what it looks at: straight ahead (the camera's distance along its
   angles), then the third pair's first point.
   Both games. */
void RoomCam_SetFixed(RoomCam *c) {
    f32 m[16];
    f32 v[3];

    Camera_SetDefaults();
    gCamera.pos.x = c->pts[1][0][0];
    gCamera.pos.y = c->pts[1][0][1];
    gCamera.pos.z = c->pts[1][0][2];
    gCamera.unk64 = c->unk4[0];
    gCamera.unk68 = c->unk4[1];
    gCamera.roll = c->unk4[2];
    gCamera.fov = c->unk14;
    flmatInit(m);
    Mtx_RotAngles(gCamera.unk64, gCamera.unk68, 0, m);
    v[0] = v[1] = 0.0f;
    v[2] = -gCamera.unk54;
    flvecApplyMat33((f32 *)&gCamera.target, v, m);
    gCamera.target.x = c->pts[2][0][0];
    gCamera.target.y = c->pts[2][0][1];
    gCamera.target.z = c->pts[2][0][2];
}

/* How far our player is from camera c's end which (0 or 1) toward the other side: 0-1.
   Both games. */
f32 RoomCam_PlayerRatio(RoomCam *c, s32 which) {
    DrawObjFull *p = &gPlayers[gRoomCameras.unk24];

    return RoomCam_PointRatio(c->ends[0][0], which, p->pos[0], p->pos[2]);
}

/* For point (x, z): its distance in from end which's first edge over the sum of that and its
   distance in from the second (each along its edge direction).
   Both games. */
f32 RoomCam_PointRatio(f32 *ends, s32 which, f32 x, f32 z) {
    f32 *e = ends + which * 6;
    f32 dx0 = x - e[0];
    f32 dz0 = z - e[2];
    f32 dx1 = x - e[3];
    f32 dz1 = z - e[5];
    f32 a = dx0 * e[12] + dz0 * e[14];
    f32 b = dx1 * e[15] + dz1 * e[17];

    return a / (a + b);
}

/* The point at t:u between camera c's points pair (out).
   Both games. */
void RoomCam_BlendPoint(u8 pair, f32 *out, f32 t, RoomCam *c, f32 u) {
    f32 sum = t + u;

    out[0] = (u * c->pts[pair][0][0] + t * c->pts[pair][1][0]) / sum;
    out[1] = (u * c->pts[pair][0][1] + t * c->pts[pair][1][1]) / sum;
    out[2] = (u * c->pts[pair][0][2] + t * c->pts[pair][1][2]) / sum;
}

/* Sets the camera for room camera c (types 2-9): its eye along its first pair of points (or
   fixed), its roll and field of view blended the same way, and what it looks at by its type.
   Both games. */
void RoomCam_SetRail(RoomCam *c) {
    DrawObjFull *p = &gPlayers[gRoomCameras.unk24];
    f32 v[3];
    f32 a;
    f32 b;
    f32 a2;
    f32 b2;

    Camera_SetDefaults();
    gRoomCameras.unk10 = RoomCam_PlayerRatio(c, 0);
    if (c->type == 6 || c->type == 7) {
        gRoomCameras.unk14 = RoomCam_PlayerRatio(c, 1);
    }
    if (gRoomCameras.unk18 != c) {
        gRoomCameras.unk18 = c;
        gRoomCameras.unk8 = gRoomCameras.unk10;
        gRoomCameras.unkC = gRoomCameras.unk14;
    } else {
        gRoomCameras.unk8 += (gRoomCameras.unk10 - gRoomCameras.unk8) / 6.0f;
        gRoomCameras.unkC += (gRoomCameras.unk14 - gRoomCameras.unkC) / 6.0f;
    }
    a = (f32)100000 * gRoomCameras.unk8;
    b = (f32)100000 - a;
    if (c->type == 6 || c->type == 7) {
        a2 = (f32)100000 * gRoomCameras.unkC;
        b2 = (f32)100000 - a2;
    }
    switch (c->type) {
    case 2:
    case 4:
    case 5:
    case 6:
    case 7:
    case 9:
        RoomCam_BlendPoint(1, v, a, c, b);
        gCamera.pos.x = c->unk1C[0] = v[0];
        gCamera.pos.y = c->unk1C[1] = v[1];
        gCamera.pos.z = c->unk1C[2] = v[2];
        if (c->unk4[2] != c->unk4[3]) {
            gCamera.roll = c->unk4[2] + (s32)(a * (c->unk4[3] - c->unk4[2]) / (f32)100000);
        } else {
            gCamera.roll = c->unk4[2];
        }
        if (c->unk14 != c->unk18) {
            gCamera.fov = (b * c->unk14 + a * c->unk18) / (a + b);
        } else {
            gCamera.fov = c->unk14;
        }
        break;
    case 3:
        gCamera.pos.x = c->pts[1][0][0];
        gCamera.pos.y = c->pts[1][0][1];
        gCamera.pos.z = c->pts[1][0][2];
        gCamera.roll = c->unk4[2];
        gCamera.fov = c->unk14;
        break;
    }
    switch (c->type) {
    case 2:
    case 3:
    case 4:
        RoomCam_BlendPoint(2, v, a, c, b);
        if (c->type == 4) {
            gCamera.target.x = p->pos[0];
            gCamera.target.z = p->pos[2];
        } else {
            gCamera.target.x = v[0];
            gCamera.target.z = v[2];
        }
        gCamera.target.y = v[1];
        break;
    case 9:
        gCamera.target.x = p->pos[0];
        gCamera.target.z = p->pos[2];
        gCamera.target.y = 100.0f + p->pos[1];
        break;
    case 6:
    case 7:
        RoomCam_BlendPoint(2, v, a2, c, b2);
        gCamera.target.x = v[0];
        gCamera.target.y = v[1];
        gCamera.target.z = v[2];
        if (c->type == 7) {
            c->unk1C[0] += v[0] - c->pts[2][0][0];
            c->unk1C[1] += v[1] - c->pts[2][0][1];
            c->unk1C[2] += v[2] - c->pts[2][0][2];
            gCamera.pos.x = c->unk1C[0];
            gCamera.pos.y = c->unk1C[1];
            gCamera.pos.z = c->unk1C[2];
        }
        break;
    case 5:
        gCamera.target.x = c->pts[2][0][0];
        gCamera.target.y = c->pts[2][0][1];
        gCamera.target.z = c->pts[2][0][2];
        break;
    }
}

/* Camera c's path (cameras chained by next) n steps on.
   Both games. */
RoomCam *RoomCam_PathStep(RoomCam *c, u8 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        c = &gRoomCameras.cams[c->next];
    }
    return c;
}

/* Sets the camera for a path camera c (type 8): our player's place along the path (eased by a sixth a
   frame while the path stays the same) picks the camera along it and how far between its ends; the eye
   and what it looks at follow curves through the second and third pairs of points, with the roll and
   field of view blended as RoomCam_SetRail does.
   Both games. */
void RoomCam_SetPath(RoomCam *c) {
    f32 out[3];
    f32 p[3][3];
    f32 a;
    f32 b;
    f32 t;

    Camera_SetDefaults();
    gRoomCameras.unk10 = c->pathPos + RoomCam_PlayerRatio(c, 0);
    if (gRoomCameras.unk18 == c->head) {
        gRoomCameras.unk8 += (gRoomCameras.unk10 - gRoomCameras.unk8) / 6.0f;
        c = RoomCam_PathStep(gRoomCameras.unk18, gRoomCameras.unk8);
    } else {
        gRoomCameras.unk18 = c->head;
        gRoomCameras.unk8 = gRoomCameras.unk10;
    }
    a = (f32)100000 * flFraction(gRoomCameras.unk8);
    t = a / (f32)100000;
    b = (f32)100000 - a;
    p[0][0] = c->pts[1][0][0];
    p[0][1] = c->pts[1][0][1];
    p[0][2] = c->pts[1][0][2];
    p[1][0] = c->unk168[0];
    p[1][1] = c->unk168[1];
    p[1][2] = c->unk168[2];
    p[2][0] = c->pts[1][1][0];
    p[2][1] = c->pts[1][1][1];
    p[2][2] = c->pts[1][1][2];
    bezier_point_xyz((Vec3 *)p[0], p[1], (Vec3 *)p[2], (Vec3 *)out, t);
    gCamera.pos.x = c->unk1C[0] = out[0];
    gCamera.pos.y = c->unk1C[1] = out[1];
    gCamera.pos.z = c->unk1C[2] = out[2];
    if (c->unk4[2] != c->unk4[3]) {
        gCamera.roll = c->unk4[2] + (s32)(a * (c->unk4[3] - c->unk4[2]) / (f32)100000);
    } else {
        gCamera.roll = c->unk4[2];
    }
    if (c->unk14 != c->unk18) {
        gCamera.fov = (b * c->unk14 + a * c->unk18) / (a + b);
    } else {
        gCamera.fov = c->unk14;
    }
    p[0][0] = c->pts[2][0][0];
    p[0][1] = c->pts[2][0][1];
    p[0][2] = c->pts[2][0][2];
    p[1][0] = c->unk174[0];
    p[1][1] = c->unk174[1];
    p[1][2] = c->unk174[2];
    p[2][0] = c->pts[2][1][0];
    p[2][1] = c->pts[2][1][1];
    p[2][2] = c->pts[2][1][2];
    bezier_point_xyz((Vec3 *)p[0], p[1], (Vec3 *)p[2], (Vec3 *)out, t);
    gCamera.target.x = out[0];
    gCamera.target.z = out[2];
    gCamera.target.y = out[1];
}

/* Once a frame: picks the camera (the one held by unk6, else the highest-priority one whose
/* Each frame of a message: the camera between its keys.
   Both games. */
void MsgCam_UpdateKeys(void) {
    ViewCam c;
    CamKey *e;
    f32 t;
    s32 d;

    if (D_0023BD48 == NULL || D_0023BD4C == NULL) {
        return;
    }
    c = *(ViewCam *)&gViewMatrix;
    e = D_0023BD48;
    if (e[1].time == 0xFFFF) {
        c.v.cam.pos = e->pos;
        c.v.cam.fov = e->fov;
        c.v.cam.roll = e->roll;
    } else {
        d = e[1].time - e->time;
        t = d == 0 ? 1.0f : (f32)(gMsgWork.frames - e->time) / (f32)d;
        bezier_point_xyz(&e->pos, e->tan, &e[1].pos, &c.v.cam.pos, t);
        if (e->roll != e[1].roll) {
            if (e->rollEase != 0.0f) {
                c.v.cam.roll = (s32)Math_EaseBetween(e->roll, e[1].roll, t, e->rollEase) & 0xFFFF;
            } else {
                c.v.cam.roll = e->roll + (s32)(t * (e[1].roll - e->roll));
            }
        } else {
            c.v.cam.roll = e->roll;
        }
        if (e->fov != e[1].fov) {
            if (e->fovEase != 0.0f) {
                c.v.cam.fov = Math_EaseBetween(e->fov, e[1].fov, t, e->fovEase);
            } else {
                c.v.cam.fov = e->fov + t * (e[1].fov - e->fov);
            }
        } else {
            c.v.cam.fov = e->fov;
        }
    }
    e = D_0023BD4C;
    if (e[1].time == 0xFFFF) {
        c.v.cam.target = e->pos;
    } else {
        d = e[1].time - e->time;
        t = d == 0 ? 1.0f : (f32)(gMsgWork.frames - e->time) / (f32)d;
        bezier_point_xyz(&e->pos, e->tan, &e[1].pos, &c.v.cam.target, t);
    }
    if (disabled_feature_query_zero(0x2B) == 0) {
        *(ViewCam *)&gViewMatrix = c;
        Camera_SendToRenderer();
    }
}

/* Each frame of a message: the cut's channels at their time, then the camera from them.
   Both games. */
void MsgCam_UpdateCut(void) {
    CutKey *k;
    f32 step;
    s32 i;

    if (D_0035FF60.on == 0) {
        return;
    }
    if (gOptions.halfRate != 0) {
        step = 1.0f;
    } else {
        step = 0.5f;
    }
    if (D_0035FF60.time <= D_0035FF60.end) {
        for (i = 0; i < 12; i++) {
            k = D_0035FF60.keys[i];
            if (k == NULL) {
                continue;
            }
            if (i == 8) {
                D_0035FF60.val[i] = k->val;
            } else {
                D_0035FF60.val[i] = plFCVFcurveInterpolateHermite(D_0035FF60.time, k[0].val, k[0].time, k[0].out,
                                                                  k[1].val, k[1].time, k[1].in);
            }
            if (!(D_0035FF60.time + step < k[1].time)) {
                D_0035FF60.keys[i]++;
            }
        }
        D_0035FF60.time += step;
    }
    if (disabled_feature_query_zero(0x2B) == 0) {
        gCamera.pos.x = D_0035FF60.val[1];
        gCamera.pos.y = D_0035FF60.val[2];
        gCamera.pos.z = D_0035FF60.val[3];
        gCamera.target.x = D_0035FF60.val[5];
        gCamera.target.y = D_0035FF60.val[6];
        gCamera.target.z = D_0035FF60.val[7];
        gCamera.roll = (u32)(65536.0f * D_0035FF60.val[0] / kTwoPi + 0.5f) & 0xFFFF;
        gCamera.fov = func_00590AE0(D_0035FF60.val[4]) / D_00239EAC;
        Camera_SendToRenderer();
    }
}
