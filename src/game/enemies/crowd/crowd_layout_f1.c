/* FILE 1 ONLY | game > enemies > crowd > crowd_layout_f1.c */
/* Crowd positions and sway timing. A hidden zombie can reappear at any of the first four positions. */
#include "crowd_place.h"
#include "low_detail_zombie.h"

CrowdPlace D_006E3F30[3][4] = {
    {
        { { 13852.0f, 300.0f, 7965.0f }, 5, 96 },
        { { 13822.0f, 300.0f, 5735.0f }, 5, 80 },
        { { 14072.0f, 300.0f, 6865.0f }, 5, 64 },
        { { 13982.0f, 300.0f, 8355.0f }, 5, 48 },
    },
    {
        { { 13992.0f, 300.0f, 6765.0f }, 5, 96 },
        { { 14172.0f, 300.0f, 5595.0f }, 5, 80 },
        { { 14022.0f, 300.0f, 6065.0f }, 5, 64 },
        { { 13892.0f, 300.0f, 5675.0f }, 5, 48 },
    },
    {
        { { 13932.0f, 300.0f, 5925.0f }, 5, 0 },
        { { 14532.0f, 300.0f, 5565.0f }, 5, 0 },
        { { 13752.0f, 300.0f, 5995.0f }, 5, 0 },
        { { 14032.0f, 300.0f, 6035.0f }, 5, 0 },
    },
};

/* Position and heading for each of the twelve low-detail zombies in a group. */
LowZombiePlace D_006E3FF0[2][12] = {
    {
        { { 14100.0f, 300.0f, 4590.0f }, 0xA000 },
        { { 14490.0f, 300.0f, 4570.0f }, 0x8000 },
        { { 14200.0f, 300.0f, 4240.0f }, 0x8000 },
        { { 13800.0f, 300.0f, 4200.0f }, 0x6900 },
        { { 14510.0f, 300.0f, 4310.0f }, 0x8000 },
        { { 14210.0f, 300.0f, 4470.0f }, 0x9400 },
        { { 14320.0f, 300.0f, 4710.0f }, 0x8000 },
        { { 14220.0f, 300.0f, 4590.0f }, 0x8C00 },
        { { 14070.0f, 300.0f, 4210.0f }, 0x6C00 },
        { { 13960.0f, 300.0f, 4320.0f }, 0x8E00 },
        { { 13630.0f, 300.0f, 4260.0f }, 0x6800 },
        { { 14540.0f, 300.0f, 4480.0f }, 0x8000 },
    },
    {
        { { 14380.0f, 300.0f, 4278.0f }, 0x9400 },
        { { 13930.0f, 300.0f, 4440.0f }, 0x6800 },
        { { 13980.0f, 300.0f, 4530.0f }, 0x9200 },
        { { 13630.0f, 300.0f, 4520.0f }, 0x8000 },
        { { 13560.0f, 300.0f, 4160.0f }, 0x7300 },
        { { 13580.0f, 300.0f, 4420.0f }, 0x8000 },
        { { 14410.0f, 300.0f, 4440.0f }, 0x9100 },
        { { 14320.0f, 300.0f, 4330.0f }, 0x7C00 },
        { { 13860.0f, 300.0f, 4340.0f }, 0x8000 },
        { { 13740.0f, 300.0f, 4380.0f }, 0x8000 },
        { { 14160.0f, 300.0f, 4660.0f }, 0x8000 },
        { { 14060.0f, 300.0f, 4420.0f }, 0x8000 },
    },
};

/* Rotation tracks, then translation tracks, for the six nodes in LowZombie_DrawCrowd. */
NodeCurves D_006E4930[6] = {
    { NULL, NULL, NULL, NULL, NULL, NULL },
    { NULL, NULL, NULL, NULL, NULL, NULL },
    {
        (CurveKey *)D_006E4170, (CurveKey *)D_006E4200, (CurveKey *)D_006E4280,
        (CurveKey *)D_006E4300, (CurveKey *)D_006E4380, (CurveKey *)D_006E4400,
    },
    { (CurveKey *)D_006E4480, (CurveKey *)D_006E4510, (CurveKey *)D_006E4590, NULL, NULL, NULL },
    { (CurveKey *)D_006E4610, (CurveKey *)D_006E46A0, (CurveKey *)D_006E4720, NULL, NULL, NULL },
    { (CurveKey *)D_006E47A0, (CurveKey *)D_006E4830, (CurveKey *)D_006E48B0, NULL, NULL, NULL },
};
