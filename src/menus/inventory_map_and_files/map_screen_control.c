// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | menus > inventory map and files > map_screen_control.c */
/* GAME.BIN: the map screen's controls. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "object.h"
#include "game.h"
#include "gamedecl.h"
#include "map_view.h"
#include "map_screen_control.h"
#include "enums/scenario.h"

/* How fast a stick moves the map.
   Both games. */
static inline s16 stick_speed(MenuPadView *pad) {
    return 4.0f * (pad->rmag / 127.0f);
}

/* Where an edge of the rooms drawn is on the screen when the map is one and a half times its size.
   Both games. */
#define EDGE_AT(from, edge) ((from) + (s32)(1.5f * (gMapDefinition->edge * gMapDefinition->floorScale)))

/* Shows the floor of the next level that has one.
   Both games. */
#define TAKE_NEXT_LEVEL()                                               \
    n = find_next_map_view();                                           \
    if (n >= 0) {                                                       \
        gMapDefinition->floor = n;                                      \
        gMapDefinition->shownLevel = gMapDefinition->level[n];               \
        center_map_view_on_player(gMapDefinition);                      \
    }

/* Whether the level shown is one that is passed over.
   File 2 only. */
#define IS_UNDERBELLY_LEVEL_3() (gOptions.scenario == SCENARIO_UNDERBELLY && gMapDefinition->shownLevel == 3)

/* The button that closes the map from its first step. SLES_515.89 uses another one. */
#ifdef VERSION_F1_PAL
#define MAP_CLOSE_BUTTON 0x200
#else
#define MAP_CLOSE_BUTTON 0x10
#endif

/* Runs the map screen, a frame: the buttons change the floor or the level and close it, one stick changes its size and
   the other moves it, not further than its rooms reach. Opened by a button, it goes away with the button once that was
   held.
   Both games. */
void Map_RunScreen(void) {
    MenuPadView *pad = &D_00720BE0;
    DrawObjFull *player = &gPlayers[D_0023BFBC->sel];
    s32 n;
    s16 oldX;
    s16 oldY;
    s16 x;
    s16 y;

    if (player->act[0] != 1) {
        close_status_menu();
        return;
    }
    gMapDefinition->blink++;
    switch (gMapDefinition->quick) {
    case 0:
        break;
    case 1:
        center_map_view_on_player(gMapDefinition);
        if (D_0023BB98 == 1) {
            gMapDefinition->quick = 0;
        } else if ((pad->held & 0xF30) == 0x200) {
            gMapDefinition->heldFor++;
            if (gMapDefinition->heldFor >= 10) {
                gMapDefinition->heldFor = 0;
                gMapDefinition->sizeWait = 0;
                gMapDefinition->quick = 2;
                gGame.unk_1E = 0;
                gMapDefinition->sizeStep = 1;
                register_menu_draw();
            }
        } else {
#ifdef VERSION_F2
            gPlayers[gGame.playerNo].flags |= 0x40000000;
#else
            gPlayers[gGame.playerNo].status |= 0x8000;
#endif
            gMapDefinition->heldFor = 0;
            gMapDefinition->sizeWait = 0;
            gMapDefinition->quick = 0;
            register_menu_draw();
            gMapDefinition->sizeStep = 1;
        }
        break;
    case 2:
        center_map_view_on_player(gMapDefinition);
        if ((pad->held & 0x200) && !(pad->held & 0xD20)) {
            gMapDefinition->floor = find_npc_floor((Npc *)player);
            if (gMapDefinition->floor == 0xFF) {
                close_status_menu();
            }
            gMapDefinition->here = gMapDefinition->floor;
        } else {
            close_status_menu();
        }
        return;
    }
    switch (gMapDefinition->step) {
    case 0:
        if (pad->pressed & MAP_CLOSE_BUTTON) {
            close_status_menu();
            return;
        }
        if (gMapDefinition->nused > 1 && (pad->pressed & 0x20)) {
            gMapDefinition->step = 2;
            return;
        }
#ifdef VERSION_F2
        if (is_jim_in_underbelly_room_4() == 0 && gMapDefinition->nrooms != 0) {
            if ((pad->pressed & 0x400) && gMapDefinition->shownGroup != 0xFF) {
                n = gMapDefinition->floor;
                do {
                    if (n == gMapDefinition->nrooms - 1) {
                        n = 0;
                    } else {
                        n++;
                    }
                } while (map_view_differs_from_current(n) ||
                         (Map_IsLevelShown(gMapDefinition->group[n]) == 0 && n != gMapDefinition->floor));
                if (gMapDefinition->floor != n) {
                    gMapDefinition->floor = n;
                    play_bank_sound_default(10, 0);
                    return;
                }
            }
            if ((pad->pressed & 0x800) && gMapDefinition->shownGroup != 0xFF) {
                n = gMapDefinition->floor;
                do {
                    if (n == 0) {
                        n = gMapDefinition->nrooms - 1;
                    } else {
                        n--;
                    }
                } while (map_view_differs_from_current(n) ||
                         (Map_IsLevelShown(gMapDefinition->group[n]) == 0 && n != gMapDefinition->floor));
                if (gMapDefinition->floor != n) {
                    gMapDefinition->floor = n;
                    play_bank_sound_default(10, 0);
                    return;
                }
            }
        }
        if (gMapDefinition->shownGroup == 0xFF) {
            return;
        }
#else
        if (gMapDefinition->nrooms != 0) {
            if (pad->pressed & 0x400) {
                play_bank_sound_default(10, 0);
                n = gMapDefinition->floor;
                do {
                    if (n == gMapDefinition->nrooms - 1) {
                        n = 0;
                    } else {
                        n++;
                    }
                } while (gMapDefinition->shownGroup != gMapDefinition->group[n] ||
                         (Map_IsLevelShown(gMapDefinition->group[n]) == 0 && n != gMapDefinition->floor));
                gMapDefinition->floor = n;
                return;
            }
            if (pad->pressed & 0x800) {
                play_bank_sound_default(10, 0);
                n = gMapDefinition->floor;
                do {
                    if (n == 0) {
                        n = gMapDefinition->nrooms - 1;
                    } else {
                        n--;
                    }
                } while (gMapDefinition->shownGroup != gMapDefinition->group[n] ||
                         (Map_IsLevelShown(gMapDefinition->group[n]) == 0 && n != gMapDefinition->floor));
                gMapDefinition->floor = n;
                return;
            }
        }
#endif
        if (gMapDefinition->sizeWait != 0) {
            gMapDefinition->sizeWait--;
        } else if (pad->ly != 0) {
            if (pad->ly < -64 && gMapDefinition->sizeStep != 2) {
                gMapDefinition->smaller = 0;
                gMapDefinition->step++;
                return;
            }
            if (pad->ly > 64 && gMapDefinition->sizeStep != 0) {
                gMapDefinition->smaller = 1;
                gMapDefinition->step++;
                return;
            }
        }
        oldX = gMapDefinition->panX;
        oldY = gMapDefinition->panY;
        if (pad->ry != 0) {
            if (pad->ry < -64) {
                gMapDefinition->panY -= stick_speed(pad);
            } else if (pad->ry > 64) {
                gMapDefinition->panY += stick_speed(pad);
            }
        }
        if (pad->rx != 0) {
            if (pad->rx < -64) {
                gMapDefinition->panX -= stick_speed(pad);
            } else if (pad->rx > 64) {
                gMapDefinition->panX += stick_speed(pad);
            }
        }
        if (oldX != gMapDefinition->panX || oldY != gMapDefinition->panY) {
            x = 320 - (s32)(1.5f * gMapDefinition->panX) - (s32)(1.5f * gMapDefinition->centreX);
            y = 224 - (s32)(1.5f * gMapDefinition->panY) - (s32)(1.5f * gMapDefinition->centreY);
            if (pad->rx < 0) {
                if ((s16)(EDGE_AT(x, left) + 320) >= 640) {
                    gMapDefinition->panX = oldX;
                }
            } else if ((s16)(EDGE_AT(x, right) - 320) <= 0) {
                gMapDefinition->panX = oldX;
            }
            if (pad->ry < 0) {
                if ((s16)(EDGE_AT(y, top) + 224) >= 448) {
                    gMapDefinition->panY = oldY;
                }
            } else if ((s16)(EDGE_AT(y, bottom) - 224) <= 0) {
                gMapDefinition->panY = oldY;
            }
        }
        break;
    case 1:
        switch (gMapDefinition->smaller) {
        case 0:
            gMapDefinition->magnify += 0.3f;
            switch (gMapDefinition->sizeStep) {
            case 0:
                if (gMapDefinition->magnify >= 1.0f) {
                    gMapDefinition->magnify = 1.0f;
                    gMapDefinition->sizeStep = 1;
                    gMapDefinition->step--;
                    gMapDefinition->sizeWait = 8;
                }
                break;
            case 1:
                if (gMapDefinition->magnify >= 1.5f) {
                    gMapDefinition->magnify = 1.5f;
                    gMapDefinition->sizeStep = 2;
                    gMapDefinition->step--;
                    gMapDefinition->sizeWait = 8;
                }
                break;
            case 2:
                break;
            }
            break;
        case 1:
            gMapDefinition->magnify -= 0.3f;
            switch (gMapDefinition->sizeStep) {
            case 0:
                break;
            case 1:
                if (gMapDefinition->magnify <= 0.5f) {
                    gMapDefinition->magnify = 0.5f;
                    gMapDefinition->sizeStep = 0;
                    gMapDefinition->step--;
                    gMapDefinition->sizeWait = 8;
                }
                break;
            case 2:
                if (gMapDefinition->magnify <= 1.0f) {
                    gMapDefinition->magnify = 1.0f;
                    gMapDefinition->sizeStep = 1;
                    gMapDefinition->step--;
                    gMapDefinition->sizeWait = 8;
                }
                break;
            }
            break;
        }
        break;
    case 2:
#ifdef VERSION_F2
        if (!IS_UNDERBELLY_LEVEL_3()) {
            do {
                TAKE_NEXT_LEVEL();
            } while (IS_UNDERBELLY_LEVEL_3());
        }
#else
        TAKE_NEXT_LEVEL();
#endif
        gMapDefinition->step = 0;
        break;
    }
}
