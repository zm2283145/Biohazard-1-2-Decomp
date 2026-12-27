/* BOTH GAMES | online > lobby > menus > countdown_and_sprites.c */
/* NETWK.BIN: the countdown of the network screens, the two savers of the network settings to the memory card (from
   the lobby and from the browser, as Monster Hunter's) and the browser's textured rectangle (File 1 still links its
   own copies, in cnf_work_f1.c and cnf_work_f2.c). */
#include "capcom/types_4.h"
#include "common.h"
#include "capcom/net_save.h"
#include "system.h"
#include "ps2mem.h"
#include "sce.h"
#include "sdk/eetypes.h"
#include "capcom/eestruct.h"
#include "netwk_ext_decls.h"
#include "online_lobby_decls.h"
#include "netwk_ext_decls.h"
#include "countdown_and_sprites_decls.h"

void set_second_font_clut(s32, char *);
u32 gSpritePacket[20] = {
    0x70000004, 0x00000000, 0x00000000, 0x00000000, 0x00008001,
    0x64000000, 0x00535310, 0x00000000, 0x00000156, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};

u32 D_005E6BC0[16] = {
    0x70000003U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x44000000U, 0x00005510U, 0x00000000U,
    0x00000046U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_005E6C00[20] = {
    0x70000004U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x54000000U, 0x00055510U, 0x00000000U,
    0x0000004BU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

#ifndef VERSION_F2
u32 gSpritePacketAlt[48] = {
    0x70000004u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00008001u, 0x64000000u,
    0x00535310u, 0x00000000u, 0x00000156u, 0x00000000u, 0x00000000u, 0x00000000u,
    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
};
#endif

/* Draws the countdown (seconds left, two digits at most) centred on the lower screen.
   File 1 JP/US + File 2 only.
   Both games. */
void Net_DrawCountdown(void) {
    char buf[8];
    char *p;
    char *d;
    s32 sec;
    s32 tens;
    s32 ones;
    s16 len;

    if (gNetCountdown[0] > 0) {
        gNetCountdown[0]--;
    }
    sec = gNetCountdown[0] / 30;
    tens = sec / 10;
    ones = sec % 10;
    p = buf;
    if (tens > 0) {
        d = gCountdownDigits + tens * 2;
        p[0] = d[0];
        p[1] = d[1];
        p += 2;
    }
    d = gCountdownDigits + ones * 2;
    p[0] = d[0];
    p[1] = d[1];
    p[2] = 0;
    set_second_font_clut(0, p);
    set_second_font_color(0x80808080);
    set_font_glyph_sizes(0x16, 0x14);
    set_active_font_draw_order_second_entry(-0x12);
    len = strlen(buf);
    set_active_font_cursor_xy_second_entry((0x280 - len * 0xB) / 2, 0x160);
    draw_formatted_default_font_text(buf);
    set_active_font_draw_order_second_entry(-2);
}

/* Saves the network settings (CNFile) to the memory card from the lobby, one step a frame, with the lobby's own
   message boxes; returns 1 once saved, -1 when the player gave up, 0 while it runs. Capcom's name, from Monster
   Hunter 1's symbol table.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x0028A3D0
s32 SaveNetFile_ForLobby(void) {
    s32 result;

    result = 0;
    switch (net_common_w.dialogStep) {
    case 0:
        net_common_w.dialogStep++;
        net_common_w.unk3 = 0;
        Net_McWorkInit();
        net_common_w.unk79 = net_common_w.unkD;
        memset((void *)(gMainLoadBuffer[0] + NET_SAVE_FILE_COPY), 0, NET_SAVE_SIZE);
        memcpy((void *)(gMainLoadBuffer[0] + NET_SAVE_FILE_COPY), CNFile, NET_SAVE_SIZE);
        dialog_open_set(1, 0x1D);
        break;
    case 1:
        if (func_00593730(0) != 0) {
            net_common_w.unk3 = 0;
            net_common_w.timer = 10;
            net_common_w.dialogStep++;
            init_card_work();
            net_common_w.unk7A = load_network_card_icon_asset((void *)(gMainLoadBuffer[0] + NET_SAVE_ICONS));
            net_common_w.timer = 10;
            net_common_w.unkA = 0;
            start_card_save(gMainLoadBuffer[0] + NET_SAVE_FILE_COPY);
        }
        break;
    case 2:
        net_common_w.unkA = run_card_job();
        switch (net_common_w.unkA) {
        case -251:
        case 0:
            dialog_close_set(3);
            break;
        case -1:
            break;
        case -256:
            dialog_close_set(0x3C);
            break;
        case -255:
            dialog_close_set(0x1E);
            break;
        case -252:
        case -253:
        case -254:
            dialog_close_set(0x46);
            break;
        }
        break;
    case 3:
        dialog_open_set(4, 0x31);
        save_net_settings((void *)(gMainLoadBuffer[0] + NET_SAVE_FILE_COPY));
        break;
    case 4:
        net_common_w.unkA = run_card_job();
        if (net_common_w.unkA != -1) {
            dialog_close_set(5);
        }
        break;
    case 5:
        switch (net_common_w.unkA) {
        case 0:
            dialog_open_set(6, 0x32);
            break;
        default:
            net_common_w.dialogStep = 0x3C;
            net_common_w.nextStep = 0;
            break;
        }
        break;
    case 6:
        net_common_w.dialogStep++;
        net_common_w.timer = 150;
    case 7:
        if (--net_common_w.timer < 121) {
            if (net_common_w.timer == 0 || net_shot_ok_ck(0) != 0) {
                dialog_close_set(0x5A);
            }
        }
        break;
    case 0x1E:
        dialog_open_set(0x1F, 0x2C);
        McActCheckSet();
        break;
    case 0x1F:
        Net_DrawCountdown();
        if (step_card_check() != 0) {
            dialog_close_set(0);
        } else if (net_shot_ok_ck(0) != 0 || net_common_w.wait == 0) {
            dialog_close_set(0x5C);
        }
        break;
    case 0x28:
        dialog_open_set(0x29, 0x2D);
        start_card_check();
        break;
    case 0x29:
        Net_DrawCountdown();
        if (step_card_check() == 0) {
            net_common_w.dialogStep = 0x1F;
        } else if (net_shot_ok_ck(0) != 0 || net_common_w.wait == 0) {
            dialog_close_set(0x5C);
        }
        break;
    case 0x32:
        dialog_open_set(0x33, 0x68);
        break;
    case 0x33:
        Net_DrawCountdown();
        if (net_shot_ok_ck(0) != 0) {
            dialog_close_set(0x5B);
        } else if (net_common_w.wait == 0) {
            dialog_close_set(0x5C);
        }
        break;
    case 0x3C:
        dialog_open_set(0x33, 0x23);
        break;
    case 0x46:
        dialog_open_set(0x29, 0x72);
        McActCheckSet();
        break;
    case 0x5A:
        result = 1;
    finish:
        net_common_w.nextStep = 0;
        net_common_w.dialogStep = 0;
        break;
    case 0x5B:
        result = -1;
        goto finish;
    case 0x5C:
        result = -1;
        goto finish;
    case 0x64:
        net_common_w.dialogStep++;
        create_predefined_modal_text_callback(net_common_w.message);
        break;
    case 0x65:
        if (--net_common_w.timer == 0) {
            net_common_w.dialogStep = net_common_w.nextStep;
            net_common_w.nextStep = 0;
        }
        break;
    case 0x6E:
        net_common_w.dialogStep++;
        net_common_w.timer = 3;
        request_modal_close_by_id_or_all_marker(net_common_w.message);
        break;
    case 0x6F:
        if (--net_common_w.timer == 0) {
            net_common_w.dialogStep = net_common_w.nextStep;
            net_common_w.nextStep = 0;
        }
        break;
    case 0x78:
        net_common_w.dialogStep++;
        create_modal_with_choice_cursor(net_common_w.message, &net_common_w.yesNo);
        break;
    case 0x79:
        if (--net_common_w.timer == 0) {
            net_common_w.dialogStep = net_common_w.nextStep;
            net_common_w.nextStep = 0;
        }
        break;
    case 0x82:
        net_common_w.dialogStep++;
        break;
    case 0x83:
        if (--net_common_w.timer == 0) {
            net_common_w.dialogStep = 0x6E;
        }
        break;
    }
    return result;
}

/* Saves the network settings (CNFile) to the memory card from the web browser, one step a frame, with the browser's
   message box; returns 1 once saved, -1 when the player gave up, 0 while it runs. Capcom's name, from Monster
   Hunter 1's symbol table.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x0028AB30
s32 SaveNetFileBr(void) {
    s32 result;

    result = 0;
    switch (net_common_w.dialogStep) {
    case 0:
        net_common_w.unk3 = 0;
        Net_McWorkInit();
        net_common_w.unk79 = net_common_w.unkD;
        dialog_open_set(1, 0x1D);
        /* the save goes through the end of the options work memory, unless the browser's work sits there */
        if ((s32)gBrowserWork == gOptionsWorkMemory[0] + 0x2FF000) {
            D_0023C0D8 = gMainLoadBuffer[0];
        } else {
            D_0023C0D8 = gOptionsWorkMemory[0] + 0x2FF000;
        }
        break;
    case 1:
        if (func_00593730(0) != 0) {
            net_common_w.nextStep = 0;
            net_common_w.dialogStep++;
            init_card_work();
            net_common_w.unk7A = load_network_card_icon_asset((void *)(D_0023C0D8 + NET_SAVE_ICONS));
            start_card_save(D_0023C0D8 + NET_SAVE_FILE_COPY);
        }
        break;
    case 2:
        net_common_w.unkA = run_card_job();
        switch (net_common_w.unkA) {
        case -251:
        case 0:
            net_common_w.dialogStep++;
            break;
        case -256:
            net_common_w.dialogStep = 0x3C;
            break;
        case -255:
            net_common_w.dialogStep = 0x1E;
            break;
        case -252:
        case -253:
        case -254:
            net_common_w.dialogStep = 0x46;
            break;
        }
        net_common_w.nextStep = 0;
        break;
    case 3:
        dialog_open_set(4, 0x31);
        save_net_settings((void *)(D_0023C0D8 + NET_SAVE_FILE_COPY));
        break;
    case 4:
        net_common_w.unkA = run_card_job();
        if (net_common_w.unkA != -1) {
            dialog_close_set(5);
        }
        break;
    case 5:
        switch (net_common_w.unkA) {
        case 0:
            dialog_open_set(6, 0x32);
            break;
        default:
            net_common_w.dialogStep = 0x3C;
            net_common_w.nextStep = 0;
            break;
        }
        break;
    case 6:
        net_common_w.dialogStep++;
        net_common_w.timer = 150;
    case 7:
        if (--net_common_w.timer < 121) {
            if (net_common_w.timer == 0 || is_confirm_pressed() != 0) {
                dialog_close_set(0x5A);
            }
        }
        break;
    case 0x1E:
        dialog_open_set(0x1F, 0x2C);
        start_card_check();
        break;
    case 0x1F:
        Net_DrawCountdown();
        if (step_card_check() != 0) {
            dialog_close_set(0);
        } else if (is_confirm_pressed() != 0 || net_common_w.wait == 0) {
            dialog_close_set(0x5C);
        }
        break;
    case 0x3C:
        dialog_open_set(0x3D, 0x23);
        break;
    case 0x3D:
        Net_DrawCountdown();
        if (is_confirm_pressed() != 0) {
            dialog_close_set(0x5B);
        } else if (net_common_w.wait == 0) {
            dialog_close_set(0x5C);
        }
        break;
    case 0x46:
        dialog_open_set(0x47, 0x72);
        start_card_check();
        break;
    case 0x47:
        Net_DrawCountdown();
        if (step_card_check() == 0) {
            dialog_close_set(0x1F);
        } else if (is_confirm_pressed() != 0 || net_common_w.wait == 0) {
            dialog_close_set(0x5C);
        }
        break;
    case 0x5A:
        result = 1;
    finish:
        net_common_w.nextStep = 0;
        net_common_w.dialogStep = 0;
        net_common_w.timer = 0;
        net_common_w.wait = 0;
        break;
    case 0x5B:
        result = -1;
        goto finish;
    case 0x5C:
        result = -1;
        goto finish;
    case 0x64:
        net_common_w.dialogStep++;
        func_005D5B30(mc_bs_chg(net_common_w.message));
        break;
    case 0x65:
        if (--net_common_w.timer == 0) {
            net_common_w.dialogStep = net_common_w.nextStep;
            net_common_w.nextStep = 0;
        }
        break;
    case 0x6E:
        net_common_w.dialogStep++;
        net_common_w.timer = 3;
        do_nothing_b();
        net_common_w.message = 0;
        break;
    case 0x6F:
        if (--net_common_w.timer == 0) {
            net_common_w.dialogStep = net_common_w.nextStep;
            net_common_w.nextStep = 0;
        }
        break;
    case 0x78:
        net_common_w.dialogStep++;
        break;
    case 0x79:
        if (--net_common_w.timer == 0) {
            net_common_w.dialogStep = net_common_w.nextStep;
            net_common_w.nextStep = 0;
        }
        break;
    case 0x82:
        net_common_w.dialogStep++;
        net_common_w.message = 0;
        break;
    case 0x83:
        if (--net_common_w.timer == 0) {
            net_common_w.dialogStep = 0x6E;
        }
        break;
    }
    return result;
}


/* A textured rectangle at depth z (0 is the far plane, negative wraps to the near end), x scaled to the screen's
   width, sent with the given packet header.
   File 1 JP/US + File 2 only.
   Both games. */
static inline void emit_scaled_sprite(Sprite2D *s, s32 z, u32 *packet) {
    s32 ox;
    s32 oy;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    f32 sx;
    u32 c;

    if (flPs2State.drawOff == 0) {
        ox = (0x1000 - flPs2State.width) / 2 * 16;
        oy = (0x1000 - flPs2State.dispHeight) / 2 * 16;
        sx = flPs2State.width / 640.0f;
        x = 16.0f * (s->x * sx);
        y = s->y * 16;
        w = 16.0f * (s->w * sx);
        h = s->h * 16;
        if (flPs2State.field == 0) {
            y >>= 1;
            h >>= 1;
        }
        x += ox;
        y += oy;
        flPS2_Mem_move16_16A((u128 *)packet, (u128 *)PS2_SPR(0x70000000), 3);
        *(u64 *)PS2_SPR(0x70000018) = 0x535310;
        c = convert_color_to_half_intensity(s->color, 0);
        *(u64 *)PS2_SPR(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                       ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) | ((u64)1 << 32);
        *(u64 *)PS2_SPR(0x70000030) = (s64)(s->u0 * 16 + 8) | ((s64)(s->v0 * 16 + 8) << 16);
        *(u64 *)PS2_SPR(0x70000038) = ((u64)(u32)z << 32) | ((s64)x | ((s64)y << 16));
        *(u64 *)PS2_SPR(0x70000040) = (s64)(s->u1 * 16 + 8) | ((s64)(s->v1 * 16 + 8) << 16);
        *(u64 *)PS2_SPR(0x70000048) = ((u64)(u32)z << 32) | ((s64)(x + w) | ((s64)(y + h) << 16));
        flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    }
}

/* Draws a scaled browser sprite at the depth the caller gives, with the browser's own sprite settings.
   File 1 JP/US + File 2 only.
   Both games. */
void emit_scaled_sprite_with_depth(Sprite2D *s, s32 z) {
    emit_scaled_sprite(s, z, gSpritePacket);
}

/* An untextured rectangle from (x0, y0) to (x1, y1) in the colour, x scaled to the screen's width. */
typedef struct {
    s16 x0, y0, x1, y1;
    s32 color;
} NetRectDesc;

/* Draws a scaled browser rectangle in one colour at the depth the caller gives (0 is the far plane, negative wraps
   to the near end).
   File 1 JP/US + File 2 only.
   Both games. */
void Browser_EmitSolidRect(NetRectDesc *r, s32 z) {
    s32 ox;
    s32 oy;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    f32 sx;
    u32 c;

    if (flPs2State.drawOff == 0) {
        ox = (0x1000 - flPs2State.width) / 2 * 16;
        oy = (0x1000 - flPs2State.dispHeight) / 2 * 16;
        sx = flPs2State.width / 640.0f;
        x0 = 16.0f * (r->x0 * sx);
        y0 = r->y0 * 16;
        x1 = 16.0f * (r->x1 * sx);
        y1 = r->y1 * 16;
        if (flPs2State.field == 0) {
            y0 >>= 1;
            y1 >>= 1;
        }
        x0 += ox;
        x1 += ox;
        y0 += oy;
        y1 += oy;
        flPS2_Mem_move16_16A((u128 *)D_005E6BC0, (u128 *)PS2_SPR(0x70000000), 3);
        c = convert_color_to_half_intensity(r->color, 1);
        *(u64 *)PS2_SPR(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                       ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) | ((u64)1 << 32);
        *(u64 *)PS2_SPR(0x70000030) = ((u64)(u32)z << 32) | ((s64)x0 | ((s64)y0 << 16));
        *(u64 *)PS2_SPR(0x70000038) = ((u64)(u32)z << 32) | ((s64)x1 | ((s64)y1 << 16));
        flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    }
}

/* A flat triangle in the colour (Prim_Tri; BsDrawTriangle fills it in). */
typedef struct {
    s16 x0, y0, x1, y1, x2, y2;
    u32 color;
} NetTriDesc;

/* Draws a flat triangle at the far plane (zMax), x scaled to the screen's width; always 1.
   File 1 JP/US + File 2 only.
   Both games. */
s32 Prim_Tri(NetTriDesc *t) {
    s32 x0;
    s32 y0;
    s32 ox;
    s32 oy;
    s32 x1;
    s32 y1;
    s32 x2;
    s32 y2;
    f32 sx;
    u32 c;

    if (flPs2State.drawOff != 0) {
        return 1;
    }
    flPS2_Mem_move16_16A((u128 *)D_005E6C00, (u128 *)PS2_SPR(0x70000000), 3);
    c = convert_color_to_half_intensity(t->color, 1);
    *(u64 *)PS2_SPR(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                   ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) | ((u64)1 << 32);
    ox = (0x1000 - flPs2State.width) / 2 * 16;
    oy = (0x1000 - flPs2State.dispHeight) / 2 * 16;
    sx = flPs2State.width / 640.0f;
    x0 = 16.0f * (t->x0 * sx);
    y0 = t->y0 * 16;
    x1 = 16.0f * (t->x1 * sx);
    y1 = t->y1 * 16;
    x2 = 16.0f * (t->x2 * sx);
    y2 = t->y2 * 16;
    if (flPs2State.field == 0) {
        y0 >>= 1;
        y1 >>= 1;
        y2 >>= 1;
    }
    x0 += ox;
    y0 += oy;
    x1 += ox;
    y1 += oy;
    x2 += ox;
    y2 += oy;
    *(u64 *)PS2_SPR(0x70000030) = SCE_GS_SET_XYZ(x0, y0, (u32)flPs2State.zMax);
    *(u64 *)PS2_SPR(0x70000038) = SCE_GS_SET_XYZ(x1, y1, (u32)flPs2State.zMax);
    *(u64 *)PS2_SPR(0x70000040) = SCE_GS_SET_XYZ(x2, y2, (u32)flPs2State.zMax);
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

#ifndef VERSION_F2
/* The same rectangle with the second packet header; only File 1 has this copy.
   File 1 JP/US only.
   File 1 only. */
void Sprite_DrawScaledAlt(Sprite2D *s, s32 z) {
    emit_scaled_sprite(s, z, gSpritePacketAlt);
}
#endif
