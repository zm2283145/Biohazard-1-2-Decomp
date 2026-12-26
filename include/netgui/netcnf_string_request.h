#ifdef UPSTREAM_F2_PORT
/* The shared body of the netgui requests that send a settings file, a kind and a setting's name
   (sceNetcnfifDeleteEntry and sceNetcnfifSetLatestEntry).
   Games: Both games. Versions: Japanese. */
#ifndef PES6_NETCNF_STRING_REQUEST_H
#define PES6_NETCNF_STRING_REQUEST_H

#include "http/types_5.h"
#include "sdk/libnetcnfif.h"

extern NetcnfifRequest buf;
extern u8 netcnfif_driver[]; /* the driver's connection record, filled in by sceNetcnfifSetup */
extern char *strcpy(char *to, const char *from);
extern s32 sceNetcnfifInit(void), sce_call_rpc(void *client, void *request, s32 command);

/* Wipes the request area, fills in the file, the kind and the setting's name, and sends request `command`. */
static inline s32 sendNetcnfStringRequest(const char *fname, s32 type, const char *name, s32 command) {
    NetcnfifRequest *request;
    sceNetcnfifInit();
    request = &buf;
    strcpy(request->fname, fname);
    request->type = type;
    strcpy(request->name, name);
    return sce_call_rpc(netcnfif_driver, &buf, command);
}
#endif

#else
#ifndef PES6_NETCNF_STRING_REQUEST_H
#define PES6_NETCNF_STRING_REQUEST_H

#include "http/types_5.h"

typedef struct {
    u8 reserved00[8];
    s32 setting;
    u8 reserved0c[4];
    char first[256], second[256];
} NetcnfStringRequest;

extern NetcnfStringRequest D_005E5F40;
extern u8 D_006B9780[];
extern char *strcpy(char *to, const char *from);
extern s32 func_002D9D28(void), func_002DB028(void *client, void *request, s32 command);

static inline s32 sendNetcnfStringRequest(const char *first, s32 setting, const char *second, s32 command) {
    NetcnfStringRequest *request;
    func_002D9D28();
    request = &D_005E5F40;
    strcpy(request->first, first);
    request->setting = setting;
    strcpy(request->second, second);
    return func_002DB028(D_006B9780, &D_005E5F40, command);
}
#endif

#endif
