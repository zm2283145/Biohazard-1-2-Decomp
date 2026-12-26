// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > items > item_things_and_reports_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's items: the timer of a lit one, its thing in the room, the model on the item screen, and what the end
   screen counts when an item changes hands. */

#include "common.h"
#include "item_things_and_reports_f2.h"

/* In some scenarios counts down item 0xA1 in every slot: a sound while it is on, and what happens when its time is
   nearly up and up.
   Runs when update_resource_instance_list_and_conditional_followup_candidate calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Items_RunTimers(void) {
    s32 i;
    ItemSlot *it;
    ItemModelPlace *m;
    s32 sc = gOptionsScenario[0];

    if (!(sc == 6 || sc == 0xF || (sc >= 0x15 && sc <= 0x17) || sc == 0x1B || sc == 0x1E)) {
        return;
    }
    for (i = 0, it = gRoomItems; i < 256; i++, it++) {
        if (it->active != 0 && (it->flags & 1) && it->itemId == 0xA1) {
            m = it->obj;
            if (it->count > 0) {
                it->count--;
            }
            if (is_session_offline() == 1 || gGame.playerNo == it->place - 1) {
                if (it->count == 0) {
                    f2_func_0058AA70((u8)i);
                } else if (it->count == 4) {
                    TimeBomb_SetOffNow((u8)i);
                }
            } else if (it->count <= 0) {
                if (it->unk26 > 0) {
                    (it->unk26)--;
                    if ((gPlayers + it->place - 1)->status != 0) {
                        it->unk26 = 0;
                    }
                }
                if (it->unk26 == 0) {
                    f2_func_0058AA70((u8)i);
                }
            }
            if (m != NULL && m->unk1 != 0 && (gFrameCounter & 3) == 0) {
                request_bank1_sound_no_owner(m->at, 0x40);
            }
        }
    }
}

/* Updates an item's thing: in someone's hand it is shown as they are, and put away when they are out; else it glints,
   is let go or turned.
   Runs when func_006900C0 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void ItemActor_UpdateHeldOrRoom(ItemObj *o) {
    DrawObjFull *who;
    s16 n;
    f32 x;
    f32 y;

    if (o == NULL || *(s8 *)o == 0) {
        return;
    }
    o->modelLoaded = 1;
    if (o->flags & 0x80000000) {
        o->modelLoaded = 0;
    }
    if (o->flags & 0x20000) {
        n = D_003967F8[o->index].v - 1;
        if (n < 4) {
            who = &gPlayers[n];
        } else {
            who = (DrawObjFull *)Npc_FindByModel(n - 4);
        }
        if (who == NULL || who->active == 0 || (((ActorF2 *)who)->unkBB8 & 0x1F0)) {
            ItemSlot_PutAway(o->index);
            return;
        }
        if (gOptionsScenario[1] != ((ActorF2 *)who)->room) {
            o->modelLoaded = 0;
            return;
        }
        if (who->visible == 0) {
            o->modelLoaded = 0;
            return;
        }
        o->unk241[0] = ((ActorF2 *)who)->floorSubKind;
        return;
    }
    if ((o->flags & 0x800) && !(o->flags & 0x400)) {
        ItemObj_UpdateGlint(o);
    }
    if (o->flags & 0x100000) {
        release_marked_instance(o);
    }
    if (o->flags & 0x80000) {
        x = flConvertStoR((u16)o->rot[0]);
        y = flConvertStoR((u16)o->rot[1]);
        flmatSetXZY33(o->mat, x, y, flConvertStoR((u16)o->rot[2]));
        flmatScaleVector33(o->mat, o->scale);
    }
}

/* Sets up the model of an item for the item screen: turned and scaled as its kind asks.
   Runs when draw_item_screen_item_model calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void ItemScreen_SetUpItemModel(ItemObj *p, ItemOfSlot *it, s32 kind) {
    Mat44 turn;
    u16 id = it->id;
    f32 scale = get_content_property_zero_scaled(id);
    u16 rx = func_00589890(id);
    u16 rz = func_00589920(id);
    f32 y = get_content_property_signed_half_six(id);

    p->active = 1;
    p->modelLoaded = 1;
    p->unk2 = 8;
    p->id = id;
    p->unk4 = kind;
    p->draw = NULL;
    p->unk238 = 0xFF;
    p->unk218 = 0.0f;
    flmatInit(p->mat);
    p->flags = 0;
    p->model = func_00345610(p, (s16)id);
    Mat_ScaleAll(p->mat, scale);
    flmatRotXZY33(p->mat, D_00239CB0 * (f32)(s32)(u16)rx / 65536.0f, 0.0f, D_00239CB0 * (f32)(s32)(u16)rz / 65536.0f);
    flmatInit(&turn);
    flmatRotY33(&turn, D_00239CB0 * (f32)(s32)D_0023BFBC->itemSpin / 65536.0f);
    flmatMul33_2(p->mat, &turn);
    p->pos[0] = D_0024920C;
    p->pos[1] = -27.0f + y;
    p->pos[2] = -100.0f;
    p->rot[2] = 0;
    p->rot[1] = 0;
    p->rot[0] = 0;
    p->scale[0] = p->scale[1] = p->scale[2] = 1.0f;
}
