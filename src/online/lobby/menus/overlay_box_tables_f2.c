/* FILE 2 ONLY | online > lobby > menus > overlay_box_tables_f2.c */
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
} NetOverlayRectF2;

extern NetOverlayRectF2 D_005D4440[];
extern NetOverlayRectF2 D_005D45A0[];
extern NetOverlayRectF2 D_005D4750[];
extern NetOverlayRectF2 D_005D4790[];
extern NetOverlayRectF2 D_005D48C0[];
extern NetOverlayRectF2 D_005D4A20[];
extern NetOverlayRectF2 D_005D4BD0[];
extern NetOverlayRectF2 D_005D4BF0[];
extern NetOverlayRectF2 D_005D4C10[];
extern NetOverlayRectF2 D_005D4C50[];
extern NetOverlayRectF2 D_005D4C90[];
extern NetOverlayRectF2 D_005D4CD0[];
extern NetOverlayRectF2 D_005D4D10[];
extern NetOverlayRectF2 D_005D4D50[];
extern NetOverlayRectF2 D_005D4DA0[];
extern NetOverlayRectF2 D_005D4DF0[];
extern NetOverlayRectF2 D_005D4E30[];
extern NetOverlayRectF2 D_005D4E70[];
extern NetOverlayRectF2 D_005D4EB0[];
extern NetOverlayRectF2 D_005D4EF0[];
extern NetOverlayRectF2 D_005D4F30[];
extern NetOverlayRectF2 D_005D4F80[];
extern NetOverlayRectF2 D_005D4FA0[];
extern NetOverlayRectF2 D_005D4FF0[];
extern NetOverlayRectF2 D_005D5010[];
extern NetOverlayRectF2 D_005D5030[];
extern NetOverlayRectF2 D_005D5050[];
extern NetOverlayRectF2 D_005D5070[];
extern NetOverlayRectF2 D_005D5090[];
extern NetOverlayRectF2 D_005D50B0[];
extern NetOverlayRectF2 D_005D50D0[];
extern NetOverlayRectF2 D_005D50F0[];
extern NetOverlayRectF2 D_005D5110[];
extern NetOverlayRectF2 D_005D5130[];
extern NetOverlayRectF2 D_005D5150[];
extern NetOverlayRectF2 D_005D5170[];
extern NetOverlayRectF2 D_005D5190[];
extern NetOverlayRectF2 D_005D51C0[];
extern NetOverlayRectF2 D_005D51E0[];
extern NetOverlayRectF2 D_005D5200[];
extern NetOverlayRectF2 D_005D5220[];
extern NetOverlayRectF2 D_005D5240[];
extern NetOverlayRectF2 D_005D5260[];
extern NetOverlayRectF2 D_005D5280[];
extern NetOverlayRectF2 D_005D52A0[];
extern NetOverlayRectF2 D_005D52C0[];
extern NetOverlayRectF2 D_005D52E0[];
extern NetOverlayRectF2 D_005D5300[];
extern NetOverlayRectF2 D_005D5320[];
extern NetOverlayRectF2 D_005D5340[];
extern NetOverlayRectF2 D_005D5360[];
extern NetOverlayRectF2 D_005D5380[];
extern NetOverlayRectF2 D_005D53A0[];
extern NetOverlayRectF2 D_005D53C0[];
extern NetOverlayRectF2 D_005D53E0[];
extern NetOverlayRectF2 D_005D5400[];
extern NetOverlayRectF2 D_005D5420[];
extern NetOverlayRectF2 D_005D5440[];
extern NetOverlayRectF2 D_005D5460[];
extern NetOverlayRectF2 D_005D5480[];
extern NetOverlayRectF2 D_005D54A0[];
extern NetOverlayRectF2 D_005D54C0[];
extern NetOverlayRectF2 D_005D54E0[];
extern NetOverlayRectF2 D_005D5500[];
extern NetOverlayRectF2 D_005D5520[];
extern NetOverlayRectF2 D_005D5540[];
extern NetOverlayRectF2 D_005D5560[];
extern NetOverlayRectF2 D_005D5580[];
extern NetOverlayRectF2 D_005D55A0[];
extern NetOverlayRectF2 D_005D55C0[];
extern NetOverlayRectF2 D_005D55E0[];
extern NetOverlayRectF2 D_005D56C0[];
extern NetOverlayRectF2 D_005D5820[];
extern NetOverlayRectF2 D_005D5980[];
extern NetOverlayRectF2 D_005D59D0[];
extern NetOverlayRectF2 D_005D5A20[];
extern NetOverlayRectF2 D_005D5A40[];
extern NetOverlayRectF2 D_005D5A60[];
extern NetOverlayRectF2 D_005D5AC0[];
extern NetOverlayRectF2 D_005D5B00[];
extern NetOverlayRectF2 D_005D5B20[];
extern NetOverlayRectF2 D_005D5B40[];
extern NetOverlayRectF2 D_005D5B90[];
extern NetOverlayRectF2 D_005D5D10[];
extern NetOverlayRectF2 D_005D5D60[];
extern NetOverlayRectF2 D_005D5E00[];
extern NetOverlayRectF2 D_005D5E50[];
extern NetOverlayRectF2 D_005D5E90[];
extern NetOverlayRectF2 D_005D5EB0[];
extern NetOverlayRectF2 D_005D5FF0[];
extern NetOverlayRectF2 D_005D6020[];
extern NetOverlayRectF2 D_005D6060[];
extern NetOverlayRectF2 D_005D60B0[];
extern NetOverlayRectF2 f2_D_005D60F0[];
extern NetOverlayRectF2 D_005D6130[];
extern NetOverlayRectF2 D_005D6150[];
extern NetOverlayRectF2 D_005D6170[];
extern NetOverlayRectF2 D_005D62A0[];
extern NetOverlayRectF2 D_005D62C0[];
extern NetOverlayRectF2 D_005D6310[];
extern NetOverlayRectF2 D_005D6350[];
extern NetOverlayRectF2 D_005D6390[];
extern NetOverlayRectF2 D_005D63B0[];
extern NetOverlayRectF2 D_005D63F0[];
extern NetOverlayRectF2 D_005D6410[];
extern NetOverlayRectF2 D_005D6460[];
extern NetOverlayRectF2 D_005D64B0[];
extern NetOverlayRectF2 D_005D64F0[];
extern NetOverlayRectF2 D_005D6530[];
extern NetOverlayRectF2 D_005D6570[];
extern NetOverlayRectF2 D_005D65B0[];
extern NetOverlayRectF2 D_005D6600[];
extern NetOverlayRectF2 f2_D_005D6650[];
extern NetOverlayRectF2 D_005D66A0[];
extern NetOverlayRectF2 D_005D66F0[];
extern NetOverlayRectF2 D_005D6710[];
extern NetOverlayRectF2 D_005D6730[];
extern NetOverlayRectF2 D_005D68A0[];
extern NetOverlayRectF2 D_005D68E0[];
extern NetOverlayRectF2 D_005D6900[];
extern NetOverlayRectF2 f2_D_005D6920[];
extern NetOverlayRectF2 f2_D_005D6AD0[];
extern NetOverlayRectF2 D_005D6C30[];
extern NetOverlayRectF2 D_005D6D20[];
extern NetOverlayRectF2 f2_D_005D6D70[];
extern NetOverlayRectF2 f2_D_005D6DB0[];
extern NetOverlayRectF2 D_005D6DD0[];
extern NetOverlayRectF2 D_005D6E10[];
extern NetOverlayRectF2 D_005D6E60[];
extern NetOverlayRectF2 f2_D_005D6EA0[];
extern NetOverlayRectF2 D_005D6EC0[];
extern NetOverlayRectF2 D_005D6F60[];
extern NetOverlayRectF2 f2_D_005D6FB0[];
extern NetOverlayRectF2 f2_D_005D6FF0[];
extern NetOverlayRectF2 f2_D_005D7010[];
extern NetOverlayRectF2 D_005D7040[];
extern NetOverlayRectF2 f2_D_005D7070[];
extern NetOverlayRectF2 D_005D71D0[];
extern NetOverlayRectF2 D_005D71F0[];
extern NetOverlayRectF2 D_005D7210[];
extern NetOverlayRectF2 D_005D7230[];
extern NetOverlayRectF2 f2_D_005D7280[];
extern NetOverlayRectF2 f2_D_005D72C0[];
extern NetOverlayRectF2 f2_D_005D72E0[];
extern NetOverlayRectF2 f2_D_005D7320[];
extern NetOverlayRectF2 f2_D_005D7340[];
extern NetOverlayRectF2 f2_D_005D7380[];
extern NetOverlayRectF2 f2_D_005D73A0[];
extern NetOverlayRectF2 D_005D73F0[];
extern NetOverlayRectF2 f2_D_005D7440[];
extern NetOverlayRectF2 D_005D7490[];
extern NetOverlayRectF2 D_005D7530[];
extern NetOverlayRectF2 D_005D7570[];
extern NetOverlayRectF2 D_005D7610[];
extern NetOverlayRectF2 D_005D7630[];
extern NetOverlayRectF2 D_005D7670[];
extern NetOverlayRectF2 D_005D76B0[];
extern NetOverlayRectF2 D_005D76F0[];
extern NetOverlayRectF2 D_005D7710[];
extern NetOverlayRectF2 D_005D7750[];
extern NetOverlayRectF2 D_005D7790[];
extern NetOverlayRectF2 D_005D77D0[];
extern NetOverlayRectF2 D_005D7810[];
extern NetOverlayRectF2 D_005D7850[];
extern NetOverlayRectF2 D_005D7870[];
extern NetOverlayRectF2 D_005D7890[];
extern NetOverlayRectF2 D_005D78B0[];
extern NetOverlayRectF2 D_005D78D0[];
extern NetOverlayRectF2 D_005D78F0[];
extern NetOverlayRectF2 D_005D7910[];
extern NetOverlayRectF2 f2_D_005D7930[];
extern NetOverlayRectF2 D_005D7950[];
extern NetOverlayRectF2 D_005D7970[];
extern NetOverlayRectF2 D_005D7990[];
extern NetOverlayRectF2 D_005D79B0[];
extern NetOverlayRectF2 D_005D79D0[];
extern NetOverlayRectF2 D_005D79F0[];
extern NetOverlayRectF2 D_005D7A10[];
extern NetOverlayRectF2 D_005D7A30[];
extern NetOverlayRectF2 D_005D7A50[];
extern NetOverlayRectF2 D_005D7A70[];
extern NetOverlayRectF2 D_005D7A90[];
extern NetOverlayRectF2 f2_D_005D7AB0[];
extern NetOverlayRectF2 D_005D7AD0[];
extern NetOverlayRectF2 f2_D_005D7B00[];
extern NetOverlayRectF2 D_005D7B40[];
extern NetOverlayRectF2 D_005D7B70[];
extern NetOverlayRectF2 D_005D7BB0[];
extern NetOverlayRectF2 D_005D7BD0[];
extern NetOverlayRectF2 f2_D_005D7BF0[];
extern NetOverlayRectF2 D_005D7C10[];
extern NetOverlayRectF2 D_005D7C60[];
extern NetOverlayRectF2 D_005D7CA0[];
extern NetOverlayRectF2 D_005D7CC0[];
extern NetOverlayRectF2 D_005D7D00[];
extern NetOverlayRectF2 D_005D7D20[];
extern NetOverlayRectF2 D_005D7F90[];
extern NetOverlayRectF2 D_005D7FD0[];
extern NetOverlayRectF2 D_005D7FF0[];
extern NetOverlayRectF2 D_005D8010[];
extern NetOverlayRectF2 D_005D8030[];
extern NetOverlayRectF2 D_005D8050[];
extern NetOverlayRectF2 D_005D8070[];
extern NetOverlayRectF2 D_005D8090[];
extern NetOverlayRectF2 f2_D_005D80B0[];
extern NetOverlayRectF2 D_005D80D0[];
extern NetOverlayRectF2 f2_D_005D80F0[];
extern NetOverlayRectF2 D_005D8110[];
extern NetOverlayRectF2 f2_D_005D8130[];
extern NetOverlayRectF2 f2_D_005D8150[];
extern NetOverlayRectF2 D_005D8170[];
extern NetOverlayRectF2 f2_D_005D8190[];
extern NetOverlayRectF2 f2_D_005D81B0[];
extern NetOverlayRectF2 D_005D81D0[];
extern NetOverlayRectF2 D_005D81F0[];
extern NetOverlayRectF2 D_005D8210[];
extern NetOverlayRectF2 D_005D8230[];
extern NetOverlayRectF2 f2_D_005D8250[];
extern NetOverlayRectF2 D_005D8270[];
extern NetOverlayRectF2 f2_D_005D8290[];
extern NetOverlayRectF2 D_005D82B0[];
extern NetOverlayRectF2 f2_D_005D82D0[];
extern NetOverlayRectF2 D_005D82F0[];
extern NetOverlayRectF2 f2_D_005D8310[];
extern NetOverlayRectF2 D_005D8330[];
extern NetOverlayRectF2 f2_D_005D8350[];
extern NetOverlayRectF2 D_005D8370[];
extern NetOverlayRectF2 D_005D8390[];
extern NetOverlayRectF2 D_005D83B0[];
extern NetOverlayRectF2 D_005D83D0[];
extern NetOverlayRectF2 f2_D_005D83F0[];
extern NetOverlayRectF2 D_005D8410[];
extern NetOverlayRectF2 D_005D8430[];
extern NetOverlayRectF2 D_005D8450[];
extern NetOverlayRectF2 D_005D8470[];
extern NetOverlayRectF2 f2_D_005D8490[];
extern NetOverlayRectF2 f2_D_005D84B0[];
extern NetOverlayRectF2 f2_D_005D84D0[];
extern NetOverlayRectF2 D_005D84F0[];
extern NetOverlayRectF2 D_005D8510[];
extern NetOverlayRectF2 D_005D8530[];
extern NetOverlayRectF2 D_005D8550[];
extern NetOverlayRectF2 D_005D8570[];
extern NetOverlayRectF2 D_005D8590[];
extern NetOverlayRectF2 D_005D85B0[];
extern NetOverlayRectF2 D_005D85D0[];
extern NetOverlayRectF2 D_005D85F0[];
extern NetOverlayRectF2 D_005D8610[];
extern NetOverlayRectF2 D_005D8630[];
extern NetOverlayRectF2 D_005D8650[];
extern NetOverlayRectF2 D_005D8670[];
extern NetOverlayRectF2 D_005D8690[];
extern NetOverlayRectF2 D_005D86B0[];
extern NetOverlayRectF2 D_005D86D0[];
extern NetOverlayRectF2 D_005D86F0[];
extern NetOverlayRectF2 D_005D8710[];
extern NetOverlayRectF2 D_005D8730[];
extern NetOverlayRectF2 D_005D8750[];
extern NetOverlayRectF2 D_005D8770[];
extern NetOverlayRectF2 D_005D8790[];
extern NetOverlayRectF2 D_005D87B0[];
extern NetOverlayRectF2 D_005D87D0[];
extern NetOverlayRectF2 D_005D87F0[];
extern NetOverlayRectF2 D_005D8810[];
extern NetOverlayRectF2 D_005D8830[];
extern NetOverlayRectF2 D_005D8850[];
extern NetOverlayRectF2 D_005D8870[];
extern NetOverlayRectF2 f2_D_005D8890[];
extern NetOverlayRectF2 D_005D88B0[];
extern NetOverlayRectF2 D_005D88D0[];
extern NetOverlayRectF2 D_005D88F0[];
extern NetOverlayRectF2 D_005D8910[];
extern NetOverlayRectF2 D_005D8930[];
extern NetOverlayRectF2 D_005D8950[];
extern NetOverlayRectF2 D_005D8970[];
extern NetOverlayRectF2 D_005D8990[];
extern NetOverlayRectF2 D_005D89B0[];
extern NetOverlayRectF2 f2_D_005D89D0[];
extern NetOverlayRectF2 D_005D89F0[];
extern NetOverlayRectF2 f2_D_005D8A10[];
extern NetOverlayRectF2 f2_D_005D8A30[];
extern NetOverlayRectF2 D_005D8A50[];
extern NetOverlayRectF2 f2_D_005D8A70[];
extern NetOverlayRectF2 D_005D8A90[];
extern NetOverlayRectF2 D_005D8AB0[];
extern NetOverlayRectF2 D_005D8AD0[];
extern NetOverlayRectF2 D_005D8AF0[];
extern NetOverlayRectF2 D_005D8B10[];
extern NetOverlayRectF2 D_005D8B30[];
extern NetOverlayRectF2 f2_D_005D8B50[];
extern NetOverlayRectF2 D_005D8B70[];
extern NetOverlayRectF2 D_005D8B90[];
extern NetOverlayRectF2 D_005D8BB0[];
extern NetOverlayRectF2 D_005D8BD0[];
extern NetOverlayRectF2 D_005D8BF0[];
extern NetOverlayRectF2 D_005D8C40[];
extern NetOverlayRectF2 D_005D8C60[];
extern NetOverlayRectF2 D_005D8C80[];
extern NetOverlayRectF2 D_005D8CA0[];
extern NetOverlayRectF2 D_005D8CC0[];
extern NetOverlayRectF2 f2_D_005D8CE0[];
extern NetOverlayRectF2 f2_D_005D8D00[];
extern NetOverlayRectF2 f2_D_005D8D20[];
extern NetOverlayRectF2 f2_D_005D8D40[];
extern NetOverlayRectF2 f2_D_005D8D90[];
extern NetOverlayRectF2 D_005D8DC0[];
extern NetOverlayRectF2 D_005D8DE0[];
extern NetOverlayRectF2 D_005D8E00[];
extern NetOverlayRectF2 D_005D8EA0[];
extern NetOverlayRectF2 D_005D8ED0[];

/* draw_overlay_rectangles indexes these lists by task. The separate label
   D_005DA054 used by draw_black_overlay_chain is slot 37. */
NetOverlayRectF2 *D_005D9FC0[317] = {
    D_005D80D0, D_005D4440, D_005D48C0, D_005D45A0,
    D_005D4750, D_005D4790, D_005D4A20, D_005D4BD0,
    D_005D4BF0, D_005D4C10, D_005D4C50, D_005D4C90,
    D_005D4CD0, D_005D4D10, D_005D4D50, D_005D4DA0,
    D_005D4DF0, D_005D4E30, D_005D4E70, D_005D4EB0,
    D_005D4EF0, D_005D4F30, D_005D4FA0, D_005D4F80,
    D_005D4FF0, D_005D5010, D_005D5030, D_005D5050,
    D_005D5070, D_005D5090, D_005D50B0, D_005D50D0,
    D_005D50F0, D_005D5110, D_005D5130, D_005D5150,
    D_005D5170, D_005D5190, D_005D51C0, f2_D_005D80F0,
    D_005D8210, D_005D8230, f2_D_005D8250, D_005D8110,
    f2_D_005D8130, f2_D_005D8150, D_005D8170, f2_D_005D8190,
    /* 48 */
    f2_D_005D81B0, D_005D81D0, D_005D81F0, f2_D_005D80B0,
    D_005D56C0, D_005D5980, D_005D5B40, D_005D5A60,
    (NetOverlayRectF2 *)D_005D5AA0, D_005D5AC0, D_005D5B00, D_005D5820,
    D_005D59D0, D_005D5A20, D_005D5A40, D_005D5B20,
    /* 64 */
    D_005D5B90, D_005D5D10, D_005D5D60, D_005D6350,
    D_005D6390, D_005D63B0, D_005D63F0, D_005D5E50,
    D_005D5E90, D_005D5E00, D_005D5EB0, D_005D5FF0,
    D_005D6020, D_005D6060, D_005D60B0, D_005D6130,
    /* 80 */
    f2_D_005D60F0, D_005D6150, D_005D6170, D_005D62A0,
    D_005D62C0, D_005D6410, D_005D6460, D_005D64B0,
    D_005D64F0, D_005D6530, D_005D6570, D_005D65B0,
    D_005D6600, f2_D_005D6650, D_005D66A0, D_005D66F0,
    /* 96 */
    D_005D6710, D_005D6710, D_005D6710, D_005D55E0,
    D_005D8650, D_005D8670, D_005D8690, D_005D6730,
    D_005D68A0, D_005D68E0, D_005D6900, D_005D6C30,
    D_005D6D20, f2_D_005D6D70, f2_D_005D6DB0, D_005D6DD0,
    /* 112 */
    D_005D6F60, f2_D_005D6FB0, f2_D_005D6FF0, f2_D_005D7010,
    D_005D7040, f2_D_005D7070, D_005D7230, f2_D_005D73A0,
    D_005D73F0, f2_D_005D7440, D_005D7490, f2_D_005D7280,
    f2_D_005D72C0, f2_D_005D72E0, f2_D_005D7320, f2_D_005D7340,
    /* 128 */
    f2_D_005D7380, D_005D7530, D_005D55A0, D_005D55C0,
    D_005D7570, D_005D7630, D_005D7610, D_005D71D0,
    D_005D71F0, D_005D7210, D_005D7D20, D_005D7F90,
    D_005D64F0, f2_D_005D6920, f2_D_005D6AD0, D_005D7AD0,
    /* 144 */
    D_005D7B40, f2_D_005D7B00, D_005D7B70, D_005D7BB0,
    D_005D7BD0, f2_D_005D7BF0, D_005D7C10, D_005D7C60,
    D_005D7CA0, D_005D7CC0, D_005D7D00, D_005D51E0,
    D_005D5200, D_005D5220, D_005D5240, D_005D5260,
    /* 160 */
    D_005D5280, D_005D52A0, D_005D52C0, D_005D52E0,
    D_005D5300, D_005D5320, D_005D5340, D_005D5360,
    D_005D7FD0, D_005D7FF0, D_005D8010, D_005D8030,
    D_005D8050, D_005D8070, D_005D8090, D_005D8270,
    /* 176 */
    f2_D_005D8290, D_005D82B0, f2_D_005D82D0, D_005D82F0,
    f2_D_005D8310, f2_D_005D83F0, D_005D8410, D_005D8430,
    D_005D8330, f2_D_005D8350, D_005D8370, D_005D8390,
    D_005D83B0, D_005D83D0, D_005D8450, D_005D8470,
    /* 192 */
    f2_D_005D8490, f2_D_005D84B0, f2_D_005D84D0, D_005D84F0,
    D_005D8510, D_005D8530, D_005D8550, D_005D8570,
    D_005D8590, D_005D85B0, D_005D85D0, D_005D85F0,
    D_005D8610, D_005D8630, D_005D5380, D_005D53A0,
    /* 208 */
    D_005D53C0, D_005D53E0, D_005D5400, D_005D5420,
    D_005D5440, D_005D5460, D_005D5480, D_005D54A0,
    D_005D54C0, D_005D54E0, D_005D5500, D_005D5520,
    D_005D5540, D_005D5560, D_005D5580, (NetOverlayRectF2 *)D_005D5600,
    /* 224 */
    (NetOverlayRectF2 *)D_005D5640, (NetOverlayRectF2 *)D_005D5680, D_005D7670, D_005D6310,
    D_005D76B0, D_005D76F0, D_005D7710, D_005D7750,
    D_005D7790, D_005D77D0, D_005D7810, D_005D7850,
    D_005D7870, D_005D7890, D_005D78B0, D_005D78D0,
    /* 240 */
    D_005D78F0, D_005D7910, f2_D_005D7930, D_005D7950,
    D_005D7970, D_005D7990, D_005D79B0, D_005D79D0,
    D_005D79F0, D_005D7A10, D_005D7A30, D_005D7A50,
    D_005D7A70, D_005D7A90, f2_D_005D7AB0, D_005D86B0,
    /* 256 */
    D_005D6E10, D_005D6E60, f2_D_005D6EA0, D_005D6EC0,
    D_005D86D0, D_005D86F0, D_005D8710, D_005D8730,
    D_005D8750, D_005D8770, D_005D8790, D_005D87B0,
    D_005D87D0, D_005D87F0, D_005D8810, D_005D8830,
    /* 272 */
    D_005D8850, D_005D8870, f2_D_005D8890, D_005D88B0,
    D_005D88D0, D_005D88F0, D_005D8910, D_005D8930,
    D_005D8950, D_005D8970, D_005D8990, D_005D89B0,
    f2_D_005D89D0, D_005D89F0, f2_D_005D8A10, f2_D_005D8A30,
    /* 288 */
    D_005D8A50, D_005D8BF0, D_005D8C40, f2_D_005D8A70,
    D_005D8A90, D_005D8AB0, D_005D8AD0, D_005D8AF0,
    D_005D8B10, D_005D8B30, f2_D_005D8B50, D_005D8B70,
    D_005D8B90, D_005D8BB0, D_005D8BD0, D_005D8C60,
    /* 304 */
    D_005D8C80, D_005D8CA0, D_005D8CC0, f2_D_005D8D00,
    f2_D_005D8D20, f2_D_005D8CE0, f2_D_005D8D40, f2_D_005D8D90,
    D_005D8DC0, D_005D8DE0, D_005D8E00, D_005D8EA0,
    D_005D8ED0,
};
