/* BOTH GAMES | game > rooms > push_zone.c */
/* Pushing an object on the room's grid. */
#include "push_zone.h"
#include "vu0.h"

Vec3 gPushForward = { 0.0f, 0.0f, 1.0f };

/* Counts frames facing a pushable object from its push side. Enemies just record contact.
   Both games. */
void Count_PushContact(void *data) {
    Vec3 forward = gPushForward;
    f32 toObject[3];
    f32 world[3];
    Mat44 rot;
    Character *who;
    Zone *z = data;
    ItemObj *object;
    f32 facing;

    who = z->who;
    switch (who->type) {
    case 0:
        object = (ItemObj *)z->u.def;
        PointToPoint(toObject, object->pos, who->pos);
        flvecNormalize(toObject);
        func_00340310(0, who->rot[1], 0, &rot);
        flvecApplyMat33(world, &forward, &rot);
        facing = flvecInnerProduct(toObject, world);
        if (!(facing < func_00340100(0x2000)) && RoomObj_IsAtPushSide(who, object->index)) {
            if (who->pushFrames != 0xFF) {
                who->pushFrames++;
            }
            who->pushObject = z->push.id;
        }
        break;
    case 2:
        ((Enemy *)who)->touchingPushObject = 1;
        break;
    }
}

/* Asks the character in the zone to push its object unless already pushing that one.
   Both games. */
void Zone_MarkTouchingCharacter(void *data) {
    Character *who;
    Zone *z = data;
    s8 allowed;

    who = z->who;
#ifdef VERSION_F1
    allowed = (s8)test_room_grid_object_counter_below_capacity_and_not_transitioning_candidate(z->push.id);
#else
    allowed = (s8)Grid_CanStartPush(z->push.id, who->pos, who->kind);
#endif
    if (allowed) {
        if (who->status & VER(0x4000, 0x1000000)) {
            if (who->pushObject == z->push.id) {
                return;
            }
        }
        who->actionAsked = 1;
        who->actionAskedKind = 1;
        who->actionAskedArg = z->push.arg;
        who->pushObject = z->push.id;
    }
}

/* Faces the character toward a free side of the object and requests the second push action.
   Both games. */
void Char_TurnToGridExitSide(void *data) {
    Character *who;
    Zone *z = data;
    f32 out[4];
    s32 side;
    s8 allowed;

    who = z->who;
    if ((who->status & VER(0x4000, 0x1000000)) || who->pushObject != z->push.id) {
        side = choose_forward_xz_rectangle_exit_side_and_inset_target_candidate(who->pos, who->rot[1], z, out) & 0xFF;
#ifdef VERSION_F1
        allowed = (s8)test_room_grid_object_direction_against_padded_static_mask_and_cell_owners_candidate(
            z->push.id, side);
#else
        allowed = (s8)Grid_CanPushFromCell(who->pos, side);
#endif
        if (allowed) {
            who->actionAsked = 1;
            who->actionAskedKind = 2;
            who->pushObject = z->push.id;
            switch (side & 0xFF) {
            case 2:
                who->standHeading = 0x4000;
                break;
            case 8:
                who->standHeading = 0xC000;
                break;
            case 1:
                who->standHeading = 0;
                break;
            case 4:
                who->standHeading = 0x8000;
                break;
            }
        }
    }
}
