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
