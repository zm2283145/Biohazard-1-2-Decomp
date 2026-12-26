/* BOTH GAMES | game > not sorted yet > not_sorted_yet_27.c */
/* GAME.BIN: File 1's seven copies of one function: each runs Effect_ReleaseParts
   (effects.c)
   and then Effect_Free (pools.c) on the object given, the shape of a matched decomp.me scratch
   (decomp.me/scratch/27Fn0). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "scene.h"
#include "thing.h"
#include "effect.h"
#include "vu0.h"

typedef struct Obj250L Obj250L;
#include "effect.h"
#include "effect.h"

void Effect_ReleaseParts(Obj250L *p);
s32 Effect_Free(Obj250L *p);

typedef struct {
    u8 pad0[1];
    u8 visible;         /* 0x001 */
    u8 pad2[2];
    u8 kind;            /* 0x004 */
    u8 variant;         /* 0x005 */
    u8 pad6[2];
    u8 state;           /* 0x008 */
    u8 flag9;           /* 0x009 */
    u8 padA[2];
    s16 timer;          /* 0x00C */
    u8 padE[0x32 - 0xE];
    u8 mode;            /* 0x032 */
    u8 pad33[0x38 - 0x33];
    Vec3 pos;           /* 0x038 */
    Vec3 base;          /* 0x044 */
    u8 pad50[0x90 - 0x50];
    s16 rot[3];         /* 0x090 */
    u8 pad96[2];
    s16 rotVel[3];      /* 0x098 */
    u8 pad9E[0xC0 - 0x9E];
    f32 vel[3];         /* 0x0C0 */
    f32 acc[3];         /* 0x0CC */
    f32 off[3];         /* 0x0D8 */
    u8 padE4[0xF0 - 0xE4];
    f32 fade;           /* 0x0F0 */
    u8 padF4[0x214 - 0xF4];
    f32 opacity;        /* 0x214 */
    u8 pad218[0x234 - 0x218];
    s32 spin;           /* 0x234 */
} SpinFx;

void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void build_render_work_matrix_from_short_angles_and_position_candidate(SpinFx *e);
u16 random_number(s32 n);

#ifdef VERSION_F1
/* Moves a spinning particle: its rotation, its offset (turned by the spin angle) around the base position, the offset's
   speed and its acceleration; once its delay has run out it fades out and ends.
   File 1 only. */
void Effect_UpdateSpinParticle(SpinFx *e) {
    f32 m[16];
    f32 rotated[3];
    s32 left;

    e->rot[0] += e->rotVel[0];
    e->rot[1] += e->rotVel[1];
    e->rot[2] += e->rotVel[2];
    flmatInit(m);
    func_00340310(0, e->spin, 0, m);
    flvecApplyMat33(rotated, e->off, m);
    e->pos.x = e->base.x + rotated[0];
    e->pos.y = e->base.y + rotated[1];
    e->pos.z = e->base.z + rotated[2];
    e->off[0] += e->vel[0];
    e->off[1] += e->vel[1];
    e->off[2] += e->vel[2];
    e->vel[0] += e->acc[0];
    e->vel[1] += e->acc[1];
    e->vel[2] += e->acc[2];
    build_render_work_matrix_from_short_angles_and_position_candidate(e);
    left = e->timer - 1;
    e->timer = left;
    if ((s16)left < 0) {
        e->opacity -= e->fade;
        if (e->opacity < 0.0f) {
            e->opacity = 0.0f;
            e->state = 2;
            e->visible = 0;
        }
    }
}
#endif

/* Releases an effect's matrix records and returns its slot to the pool.
   File 1 only. */
// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
#ifdef VERSION_F1
/* Releases an effect's matrix records and returns its slot to the pool. One of four identical copies that different
   effect tables point at.
   File 1 only. */
void Effect_FreePartsAndSlotB(Obj250L *p) {
    Effect_ReleaseParts(p);
    Effect_Free(p);
}
#endif

/* Releases an effect's matrix records and returns its slot to the pool.
   File 1 only. */
// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
#ifdef VERSION_F1
/* Releases an effect's matrix records and returns its slot to the pool. One of four identical copies that different
   effect tables point at.
   File 1 only. */
void Effect_FreePartsAndSlotA(Obj250L *p) {
    Effect_ReleaseParts(p);
    Effect_Free(p);
}
#endif

/* Releases an effect's matrix records and returns its slot to the pool.
   File 1 only. */
// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
#ifdef VERSION_F1
/* Releases an effect's matrix records and returns its slot to the pool. One of four identical copies that different
   effect tables point at.
   File 1 only. */
void Effect_FreePartsAndSlotC(Obj250L *p) {
    Effect_ReleaseParts(p);
    Effect_Free(p);
}
#endif

/* Releases an effect's matrix records and returns its slot to the pool.
   File 1 only. */
// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
#ifdef VERSION_F1
/* Releases an effect's matrix records and returns its slot to the pool. One of four identical copies that different
   effect tables point at.
   File 1 only. */
void Effect_FreePartsAndSlotD(Obj250L *p) {
    Effect_ReleaseParts(p);
    Effect_Free(p);
}
#endif

#include "game.h"
#include "item.h"
typedef struct {
    s16 yaw[4];
} YawQuad;
typedef struct {
    u8 flag[4];
} FlagQuad;
typedef struct {
    Vec3 v[4];
} PosTab4;
typedef struct {
    Vec3 v[2];
} PosTab2;

extern PosTab2 D_006D5330;
extern PosTab4 D_006D5350;
extern YawQuad D_0023A7A8;
extern FlagQuad D_0023A7B0;

void Job_Clear(void *j);
void create_pose_shot(s32 a, f32 *m, Vec3 *pos, s32 b);
void Effect_SpawnThreeAtSpot(Vec3 *pos, s32 yaw, s32 arg);

#ifdef VERSION_F1
/* Places the job's first pose shot and its four optional effects from fixed tables (0xFF means none), then ends the
   job.
   File 1 only. */
void Job_SpawnShotAndEffectsFromTables(s32 *j) {
    FlagQuad flag;
    YawQuad yaw;
    f32 m[16];
    PosTab2 b;
    PosTab4 a;
    s32 i;

    b = D_006D5330;
    a = D_006D5350;
    yaw = D_0023A7A8;
    flag = D_0023A7B0;

    if (j[0x60 / 4] != 0xFF) {
        flmatInit(m);
        create_pose_shot(0, m, &b.v[j[0x60 / 4]], 1);
    }
    for (i = 1; i < 5; i++) {
        s32 n = j[0x60 / 4 + i];
        if (n != 0xFF) {
            Effect_SpawnThreeAtSpot(&a.v[n], yaw.yaw[n], flag.flag[n]);
        }
    }
    Job_Clear(j);
}
#endif

extern u8 gGamePlayerNo[];
extern DrawObjFull gPlayers[];
void Actor_QueueReaction(void *o, u8 code);

extern u8 *D_006D4F00[];
extern s8 D_0023A790[8];
u16 random_number(s32 n);
Obj250L *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
void func_00542D00(void);

#ifdef VERSION_F1
/* Starts a particle on a character: its colour is picked at random from a table by kind (flag 0x80 adds 5), its
   height is 5 above the character's, and its delay comes from a table plus a random amount. Returns the effect, or
   NULL when none is free.
   File 1 only. */
Obj250L *Effect_SpawnRandomColourParticle(DrawObjFull *parent, s32 kind, u8 flags) {
    f32 ofs[3] = {0.0f, 0.0f, 0.0f};
    Obj250L *fx;
    u8 colour;
    s32 i = kind & 0xFF;

    colour = D_006D4F00[i][random_number(1) & 0xF];
    if (flags & 0x80) {
        colour += 5;
    }
    fx = Effect_Spawn(NULL, ofs, 0, 0xB9, 0, 0x1A193, func_00542D00);
    if (fx != NULL) {
        fx->kind = 0xB;
        fx->unk4 = 0x80;
        fx->unk5 = kind;
        fx->visible = 0;
        fx->unkE8 = 5.0f + parent->pos[1];
        fx->unk32[0] = colour;
        fx->timer0 = D_0023A790[i] + (random_number(1) & 0xF);
        fx->target = parent;
        fx->owner = parent;
        fx->unk9C = random_number(1);
    }
    return fx;
}
#endif
Obj250L *Effect_AllocForId();
void Effect_SelectVariant(Obj250L *p, u16 id, s16 variant);
void Effect_FindDefinition(Obj250L *p, void **out, u16 n);
void Effect_InitParts();

extern u8 D_006D5B20[];
extern u8 D_006D5A98[];
extern f32 D_006D5AB0[][3];
extern u8 D_363950[];
extern u8 D_341EB0[];
void Effect_UpdateLocalFlight(void *arg);
void func_003404F0(f32 *out, f32 *a, f32 *b);
s16 Effect_FindModelIndex(s16 id);
s32 calculate_turn16_xz_bearing_transformed(f32 *m);

/* Makes a type 7 flying effect at the position of a matrix, turned to face its bearing.
   File 1 only. */
void Effect_StartLocalFlight(void *owner, f32 *m, s32 style);
#ifdef VERSION_F1
/* Starts a flying effect (kind 7) for an owner from a table by style, at the matrix's position and turned to face
   where the matrix faces; does nothing when the style has no entry.
   File 1 only. */
void Effect_StartLocalFlight(void *owner, f32 *m, s32 style) {
    f32 pos[3];
    f32 rot[3];
    Obj250L *p;
    u8 idx = D_006D5B20[style];
    u8 *res;
    s32 i;

    if (idx != 0xFF) {
        i = idx & 0xFF;
        res = &D_006D5A98[i];
        if ((p = Effect_AllocForId(*res)) != NULL) {
            p->active = 1;
            p->unk2 = 6;
            p->timer0 = 0;
            p->timer1 = 0;
            p->timer2 = 0;
            p->unk30 = 0;
            p->id = *res;
            p->unk23A = Effect_FindModelIndex(p->id);
            p->unk1F4 = D_363950;
            p->kind = 7;
            p->update = (void *)Effect_UpdateLocalFlight;
            p->unk4 = idx;
            p->draw = D_341EB0;
            p->target = owner;
            flmatInit((f32 *)&p->mtxCopy);
            flmatGetTrans(pos, m);
            flvecApplyMat33(rot, D_006D5AB0[i], m);
            func_003404F0(pos, pos, rot);
            Mtx_RotAngles(0, 0x10000 - calculate_turn16_xz_bearing_transformed(m), 0, (f32 *)&p->mtxCopy);
            flmatSetTrans((f32 *)&p->mtxCopy, pos[0], pos[1], pos[2]);
            p->mtx = &p->mtxCopy;
            p->flags = 0x8193;
            p->unk5 = 0;
        }
    }
}
#endif

#ifdef VERSION_F1
/* Work record of a kind-7 local flying effect (Effect_StartLocalFlight / Effect_UpdateLocalFlight). */
typedef struct {
    u8 active;
    u8 visible;
    u8 unk2;
    u8 kind;
    u8 unk4;
    u8 unk5;
    u8 unk6[2];
    u8 state;           /* 0x008 */
    u8 pad9[3];
    s16 timer0;         /* 0x00C */
    s16 timer1;         /* 0x00E */
    u8 pad10[0x24 - 0x10];
    DrawObjFull *target;/* 0x024 */
    u8 pad28[0x33 - 0x28];
    u8 unk33;           /* 0x033 */
    u8 pad34[4];
    f32 pos[3];         /* 0x038 */
    f32 prevPos[3];     /* 0x044 */
    Mat44 mtxCopy;      /* 0x050 */
    s16 rot[3];         /* 0x090 */
    u8 pad96[0xB4 - 0x96];
    f32 scale[3];       /* 0x0B4 */
    f32 vel[3];         /* 0x0C0 */
    f32 acc[3];         /* 0x0CC */
    Vec3 off;           /* 0x0D8 */
    u8 padE4[0x1F4 - 0xE4];
    u8 *unk1F4;         /* 0x1F4 */
    s32 unk1F8;         /* 0x1F8 */
    u8 pad1FC[8];
    u16 id;             /* 0x204 */
    u8 pad206[2];
    f32 rgba[4];        /* 0x208 */
} FlightFx7;

s32 Grid_ShortenSegment(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
s32 Grid_FirstTriangleHit(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 a, s32 b, u8 *kind);
f32 func_003400C0(s16 angle);
void attenuate_spatial_sound_and_request(s32 a, s32 b, s32 c, f32 *pos, s32 e, s32 f, s32 g);
void request_class1_actor_sound_bank13(DrawObjFull *o, s32 se);

#pragma push
#pragma optimization_level 4
#pragma optimize_for_size on
/* Steps a kind-7 flying effect started by Effect_StartLocalFlight: integrates its local offset and velocity, tests
   wall and floor segment hits to bounce or settle, plays throttled impact sounds on its owner, and frees it once its
   timer expires.
   match: level 4 size optimization shares the translation vector's y and z addresses across both segment tests, and
   the f32 casts preserve the offset additions' load order.
   File 1 only. */
void Effect_UpdateLocalFlight(void *arg) {
    FlightFx7 *p = (FlightFx7 *)arg;
    u8 triKind;
    s32 wallKind;
    Vec3 trans;
    f32 wallNormal[3];
    f32 to1[3];
    f32 from1[3];
    f32 triNormal[3];
    Vec3 to2;
    f32 from2[3];
    s32 hit;
    DrawObjFull *target;

    switch (p->state) {
    case 0:
        p->state++;
        p->visible = 1;
        p->unk1F8 = *(s32 *)(p->unk1F4 + 0x18);
        p->timer0 = 0x2D;
        p->timer1 = 0;
        p->unk33 = 0;
        p->pos[0] = D_006D5AB0[p->unk4][0];
        p->pos[1] = D_006D5AB0[p->unk4][1];
        p->pos[2] = D_006D5AB0[p->unk4][2];
        p->prevPos[0] = p->prevPos[1] = p->prevPos[2] = 0.0f;
        p->off.x = p->off.y = p->off.z = 0.0f;
        p->scale[0] = p->scale[1] = p->scale[2] = 1.0f;
        p->rot[0] = p->rot[1] = p->rot[2] = 0;
        p->rgba[0] = p->rgba[1] = p->rgba[2] = 1.0f;
        p->rgba[3] = 1.0f;
        p->vel[0] = 2.0f;
        p->acc[0] = 0.0f;
        p->vel[1] = 3.0f;
        p->acc[1] = -0.5f;
        p->vel[2] = 0.0f;
        p->acc[2] = 0.0f;
        if (p->id == 0x14) {
            p->vel[0] *= 3.0f;
        }
        if (p->id == 0x16) {
            p->vel[0] *= 2.0f;
        }
        /* fall through */
    case 1:
        if (--p->timer0 < 0) {
            p->state++;
            break;
        }
        if (p->timer1 != 0) {
            p->timer1--;
            if (p->timer1 < 0) {
                p->timer1 = 0;
            }
        }
        p->off.x = (f32)(p->off.x + p->vel[0]);
        p->vel[0] += p->acc[0];
        p->off.y = (f32)(p->off.y + p->vel[1]);
        p->vel[1] += p->acc[1];
        *(Vec3 *)p->prevPos = *(Vec3 *)p->pos;
        flvecApplyMat33(p->pos, &p->off.x, (f32 *)&p->mtxCopy);
        p->rot[0] += 0x2000;
        hit = 0;
        flmatGetTrans(&trans.x, (f32 *)&p->mtxCopy);
        to1[0] = p->pos[0] + trans.x;
        to1[1] = p->pos[1] + trans.y;
        to1[2] = p->pos[2] + trans.z;
        from1[0] = p->prevPos[0] + trans.x;
        from1[1] = p->prevPos[1] + trans.y;
        from1[2] = p->prevPos[2] + trans.z;
        if (Grid_ShortenSegment(from1, to1, &trans.x, wallNormal, 0x2FFFF, 0, &wallKind) != 0) {
            hit = 1;
            p->pos[0] = trans.x - p->pos[0];
            p->pos[1] = trans.y - p->pos[1];
            p->pos[2] = trans.z - p->pos[2];
            p->vel[0] = -p->vel[0];
        }
        flmatGetTrans(&trans.x, (f32 *)&p->mtxCopy);
        to2.x = p->pos[0] + trans.x;
        to2.y = p->pos[1] + trans.y;
        to2.z = p->pos[2] + trans.z;
        from2[0] = p->prevPos[0] + trans.x;
        from2[1] = p->prevPos[1] + trans.y;
        from2[2] = p->prevPos[2] + trans.z;
        if (Grid_FirstTriangleHit(from2, &to2.x, &trans.x, triNormal, 0, 0, &triKind) != 0) {
            if (triKind != 0x81) {
                p->pos[0] += to2.x - trans.x;
                p->pos[1] += to2.y - trans.y;
                p->pos[2] += to2.z - trans.z;
                p->vel[0] = func_003400C0((s16)random_number(1));
                p->acc[0] = 0.0f;
                p->vel[1] = 3.0f;
                p->acc[1] = -0.5f;
                hit = 1;
            } else {
                p->unk33 = 1;
            }
        }
        if (hit != 0 && p->timer1 == 0) {
            p->timer1 = 4;
            target = p->target;
            if (p->unk33 == 0) {
                if (target->type == 0) {
                    attenuate_spatial_sound_and_request(target->kind + 8, 4, target->kind, &trans.x, 1, 0, 0);
                } else {
                    request_class1_actor_sound_bank13(target, 7);
                }
            }
        }
        break;
    case 2:
        Effect_Free((Obj250L *)p);
        break;
    }
}
#pragma pop
#endif

/* The choice menu's work block: step (0x04), cursor (0x0C), the three confirmation flags (0x60, 0x6C, 0x70), notification id (0x64) and message base (0x68). */
typedef struct {
    u8 pad0[4];
    s8 step;            /* 0x04 */
    u8 pad5[7];
    s16 cursor;         /* 0x0C */
    u8 padE[0x60 - 0xE];
    u32 flagA;          /* 0x60 */
    s32 notice;         /* 0x64 */
    s32 msg;            /* 0x68 */
    u32 flagB;          /* 0x6C */
    u32 flagC;          /* 0x70 */
} ChoiceWork;

extern Vec3 D_006D5380;
extern s32 gMenuPad[];
extern s32 D_0048C020[];
extern u8 D_0048C019[];
extern u32 gGlobalFlags[];
extern u32 gEventFlags[];
extern u8 gRoomCamerasCurrent[];
extern s16 D_003AEF56[];
extern u8 D_3AEF84[];
extern u8 D_4778A4[];
s32 test_selected_player_BA0_mask20000(Vec3 *p);
void play_bank_sound_default(s32 id, s32 bank);
void EvFlag_PutAsOurs(s32 id, s32 on);
void patch_selected_color_markup(s32 msg, s16 cursor, s32 a);
void display_indexed_task_message_without_extra_parameter_candidate(s32 msg, u16 color);
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 n, u16 v);
void TimedText_ShowMode0(s32 a, s32 d);
void request_bank2_sound_remapped(Vec3 *pos, s32 a);

/* Three-choice menu tick: step 0 opens it, step 1 moves the cursor and confirms or cancels, step 2 picks the reply by the choice and the flags set, then step 3 closes it. */
void Job_AskThreeChoicesThenReply(ChoiceWork *w);
extern u32 D_48AC10[];
#ifdef NON_MATCHING   /* 4 extra words: delay slot copies left on the fall-through, and the work pointer is in s1, not s3 */

#ifdef VERSION_F1
/* A job that asks a three-answer question. The reply message depends on three event flags (reply 3 also plays a
   sound and sets a flag); the third answer, or the cancel button, ends it. When it ends it lets the room camera go
   and the player stand.
   File 1 only. */
void Job_AskThreeChoicesThenReply(ChoiceWork *w) {
    s32 reply;
    u32 c;
    Vec3 pos;
    u32 a;
    u32 b;

    pos = D_006D5380;
    if (test_selected_player_BA0_mask20000(&D_006D5380) != 0) {
        w->step = 3;
    } else {
        D_0048C019[0] = 3;
    }
    switch (w->step) {
    case 0:
        w->step++;
        Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 5);
        D_4778A4[gGamePlayerNo[0] * 0x10E0] = 2;
        publish_selected_notification_ID_duration_and_active_record_candidate(w->notice, 0xFFFF);
        w->cursor = 2;
        patch_selected_color_markup(w->msg, w->cursor, 3);
        display_indexed_task_message_without_extra_parameter_candidate(w->msg, 1);
        return;
    case 1:
        if (gMenuPad[0] & 0xC) {
            play_bank_sound_default(0xB, 0);
            if (gMenuPad[0] & 4) {
                w->cursor = w->cursor == 0 ? 2 : w->cursor - 1;
            } else {
                w->cursor = w->cursor == 2 ? 0 : w->cursor + 1;
            }
        } else if (D_0048C020[0] & 0x20) {
            play_bank_sound_default(0xC, 0);
            if (w->cursor == 2) {
                w->step = 3;
            } else {
                w->step = 2;
            }
        } else if (D_0048C020[0] & 0x10) {
            w->step = 3;
        }
        patch_selected_color_markup(w->msg, w->cursor, 3);
        display_indexed_task_message_without_extra_parameter_candidate(w->msg, 1);
        return;
    case 2:
        reply = 0;
        a = gGlobalFlags[w->flagA >> 5] & (1 << (w->flagA & 0x1F));
        b = D_48AC10[w->flagB >> 5] & (1 << (w->flagB & 0x1F));
        c = D_48AC10[(w->flagB + 1) >> 5] & (1 << ((w->flagB + 1) & 0x1F));
        if (w->cursor == 0) {
            if (a == 0) {
                if (c == 0) {
                    if (b == 0) {
                        reply = 3;
                        request_bank2_sound_remapped(&pos, 0x7D);
                    } else {
                        EvFlag_PutAsOurs(w->flagA, 1);
                    }
                } else {
                    reply = 2;
                }
            } else {
                reply = 1;
            }
        }
        if (w->cursor == 1) {
            if (a == 0) {
                reply = 2;
                if (c == 0) {
                    reply = 3;
                    request_bank2_sound_remapped(&pos, 0x7D);
                }
            } else {
                reply = 1;
                if ((gEventFlags[w->flagC >> 5] & (1 << (w->flagC & 0x1F))) == 0) {
                    reply = 2;
                    if (c == 0) {
                        reply = 3;
                        request_bank2_sound_remapped(&pos, 0x7D);
                        EvFlag_PutAsOurs(w->flagC, 1);
                    }
                }
            }
        }
        if (reply != 0) {
            TimedText_ShowMode0((w->msg + reply) & 0xFFFF, 0x3C);
        }
    case 3:
        if (w->notice != 0xFF) {
            if (gRoomCamerasCurrent[0] == w->notice) {
                D_003AEF56[0] = 0;
                D_3AEF84[gRoomCamerasCurrent[0] * 0x198] = 0;
            }
        }
        Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 0);
        Job_Clear(w);
        return;
    }
}
#endif
#endif
typedef struct {
    u8 *obj;
    u8 pad[0x3C - 4];
} ItemObjRef;

extern ItemObjRef D_003967EC[];
extern u8 gWeapons[][0x44];
extern f32 D_00239E94;
extern f32 D_00239DD8;   /* File 2's copy of D_00239E94 */
extern f32 D_00239CDC;

#ifdef VERSION_F2   /* File 2 also returns the item */
#define MUZZLE_RESULT u8 *
#else
#define MUZZLE_RESULT void
#endif

/* Places an effect at its weapon's muzzle: the offset and matrix follow the weapon the holder has in hand.
   Both games; File 2 gives up with no item in hand and returns the item.
   Both games. */
MUZZLE_RESULT Effect_PlaceAtWeaponMuzzle(Obj250L *p) {
    u8 *holder = p->target;
    u8 *item = D_003967EC[holder[VER(0xC7C, 0xC8C)]].obj;
    Vec3 pos;
    f32 m[16];

#ifdef VERSION_F2
    if (item == NULL) {   /* File 2 gives up when the holder has no item in hand */
        goto done;
    }
#endif
    flvecApplyMat33((f32 *)&pos, (f32 *)(gWeapons[*(u16 *)(holder + VER(0xCA8, 0xCB8))] + 0x38), (f32 *)(item + 0x1C0));
    pos.x += *(f32 *)(item + 0x200);
    pos.y += *(f32 *)(item + 0x204);
    pos.z += *(f32 *)(item + 0x208);
    flmatInit(m);
    flmatRotY33(m, VER(D_00239E94, D_00239DD8));
    flmatRotX33(m, D_00239CDC);
    flmatMul33_2(m, (f32 *)(item + 0x1C0));
    flmatCopy((f32 *)&p->mtxCopy, m);
    *(Vec3 *)p->ofs = pos;
#ifdef VERSION_F2
done:
    return item;
#endif
}
#include "item.h"
#include "model.h"
#include "motionm.h"
extern u8 D_006D4D00[];           /* pairs: resource id, variant */
extern u8 gEffectMasks[];
extern u8 Effect_DrawQueuedPart[];
void Effect_RunOwnedBurst(Obj250L *p);
s32 Effect_SamplePartPose(Obj250L *e, void *part, s32 id);
void Effect_ReleaseParts(Obj250L *p);
void Effect_CreateOwnedByMode(void *owner, f32 *m, f32 *ofs, s32 mode, u32 sel);

/* An effect's parts: their ids, then the parts. */
typedef struct {
    s16 ids[16];
    void *parts[16];
} EffectPartSet;

/* The update of an effect made by Effect_CreateOwnedByMode. A leader (unk5 0) stays at its holder's weapon muzzle
   and every 5 frames makes a follower of the next of four variants there; it ends once its holder (target) is no
   longer in step 2/2 (latched in the byte at 0x1E0). A follower (unk5 1) only lives out timer1. Each frame the parts'
   poses are sampled and timer2 goes up by 2.
   File 1 only. */
#ifdef VERSION_F1
/* match: the declaration order (holder, parts, index) gives the original's registers. */
void Effect_RunOwnedBurst(Obj250L *p) {
    u8 *t = p->target;
    EffectPartSet *ps;
    s32 i;

    switch (p->act[0]) {
    case 0:
        p->act[0]++;
        p->visible = 1;
        p->unk1F8 = ((s32 *)p->unk1F4)[6];
        p->timer3 = 5;
        p->unk174[0x1E0 - 0x174] = 0;
    case 1:
        if (p->unk174[0x1E0 - 0x174] == 0) {
            if (t[8] != 2 || t[9] != 2) {
                p->unk174[0x1E0 - 0x174] = 1;
            }
        }
        switch (p->act[1]) {
        case 0:
            p->visible = 1;
            p->act[1]++;
            p->pos = *(Vec3 *)p->ofs;
        case 1:
            break;
        default:
            goto end;
        }
        if (p->unk5 == 0) {
            if (p->visible && --p->timer1 < 0) {
                p->visible = 0;
            }
            if (p->unk174[0x1E0 - 0x174] != 0) {
                p->act[0]++;
                p->act[1] = 0;
                p->visible = 0;
                return;
            }
            if (--p->timer3 <= 0) {
                p->timer3 = 5;
                p->timer0++;
                if (p->timer0 >= 4) {
                    p->timer0 = 0;
                }
                Effect_PlaceAtWeaponMuzzle(p);
                Effect_CreateOwnedByMode(t, (f32 *)p->mtx, p->ofs, p->unk4, p->timer0 | 0x80000000);
            }
        } else if (--p->timer1 < 0) {
            p->act[0]++;
            p->act[1] = 0;
            p->visible = 0;
            return;
        }
        ps = (EffectPartSet *)p->partIds;
        for (i = 0; i < p->nparts; i++) {
            p->unkF4[i] = Effect_SamplePartPose(p, ps->parts[i], ps->ids[i]);
        }
        p->timer2 += 2;
        break;
    case 2:
        Effect_ReleaseParts(p);
        Effect_Free(p);
        break;
    }
end:;
}
#endif


#ifdef VERSION_F1
/* Creates an effect owned by a character, picked from a table by its mode and variant, at an offset and optional
   matrix.
   File 1 only. */
void Effect_CreateOwnedByMode(void *owner, f32 *m, f32 *ofs, s32 mode, u32 sel) {
    Obj250L *p;
    s32 id;
    s32 k;
    u32 idx;
    void *second;
    void *first;
    void *def[2];

    idx = sel & 0x7FFFFFFF;
    k = (mode + idx) * 2;
    id = D_006D4D00[k];
    if ((p = Effect_AllocForId(id)) != NULL) {
        p->kind = 9;
        p->unk5 = (sel & 0x80000000) != 0;
        Effect_SelectVariant(p, id, D_006D4D00[k + 1]);
        Effect_FindDefinition(p, def, p->unk206);
        first = def[0];
        second = def[1];
        p->update = Effect_RunOwnedBurst;
        p->unk4 = mode;
        p->draw = Effect_DrawQueuedPart;
        p->timer0 = idx;
        p->ofs[0] = ofs[0];
        p->ofs[1] = ofs[1];
        p->ofs[2] = ofs[2];
        p->mtx = NULL;
        if (m != NULL) {
            flmatCopy((f32 *)&p->mtxCopy, m);
            p->mtx = &p->mtxCopy;
        }
        p->target = owner;
        p->flags = 0x1A193;
        Effect_InitParts(p, first, second, gEffectMasks[id]);
    }
}
#endif

/* One child task of the curve controller: the model slot it drives (0x06), its stage (0x08) and its delay (0x12). */
typedef struct {
    u8 pad0[6];
    s8 slot;            /* 0x06 */
    u8 pad7;
    s8 stage;           /* 0x08 */
    u8 pad9[9];
    s16 delay;          /* 0x12 */
} CurveChild;

/* The controller's work block: flag id, first slot id, render-mask index, cancel bit, children and counts. */
typedef struct {
    u8 pad0[4];
    s32 flagId;         /* 0x04 */
    s32 baseSlot;       /* 0x08 */
    s32 maskIndex;      /* 0x0C */
    u32 cancelBit;      /* 0x10 */
    CurveChild *child[2]; /* 0x14 */
    u8 count;           /* 0x1C */
    u8 done;            /* 0x1D */
} CurveState;

/* The controller: its step (0x04), a countdown (0x09) and the work block at 0x60. */
typedef struct {
    u8 pad0[3];
    s8 mode;            /* 0x03 */
    s8 step;            /* 0x04 */
    u8 pad5[4];
    s8 timer;           /* 0x09 */
    u8 padA[0x60 - 0xA];
    CurveState s;       /* 0x60 */
    u8 pad80[0x100 - 0x80];
    u8 player;          /* 0x100 */
} CurveCtl;

extern u8 gOptionsHalfRate[];
extern u32 D_48AC10[];
void task_slide_door_slot_in_two_moves();
void *create_callback_task(void *owner, void *fn);
s32 resolve_resource_byte_id_table32(u8 id);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void set_indexed_upper_scene_render_mask_bit_candidate(s32 index);
void clear_indexed_upper_scene_render_mask_bit_candidate(s32 index);

#ifdef VERSION_F1
/* A job that slides two room models (door slots) in two moves each: it starts one child task per model, waits for
   each move to end (with a render-mask bit set between the moves), waits a while (shorter with the half-rate
   option), then ends. It holds a player flag while it runs and stops everything when its cancel event flag is set.
   File 1 only. */
void Job_SlideTwoDoorSlots(CurveCtl *c) {
    s16 i;
    s16 delay;
    CurveChild *k;
    CurveState *s = &c->s;

    switch (c->step) {
    case 0:
        c->step = 1;
        s->count = 0;
        s->done = 0;
        delay = gOptionsHalfRate[0] != 0 ? 0x78 : 0xF0;
        for (i = 0; i < 2; i++) {
            if ((k = create_callback_task(c, task_slide_door_slot_in_two_moves)) != NULL) {
                k->slot = resolve_resource_byte_id_table32((s->baseSlot + i) & 0xFF);
                k->delay = delay;
                s->child[i] = k;
                s->count++;
            } else {
                s->child[i] = NULL;
            }
        }
        PlayerFlag_Put(s->flagId, 1, c->player);
        c->mode = 6;
        return;
    case 1:
        if (s->done == s->count) {
            c->step = 2;
            set_indexed_upper_scene_render_mask_bit_candidate(s->maskIndex);
            for (i = 0; i < 2; i++) {
                if (s->child[i] == NULL) {
                    s->done++;
                }
            }
        }
        break;
    case 2:
        if (s->done == s->count * 2) {
            c->step = 3;
            clear_indexed_upper_scene_render_mask_bit_candidate(s->maskIndex);
            for (i = 0; i < 2; i++) {
                if (s->child[i] == NULL) {
                    s->done++;
                }
            }
        }
        break;
    case 3:
        if (s->done >= s->count * 3) {
            c->step = 4;
            c->timer = gOptionsHalfRate[0] != 0 ? 0x258 : 0x4B0;
        }
        break;
    case 4:
        if (c->timer == 0) {
            c->step = 5;
        }
        c->timer--;
        break;
    case 5:
        PlayerFlag_Put(s->flagId, 0, c->player);
        Job_Clear(c);
        return;
    case 6:
        clear_indexed_upper_scene_render_mask_bit_candidate(s->maskIndex);
        PlayerFlag_Put(s->flagId, 0, c->player);
        Job_Clear(c);
        return;
    }
    if (D_48AC10[s->cancelBit >> 5] & (1 << (s->cancelBit & 0x1F))) {
        clear_indexed_upper_scene_render_mask_bit_candidate(s->maskIndex);
        PlayerFlag_Put(s->flagId, 0, c->player);
        for (i = 0; i < 2; i++) {
            if (s->child[i] != NULL) {
                s->child[i]->stage = 0x63;
                s->child[i] = NULL;
            }
        }
        Job_Clear(c);
    }
}
#endif

typedef struct {
    u16 room;           /* 0x00 */
    u16 proxyId;        /* 0x02: its kind-1 zone */
    u16 model;          /* 0x04: its first room model */
} RoomProxyEntry;

typedef struct {
    u8 pad0[0x38];
    Vec3 pos;           /* 0x38 */
    u8 pad44[0xABC - 0x44];
    Vec3 retPos;        /* 0xABC */
    s32 retYaw;         /* 0xAC8 */
    f32 retScale;       /* 0xACC */
    u8 padAD0[0xAEA - 0xAD0];
    s16 unkAEA;         /* 0xAEA */
    u8 padAEC[VER(0xBA0, 0xBA0) - VER(0xAEC, 0xAEC)];
    s32 flagsBA0;       /* 0xBA0 */
    s32 flagsBA4;       /* 0xBA4 */
    u8 padBA8[VER(0x10E0, 0x10E0) - VER(0xBA8, 0xBA8)];
} ProxyChar;

typedef struct {
    u8 pad0[0x5C];
    Vec3 pos;           /* 0x5C */
    s32 yaw;            /* 0x68 */
    u8 pad6C[4];
    s32 scale;          /* 0x70 */
} ProxyZone;

typedef struct {
    u8 pad0[4];
    s8 step;            /* 0x04 */
    u8 pad5[7];
    s16 index;          /* 0x0C */
} ProxyTick;

extern RoomProxyEntry D_006D5390[];
extern u16 gOptionsRoom[];
s32 Zone_Contains(void *zone, f32 *pos);
ProxyZone *find_linked_interaction_proxy_kind_one_by_id_candidate(u8 id);
void func_00829640(f32 *out, void *ch);
void set_actor_xyz_and_clear_delta(void *ch, f32 *pos);
#ifdef VERSION_F1
/* The lift menu job: the list of rooms it offers and the cursor. args[0] is the lift (the entry of D_006D5390 whose
   room models are dimmed), args[1] the event flag set when it leaves, args[2] the player flag set when it goes. */
typedef struct {
    u8 pad0[3];
    u8 unk3;            /* 0x03 */
    s8 step;            /* 0x04 */
    s8 next;            /* 0x05: the step that step 2 goes to */
    u8 pad6[6];
    s16 cursor;         /* 0x0C: the cursor, and the frames the first message has been up */
    s16 count;          /* 0x0E: how many rooms are offered (the cursor's last place is cancel) */
    u8 pad10[0x60 - 0x10];
    s32 args[3];        /* 0x60 */
    u8 pad6C[0x74 - 0x6C];
    u8 rooms[6];        /* 0x74: the offered entries of D_006D5390 */
    u8 pad7A[0x100 - 0x7A];
    u8 player;          /* 0x100 */
} LiftMenuJob;

extern u8 D_0048C019[];
extern u8 D_23A7B8[6];               /* the notification of each lift */
extern u32 D_48AC10[];              /* the player flags */
extern u32 D_003063E8[];                /* the pad buttons held */
extern volatile u32 D_003063F8[];       /* the pad buttons that repeat (read again after each use) */
extern s16 D_003AEF56[];
extern char D_00709640[];           /* "<p1>" */
void close_status_menu(void);
void Actor_QueueReaction(void *o, u8 code);
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 n, u16 v);
void reset_all_128_model_slot_style_words_to_minus_one(void);
void set_remapped_model_slot_style_word(u8 slot, u32 word);
char *get_interaction_prompt_string(s32 id);
void create_text_message_unless_suppressed(s32 a, s32 b, s32 c, s32 d, s32 e, char *f);
void play_bank_sound_default(s32 id, s32 a);
int sprintf(char *, const char *, ...);
u32 strlen(const char *s);
void display_at_most_two_resource_pointer_lines_at_coordinates_candidate(char **lines, u16 color, u8 n, s32 x, s32 y);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(void *proxy);
void clear_actor_flag_200000_candidate(void *o);
void EvFlag_Set(u32 n);
void Job_Clear(void *j);

/* the first model is read through a cast: as a member it would fold into the address */
#define LIFT_MODEL(k) (*(u16 *)((u8 *)D_006D5390 + (k) * 6 + 4))
#define LIFT_FLAG(n) ((1 << ((n) & 0x1F)) & D_48AC10[(n) >> 5])
/* The lift menu: it takes our player into the lift's zone (reaction 41), dims the models of the rooms not unlocked
   (player flags 0x10 to 0x15), shows message 0xE until a button or 31 frames, then lets up and down pick one of the
   other unlocked rooms or cancel. Picking one sends the zone there (setting player flag args[2]); cancelling puts
   the player back at the zone's spot, sets event flag args[1] and ends when the player is done.
   File 1 only. */
void Job_RunLiftMenu(LiftMenuJob *j) {
    DrawObjFull *p = &gPlayers[gGamePlayerNo[0]];
    s32 i;
    s32 k;
    s32 n;
    s32 old;
    char *s;
    char *d;
    char *lines[1];
    char buf[0x5C];
    u8 *z;

    D_0048C019[0] = 7;
    switch (j->step) {
    case 0:
        for (i = 0; i < 6; i++) {
            if (gOptionsRoom[0] == D_006D5390[i].room) {
                break;
            }
        }
        close_status_menu();
        z = (u8 *)find_linked_interaction_proxy_kind_one_by_id_candidate(D_006D5390[i].proxyId);
        set_actor_xyz_and_clear_delta(p, (f32 *)(z + 0x4C));
        Actor_QueueReaction(p, 0x29);
        publish_selected_notification_ID_duration_and_active_record_candidate(D_23A7B8[j->args[0]], 0xFFFE);
        j->step = 1;
        j->next = 3;
        j->cursor = 0;
        j->count = 0;
        j->unk3 = 8;
        reset_all_128_model_slot_style_words_to_minus_one();
        for (i = 0; i < 6; i++) {
            if (LIFT_FLAG(i + 0x10)) {
                if (gOptionsRoom[0] != D_006D5390[i].room) {
                    j->rooms[j->count] = i;
                    j->count++;
                }
            } else {
                set_remapped_model_slot_style_word(i + LIFT_MODEL(j->args[0]), 0xFF808080);
            }
        }
    case 1:
        create_text_message_unless_suppressed(0, 0x50, 0x17C, 1, 0x18, get_interaction_prompt_string(0xE));
        j->cursor++;
        if (!(D_003063E8[0] & 0xF) || j->cursor > 30) {
            j->step = j->next = 3;
            j->cursor = 0;
        }
        break;
    case 3:
        create_text_message_unless_suppressed(0, 0x50, 0x17C, 1, 0x18, get_interaction_prompt_string(0xE));
        old = j->cursor;
        if (D_003063F8[0] & 4) {
            j->cursor = old - 1;
        }
        if (D_003063F8[0] & 8) {
            j->cursor++;
        }
        if (j->cursor != old) {
            play_bank_sound_default(0xB, 0);
        }
        j->cursor = j->cursor < 0 ? 0 : (j->cursor > j->count ? j->count : j->cursor);
        if (D_0048C020[0] & 0x20) {
            if (j->cursor == j->count) {
                j->step = j->next = 5;
            } else {
                j->step = j->next = 4;
            }
        } else if (D_0048C020[0] & 0x10) {
            j->step = j->next = 5;
        }
        d = buf;
        sprintf(d, D_00709640);
        strlen(d);
        for (i = 0; i < j->count + 1; i++) {
            if (i == j->count) {
                s = get_interaction_prompt_string(0x15);
            } else {
                s = get_interaction_prompt_string(j->rooms[i] + 0xF);
            }
            n = strlen(s);
            for (k = 0; k < n; k++) {
                *d++ = *s++;
                if (j->cursor == i && k == 2) {
                    d[-1] = '1';
                }
            }
        }
        *d = 0;
        lines[0] = buf;
        display_at_most_two_resource_pointer_lines_at_coordinates_candidate(lines, 1, 1, 0x50, 0x198);
        return;
    case 4:
        for (i = 0; i < 6; i++) {
            if (gOptionsRoom[0] == D_006D5390[i].room) {
                break;
            }
        }
        z = (u8 *)find_linked_interaction_proxy_kind_one_by_id_candidate(D_006D5390[i].proxyId);
        *(s32 *)(z + 0x44) = D_006D5390[j->rooms[j->cursor]].room;
        *(s32 *)(z + 0x48) = D_006D5390[j->rooms[j->cursor]].proxyId;
        *(DrawObjFull **)(z + 0x34) = p;
        z[0x3E] = z[0x31];
        PlayerFlag_Put(j->args[2], 1, j->player);
        dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(z);
        request_bank2_sound_remapped(NULL, 0x87);
        j->step = j->next = 7;
        break;
    case 5:
        for (i = 0; i < 6; i++) {
            if (gOptionsRoom[0] == D_006D5390[i].room) {
                break;
            }
        }
        z = (u8 *)find_linked_interaction_proxy_kind_one_by_id_candidate(D_006D5390[i].proxyId);
        p->rot[1] = p->standHeading = *(s32 *)(z + 0x58);
        *(Vec3 *)p->standPos = *(Vec3 *)(z + 0x4C);
        p->walkOn = (f32)*(u32 *)(z + 0x70);
        p->unkAEA = 0;
        Actor_QueueReaction(p, 0x1D);
        clear_actor_flag_200000_candidate(p);
        D_003AEF56[0] = 0;
        EvFlag_Set(j->args[1]);
        j->step = j->next = 6;
        break;
    case 6:
        if (p->act[0] != 1 || p->act[1] != 0x61) {
            Job_Clear(j);
        }
        break;
    case 7:
        break;
    case 8:
        j->step = 2;
        j->unk3 = 8;
        break;
    case 2:
        j->step = j->next;
        if (j->next == 3) {
            publish_selected_notification_ID_duration_and_active_record_candidate(D_23A7B8[j->args[0]], 0xFFFE);
            reset_all_128_model_slot_style_words_to_minus_one();
            for (i = 0; i < 6; i++) {
                if (!LIFT_FLAG(i + 0x10)) {
                    set_remapped_model_slot_style_word(i + LIFT_MODEL(j->args[0]), 0xFF808080);
                }
            }
        }
        if (j->next != 6) {
            Actor_QueueReaction(p, 0x29);
        }
        break;
    }
}
#endif

/* Runs a room's transfer spot: records the return pose, then moves the player once they stand in the zone.
   File 1 only. */
void Job_ReturnPlayerFromZone(ProxyTick *w);
#ifdef VERSION_F1
/* A job for six rooms: it takes the room's kind-1 zone, remembers the zone's facing, position and scale as the
   character's return spot (reaction 29); once the character is inside the zone it puts it at the spot it finds and
   ends (reaction 39).
   File 1 only. */
void Job_ReturnPlayerFromZone(ProxyTick *w) {
    ProxyChar *ch = (ProxyChar *)&gPlayers[gGamePlayerNo[0]];
    s32 i;
    ProxyZone *z;
    f32 pos[3];

    if (ch->flagsBA0 & 0x20000) {
        w->step = 2;
    }
    ch->flagsBA4 |= 0x04000000;
    switch (w->step) {
    case 0:
        for (i = 0; i < 6; i++) {
            if (gOptionsRoom[0] == D_006D5390[i].room) {
                break;
            }
        }
        w->step = 1;
        w->index = i;
        z = find_linked_interaction_proxy_kind_one_by_id_candidate(D_006D5390[w->index].proxyId);
        ch->unkAEA = 60;
        ch->retYaw = z->yaw;
        ch->retPos = z->pos;
        ch->retScale = (f32)(u32)z->scale;
        ch->unkAEA = 0;
        Actor_QueueReaction(ch, 0x1D);
        break;
    case 1:
        if (Zone_Contains(find_linked_interaction_proxy_kind_one_by_id_candidate(D_006D5390[w->index].proxyId), &ch->pos.x) != 0) {
            func_00829640(pos, ch);
            Actor_QueueReaction(ch, 0x27);
            set_actor_xyz_and_clear_delta(ch, pos);
            w->step = 2;
    case 2:
            Job_Clear(w);
        }
        break;
    }
}
#endif

extern Vec3 D_006D7D98;
extern f32 D_00239CCC;
void func_00340310(s32 x, s32 y, s32 z, f32 *m);
void Effect_UpdateThenFadeOut(Obj250L *e);
Obj250L *Effect_SpawnStandard();
#ifdef VERSION_F1
/* Makes three effects at a spot: ids 60 and 61 at the spot turned by a yaw, and id 62 on the floor under a turned
   offset (it fades out); plays a sound when one is given.
   File 1 only. */
void Effect_SpawnThreeAtSpot(Vec3 *pos, s32 yaw, s32 arg) {
    Mat44 m;
    Vec3 ofs;
    u8 kind;
    Obj250L *fx;

    ofs = D_006D7D98;
    flmatInit((f32 *)&m);
    func_00340310(0, (s16)yaw, 0, (f32 *)&m);
    Effect_SpawnStandard(&m, pos, -1, 0x3C, 0, 0x1A193);
    Effect_SpawnStandard(&m, pos, -1, 0x3D, 0, 0x1A193);
    flvecApplyMat33_2((f32 *)&ofs, (f32 *)&m);
    ofs.x += pos->x;
    ofs.y = pos->y;
    ofs.z += pos->z;
    ofs.y = 1.0f + Coll_GetFloorHeight((f32 *)&ofs, &kind, 0xFF);
    fx = Effect_Spawn(&m, (f32 *)&ofs, -1, 0x3E, 0, 0x1A193, Effect_UpdateThenFadeOut);
    if (fx != NULL) {
        fx->timer0 = 10;
        fx->timer3 = 0x384;
        fx->unkF0 = D_00239CCC;
    }
    if (arg != -1)
        request_bank2_sound_remapped((Vec3 *)pos, arg);
}
#endif

typedef struct {
    u8 pad0[0x1E2];
    u16 room;           /* 0x1E2 */
    u8 pad1E4[VER(0xC37, 0xC37) - VER(0x1E4, 0x1E4)];
    u8 burstFlags;      /* 0xC37 */
    u8 padC38[0xD33 - 0xC38];
    s8 flagD33;         /* 0xD33 */
} BurstOwner;

#ifdef VERSION_F1
/* Runs an effect's bursts of particles on its owner: one every 15 to 30 frames, and six or ten every frame, as the
   owner's flags ask; ends the effect when the owner is gone or in another room.
   File 1 only. */
void Effect_RunOwnerParticleBursts(Obj250L *p) {
    BurstOwner *o = p->target;
    s32 i;
    s32 left;

    if (o == NULL || gOptionsRoom[0] != o->room) {
        if (o != NULL) {
            o->flagD33 = 0;
        }
        Effect_ReleaseParts(p);
        Effect_Free(p);
        return;
    }
    if (o->burstFlags & 1) {
        left = p->timer0 - 1;
        p->timer0 = left;
        if ((s16)left < 0) {
            Effect_SpawnRandomColourParticle((DrawObjFull *)o, 0, 0);
            p->timer0 = (random_number(1) & 0xF) + 0xF;
        }
    }
    if (o->burstFlags & 2) {
        for (i = 0; i < 6; i++) {
            Effect_SpawnRandomColourParticle((DrawObjFull *)o, 1, i);
        }
    } else if (o->burstFlags & 4) {
        for (i = 0; i < 6; i++) {
            Effect_SpawnRandomColourParticle((DrawObjFull *)o, 1, i | 0x80);
        }
    }
    if (o->burstFlags & 8) {
        for (i = 0; i < 10; i++) {
            Effect_SpawnRandomColourParticle((DrawObjFull *)o, 2, i);
        }
    } else if (o->burstFlags & 0x10) {
        for (i = 0; i < 10; i++) {
            Effect_SpawnRandomColourParticle((DrawObjFull *)o, 2, i | 0x80);
        }
    }
}
#endif

#ifdef VERSION_F1
/* One of the leech effects: its resource, the bone of the leech man it rides on and where on the bone. */
typedef struct {
    s16 id;
    s16 bone;
    f32 at[3];
} LeechPartRow;

/* Where on its bone (0xD8) a leech effect sits. */
typedef struct {
    u8 pad0[0xD8];
    f32 at[3];          /* 0xD8 */
} BoneEffectView;

extern LeechPartRow D_006D4D10[];
extern u16 gOptionsScenario[];
void Effect_RunStepOrEndIfTargetGone(Obj250L *e);

/* Puts the leeches on a leech man (kind 0x1B) in scenario 0x1C: the burst controller 0xB9
   (Effect_RunOwnerParticleBursts) and 25 leech effects (27 for its def 8) from D_006D4D10, each riding on its bone
   of the model at its offset; counts the sets it was given in unkD33. Only for an enemy (type 2) or type 0.
   File 1 only. */
void Leechman_SpawnLeechEffects(Thing *t) {
    Obj250L *e;
    LeechPartRow *row;
    void *first;
    s32 count;
    s32 i;
    void *second;
    void *def[2];
    void **parts;

    if (gOptionsScenario[0] != 0x1C) {
        return;
    }
    if (t == NULL) {
        return;
    }
    switch (t->kind) {
    case 0x1B:
        break;
    default:
        return;
    }
    t->unkD33++;
    count = 0x19;
    if (t->type == 2) {
        if (t->def == 8) {
            count += 2;
        }
    } else if (t->type != 0) {
        return;
    }
    if ((e = Effect_AllocForId(0xB9)) != NULL) {
        e->visible = 0;
        e->unk4 = 0x80;
        e->update = Effect_RunOwnerParticleBursts;
        e->kind = 0xB;
        e->unk4 = 0x80;
        e->draw = Effect_DrawQueuedPart;
        e->target = t;
        e->timer0 = 0;
    }
    for (i = 0, parts = &def[1]; i < count; i++) {
        row = &D_006D4D10[i];
        if ((e = Effect_AllocForId(row->id)) != NULL) {
            Effect_SelectVariant(e, row->id, 0);
            Effect_FindDefinition(e, def, e->unk206);
            first = def[0];
            second = *parts;
            e->update = Effect_RunStepOrEndIfTargetGone;
            e->kind = 0xB;
            e->unk4 = i;
            e->draw = Effect_DrawQueuedPart;
            e->mtx = *(Mat44 **)(FIELD(t, u8 *, 0x34) + row->bone * 4 + 0x820);
            flmatCopy((f32 *)&e->mtxCopy, e->mtx);
            *(Vec3 *)((BoneEffectView *)e)->at = *(Vec3 *)row->at;
            e->flags = 0x1A193;
            Effect_InitParts(e, first, second, 0);
            e->target = t;
            e->owner = (DrawObjFull *)t;
        }
    }
}
#endif
