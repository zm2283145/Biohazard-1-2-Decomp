// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | menus > title screen > title_f2.c */
/* DEMO.BIN, File 2: its own title screen functions that compile from the C of File 1's in
   src/menus/title_screen/title.c,
   renamed and pointed at File 2's own callees. The declarations and notes below are that file's. */
#include "common.h"
#include "menu_ver.h"
#include "demoui.h"
#include "src/menus/title_screen/f2_title_decls.h"

/* File 2's Menu_StartMovieIfEnabled: starts the main menu's background movie loop (Movie_StartOptionsLoop)
   unless feature 0xE is disabled.
   File 2 only. */
void func_0054FAD0(void) {
    if (disabled_feature_query_zero(0xE) == 0) {
        Movie_StartOptionsLoop();
    }
}

/* A screen's task step: step 0 clears the effect work and sets the screen up (func_00551840), step 1 runs it every
   frame (func_00552660). The same shape as the select screen's load_then_run_select_screen.
   File 2 only. */
void func_00550C20(TitleWork *w) {
    switch (w->step) {
    case 0:
        clear_frame_callbacks();
        func_00551840(w);
        w->step++;
        break;
    case 1:
        func_00552660(w);
        break;
    }
}

/* A task step like func_00550C20's for another screen: step 0 sets it up (func_0055BAE0), step 1
   runs it every frame (func_0055BC70).
   File 2 only. */
void func_00550C90(TitleWork *w) {
    switch (w->step) {
    case 0:
        clear_frame_callbacks();
        func_0055BAE0(w);
        w->step++;
        break;
    case 1:
        func_0055BC70(w);
        break;
    }
}

/* The select screen, every frame: reads the pad, goes back to the title after 9000 idle frames, runs the step the
   screen is on (set-up, the scenario, character, partner, mode and difficulty steps, leaving) and restarts the
   background movie when it has run its length.
   File 2 only. */
void func_00552660(TitleWork *w) {
    SelectWork *s = *(SelectWork **)&D_0024B080;

    s->held = D_003063E8[0];
    s->pressed = gMenuPad.pressed;
    s->nav = (u16)D_003063F8[0] | s->pressed;
    if (s->state >= 8 && s->state < 16) {
        s->idle++;
        if (s->held != 0) {
            s->idle = 0;
        }
        if (s->idle >= 9000) {
            request_bank_twelve_sound_by_event(1);
            s->state = 20;
            s->sel = 0;
            s->sub = 0;
#ifdef VERSION_F2_PAL
            clear_frame_callbacks();
#endif
        }
    }
    switch (s->state) {
    case 0:
        Frame_RunSystemFrames(3);
        AreaFade_ResetAndClearPause();
        if (D_00306659[0] == 3) {
            D_00306659[0] = 0;
            if (!(gBootInfo.flags & 1)) {
                gSaveJustLoaded[0] = 0;
                gBootInfo.resume = 0;
            }
            s->state = 6;
        } else if (gBootInfo.flags & 1) {
            s->state = 6;
        } else {
            gSaveJustLoaded[0] = 0;
            AreaFade_Start(10);
            s->timer = 10;
            s->state++;
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        s->state = 5;
        s->sel = 0;
        AreaFade_Start(9);
        s->timer = 10;
        break;
    case 5:
        if (--s->timer == 0) {
            s->state = 6;
        }
        break;
    case 6:
        func_00551980(w);
        D_002F88D1[0] = s->unk8550;
        gBootInfo.flags = s->unk8554;
        load_event_list_to_addr(D_003137FC[0] + 0x33F000);
        s->state++;
        s->sel = 0;
        if (disabled_feature_query_zero(0xE) != 0) {
            s->timer = 1;
        } else {
            s->timer = 0x96;
            func_34DB10();
            s->moviePlaying = 1;
        }
        break;
    case 7:
        s->timer--;
        if (Movie_GetState() == 2 || s->timer <= 0) {
            s->timer = 0;
            s->state++;
            request_stream_or_prior_transition(0, 0, 0);
        }
        AreaFade_Start(8);
        break;
    case 8:
        f2_func_00552CF0(w, s);
        break;
    case 9:
        func_00553C30(w, s);
        break;
    case 10:
        func_005562C0(w, s);
        break;
    case 11:
        step_main_menu_list((ModeListTask *)w, (ModeListWork *)s);
        break;
    case 12:
        func_00558430((ModeListTask *)w, (ModeListWork *)s);
        break;
    case 13:
        func_00558970((ModeListTask *)w, (ModeListWork *)s);
        break;
    case 15:
        func_00559050(w, s);
        break;
    case 20:
        s->state++;
        s->timer2 = 0x14;
        configure_stream_channel_level_ramp(0, 0, 0x14);
        AreaFade_Start(7);
        break;
    case 21:
        Movie_Destroy();
        s->timer2 = 10;
        s->state++;
        break;
    case 22:
        if (--s->timer2 == 0) {
            func_00552C80(w);
            return_to_main_menu(w);
            return;
        }
        return;
    }
    if (w->launch != 1 && s->state >= 8 && s->state < 16 && s->moviePlaying != 0) {
        s->movieTimer++;
        switch (s->movieStep) {
        case 0:
            if (s->movieTimer >= 0x1A5E0) {
                Movie_Destroy();
                s->moviePlaying = 2;
                s->movieStep = 1;
            }
            break;
        case 1:
            if (s->movieTimer >= 0x1A5EA) {
                func_34DB10();
                s->moviePlaying = 1;
                s->movieTimer = 0;
                s->movieStep = 0;
            }
            break;
        }
    }
}

/* Where the 0x23 shown entries go: x, y, width and height. */
s16 D_005593B0[35] = {
    112, 392, 554, 716, 800, 800, 800, 800, 800, 800, 800, 800,
    800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800,
    800, 800, 800, 800, 800, 800, 800, 800, 800, -220, -66,
};
s16 D_00559400[35] = {
    80, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156,
    156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156,
    156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156,
};
s16 D_00559450[35] = {
    256, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154,
    154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154,
    154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154,
};
s16 D_005594A0[35] = {
    192, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116,
    116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116,
    116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116,
};

static void func_0055A1B0(SelectWork *w);
/* Select step 8: choose a scenario on the wheel. File 2's twin of run_scenario_step: it draws through a render
   callback (func_00553420) instead of after each step, and its item list has a second page (state 6) for the
   scenarios func_34E530 does not refuse.
   File 2 only. */
void f2_func_00552CF0(TitleWork *w, SelectWork *s) {
    s32 i;
    s32 k;
    s32 v;
    UiElem *e;
    s32 *p;

    switch (s->sel) {
    case 0:
        for (i = 0; i < 35; i++) {
            s->order[i] = i;
            s->order2[i] = i;
        }
        for (i = 0; i < s->cur; i++) {
            for (k = 0; k < 35; k++) {
                p = &s->order[k];
                v = *p - 1;
                if (v < 0) {
                    v += 35;
                }
                *p = v;
                s->order2[k] = v;
            }
        }
        func_0055A1B0(s);
        for (e = &s->elems[35], i = 35; i < 62; i++, e++) {
            e->visible = 1;
        }
        for (e = &s->elems[62], i = 62; i < 83; i++, e++) {
            e->visible = 0;
        }
        s->elems[99].visible = 0;
        s->elems[36].visible = 0;
        s->elems[37].visible = 0;
        s->unk24 = 0;
        s->sel++;
        s->timer2 = 0x14;
        AreaFade_Start(8);
        func_34C200();
        register_unique_render_callback_up(func_00553420);
        break;
    case 1:
        if (s->timer2 != 0) {
            s->timer2--;
        } else if ((s->pressed & PAD_THIRD) && s->cur != 0) {
            s->sel = 3;
            setup_rank_elements(s);
            request_bank_twelve_sound_by_event(2);
            break;
        } else if (s->pressed & PAD_BACK) {
            hide_scenario_wheel_arrows(s);
            request_bank_twelve_sound_by_event(1);
            s->unk24 = 1;
            s->sel = 4;
            s->timer2 = 0x14;
            AreaFade_Start(7);
            configure_stream_channel_level_ramp(0, 0, 0x14);
            break;
        } else if (s->pressed & PAD_OK) {
            hide_scenario_wheel_arrows(s);
            request_bank_twelve_sound_by_event(7);
            s->sel = 4;
            s->timer2 = 0x14;
            AreaFade_Start(7);
            break;
        } else if ((s->nav & 8) && s->cur != s->files - 1) {
            s->sub = 0;
            goto turn;
        } else if ((s->nav & 4) && s->cur != 0) {
            s->sub = 1;
            goto turn;
        }
        func_0055A8A0(&s->elems[36], 0x24);
        func_0055A8A0(&s->elems[37], 0x25);
        s->elems[36].visible = 1;
        s->elems[37].visible = 1;
        if (s->cur == 0) {
            s->elems[36].visible = 0;
        }
        if (s->cur == s->files - 1) {
            s->elems[37].visible = 0;
        }
        break;
    case 2:
        step_scenario_wheel_turn(s, s->sub);
        if (--s->timer2 == 0) {
            if (s->sub == 0) {
                s->cur++;
            } else {
                s->cur--;
            }
            for (i = 0; i < 35; i++) {
                s->order[i] = s->order2[i];
            }
            func_0055A1B0(s);
            s->sel--;
        }
        break;
    case 3:
        v = func_34E4F0(s->file[s->cur]);
        if ((s->pressed & PAD_THIRD) && s->cur != 0 && func_34E530(v) == 0) {
            s->sel = 6;
            s->extraScroll = 0;
            func_0055ADA0(s);
            request_bank_twelve_sound_by_event(2);
        } else if (s->pressed & PAD_BACK) {
            s->sel = 1;
            func_0055AAF0(s);
            request_bank_twelve_sound_by_event(1);
        } else if (s->nav & 1) {
            if (s->scroll > 0) {
                s->scroll--;
                request_bank_twelve_sound_by_event(2);
            }
        } else if (s->nav & 2) {
            if (s->scroll + 12 < s->itemCount[s->file[s->cur]]) {
                s->scroll++;
                request_bank_twelve_sound_by_event(2);
            }
        }
        break;
    case 4:
        if (--s->timer2 == 0) {
            v = 1;
            if (s->unk24 == v) {
                if (disabled_feature_query_zero(0xE) != 0) {
                    s->timer2 = 1;
                } else {
                    Movie_Destroy();
                    s->timer2 = 10;
                }
            } else {
                s->timer2 = v;
            }
            s->sel++;
            return;
        }
        break;
    case 5:
        if (--s->timer2 == 0) {
            unregister_render_callback(func_00553420);
            if (s->unk24 == 1) {
                func_00542F70(w);
                AreaFade_ResetAndClearPause();
                return_to_main_menu(w);
            } else {
                gBootInfo.file = s->file[s->cur];
                gBootInfo.scenario = func_34E4F0(gBootInfo.file);
                func_00552B70(s);
            }
        }
        return;
    case 6:
        if ((s->pressed & PAD_THIRD) && s->cur != 0) {
            s->sel = 3;
            func_0055ADB0(s);
            request_bank_twelve_sound_by_event(2);
        } else if (s->pressed & PAD_BACK) {
            s->sel = 1;
            func_0055AAF0(s);
            request_bank_twelve_sound_by_event(1);
        } else if (s->nav & 1) {
            if (s->extraScroll > 0) {
                s->extraScroll--;
                request_bank_twelve_sound_by_event(2);
            }
        } else if (s->nav & 2) {
            if (s->extraScroll + 12 < s->extraItemCount[s->file[s->cur]]) {
                s->extraScroll++;
                request_bank_twelve_sound_by_event(2);
            }
        }
        break;
    }
    return;
turn:
    hide_scenario_wheel_arrows(s);
    request_bank_twelve_sound_by_event(6);
    s->timer2 = 8;
    start_scenario_wheel_turn(s, s->sub);
    s->sel = 2;
}

/* Lays the wheel out from the picked entry (those off screen hidden, the picked one in its own colour), and
   shows the entry before it when it reaches onto the screen. Static: func_0055AAF0 keeps w in t9 over it.
   File 2 only. */
static void func_0055A1B0(SelectWork *w) {
    UiElem *e;
    s32 i;
    s32 k;
    s16 *x;
    s16 *y;
    s16 *wd;
    s16 *ht;

    k = w->cur;
    x = D_005593B0;
    y = D_00559400;
    wd = D_00559450;
    ht = D_005594A0;
    for (i = 0; i < 35; i++) {
        e = &w->elems[k];
        if (e->used != 0) {
            e->visible = 1;
            e->bx = *x++;
            e->by = *y++;
            e->bw = *wd++;
            e->bh = *ht++;
            if (e->bx < 0) {
                if (e->bx + e->bw <= 0) {
                    e->visible = 0;
                }
            } else if (e->bx >= 0x280) {
                e->visible = 0;
            }
            if (k == w->cur) {
                e->color = -1;
            } else {
                e->color = 0xFF808080;
            }
            k++;
            if (k == 0x23) {
                k = 0;
            }
        }
    }
    k = w->cur - 1;
    if (k >= 0) {
        e = &w->elems[k];
        if (e->bx + e->bw > 0 && e->used == 1) {
            e->visible = 1;
            e->color = 0xFF808080;
        }
    }
}

/* Fades element 0x24 or 0x25 (the scenario wheel's arrows) in, holds it and fades it out again, over and over; File
   2's twin of ScenarioWheel_FadeArrow.
   File 2 only. */
void func_0055A8A0(UiElem *e, s32 n) {
    if (n == 0x24 || n == 0x25) {
        switch (e->anim) {
        case 0:
            e->visible = 1;
            e->alpha = 0;
            e->phase = 0;
            e->anim++;
            break;
        case 1:
            e->alpha = 255.0f * flSin(D_002491B4 * (f32)(u16)e->phase / 65536.0f);
            if (e->alpha >= 0xFF) {
                e->alpha = 0xFF;
                e->timer = 0x10;
                e->phase = 0x4000;
                e->anim++;
            } else {
                e->phase = (e->phase + 0x400) & 0xFFFF;
            }
            break;
        case 2:
            if (--e->timer == 0) {
                e->anim++;
            }
            break;
        case 3:
            e->alpha = 255.0f * flSin(D_002491B4 * (f32)(u16)e->phase / 65536.0f);
            if (e->alpha <= 0) {
                e->alpha = 0;
                e->phase = 0;
                e->anim = 1;
            } else {
                e->phase = (e->phase + 0x400) & 0xFFFF;
            }
            break;
        }
        e->color = (e->alpha << 24) | 0xFFFFFF;
    }
}

/* Lays the wheel out, then shows entries 0x24 on for as many as there are, 0x23-0x3D, and hides 0x3E-0x63
   and the two fading ones (0x24, 0x25).
   File 2 only. */
void func_0055AAF0(SelectWork *w) {
    s32 i;
    UiElem *e;

    func_0055A1B0(w);
    e = &w->elems[36];
    for (i = 0; i < w->files; i++, e++) {
        e->visible = 1;
    }
    for (; i < 35; i++, e++) {
        e->visible = 0;
    }
    for (; i < 59; i++, e++) {
        e->visible = 1;
    }
    e = &w->elems[62];
    for (i = 62; i < 99; i++, e++) {
        e->visible = 0;
    }
    w->elems[99].visible = 0;
    e = &w->elems[35];
    for (i = 35; i < 62; i++, e++) {
        e->visible = 1;
    }
    w->elems[36].visible = 0;
    w->elems[37].visible = 0;
}

/* Fades element 0x18 or 0x19 (the character wheel's arrows) in, holds it and fades it out again, over and over; File
   2's twin of CharWheel_FadeArrow (whose elements are 0x17 and 0x18 in File 1).
   File 2 only. */
void func_0055B870(UiElem *e, s32 n) {
    if (n == 0x18 || n == 0x19) {
        switch (e->anim) {
        case 0:
            e->visible = 1;
            e->alpha = 0;
            e->phase = 0;
            e->anim++;
            break;
        case 1:
            e->alpha = 255.0f * flSin(D_002491B4 * (f32)(u16)e->phase / 65536.0f);
            if (e->alpha >= 0xFF) {
                e->alpha = 0xFF;
                e->timer = 0x10;
                e->phase = 0x4000;
                e->anim++;
            } else {
                e->phase = (e->phase + 0x400) & 0xFFFF;
            }
            break;
        case 2:
            if (--e->timer == 0) {
                e->anim++;
            }
            break;
        case 3:
            e->alpha = 255.0f * flSin(D_002491B4 * (f32)(u16)e->phase / 65536.0f);
            if (e->alpha <= 0) {
                e->alpha = 0;
                e->phase = 0;
                e->anim = 1;
            } else {
                e->phase = (e->phase + 0x400) & 0xFFFF;
            }
            break;
        }
        e->color = (e->alpha << 24) | 0xFFFFFF;
    }
}

/* Moves cursor cur back by step on pad bit 1 and forward on bit 2, within 0 to n - 1, and sounds when it moved; the
   same code
   as File 1's Title_MoveListCursor.
   File 2 only. */
s32 func_0055D3C0(u16 pad, s32 cur, s32 n, s32 step) {
    s32 old = cur;

    if ((pad & 1) && cur - step >= 0) {
        cur -= step;
    }
    if ((pad & 2) && cur + step < n) {
        cur += step;
    }
    if (cur != old) {
        request_bank_twelve_sound_by_event(2);
    }
    return cur;
}

/* Moves cursor cur back by step on pad bit 4 and forward on bit 8, within 0 to n - 1, and sounds when it moved. File 1
   has no such function (its func_0054A680 wraps round at the ends).
   File 2 only. */
s32 func_0055D4B0(u16 pad, s32 cur, s32 n, s32 step) {
    s32 old = cur;

    if ((pad & 4) && cur - step >= 0) {
        cur -= step;
    }
    if ((pad & 8) && cur + step < n) {
        cur += step;
    }
    if (cur != old) {
        request_bank_twelve_sound_by_event(2);
    }
    return cur;
}
