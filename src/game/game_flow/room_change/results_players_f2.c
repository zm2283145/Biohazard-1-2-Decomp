// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > game flow > room change > results_players_f2.c */
/* File 2's results screen after an online game: the page of the players, and the function that runs all its pages. The
   drawing is called from ResultScreen_Update (results_f2.c), a render callback. */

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
extern u8 D_00308076[];
extern u8 D_003065A1[];
extern s8 D_003065A7[];
extern u8 D_00306659[];
extern u8 D_00308075[];
extern u8 D_00308076[];
extern u8 D_00311D55[];
extern u8 D_00361810[];
extern u8 D_0038AE15[];
extern u8 D_00389696[];
extern u8 D_0048AE10[];
extern u8 D_0048AEA3[];
extern u8 D_0048AEA5[];
extern u8 D_00490C24[];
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
extern s8 D_0086BD53[];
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

/* Makes the first note still to show the one that is drawn.
   match: macros, not functions: the original has these written out each time, with the caller's own counter. */
#define FIND_NOTE()                                     \
    for (i = 0; i < 16; i++) {                          \
        if (gResultWork->notes[i] != -1) {              \
            gResultWork->noteIndex = i;                 \
            break;                                      \
        }                                               \
    }

/* Leaves the pages: for the notes, when there are any, and else for the end; keeps the players that were marked. */
#define CLOSE_PAGES()                                                           \
    request_bank_twelve_sound_by_event(3);                                      \
    if (gResultWork->noteCount == 0) {                                          \
        gResultWork->step = 3;                                                  \
    } else {                                                                    \
        gResultWork->step++;                                                    \
        gResultWork->view = 0;                                                  \
        FIND_NOTE();                                                            \
    }                                                                           \
    gResultWork->fadeFrames = 10;                                               \
    configure_stream_channel_level_ramp(0, 0, 10);                              \
    for (i = 0; i < 3; i++) {                                                   \
        if (gResultWork->entryBits & (1 << i)) {                                \
            func_007D6E40(gPlayers[gResultWork->playerNo[i]].character);          \
        }                                                                       \
    }

ScreenSprite D_006D98A8[1] = {
    { 0, 1, 0, 0, 0, 640, 448 },
};

u32 D_0071BC00[8] = {
    0x00C20050U, 0x00E400C8U, 0x006201D0U, 0x007A01D0U, 0x009201D0U, 0x00AA01D0U, 0x00C201D0U, 0x00E401F0U,
};

/* Runs an online game's results screen, a step a call: 0 sets the work up (time, events, players) and starts the
   music and the drawing; 1 runs the pages (players, stats, events) by the pad, marks players for the address book,
   and closes after ten minutes without a button; 2 shows the notes found one after the other; 3 and 4 fade out and
   release the pictures. Returns 1 when it is over.
   File 2 only. */
s32 ResultScreen_RunOnline(void) {
    s32 i;
    s32 n;
    s32 t;
    u16 others;
    Character *who;

    gResultWork->pressed = gMenuPad.pressed;
    gResultWork->repeat = D_003063F8[0];
    switch (gResultWork->step) {
    case 0:
        n = func_0034E4B0(gOptions.scenario);
        if (n == -1) {
            n = 0;
        }
        gResultWork->page = n;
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
        gResultWork->freeEntries = func_007D6D60();
        others = 0;
        for (i = 0; i < 4; i++) {
            who = &gPlayers[i];
            if (who->active != 0) {
                if (gGame.playerNo == who->kind) {
                    func_007D6A40((s8)who->character, who->npcModel, gResultWork->lineB,
                                               gResultWork->lineA);
                } else {
                    func_007D6A40((s8)who->character, who->npcModel, gResultWork->nameA[others],
                                               gResultWork->nameB[others]);
                    gResultWork->playerNo[others] = i;
                    gResultWork->entryState[others] = func_007D6DA0(gResultWork->nameA[others],
                                                                          gResultWork->nameB[others]);
                    others++;
                }
            }
        }
        gResultWork->noteCount = 0;
        gResultWork->noteIndex = 0;
        for (i = 0; i < 16; i++) {
            gResultWork->notes[i] = -1;
        }
        for (i = 0; i < 16; i++) {
            if (gScoreRecords.notes & (1 << i)) {
                gResultWork->notes[i] = 1;
                gResultWork->noteCount++;
            }
        }
        gResultWork->playerCount = others;
        if (gOptions.scenario == SCENARIO_END_OF_THE_ROAD) {
            request_stream_or_prior_transition(0, 10, 0);
        } else {
            request_stream_or_prior_transition(0, 9, 0);
        }
        gResultWork->step++;
        gResultWork->cursor = 3;
        gResultWork->holdFrames = 30;
        gResultWork->idleFrames = 0;
        register_unique_render_callback_up(ResultScreen_Update);
        break;
    case 1:
        if (gResultWork->holdFrames > 0) {
            gResultWork->holdFrames--;
        }
        if (gResultWork->pressed != 0 || gResultWork->repeat != 0) {
            gResultWork->idleFrames = 0;
            if (gResultWork->pressed == 0x20) {
                if (gResultWork->view != 0 || gResultWork->cursor == 3) {
                    if (gResultWork->holdFrames <= 0) {
                        CLOSE_PAGES();
                        break;
                    }
                } else if (gResultWork->entryBits & (1 << gResultWork->cursor)) {
                    request_bank_twelve_sound_by_event(6);
                    gResultWork->entryBits &= ~(1 << gResultWork->cursor);
                    ResultScreen_CountEntries();
                } else if (gResultWork->entryState[gResultWork->cursor] == 0 && gResultWork->freeEntries > 0
                           && gResultWork->entryCount < gResultWork->freeEntries) {
                    request_bank_twelve_sound_by_event(3);
                    gResultWork->entryBits |= 1 << gResultWork->cursor;
                    ResultScreen_CountEntries();
                }
            }
        } else if (++gResultWork->idleFrames >= 18000) {
            CLOSE_PAGES();
            break;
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
            break;
        case 1:
            if (gResultWork->pressed == 0x200) {
                gResultWork->view++;
                request_bank_twelve_sound_by_event(4);
            }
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
            break;
        }
        break;
    case 2:
        switch (gResultWork->view) {
        case 0:
            if (--gResultWork->fadeFrames <= 0) {
                gResultWork->view++;
                if (gResultWork->noteCount > 1) {
                    request_bank_twelve_sound_by_event(1);
                } else {
                    request_bank_twelve_sound_by_event(0);
                }
            }
            break;
        case 1:
            if (gResultWork->pressed == 0x20) {
                gResultWork->view++;
                gResultWork->fadeFrames = 10;
                request_bank_twelve_sound_by_event(3);
            }
            break;
        case 2:
            if (--gResultWork->fadeFrames <= 0) {
                gResultWork->notes[gResultWork->noteIndex] = -1;
                FIND_NOTE();
                gResultWork->noteCount--;
                if (gResultWork->noteCount == 0) {
                    gResultWork->step = 3;
                    gResultWork->fadeFrames = 10;
                    stop_three_stream_channels();
                } else {
                    gResultWork->view = 0;
                    gResultWork->fadeFrames = 0;
                }
            }
            break;
        }
        break;
    case 3:
        if (--gResultWork->fadeFrames == 0) {
            unregister_render_callback(ResultScreen_Update);
            gResultWork->fadeFrames = 10;
            gResultWork->step++;
            stop_three_stream_channels();
        }
        break;
    case 4:
        if (--gResultWork->fadeFrames == 0) {
            release_assets_by_key_range(0x2600, 5);
            gResultWork = NULL;
            return 1;
        }
        break;
    }
    return 0;
}

/* Draws the first page of an online game's results: our name, the mode and difficulty, the share of events found,
   the time with its rank, the facts and the points, with a mark on a new record; then how many more players the
   address book holds, and the other players: who they played, their ids and handles, and whether they are marked
   for the address book or in it already.
   File 2 only. */
void ResultScreen_DrawPlayersDifficulty(void) {
    s32 i;
    char **words;
    char *text;
    TextPos *at;
    u16 id;
    s32 k;
    RankLetters rank;
    s32 x;
    s32 y;
    char buf[64];
    char part[64];
    char **head;
    Character *who;
    s32 j;

    rank = D_00249AB8;
    ResultScreen_DrawFrame();
    ScreenSprites_Draw(D_0071BAB0, 6, 0xFF2006C0, 0);
    ScreenSprites_Draw(D_0071BAF8, 20, -1, 0);
    if (gGame.ownCharOut != 0) {
        ScreenSprites_Draw(D_0071B830, 1, -1, 0);
    } else {
        ScreenSprites_Draw(D_0071B83C, 1, -1, 0);
    }
    ScreenSprites_Draw(D_0071B848, 2, -1, 0);
    ScreenSprites_Draw(D_006D98F0, 1, 0xFFB712FF, 0);
    ScreenSprites_Draw(D_0071B8CC, 1, 0xFF2006C0, 0);
    ScreenSprites_Draw(D_0071B920, 1, 0xFF2006C0, 0);
    for (i = 0; i < 3; i++) {
        if (gResultWork->cursor == i) {
            ResultScreen_DrawPictureCursor(i);
        } else {
            ScreenSprites_Draw(&D_006D98F0[i + 2], 1, 0xFF2006C0, 0);
        }
    }
    ScreenSprites_Draw(D_0071B920, 19, -1, 0);
    if (gResultWork->cursor == 3) {
        ResultScreen_DrawCursor();
    } else {
        ScreenSprites_Draw(D_0071BA10, 2, -1, 0);
    }
    if (gScoreRecords.bestTime != 0) {
        ScreenSprites_Draw(D_0071B890, 1, -1, 0);
    }
    if (gScoreRecords.bestPoints != 0) {
        ScreenSprites_Draw(D_0071B89C, 1, -1, 0);
    }
    set_active_font_draw_order(-2);
    set_font_square_size(20);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(D_0071B674[0]);
    head = get_results_heading_group(0);
    at = D_0071BBF0;
    set_active_font_cursor_xy(at[0].x, at[0].y);
    draw_text_at_cursor(head[0]);
    set_active_font_cursor_xy(at[1].x, at[1].y);
    draw_text_at_cursor(head[1]);
    set_active_font_cursor_xy(at[2].x, at[2].y);
    draw_text_at_cursor(head[2]);
    set_active_font_cursor_xy(at[3].x, at[3].y);
    draw_text_at_cursor(head[3]);
    head = get_results_heading_group(0);
    set_active_font_cursor_xy(at[4].x, at[4].y);
    if (gResultWork->page >= 6 && gResultWork->page < 9) {
        draw_text_at_cursor(head[13]);
    } else if (gResultWork->page < 6) {
        draw_text_at_cursor(head[5]);
    }
    head = get_results_heading_group(0);
    words = func_001C1AA0(0);
    x = at[5].x;
    y = at[5].y;
    at += 6;
    set_font_square_size(24);
    set_active_font_cursor_xy(x, y);
    draw_text_at_cursor(words[19]);
    for (j = 0; j < 6; j++) {
        x = at->x;
        y = at->y;
        at++;
        set_font_square_size(20);
        set_active_font_packed_rgba(D_0071B670[0]);
        switch (j) {
        case 0:
            who = &gPlayers[gGame.playerNo];
            if (who->npcModel != 0) {
                id = NpcRecord_FindIndex((u16)((who->npcModel & 0xFFFF) - 1));
                if (id != 0x3E7) {
                    text = get_alternate_character_name(id);
                    if (text == NULL) {
                        buf[0] = 0;
                    } else {
                        strcpy(buf, text);
                    }
                } else {
                    buf[0] = 0;
                }
            } else {
                strcpy(buf, get_scenario_name(who->character));
            }
            break;
        case 1:
            strcpy(buf, get_mode_and_difficulty_label(gGameDifficulty[0] + 10));
            break;
        case 2:
            if (gOptions.language == 0) {
                sprintf(buf, D_007525B0, func_00350C40());
            } else {
                sprintf(buf, D_007525B8, func_00350C40());
            }
            break;
        case 3:
            sprintf(buf, D_007525C0, words[21], rank.v[gScoreRecords.rank], gResultWork->hours,
                    gResultWork->minutes, gResultWork->seconds);
            if (gScoreRecords.bestTime != 0) {
                set_active_font_packed_rgba(D_0071B678[0]);
            }
            break;
        case 4:
            if (gResultWork->page >= 6 && gResultWork->page < 9) {
                sprintf(buf, D_007525D8, D_0048AC10.points[gGame.playerNo]);
            } else if (gResultWork->page < 6) {
                sprintf(buf, D_007525D8, D_0048AC10.fileCount);
            } else {
                buf[0] = 0;
            }
            break;
        case 5:
            set_font_square_size(24);
            sprintf(buf, D_007525E8, gScoreRecords.points, head[11]);
            if (gScoreRecords.bestPoints != 0) {
                set_active_font_packed_rgba(D_0071B678[0]);
            }
            break;
        }
        if (j != 6) {
            x -= measure_text_width((u8 *)buf) * 10;
        }
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(buf);
    }
    set_active_font_packed_rgba(D_0071B670[0]);
    set_font_square_size(18);
    x = D_00249AA8;
    y = D_00249AAA;
    if (gResultWork->freeEntries - gResultWork->entryCount <= 0) {
        strcpy(buf, words[14]);
    } else {
        strcpy(part, words[15]);
        text = strchr(part, '<');
        if (text != NULL) {
            *text = 0;
        }
        sprintf(buf, D_007525E0, part, gResultWork->freeEntries - gResultWork->entryCount);
        strcpy(part, words[15]);
        text = strchr(part, '<');
        if (text != NULL) {
            text += 3;
        }
        strcat(buf, text);
    }
    x -= measure_text_width((u8 *)buf) * 9;
    set_active_font_cursor_xy(x, y);
    draw_text_at_cursor(buf);
    at = D_0071BA60;
    set_active_font_packed_rgba(D_0071B670[0]);
    for (i = 0; i < 3; i++) {
        set_font_square_size(18);
        if (i >= gResultWork->playerCount) {
            x = at->x;
            y = at->y;
            at++;
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(words[20]);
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
                    if (text == NULL) {
                        buf[0] = 0;
                    } else {
                        strcpy(buf, text);
                    }
                } else {
                    buf[0] = 0;
                }
            } else {
                strcpy(buf, get_scenario_name(who->character));
            }
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(buf);
            x = at->x;
            y = at->y;
            at++;
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(gResultWork->nameB[i]);
            x = at->x;
            y = at->y;
            at++;
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(gResultWork->nameA[i]);
            x = at->x;
            y = at->y;
            at++;
            set_active_font_cursor_xy(x, y);
            if (func_00350710((DrawObjFull *)&gPlayers[gResultWork->playerNo[i]])) {
                draw_text_at_cursor(words[22]);
            } else {
                draw_text_at_cursor(words[23]);
            }
            x = at->x;
            y = at->y;
            at++;
            if (gResultWork->entryBits & (1 << i)) {
                set_active_font_cursor_xy(x, y);
                draw_text_at_cursor(words[24]);
            }
            set_font_square_size(16);
            x = at->x;
            y = at->y;
            at++;
            switch (gResultWork->entryState[i]) {
            case 0:
                strcpy(buf, words[16]);
                break;
            case 1:
                strcpy(buf, words[17]);
                break;
            case 2:
                strcpy(buf, words[18]);
                break;
            default:
                buf[0] = 0;
                break;
            }
            set_active_font_cursor_xy(x, y);
            draw_text_at_cursor(buf);
        }
    }
    flSetRenderState(0x6C, 1);
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

u32 gResultTextColor[1] = {
    0x80ffffff,
};

u32 gResultHeadingColor[1] = {
    0x80ffcab3,
};

u32 gResultRecordColor[2] = {
    0x8000ff1e, 0x80444444,
};

ScreenSprite gPlayersPageMarkOn[10] = {
    { 18, 0, 0, 429, 30, 70, 16 },
    { 19, 0, 0, 429, 30, 70, 16 },
    { 10, 0, 0, 48, 400, 123, 16 },
    { 8, 0, 0, 184, 400, 70, 16 },
    { 86, 0, 0, 482, 130, 40, 16 },
    { 86, 0, 0, 482, 154, 40, 16 },
    { 86, 0, 0, 520, 209, 40, 16 },
    { 86, 0, 0, 482, 148, 40, 16 },
    { 86, 0, 0, 482, 172, 40, 16 },
    { 86, 0, 0, 520, 232, 40, 16 },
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

ScreenSprite gPlayersListBoxes[19] = {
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
};

ScreenSprite gPlayersPageButton[2] = {
    { 109, 0, 0, 432, 396, 160, 32 },
    { 16, 0, 0, 455, 400, 112, 24 },
};

TextPos gPlayersListTextPos[18] = {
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
};

TextPos D_0071BBF0[4] = {
    { 80, 98 },
    { 80, 122 },
    { 80, 146 },
    { 80, 170 },
};

char gPlayersPagePercentWideFmt[] = "%d\201\223";

char gPlayersPagePercentFmt[] = "%d%%";

char gPlayersListRoomFmt[] = "%s%d";

char gPlayersModePagePointsFmt[] = "%d%s";

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

ScreenSprite gPlayersModePageRows[26] = {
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

char gPlayersPageTimeFmt[24] = "%s %c  %02d:%02d:%02d";

char gPlayersPageNumberFmt[] = "%d";
