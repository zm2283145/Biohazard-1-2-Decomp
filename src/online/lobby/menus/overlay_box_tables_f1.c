/* FILE 1 ONLY | online > lobby > menus > overlay_box_tables_f1.c */
/* Lobby front-end sprite and solid-box overlay rectangle chains. */

#include "netwk_overlay_lists.h"

typedef struct {
    u8 more;
    u8 tex;
    u16 flags;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    s16 u;
    s16 v;
    s16 uw;
    s16 vh;
} NetOverlayRectF1;

extern NetOverlayRectF1 D_005D6340[];
extern NetOverlayRectF1 D_005D64A0[];
extern NetOverlayRectF1 D_005D6650[];
extern NetOverlayRectF1 D_005D6690[];
extern NetOverlayRectF1 D_005D67C0[];
extern NetOverlayRectF1 D_005D6920[];
extern NetOverlayRectF1 D_005D6AD0[];
extern NetOverlayRectF1 D_005D6AF0[];
extern NetOverlayRectF1 D_005D6B10[];
extern NetOverlayRectF1 D_005D6B50[];
extern NetOverlayRectF1 D_005D6B90[];
extern NetOverlayRectF1 D_005D6BD0[];
extern NetOverlayRectF1 D_005D6C10[];
extern NetOverlayRectF1 D_005D6C50[];
extern NetOverlayRectF1 D_005D6CA0[];
extern NetOverlayRectF1 D_005D6CF0[];
extern NetOverlayRectF1 D_005D6D30[];
extern NetOverlayRectF1 D_005D6D70[];
extern NetOverlayRectF1 D_005D6DB0[];
extern NetOverlayRectF1 D_005D6DF0[];
extern NetOverlayRectF1 D_005D6E30[];
extern NetOverlayRectF1 D_005D6E80[];
extern NetOverlayRectF1 D_005D6EA0[];
extern NetOverlayRectF1 D_005D6EF0[];
extern NetOverlayRectF1 D_005D6F10[];
extern NetOverlayRectF1 D_005D6F30[];
extern NetOverlayRectF1 D_005D6F50[];
extern NetOverlayRectF1 D_005D6F70[];
extern NetOverlayRectF1 D_005D6F90[];
extern NetOverlayRectF1 D_005D6FB0[];
extern NetOverlayRectF1 D_005D6FD0[];
extern NetOverlayRectF1 D_005D6FF0[];
extern NetOverlayRectF1 D_005D7010[];
extern NetOverlayRectF1 D_005D7030[];
extern NetOverlayRectF1 D_005D7050[];
extern NetOverlayRectF1 D_005D7070[];
extern NetOverlayRectF1 D_005D7090[];
extern NetOverlayRectF1 D_005D70C0[];
extern NetOverlayRectF1 D_005D70E0[];
extern NetOverlayRectF1 D_005D7100[];
extern NetOverlayRectF1 D_005D7120[];
extern NetOverlayRectF1 D_005D7140[];
extern NetOverlayRectF1 D_005D7160[];
extern NetOverlayRectF1 D_005D7180[];
extern NetOverlayRectF1 D_005D71A0[];
extern NetOverlayRectF1 D_005D71C0[];
extern NetOverlayRectF1 D_005D71E0[];
extern NetOverlayRectF1 D_005D7200[];
extern NetOverlayRectF1 D_005D7220[];
extern NetOverlayRectF1 D_005D7240[];
extern NetOverlayRectF1 D_005D7260[];
extern NetOverlayRectF1 D_005D7280[];
extern NetOverlayRectF1 D_005D72A0[];
extern NetOverlayRectF1 D_005D72C0[];
extern NetOverlayRectF1 D_005D72E0[];
extern NetOverlayRectF1 D_005D7300[];
extern NetOverlayRectF1 D_005D7320[];
extern NetOverlayRectF1 D_005D7340[];
extern NetOverlayRectF1 D_005D7360[];
extern NetOverlayRectF1 D_005D7380[];
extern NetOverlayRectF1 D_005D73A0[];
extern NetOverlayRectF1 D_005D73C0[];
extern NetOverlayRectF1 D_005D73E0[];
extern NetOverlayRectF1 D_005D7400[];
extern NetOverlayRectF1 D_005D7420[];
extern NetOverlayRectF1 D_005D7440[];
extern NetOverlayRectF1 D_005D7460[];
extern NetOverlayRectF1 D_005D7480[];
extern NetOverlayRectF1 D_005D74A0[];
extern NetOverlayRectF1 D_005D74C0[];
extern NetOverlayRectF1 D_005D74E0[];
extern NetOverlayRectF1 D_005D75C0[];
extern NetOverlayRectF1 D_005D77C0[];
extern NetOverlayRectF1 D_005D77E0[];
extern NetOverlayRectF1 D_005D7800[];
extern NetOverlayRectF1 D_005D7860[];
extern NetOverlayRectF1 D_005D78A0[];
extern NetOverlayRectF1 D_005D78C0[];
extern NetOverlayRectF1 D_005D78E0[];
extern NetOverlayRectF1 D_005D7930[];
extern NetOverlayRectF1 D_005D7AB0[];
extern NetOverlayRectF1 D_005D7B00[];
extern NetOverlayRectF1 D_005D7BA0[];
extern NetOverlayRectF1 D_005D7BF0[];
extern NetOverlayRectF1 D_005D7C30[];
extern NetOverlayRectF1 D_005D7C50[];
extern NetOverlayRectF1 D_005D7D90[];
extern NetOverlayRectF1 D_005D7DC0[];
extern NetOverlayRectF1 D_005D7E00[];
extern NetOverlayRectF1 D_005D7E50[];
extern NetOverlayRectF1 D_005D7E90[];
extern NetOverlayRectF1 D_005D7ED0[];
extern NetOverlayRectF1 D_005D7EF0[];
extern NetOverlayRectF1 D_005D7F10[];
extern NetOverlayRectF1 D_005D8040[];
extern NetOverlayRectF1 D_005D8060[];
extern NetOverlayRectF1 D_005D80B0[];
extern NetOverlayRectF1 D_005D80F0[];
extern NetOverlayRectF1 D_005D8130[];
extern NetOverlayRectF1 D_005D8150[];
extern NetOverlayRectF1 D_005D8190[];
extern NetOverlayRectF1 D_005D81B0[];
extern NetOverlayRectF1 D_005D8200[];
extern NetOverlayRectF1 D_005D8250[];
extern NetOverlayRectF1 D_005D8290[];
extern NetOverlayRectF1 D_005D82D0[];
extern NetOverlayRectF1 D_005D8310[];
extern NetOverlayRectF1 D_005D8350[];
extern NetOverlayRectF1 D_005D83A0[];
extern NetOverlayRectF1 D_005D83F0[];
extern NetOverlayRectF1 D_005D8440[];
extern NetOverlayRectF1 D_005D8490[];
extern NetOverlayRectF1 D_005D84B0[];
extern NetOverlayRectF1 D_005D84D0[];
extern NetOverlayRectF1 D_005D8660[];
extern NetOverlayRectF1 D_005D86A0[];
extern NetOverlayRectF1 D_005D86C0[];
extern NetOverlayRectF1 D_005D86E0[];
extern NetOverlayRectF1 D_005D8890[];
extern NetOverlayRectF1 D_005D8980[];
extern NetOverlayRectF1 D_005D89D0[];
extern NetOverlayRectF1 D_005D8A10[];
extern NetOverlayRectF1 D_005D8A30[];
extern NetOverlayRectF1 D_005D8A70[];
extern NetOverlayRectF1 D_005D8AC0[];
extern NetOverlayRectF1 D_005D8B00[];
extern NetOverlayRectF1 D_005D8B20[];
extern NetOverlayRectF1 D_005D8B50[];
extern NetOverlayRectF1 D_005D8B80[];
extern NetOverlayRectF1 D_005D8CE0[];
extern NetOverlayRectF1 D_005D8D00[];
extern NetOverlayRectF1 D_005D8D20[];
extern NetOverlayRectF1 D_005D8D40[];
extern NetOverlayRectF1 D_005D8D90[];
extern NetOverlayRectF1 D_005D8DD0[];
extern NetOverlayRectF1 D_005D8DF0[];
extern NetOverlayRectF1 D_005D8E40[];
extern NetOverlayRectF1 D_005D8E90[];
extern NetOverlayRectF1 D_005D8EE0[];
extern NetOverlayRectF1 D_005D8F80[];
extern NetOverlayRectF1 D_005D9010[];
extern NetOverlayRectF1 D_005D90A0[];
extern NetOverlayRectF1 D_005D90E0[];
extern NetOverlayRectF1 D_005D9120[];
extern NetOverlayRectF1 D_005D9160[];
extern NetOverlayRectF1 D_005D9180[];
extern NetOverlayRectF1 D_005D91C0[];
extern NetOverlayRectF1 D_005D9200[];
extern NetOverlayRectF1 D_005D9240[];
extern NetOverlayRectF1 D_005D9280[];
extern NetOverlayRectF1 D_005D92C0[];
extern NetOverlayRectF1 D_005D92E0[];
extern NetOverlayRectF1 D_005D9300[];
extern NetOverlayRectF1 D_005D9320[];
extern NetOverlayRectF1 D_005D9340[];
extern NetOverlayRectF1 D_005D9360[];
extern NetOverlayRectF1 D_005D9380[];
extern NetOverlayRectF1 D_005D93A0[];
extern NetOverlayRectF1 D_005D93C0[];
extern NetOverlayRectF1 D_005D93E0[];
extern NetOverlayRectF1 D_005D9400[];
extern NetOverlayRectF1 D_005D9420[];
extern NetOverlayRectF1 D_005D9440[];
extern NetOverlayRectF1 D_005D9460[];
extern NetOverlayRectF1 D_005D9480[];
extern NetOverlayRectF1 D_005D94A0[];
extern NetOverlayRectF1 D_005D94C0[];
extern NetOverlayRectF1 D_005D94E0[];
extern NetOverlayRectF1 D_005D9500[];
extern NetOverlayRectF1 D_005D9520[];
extern NetOverlayRectF1 D_005D9540[];
extern NetOverlayRectF1 D_005D9580[];
extern NetOverlayRectF1 D_005D95C0[];
extern NetOverlayRectF1 D_005D9600[];
extern NetOverlayRectF1 D_005D9640[];
extern NetOverlayRectF1 D_005D9660[];
extern NetOverlayRectF1 D_005D9680[];
extern NetOverlayRectF1 D_005D96A0[];
extern NetOverlayRectF1 D_005D96F0[];
extern NetOverlayRectF1 D_005D9730[];
extern NetOverlayRectF1 D_005D9750[];
extern NetOverlayRectF1 D_005D9790[];
extern NetOverlayRectF1 D_005D97B0[];
extern NetOverlayRectF1 D_005D9A20[];
extern NetOverlayRectF1 D_005D9A60[];
extern NetOverlayRectF1 D_005D9A80[];
extern NetOverlayRectF1 D_005D9AA0[];
extern NetOverlayRectF1 D_005D9AC0[];
extern NetOverlayRectF1 D_005D9AE0[];
extern NetOverlayRectF1 D_005D9B00[];
extern NetOverlayRectF1 D_005D9B20[];
extern NetOverlayRectF1 D_005D9B40[];
extern NetOverlayRectF1 D_005D9B60[];
extern NetOverlayRectF1 D_005D9B80[];
extern NetOverlayRectF1 D_005D9BA0[];
extern NetOverlayRectF1 D_005D9BC0[];
extern NetOverlayRectF1 D_005D9BE0[];
extern NetOverlayRectF1 D_005D9C00[];
extern NetOverlayRectF1 D_005D9C20[];
extern NetOverlayRectF1 D_005D9C40[];
extern NetOverlayRectF1 D_005D9C60[];
extern NetOverlayRectF1 D_005D9C80[];
extern NetOverlayRectF1 D_005D9CA0[];
extern NetOverlayRectF1 D_005D9CC0[];
extern NetOverlayRectF1 D_005D9CE0[];
extern NetOverlayRectF1 D_005D9D00[];
extern NetOverlayRectF1 D_005D9D20[];
extern NetOverlayRectF1 D_005D9D40[];
extern NetOverlayRectF1 D_005D9D60[];
extern NetOverlayRectF1 D_005D9D80[];
extern NetOverlayRectF1 D_005D9DA0[];
extern NetOverlayRectF1 D_005D9DC0[];
extern NetOverlayRectF1 D_005D9DE0[];
extern NetOverlayRectF1 D_005D9E00[];
extern NetOverlayRectF1 D_005D9E20[];
extern NetOverlayRectF1 D_005D9E40[];
extern NetOverlayRectF1 D_005D9E60[];
extern NetOverlayRectF1 D_005D9E80[];
extern NetOverlayRectF1 D_005D9EA0[];
extern NetOverlayRectF1 D_005D9EC0[];
extern NetOverlayRectF1 D_005D9EE0[];
extern NetOverlayRectF1 D_005D9F00[];
extern NetOverlayRectF1 D_005D9F20[];
extern NetOverlayRectF1 D_005D9F40[];
extern NetOverlayRectF1 D_005D9F60[];
extern NetOverlayRectF1 D_005D9F80[];
extern NetOverlayRectF1 D_005D9FA0[];

/* draw_overlay_rectangles indexes these lists by task. The separate label
   D_005DA054 used by draw_black_overlay_chain is slot 37. */
NetOverlayRectF1 *D_005D9FC0[234] = {
    D_005D9B40, D_005D6340, D_005D67C0, D_005D64A0,
    D_005D6650, D_005D6690, D_005D6920, D_005D6AD0,
    D_005D6AF0, D_005D6B10, D_005D6B50, D_005D6B90,
    D_005D6BD0, D_005D6C10, D_005D6C50, D_005D6CA0,
    D_005D6CF0, D_005D6D30, D_005D6D70, D_005D6DB0,
    D_005D6DF0, D_005D6E30, D_005D6EA0, D_005D6E80,
    D_005D6EF0, D_005D6F10, D_005D6F30, D_005D6F50,
    D_005D6F70, D_005D6F90, D_005D6FB0, D_005D6FD0,
    D_005D6FF0, D_005D7010, D_005D7030, D_005D7050,
    D_005D7070, D_005D7090, D_005D70C0, D_005D9B60,
    D_005D9C80, D_005D9CA0, D_005D9CC0, D_005D9B80,
    D_005D9BA0, D_005D9BC0, D_005D9BE0, D_005D9C00,
    /* 48 */
    D_005D9C20, D_005D9C40, D_005D9C60, D_005D75C0,
    D_005D78E0, D_005D7800, (NetOverlayRectF1 *)D_005D7840, D_005D7860,
    D_005D78A0, D_005D77C0, D_005D77E0, D_005D78C0,
    D_005D7930, D_005D7AB0, D_005D7B00, D_005D80F0,
    /* 64 */
    D_005D8130, D_005D8150, D_005D8190, D_005D7BF0,
    D_005D7C30, D_005D7BA0, D_005D7C50, D_005D7D90,
    D_005D7DC0, D_005D7E00, D_005D7E50, D_005D7ED0,
    D_005D7E90, D_005D7EF0, D_005D7F10, D_005D8040,
    /* 80 */
    D_005D8060, D_005D81B0, D_005D8200, D_005D8250,
    D_005D8290, D_005D82D0, D_005D8310, D_005D8350,
    D_005D83A0, D_005D83F0, D_005D8440, D_005D8490,
    D_005D84B0, D_005D84B0, D_005D84B0, D_005D74E0,
    /* 96 */
    D_005D9F60, D_005D9F80, D_005D9FA0, D_005D84D0,
    D_005D8660, D_005D86A0, D_005D86C0, D_005D8890,
    D_005D8980, D_005D89D0, D_005D8A10, D_005D8A30,
    D_005D8A70, D_005D8AC0, D_005D8B00, D_005D8B20,
    /* 112 */
    D_005D8B50, D_005D8B80, D_005D8D40, D_005D8DF0,
    D_005D8E40, D_005D8E90, D_005D8EE0, D_005D8D90,
    D_005D8DD0, D_005D8F80, D_005D74A0, D_005D74C0,
    D_005D9010, D_005D90A0, D_005D8CE0, D_005D8D00,
    /* 128 */
    D_005D8D20, D_005D97B0, D_005D9A20, D_005D8290,
    D_005D86E0, D_005D9540, D_005D95C0, D_005D9580,
    D_005D9600, D_005D9640, D_005D9660, D_005D9680,
    D_005D96A0, D_005D96F0, D_005D9730, D_005D9750,
    /* 144 */
    D_005D9790, D_005D70E0, D_005D7100, D_005D7120,
    D_005D7140, D_005D7160, D_005D7180, D_005D71A0,
    D_005D71C0, D_005D71E0, D_005D7200, D_005D7220,
    D_005D7240, D_005D7260, D_005D9A60, D_005D9A80,
    /* 160 */
    D_005D9AA0, D_005D9AC0, D_005D9AE0, D_005D9B00,
    D_005D9B20, D_005D9CE0, D_005D9D00, D_005D9D20,
    D_005D9D40, D_005D9D60, D_005D9D80, D_005D9DA0,
    D_005D9DC0, D_005D9DE0, D_005D9E00, D_005D9E20,
    /* 176 */
    D_005D9E40, D_005D9E60, D_005D9E80, D_005D9EA0,
    D_005D9EC0, D_005D9EE0, D_005D9F00, D_005D9F20,
    D_005D9F40, D_005D7280, D_005D72A0, D_005D72C0,
    D_005D72E0, D_005D7300, D_005D7320, D_005D7340,
    /* 192 */
    D_005D7360, D_005D7380, D_005D73A0, D_005D73C0,
    D_005D73E0, D_005D7400, D_005D7420, D_005D7440,
    D_005D7460, D_005D7480, (NetOverlayRectF1 *)D_005D7500, (NetOverlayRectF1 *)D_005D7540,
    (NetOverlayRectF1 *)D_005D7580, D_005D90E0, D_005D80B0, D_005D9120,
    /* 208 */
    D_005D9160, D_005D9180, D_005D91C0, D_005D9200,
    D_005D9240, D_005D9280, D_005D92C0, D_005D92E0,
    D_005D9300, D_005D9320, D_005D9340, D_005D9360,
    D_005D9380, D_005D93A0, D_005D93C0, D_005D93E0,
    /* 224 */
    D_005D9400, D_005D9420, D_005D9440, D_005D9460,
    D_005D9480, D_005D94A0, D_005D94C0, D_005D94E0,
    D_005D9500, D_005D9520,
};
