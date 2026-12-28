// cc: ee-gcc2.9-991111+as210 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > func_00BB84B0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   OBJ_sn2nid: the numeric identifier for a short name.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB84B0.c. */

#include "nethttp/sslc/asn1.h"

typedef struct lhash_st LHASH;

extern char *lh_retrieve(LHASH *lh, char *data);

extern ASN1_OBJECT D_00717258[];

ASN1_OBJECT *D_00717F78[100] = {
    &D_00717258[91], &D_00717258[93], &D_00717258[92], &D_00717258[94], &D_00717258[14],
    &D_00717258[108], &D_00717258[110], &D_00717258[109], &D_00717258[111], &D_00717258[13],
    &D_00717258[107], &D_00717258[31], &D_00717258[30], &D_00717258[29], &D_00717258[32],
    &D_00717258[43], &D_00717258[60], &D_00717258[62], &D_00717258[33], &D_00717258[44],
    &D_00717258[61], &D_00717258[63], &D_00717258[45], &D_00717258[80], &D_00717258[116],
    &D_00717258[66], &D_00717258[113], &D_00717258[70], &D_00717258[67], &D_00717258[48],
    &D_00717258[99], &D_00717258[101], &D_00717258[34], &D_00717258[35], &D_00717258[36],
    &D_00717258[46], &D_00717258[15], &D_00717258[3], &D_00717258[4], &D_00717258[114],
    &D_00717258[95], &D_00717258[57], &D_00717258[17], &D_00717258[18], &D_00717258[98],
    &D_00717258[37], &D_00717258[39], &D_00717258[38], &D_00717258[40], &D_00717258[5],
    &D_00717258[97], &D_00717258[120], &D_00717258[122], &D_00717258[121], &D_00717258[123],
    &D_00717258[117], &D_00717258[124], &D_00717258[19], &D_00717258[7], &D_00717258[8],
    &D_00717258[96], &D_00717258[104], &D_00717258[119], &D_00717258[42], &D_00717258[65],
    &D_00717258[115], &D_00717258[100], &D_00717258[41], &D_00717258[64], &D_00717258[105],
    &D_00717258[16], &D_00717258[106], &D_00717258[102], &D_00717258[0], &D_00717258[125],
    &D_00717258[90], &D_00717258[87], &D_00717258[89], &D_00717258[103], &D_00717258[88],
    &D_00717258[126], &D_00717258[86], &D_00717258[83], &D_00717258[81], &D_00717258[137],
    &D_00717258[72], &D_00717258[76], &D_00717258[74], &D_00717258[58], &D_00717258[79],
    &D_00717258[71], &D_00717258[78], &D_00717258[59], &D_00717258[75], &D_00717258[73],
    &D_00717258[139], &D_00717258[77], &D_00717258[84], &D_00717258[85], &D_00717258[82],
};

typedef struct added_obj_st {
    int type;
    ASN1_OBJECT *obj;
} ADDED_OBJ;

extern LHASH *added;

extern int sn_cmp(ASN1_OBJECT **ap, ASN1_OBJECT **bp);

#ifdef VERSION_F2
extern char D_00705FD8[];
extern char D_0070C190[];
extern char D_0070C1A0[];
#else
extern char D_00716FD8[];
extern char D_0071D190[];
extern char D_0071D1A0[];
#endif

#ifdef VERSION_F2
ASN1_OBJECT D_00717258[1] = {
    { D_0070C1A0, D_0070C190, 0, 1, (unsigned char *)D_00705FD8, 0 },
};
#else
ASN1_OBJECT D_00717258[1] = {
    { D_0071D1A0, D_0071D190, 0, 1, (unsigned char *)D_00716FD8, 0 },
};
#endif

typedef struct {
    char *sn;
    char *ln;
    int nid;
    int length;
    unsigned char *data;
    int flags;
} Asn1Object;

#ifdef VERSION_F2
extern char D_0070609D[];
extern char D_00706136[];
extern char D_0070B928[];
extern char D_0070B938[];
extern char D_0070B958[];
extern char D_0070B978[];
extern char D_0070B988[];
extern char D_0070B998[];
extern char D_0070B9B8[];
extern char D_0070B9C8[];
extern char D_0070BBD0[];
extern char D_0070BBD8[];
extern char D_0070BBE0[];
extern char D_0070BBF0[];
extern char D_0070BE60[];
extern char D_0070BE68[];
extern char D_0070BE70[];
extern char D_0070BE78[];
extern char D_0070BF28[];
extern char D_0070BF30[];
extern char D_0070C180[];
extern char D_0070C188[];
extern unsigned char D_00706010[];
extern unsigned char D_0070602C[];
extern unsigned char D_00706034[];
extern unsigned char D_00706040[];
extern unsigned char D_00706044[];
extern unsigned char D_0070604C[];
extern unsigned char D_00706070[];
extern unsigned char D_00706098[];
extern unsigned char D_007060B4[];
extern unsigned char D_007060E0[];
extern unsigned char D_00706104[];
extern unsigned char D_00706144[];
extern unsigned char D_00706160[];
extern unsigned char D_00706180[];
extern unsigned char D_007061A4[];
extern unsigned char D_007061B8[];
extern unsigned char D_007061C4[];
extern unsigned char D_007061D0[];
extern unsigned char D_007061E4[];
extern unsigned char D_007061F8[];
extern unsigned char D_00706228[];
extern unsigned char D_0070B3B0[];
extern unsigned char D_0070B3D0[];
extern unsigned char D_0070B3D8[];
extern unsigned char D_0070B3F8[];
extern unsigned char D_0070B400[];
extern unsigned char D_0070B420[];
extern unsigned char D_0070B438[];
extern unsigned char D_0070B450[];
extern unsigned char D_0070B458[];
extern unsigned char D_0070B470[];
extern unsigned char D_0070B478[];
extern unsigned char D_0070B480[];
extern unsigned char D_0070B488[];
extern unsigned char D_0070B490[];
extern unsigned char D_0070B498[];
extern unsigned char D_0070B4A0[];
extern unsigned char D_0070B4A8[];
extern unsigned char D_0070B4B0[];
extern unsigned char D_0070B4B8[];
extern unsigned char D_0070B4D0[];
extern unsigned char D_0070B4E0[];
extern unsigned char D_0070B4F0[];
extern unsigned char D_0070B500[];
extern unsigned char D_0070B510[];
extern unsigned char D_0070B518[];
extern unsigned char D_0070B528[];
extern unsigned char D_0070B538[];
extern unsigned char D_0070B548[];
extern unsigned char D_0070B558[];
extern unsigned char D_0070B568[];
extern unsigned char D_0070B578[];
extern unsigned char D_0070B590[];
extern unsigned char D_0070B5A0[];
extern unsigned char D_0070B5B0[];
extern unsigned char D_0070B5C0[];
extern unsigned char D_0070B5D0[];
extern unsigned char D_0070B5E0[];
extern unsigned char D_0070B5F0[];
extern unsigned char D_0070B600[];
extern unsigned char D_0070B610[];
extern unsigned char D_0070B620[];
extern unsigned char D_0070B628[];
extern unsigned char D_0070B630[];
extern unsigned char D_0070B638[];
extern unsigned char D_0070B648[];
extern unsigned char D_0070B650[];
extern unsigned char D_0070B660[];
extern unsigned char D_0070B670[];
extern unsigned char D_0070B690[];
extern unsigned char D_0070B6A8[];
extern unsigned char D_0070B6C0[];
extern unsigned char D_0070B6C8[];
extern unsigned char D_0070B6D8[];
extern unsigned char D_0070B6E0[];
extern unsigned char D_0070B6E8[];
extern unsigned char D_0070B6F0[];
extern unsigned char D_0070B700[];
extern unsigned char D_0070B708[];
extern unsigned char D_0070B718[];
extern unsigned char D_0070B728[];
extern unsigned char D_0070B730[];
extern unsigned char D_0070B738[];
extern unsigned char D_0070B748[];
extern unsigned char D_0070B758[];
extern unsigned char D_0070B760[];
extern unsigned char D_0070B768[];
extern unsigned char D_0070B770[];
extern unsigned char D_0070B778[];
extern unsigned char D_0070B780[];
extern unsigned char D_0070B788[];
extern unsigned char D_0070B790[];
extern unsigned char D_0070B798[];
extern unsigned char D_0070B7A0[];
extern unsigned char D_0070B7A8[];
extern unsigned char D_0070B7C8[];
extern unsigned char D_0070B7E0[];
extern unsigned char D_0070B800[];
extern unsigned char D_0070B818[];
extern unsigned char D_0070B830[];
extern unsigned char D_0070B840[];
extern unsigned char D_0070B860[];
extern unsigned char D_0070B878[];
extern unsigned char D_0070B898[];
extern unsigned char D_0070B8A8[];
extern unsigned char D_0070B8C8[];
extern unsigned char D_0070B8D8[];
extern unsigned char D_0070B8F8[];
extern unsigned char D_0070B910[];
extern unsigned char D_0070B970[];
extern unsigned char D_0070B9E0[];
extern unsigned char D_0070B9F0[];
extern unsigned char D_0070BA10[];
extern unsigned char D_0070BA20[];
extern unsigned char D_0070BA38[];
extern unsigned char D_0070BA48[];
extern unsigned char D_0070BA60[];
extern unsigned char D_0070BA70[];
extern unsigned char D_0070BA90[];
extern unsigned char D_0070BAA8[];
extern unsigned char D_0070BAC0[];
extern unsigned char D_0070BAD0[];
extern unsigned char D_0070BAE8[];
extern unsigned char D_0070BAF8[];
extern unsigned char D_0070BB10[];
extern unsigned char D_0070BB20[];
extern unsigned char D_0070BB30[];
extern unsigned char D_0070BB40[];
extern unsigned char D_0070BB58[];
extern unsigned char D_0070BB70[];
extern unsigned char D_0070BB88[];
extern unsigned char D_0070BB90[];
extern unsigned char D_0070BBA0[];
extern unsigned char D_0070BBA8[];
extern unsigned char D_0070BBC0[];
extern unsigned char D_0070BC00[];
extern unsigned char D_0070BC10[];
extern unsigned char D_0070BC20[];
extern unsigned char D_0070BC30[];
extern unsigned char D_0070BC40[];
extern unsigned char D_0070BC50[];
extern unsigned char D_0070BC60[];
extern unsigned char D_0070BC78[];
extern unsigned char D_0070BC88[];
extern unsigned char D_0070BCA8[];
extern unsigned char D_0070BCB8[];
extern unsigned char D_0070BCD8[];
extern unsigned char D_0070BCE8[];
extern unsigned char D_0070BD08[];
extern unsigned char D_0070BD20[];
extern unsigned char D_0070BD38[];
extern unsigned char D_0070BD50[];
extern unsigned char D_0070BD60[];
extern unsigned char D_0070BD70[];
extern unsigned char D_0070BD80[];
extern unsigned char D_0070BD98[];
extern unsigned char D_0070BDA8[];
extern unsigned char D_0070BDB0[];
extern unsigned char D_0070BDB8[];
extern unsigned char D_0070BDC8[];
extern unsigned char D_0070BDD8[];
extern unsigned char D_0070BDE0[];
extern unsigned char D_0070BDE8[];
extern unsigned char D_0070BDF8[];
extern unsigned char D_0070BE08[];
extern unsigned char D_0070BE18[];
extern unsigned char D_0070BE28[];
extern unsigned char D_0070BE40[];
extern unsigned char D_0070BE48[];
extern unsigned char D_0070BE50[];
extern unsigned char D_0070BE58[];
extern unsigned char D_0070BE80[];
extern unsigned char D_0070BE88[];
extern unsigned char D_0070BE90[];
extern unsigned char D_0070BE98[];
extern unsigned char D_0070BEA8[];
extern unsigned char D_0070BEB8[];
extern unsigned char D_0070BEC8[];
extern unsigned char D_0070BED8[];
extern unsigned char D_0070BEE8[];
extern unsigned char D_0070BEF8[];
extern unsigned char D_0070BF08[];
extern unsigned char D_0070BF18[];
extern unsigned char D_0070BF20[];
extern unsigned char D_0070BF38[];
extern unsigned char D_0070BF40[];
extern unsigned char D_0070BF48[];
extern unsigned char D_0070BF50[];
extern unsigned char D_0070BF58[];
extern unsigned char D_0070BF68[];
extern unsigned char D_0070BF70[];
extern unsigned char D_0070BF88[];
extern unsigned char D_0070BFA0[];
extern unsigned char D_0070BFC0[];
extern unsigned char D_0070BFD8[];
extern unsigned char D_0070BFF0[];
extern unsigned char D_0070C000[];
extern unsigned char D_0070C008[];
extern unsigned char D_0070C010[];
extern unsigned char D_0070C018[];
extern unsigned char D_0070C030[];
extern unsigned char D_0070C038[];
extern unsigned char D_0070C050[];
extern unsigned char D_0070C058[];
extern unsigned char D_0070C070[];
extern unsigned char D_0070C078[];
extern unsigned char D_0070C088[];
extern unsigned char D_0070C090[];
extern unsigned char D_0070C0A0[];
extern unsigned char D_0070C0A8[];
extern unsigned char D_0070C0B8[];
extern unsigned char D_0070C0C0[];
extern unsigned char D_0070C0C8[];
extern unsigned char D_0070C0D0[];
extern unsigned char D_0070C0E8[];
extern unsigned char D_0070C100[];
extern unsigned char D_0070C118[];
extern unsigned char D_0070C120[];
extern unsigned char D_0070C138[];
extern unsigned char D_0070C140[];
extern unsigned char D_0070C150[];
extern unsigned char D_0070C158[];
extern unsigned char D_0070C160[];
extern unsigned char D_0070C168[];
extern unsigned char D_0070C170[];
extern unsigned char D_0070C178[];
extern unsigned int D_00706230[];
#else
extern char D_00717067[];
extern char D_00717098[];
extern char D_0071709D[];
extern char D_007170C1[];
extern char D_007170D7[];
extern char D_007170E0[];
extern char D_007170E9[];
extern char D_007170F2[];
extern char D_007171EA[];
extern char D_007171EF[];
extern char D_0071C3B0[];
extern char D_0071C4A0[];
extern char D_0071C4A8[];
extern char D_0071C590[];
extern char D_0071C5A0[];
extern char D_0071C638[];
extern char D_0071C648[];
extern char D_0071C650[];
extern char D_0071C660[];
extern char D_0071C730[];
extern char D_0071C738[];
extern char D_0071C748[];
extern char D_0071C758[];
extern char D_0071CC40[];
extern char D_0071CC50[];
extern char D_0071CD50[];
extern char D_0071CD60[];
extern char D_0071CD70[];
extern char D_0071CD80[];
extern char D_0071CDD8[];
extern char D_0071CDE0[];
extern char D_0071CE58[];
extern char D_0071CE60[];
extern char D_0071CE68[];
extern char D_0071CE70[];
extern char D_0071CE78[];
extern char D_0071CE80[];
extern char D_0071CF28[];
extern char D_0071CF30[];
extern char D_0071CF38[];
extern char D_0071CF40[];
extern char D_0071CFA0[];
extern char D_0071D0A8[];
extern unsigned char D_00717010[];
extern unsigned char D_0071702C[];
extern unsigned char D_00717034[];
extern unsigned char D_00717040[];
extern unsigned char D_00717044[];
extern unsigned char D_0071704C[];
extern unsigned char D_00717070[];
extern unsigned char D_007170B4[];
extern unsigned char D_00717104[];
extern unsigned char D_00717144[];
extern unsigned char D_00717160[];
extern unsigned char D_00717180[];
extern unsigned char D_007171A4[];
extern unsigned char D_007171B8[];
extern unsigned char D_007171C4[];
extern unsigned char D_007171D0[];
extern unsigned char D_007171E4[];
extern unsigned char D_007171F8[];
extern unsigned char D_00717228[];
extern unsigned char D_0071C3D0[];
extern unsigned char D_0071C3D8[];
extern unsigned char D_0071C3F8[];
extern unsigned char D_0071C400[];
extern unsigned char D_0071C420[];
extern unsigned char D_0071C438[];
extern unsigned char D_0071C450[];
extern unsigned char D_0071C458[];
extern unsigned char D_0071C470[];
extern unsigned char D_0071C478[];
extern unsigned char D_0071C480[];
extern unsigned char D_0071C488[];
extern unsigned char D_0071C490[];
extern unsigned char D_0071C498[];
extern unsigned char D_0071C4B0[];
extern unsigned char D_0071C4B8[];
extern unsigned char D_0071C4D0[];
extern unsigned char D_0071C4E0[];
extern unsigned char D_0071C4F0[];
extern unsigned char D_0071C500[];
extern unsigned char D_0071C510[];
extern unsigned char D_0071C518[];
extern unsigned char D_0071C528[];
extern unsigned char D_0071C538[];
extern unsigned char D_0071C548[];
extern unsigned char D_0071C558[];
extern unsigned char D_0071C568[];
extern unsigned char D_0071C578[];
extern unsigned char D_0071C5B0[];
extern unsigned char D_0071C5C0[];
extern unsigned char D_0071C5D0[];
extern unsigned char D_0071C5E0[];
extern unsigned char D_0071C5F0[];
extern unsigned char D_0071C600[];
extern unsigned char D_0071C610[];
extern unsigned char D_0071C620[];
extern unsigned char D_0071C628[];
extern unsigned char D_0071C630[];
extern unsigned char D_0071C670[];
extern unsigned char D_0071C690[];
extern unsigned char D_0071C6A8[];
extern unsigned char D_0071C6C0[];
extern unsigned char D_0071C6C8[];
extern unsigned char D_0071C6D8[];
extern unsigned char D_0071C6E0[];
extern unsigned char D_0071C6E8[];
extern unsigned char D_0071C6F0[];
extern unsigned char D_0071C700[];
extern unsigned char D_0071C708[];
extern unsigned char D_0071C718[];
extern unsigned char D_0071C728[];
extern unsigned char D_0071C760[];
extern unsigned char D_0071C768[];
extern unsigned char D_0071C770[];
extern unsigned char D_0071C778[];
extern unsigned char D_0071C780[];
extern unsigned char D_0071C788[];
extern unsigned char D_0071C790[];
extern unsigned char D_0071C798[];
extern unsigned char D_0071C7A0[];
extern unsigned char D_0071C7A8[];
extern unsigned char D_0071C7C8[];
extern unsigned char D_0071C7E0[];
extern unsigned char D_0071C800[];
extern unsigned char D_0071C818[];
extern unsigned char D_0071C830[];
extern unsigned char D_0071C840[];
extern unsigned char D_0071C860[];
extern unsigned char D_0071C878[];
extern unsigned char D_0071C898[];
extern unsigned char D_0071C8A8[];
extern unsigned char D_0071C8C8[];
extern unsigned char D_0071C8D8[];
extern unsigned char D_0071C8F8[];
extern unsigned char D_0071C910[];
extern unsigned char D_0071C928[];
extern unsigned char D_0071C938[];
extern unsigned char D_0071C958[];
extern unsigned char D_0071C970[];
extern unsigned char D_0071C978[];
extern unsigned char D_0071C988[];
extern unsigned char D_0071C998[];
extern unsigned char D_0071C9B8[];
extern unsigned char D_0071C9C8[];
extern unsigned char D_0071C9E0[];
extern unsigned char D_0071C9F0[];
extern unsigned char D_0071CA10[];
extern unsigned char D_0071CA20[];
extern unsigned char D_0071CA38[];
extern unsigned char D_0071CA48[];
extern unsigned char D_0071CA60[];
extern unsigned char D_0071CA70[];
extern unsigned char D_0071CA90[];
extern unsigned char D_0071CAA8[];
extern unsigned char D_0071CAC0[];
extern unsigned char D_0071CAD0[];
extern unsigned char D_0071CAE8[];
extern unsigned char D_0071CAF8[];
extern unsigned char D_0071CB10[];
extern unsigned char D_0071CB20[];
extern unsigned char D_0071CB30[];
extern unsigned char D_0071CB40[];
extern unsigned char D_0071CB58[];
extern unsigned char D_0071CB70[];
extern unsigned char D_0071CB88[];
extern unsigned char D_0071CB90[];
extern unsigned char D_0071CBA0[];
extern unsigned char D_0071CBA8[];
extern unsigned char D_0071CBC0[];
extern unsigned char D_0071CBD0[];
extern unsigned char D_0071CBD8[];
extern unsigned char D_0071CBE0[];
extern unsigned char D_0071CBF0[];
extern unsigned char D_0071CC00[];
extern unsigned char D_0071CC10[];
extern unsigned char D_0071CC20[];
extern unsigned char D_0071CC30[];
extern unsigned char D_0071CC60[];
extern unsigned char D_0071CC78[];
extern unsigned char D_0071CC88[];
extern unsigned char D_0071CCA8[];
extern unsigned char D_0071CCB8[];
extern unsigned char D_0071CCD8[];
extern unsigned char D_0071CCE8[];
extern unsigned char D_0071CD08[];
extern unsigned char D_0071CD20[];
extern unsigned char D_0071CD38[];
extern unsigned char D_0071CD98[];
extern unsigned char D_0071CDA8[];
extern unsigned char D_0071CDB0[];
extern unsigned char D_0071CDB8[];
extern unsigned char D_0071CDC8[];
extern unsigned char D_0071CDE8[];
extern unsigned char D_0071CDF8[];
extern unsigned char D_0071CE08[];
extern unsigned char D_0071CE18[];
extern unsigned char D_0071CE28[];
extern unsigned char D_0071CE40[];
extern unsigned char D_0071CE48[];
extern unsigned char D_0071CE50[];
extern unsigned char D_0071CE88[];
extern unsigned char D_0071CE90[];
extern unsigned char D_0071CE98[];
extern unsigned char D_0071CEA8[];
extern unsigned char D_0071CEB8[];
extern unsigned char D_0071CEC8[];
extern unsigned char D_0071CED8[];
extern unsigned char D_0071CEE8[];
extern unsigned char D_0071CEF8[];
extern unsigned char D_0071CF08[];
extern unsigned char D_0071CF18[];
extern unsigned char D_0071CF20[];
extern unsigned char D_0071CF48[];
extern unsigned char D_0071CF50[];
extern unsigned char D_0071CF58[];
extern unsigned char D_0071CF68[];
extern unsigned char D_0071CF70[];
extern unsigned char D_0071CF88[];
extern unsigned char D_0071CFC0[];
extern unsigned char D_0071CFD8[];
extern unsigned char D_0071CFF0[];
extern unsigned char D_0071D000[];
extern unsigned char D_0071D008[];
extern unsigned char D_0071D010[];
extern unsigned char D_0071D018[];
extern unsigned char D_0071D030[];
extern unsigned char D_0071D038[];
extern unsigned char D_0071D050[];
extern unsigned char D_0071D058[];
extern unsigned char D_0071D070[];
extern unsigned char D_0071D078[];
extern unsigned char D_0071D088[];
extern unsigned char D_0071D090[];
extern unsigned char D_0071D0C0[];
extern unsigned char D_0071D0C8[];
extern unsigned char D_0071D0D0[];
extern unsigned char D_0071D0E8[];
extern unsigned char D_0071D100[];
extern unsigned char D_0071D118[];
extern unsigned char D_0071D120[];
extern unsigned char D_0071D138[];
extern unsigned char D_0071D140[];
extern unsigned char D_0071D150[];
extern unsigned char D_0071D158[];
extern unsigned char D_0071D160[];
extern unsigned char D_0071D168[];
extern unsigned char D_0071D170[];
extern unsigned char D_0071D178[];
extern unsigned char D_0071D180[];
extern unsigned char D_0071D188[];
extern unsigned int D_00717230[];
extern unsigned int D_0071D0A0[];
extern unsigned int D_0071D0B8[];
#endif

#ifdef VERSION_F2
unsigned int D_00706270[6] = {
    (unsigned int)D_0070C188, (unsigned int)D_0070C188, 0x00000001U, 0x00000006U,
    ((unsigned int)(unsigned char *)D_00705FD8 + 1), 0x00000000U,
};

unsigned int D_00706288[6] = {
    (unsigned int)D_0070C180, (unsigned int)D_0070C180, 0x00000002U, 0x00000007U, 0x00705FDFU, 0x00000000U,
};

unsigned int D_007062A0[6] = {
    (unsigned int)D_0070C178, (unsigned int)D_0070C170, 0x00000003U, 0x00000008U, 0x00705FE6U, 0x00000000U,
};

unsigned int D_007062B8[6] = {
    (unsigned int)D_0070C168, (unsigned int)D_0070C160, 0x00000004U, 0x00000008U, 0x00705FEEU, 0x00000000U,
};

unsigned int D_007062D0[6] = {
    (unsigned int)D_0070C158, (unsigned int)D_0070C150, 0x00000005U, 0x00000008U, 0x00705FF6U, 0x00000000U,
};

unsigned int D_007062E8[6] = {
    (unsigned int)D_0070C140, (unsigned int)D_0070C140, 0x00000006U, 0x00000009U, 0x00705FFEU, 0x00000000U,
};

unsigned int D_00706300[6] = {
    (unsigned int)D_0070C138, (unsigned int)D_0070C120, 0x00000007U, 0x00000009U, 0x00706007U, 0x00000000U,
};

unsigned int D_00706318[6] = {
    (unsigned int)D_0070C118, (unsigned int)D_0070C100, 0x00000008U, 0x00000009U, (unsigned int)D_00706010,
    0x00000000U,
};

unsigned int D_00706330[6] = {
    (unsigned int)D_0070C0E8, (unsigned int)D_0070C0E8, 0x00000009U, 0x00000009U, 0x00706019U, 0x00000000U,
};

unsigned int D_00706348[6] = {
    (unsigned int)D_0070C0D0, (unsigned int)D_0070C0D0, 0x0000000AU, 0x00000009U, 0x00706022U, 0x00000000U,
};

unsigned int D_00706360[6] = {
    (unsigned int)D_0070C0C8, (unsigned int)D_0070C0C8, 0x0000000BU, 0x00000001U, 0x0070602BU, 0x00000000U,
};

unsigned int D_00706378[6] = {
    (unsigned int)D_0070C0C0, (unsigned int)D_0070C0C0, 0x0000000CU, 0x00000002U, (unsigned int)D_0070602C,
    0x00000000U,
};

unsigned int D_00706390[6] = {
    (unsigned int)D_0070C0B8, (unsigned int)D_0070C0A8, 0x0000000DU, 0x00000003U,
    ((unsigned int)D_0070602C + 2), 0x00000000U,
};

unsigned int D_007063A8[6] = {
    (unsigned int)D_0070C0A0, (unsigned int)D_0070C090, 0x0000000EU, 0x00000003U, 0x00706031U, 0x00000000U,
};

unsigned int D_007063C0[6] = {
    (unsigned int)D_0070C088, (unsigned int)D_0070C078, 0x0000000FU, 0x00000003U, (unsigned int)D_00706034,
    0x00000000U,
};

unsigned int D_007063D8[6] = {
    (unsigned int)D_0070C070, (unsigned int)D_0070C058, 0x00000010U, 0x00000003U,
    ((unsigned int)D_00706034 + 3), 0x00000000U,
};

unsigned int D_007063F0[6] = {
    (unsigned int)D_0070C050, (unsigned int)D_0070C038, 0x00000011U, 0x00000003U, 0x0070603AU, 0x00000000U,
};

unsigned int D_00706408[6] = {
    (unsigned int)D_0070C030, (unsigned int)D_0070C018, 0x00000012U, 0x00000003U, 0x0070603DU, 0x00000000U,
};

unsigned int D_00706420[6] = {
    (unsigned int)D_0070C010, (unsigned int)D_0070C008, 0x00000013U, 0x00000004U, (unsigned int)D_00706040,
    0x00000000U,
};

unsigned int D_00706438[6] = {
    (unsigned int)D_0070C000, (unsigned int)D_0070C000, 0x00000014U, 0x00000008U, (unsigned int)D_00706044,
    0x00000000U,
};

unsigned int D_00706450[6] = {
    (unsigned int)D_0070BFF0, (unsigned int)D_0070BFF0, 0x00000015U, 0x00000009U, (unsigned int)D_0070604C,
    0x00000000U,
};

unsigned int D_00706468[6] = {
    (unsigned int)D_0070BFD8, (unsigned int)D_0070BFD8, 0x00000016U, 0x00000009U, 0x00706055U, 0x00000000U,
};

unsigned int D_00706480[6] = {
    (unsigned int)D_0070BFC0, (unsigned int)D_0070BFC0, 0x00000017U, 0x00000009U, 0x0070605EU, 0x00000000U,
};

unsigned int D_00706498[6] = {
    (unsigned int)D_0070BFA0, (unsigned int)D_0070BFA0, 0x00000018U, 0x00000009U, 0x00706067U, 0x00000000U,
};

unsigned int D_007064B0[6] = {
    (unsigned int)D_0070BF88, (unsigned int)D_0070BF88, 0x00000019U, 0x00000009U, (unsigned int)D_00706070,
    0x00000000U,
};

unsigned int D_007064C8[6] = {
    (unsigned int)D_0070BF70, (unsigned int)D_0070BF70, 0x0000001AU, 0x00000009U, 0x00706079U, 0x00000000U,
};

unsigned int D_007064E0[6] = {
    (unsigned int)D_0070BF68, (unsigned int)D_0070BF68, 0x0000001BU, 0x00000008U, 0x00706082U, 0x00000000U,
};

unsigned int D_007064F8[6] = {
    (unsigned int)D_0070BF58, (unsigned int)D_0070BF58, 0x0000001CU, 0x00000009U, 0x0070608AU, 0x00000000U,
};

unsigned int D_00706510[6] = {
    (unsigned int)D_0070BF50, (unsigned int)D_0070BF48, 0x0000001DU, 0x00000005U, 0x00706093U, 0x00000000U,
};

unsigned int D_00706528[6] = {
    (unsigned int)D_0070BF40, (unsigned int)D_0070BF38, 0x0000001EU, 0x00000005U, (unsigned int)D_00706098,
    0x00000000U,
};

Asn1Object D_00706540 = { D_0070BF30, D_0070BF28, 31, 5, (unsigned char *)D_0070609D, 0 };

unsigned int D_00706558[6] = {
    (unsigned int)D_0070BF20, (unsigned int)D_0070BF18, 0x00000020U, 0x00000005U, 0x007060A2U, 0x00000000U,
};

unsigned int D_00706570[6] = {
    (unsigned int)D_0070BF08, (unsigned int)D_0070BEF8, 0x00000021U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00706588[6] = {
    (unsigned int)D_0070BEE8, (unsigned int)D_0070BED8, 0x00000022U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_007065A0[6] = {
    (unsigned int)D_0070BEC8, (unsigned int)D_0070BEB8, 0x00000023U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_007065B8[6] = {
    (unsigned int)D_0070BEA8, (unsigned int)D_0070BE98, 0x00000024U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_007065D0[6] = {
    (unsigned int)D_0070BE90, (unsigned int)D_0070BE88, 0x00000025U, 0x00000008U, 0x007060A7U, 0x00000000U,
};

unsigned int D_007065E8[6] = {
    (unsigned int)D_0070BE80, (unsigned int)D_0070BE78, 0x00000026U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00706600[6] = {
    (unsigned int)D_0070BE70, (unsigned int)D_0070BE68, 0x00000027U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00706618[6] = {
    (unsigned int)D_0070BE60, (unsigned int)D_0070BE58, 0x00000028U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00706630[6] = {
    (unsigned int)D_0070BE50, (unsigned int)D_0070BE48, 0x00000029U, 0x00000005U, 0x007060AFU, 0x00000000U,
};

unsigned int D_00706648[6] = {
    (unsigned int)D_0070BE40, (unsigned int)D_0070BE28, 0x0000002AU, 0x00000005U, (unsigned int)D_007060B4,
    0x00000000U,
};

unsigned int D_00706660[6] = {
    (unsigned int)D_0070BE18, (unsigned int)D_0070BE08, 0x0000002BU, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00706678[6] = {
    (unsigned int)D_0070BDF8, (unsigned int)D_0070BDE8, 0x0000002CU, 0x00000008U, 0x007060B9U, 0x00000000U,
};

unsigned int D_00706690[6] = {
    (unsigned int)D_0070BDE0, (unsigned int)D_0070BDD8, 0x0000002DU, 0x00000005U, 0x007060C1U, 0x00000000U,
};

unsigned int D_007066A8[6] = {
    (unsigned int)D_0070BDC8, (unsigned int)D_0070BDB8, 0x0000002EU, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_007066C0[6] = {
    (unsigned int)D_0070BDB0, (unsigned int)D_0070BDB0, 0x0000002FU, 0x00000008U, 0x007060C6U, 0x00000000U,
};

unsigned int D_007066D8[6] = {
    (unsigned int)D_0070BDA8, (unsigned int)D_0070BD98, 0x00000030U, 0x00000009U, 0x007060CEU, 0x00000000U,
};

unsigned int D_007066F0[6] = {
    (unsigned int)D_0070BD80, (unsigned int)D_0070BD80, 0x00000031U, 0x00000009U, 0x007060D7U, 0x00000000U,
};

unsigned int D_00706708[6] = {
    (unsigned int)D_0070BD70, (unsigned int)D_0070BD70, 0x00000032U, 0x00000009U, (unsigned int)D_007060E0,
    0x00000000U,
};

unsigned int D_00706720[6] = {
    (unsigned int)D_0070BD60, (unsigned int)D_0070BD60, 0x00000033U, 0x00000009U, 0x007060E9U, 0x00000000U,
};

unsigned int D_00706738[6] = {
    (unsigned int)D_0070BD50, (unsigned int)D_0070BD50, 0x00000034U, 0x00000009U, 0x007060F2U, 0x00000000U,
};

unsigned int D_00706750[6] = {
    (unsigned int)D_0070BD38, (unsigned int)D_0070BD38, 0x00000035U, 0x00000009U, 0x007060FBU, 0x00000000U,
};

unsigned int D_00706768[6] = {
    (unsigned int)D_0070BD20, (unsigned int)D_0070BD20, 0x00000036U, 0x00000009U, (unsigned int)D_00706104,
    0x00000000U,
};

unsigned int D_00706780[6] = {
    (unsigned int)D_0070BD08, (unsigned int)D_0070BD08, 0x00000037U, 0x00000009U, 0x0070610DU, 0x00000000U,
};

unsigned int D_00706798[6] = {
    (unsigned int)D_0070BCE8, (unsigned int)D_0070BCE8, 0x00000038U, 0x00000009U, 0x00706116U, 0x00000000U,
};

unsigned int D_007067B0[6] = {
    (unsigned int)D_0070BCD8, (unsigned int)D_0070BCB8, 0x00000039U, 0x00000007U, 0x0070611FU, 0x00000000U,
};

unsigned int D_007067C8[6] = {
    (unsigned int)D_0070BCA8, (unsigned int)D_0070BC88, 0x0000003AU, 0x00000008U, 0x00706126U, 0x00000000U,
};

unsigned int D_007067E0[6] = {
    (unsigned int)D_0070BC78, (unsigned int)D_0070BC60, 0x0000003BU, 0x00000008U, 0x0070612EU, 0x00000000U,
};

unsigned int D_007067F8[6] = {
    (unsigned int)D_0070BC50, (unsigned int)D_0070BC40, 0x0000003CU, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00706810[6] = {
    (unsigned int)D_0070BC30, (unsigned int)D_0070BC20, 0x0000003DU, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00706828[6] = {
    (unsigned int)D_0070BC10, (unsigned int)D_0070BC00, 0x0000003EU, 0x00000000U, 0x00000000U, 0x00000000U,
};

Asn1Object D_00706840 = { D_0070BBF0, D_0070BBE0, 63, 0, 0, 0 };

Asn1Object D_00706858 = { D_0070BBD8, D_0070BBD0, 64, 5, (unsigned char *)D_00706136, 0 };

unsigned int D_00706870[6] = {
    (unsigned int)D_0070BBC0, (unsigned int)D_0070BBA8, 0x00000041U, 0x00000009U, 0x0070613BU, 0x00000000U,
};

unsigned int D_00706888[6] = {
    (unsigned int)D_0070BBA0, (unsigned int)D_0070BB90, 0x00000042U, 0x00000005U, (unsigned int)D_00706144,
    0x00000000U,
};

unsigned int D_007068A0[6] = {
    (unsigned int)D_0070BB88, (unsigned int)D_0070BB70, 0x00000043U, 0x00000005U, 0x00706149U, 0x00000000U,
};

unsigned int D_007068B8[6] = {
    (unsigned int)D_0070BB58, (unsigned int)D_0070BB58, 0x00000044U, 0x00000009U, 0x0070614EU, 0x00000000U,
};

unsigned int D_007068D0[6] = {
    (unsigned int)D_0070BB40, (unsigned int)D_0070BB40, 0x00000045U, 0x00000009U, 0x00706157U, 0x00000000U,
};

unsigned int D_007068E8[6] = {
    (unsigned int)D_0070BB30, (unsigned int)D_0070BB20, 0x00000046U, 0x00000005U, (unsigned int)D_00706160,
    0x00000000U,
};

unsigned int D_00706900[6] = {
    (unsigned int)D_0070BB10, (unsigned int)D_0070BAF8, 0x00000047U, 0x00000009U, 0x00706165U, 0x00000000U,
};

unsigned int D_00706918[6] = {
    (unsigned int)D_0070BAE8, (unsigned int)D_0070BAD0, 0x00000048U, 0x00000009U, 0x0070616EU, 0x00000000U,
};

unsigned int D_00706930[6] = {
    (unsigned int)D_0070BAC0, (unsigned int)D_0070BAA8, 0x00000049U, 0x00000009U, 0x00706177U, 0x00000000U,
};

unsigned int D_00706948[6] = {
    (unsigned int)D_0070BA90, (unsigned int)D_0070BA70, 0x0000004AU, 0x00000009U, (unsigned int)D_00706180,
    0x00000000U,
};

unsigned int D_00706960[6] = {
    (unsigned int)D_0070BA60, (unsigned int)D_0070BA48, 0x0000004BU, 0x00000009U, 0x00706189U, 0x00000000U,
};

unsigned int D_00706978[6] = {
    (unsigned int)D_0070BA38, (unsigned int)D_0070BA20, 0x0000004CU, 0x00000009U, 0x00706192U, 0x00000000U,
};

unsigned int D_00706990[6] = {
    (unsigned int)D_0070BA10, (unsigned int)D_0070B9F0, 0x0000004DU, 0x00000009U, 0x0070619BU, 0x00000000U,
};

unsigned int D_007069A8[6] = {
    (unsigned int)D_0070B9E0, (unsigned int)D_0070B9C8, 0x0000004EU, 0x00000009U, (unsigned int)D_007061A4,
    0x00000000U,
};

unsigned int D_007069C0[6] = {
    (unsigned int)D_0070B9B8, (unsigned int)D_0070B998, 0x0000004FU, 0x00000009U, 0x007061ADU, 0x00000000U,
};

unsigned int D_007069D8[6] = {
    (unsigned int)D_0070B988, (unsigned int)D_0070B978, 0x00000050U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_007069F0[6] = {
    (unsigned int)D_0070B970, (unsigned int)D_0070B970, 0x00000051U, 0x00000002U, 0x007061B6U, 0x00000000U,
};

unsigned int D_00706A08[6] = {
    (unsigned int)D_0070B958, (unsigned int)D_0070B938, 0x00000052U, 0x00000003U, (unsigned int)D_007061B8,
    0x00000000U,
};

unsigned int D_00706A20[6] = {
    (unsigned int)D_0070B928, (unsigned int)D_0070B910, 0x00000053U, 0x00000003U,
    ((unsigned int)D_007061B8 + 3), 0x00000000U,
};

unsigned int D_00706A38[6] = {
    (unsigned int)D_0070B8F8, (unsigned int)D_0070B8D8, 0x00000054U, 0x00000003U, 0x007061BEU, 0x00000000U,
};

unsigned int D_00706A50[6] = {
    (unsigned int)D_0070B8C8, (unsigned int)D_0070B8A8, 0x00000055U, 0x00000003U, 0x007061C1U, 0x00000000U,
};

unsigned int D_00706A68[6] = {
    (unsigned int)D_0070B898, (unsigned int)D_0070B878, 0x00000056U, 0x00000003U, (unsigned int)D_007061C4,
    0x00000000U,
};

unsigned int D_00706A80[6] = {
    (unsigned int)D_0070B860, (unsigned int)D_0070B840, 0x00000057U, 0x00000003U,
    ((unsigned int)D_007061C4 + 3), 0x00000000U,
};

unsigned int D_00706A98[6] = {
    (unsigned int)D_0070B830, (unsigned int)D_0070B818, 0x00000058U, 0x00000003U, 0x007061CAU, 0x00000000U,
};

unsigned int D_00706AB0[6] = {
    (unsigned int)D_0070B800, (unsigned int)D_0070B7E0, 0x00000059U, 0x00000003U, 0x007061CDU, 0x00000000U,
};

unsigned int D_00706AC8[6] = {
    (unsigned int)D_0070B7C8, (unsigned int)D_0070B7A8, 0x0000005AU, 0x00000003U, (unsigned int)D_007061D0,
    0x00000000U,
};

unsigned int D_00706AE0[6] = {
    (unsigned int)D_0070B7A0, (unsigned int)D_0070B798, 0x0000005BU, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00706AF8[6] = {
    (unsigned int)D_0070B790, (unsigned int)D_0070B788, 0x0000005CU, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00706B10[6] = {
    (unsigned int)D_0070B780, (unsigned int)D_0070B778, 0x0000005DU, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00706B28[6] = {
    (unsigned int)D_0070B770, (unsigned int)D_0070B768, 0x0000005EU, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00706B40[6] = {
    (unsigned int)D_0070B760, (unsigned int)D_0070B758, 0x0000005FU, 0x00000004U,
    ((unsigned int)D_007061D0 + 3), 0x00000000U,
};

unsigned int D_00706B58[6] = {
    (unsigned int)D_0070B748, (unsigned int)D_0070B738, 0x00000060U, 0x00000004U, 0x007061D7U, 0x00000000U,
};

unsigned int D_00706B70[6] = {
    (unsigned int)D_0070B730, (unsigned int)D_0070B728, 0x00000061U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00706B88[6] = {
    (unsigned int)D_0070B718, (unsigned int)D_0070B708, 0x00000062U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00706BA0[6] = {
    (unsigned int)D_0070B700, (unsigned int)D_0070B6F0, 0x00000063U, 0x00000003U, 0x007061DBU, 0x00000000U,
};

unsigned int D_00706BB8[6] = {
    (unsigned int)D_0070B6E8, (unsigned int)D_0070B6E0, 0x00000064U, 0x00000003U, 0x007061DEU, 0x00000000U,
};

unsigned int D_00706BD0[6] = {
    (unsigned int)D_0070B6D8, (unsigned int)D_0070B6C8, 0x00000065U, 0x00000003U, 0x007061E1U, 0x00000000U,
};

unsigned int D_00706BE8[6] = {
    (unsigned int)D_0070B6C0, (unsigned int)D_0070B6A8, 0x00000066U, 0x00000003U, (unsigned int)D_007061E4,
    0x00000000U,
};

unsigned int D_00706C00[6] = {
    (unsigned int)D_0070B690, (unsigned int)D_0070B670, 0x00000067U, 0x00000003U,
    ((unsigned int)D_007061E4 + 3), 0x00000000U,
};

unsigned int D_00706C18[6] = {
    (unsigned int)D_0070B660, (unsigned int)D_0070B650, 0x00000068U, 0x00000005U, 0x007061EAU, 0x00000000U,
};

unsigned int D_00706C30[6] = {
    (unsigned int)D_0070B648, (unsigned int)D_0070B638, 0x00000069U, 0x00000003U, 0x007061EFU, 0x00000000U,
};

unsigned int D_00706C48[6] = {
    (unsigned int)D_0070B630, (unsigned int)D_0070B628, 0x0000006AU, 0x00000003U, 0x007061F2U, 0x00000000U,
};

unsigned int D_00706C60[6] = {
    (unsigned int)D_0070B620, (unsigned int)D_0070B610, 0x0000006BU, 0x00000003U, 0x007061F5U, 0x00000000U,
};

unsigned int D_00706C78[6] = {
    (unsigned int)D_0070B600, (unsigned int)D_0070B5F0, 0x0000006CU, 0x00000009U, (unsigned int)D_007061F8,
    0x00000000U,
};

unsigned int D_00706C90[6] = {
    (unsigned int)D_0070B5E0, (unsigned int)D_0070B5D0, 0x0000006DU, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00706CA8[6] = {
    (unsigned int)D_0070B5C0, (unsigned int)D_0070B5B0, 0x0000006EU, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00706CC0[6] = {
    (unsigned int)D_0070B5A0, (unsigned int)D_0070B590, 0x0000006FU, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00706CD8[6] = {
    (unsigned int)D_0070B578, (unsigned int)D_0070B578, 0x00000070U, 0x00000009U, 0x00706201U, 0x00000000U,
};

unsigned int D_00706CF0[6] = {
    (unsigned int)D_0070B568, (unsigned int)D_0070B558, 0x00000071U, 0x00000007U, 0x0070620AU, 0x00000000U,
};

unsigned int D_00706D08[6] = {
    (unsigned int)D_0070B548, (unsigned int)D_0070B538, 0x00000072U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00706D20[6] = {
    (unsigned int)D_0070B528, (unsigned int)D_0070B518, 0x00000073U, 0x00000005U, 0x00706211U, 0x00000000U,
};

unsigned int D_00706D38[6] = {
    (unsigned int)D_0070B510, (unsigned int)D_0070B500, 0x00000074U, 0x00000007U, 0x00706216U, 0x00000000U,
};

unsigned int D_00706D50[12] = {
    (unsigned int)D_0070B4F0, (unsigned int)D_0070B4E0, 0x00000075U, 0x00000005U, 0x0070621DU, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00706D80[6] = {
    (unsigned int)D_0070B4D0, (unsigned int)D_0070B4B8, 0x00000077U, 0x00000006U, 0x00706222U, 0x00000000U,
};

unsigned int D_00706D98[6] = {
    (unsigned int)D_0070B4B0, (unsigned int)D_0070B4A8, 0x00000078U, 0x00000008U, (unsigned int)D_00706228,
    0x00000000U,
};

unsigned int D_00706DB0[6] = {
    (unsigned int)D_0070B4A0, (unsigned int)D_0070B498, 0x00000079U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00706DC8[6] = {
    (unsigned int)D_0070B490, (unsigned int)D_0070B488, 0x0000007AU, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00706DE0[6] = {
    (unsigned int)D_0070B480, (unsigned int)D_0070B478, 0x0000007BU, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00706DF8[6] = {
    (unsigned int)D_0070B470, (unsigned int)D_0070B458, 0x0000007CU, 0x00000005U, (unsigned int)D_00706230,
    0x00000000U,
};

unsigned int D_00706E10[6] = {
    (unsigned int)D_0070B450, (unsigned int)D_0070B438, 0x0000007DU, 0x00000005U, 0x00706235U, 0x00000000U,
};

unsigned int D_00706E28[66] = {
    (unsigned int)D_0070B420, (unsigned int)D_0070B400, 0x0000007EU, 0x00000003U, 0x0070623AU, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00706F30[12] = {
    (unsigned int)D_0070B3F8, (unsigned int)D_0070B3D8, 0x00000089U, 0x0000000AU, 0x0070623DU, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00706F60[6] = {
    (unsigned int)D_0070B3D0, (unsigned int)D_0070B3B0, 0x0000008BU, 0x00000009U, 0x00706247U, 0x00000000U,
};

char D_0070C190[16] = "undefined";

char D_0070C1A0[16] = "UNDEF";
#else
unsigned int D_00717270[6] = {
    (unsigned int)D_0071D188, (unsigned int)D_0071D188, 0x00000001U, 0x00000006U,
    ((unsigned int)(unsigned char *)D_00716FD8 + 1), 0x00000000U,
};

unsigned int D_00717288[6] = {
    (unsigned int)D_0071D180, (unsigned int)D_0071D180, 0x00000002U, 0x00000007U, 0x00716FDFU, 0x00000000U,
};

unsigned int D_007172A0[6] = {
    (unsigned int)D_0071D178, (unsigned int)D_0071D170, 0x00000003U, 0x00000008U, 0x00716FE6U, 0x00000000U,
};

unsigned int D_007172B8[6] = {
    (unsigned int)D_0071D168, (unsigned int)D_0071D160, 0x00000004U, 0x00000008U, 0x00716FEEU, 0x00000000U,
};

unsigned int D_007172D0[6] = {
    (unsigned int)D_0071D158, (unsigned int)D_0071D150, 0x00000005U, 0x00000008U, 0x00716FF6U, 0x00000000U,
};

unsigned int D_007172E8[6] = {
    (unsigned int)D_0071D140, (unsigned int)D_0071D140, 0x00000006U, 0x00000009U, 0x00716FFEU, 0x00000000U,
};

unsigned int D_00717300[6] = {
    (unsigned int)D_0071D138, (unsigned int)D_0071D120, 0x00000007U, 0x00000009U, 0x00717007U, 0x00000000U,
};

unsigned int D_00717318[6] = {
    (unsigned int)D_0071D118, (unsigned int)D_0071D100, 0x00000008U, 0x00000009U, (unsigned int)D_00717010,
    0x00000000U,
};

unsigned int D_00717330[6] = {
    (unsigned int)D_0071D0E8, (unsigned int)D_0071D0E8, 0x00000009U, 0x00000009U, 0x00717019U, 0x00000000U,
};

unsigned int D_00717348[6] = {
    (unsigned int)D_0071D0D0, (unsigned int)D_0071D0D0, 0x0000000AU, 0x00000009U, 0x00717022U, 0x00000000U,
};

unsigned int D_00717360[6] = {
    (unsigned int)D_0071D0C8, (unsigned int)D_0071D0C8, 0x0000000BU, 0x00000001U, 0x0071702BU, 0x00000000U,
};

unsigned int D_00717378[6] = {
    (unsigned int)D_0071D0C0, (unsigned int)D_0071D0C0, 0x0000000CU, 0x00000002U, (unsigned int)D_0071702C,
    0x00000000U,
};

unsigned int D_00717390[6] = {
    (unsigned int)D_0071D0B8, (unsigned int)D_0071D0A8, 0x0000000DU, 0x00000003U,
    ((unsigned int)D_0071702C + 2), 0x00000000U,
};

unsigned int D_007173A8[6] = {
    (unsigned int)D_0071D0A0, (unsigned int)D_0071D090, 0x0000000EU, 0x00000003U, 0x00717031U, 0x00000000U,
};

unsigned int D_007173C0[6] = {
    (unsigned int)D_0071D088, (unsigned int)D_0071D078, 0x0000000FU, 0x00000003U, (unsigned int)D_00717034,
    0x00000000U,
};

unsigned int D_007173D8[6] = {
    (unsigned int)D_0071D070, (unsigned int)D_0071D058, 0x00000010U, 0x00000003U,
    ((unsigned int)D_00717034 + 3), 0x00000000U,
};

unsigned int D_007173F0[6] = {
    (unsigned int)D_0071D050, (unsigned int)D_0071D038, 0x00000011U, 0x00000003U, 0x0071703AU, 0x00000000U,
};

unsigned int D_00717408[6] = {
    (unsigned int)D_0071D030, (unsigned int)D_0071D018, 0x00000012U, 0x00000003U, 0x0071703DU, 0x00000000U,
};

unsigned int D_00717420[6] = {
    (unsigned int)D_0071D010, (unsigned int)D_0071D008, 0x00000013U, 0x00000004U, (unsigned int)D_00717040,
    0x00000000U,
};

unsigned int D_00717438[6] = {
    (unsigned int)D_0071D000, (unsigned int)D_0071D000, 0x00000014U, 0x00000008U, (unsigned int)D_00717044,
    0x00000000U,
};

unsigned int D_00717450[6] = {
    (unsigned int)D_0071CFF0, (unsigned int)D_0071CFF0, 0x00000015U, 0x00000009U, (unsigned int)D_0071704C,
    0x00000000U,
};

unsigned int D_00717468[6] = {
    (unsigned int)D_0071CFD8, (unsigned int)D_0071CFD8, 0x00000016U, 0x00000009U, 0x00717055U, 0x00000000U,
};

unsigned int D_00717480[6] = {
    (unsigned int)D_0071CFC0, (unsigned int)D_0071CFC0, 0x00000017U, 0x00000009U, 0x0071705EU, 0x00000000U,
};

Asn1Object D_00717498 = { D_0071CFA0, D_0071CFA0, 24, 9, (unsigned char *)D_00717067, 0 };

unsigned int D_007174B0[6] = {
    (unsigned int)D_0071CF88, (unsigned int)D_0071CF88, 0x00000019U, 0x00000009U, (unsigned int)D_00717070,
    0x00000000U,
};

unsigned int D_007174C8[6] = {
    (unsigned int)D_0071CF70, (unsigned int)D_0071CF70, 0x0000001AU, 0x00000009U, 0x00717079U, 0x00000000U,
};

unsigned int D_007174E0[6] = {
    (unsigned int)D_0071CF68, (unsigned int)D_0071CF68, 0x0000001BU, 0x00000008U, 0x00717082U, 0x00000000U,
};

unsigned int D_007174F8[6] = {
    (unsigned int)D_0071CF58, (unsigned int)D_0071CF58, 0x0000001CU, 0x00000009U, 0x0071708AU, 0x00000000U,
};

unsigned int D_00717510[6] = {
    (unsigned int)D_0071CF50, (unsigned int)D_0071CF48, 0x0000001DU, 0x00000005U, 0x00717093U, 0x00000000U,
};

Asn1Object D_00717528 = { D_0071CF40, D_0071CF38, 30, 5, (unsigned char *)D_00717098, 0 };

Asn1Object D_00717540 = { D_0071CF30, D_0071CF28, 31, 5, (unsigned char *)D_0071709D, 0 };

unsigned int D_00717558[6] = {
    (unsigned int)D_0071CF20, (unsigned int)D_0071CF18, 0x00000020U, 0x00000005U, 0x007170A2U, 0x00000000U,
};

unsigned int D_00717570[6] = {
    (unsigned int)D_0071CF08, (unsigned int)D_0071CEF8, 0x00000021U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00717588[6] = {
    (unsigned int)D_0071CEE8, (unsigned int)D_0071CED8, 0x00000022U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_007175A0[6] = {
    (unsigned int)D_0071CEC8, (unsigned int)D_0071CEB8, 0x00000023U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_007175B8[6] = {
    (unsigned int)D_0071CEA8, (unsigned int)D_0071CE98, 0x00000024U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_007175D0[6] = {
    (unsigned int)D_0071CE90, (unsigned int)D_0071CE88, 0x00000025U, 0x00000008U, 0x007170A7U, 0x00000000U,
};

Asn1Object D_007175E8 = { D_0071CE80, D_0071CE78, 38, 0, 0, 0 };

Asn1Object D_00717600 = { D_0071CE70, D_0071CE68, 39, 0, 0, 0 };

Asn1Object D_00717618 = { D_0071CE60, D_0071CE58, 40, 0, 0, 0 };

unsigned int D_00717630[6] = {
    (unsigned int)D_0071CE50, (unsigned int)D_0071CE48, 0x00000029U, 0x00000005U, 0x007170AFU, 0x00000000U,
};

unsigned int D_00717648[6] = {
    (unsigned int)D_0071CE40, (unsigned int)D_0071CE28, 0x0000002AU, 0x00000005U, (unsigned int)D_007170B4,
    0x00000000U,
};

unsigned int D_00717660[6] = {
    (unsigned int)D_0071CE18, (unsigned int)D_0071CE08, 0x0000002BU, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00717678[6] = {
    (unsigned int)D_0071CDF8, (unsigned int)D_0071CDE8, 0x0000002CU, 0x00000008U, 0x007170B9U, 0x00000000U,
};

Asn1Object D_00717690 = { D_0071CDE0, D_0071CDD8, 45, 5, (unsigned char *)D_007170C1, 0 };

unsigned int D_007176A8[6] = {
    (unsigned int)D_0071CDC8, (unsigned int)D_0071CDB8, 0x0000002EU, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_007176C0[6] = {
    (unsigned int)D_0071CDB0, (unsigned int)D_0071CDB0, 0x0000002FU, 0x00000008U, 0x007170C6U, 0x00000000U,
};

unsigned int D_007176D8[6] = {
    (unsigned int)D_0071CDA8, (unsigned int)D_0071CD98, 0x00000030U, 0x00000009U, 0x007170CEU, 0x00000000U,
};

Asn1Object D_007176F0 = { D_0071CD80, D_0071CD80, 49, 9, (unsigned char *)D_007170D7, 0 };

Asn1Object D_00717708 = { D_0071CD70, D_0071CD70, 50, 9, (unsigned char *)D_007170E0, 0 };

Asn1Object D_00717720 = { D_0071CD60, D_0071CD60, 51, 9, (unsigned char *)D_007170E9, 0 };

Asn1Object D_00717738 = { D_0071CD50, D_0071CD50, 52, 9, (unsigned char *)D_007170F2, 0 };

unsigned int D_00717750[6] = {
    (unsigned int)D_0071CD38, (unsigned int)D_0071CD38, 0x00000035U, 0x00000009U, 0x007170FBU, 0x00000000U,
};

unsigned int D_00717768[6] = {
    (unsigned int)D_0071CD20, (unsigned int)D_0071CD20, 0x00000036U, 0x00000009U, (unsigned int)D_00717104,
    0x00000000U,
};

unsigned int D_00717780[6] = {
    (unsigned int)D_0071CD08, (unsigned int)D_0071CD08, 0x00000037U, 0x00000009U, 0x0071710DU, 0x00000000U,
};

unsigned int D_00717798[6] = {
    (unsigned int)D_0071CCE8, (unsigned int)D_0071CCE8, 0x00000038U, 0x00000009U, 0x00717116U, 0x00000000U,
};

unsigned int D_007177B0[6] = {
    (unsigned int)D_0071CCD8, (unsigned int)D_0071CCB8, 0x00000039U, 0x00000007U, 0x0071711FU, 0x00000000U,
};

unsigned int D_007177C8[6] = {
    (unsigned int)D_0071CCA8, (unsigned int)D_0071CC88, 0x0000003AU, 0x00000008U, 0x00717126U, 0x00000000U,
};

unsigned int D_007177E0[6] = {
    (unsigned int)D_0071CC78, (unsigned int)D_0071CC60, 0x0000003BU, 0x00000008U, 0x0071712EU, 0x00000000U,
};

Asn1Object D_007177F8 = { D_0071CC50, D_0071CC40, 60, 0, 0, 0 };

unsigned int D_00717810[6] = {
    (unsigned int)D_0071CC30, (unsigned int)D_0071CC20, 0x0000003DU, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00717828[6] = {
    (unsigned int)D_0071CC10, (unsigned int)D_0071CC00, 0x0000003EU, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00717840[6] = {
    (unsigned int)D_0071CBF0, (unsigned int)D_0071CBE0, 0x0000003FU, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00717858[6] = {
    (unsigned int)D_0071CBD8, (unsigned int)D_0071CBD0, 0x00000040U, 0x00000005U, 0x00717136U, 0x00000000U,
};

unsigned int D_00717870[6] = {
    (unsigned int)D_0071CBC0, (unsigned int)D_0071CBA8, 0x00000041U, 0x00000009U, 0x0071713BU, 0x00000000U,
};

unsigned int D_00717888[6] = {
    (unsigned int)D_0071CBA0, (unsigned int)D_0071CB90, 0x00000042U, 0x00000005U, (unsigned int)D_00717144,
    0x00000000U,
};

unsigned int D_007178A0[6] = {
    (unsigned int)D_0071CB88, (unsigned int)D_0071CB70, 0x00000043U, 0x00000005U, 0x00717149U, 0x00000000U,
};

unsigned int D_007178B8[6] = {
    (unsigned int)D_0071CB58, (unsigned int)D_0071CB58, 0x00000044U, 0x00000009U, 0x0071714EU, 0x00000000U,
};

unsigned int D_007178D0[6] = {
    (unsigned int)D_0071CB40, (unsigned int)D_0071CB40, 0x00000045U, 0x00000009U, 0x00717157U, 0x00000000U,
};

unsigned int D_007178E8[6] = {
    (unsigned int)D_0071CB30, (unsigned int)D_0071CB20, 0x00000046U, 0x00000005U, (unsigned int)D_00717160,
    0x00000000U,
};

unsigned int D_00717900[6] = {
    (unsigned int)D_0071CB10, (unsigned int)D_0071CAF8, 0x00000047U, 0x00000009U, 0x00717165U, 0x00000000U,
};

unsigned int D_00717918[6] = {
    (unsigned int)D_0071CAE8, (unsigned int)D_0071CAD0, 0x00000048U, 0x00000009U, 0x0071716EU, 0x00000000U,
};

unsigned int D_00717930[6] = {
    (unsigned int)D_0071CAC0, (unsigned int)D_0071CAA8, 0x00000049U, 0x00000009U, 0x00717177U, 0x00000000U,
};

unsigned int D_00717948[6] = {
    (unsigned int)D_0071CA90, (unsigned int)D_0071CA70, 0x0000004AU, 0x00000009U, (unsigned int)D_00717180,
    0x00000000U,
};

unsigned int D_00717960[6] = {
    (unsigned int)D_0071CA60, (unsigned int)D_0071CA48, 0x0000004BU, 0x00000009U, 0x00717189U, 0x00000000U,
};

unsigned int D_00717978[6] = {
    (unsigned int)D_0071CA38, (unsigned int)D_0071CA20, 0x0000004CU, 0x00000009U, 0x00717192U, 0x00000000U,
};

unsigned int D_00717990[6] = {
    (unsigned int)D_0071CA10, (unsigned int)D_0071C9F0, 0x0000004DU, 0x00000009U, 0x0071719BU, 0x00000000U,
};

unsigned int D_007179A8[6] = {
    (unsigned int)D_0071C9E0, (unsigned int)D_0071C9C8, 0x0000004EU, 0x00000009U, (unsigned int)D_007171A4,
    0x00000000U,
};

unsigned int D_007179C0[6] = {
    (unsigned int)D_0071C9B8, (unsigned int)D_0071C998, 0x0000004FU, 0x00000009U, 0x007171ADU, 0x00000000U,
};

unsigned int D_007179D8[6] = {
    (unsigned int)D_0071C988, (unsigned int)D_0071C978, 0x00000050U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_007179F0[6] = {
    (unsigned int)D_0071C970, (unsigned int)D_0071C970, 0x00000051U, 0x00000002U, 0x007171B6U, 0x00000000U,
};

unsigned int D_00717A08[6] = {
    (unsigned int)D_0071C958, (unsigned int)D_0071C938, 0x00000052U, 0x00000003U, (unsigned int)D_007171B8,
    0x00000000U,
};

unsigned int D_00717A20[6] = {
    (unsigned int)D_0071C928, (unsigned int)D_0071C910, 0x00000053U, 0x00000003U,
    ((unsigned int)D_007171B8 + 3), 0x00000000U,
};

unsigned int D_00717A38[6] = {
    (unsigned int)D_0071C8F8, (unsigned int)D_0071C8D8, 0x00000054U, 0x00000003U, 0x007171BEU, 0x00000000U,
};

unsigned int D_00717A50[6] = {
    (unsigned int)D_0071C8C8, (unsigned int)D_0071C8A8, 0x00000055U, 0x00000003U, 0x007171C1U, 0x00000000U,
};

unsigned int D_00717A68[6] = {
    (unsigned int)D_0071C898, (unsigned int)D_0071C878, 0x00000056U, 0x00000003U, (unsigned int)D_007171C4,
    0x00000000U,
};

unsigned int D_00717A80[6] = {
    (unsigned int)D_0071C860, (unsigned int)D_0071C840, 0x00000057U, 0x00000003U,
    ((unsigned int)D_007171C4 + 3), 0x00000000U,
};

unsigned int D_00717A98[6] = {
    (unsigned int)D_0071C830, (unsigned int)D_0071C818, 0x00000058U, 0x00000003U, 0x007171CAU, 0x00000000U,
};

unsigned int D_00717AB0[6] = {
    (unsigned int)D_0071C800, (unsigned int)D_0071C7E0, 0x00000059U, 0x00000003U, 0x007171CDU, 0x00000000U,
};

unsigned int D_00717AC8[6] = {
    (unsigned int)D_0071C7C8, (unsigned int)D_0071C7A8, 0x0000005AU, 0x00000003U, (unsigned int)D_007171D0,
    0x00000000U,
};

unsigned int D_00717AE0[6] = {
    (unsigned int)D_0071C7A0, (unsigned int)D_0071C798, 0x0000005BU, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00717AF8[6] = {
    (unsigned int)D_0071C790, (unsigned int)D_0071C788, 0x0000005CU, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00717B10[6] = {
    (unsigned int)D_0071C780, (unsigned int)D_0071C778, 0x0000005DU, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00717B28[6] = {
    (unsigned int)D_0071C770, (unsigned int)D_0071C768, 0x0000005EU, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00717B40[6] = {
    (unsigned int)D_0071C760, (unsigned int)D_0071C758, 0x0000005FU, 0x00000004U,
    ((unsigned int)D_007171D0 + 3), 0x00000000U,
};

unsigned int D_00717B58[6] = {
    (unsigned int)D_0071C748, (unsigned int)D_0071C738, 0x00000060U, 0x00000004U, 0x007171D7U, 0x00000000U,
};

unsigned int D_00717B70[6] = {
    (unsigned int)D_0071C730, (unsigned int)D_0071C728, 0x00000061U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00717B88[6] = {
    (unsigned int)D_0071C718, (unsigned int)D_0071C708, 0x00000062U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00717BA0[6] = {
    (unsigned int)D_0071C700, (unsigned int)D_0071C6F0, 0x00000063U, 0x00000003U, 0x007171DBU, 0x00000000U,
};

unsigned int D_00717BB8[6] = {
    (unsigned int)D_0071C6E8, (unsigned int)D_0071C6E0, 0x00000064U, 0x00000003U, 0x007171DEU, 0x00000000U,
};

unsigned int D_00717BD0[6] = {
    (unsigned int)D_0071C6D8, (unsigned int)D_0071C6C8, 0x00000065U, 0x00000003U, 0x007171E1U, 0x00000000U,
};

unsigned int D_00717BE8[6] = {
    (unsigned int)D_0071C6C0, (unsigned int)D_0071C6A8, 0x00000066U, 0x00000003U, (unsigned int)D_007171E4,
    0x00000000U,
};

unsigned int D_00717C00[6] = {
    (unsigned int)D_0071C690, (unsigned int)D_0071C670, 0x00000067U, 0x00000003U,
    ((unsigned int)D_007171E4 + 3), 0x00000000U,
};

Asn1Object D_00717C18 = { D_0071C660, D_0071C650, 104, 5, (unsigned char *)D_007171EA, 0 };

Asn1Object D_00717C30 = { D_0071C648, D_0071C638, 105, 3, (unsigned char *)D_007171EF, 0 };

unsigned int D_00717C48[6] = {
    (unsigned int)D_0071C630, (unsigned int)D_0071C628, 0x0000006AU, 0x00000003U, 0x007171F2U, 0x00000000U,
};

unsigned int D_00717C60[6] = {
    (unsigned int)D_0071C620, (unsigned int)D_0071C610, 0x0000006BU, 0x00000003U, 0x007171F5U, 0x00000000U,
};

unsigned int D_00717C78[6] = {
    (unsigned int)D_0071C600, (unsigned int)D_0071C5F0, 0x0000006CU, 0x00000009U, (unsigned int)D_007171F8,
    0x00000000U,
};

unsigned int D_00717C90[6] = {
    (unsigned int)D_0071C5E0, (unsigned int)D_0071C5D0, 0x0000006DU, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00717CA8[6] = {
    (unsigned int)D_0071C5C0, (unsigned int)D_0071C5B0, 0x0000006EU, 0x00000000U, 0x00000000U, 0x00000000U,
};

Asn1Object D_00717CC0 = { D_0071C5A0, D_0071C590, 111, 0, 0, 0 };

unsigned int D_00717CD8[6] = {
    (unsigned int)D_0071C578, (unsigned int)D_0071C578, 0x00000070U, 0x00000009U, 0x00717201U, 0x00000000U,
};

unsigned int D_00717CF0[6] = {
    (unsigned int)D_0071C568, (unsigned int)D_0071C558, 0x00000071U, 0x00000007U, 0x0071720AU, 0x00000000U,
};

unsigned int D_00717D08[6] = {
    (unsigned int)D_0071C548, (unsigned int)D_0071C538, 0x00000072U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00717D20[6] = {
    (unsigned int)D_0071C528, (unsigned int)D_0071C518, 0x00000073U, 0x00000005U, 0x00717211U, 0x00000000U,
};

unsigned int D_00717D38[6] = {
    (unsigned int)D_0071C510, (unsigned int)D_0071C500, 0x00000074U, 0x00000007U, 0x00717216U, 0x00000000U,
};

unsigned int D_00717D50[12] = {
    (unsigned int)D_0071C4F0, (unsigned int)D_0071C4E0, 0x00000075U, 0x00000005U, 0x0071721DU, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00717D80[6] = {
    (unsigned int)D_0071C4D0, (unsigned int)D_0071C4B8, 0x00000077U, 0x00000006U, 0x00717222U, 0x00000000U,
};

unsigned int D_00717D98[6] = {
    (unsigned int)D_0071C4B0, (unsigned int)D_0071C4A8, 0x00000078U, 0x00000008U, (unsigned int)D_00717228,
    0x00000000U,
};

unsigned int D_00717DB0[6] = {
    (unsigned int)D_0071C4A0, (unsigned int)D_0071C498, 0x00000079U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00717DC8[6] = {
    (unsigned int)D_0071C490, (unsigned int)D_0071C488, 0x0000007AU, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00717DE0[6] = {
    (unsigned int)D_0071C480, (unsigned int)D_0071C478, 0x0000007BU, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00717DF8[6] = {
    (unsigned int)D_0071C470, (unsigned int)D_0071C458, 0x0000007CU, 0x00000005U, (unsigned int)D_00717230,
    0x00000000U,
};

unsigned int D_00717E10[6] = {
    (unsigned int)D_0071C450, (unsigned int)D_0071C438, 0x0000007DU, 0x00000005U, 0x00717235U, 0x00000000U,
};

unsigned int D_00717E28[66] = {
    (unsigned int)D_0071C420, (unsigned int)D_0071C400, 0x0000007EU, 0x00000003U, 0x0071723AU, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00717F30[12] = {
    (unsigned int)D_0071C3F8, (unsigned int)D_0071C3D8, 0x00000089U, 0x0000000AU, 0x0071723DU, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00717F60[6] = {
    (unsigned int)D_0071C3D0, (unsigned int)D_0071C3B0, 0x0000008BU, 0x00000009U, 0x00717247U, 0x00000000U,
};

char D_0071D190[16] = "undefined";

char D_0071D1A0[16] = "UNDEF";
#endif

// src: PES6 src/overlays/https/func_00BB84B0.c func_00BB84B0
int OBJ_sn2nid(char *s) {
    ASN1_OBJECT o;
    ASN1_OBJECT *oo = &o;
    ASN1_OBJECT **op;
    ADDED_OBJ ad;
    ADDED_OBJ *adp;
    o.sn = s;
    if (added != 0) {
        ad.type = 1;
        ad.obj = &o;
        adp = (ADDED_OBJ *)lh_retrieve(added, (char *)(&ad));
        if (adp != 0) {
            return adp->obj->nid;
        }
    }
    op = (ASN1_OBJECT **)OBJ_bsearch((char *)(&oo), (char *)D_00717F78, 100, sizeof(ASN1_OBJECT *), (int (*)())sn_cmp);
    if (op == 0) {
        return 0;
    }
    return (*op)->nid;
}
