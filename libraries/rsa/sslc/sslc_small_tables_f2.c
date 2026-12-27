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

/* Used by delete_auto_headers, prepare_headers. */
char D_0071A070[] = "Accept";

/* Used by sceHTTPSetDigestAuth. */
char D_0071A8E0[] = " algorithm=";

/* Used by sceHTTPSetDigestAuth. */
char D_0071A900[] = " nc=";

/* Used by sceHTTPParseAuthInfo. */
char D_0071A940[] = "Authentication-Info";

char D_0070B910[] = "X509v3 Key Usage";

char D_0070B970[] = "ld-ce";

char D_0070BBD0[] = "sha1";

char D_0070BBE0[] = "des-ede3-ofb";

char D_0070C770[] = "RC4 part of RCOM 1.1.0 06-Mar-2001";
