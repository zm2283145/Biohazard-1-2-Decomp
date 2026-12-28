/* BOTH GAMES | game > not sorted yet > char_lerp_breath_nodes.c */
/* Not sorted yet. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "job.h"
#include "options.h"
#include "gamedecl.h"
#include "actor_step.h"
#include "actor_motion_step.h"
#include "vu0.h"
#include "task.h"
#include "camera.h"

/* An effect's part lists (Obj250L.partIds and parts).
   match: both are reached through one pointer; the members themselves are each addressed from the effect. */

extern s8 D_0048BF88[];

#ifdef VERSION_F2
s8 D_006D7BD0[72][2] = {
    { 46, 0 },
    { 46, 0 },
    { 46, 0 },
    { 46, 0 },
    { 46, 0 },
    { 46, 0 },
    { 46, 0 },
    { 46, 0 },
    { 46, 0 },
    { 46, 0 },
    { 46, 0 },
    { 47, 0 },
    { 48, 0 },
    { 48, 0 },
    { 48, 0 },
    { 47, 0 },
    { 46, 0 },
    { 46, 0 },
    { 46, 0 },
    { 47, 0 },
    { 46, 0 },
    { 46, 0 },
    { 49, 0 },
    { 49, 0 },
    { 49, 0 },
    { 49, 0 },
    { 49, 0 },
    { 46, 0 },
    { 46, 0 },
    { 46, 0 },
    { 46, 0 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { 46, 0 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { 46, 0 },
    { -1, -1 },
    { -1, -1 },
    { 46, 0 },
    { 46, 0 },
    { 46, 0 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
};
#else
s16 D_006D7B30[80] = {
    -1, 40, 40, 40, 40, 40, 40, 40, 40, 40, 40, 40, 43, 43, 40, 40, 40, 40, 70, 40, 80, 40, 70, 75, 121, 70, 73, 40,
    40, 75, 40, -1, -1, -1, -1, -1, -1, -1, -1, -1, 50, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 40, -1, -1, -1, -1,
    -1, -1, 75, -1, 121, 70, -1, -1, -1, -1, -1, -1, 0, 0, 0, 0, 0, -16512, 0, 0, 0, 0, 0, 0,
};

s8 D_006D7BD0[72][2] = {
    { 46, 0 },
    { 46, 0 },
    { 46, 0 },
    { 46, 0 },
    { 46, 0 },
    { 46, 0 },
    { 46, 0 },
    { 46, 0 },
    { 46, 0 },
    { 46, 0 },
    { 46, 0 },
    { 47, 0 },
    { 48, 0 },
    { 48, 0 },
    { 46, 0 },
    { 47, 0 },
    { 46, 0 },
    { 46, 0 },
    { 46, 0 },
    { 47, 0 },
    { 46, 0 },
    { 46, 0 },
    { 49, 0 },
    { 49, 0 },
    { 49, 0 },
    { 49, 0 },
    { 49, 0 },
    { 46, 0 },
    { 46, 0 },
    { 46, 0 },
    { 46, 0 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { 46, 0 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
};

Vec3 D_006D7DB0[4] = {
    { -60.0f, 0.0f, 0.0f },
    { -40.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
#endif

#ifdef VERSION_F2
Vec3 D_006D7DB0[4] = {
    { -60.0f, 0.0f, 0.0f },
    { -40.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
#endif

BreathKey D_006D75A0[6] = {
    { 7.0f, 0.0f },
    { 6.0f, 5.0f },
    { 7.0f, 10.0f },
    { 7.0f, 150.0f },
    { 0.0f, -1.0f },
    { 0.0f, 0.0f },
};

BreathKey D_006D75D0[6] = {
    { 6.6f, 0.0f },
    { 5.5f, 5.0f },
    { 6.6f, 10.0f },
    { 6.6f, 150.0f },
    { 0.0f, -1.0f },
    { 0.0f, 0.0f },
};

/* Shows vol lines of the text table ch, for file frames, with priority 0. */
// src: MH1 0x001009B0

/* Builds a basis or look-at matrix for a player owner's contact hit and spawns its floor-dependent hit effect.
   Both games. */
void Eff_SpawnPlayerHitByFloor(ContactBasisHit *h, f32 *pos, f32 *nrm, f32 *vel, u8 floorKind) {
    f32 up[3];
    f32 eye[3];
    Mat44 m;

    if (h->owner != NULL && h->owner->kind == 0) {
        switch (h->basisKind) {
        case 1:
            up[0] = 0.0f;
            up[1] = 1.0f;
            up[2] = 0.0f;
            Mat_MakeBasisZAxisZY(&m, nrm, up);
            m.m[3][2] = 0.0f;
            m.m[3][1] = 0.0f;
            m.m[3][0] = 0.0f;
            spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate(
                (Character *)h->owner, (f32 *)&m, &h->pos, h->effectKind);
            break;
        case 2:
            func_003404F0(eye, pos, vel);
            up[0] = 0.0f;
            up[1] = 0.0f;
            up[2] = 1.0f;
            flmatMakeLookAt(&m, eye, pos, up);
            m.m[3][2] = 0.0f;
            m.m[3][1] = 0.0f;
            m.m[3][0] = 0.0f;
            if ((floorKind & 0x81) == 0x81) {
                *(Vec3 *)up = *(Vec3 *)pos;
                up[1] += 1.0f;
                Effect_SpawnTableHitWithSound(
                    h->owner, 0, up, h->effectKind);
            } else {
                spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate(
                    (Character *)h->owner, (f32 *)&m, (Vec3 *)pos, h->effectKind);
            }
            break;
        }
    }
}

/* match: without parameter types, so each caller passes its own widths */
Obj250L *Effect_Spawn();
Obj250L *Effect_SpawnStandard();

#ifdef VERSION_F1   /* File 2's is longer: still assembly */
extern s16 D_006D7B30[];
extern Vec3 D_006D7BB8;
Obj250L *Effect_FindFirstOfKind(s32 kind);
Obj250L *Effect_Alloc(Obj250L *at, u8 list, s8 where);
void Effect_UpdateSimple(Obj250L *p);
void Effect_UpdateWithRandomPartRoll(Obj250L *p);
void Effect_UpdateFogFlash(Obj250L *p);

/* Makes the effect group for a contact kind (below 0x44) at pos, by the resource D_006D7B30 gives it: none for -1;
   0x46 and 0x4B, 0x79 (with resource 0x2A), 0x50 (moving at 2 each way) and 0x49 (which also wakes or makes the
   kind 0x1D effect) unturned; 0x32 with a random part roll; any other moves pos by D_006D7BB8 in m's frame and makes
   that resource and the next two, the first with a random turn.
   File 1 only. */
void spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate(Character *owner, f32 *m, Vec3 *pos, s32 kind) {
    Vec3 v = D_006D7BB8;
    Obj250L *e;
    s32 id;

    if (kind >= 0x44) {
        return;
    }
    id = D_006D7B30[kind];
    switch (id) {
    case -1:
        return;
    case 0x46:
    case 0x4B:
        Effect_SpawnStandard(NULL, &pos->x, 0, id, 0, 0x9A993);
        return;
    case 0x79:
        Effect_SpawnStandard(NULL, &pos->x, 0, id, 0, 0x1A993);
        Effect_SpawnStandard(NULL, &pos->x, 0, 0x2A, 0, 0x1A993);
        break;
    case 0x50:
        e = Effect_Spawn(NULL, &pos->x, 0, id, 0, 0x1A993, Effect_UpdateSimple);
        if (e != NULL) {
            e->velocity[2] = 2.0f;
            e->velocity[1] = 2.0f;
            e->velocity[0] = 2.0f;
            FIELD(e, s16, 0x23E) = 4;
        }
        break;
    default:
        flvecApplyMat33_2(&v, m);
        func_003404F0(&pos->x, &pos->x, &v.x);
        e = Effect_Spawn((Mat44 *)m, &pos->x, -1, id, 0, 0x1A193, Effect_UpdateSimple);
        if (e != NULL) {
            FIELD(e, s16, 0x94) = random_number(1);
            FIELD(e, s16, 0x23E) = 2;
        }
        Effect_SpawnStandard((Mat44 *)m, &pos->x, -1, id + 1, 0, 0x1A193);
        Effect_SpawnStandard((Mat44 *)m, &pos->x, 0, id + 2, 0, 0x1A193);
        break;
    case 0x49:
        Effect_SpawnStandard(NULL, &pos->x, 0, id, 0, 0x1A993);
        if ((e = Effect_FindFirstOfKind(0x1D)) != NULL) {
            e->act[0] = 0xA;
        } else if ((e = Effect_Alloc(NULL, 0, 1)) != NULL) {
            e->active = 1;
            e->visible = 0;
            e->kind = 0x1D;
            e->update = Effect_UpdateFogFlash;
        }
        break;
    case 0x32:
        Effect_Spawn((Mat44 *)m, &pos->x, -1, id, 0, 0x1A193, Effect_UpdateWithRandomPartRoll);
        break;
    }
}
#endif

#include "clearbytes.h"

extern s8 D_006D7BD0[][2];
extern u8 D_006DE4B7[];
void Effect_SetDefaultTint(Obj250L *e);
void request_bank8_sound_at_pos(s32 bank, f32 *pos, s32 id);

/* Makes the hit effect D_006D7BD0 gives a contact kind (below 0x44, in File 2 0x48) at pos, following arg1 as a matrix: none for -1;
   0x2F moved up to 32 across and at a random size near 1; 0x30 with a first effect 0x37; then sets its tint and
   plays sound 0x13 of the owner's bank where it is.
   Both games. */
void Effect_SpawnTableHitWithSound(void *owner, s32 arg1, void *pos, s32 kind) {
    f32 v[3];
    Mat44 *m = (Mat44 *)arg1;
    f32 *p = pos;
    Obj250L *e;
    s32 mask;
    s32 id;
    f32 s;

    ClearBytes(v, sizeof(v));
    if (kind >= VER(0x44, 0x48)) {
        return;
    }
    id = D_006D7BD0[kind][0];
    mask = gEffectMasks[id];
    switch (id) {
    case -1:
        return;
    case 0x2F:
        p[0] += (f32)(random_number(1) & 0x3F) - 32.0f;
        p[2] += (f32)(random_number(1) & 0x3F) - 32.0f;
        e = Effect_Spawn(m, p, (u16)mask, (s8)id, 0, 0x1A193, Effect_UpdateSimple);
        if (e != NULL) {
            s = 1.0f + (f32)((random_number(1) & 0x1F) - 16) / 100.0f;
            e->velocity[2] = s;
            e->velocity[1] = s;
            e->velocity[0] = s;
            FIELD(e, s16, 0x23E) = 4;
        }
        break;
    case 0x30:
        if ((e = Effect_SpawnStandard(m, p, (u16)D_006DE4B7[0], (s8)0x37, 0, 0x1A193)) != NULL) {
            Effect_SetDefaultTint(e);
        }
    case 0x2E:
    default:
        e = Effect_SpawnStandard(m, p, (u16)mask, (s8)id, 0, 0x1A193);
        break;
    }
    if (e != NULL) {
        Effect_SetDefaultTint(e);
    }
    if (m != NULL) {
        v[0] = m->m[3][0];
        v[1] = m->m[3][1];
        v[2] = m->m[3][2];
    }
    if (p != NULL) {
        v[0] += p[0];
        v[1] += p[1];
        v[2] += p[2];
    }
    request_bank8_sound_at_pos(((Obj250L *)owner)->kind, v, 0x13);
}

/* Counts down a particle's delay, then jitters its base position, randomizes its spin, and starts it.
   Both games. */
void Eff_StepSpinShrinkFade(Obj250L *p) {
    SpinFadeEffect *e = (SpinFadeEffect *)p;

    if (--e->timer <= 0) {
        e->visible = 1;
        e->step = 1;
        e->pos.x = (e->base.x + (f32)(random_number(1) & 0xF)) - 7.0f;
        e->pos.y = (e->base.y + (f32)(random_number(1) & 0xF)) - 7.0f;
        e->pos.z = (e->base.z + (f32)(random_number(1) & 0xF)) - 7.0f;
        e->base = e->pos;
        e->rot[0] = e->spinX = random_number(1);
        e->rot[1] = e->spinY = random_number(1);
        e->rot[2] = e->spinZ = random_number(1);
        build_render_work_matrix_from_short_angles_and_position_candidate((Enemy *)e);
        e->vel[0] = 0.0f;
        e->vel[1] = 5.0f + (f32)(random_number(1) & 0xF);
        e->vel[2] = (f32)(random_number(1) & 0x7F) / 10.0f;
        e->seed = random_number(1);
        e->acc[0] = 0.0f;
        e->acc[1] = D_00239D20;
        e->acc[2] = 0.0f;
        e->timer = 3;
        e->fade = D_00239D24;
    }
}

/* Interpolates chest breath bone y-offsets 24 and 26 toward, at, or back from the first keyframe over breathTimer.
   Both games. */
void Char_LerpBreathNodes(Character *o, s32 step, u8 phase) {
    BreathKey *k;
    BreathJointMat **joints;
    u32 dur;

    if (o->form == 0 && D_0048BF88[0] != 0) {
        if ((u8)o->motionGroup != 0) {
            k = D_006D75D0;
        } else {
            k = D_006D75A0;
        }
        joints = ((BreathModelView *)o->model)->joints;
        switch (phase) {
        case 0:
            dur = o->breathTimer;
            joints[24]->y = k[0].val + ((k[1].val - k[0].val) / (f32)dur) * ((f32)dur - (f32)step);
            break;
        case 1:
            joints[24]->y = k[1].val;
            break;
        case 2:
            dur = o->breathTimer;
            joints[24]->y = k[1].val + ((k[0].val - k[1].val) / (f32)dur) * ((f32)dur - (f32)step);
            break;
        }
        joints[26]->y = joints[24]->y;
    }
}

/* Spawns effect resId at room item slot's table offset rotated into world space.
   File 1 only. */
#ifdef VERSION_F2
void func_00563720(Obj250L *e);
extern u8 D_003967F8[][0x3C];
extern DrawObjFull gPlayers[];
#endif
void Eff_SpawnAtItemSlotOffset(ItemObj *item, s32 slot, s32 resId) {
    f32 world[3];
    Obj250L *e;

    if ((e = Effect_AllocForId(resId)) != NULL) {
        Effect_SelectVariant(e, resId, 0);
        e->active = 1;
        e->visible = 0;
#ifdef VERSION_F2
        e->update = func_00563720;
#else
        e->update = Effect_RunSparkStep;
#endif
        e->draw = func_00341EB0;
        e->kind = 0x1B;
        e->unk4 = slot;
        e->unk30 = 0;
        flmatInit(&e->mtxCopy);
        flmatCopy33(&e->mtxCopy, item->mat);
        flmatGetTrans(&e->unkC0[0x18], item->mat);
        flvecApplyMat33(world, &D_006D7DB0[slot].x, item->mat);
        func_003404F0((f32 *)&e->unkC0[0x18], (f32 *)&e->unkC0[0x18], world);
        e->mtx = &e->mtxCopy;
        e->flags = 0x8193;
        e->unk1F4 = D_00363950;
#ifdef VERSION_F2
        e->unk5 = *(u16 *)D_003967F8[item->index];
        if (e->unk5 > 0 && e->unk5 < 5) {
            e->unk_28 = &gPlayers[e->unk5 - 1];
        } else {
            e->unk_28 = NULL;
        }
#endif
    }
}

/* Sets one of four fixed stand positions, headings, and walk radii from job args[0] (0x30..0x34) once.
   File 1 only. */
void Job_InitFourTargetPoses(Job *j, Character *o) {
    if ((s8)j->unk5 == 0) {
        j->unk5 = 1;
        if (j->args[0] == 0x30) {
            o->standPos[0] = 10100;
            o->standPos[1] = 1100;
            o->standPos[2] = 10720;
            o->standHeading = 0x8000;
            o->walkOn = 200.0f;
            Actor_QueueReaction((DrawObjFull *)o, 0x18);
        }
        if (j->args[0] == 0x31) {
            o->standPos[0] = 10100;
            o->standPos[1] = 1100;
            o->standPos[2] = 10500;
            o->standHeading = 0;
            o->walkOn = 200.0f;
            Actor_QueueReaction((DrawObjFull *)o, 0x18);
        }
        if (j->args[0] == 0x33) {
            o->standPos[0] = 9416;
            o->standPos[1] = 300.0f;
            o->standPos[2] = 9469;
            o->standHeading = 0xB798;
            o->walkOn = 210.0f;
            Actor_QueueReaction((DrawObjFull *)o, 0x18);
        }
        if (j->args[0] == 0x34) {
            o->standPos[0] = 9228;
            o->standPos[1] = 300.0f;
            o->standPos[2] = 9432;
            o->standHeading = 0x391C;
            o->walkOn = 200.0f;
            Actor_QueueReaction((DrawObjFull *)o, 0x18);
        }
    }
}
