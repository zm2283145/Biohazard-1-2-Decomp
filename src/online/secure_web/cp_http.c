// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | online > secure web > cp_http.c */
/* NETHTTP.BIN: Capcom's HTTP client over Sony's libhttp: the slots of a transfer, its state handlers and what they
   clean up. http_test_proc dispatches on `state` through the table at jtbl_00719EF0; a handler that fails sets the
   error and its stage and goes to a state that cleans up. The names HttpTask* and http_test_* are Monster Hunter's,
   whose table holds the same handlers at the same places. */
#include "nethttp/cp_http.h"

/* netwk's functions, by the names its lists give them: File 1's nethttp lists don't have those, File 2's don't
   have the address names. */
#ifndef VERSION_F2
#define SetSendData16 interrupt_to_c4_on_roster_c3_phase_two_else_consume_twenty_metric_units
#define SetSendStringData2 func_00558DF0
#define lbs_encode_ex func_005BF6A0
#define CP_CMD_URL 0xC7  /* the commands http_test_13 sends */
#define CP_CMD_FORM 0xC8
#else
#define func_00574C70 BsMemAlloc
#define func_00574D40 BsMemFree
#define func_00574DB0 BsMemRealloc
#define func_00575110 BsUrlCopy_SS
#define func_00575690 BsUrlParse
#define D_0068B540 send_work
#define D_0068AF30 recv_work
#define CP_CMD_URL 0xCB
#define CP_CMD_FORM 0xCC
#endif

/* the network test's work area, as far as the client reaches it */
typedef struct CpWork {
    /* 0x00000 */ char unk_00000[0x4DB5C];
    /* 0x4DB5C */ char *mem_files[3]; /* the pages built into memory */
    /* 0x4DB68 */ char unk_4DB68[0x1D54];
    /* 0x4F8BC */ CpHttp http[1];
} CpWork;

typedef struct {
    const void *data;
    int size;
} CaData;

extern CpWork *gBrowserWork;
extern struct sceHTTPHeaderList *D_0023C24C;
extern struct sceHTTPHeaderList *D_0023C250;
extern struct sceHTTPHeaderList *D_0023C254;
extern struct sceHTTPHeaderList *D_0023C258;
#ifdef VERSION_F2_PAL
extern struct sceHTTPHeaderList *gHttpLanguageHeader;
extern char *gHttpLanguages[];             /* by language: the value of Accept-Language */
extern char gHttpAcceptLanguage[];
extern unsigned char gAppLanguage;
#endif
const char D_00719AF0[1024] = {
    0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x42, 0x45, 0x47, 0x49, 0x4E, 0x20, 0x43, 0x45, 0x52, 0x54, 0x49,
    0x46, 0x49, 0x43, 0x41, 0x54, 0x45, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x0D, 0x0A, 0x4D, 0x49, 0x49,
    0x43, 0x4E, 0x44, 0x43, 0x43, 0x41, 0x61, 0x45, 0x43, 0x45, 0x41, 0x4B, 0x74, 0x5A, 0x6E, 0x35,
    0x4F, 0x52, 0x66, 0x35, 0x65, 0x56, 0x32, 0x38, 0x38, 0x6D, 0x42, 0x6C, 0x65, 0x33, 0x63, 0x41,
    0x77, 0x44, 0x51, 0x59, 0x4A, 0x4B, 0x6F, 0x5A, 0x49, 0x68, 0x76, 0x63, 0x4E, 0x41, 0x51, 0x45,
    0x43, 0x42, 0x51, 0x41, 0x77, 0x58, 0x7A, 0x45, 0x4C, 0x4D, 0x41, 0x6B, 0x47, 0x0D, 0x0A, 0x41,
    0x31, 0x55, 0x45, 0x42, 0x68, 0x4D, 0x43, 0x56, 0x56, 0x4D, 0x78, 0x49, 0x44, 0x41, 0x65, 0x42,
    0x67, 0x4E, 0x56, 0x42, 0x41, 0x6F, 0x54, 0x46, 0x31, 0x4A, 0x54, 0x51, 0x53, 0x42, 0x45, 0x59,
    0x58, 0x52, 0x68, 0x49, 0x46, 0x4E, 0x6C, 0x59, 0x33, 0x56, 0x79, 0x61, 0x58, 0x52, 0x35, 0x4C,
    0x43, 0x42, 0x4A, 0x62, 0x6D, 0x4D, 0x75, 0x4D, 0x53, 0x34, 0x77, 0x4C, 0x41, 0x59, 0x44, 0x0D,
    0x0A, 0x56, 0x51, 0x51, 0x4C, 0x45, 0x79, 0x56, 0x54, 0x5A, 0x57, 0x4E, 0x31, 0x63, 0x6D, 0x55,
    0x67, 0x55, 0x32, 0x56, 0x79, 0x64, 0x6D, 0x56, 0x79, 0x49, 0x45, 0x4E, 0x6C, 0x63, 0x6E, 0x52,
    0x70, 0x5A, 0x6D, 0x6C, 0x6A, 0x59, 0x58, 0x52, 0x70, 0x62, 0x32, 0x34, 0x67, 0x51, 0x58, 0x56,
    0x30, 0x61, 0x47, 0x39, 0x79, 0x61, 0x58, 0x52, 0x35, 0x4D, 0x42, 0x34, 0x58, 0x44, 0x54, 0x6B,
    0x30, 0x0D, 0x0A, 0x4D, 0x54, 0x45, 0x77, 0x4F, 0x54, 0x41, 0x77, 0x4D, 0x44, 0x41, 0x77, 0x4D,
    0x46, 0x6F, 0x58, 0x44, 0x54, 0x45, 0x77, 0x4D, 0x44, 0x45, 0x77, 0x4E, 0x7A, 0x49, 0x7A, 0x4E,
    0x54, 0x6B, 0x31, 0x4F, 0x56, 0x6F, 0x77, 0x58, 0x7A, 0x45, 0x4C, 0x4D, 0x41, 0x6B, 0x47, 0x41,
    0x31, 0x55, 0x45, 0x42, 0x68, 0x4D, 0x43, 0x56, 0x56, 0x4D, 0x78, 0x49, 0x44, 0x41, 0x65, 0x42,
    0x67, 0x4E, 0x56, 0x0D, 0x0A, 0x42, 0x41, 0x6F, 0x54, 0x46, 0x31, 0x4A, 0x54, 0x51, 0x53, 0x42,
    0x45, 0x59, 0x58, 0x52, 0x68, 0x49, 0x46, 0x4E, 0x6C, 0x59, 0x33, 0x56, 0x79, 0x61, 0x58, 0x52,
    0x35, 0x4C, 0x43, 0x42, 0x4A, 0x62, 0x6D, 0x4D, 0x75, 0x4D, 0x53, 0x34, 0x77, 0x4C, 0x41, 0x59,
    0x44, 0x56, 0x51, 0x51, 0x4C, 0x45, 0x79, 0x56, 0x54, 0x5A, 0x57, 0x4E, 0x31, 0x63, 0x6D, 0x55,
    0x67, 0x55, 0x32, 0x56, 0x79, 0x0D, 0x0A, 0x64, 0x6D, 0x56, 0x79, 0x49, 0x45, 0x4E, 0x6C, 0x63,
    0x6E, 0x52, 0x70, 0x5A, 0x6D, 0x6C, 0x6A, 0x59, 0x58, 0x52, 0x70, 0x62, 0x32, 0x34, 0x67, 0x51,
    0x58, 0x56, 0x30, 0x61, 0x47, 0x39, 0x79, 0x61, 0x58, 0x52, 0x35, 0x4D, 0x49, 0x47, 0x62, 0x4D,
    0x41, 0x30, 0x47, 0x43, 0x53, 0x71, 0x47, 0x53, 0x49, 0x62, 0x33, 0x44, 0x51, 0x45, 0x42, 0x41,
    0x51, 0x55, 0x41, 0x41, 0x34, 0x47, 0x4A, 0x0D, 0x0A, 0x41, 0x44, 0x43, 0x42, 0x68, 0x51, 0x4A,
    0x2B, 0x41, 0x4A, 0x4C, 0x4F, 0x65, 0x73, 0x47, 0x75, 0x67, 0x7A, 0x35, 0x61, 0x71, 0x6F, 0x6D,
    0x44, 0x56, 0x36, 0x77, 0x6C, 0x41, 0x58, 0x59, 0x4D, 0x72, 0x61, 0x36, 0x4F, 0x4C, 0x44, 0x66,
    0x4F, 0x36, 0x7A, 0x56, 0x34, 0x5A, 0x46, 0x51, 0x44, 0x35, 0x59, 0x52, 0x41, 0x55, 0x63, 0x6D,
    0x2F, 0x6A, 0x77, 0x6A, 0x69, 0x69, 0x6F, 0x49, 0x49, 0x0D, 0x0A, 0x30, 0x68, 0x61, 0x47, 0x4E,
    0x31, 0x58, 0x70, 0x73, 0x53, 0x45, 0x43, 0x72, 0x58, 0x5A, 0x6F, 0x67, 0x5A, 0x6F, 0x46, 0x6F,
    0x6B, 0x76, 0x4A, 0x53, 0x79, 0x56, 0x6D, 0x49, 0x6C, 0x5A, 0x73, 0x69, 0x41, 0x65, 0x50, 0x39,
    0x34, 0x46, 0x5A, 0x62, 0x59, 0x51, 0x48, 0x5A, 0x58, 0x41, 0x54, 0x63, 0x58, 0x59, 0x2B, 0x6D,
    0x33, 0x64, 0x4D, 0x34, 0x31, 0x43, 0x4A, 0x56, 0x70, 0x68, 0x49, 0x0D, 0x0A, 0x75, 0x52, 0x32,
    0x6E, 0x4B, 0x52, 0x6F, 0x54, 0x4C, 0x6B, 0x6F, 0x52, 0x57, 0x5A, 0x77, 0x65, 0x46, 0x64, 0x56,
    0x4A, 0x56, 0x43, 0x78, 0x7A, 0x4F, 0x6D, 0x6D, 0x43, 0x73, 0x5A, 0x63, 0x35, 0x6E, 0x47, 0x31,
    0x77, 0x5A, 0x30, 0x6A, 0x6C, 0x33, 0x53, 0x33, 0x57, 0x79, 0x42, 0x35, 0x37, 0x41, 0x67, 0x4D,
    0x42, 0x41, 0x41, 0x45, 0x77, 0x44, 0x51, 0x59, 0x4A, 0x4B, 0x6F, 0x5A, 0x49, 0x0D, 0x0A, 0x68,
    0x76, 0x63, 0x4E, 0x41, 0x51, 0x45, 0x43, 0x42, 0x51, 0x41, 0x44, 0x66, 0x67, 0x42, 0x6C, 0x33,
    0x58, 0x37, 0x68, 0x73, 0x75, 0x79, 0x77, 0x34, 0x6A, 0x72, 0x67, 0x37, 0x48, 0x46, 0x47, 0x6D,
    0x68, 0x6B, 0x52, 0x75, 0x4E, 0x50, 0x48, 0x6F, 0x4C, 0x51, 0x44, 0x51, 0x43, 0x59, 0x43, 0x50,
    0x67, 0x6D, 0x63, 0x34, 0x52, 0x4B, 0x7A, 0x30, 0x56, 0x72, 0x32, 0x4E, 0x36, 0x57, 0x33, 0x0D,
    0x0A, 0x59, 0x51, 0x4F, 0x32, 0x57, 0x78, 0x5A, 0x70, 0x4F, 0x38, 0x5A, 0x45, 0x43, 0x41, 0x79,
    0x49, 0x55, 0x77, 0x78, 0x72, 0x6C, 0x30, 0x6E, 0x48, 0x50, 0x6A, 0x58, 0x63, 0x62, 0x4C, 0x6D,
    0x37, 0x71, 0x74, 0x39, 0x63, 0x75, 0x7A, 0x6F, 0x76, 0x6B, 0x32, 0x43, 0x32, 0x71, 0x55, 0x74,
    0x4E, 0x38, 0x69, 0x44, 0x33, 0x7A, 0x56, 0x39, 0x2F, 0x5A, 0x48, 0x75, 0x4F, 0x33, 0x41, 0x42,
    0x63, 0x0D, 0x0A, 0x31, 0x2F, 0x70, 0x33, 0x79, 0x6A, 0x6B, 0x57, 0x57, 0x57, 0x38, 0x4F, 0x36,
    0x74, 0x4F, 0x31, 0x67, 0x33, 0x39, 0x4E, 0x54, 0x55, 0x4A, 0x57, 0x64, 0x72, 0x54, 0x4A, 0x58,
    0x77, 0x54, 0x34, 0x4F, 0x50, 0x6A, 0x72, 0x30, 0x6C, 0x39, 0x31, 0x58, 0x38, 0x31, 0x37, 0x2F,
    0x4F, 0x57, 0x4F, 0x67, 0x48, 0x7A, 0x38, 0x55, 0x41, 0x3D, 0x3D, 0x0D, 0x0A, 0x2D, 0x2D, 0x2D,
    0x2D, 0x2D, 0x45, 0x4E, 0x44, 0x20, 0x43, 0x45, 0x52, 0x54, 0x49, 0x46, 0x49, 0x43, 0x41, 0x54,
    0x45, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x0D, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
extern CpHttp *D_0023C248;
extern unsigned char D_0068B540[];
typedef struct {
    /* 0x0 */ unsigned int status;
    /* 0x4 */ char unk_4[0x9];
    /* 0xD */ unsigned char unk_D; /* set once a request has been sent to the lobby server */
    /* 0xE */ unsigned short unk_E; /* the seed lbs_encode_ex takes */
} CpRecv;
extern CpRecv D_0064C690;
extern int D_0062EB70[];
extern unsigned char D_0068B534[], D_0068B535[]; /* the length the server announced, big-endian */
extern signed char D_0068B538[];
extern unsigned char D_0068AF30[]; /* the part of the reply just received */

void *memset(void *p, int c, unsigned int n);
void *memmove(void *d, const void *s, unsigned int n);
void CpInetHttpInitialize(void);
void Browser_InitHeap(void);
void func_00574C70(void);
void func_00574DB0(void);
void func_00574D40(void);
int sceHTTPInit(void);
int get_CA_size(void);
int sceHTTPSInitCertFromMemory(int a, int n, CaData *ca, int b, int c);
void sceHTTPSetMallocFunction(void (*f)(void));
void sceHTTPSetReallocFunction(void (*f)(void));
void sceHTTPSetFreeFunction(void (*f)(void));
void sceHTTPDestroy(struct sceHTTPClient *client);
int sceHTTPFreeAuthList(struct sceHTTPAuthList *list);
void sceHTTPFreeHeaderList(struct sceHTTPHeaderList *list);
void sceHTTPFreeURI(struct sceHTTPParsedURI *uri);
int atoi(const char *s);
unsigned int strlen(const char *s);
void *memcpy(void *d, const void *s, unsigned int n);
void *strncpy();
int CpInetInterfaceProblemEnable(int on);
int CpInetInterfaceGetStatus(void);
int sceHTTPAbort(struct sceHTTPClient *client);
int sceHTTPOpen(struct sceHTTPClient *client);
int sceHTTPRequest(struct sceHTTPClient *client);
void CpInetHttpSignalThread(void);
int sceHTTPClose(struct sceHTTPClient *client);
int sceHTTPGetClientError(struct sceHTTPClient *client);
int BsUrlSchemeGet(char *url);
void euc_string_to_sjis_in_place(unsigned char *buf);
int SlashToBackslash(char *path);
int flFileLength(char *path);
int flFileRead(char *name, void *buf, int size);
/* Looks for a byte only Shift-JIS starts a character with (0x81-0xA0, not 0x8E) and remembers the answer. */
int is_sjis(CpHttp *http, unsigned char *s, int n);
int read_room_file_by_number(int n, unsigned char *buf);
void http_test_proc(CpHttp *http);
extern void (*jtbl_00719EF0[])(CpHttp *http); /* http_test_00 to http_test_20 */
/* libhttp's open and request callbacks: store their result in the byte given as the argument */
void func_00712A80(int unused, unsigned char value, unsigned char *dst);
void func_00712A90(int unused, unsigned char value, unsigned char *dst);
struct sceHTTPHeaderList *sceHTTPAddHeaderList(struct sceHTTPHeaderList *list, const char *name, const char *value);
void SetSendCommand(unsigned char *buf, int cmd);
void SetSendCommandLen(unsigned char *buf);
void SetSendData16(unsigned char *buf, unsigned short v);
void SetSendStringData(unsigned char *buf, unsigned char *data, unsigned short len);
void SetSendStringData2(unsigned char *buf, char *data, unsigned short len);
void Write_Socket(unsigned char *buf);
int lbs_encode_ex(unsigned char *dst, char *src, int key, int n, int seed);
extern const char D_0071FB40[]; /* "Content-Length" */
extern const char D_0071FB50[]; /* "Content-Type" */
extern const char D_0071FB60[]; /* "application/x-www-form-urlencoded" */
extern const char D_0071FB88[]; /* "0" */
extern const char D_0071FB90[]; /* the user agent */
extern const char D_0071FBB0[]; /* "Referer" */
extern const char D_0071FBB8[];
extern const char D_0071FBC0[]; /* "no-cache" */
extern const char D_0071FBD0[]; /* "Cache-Control" */
CpLocations *sceHTTPParseLocations(CpResponse *response);
void sceHTTPFreeLocations(CpLocations *loc);
void func_00575110(unsigned char *dst, char *src);
void clear_browser_base_url_scratch_buffer(void);
void func_00575690(char *dst, unsigned char *src);
int sceHTTPFreeAuthInfo(struct sceHTTPAuthInfo *info);
struct sceHTTPAuthInfo *sceHTTPParseAuthInfo(CpResponse *response);
int sceHTTPVerifyAuthInfo(struct sceHTTPClient *client, struct sceHTTPAuthInfo *info, CpDigest *digest, int flags);
struct sceHTTPAuthList *sceHTTPParseAuth(CpResponse *response);
int sceHTTPCleanUpResponse(struct sceHTTPClient *client);
int sceHTTPSetOption(struct sceHTTPClient *client, int option, ...);
int sceHTTPSetBasicAuth(struct sceHTTPClient *client, char *user, char *password, int proxy);
int sceHTTPSetDigestAuth(struct sceHTTPClient *client, CpDigest *digest, int proxy);
int rand(void);
int sprintf(char *s, const char *fmt, ...);

const char D_0071FB40[] = "Content-Length";

const char D_0071FB50[] = "Content-Type";

const char D_0071FB60[48] = {
    97, 112, 112, 108, 105, 99, 97, 116, 105, 111, 110, 47, 120, 45, 119, 119, 119, 45, 102, 111, 114, 109, 45, 117,
    114, 108, 101, 110, 99, 111, 100, 101, 100, 0, 0, 0, 0, 0, 0, 0, 48, 0, 0, 0, 0, 0, 0, 0,
};

const char D_0071FB90[] = "KDDI/Multi-Matching-BB_Browser";

const char D_0071FBB0[16] =
    "Referer\0"
    "Pragma";

const char D_0071FBC0[] = "no-cache";

const char D_0071FBD0[] = "Cache-Control";

const char D_0071FBE0[16] = "%08x";

void http_test_00(CpHttp *http);
void http_test_01();
void http_test_02();
void http_test_03(CpHttp *http);
void http_test_04(CpHttp *http);
void http_test_05(CpHttp *http);
void http_test_06();
void http_test_07(CpHttp *http);
void http_test_08(CpHttp *http);
void http_test_09(CpHttp *http);
void http_test_10(CpHttp *http);
void http_test_11(CpHttp *http);
void http_test_12(CpHttp *http);
void http_test_13(CpHttp *http);
void http_test_14(CpHttp *http);
void http_test_15(CpHttp *http);
void http_test_16();
void http_test_17(CpHttp *http);
void http_test_18(CpHttp *http);
void http_test_19();
void http_test_20();

void (*jtbl_00719EF0[36])(CpHttp *http) = {
    (void (*)(CpHttp *http))http_test_00, (void (*)(CpHttp *http))http_test_01, (void (*)(CpHttp *http))http_test_02,
    (void (*)(CpHttp *http))http_test_03, (void (*)(CpHttp *http))http_test_04, (void (*)(CpHttp *http))http_test_05,
    (void (*)(CpHttp *http))http_test_06, (void (*)(CpHttp *http))http_test_07, (void (*)(CpHttp *http))http_test_08,
    (void (*)(CpHttp *http))http_test_09, (void (*)(CpHttp *http))http_test_10, (void (*)(CpHttp *http))http_test_11,
    (void (*)(CpHttp *http))http_test_12, (void (*)(CpHttp *http))http_test_13, (void (*)(CpHttp *http))http_test_14,
    (void (*)(CpHttp *http))http_test_15, (void (*)(CpHttp *http))http_test_16, (void (*)(CpHttp *http))http_test_17,
    (void (*)(CpHttp *http))http_test_18, (void (*)(CpHttp *http))http_test_19, (void (*)(CpHttp *http))http_test_20,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* Clears the header lists and the first transfer slot, starts libhttp with the browser's allocator and loads the one CA
   certificate for libhttps. Returns 0, or -1 when either fails.
   Both games. */
int HttpTaskInitialize(void) {
    CaData ca;

    D_0023C258 = 0;
    D_0023C254 = 0;
    D_0023C24C = 0;
    D_0023C250 = 0;
#ifdef VERSION_F2_PAL
    gHttpLanguageHeader = 0;
#endif
    memset(&gBrowserWork->http[0], 0, sizeof(CpHttp));
    CpInetHttpInitialize();
    Browser_InitHeap();
    sceHTTPSetMallocFunction(func_00574C70);
    sceHTTPSetReallocFunction(func_00574DB0);
    sceHTTPSetFreeFunction(func_00574D40);
    if (sceHTTPInit() < 0) {
        return -1;
    }
    ca.data = D_00719AF0;
    ca.size = get_CA_size();
    return -(sceHTTPSInitCertFromMemory(0, 1, &ca, 0, 0) < 0);
}

/* Hands out a free transfer slot (there is one), cleared and set to run the state table; 0 when none is free.
   Both games. */
CpHttp *HttpTaskPull(void) {
    unsigned int i;
    CpHttp *http;

    for (i = 0, http = &gBrowserWork->http[0]; i < 1; http++, i++) {
        if (http->used == 0) {
            memset(http, 0, sizeof(CpHttp));
            http->used = 1;
            http->run = http_test_proc;
            http->index = i;
            return http;
        }
    }
    return 0;
}

/* Returns 1 when a transfer slot is free.
   Both games. */
int HttpTaskPullCheck(void) {
    unsigned int i;
    CpHttp *http;

    for (i = 0, http = &gBrowserWork->http[0]; i < 1; http++, i++) {
        if (http->used == 0) {
            return 1;
        }
    }
    return 0;
}

/* A transfer's `run`: calls the handler of its state.
   Both games. */
void http_test_proc(CpHttp *http) {
    jtbl_00719EF0[http->state](http);
}

/* Both games. */
void func_00712A80(int unused, unsigned char value, unsigned char *dst) {
    *dst = value;
}

/* Both games. */
void func_00712A90(int unused, unsigned char value, unsigned char *dst) {
    *dst = value;
}

/* is_sjis: is Shift-JIS text.
   Both games. */
int is_sjis(CpHttp *http, unsigned char *s, int n) {
    while (n > 0) {
        if ((*s >= 0x81 && *s <= 0x8D) || (*s >= 0x8F && *s <= 0xA0)) {
            http->sjis = 1;
            return 1;
        }
        n--;
        s++;
    }
    http->sjis = 0;
    return 0;
}

/* State 9: frees what the request made, the libhttp client and the URLs, and steps on.
   Both games. */
void http_test_09(CpHttp *http) {
    if (http->auth_list != 0) {
        sceHTTPFreeAuthList(http->auth_list);
    }
    if (http->auth_info != 0) {
        sceHTTPFreeAuthInfo(http->auth_info);
    }
    http->auth_list = 0;
    http->auth_info = 0;
    if (D_0023C258 != 0) {
        sceHTTPFreeHeaderList(D_0023C258);
    }
    if (D_0023C254 != 0) {
        sceHTTPFreeHeaderList(D_0023C254);
    }
    if (D_0023C24C != 0) {
        sceHTTPFreeHeaderList(D_0023C24C);
    }
    if (D_0023C250 != 0) {
        sceHTTPFreeHeaderList(D_0023C250);
    }
#ifdef VERSION_F2_PAL
    if (gHttpLanguageHeader != 0) {
        sceHTTPFreeHeaderList(gHttpLanguageHeader);
    }
#endif
    D_0023C258 = 0;
    D_0023C254 = 0;
    D_0023C24C = 0;
    D_0023C250 = 0;
#ifdef VERSION_F2_PAL
    gHttpLanguageHeader = 0;
#endif
    if (http->headers != 0) {
        sceHTTPFreeHeaderList(http->headers);
    }
    http->headers = 0;
    sceHTTPDestroy(http->client);
    http->client = 0;
    if (http->uri_78 != 0) {
        sceHTTPFreeURI(http->uri_78);
    }
    if (http->uri_74 != 0) {
        sceHTTPFreeURI(http->uri_74);
    }
    if (http->uri_70 != 0) {
        sceHTTPFreeURI(http->uri_70);
    }
    http->uri_78 = 0;
    http->uri_74 = 0;
    http->uri_70 = 0;
    http->state++;
}

/* State 18: has read_room_file_by_number fill the buffer for the number at url + 9, and steps on.
   Both games. */
void http_test_18(CpHttp *http) {
    http->len = read_room_file_by_number(atoi(http->url + 9), http->buf);
    http->state++;
}

/* States 10 and 12: the transfer is over; turns the interface-problem checks back on.
   Both games. */
void http_test_10(CpHttp *http) {
    http->used = 2;
    CpInetInterfaceProblemEnable(1);
}

/* Both games. */
void http_test_12(CpHttp *http) {
    http->used = 2;
    CpInetInterfaceProblemEnable(1);
}

/* States 15 and 17: the transfer is over.
   Both games. */
void http_test_15(CpHttp *http) {
    http->used = 2;
}

/* Both games. */
void http_test_17(CpHttp *http) {
    http->used = 2;
}

/* State 11, after an error: releases as much as error_stage says was set up (each case falls into the next), turns
   libhttp's error into the number left in error_stage (1 to 8), and goes to state 12.
   Both games. */
void http_test_11(CpHttp *http) {
    int code;

    code = 0;
    switch (http->error_stage) {
    case 4:
        sceHTTPAbort(http->client);
    case 3:
        sceHTTPClose(http->client);
    case 2:
        if (http->auth_list != 0) {
            sceHTTPFreeAuthList(http->auth_list);
        }
        if (http->auth_info != 0) {
            sceHTTPFreeAuthInfo(http->auth_info);
        }
        http->auth_list = 0;
        http->auth_info = 0;
        switch (sceHTTPGetClientError(http->client)) {
        case -1014:
        case -1010:
        case -1004:
        case -1002:
        case -1001:
            code = 1;
            break;
        case -1013:
        case -1008:
        case -1007:
        case -1003:
            code = 2;
            break;
        case -1005:
            code = 3;
            break;
        case -1006:
            code = 4;
            break;
        case -1009:
            code = 5;
            break;
        case -1011:
            code = 6;
            break;
        case -1012:
            code = 7;
            break;
        case -1015:
            code = 8;
            break;
        default:
            code = 1;
            break;
        }
        if (D_0023C258 != 0) {
            sceHTTPFreeHeaderList(D_0023C258);
        }
        if (D_0023C254 != 0) {
            sceHTTPFreeHeaderList(D_0023C254);
        }
        if (D_0023C24C != 0) {
            sceHTTPFreeHeaderList(D_0023C24C);
        }
        if (D_0023C250 != 0) {
            sceHTTPFreeHeaderList(D_0023C250);
        }
#ifdef VERSION_F2_PAL
        if (gHttpLanguageHeader != 0) {
            sceHTTPFreeHeaderList(gHttpLanguageHeader);
        }
#endif
        D_0023C258 = 0;
        D_0023C254 = 0;
        D_0023C24C = 0;
        D_0023C250 = 0;
#ifdef VERSION_F2_PAL
        gHttpLanguageHeader = 0;
#endif
        if (http->headers != 0) {
            sceHTTPFreeHeaderList(http->headers);
        }
        http->headers = 0;
        sceHTTPDestroy(http->client);
    case 1:
        if (http->uri_78 != 0) {
            sceHTTPFreeURI(http->uri_78);
        }
        if (http->uri_74 != 0) {
            sceHTTPFreeURI(http->uri_74);
        }
        if (http->uri_70 != 0) {
            sceHTTPFreeURI(http->uri_70);
        }
        http->uri_78 = 0;
        http->uri_74 = 0;
        http->uri_70 = 0;
    case 0:
        break;
    }
    http->error_stage = code;
    http->state = 0xC;
}

/* State 0: picks by the URL's scheme what to do: a file, one of the three pages built into memory, a request to the
   lobby server, or a request over the network.
   Both games. */
void http_test_00(CpHttp *http) {
    char path[0x100];
    int size;
    int n;

    if (http->abort) {
        CP_HTTP_END(http, 0x11, 0, 0xB);
        return;
    }
    switch ((unsigned char)BsUrlSchemeGet(http->url)) {
    case 1:
#if defined(VERSION_F1_US) || defined(NETFRONT_REGIONAL)
        strncpy(path, http->url + 7, 0xFF);         /* one more slash */
#else
        strncpy(path, http->url + 6, 0xFF);
#endif
        path[0xFF] = 0;
        SlashToBackslash(path);
        size = flFileLength(path);
        if (size == 0) {
            CP_HTTP_END(http, 1, 0, 0xB);
        } else {
            if (http->buf_size <= size) {
                size = http->buf_size - 1;
            }
            flFileRead(path, http->buf, size);
            http->buf[size] = 0;
            http->len = size;
            if (http->convert) {
#ifndef VERSION_F2_PAL    /* no Japanese pages */
                if (!is_sjis(http, http->buf, size)) {
                    euc_string_to_sjis_in_place(http->buf);
                }
#endif
                http->len = strlen((char *)http->buf);
            }
            http->state = 0xA;
        }
        break;
    case 6:
        http->state = 0x12;
        http->step = 0;
        break;
    case 4:
        n = atoi(http->url + 9);
        if (n < 0 || n >= 3) {
            CP_HTTP_END(http, 1, 0, 0xB);
        } else {
            size = strlen(gBrowserWork->mem_files[n]);
            if (size == 0) {
                CP_HTTP_END(http, 1, 0, 0xB);
            } else {
                if (http->buf_size <= size) {
                    size = http->buf_size - 1;
                }
                memcpy(http->buf, gBrowserWork->mem_files[n], size);
                http->buf[size] = 0;
                http->len = size;
                if (http->convert) {
#ifndef VERSION_F2_PAL    /* no Japanese pages */
                    if (!is_sjis(http, http->buf, size)) {
                        euc_string_to_sjis_in_place(http->buf);
                    }
#endif
                    http->len = strlen((char *)http->buf);
                }
                http->state = 0xA;
            }
        }
        break;
    case 5:
        if (CpInetInterfaceGetStatus() != 3) {
            CP_HTTP_END(http, 0xF, 0, 0xB);
        } else {
            http->state = 0xD;
            http->step = 0;
        }
        break;
    case 2:
        if (CpInetInterfaceGetStatus() != 3) {
            CP_HTTP_END(http, 0xF, 0, 0xB);
        } else {
            http->https = 0;
            http->state++;
            http->step = 0;
        }
        break;
    case 3:
        if (CpInetInterfaceGetStatus() != 3) {
            CP_HTTP_END(http, 0xF, 0, 0xB);
        } else {
            http->https = 1;
            http->state++;
            http->step = 0;
        }
        break;
    default:
        CP_HTTP_END(http, 1, 0, 0xB);
        break;
    }
}

/* State 7: closes the connection and goes by the status code: follows a redirection, asks for the user's name and
   password on 401 and 407, notes other errors, and checks the Authentication-Info the server sent.
   Both games. */
void http_test_07(CpHttp *http) {
    CpLocations *loc;

    if (http->abort) {
        CP_HTTP_END(http, 0x11, 3, 0xB);
        return;
    }
    if (sceHTTPClose(http->client) < 0) {
        CP_HTTP_END(http, 8, 2, 0xB);
        return;
    }
    http->http_error = 0;
    switch (http->response->status) {
    case 300:
    case 301:
    case 302:
    case 303:
    case 307:
    case 305:
        loc = sceHTTPParseLocations(http->response);
        if (loc == 0) {
            CP_HTTP_END(http, 7, 2, 0xB);
            return;
        }
        func_00575110(http->buf, loc->url);
        clear_browser_base_url_scratch_buffer();
        func_00575690(http->url, http->buf);
        clear_browser_base_url_scratch_buffer();
        sceHTTPFreeLocations(loc);
        CP_HTTP_END(http, 0x12, 2, 0xB);
        return;
    case 407:
        if (http->proxy_user == 0 || http->proxy_password == 0) {
            CP_HTTP_END(http, 0x14, 2, 0xB);
            return;
        }
        http->state++;
        break;
    case 401:
        if (http->user == 0 || http->password == 0) {
            CP_HTTP_END(http, 0x13, 2, 0xB);
            return;
        }
        http->state++;
        break;
    case 400:
    case 402:
    case 403:
    case 404:
    case 405:
    case 406:
    case 408:
    case 409:
    case 410:
    case 411:
    case 412:
    case 413:
    case 414:
    case 415:
    case 416:
    case 417:
    case 422:
    case 423:
    case 424:
    case 500:
    case 501:
    case 502:
    case 503:
    case 504:
    case 505:
    case 507:
        http->http_error = 1;
        http->state += 2;
        break;
    default:
        http->state += 2;
        break;
    }
    if (http->auth_info != 0) {
        if (sceHTTPFreeAuthInfo(http->auth_info) < 0) {
            http->auth_info = 0;
            CP_HTTP_END(http, 0xD, 2, 0xB);
            return;
        }
        http->auth_info = 0;
    }
    http->auth_info = sceHTTPParseAuthInfo(http->response);
    if (http->auth_info != 0) {
        switch (sceHTTPVerifyAuthInfo(http->client, http->auth_info, &http->digest, 0)) {
        case 1:
        case 0:
            break;
        case -1:
        default:
            CP_HTTP_END(http, 0xC, 2, 0xB);
            return;
        }
    }
    if (http->auth_list != 0) {
        if (sceHTTPFreeAuthList(http->auth_list) < 0) {
            http->auth_list = 0;
            CP_HTTP_END(http, 0xD, 2, 0xB);
            return;
        }
        http->auth_list = 0;
    }
}

/* State 8: answers the server's or the proxy's authentication challenge (Basic or Digest) and sends the request
   again.
   Both games. */
void http_test_08(CpHttp *http) {
    short status;
    int method;

    status = http->response->status;
    if (http->abort) {
        CP_HTTP_END(http, 0x11, 2, 0xB);
        return;
    }
    http->auth_list = sceHTTPParseAuth(http->response);
    if (http->auth_list == 0) {
        CP_HTTP_END(http, 9, 2, 0xB);
        return;
    }
    if (sceHTTPCleanUpResponse(http->client) < 0) {
        CP_HTTP_END(http, 0xA, 2, 0xB);
        return;
    }
    if (sceHTTPSetOption(http->client, 5, 0, 1) < 0) {
        CP_HTTP_END(http, 0xA, 2, 0xB);
        return;
    }
    switch (http->method) {
    case 1:
        method = 1;
        break;
    case 2:
        method = 3;
        break;
    }
    if (http->auth_list->type == 0) {
        if ((unsigned short)status == 407) {
            if (sceHTTPSetBasicAuth(http->client, http->proxy_user, http->proxy_password, 1) < 0) {
                CP_HTTP_END(http, 0xB, 2, 0xB);
                return;
            }
        } else {
            if (sceHTTPSetBasicAuth(http->client, http->user, http->password, 0) < 0) {
                CP_HTTP_END(http, 0xB, 2, 0xB);
                return;
            }
        }
    } else {
        if ((unsigned short)status == 407) {
            http->digest.username = http->proxy_user;
            http->digest.password = http->proxy_password;
        } else {
            http->digest.username = http->user;
            http->digest.password = http->password;
        }
        http->digest.realm = http->auth_list->realm;
        http->digest.uri = http->uri_70->path;
        http->digest.nonce = http->auth_list->nonce;
        http->digest.opaque = http->auth_list->opaque;
        http->digest.algorithm = http->auth_list->algorithm;
        http->digest.nc = 1;
        if (http->auth_list->qop & 1) {
            http->digest.qop = 1;
        } else {
            http->digest.qop = http->auth_list->qop & 2;
        }
        if (http->digest.qop != 0) {
            int seed = http->response->date;

            sprintf(http->cnonce, D_0071FBE0, seed + rand());
            http->digest.cnonce = http->cnonce;
        } else {
            http->digest.cnonce = 0;
        }
        http->digest.method = method;
        http->digest.entity = 0;
        http->digest.entity_len = 0;
        if ((unsigned short)status == 407) {
            if (sceHTTPSetDigestAuth(http->client, &http->digest, 1) < 0) {
                CP_HTTP_END(http, 0xB, 2, 0xB);
                return;
            }
        } else {
            if (sceHTTPSetDigestAuth(http->client, &http->digest, 0) < 0) {
                CP_HTTP_END(http, 0xB, 2, 0xB);
                return;
            }
        }
    }
    http->state = 3;
    http->step = 1;
    http->proxy_user = 0;
    http->proxy_password = 0;
    http->user = 0;
    http->password = 0;
}

/* State 3: sets the request's options, step 0, and the Referer and no-cache headers, step 1.
   Both games. */
void http_test_03(CpHttp *http) {
    int version;

    if (http->abort) {
        CP_HTTP_END(http, 0x11, 2, 0xB);
        return;
    }
    switch (http->method) {
    case 1:
        version = 1;
        break;
    case 2:
        version = 3;
        break;
    default:
        CP_HTTP_END(http, 3, 2, 0xB);
        return;
    }
    switch (http->step) {
    case 0:
        if (sceHTTPSetOption(http->client, 3, http->uri_70) < 0) {
            CP_HTTP_END(http, 3, 2, 0xB);
            return;
        }
        if (sceHTTPSetOption(http->client, 2, version) < 0) {
            CP_HTTP_END(http, 3, 2, 0xB);
            return;
        }
        if (version == 3) {
            if (sceHTTPSetOption(http->client, 0x13, D_0071FB40) < 0) {
                CP_HTTP_END(http, 3, 2, 0xB);
                return;
            }
            if ((D_0023C24C = sceHTTPAddHeaderList(0, D_0071FB50, D_0071FB60)) == 0) {
                CP_HTTP_END(http, 3, 2, 0xB);
                return;
            }
            if (sceHTTPSetOption(http->client, 5, D_0023C24C, 2) < 0) {
                CP_HTTP_END(http, 3, 2, 0xB);
                return;
            }
            if (strlen(http->post) == 0) {
                if ((D_0023C250 = sceHTTPAddHeaderList(0, D_0071FB40, D_0071FB88)) == 0) {
                    CP_HTTP_END(http, 3, 2, 0xB);
                    return;
                }
                if (sceHTTPSetOption(http->client, 5, D_0023C250, 2) < 0) {
                    CP_HTTP_END(http, 3, 2, 0xB);
                    return;
                }
            } else {
                if (sceHTTPSetOption(http->client, 6, http->post, strlen(http->post), 0) < 0) {
                    CP_HTTP_END(http, 3, 2, 0xB);
                    return;
                }
            }
        }
        if (sceHTTPSetOption(http->client, 0, D_0071FB90) < 0) {
            CP_HTTP_END(http, 3, 2, 0xB);
            return;
        }
        if (sceHTTPSetOption(http->client, 0x15, 0x3C) < 0) {
            CP_HTTP_END(http, 3, 2, 0xB);
            return;
        }
        if (sceHTTPSetOption(http->client, 7, 0x3C) < 0) {
            CP_HTTP_END(http, 3, 2, 0xB);
            return;
        }
        if (sceHTTPSetOption(http->client, 8, 0x3C) < 0) {
            CP_HTTP_END(http, 3, 2, 0xB);
            return;
        }
        if (sceHTTPSetOption(http->client, 9, 0) < 0) {
            CP_HTTP_END(http, 3, 2, 0xB);
            return;
        }
        if (sceHTTPSetOption(http->client, 0xA, func_00712A90, &http->result) < 0) {
            CP_HTTP_END(http, 3, 2, 0xB);
            return;
        }
        if (sceHTTPSetOption(http->client, 0x16, 0) < 0) {
            CP_HTTP_END(http, 3, 2, 0xB);
            return;
        }
        if (sceHTTPSetOption(http->client, 0x17, func_00712A80, &http->result) < 0) {
            CP_HTTP_END(http, 3, 2, 0xB);
            return;
        }
        if (http->https) {
            if (http->flags & 2) {
                if (sceHTTPSetOption(http->client, 4, http->uri_78) < 0) {
                    CP_HTTP_END(http, 3, 2, 0xB);
                    return;
                }
            } else if (http->flags & 1) {
                if (sceHTTPSetOption(http->client, 4, http->uri_74) < 0) {
                    CP_HTTP_END(http, 3, 2, 0xB);
                    return;
                }
            }
            if (sceHTTPSetOption(http->client, 0xE, 0) < 0) {
                CP_HTTP_END(http, 3, 2, 0xB);
                return;
            }
        } else if (http->flags & 1) {
            if (sceHTTPSetOption(http->client, 4, http->uri_74) < 0) {
                CP_HTTP_END(http, 3, 2, 0xB);
                return;
            }
        }
        http->auth_list = 0;
        http->step++;
        break;
    case 1:
#ifdef VERSION_F2_PAL
        if ((gHttpLanguageHeader = sceHTTPAddHeaderList(0, gHttpAcceptLanguage, gHttpLanguages[gAppLanguage])) == 0) {
            CP_HTTP_END(http, 3, 2, 0xB);
            return;
        }
        if (sceHTTPSetOption(http->client, 5, gHttpLanguageHeader, 2) < 0) {
            CP_HTTP_END(http, 3, 2, 0xB);
            return;
        }
#endif
        if (http->referer != 0) {
            if ((http->headers = sceHTTPAddHeaderList(0, D_0071FBB0, http->referer)) == 0) {
                CP_HTTP_END(http, 3, 2, 0xB);
                return;
            }
            if (sceHTTPSetOption(http->client, 5, http->headers, 2) < 0) {
                CP_HTTP_END(http, 3, 2, 0xB);
                return;
            }
        }
        if (http->no_cache) {
            if ((D_0023C258 = sceHTTPAddHeaderList(0, D_0071FBB8, D_0071FBC0)) == 0) {
                CP_HTTP_END(http, 3, 2, 0xB);
                return;
            }
            if (sceHTTPSetOption(http->client, 5, D_0023C258, 2) < 0) {
                CP_HTTP_END(http, 3, 2, 0xB);
                return;
            }
            if ((D_0023C254 = sceHTTPAddHeaderList(0, D_0071FBD0, D_0071FBC0)) == 0) {
                CP_HTTP_END(http, 3, 2, 0xB);
                return;
            }
            if (sceHTTPSetOption(http->client, 5, D_0023C254, 2) < 0) {
                CP_HTTP_END(http, 3, 2, 0xB);
                return;
            }
        }
        http->state++;
        http->step = 0;
        break;
    }
}

/* State 13: sends the request through the lobby server instead: the URL, or for a POST the URL and each form field
   encoded.
   Both games. */
void http_test_13(CpHttp *http) {
    int count = 1;

    if (http->abort) {
        CP_HTTP_END(http, 0x11, 0, 0x10);
        return;
    }
    switch (http->method) {
    default:
        CP_HTTP_END(http, 0x11, 0, 0x10);
        return;
    case 1:
        SetSendCommand(D_0068B540, CP_CMD_URL);
        SetSendStringData2(D_0068B540, http->url + 0xA, strlen(http->url) - 0xA);
        SetSendCommandLen(D_0068B540);
        Write_Socket(D_0068B540);
        break;
    case 2: {
        unsigned char *send = (unsigned char *)gBrowserWork + 0x1A000;
        unsigned char *code = (unsigned char *)gBrowserWork + 0x29000;
        int key;
        int r;
        char *q;
        char *p;
        unsigned short len;
        char *start;

        SetSendCommand(send, CP_CMD_FORM);
        key = (unsigned short)((unsigned short)(send[0xA] << 8) + send[0xB]);
        len = strlen(http->url) - 0xA;
        r = lbs_encode_ex(code, http->url + 0xA, key, len, D_0064C690.unk_E);
        SetSendData16(send, len + 2);
        SetSendData16(send, r);
        SetSendStringData(send, code, len);
        for (q = http->post; *q != 0; q++) {
            if (*q == '&') {
                count++;
            }
        }
        SetSendData16(send, count);
        for (p = start = http->post; *start != 0; p++) {
            if (*p == 0 || *p == '&') {
                len = p - start;
                r = lbs_encode_ex(code, start, key, len, D_0064C690.unk_E);
                SetSendData16(send, len + 2);
                SetSendData16(send, r);
                SetSendStringData(send, code, len);
                start = p + 1;
            }
            if (*p == 0) {
                break;
            }
        }
        SetSendCommandLen(send);
        Write_Socket(send);
        break;
    }
    }
    D_0064C690.unk_D = 1;
    http->state++;
    D_0023C248 = http;
}

/* State 14: when the first word of D_0062EB70 is negative or the caller set abort, marks the request as failed
   (unk_D 2, error 0x11, nothing to release) and goes to state 16.
   Both games. */
void http_test_14(CpHttp *http) {
    if (D_0062EB70[0] < 0) {
        D_0064C690.unk_D = 2;
        http->error = 0x11;
        http->error_stage = 0;
        http->state = 0x10;
        return;
    } else if (http->abort) {
        D_0064C690.unk_D = 2;
        http->error = 0x11;
        http->error_stage = 0;
        http->state = 0x10;
        return;
    }
}

/* Takes in a part of the lobby server's reply (the size is the rest of the announced length, 0x600 while more parts
   follow, and always leaves a byte for the terminator). With the last part (status 1) it goes on to the next state,
   or ends the transfer with error 0x11 when D_0068B538 is set. Otherwise it drops the first length-prefixed record and
   keeps the second as the body, converted to Shift-JIS when convert is set.
   Both games. */
void func_00714A40(void) {
    unsigned short n;
    CpHttp *http;
    unsigned short k;
    unsigned char *p;

    http = D_0023C248;
    if (D_0064C690.status >= 2) {
        n = 0x600;
    } else {
        n = D_0068B534[0] << 8;
        n += D_0068B535[0];
        n -= http->len;
    }
    if (http->buf_size - http->len <= n) {
        n = http->buf_size - http->len - 1;
    }
    memcpy(http->buf + http->len, D_0068AF30, n);
    http->len += n;
    http->buf[http->len] = 0;
    if (D_0064C690.status == 1) {
        D_0064C690.unk_D = 0;
        http->state++;
        if (D_0068B538[0] != 0) {
            CP_HTTP_END(http, 0x11, 0, 0x10);
        } else {
            k = http->buf[0] << 8;
            k += http->buf[1];
            p = http->buf + (k + 2);
            n = p[0] << 8;
            n += p[1];
            memmove(http->buf, p + 2, n);
            http->len = n;
            if (http->convert != 0) {
                if (is_sjis(http, http->buf, http->len) == 0) {
                    euc_string_to_sjis_in_place(http->buf);
                }
                http->len = strlen((char *)http->buf);
            }
        }
    }
}

/* State 4: opens the connection, step 0, and waits for libhttp to answer, step 1; steps 10 and 11 leave the error.
   Both games. */
void http_test_04(CpHttp *http) {
    switch (http->step) {
    case 0:
        if (http->abort) {
            CP_HTTP_END(http, 0x11, 2, 0xB);
            return;
        }
        http->step++;
        http->timer = 0xE10;
        http->result = 1;
        if (sceHTTPOpen(http->client) < 0) {
            CP_HTTP_END(http, 4, 3, 0xB);
            return;
        }
        return;
    case 1:
        if (http->abort) {
            sceHTTPAbort(http->client);
            http->step = 0xA;
            http->timer = 0;
            return;
        }
        if (http->timer-- < 0) {
            sceHTTPAbort(http->client);
            http->step = 0xB;
            http->timer = 0;
            return;
        }
        CpInetHttpSignalThread();
        switch (http->result) {
        case 0:
            http->step++;
            http->timer = 0;
            return;
        case 1:
            return;
        case -1:
            http->step = 0;
            http->timer = 0;
            CP_HTTP_END(http, 4, 3, 0xB);
            return;
        }
        break;
    case 2:
        http->step++;
        http->timer = 0;
        return;
    case 3:
        http->state++;
        http->step = 0;
        http->timer = 0;
        http->unk_44 = 0;
        return;
    case 10:
        switch (http->result) {
        case 1:
            return;
        case 0:
            CP_HTTP_END(http, 0x11, 3, 0xB);
            return;
        case -1:
            CP_HTTP_END(http, 0x11, 3, 0xB);
            return;
        }
        break;
    case 11:
        switch (http->result) {
        case 1:
            return;
        case 0:
            CP_HTTP_END(http, 6, 3, 0xB);
            return;
        case -1:
            CP_HTTP_END(http, 6, 3, 0xB);
            return;
        }
        break;
    }
}

/* State 5: sends the request, step 0, and waits for libhttp to answer, step 1; steps 10 and 11 leave the error.
   Both games. */
void http_test_05(CpHttp *http) {
    switch (http->step) {
    case 0:
        if (http->abort) {
            CP_HTTP_END(http, 0x11, 3, 0xB);
            return;
        }
        http->step++;
        http->timer = 0xE10;
        http->result = 1;
        if (sceHTTPRequest(http->client) < 0) {
            CP_HTTP_END(http, 5, 3, 0xB);
            return;
        }
        return;
    case 1:
        if (http->abort) {
            sceHTTPAbort(http->client);
            http->step = 0xA;
            http->timer = 0;
            return;
        }
        if (http->timer-- < 0) {
            sceHTTPAbort(http->client);
            http->step = 0xB;
            http->timer = 0;
            return;
        }
        CpInetHttpSignalThread();
        switch (http->result) {
        case 0:
            http->step++;
            http->timer = 0;
            return;
        case 1:
            return;
        case -1:
            http->step = 0;
            http->timer = 0;
            CP_HTTP_END(http, 5, 3, 0xB);
            return;
        }
        break;
    case 2:
        http->step++;
        http->timer = 0;
        return;
    case 3:
        http->state++;
        http->step = 0;
        http->timer = 0;
        return;
    case 10:
        switch (http->result) {
        case 1:
            return;
        case 0:
            CP_HTTP_END(http, 0x11, 3, 0xB);
            return;
        case -1:
            CP_HTTP_END(http, 0x11, 3, 0xB);
            return;
        }
        break;
    case 11:
        switch (http->result) {
        case 1:
            return;
        case 0:
            CP_HTTP_END(http, 6, 3, 0xB);
            return;
        case -1:
            CP_HTTP_END(http, 6, 3, 0xB);
            return;
        }
        break;
    }
}
