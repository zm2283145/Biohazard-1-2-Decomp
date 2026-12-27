// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > sslc > sslc_small_tables_f2.c */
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

extern char D_0070BBD0[];
extern char D_0070BBE0[];
extern char D_00705FD8[];
extern char D_0070609D[];
extern char D_00706136[];
extern char D_0070BBD8[];
extern char D_0070BBF0[];
extern char D_0070BF28[];
extern char D_0070BF30[];
extern char D_0070C190[];
extern char D_0070C1A0[];
extern char D_0070E470[];

char D_00703E18[16] = "PsIIlibhttps2810";

/* Used by OBJ_nid2ln, OBJ_nid2obj, OBJ_nid2sn. */
Asn1Object D_00717258 = { D_0070C1A0, D_0070C190, 0, 1, (unsigned char *)D_00705FD8, 0 };

Asn1Object D_00706540 = { D_0070BF30, D_0070BF28, 31, 5, (unsigned char *)D_0070609D, 0 };

Asn1Object D_00706840 = { D_0070BBF0, D_0070BBE0, 63, 0, 0, 0 };

Asn1Object D_00706858 = { D_0070BBD8, D_0070BBD0, 64, 5, (unsigned char *)D_00706136, 0 };

/* Used by OBJ_new_nid. */
unsigned int D_0071849C = 0x8c;

/* The objects added at run time (OBJ_obj2nid): none at first. */
void *added = 0;

/* Used by SSL_CIPHER_description. */
unsigned int D_00719944 = (unsigned int)D_0070E470;

/* Used by delete_auto_headers, prepare_headers. */
char D_0071A070[] = "Accept";

char D_00709540[] = "Thu";

/* Used by sceHTTPSetDigestAuth. */
char D_0071A8E0[] = " algorithm=";

/* Used by sceHTTPSetDigestAuth. */
char D_0071A900[] = " nc=";

/* Used by sceHTTPParseAuthInfo. */
char D_0071A940[] = "Authentication-Info";

/* Used by sceHTTPSOpen. */
char D_0071AAF0[] = "cert file = %s\n";

/* Used by sceHTTPSOpen. */
char D_0071AB50[] = "key file import failed\n";

/* Used by sceHTTPSOpen. */
char D_0071AB90[] = "SSL_new() failed\n";

/* Used by sceHTTPSOpen. */
char D_0071ABE0[] = "SSL Handshake failure. err = 0x%x\n";

/* Used by BN_num_bits_word. */
const char D_0071B438[16] = {
    0, 1, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4,
};

char D_0070B910[] = "X509v3 Key Usage";

char D_0070B970[] = "ld-ce";

char D_0070BBD0[] = "sha1";

char D_0070BBE0[] = "des-ede3-ofb";

char D_0070C770[] = "RC4 part of RCOM 1.1.0 06-Mar-2001";

/* Used by ssl3_read_bytes. */
char D_0071E150[] = "SSL alert number ";

/* Used by get_yday, mktime. */
const unsigned short __mon_yday[2][13] = {
    { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334, 365 },
    { 0, 31, 60, 91, 121, 152, 182, 213, 244, 274, 305, 335, 366 },
};
