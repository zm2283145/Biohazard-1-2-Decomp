// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > not sorted yet > shots_lights_and_parts_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's shots made at a place, a piece that falls and fades, a flash of two lights, a part of the room turned a
   quarter, the glyphs of the timer on screen. */

#include "common.h"
#include "shots_lights_and_parts_f2.h"

ShotKind D_007175C0[16] = {
    {100, -1, 2, 2},    {0, -1, 3, 2},   {19, -1, 4, 2},     {0, -1, 5, 2},      {101, -1, 6, 2},    {0, -1, 7, 2},
    {102, -1, 8, 2},    {103, -1, 9, 2}, {103, -1, 0x0A, 2}, {103, -1, 0x0B, 2}, {103, -1, 0x0C, 2}, {103, -1, 0x0D, 2},
    {104, -1, 0x0E, 2}, {0, 0, 0, 0},    {0, 0, 0, 0},       {0, 0, 0, 0},
};

s16 D_00718860[16] = {
    512, 524, 536, 544, 556, 568, 576, 588, 532, 0, 0, 0, 0, 0, 0, 0,
};

const TimerGlyphs D_00718880 = {
    {
        {0, -64, 12, 20},
        {12, -64, 12, 20},
        {24, -64, 12, 20},
        {36, -64, 12, 20},
        {48, -64, 12, 20},
        {60, -64, 12, 20},
        {72, -64, 12, 20},
        {84, -64, 12, 20},
        {96, -64, 12, 20},
        {108, -64, 12, 20},
        {120, -64, 8, 20},
        {0, -40, 96, 20},
        {0, -20, 96, 20},
    },
};

const WhiteGlyphs D_007188C0 = {
    {
        {0, 0x14, 0x0C, 0x14},
        {0x0C, 0x14, 0x0C, 0x14},
        {0x18, 0x14, 0x0C, 0x14},
        {0x24, 0x14, 0x0C, 0x14},
        {0x30, 0x14, 0x0C, 0x14},
        {0x3C, 0x14, 0x0C, 0x14},
        {0x48, 0x14, 0x0C, 0x14},
        {0x54, 0x14, 0x0C, 0x14},
        {0x60, 0x14, 0x0C, 0x14},
        {0x6C, 0x14, 0x0C, 0x14},
        {0, 0, 0x80, 0x14},
    },
};

/* Makes a shot of the given kind (0 to 12) for its owner at a place, facing as the matrix does, and plays its sound.
   Returns it, or NULL when there is none free.
   File 2 only. */
struct Shot *Shot_CreateAt(DrawObjFull *owner, Mat44 *m, Vec3 *pos, u8 kind) {
    Shot *s;

    if (kind >= 0xD) {
        return NULL;
    }
    if ((s = Shot_Alloc(1)) == NULL) {
        return NULL;
    }
    s->active = 1;
    s->type = 9;
    s->item = kind;
    s->kind = D_007175C0[kind].unk0;
    s->unk30 = D_007175C0[kind].unk1;
    s->update = Shot_Update;
    s->draw = func_00341EB0;
    s->owner = owner;
    s->unk31 = 0x40 - gFreeShotCount;
    s->life = -1;
    *(Vec3 *)s->pos = *pos;
    s->mtx = *m;
    s->unkC8 = s->unkC0 = s->unkC4 = 0;
    attach_contact_descriptor_from_three_banks_to_owner_packet(s, D_007175C0[kind].sound, 2);
    return s;
}

/* A flash: for two frames the task's lights get a D_0023B790 and a reach from the table, then both are freed and the task
   ends.
   File 2 only. */
void Light_StepTwoFrameFlash(ActorF2 *o) {
    FadeLight *light = o->owner;
    FadeLight *glow = o->target;
    TwoFrames D_0023B790 = D_002497E0;
    TwoFrames reach = D_002497E8;

    switch (o->act[0]) {
    case 0:
        o->timer0 = 2;
        o->timer1 = 0;
        o->act[0]++;
        break;
    case 1:
        if (--o->timer0 > 0) {
            if (light != NULL) {
                light->power = D_0023B790.v[o->timer1];
                light->reach = reach.v[o->timer1];
            }
            if (glow != NULL) {
                glow->power = D_0023B790.v[o->timer1];
            }
        } else {
            func_00680CA0(light);
            o->owner = NULL;
            light = NULL;
            func_0068E550(glow);
            o->target = NULL;
            glow = NULL;
        }
        o->timer1++;
        if (light == NULL && glow == NULL) {
            o->act[0]++;
        }
        break;
    case 2:
        Task_Free(o);
        break;
    }
}

/* A piece that flies off, falls and spins; after 20 frames it fades out over 10.
   File 2 only. */
void Effect_StepFallAndFade(ActorF2 *o) {
    if (o->act[0] == 0) {
        o->act[0] = 1;
        o->visible = 1;
        o->unkD0 = -0.98f;
        o->timer0 = 20;
        o->timer1 = 10;
    }
    o->pos[0] += o->velocity[0];
    o->pos[1] += o->velocity[1];
    o->pos[2] += o->velocity[2];
    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    o->velocity[1] += o->unkD0;
    o->rot[0] += o->unk98;
    o->rot[1] += o->unk9A;
    o->rot[2] += o->unk9C;
    if (--o->timer0 < 0) {
        o->unk214 = 0.1f * o->timer1;
        if (--o->timer1 < 0) {
            o->visible = 0;
            Effect_Free(o);
        }
    }
}

/* Turns a part of the room a quarter about the upright axis, one way or the other. The first frame finds the part.
   File 2 only. */
void RoomPart_TurnQuarter(HingePart *p) {
    RoomPartPoses *room = &D_00470090;
    f32 turn = 1.570796f;

    switch (p->step) {
    case 0:
        p->step++;
        p->part = resolve_resource_byte_id_table32(p->id);
        p->mtx = room->mtx[p->part];
        bind_model_slot_to_external_pose_and_copy_current_pose(p->part, &p->mtx);
        break;
    case 1:
        flmatInit(&p->mtx);
        if (p->back != 0) {
            turn = -turn;
        }
        flmatSetYXZ33(&p->mtx, 0.0f, turn, 0.0f);
        flmatMul33_2(&p->mtx, &room->mtx[p->part]);
        p->mtx.m[3][0] = room->mtx[p->part].m[3][0];
        p->mtx.m[3][1] = room->mtx[p->part].m[3][1];
        p->mtx.m[3][2] = room->mtx[p->part].m[3][2];
        p->mtx.m[3][3] = room->mtx[p->part].m[3][3];
        break;
    }
}

/* Draws a glyph of the timer at one of its places in the given colour.
   File 2 only. */
void Timer_DrawGlyph(s8 place, s8 which, u32 color) {
    TimerGlyphs cells = D_00718880;
    GlyphSprite s;

    s.x = D_00718860[place];
    s.y = 0x18;
    s.w = cells.c[which].w;
    s.h = cells.c[which].h;
    s.color = color;
    s.u0 = cells.c[which].u;
    s.v0 = cells.c[which].v;
    s.u1 = s.u0 + s.w - 1;
    s.v1 = s.v0 + s.h - 1;
    flSetRenderState(0x6C, 0);
    flSetRenderState(0x63, 0);
    Sprite2D_DrawTexRectScreen(&s);
    flSetRenderState(0x63, 0x10000);
    flSetRenderState(0x6C, 1);
}

/* Draws one of the white glyphs at one of their places.
   File 2 only. */
void Timer_DrawWhiteGlyph(s8 place, s8 which) {
    WhiteGlyphs cells = D_007188C0;
    GlyphSprite s;

    s.x = D_2497B8[place][0];
    s.y = D_2497B8[place][1];
    s.w = cells.c[which].w;
    s.h = cells.c[which].h;
    s.color = 0xC0FFFFFF;
    s.u0 = cells.c[which].u;
    s.v0 = cells.c[which].v;
    s.u1 = s.u0 + s.w - 1;
    s.v1 = s.v0 + s.h - 1;
    flSetRenderState(0x6C, 0);
    flSetRenderState(0x63, 0);
    Sprite2D_DrawTexRectScreen(&s);
    flSetRenderState(0x63, 0x10000);
    flSetRenderState(0x6C, 1);
}
