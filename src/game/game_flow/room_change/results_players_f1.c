// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | game > game flow > room change > results_players_f1.c */
/* File 1's results screen after an online game: the page of the players, and the function that runs all its pages. The
   other pages are in results_f1.c. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "savedtarget.h"
#include "sce.h"
/* BOTH GAMES | include > engine_text_decls.h */

#include "common.h"
#include "drawlist.h"

u32 * append_gs_image_upload_dma_packet(u32 *p, u32 src, s32 dbp, s32 dbw, s32 psm, s32 dx, s32 dy, s32 w, s32 h);
void apply_color_tag_palette(u8 *tag);
void begin_immediate_text_list(void);
s32 classify_font_char_span(u8 *s);
void clear_text_queue_and_unregister(void);
char * copy_angle_tag_contents(char *s, char *tag);
char * copy_font_char_run(char *s, char *out);
void create_priority1_text_message_alpha(s32 x, s32 y, s32 timer, s32 size, u8 *text, u8 alpha);
s32 * create_resource_message_lines(s32 id);
void deactivate_queued_messages_by_text(u8 *t);
char * decode_event_list_text(s32 file, s32 item);
void draw_debug_text(const char *str);
s32 draw_expanded_glyphs_with_shadow(char *s, s32 buf, s32 vertical);
void draw_formatted_default_font_text(const char *fmt, ...);
void draw_message_line_list(char **line, s32 x, s32 y);
void draw_queued_messages(void);
s32 draw_tagged_text_line(s32 x, s32 y, char *s, s32 max);
void draw_text_no_shadow(char *s);
void func_001B2C70(void);
void func_001B2C80(void);
s32 func_001B5ED0(void);
void func_001B5EF0(void);
void func_001B5F00(void);
void func_001B5F10(void);
void func_001B5F20(void);
void func_001B5F30(void);
char * func_001C1EC0(s32 n);
char * func_001C1EF0(s32 n);
s32 get_item_use_rejection_text_unchecked(s32 i);
char * get_language_text(s32 n);
s32 is_glyph_in_range(DrawList *dl, u32 glyph);
void load_eighth_font_into_own_block(void);
s32 lookup_font_codepoint(DrawList *dl, u32 c);
s32 measure_text_width(const u8 *s);
void set_active_font_cursor_xy_second_entry(s32 x, s32 y);
void set_active_font_draw_order(s32 z);
void set_active_font_draw_order_second_entry(s32 z);
void set_active_font_no_shadow(s32 v);
void set_active_font_render_flag(s32 v);
void set_font_glyph_sizes(u32 size, u32 height);
void set_second_font_clut(s32 clut);
void set_second_font_color(u32 color);
void set_up_main_list_in_own_memory(s32 mode, u8 *font, s32 maxGlyphs, s32 tbp);
s32 utf82unicode(const u8** str);

/* BOTH GAMES | include > game_game_flow_room_change_decls.h */

#include "common.h"

s32 Map_IsBlocked(s32 unused);
u8 * ResultScreen_DecodeLine(s32 page, s32 line);
void ResultScreen_DrawCursor(void);
void SaveNotice_LoadPicture(void);
void Job_UnregisterDrawFunctions(void);
void func_005A9D20(void);
void reset_and_transform_collision_points_for_eight_active_primary_actors_candidate(void);
void func_005ABB40(void);
void func_005ABB80(void);
void dispatch_active_callback_bank_zero_and_session_mode_extra_banks_candidate(void);
void update_resource_instance_list_and_conditional_followup_candidate(void);
void func_00551FF0(void);
void publish_changed_local_actor_action(void);
void GameTask_Init(void);
void GamePhase_PlayMessage(void);

/* BOTH GAMES | include > shared_decls.h */

#include "common.h"

extern s32 D_0021C954[];
extern f32 D_00239CDC;
extern f32 D_00239CF0;
extern s8 D_0023BD84;
extern s8 D_0023BD85;
extern u8 D_0023BE2C;
extern s32 D_0024B544;
extern s32 D_00281DC0[];
extern u8 D_002F88B6[];
extern u8 D_003065A1[];
extern s8 D_003065A7[];
extern u8 D_00306659[];
extern u8 D_00308075[];
extern u8 D_00308076[];
extern u8 D_00311D55[];
extern u8 D_00361810[];
extern u8 D_00389695[];
extern u8 D_00389696[];
extern u8 D_0048AE10[];
extern u8 D_0048AEA3[];
extern u8 D_0048AEA5[];
extern u8 D_0048B9C0[];
extern u16 D_0048BDE0[];
extern u8 D_0048BF89[];
extern u8 D_0048BFC2[];
extern u8 D_0048C015[];
extern u8 D_0048C026[];
extern u16 D_00491190[];
extern u8 D_00491291[];
extern u8 D_0071A00B[];
extern u8 D_00760607[];
extern u8 D_00760610[];
extern u8 D_00760611[];
extern u8 D_00760612[];
extern u8 D_00760613[];
extern u8 D_00760614[];
extern u8 D_00760615[];
extern u8 D_00760616[];
extern u8 D_00760617[];
extern u8 D_00760618[];
extern u8 D_00760619[];
extern s8 D_008B90A3[];
extern s8 MyEtherInitMode;
extern u8 gFilesFromHddOption[];
extern u8 gGamePlayerNo[];
extern u8 gRoomVariant[];
extern s32 gScriptIfDepth[];
extern s16 gUsbKbReady;
extern f32 kTwoPi;

#include "results_players.h"
#include "enums/scenario.h"
#include "world_state.h"

/* The button that confirms on this screen: the US discs use the other one. */
#ifdef VERSION_F1_US
#define RESULT_OK 0x10
void set_active_font_no_shadow(s32 a);
#else
#define RESULT_OK 0x20
#endif

u32 D_006D98D0[8] = {
    0x00CC00C8U, 0x006A01D0U, 0x008101D0U, 0x009A01D0U, 0x00B201D0U, 0x00CC01E8U, 0x00000000U, 0x00000000U,
};

s32 D_006DA310[8] = {
    1, 35, 28, 2, 41, 0, 0, 0,
};

u32 D_006D9C30[8] = {
    0x00C20050U, 0x00E400C8U, 0x006201D0U, 0x007A01D0U, 0x009201D0U, 0x00AA01D0U, 0x00C201D0U, 0x00E401F0U,
};

/* Runs an online game's results screen, a step a call: 0 sets the work up (time, events, players) and starts the music;
   1 runs the pages (players, stats, events) by the pad, marks players for the address book, and closes after ten
   minutes without a button; 3 and 4 fade out and release the pictures. Returns 1 when it is over.
   File 1 only. */
s32 ResultScreen_RunOnline(void) {
    s32 i;
    s32 n;
    s32 t;
    u16 others;
    Character *who;

#ifdef VERSION_F1_US
    set_active_font_no_shadow(1);
#endif
    gResultWork->pressed = gMenuPad.pressed;
    gResultWork->repeat = D_003063F8[0];
    switch (gResultWork->step) {
    case 0:
        for (i = 0; i < 5; i++) {
            if (gOptions.scenario == D_006DA310[i]) {
                break;
            }
        }
        gResultWork->page = i;
        t = gGame.playFrames;
        gResultWork->hours = t / 108000;
        if (gResultWork->hours > 999) {
            gResultWork->hours = 999;
            gResultWork->minutes = 59;
            gResultWork->seconds = 59;
        } else {
            t -= gResultWork->hours * 108000;
            gResultWork->minutes = t / 1800;
            t -= gResultWork->minutes * 1800;
            gResultWork->seconds = t / 30;
        }
        n = 0;
        for (i = 0; i < 64; i++) {
            gResultWork->items[i] = -1;
        }
        for (i = 0; i < 64; i++) {
            if (gScoreRecords.events[i >> 5] & (1 << (i & 0x1F))) {
                gResultWork->items[n] = i;
                n++;
            }
        }
        gResultWork->count = n;
        gResultWork->first = 0;
        gResultWork->playerCount = 0;
        gResultWork->entryBits = 0;
        gResultWork->entryCount = 0;
        gResultWork->lineA[0] = 0;
        gResultWork->lineB[0] = 0;
        for (i = 0; i < 3; i++) {
            gResultWork->nameB[i][0] = 0;
            gResultWork->nameA[i][0] = 0;
        }
        gResultWork->freeEntries = func_008243B0();
        others = 0;
        for (i = 0; i < 4; i++) {
            who = &gPlayers[i];
            if (who->active != 0) {
                if (gGame.playerNo == who->kind) {
                    func_008241F0(who->character, gResultWork->lineB, gResultWork->lineA);
                } else {
                    func_008241F0(who->character, gResultWork->nameA[others], gResultWork->nameB[others]);
                    gResultWork->playerNo[others] = i;
                    gResultWork->entryState[others] = func_008243F0(gResultWork->nameA[others],
                                                                          gResultWork->nameB[others]);
                    others++;
                }
            }
        }
#ifdef VERSION_F1_US
        /* The US discs then empty the player's second line and the others' ids again. */
        gResultWork->lineB[0] = 0;
        for (i = 0; i < 3; i++) {
            gResultWork->nameA[i][0] = 0;
        }
#endif
        gResultWork->playerCount = others;
        if (gOptions.scenario == SCENARIO_DECISIONS_DECISIONS) {
            start_ADXT_archive_member(0, 59, 0);
        } else {
            start_ADXT_archive_member(0, 58, 0);
        }
        gResultWork->step++;
        gResultWork->cursor = 3;
        gResultWork->holdFrames = 30;
        gResultWork->idleFrames = 0;
        break;
    case 1:
        if (gResultWork->holdFrames > 0) {
            gResultWork->holdFrames--;
        }
        if (gResultWork->pressed != 0 || gResultWork->repeat != 0) {
            gResultWork->idleFrames = 0;
            if (gResultWork->pressed == RESULT_OK) {
                if (gResultWork->view != 0 || gResultWork->cursor == 3) {
                    if (gResultWork->holdFrames <= 0) {
                        request_bank_twelve_sound_by_event(3);
                        gResultWork->step = 3;
                        gResultWork->fadeFrames = 20;
                        configure_stream_channel_level_ramp(0, 0, 10);
                        for (i = 0; i < 3; i++) {
                            if (gResultWork->entryBits & (1 << i)) {
                                func_00824490(gPlayers[gResultWork->playerNo[i]].character);
                            }
                        }
                    }
                } else if (gResultWork->entryBits & (1 << gResultWork->cursor)) {
                    request_bank_twelve_sound_by_event(6);
                    gResultWork->entryBits &= ~(1 << gResultWork->cursor);
                    ResultScreen_CountEntries();
                } else if (gResultWork->entryState[gResultWork->cursor] != 1 && gResultWork->freeEntries > 0
                           && gResultWork->entryCount < gResultWork->freeEntries) {
                    request_bank_twelve_sound_by_event(3);
                    gResultWork->entryBits |= 1 << gResultWork->cursor;
                    ResultScreen_CountEntries();
                }
            }
        } else if (++gResultWork->idleFrames >= 18000) {
            gResultWork->step = 3;
            gResultWork->fadeFrames = 20;
            configure_stream_channel_level_ramp(0, 0, 10);
        }
        switch (gResultWork->view) {
        case 0:
            if (gResultWork->pressed == 0x200) {
                gResultWork->view++;
                request_bank_twelve_sound_by_event(4);
            }
            if (gResultWork->repeat & 2) {
                if (gResultWork->cursor == 3) {
                    if (gResultWork->playerCount > 0) {
                        request_bank_twelve_sound_by_event(2);
                        gResultWork->cursor = 0;
                    }
                } else {
                    request_bank_twelve_sound_by_event(2);
                    if (++gResultWork->cursor >= gResultWork->playerCount) {
                        gResultWork->cursor = 3;
                    }
                }
            } else if (gResultWork->repeat & 1) {
                if (gResultWork->cursor == 3) {
                    if (gResultWork->playerCount > 0) {
                        request_bank_twelve_sound_by_event(2);
                        gResultWork->cursor = gResultWork->playerCount - 1;
                    }
                } else {
                    request_bank_twelve_sound_by_event(2);
                    if (--gResultWork->cursor < 0) {
                        gResultWork->cursor = 3;
                    }
                }
            }
            if (D_008B90A3[0] == 0) {
                ResultScreen_DrawPlayersPage();
            } else {
                ResultScreen_DrawPlayersDifficulty();
            }
            break;
        case 1:
            if (gResultWork->pressed == 0x200) {
                gResultWork->view++;
                request_bank_twelve_sound_by_event(4);
            }
            ResultScreen_DrawStatsPage();
            break;
        case 2:
            if (gResultWork->pressed == 0x200) {
                gResultWork->view = 0;
                gResultWork->cursor = 3;
                request_bank_twelve_sound_by_event(4);
            }
            if (gResultWork->repeat & 2) {
                if (gResultWork->first + 8 < gResultWork->count) {
                    gResultWork->first++;
                    request_bank_twelve_sound_by_event(2);
                }
            } else if (gResultWork->repeat & 1) {
                if (gResultWork->first > 0) {
                    gResultWork->first--;
                    request_bank_twelve_sound_by_event(2);
                }
            }
            ResultScreen_DrawEventList();
            break;
        }
        break;
    case 2:
        break;
    case 3:
        if (--gResultWork->fadeFrames == 0) {
            gResultWork->fadeFrames = 10;
            gResultWork->step++;
            stop_three_stream_channels();
        }
        break;
    case 4:
        if (--gResultWork->fadeFrames == 0) {
            release_assets_by_key_range(0x2600, 5);
            gResultWork = NULL;
#ifdef VERSION_F1_US
            set_active_font_no_shadow(0);
#endif
            return 1;
        }
        break;
    }
    return 0;
}

/* Draws the first page of an online game's results: our name, the share of events found, the time with its rank, the
   facts and the points, with a mark on a new record; then how many more players the address book holds, and the other
   players: who they played, their ids and handles, and whether they are marked for the address book or in it already.
   File 1 only. */
void ResultScreen_DrawPlayersPage(void) {
    s32 i;
    TextPos *at;
    char *text;
    s32 j;
    u16 id;
    RankLetters rank;
    s32 x;
    s32 y;
    char buf[64];
    char **head;
    s32 n;
    Character *who;
    s32 k;

    rank = D_0023AAB8;
    ResultScreen_DrawFrame();
    ScreenSprites_Draw(D_006D9720, 5, 0xFF2006C0, 0);
    ScreenSprites_Draw(D_006D975C, 17, -1, 0);
    if (gGame.ownCharOut != 0) {
        ScreenSprites_Draw(D_006D9830, 1, -1, 0);
    } else {
        ScreenSprites_Draw(D_006D983C, 1, -1, 0);
    }
    ScreenSprites_Draw(D_006D9848, 2, -1, 0);
    ScreenSprites_Draw(D_006D98F0, 1, 0xFFB712FF, 0);
    ScreenSprites_Draw(D_006D98FC, 1, 0xFF2006C0, 0);
    for (i = 0; i < 3; i++) {
        if (gResultWork->cursor == i) {
            ResultScreen_DrawPictureCursor(i);
        } else {
            ScreenSprites_Draw(&D_006D98F0[i + 2], 1, 0xFF2006C0, 0);
        }
    }
    ScreenSprites_Draw(D_006D9950, 19, -1, 0);
    if (gResultWork->cursor == 3) {
        ResultScreen_DrawCursor();
    } else {
        ScreenSprites_Draw(D_006D9A40, 2, -1, 0);
    }
    if (gScoreRecords.bestTime != 0) {
        ScreenSprites_Draw(D_006D986C, 1, -1, 0);
    }
    if (gScoreRecords.bestPoints != 0) {
        ScreenSprites_Draw(D_006D9878, 1, -1, 0);
    }
    set_active_font_draw_order(-2);
    set_font_square_size(20);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(D_006D9524[0]);
    head = get_results_heading_group(0);
    at = D_006D98C0;
    set_active_font_cursor_xy(at[0].x, at[0].y);
    draw_text_at_cursor(head[0]);
    set_active_font_cursor_xy(at[1].x, at[1].y);
    draw_text_at_cursor(head[2]);
    set_active_font_cursor_xy(at[2].x, at[2].y);
    draw_text_at_cursor(head[3]);
    set_active_font_cursor_xy(at[3].x, at[3].y);
    draw_text_at_cursor(head[5]);
    x = at[4].x;
    y = at[4].y;
    at += 5;
    text = buf;
    sprintf(text, D_0070AAB8, D_0023AAA8);
    set_font_square_size(24);
    set_active_font_cursor_xy(x, y);
    draw_text_at_cursor(text);
    for (j = 0; j < 5; j++) {
        s32 x;
        s32 y;
        x = at->x;
        y = at->y;
        at++;
        set_font_square_size(20);
        set_active_font_packed_rgba(D_006D9520[0]);
        switch (j) {
        case 0:
            who = &gPlayers[gGame.playerNo];
            if (who->npcModel != 0) {
                id = NpcRecord_FindIndex((u16)((who->npcModel & 0xFFFF) - 1));
                if (id != 0x3E7) {
                    text = get_alternate_character_name(id);
                } else {
                    sprintf(text = buf, D_0070AAC0);
                }
            } else {
                text = get_scenario_name(who->character);
            }
            break;
        case 1:
            text = buf;
            sprintf(text, D_0070AAC8, (u8)func_0034D570());
            break;
        case 2:
            text = buf;
            sprintf(text, D_0070AAD0, rank.v[gScoreRecords.rank], gResultWork->hours,
                    gResultWork->minutes, gResultWork->seconds);
            if (gScoreRecords.bestTime != 0) {
                set_active_font_packed_rgba(D_006D9528[0]);
            }
            break;
        case 3:
            text = buf;
            sprintf(text, D_0070AAE8, D_0048AC10.fileCount);
            break;
        case 4:
            set_font_square_size(24);
            text = buf;
            sprintf(text, D_0070AAF0, gScoreRecords.points);
            if (gScoreRecords.bestPoints != 0) {
                set_active_font_packed_rgba(D_006D9528[0]);
            }
            break;
        }
        if (j != 6) {
            x -= strlen(text) * 10;
        }
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(text);
    }
    set_active_font_packed_rgba(D_006D9520[0]);
    set_font_square_size(18);
    x = D_0023AAB0;
    y = D_0023AAB2;
    n = gResultWork->freeEntries - gResultWork->entryCount;
    text = buf;
    if (n <= 0) {
        sprintf(text, D_0070AB00, n);
    } else {
        sprintf(text, D_0070AB20, n);
    }
#ifdef VERSION_F1_US
    x -= strlen(text) * 9;      /* the US line ends at x */
#endif
    set_active_font_cursor_xy(x, y);
    draw_text_at_cursor(text);
    at = D_006D9A90;
    set_active_font_packed_rgba(D_006D9520[0]);
    for (i = 0; i < 3; i++) {
        set_font_square_size(18);
        if (i >= gResultWork->playerCount) {
            x = at->x;
            y = at->y;
            at++;
            text = D_0023AAAC;
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(text);
            for (k = 0; k < 5; k++) {
                at++;
            }
        } else {
            x = at->x;
            y = at->y;
            at++;
            who = &gPlayers[gResultWork->playerNo[i]];
            if (who->npcModel != 0) {
                id = NpcRecord_FindIndex((u16)((who->npcModel & 0xFFFF) - 1));
                if (id != 0x3E7) {
                    text = get_alternate_character_name(id);
                } else {
                    sprintf(text = buf, D_0070AAC0);
                }
            } else {
                text = get_scenario_name(who->character);
            }
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(text);
            x = at->x;
            y = at->y;
            at++;
            text = gResultWork->nameB[i];
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(text);
            x = at->x;
            y = at->y;
            at++;
            text = gResultWork->nameA[i];
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(text);
            x = at->x;
            y = at->y;
            at++;
            text = buf;
            if (func_0034D0C0((DrawObjFull *)&gPlayers[gResultWork->playerNo[i]])) {
                sprintf(text, D_0070AB38);
            } else {
                sprintf(text, D_0070AB40);
            }
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(text);
            x = at->x;
            y = at->y;
            at++;
            if (gResultWork->entryBits & (1 << i)) {
                sprintf(buf, D_0070AB48);
                set_active_font_cursor_xy(x, y);
                draw_text_at_cursor(buf);
            }
            set_font_square_size(16);
            x = at->x;
            y = at->y;
            at++;
            text = buf;
            switch (gResultWork->entryState[i]) {
            case 0:
                sprintf(text, D_0070AB50);
                break;
            case 1:
                sprintf(text, D_0070AB58);
                break;
            case 2:
                sprintf(text, D_0070AB60);
                break;
            default:
                sprintf(text, D_0070AAC0);
                break;
            }
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(text);
        }
    }
    flSetRenderState(0x6C, 1);
}

/* Draws the first page of an online game's results as ResultScreen_DrawPlayersPage does, with a row more for the mode
   and the difficulty.
   File 1 only. */
void ResultScreen_DrawPlayersDifficulty(void) {
    s32 i;
    TextPos *at;
    char *text;
    s32 j;
    u16 id;
    RankLetters rank;
    s32 x;
    s32 y;
    char buf[64];
    char **head;
    s32 n;
    Character *who;
    s32 k;

    rank = D_0023AAC0;
    ResultScreen_DrawFrame();
    ScreenSprites_Draw(D_006D9AE0, 6, 0xFF2006C0, 0);
    ScreenSprites_Draw(D_006D9B28, 20, -1, 0);
    if (gGame.ownCharOut != 0) {
        ScreenSprites_Draw(D_006D9830, 1, -1, 0);
    } else {
        ScreenSprites_Draw(D_006D983C, 1, -1, 0);
    }
    ScreenSprites_Draw(D_006D9848, 2, -1, 0);
    ScreenSprites_Draw(D_006D98F0, 1, 0xFFB712FF, 0);
    ScreenSprites_Draw(D_006D98FC, 1, 0xFF2006C0, 0);
    ScreenSprites_Draw(D_006D9950, 1, 0xFF2006C0, 0);
    for (i = 0; i < 3; i++) {
        if (gResultWork->cursor == i) {
            ResultScreen_DrawPictureCursor(i);
        } else {
            ScreenSprites_Draw(&D_006D98F0[i + 2], 1, 0xFF2006C0, 0);
        }
    }
    ScreenSprites_Draw(D_006D9950, 19, -1, 0);
    if (gResultWork->cursor == 3) {
        ResultScreen_DrawCursor();
    } else {
        ScreenSprites_Draw(D_006D9A40, 2, -1, 0);
    }
    if (gScoreRecords.bestTime != 0) {
        ScreenSprites_Draw(D_006D9890, 1, -1, 0);
    }
    if (gScoreRecords.bestPoints != 0) {
        ScreenSprites_Draw(D_006D989C, 1, -1, 0);
    }
    set_active_font_draw_order(-2);
    set_font_square_size(20);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(D_006D9524[0]);
    head = get_results_heading_group(0);
    at = D_006D9C20;
    set_active_font_cursor_xy(at[0].x, at[0].y);
    draw_text_at_cursor(head[0]);
    set_active_font_cursor_xy(at[1].x, at[1].y);
    draw_text_at_cursor(head[1]);
    set_active_font_cursor_xy(at[2].x, at[2].y);
    draw_text_at_cursor(head[2]);
    set_active_font_cursor_xy(at[3].x, at[3].y);
    draw_text_at_cursor(head[3]);
    set_active_font_cursor_xy(at[4].x, at[4].y);
    draw_text_at_cursor(head[5]);
    x = at[5].x;
    y = at[5].y;
    at += 6;
    text = buf;
    sprintf(text, D_0070AAB8, D_0023AAA8);
    set_font_square_size(24);
    set_active_font_cursor_xy(x, y);
    draw_text_at_cursor(text);
    for (j = 0; j < 6; j++) {
        s32 x;
        s32 y;
        x = at->x;
        y = at->y;
        at++;
        set_font_square_size(20);
        set_active_font_packed_rgba(D_006D9520[0]);
        switch (j) {
        case 0:
            who = &gPlayers[gGame.playerNo];
            if (who->npcModel != 0) {
                id = NpcRecord_FindIndex((u16)((who->npcModel & 0xFFFF) - 1));
                if (id != 0x3E7) {
                    text = get_alternate_character_name(id);
                } else {
                    sprintf(text = buf, D_0070AAC0);
                }
            } else {
                text = get_scenario_name(who->character);
            }
            break;
        case 1:
            text = get_mode_and_difficulty_label(gGameDifficulty[0] + 10);
            break;
        case 2:
            text = buf;
            sprintf(text, D_0070AAC8, (u8)func_0034D570());
            break;
        case 3:
            text = buf;
            sprintf(text, D_0070AAD0, rank.v[gScoreRecords.rank], gResultWork->hours,
                    gResultWork->minutes, gResultWork->seconds);
            if (gScoreRecords.bestTime != 0) {
                set_active_font_packed_rgba(D_006D9528[0]);
            }
            break;
        case 4:
            text = buf;
            sprintf(text, D_0070AAE8, D_0048AC10.fileCount);
            break;
        case 5:
            set_font_square_size(24);
            text = buf;
            sprintf(text, D_0070AB68, gScoreRecords.points);
            if (gScoreRecords.bestPoints != 0) {
                set_active_font_packed_rgba(D_006D9528[0]);
            }
            break;
        }
        if (j != 6) {
            x -= strlen(text) * 10;
        }
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(text);
    }
    set_active_font_packed_rgba(D_006D9520[0]);
    set_font_square_size(18);
    x = D_0023AAB0;
    y = D_0023AAB2;
    n = gResultWork->freeEntries - gResultWork->entryCount;
    text = buf;
    if (n <= 0) {
        sprintf(text, D_0070AB00, n);
    } else {
        sprintf(text, D_0070AB20, n);
    }
#ifdef VERSION_F1_US
    x -= strlen(text) * 9;      /* the US line ends at x */
#endif
    set_active_font_cursor_xy(x, y);
    draw_text_at_cursor(text);
    at = D_006D9A90;
    set_active_font_packed_rgba(D_006D9520[0]);
    for (i = 0; i < 3; i++) {
        set_font_square_size(18);
        if (i >= gResultWork->playerCount) {
            x = at->x;
            y = at->y;
            at++;
            text = D_0023AAAC;
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(text);
            for (k = 0; k < 5; k++) {
                at++;
            }
        } else {
            x = at->x;
            y = at->y;
            at++;
            who = &gPlayers[gResultWork->playerNo[i]];
            if (who->npcModel != 0) {
                id = NpcRecord_FindIndex((u16)((who->npcModel & 0xFFFF) - 1));
                if (id != 0x3E7) {
                    text = get_alternate_character_name(id);
                } else {
                    sprintf(text = buf, D_0070AAC0);
                }
            } else {
                text = get_scenario_name(who->character);
            }
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(text);
            x = at->x;
            y = at->y;
            at++;
            text = gResultWork->nameB[i];
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(text);
            x = at->x;
            y = at->y;
            at++;
            text = gResultWork->nameA[i];
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(text);
            x = at->x;
            y = at->y;
            at++;
            text = buf;
            if (func_0034D0C0((DrawObjFull *)&gPlayers[gResultWork->playerNo[i]])) {
                sprintf(text, D_0070AB38);
            } else {
                sprintf(text, D_0070AB40);
            }
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(text);
            x = at->x;
            y = at->y;
            at++;
            if (gResultWork->entryBits & (1 << i)) {
                sprintf(buf, D_0070AB48);
                set_active_font_cursor_xy(x, y);
                draw_text_at_cursor(buf);
            }
            set_font_square_size(16);
            x = at->x;
            y = at->y;
            at++;
            text = buf;
            switch (gResultWork->entryState[i]) {
            case 0:
                sprintf(text, D_0070AB50);
                break;
            case 1:
                sprintf(text, D_0070AB58);
                break;
            case 2:
                sprintf(text, D_0070AB60);
                break;
            default:
                sprintf(text, D_0070AAC0);
                break;
            }
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(text);
        }
    }
    flSetRenderState(0x6C, 1);
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

ScreenSprite D_006D9720[22] = {
    { 101, 0, 0, 71, 107, 403, 16 },
    { 101, 0, 0, 71, 131, 403, 16 },
    { 101, 0, 0, 71, 155, 403, 16 },
    { 101, 0, 0, 71, 179, 403, 16 },
    { 101, 0, 0, 191, 203, 377, 24 },
    { 27, 0, 0, 64, 104, 16, 24 },
    { 29, 0, 0, 80, 104, 384, 24 },
    { 28, 0, 0, 464, 104, 16, 24 },
    { 27, 0, 0, 64, 128, 16, 24 },
    { 29, 0, 0, 80, 128, 384, 24 },
    { 28, 0, 0, 464, 128, 16, 24 },
    { 27, 0, 0, 64, 152, 16, 24 },
    { 29, 0, 0, 80, 152, 384, 24 },
    { 28, 0, 0, 464, 152, 16, 24 },
    { 27, 0, 0, 64, 176, 16, 24 },
    { 29, 0, 0, 80, 176, 384, 24 },
    { 28, 0, 0, 464, 176, 16, 24 },
    { 23, 0, 0, 184, 200, 16, 32 },
    { 25, 0, 0, 200, 200, 360, 32 },
    { 24, 0, 0, 560, 200, 16, 32 },
    { 11, 0, 0, 516, 26, 17, 24 },
    { 15, 0, 0, 516, 26, 35, 24 },
};

ScreenSprite D_006D9830[8] = {
    { 18, 0, 0, 444, 30, 56, 16 },
    { 19, 0, 0, 444, 30, 56, 16 },
    { 10, 0, 0, 48, 400, 123, 16 },
    { 8, 0, 0, 184, 400, 70, 16 },
    { 86, 0, 0, 482, 130, 40, 16 },
    { 86, 0, 0, 482, 154, 40, 16 },
    { 86, 0, 0, 520, 209, 40, 16 },
    { 86, 0, 0, 482, 148, 40, 16 },
};

ScreenSprite D_006D9890[4] = {
    { 86, 0, 0, 482, 172, 40, 16 },
    { 86, 0, 0, 520, 232, 40, 16 },
    { 0, 1, 0, 0, 0, 640, 448 },
    { 0, 0, 0, 0, 0, 0, 0 },
};

TextPos D_006D98C0[4] = {
    { 80, 106 },
    { 80, 129 },
    { 80, 154 },
    { 80, 178 },
};

ScreenSprite D_006D98F0[8] = {
    { 118, 0, 0, 71, 268, 106, 16 },
    { 101, 0, 0, 71, 292, 498, 16 },
    { 101, 0, 0, 71, 317, 498, 16 },
    { 101, 0, 0, 71, 340, 498, 16 },
    { 101, 0, 0, 71, 364, 498, 16 },
    { 102, 0, 0, 71, 317, 498, 16 },
    { 102, 0, 0, 71, 340, 498, 16 },
    { 102, 0, 0, 71, 364, 498, 16 },
};

ScreenSprite D_006D9950[20] = {
    { 33, 0, 0, 64, 264, 120, 24 },
    { 27, 0, 0, 64, 288, 16, 24 },
    { 28, 0, 0, 560, 288, 16, 24 },
    { 25, 0, 0, 80, 288, 480, 24 },
    { 27, 0, 0, 64, 312, 16, 24 },
    { 28, 0, 0, 560, 312, 16, 24 },
    { 25, 0, 0, 80, 312, 480, 24 },
    { 27, 0, 0, 64, 336, 16, 24 },
    { 28, 0, 0, 560, 336, 16, 24 },
    { 25, 0, 0, 80, 336, 480, 24 },
    { 27, 0, 0, 64, 360, 16, 24 },
    { 28, 0, 0, 560, 360, 16, 24 },
    { 25, 0, 0, 80, 360, 480, 24 },
    { 69, 0, 0, 90, 268, 61, 16 },
    { 76, 0, 0, 80, 292, 76, 16 },
    { 71, 0, 0, 176, 292, 20, 16 },
    { 65, 0, 0, 328, 292, 19, 16 },
    { 67, 0, 0, 400, 292, 36, 16 },
    { 68, 0, 0, 464, 292, 45, 16 },
    { 0, 0, 0, 0, 0, 0, 0 },
};

ScreenSprite D_006D9A40[2] = {
    { 109, 0, 0, 432, 396, 160, 32 },
    { 16, 0, 0, 455, 400, 112, 24 },
};

TextPos D_006D9A90[20] = {
    { 80, 316 },
    { 176, 316 },
    { 328, 316 },
    { 400, 316 },
    { 480, 316 },
    { 512, 317 },
    { 80, 340 },
    { 176, 340 },
    { 328, 340 },
    { 400, 340 },
    { 480, 340 },
    { 512, 341 },
    { 80, 364 },
    { 176, 364 },
    { 328, 364 },
    { 400, 364 },
    { 480, 364 },
    { 512, 365 },
    { 0, 0 },
    { 0, 0 },
};

ScreenSprite D_006D9AE0[26] = {
    { 101, 0, 0, 71, 100, 403, 16 },
    { 101, 0, 0, 71, 124, 403, 16 },
    { 101, 0, 0, 71, 148, 403, 16 },
    { 101, 0, 0, 71, 172, 403, 16 },
    { 101, 0, 0, 71, 196, 403, 16 },
    { 101, 0, 0, 191, 227, 377, 24 },
    { 27, 0, 0, 64, 96, 16, 24 },
    { 29, 0, 0, 80, 96, 384, 24 },
    { 28, 0, 0, 464, 96, 16, 24 },
    { 27, 0, 0, 64, 120, 16, 24 },
    { 29, 0, 0, 80, 120, 384, 24 },
    { 28, 0, 0, 464, 120, 16, 24 },
    { 27, 0, 0, 64, 144, 16, 24 },
    { 29, 0, 0, 80, 144, 384, 24 },
    { 28, 0, 0, 464, 144, 16, 24 },
    { 27, 0, 0, 64, 168, 16, 24 },
    { 29, 0, 0, 80, 168, 384, 24 },
    { 28, 0, 0, 464, 168, 16, 24 },
    { 27, 0, 0, 64, 192, 16, 24 },
    { 29, 0, 0, 80, 192, 384, 24 },
    { 28, 0, 0, 464, 192, 16, 24 },
    { 23, 0, 0, 184, 224, 16, 32 },
    { 25, 0, 0, 200, 224, 360, 32 },
    { 24, 0, 0, 560, 224, 16, 32 },
    { 11, 0, 0, 516, 26, 17, 24 },
    { 15, 0, 0, 516, 26, 35, 24 },
};

TextPos D_006D9C20[4] = {
    { 80, 98 },
    { 80, 122 },
    { 80, 146 },
    { 80, 170 },
};

char D_0070AAC0[16] = {
    0, 0, 0, 0, 0, 0, 0, 0, 37, 100, -127, -109, 0, 0, 0, 0,
};

char D_0070AAD0[24] = "RANK %c  %02d:%02d:%02d";

char D_0070AAE8[] = "%d";

char D_0070AAF0[16] = "%d pts.";

char D_0070AB00[32] = "\202\261\202\352\210\310\217\343\223o\230^\202\305\202\253\202\334\202\271\202\361";

char D_0070AB20[24] = "\214\343%3d\220l\223o\230^\202\305\202\253\202\334\202\267";

char D_0070AB38[] = "ALIVE";

char D_0070AB40[16] = {
    68, 69, 65, 68, 0, 0, 0, 0, -127, 89, 0, 0, 0, 0, 0, 0,
};

char D_0070AB50[16] = {
    -106, -94, -109, 111, -104, 94, 0, 0, -109, 111, -104, 94, -115, -49, 0, 0,
};

char D_0070AB60[16] = {
    72, 78, -107, -49, -115, 88, 0, 0, 37, 100, 112, 116, 115, 46, 0, 0,
};
