/* FILE 2 ONLY | engine > starting up > engine_param_tables_f2.c */
/* File 2 engine boot, archive, model, and sound parameter/format arrays. */

#include "common.h"

f32 gSinCosFold[4] = {
    0.318309873f, 3.14159274f, 0.0f, 0.0f,
};

f32 gSinCosSeries[4] = {
    2.60188699e-06f, -0.000198074136f, 0.0083330255f, -0.166666567f,
};

char gFlDiscFileVersion[16] = ";1";

char D_00231A08[16] = "vo002%02d.afs";

char D_00231A40[32] = {
    "\143\144\162\157\155\060\072\134\115\117\104\125\114\105\123\134\104\116\101\123"
    "\062\070\060\056\111\115\107\073\061"
};

char D_00231A70[32] = {
    "\143\144\162\157\155\060\072\134\115\117\104\125\114\105\123\134\104\122\111\126"
    "\105\056\104\101\124\073\061"
};

char D_00231A90[32] = {
    "\143\144\162\157\155\060\072\134\115\117\104\125\114\105\123\134\125\123\102\104"
    "\056\111\122\130\073\061"
};

char D_00231AB0[32] = {
    "\143\144\162\157\155\060\072\134\115\117\104\125\114\105\123\134\125\123\102\113"
    "\102\056\111\122\130\073\061"
};

char D_00231AD0[16] = {
    0x6B, 0x65, 0x79, 0x62, 0x64, 0x3D, 0x31, 0x00, 0x64, 0x65, 0x62, 0x75,
    0x67, 0x3D, 0x30, 0x00,
};

char D_00231CC0[16] = "<c >";

char D_00238650[16] = "%s/r%03d.evb";

char D_00238660[24] = "data/rom/scene/script";

char D_002386A0[24] = "data/rom/scene/single";

char D_002386E0[24] = "data/rom/scene/message";

char D_002388A0[32] = "data/rom/scene/rtp/r%02d.rtp";

char D_002388C0[16] = "r%02d.rtp";

char D_00238910[32] = "%s/r%03d/r%03d%02d%02d.lig";

char D_00238930[32] = "data/rom/scene/edit/lig";

char D_00238950[32] = "%s/r%03d/r%03d%02d%02d.fog";

char D_00238970[32] = "data/rom/scene/edit/fog";

char D_00238990[32] = "r%03d%02d%02d.lig";

char D_002389B0[24] = "r%03d%02d%02d.fog";

char D_002389E0[32] = "data/rom/scene/em_set";
