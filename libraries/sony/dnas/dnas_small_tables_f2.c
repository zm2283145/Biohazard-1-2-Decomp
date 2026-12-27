// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > sony > dnas > dnas_small_tables_f2.c */
/* NETDNAS.BIN: tables and strings of the HTTPS library's copy in the disc check. */

/* One ASN.1 object: its short and long names, its number and its encoding. */
typedef struct {
    char *sn;
    char *ln;
    int nid;
    int length;
    unsigned char *data;
    int flags;
} Asn1Object;

extern char D_0074C8F0[];
extern char D_0074C8F8[];
extern char D_0074C390[];
extern char D_0074D9A0[];
extern char D_0074D9D8[];
extern char D_0074DB50[];
extern char D_0074DB58[];
extern char D_0074DB60[];
extern char D_0074DD10[];
extern char f2_func_006D6A78[];
extern char func_006D64E8[];
extern char func_006D6538[];
extern char func_006E6028[];
extern char func_006E6160[];
extern char func_006E74B0[];
extern char func_006E74B8[];
extern char func_006E74E8[];
extern char func_006E7518[];
extern char func_006E7568[];
extern char func_006E75D0[];
extern char func_006E7608[];
extern char func_006E76E8[];
extern char func_006E9748[];
extern char func_006E9778[];
extern char func_006E9780[];
extern char func_006E97B8[];
extern char func_006E97C8[];
extern char func_006E9830[];
extern char func_006E98A0[];
extern char func_006E9920[];
extern char func_006E9928[];
extern char func_006E9930[];
extern char func_006E9A48[];
extern char func_006E9A98[];
extern char func_006EBBB0[];
extern char func_006EBDC0[];
extern char func_006EE628[];
extern char func_006EE658[];
extern char func_006EE978[];
extern char func_006EEEB8[];
extern char func_006EEF08[];
extern char func_006EF630[];
extern char func_006F4CD0[];
extern char func_006F4CE0[];
extern char func_006F4D48[];
extern char func_006F5940[];
extern char func_006FA6D8[];
extern char func_006FA720[];
extern char func_006FA728[];

unsigned int f2_D_00740670[31] = {
    0, 0x10, 0, 0xac, 0, 0x126, 0, 0, 0x4e, 0, 0x5e, 0, 0, 0x61, 0, 0xa2, 0, 0, 0x61, 0, 0xa2, 0, 0, 0x61, 0,
    0xa2, 0, 0, 0x61, 0, 0x9e,
};

unsigned int D_007548F4 = 0xffffffff;

unsigned int f2_D_007406FC = 0xffffffff;

unsigned int f2_D_00740700 = 0xffffffff;

unsigned int D_00754904 = 0xffffffff;

unsigned int D_00754908 = 1;

unsigned int D_00754910[7] = {
    0, 0, 0, 0, 0, 0, 2,
};

Asn1Object D_00742FF8 = { D_0074C8F8, D_0074C8F0, 94, 0, 0, 0 };

unsigned int D_0074396C = 0x8c;

unsigned int D_00743EB0[31] = {
    1, 0, (unsigned int)D_0074D9A0, 0, 0x301, (unsigned int)func_006FA6D8, (unsigned int)func_006FA728,
    (unsigned int)func_006FA720, (unsigned int)func_006EE628, (unsigned int)func_006EE628,
    (unsigned int)func_006E7608, (unsigned int)func_006EE628, (unsigned int)func_006E76E8,
    (unsigned int)func_006EE628, (unsigned int)func_006EE628, (unsigned int)func_006EE978,
    (unsigned int)func_006EBBB0, (unsigned int)func_006EBDC0, (unsigned int)func_006E7568,
    (unsigned int)func_006E75D0, (unsigned int)func_006E74B0, (unsigned int)func_006E74E8,
    (unsigned int)func_006E7518, (unsigned int)func_006EE658, (unsigned int)func_006E74B8, 0, 0, 0, 1, 0,
    (unsigned int)D_0074D9D8,
};

unsigned int D_00744070[48] = {
    2, (unsigned int)func_006E97C8, (unsigned int)func_006E98A0, (unsigned int)func_006E9830,
    (unsigned int)func_006EE628, (unsigned int)func_006EE628, (unsigned int)func_006EEF08,
    (unsigned int)func_006EEEB8, (unsigned int)func_006EF630, (unsigned int)func_006E9A98,
    (unsigned int)func_006EE978, (unsigned int)func_006EE978, (unsigned int)func_006E9920,
    (unsigned int)func_006E9928, (unsigned int)func_006E9930, (unsigned int)func_006E9A48,
    (unsigned int)func_006E97B8, (unsigned int)func_006E9778, (unsigned int)func_006E9780,
    (unsigned int)func_006EE658, (unsigned int)func_006E9748, 0, 0, 1, 0x36363636, 0x36363636, 0x36363636, 0x36363636,
    0x36363636, 0x36363636, 0x36363636, 0x36363636, 0x36363636, 0x36363636, 0x36363636, 0x36363636, 0x5c5c5c5c,
    0x5c5c5c5c, 0x5c5c5c5c, 0x5c5c5c5c, 0x5c5c5c5c, 0x5c5c5c5c, 0x5c5c5c5c, 0x5c5c5c5c, 0x5c5c5c5c, 0x5c5c5c5c,
    0x5c5c5c5c, 0x5c5c5c5c,
};

unsigned int D_00744140[1] = {
    (unsigned int)D_0074DD10,
};

char D_0074B080[] = "%02x";

char D_0074B088[] = "%d%s";

char D_0074B0C0[] = "0123456789";

char D_0074B100[] = "%s%s%s";

char D_0074B348[] = "SSLv2";

char D_0074B350[] = "SSLv3";

char D_0074B358[] = "TLSv1";

char D_0074B698[] = "<UNKNOWN>";

char D_0074B6A8[] = "commonName";

char D_0074B6B8[] = "%d.%ld";

char D_0074B6C0[] = ".%ld";

char D_0074BB50[] = "SCE_CREAT | SCE_RDWR";

char D_0074BB68[] = "SCE_CREAT | SCE_WRONLY";

char D_0074BB80[] = "SCE_RDWR";

char D_0074BB90[] = "SCE_WRONLY";

char D_0074BBA0[] = "SCE_CREAT | SCE_TRUNC | SCE_WRONLY";

char D_0074BBC8[] = "SCE_RDONLY";

char D_0074C8F0[] = "bf-ofb";

char D_0074C8F8[] = "BF-OFB";

char D_0074C920[] = "bf-cbc";

char D_0074C9A0[] = "X509v3 CRL Number";

char D_0074CA30[] = "X509v3 Subject Alternative Name";

char D_0074CAB0[] = "keyUsage";

char D_0074CBD0[] = "Netscape Renewal Url";

char D_0074D8E0[] = "RC4 part of RCOM 1.1.0 06-Mar-2001";

char D_0074F440[] = "RC4-64-MD5";

char D_0074F470[] = "SSLv3";

char D_0074F4A0[] = "RSA";

char D_0074F4C0[] = "MD5";

char D_0074F4F0[] = "3DES";

char D_0074F6B0[] = "(NONE)";

char D_0074F6B8[] = "TLSv1/SSLv3";
