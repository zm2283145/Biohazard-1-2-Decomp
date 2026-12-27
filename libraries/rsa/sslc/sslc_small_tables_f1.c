// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > rsa > sslc > sslc_small_tables_f1.c */
/* NETHTTP.BIN: the object names, month names and strings of the HTTPS library that no function defines. */

/* One ASN.1 object: its short and long names, its number and its encoding. */
typedef struct {
    char *sn;
    char *ln;
    int nid;
    int length;
    unsigned char *data;
    int flags;
} Asn1Object;

extern char D_0071A030[];
extern char D_00716FD8[];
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
extern char D_00719F80[];
extern char D_00719FD0[];
extern char D_00719FD8[];
extern char D_00719FE0[];
extern char D_00719FE8[];
extern char D_00719FF0[];
extern char D_00719FF8[];
extern char D_0071A008[];
extern char D_0071A018[];
extern char D_0071A020[];
extern char D_0071A028[];
extern char D_0071A038[];
extern char D_0071A040[];
extern char D_0071A048[];
extern char D_0071A050[];
extern char D_0071C590[];
extern char D_0071C5A0[];
extern char D_0071C638[];
extern char D_0071C648[];
extern char D_0071C650[];
extern char D_0071C660[];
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
extern char D_0071D190[];
extern char D_0071D1A0[];
extern char D_0071D9E0[];
extern char D_0071D9E8[];
extern char D_0071D9F0[];
extern char D_0071DBA0[];
extern char D_0071F470[];
extern char D_0071F7D0[];
extern char D_0071F7D8[];
extern char D_0071F7E0[];
extern char D_0071F7E8[];
extern char D_0071F7F0[];
extern char D_0071F7F8[];
extern char D_0071F800[];
extern char D_0071F808[];
extern char D_0071F810[];
extern char D_0071F818[];
extern char D_0071F820[];
extern char D_0071F828[];

/* Used by sceBASE64Encoder. */
char *b64str = D_00719F80;

char D_00714E18[16] = "PsIIlibhttps2810";

/* Used by assemble_request. */
unsigned int D_00714E40[45] = {
    0, (unsigned int)D_0071A050, 2, 1, (unsigned int)D_0071A048, 3, 2, (unsigned int)D_0071A040, 3, 3,
    (unsigned int)D_0071A038, 0, 4, (unsigned int)D_0071A030, 2, 5, (unsigned int)D_0071A028, 2, 6,
    (unsigned int)D_0071A020, 2, 7, (unsigned int)D_0071A018, 0, 8, (unsigned int)D_0071A008, 0, 9,
    (unsigned int)D_00719FF8, 0, 0xa, (unsigned int)D_00719FF0, 0, 0xb, (unsigned int)D_00719FE8, 0, 0xc,
    (unsigned int)D_00719FE0, 0, 0xd, (unsigned int)D_00719FD8, 0, 0xe, (unsigned int)D_00719FD0, 0,
};

/* Used by OBJ_nid2ln, OBJ_nid2obj, OBJ_nid2sn. */
Asn1Object D_00717258 = { D_0071D1A0, D_0071D190, 0, 1, (unsigned char *)D_00716FD8, 0 };

Asn1Object D_00717498 = { D_0071CFA0, D_0071CFA0, 24, 9, (unsigned char *)D_00717067, 0 };

Asn1Object D_00717528 = { D_0071CF40, D_0071CF38, 30, 5, (unsigned char *)D_00717098, 0 };

Asn1Object D_00717540 = { D_0071CF30, D_0071CF28, 31, 5, (unsigned char *)D_0071709D, 0 };

Asn1Object D_007175E8 = { D_0071CE80, D_0071CE78, 38, 0, 0, 0 };

Asn1Object D_00717600 = { D_0071CE70, D_0071CE68, 39, 0, 0, 0 };

Asn1Object D_00717618 = { D_0071CE60, D_0071CE58, 40, 0, 0, 0 };

Asn1Object D_00717690 = { D_0071CDE0, D_0071CDD8, 45, 5, (unsigned char *)D_007170C1, 0 };

Asn1Object D_007176F0 = { D_0071CD80, D_0071CD80, 49, 9, (unsigned char *)D_007170D7, 0 };

Asn1Object D_00717708 = { D_0071CD70, D_0071CD70, 50, 9, (unsigned char *)D_007170E0, 0 };

Asn1Object D_00717720 = { D_0071CD60, D_0071CD60, 51, 9, (unsigned char *)D_007170E9, 0 };

Asn1Object D_00717738 = { D_0071CD50, D_0071CD50, 52, 9, (unsigned char *)D_007170F2, 0 };

Asn1Object D_007177F8 = { D_0071CC50, D_0071CC40, 60, 0, 0, 0 };

Asn1Object D_00717C18 = { D_0071C660, D_0071C650, 104, 5, (unsigned char *)D_007171EA, 0 };

Asn1Object D_00717C30 = { D_0071C648, D_0071C638, 105, 3, (unsigned char *)D_007171EF, 0 };

Asn1Object D_00717CC0 = { D_0071C5A0, D_0071C590, 111, 0, 0, 0 };

/* Used by OBJ_new_nid. */
unsigned int D_0071849C = 0x8c;

/* The objects added at run time (OBJ_obj2nid): none at first. */
void *added = 0;

/* Used by ssl3_generate_master_secret. */
unsigned int D_00718C20[5] = {
    (unsigned int)D_0071D9F0, (unsigned int)D_0071D9E8, (unsigned int)D_0071D9E0, 0, (unsigned int)D_0071DBA0,
};

/* Used by SSL_CIPHER_description. */
unsigned int D_00719944 = (unsigned int)D_0071F470;

/* Used by ASN1_UTCTIME_print. */
unsigned int D_00719A80[12] = {
    (unsigned int)D_0071F828, (unsigned int)D_0071F820, (unsigned int)D_0071F818, (unsigned int)D_0071F810,
    (unsigned int)D_0071F808, (unsigned int)D_0071F800, (unsigned int)D_0071F7F8, (unsigned int)D_0071F7F0,
    (unsigned int)D_0071F7E8, (unsigned int)D_0071F7E0, (unsigned int)D_0071F7D8, (unsigned int)D_0071F7D0,
};

char D_0071A030[] = "PUT";

/* Used by BN_num_bits_word. */
const char D_0071B438[16] = {
    0, 1, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4,
};

char D_0071D770[] = "RC4 part of RCOM 1.1.0 06-Mar-2001";

/* Used by get_yday, mktime. */
const unsigned short __mon_yday[2][13] = {
    { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334, 365 },
    { 0, 31, 60, 91, 121, 152, 182, 213, 244, 274, 305, 335, 366 },
};
