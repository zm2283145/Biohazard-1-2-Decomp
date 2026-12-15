// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libscf > libscf_f2.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/libscf.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a
   declaration here, and its data stays in the game's data. */

typedef unsigned int u_int;

typedef unsigned char u_char;

typedef struct {
	u_int spdifMode:1;
	u_int screenType:2;
	u_int videoOutput:1;
	u_int japLanguage:1;
	u_int ps1drvConfig:8;
	u_int version:3;
	u_int language:5;
	int timezoneOffset:11;
} sceOsdConfigParam;

typedef struct {
	short TimeZone;
	u_char Aspect;
	u_char DateNotation;
	u_char Language;
	u_char Spdif;
	u_char SummerTime;
	u_char TimeNotation;
} sceScfT10kConfig;

extern void GetOsdConfigParam(sceOsdConfigParam *p);

extern char D_002176D2[];

/* the game's label is gConfig.Aspect, 2 bytes in */
#define gConfig (*(sceScfT10kConfig *)(D_002176D2 - 2))

int IsT10K(void);

/* Returns the console's screen shape setting. */
// src: SOCOM2 src/lib/sdk/libscf.c sceScfGetAspect
int sceScfGetAspect(void)  {
	sceOsdConfigParam p;

	if (IsT10K())
		return gConfig.Aspect;
	GetOsdConfigParam(&p);
	return p.screenType;
}

/* Returns the console's digital audio output setting. */
// src: SOCOM2 src/lib/sdk/libscf.c sceScfGetSpdif
int sceScfGetSpdif(void)  {
	sceOsdConfigParam p;

	if (IsT10K())
		return gConfig.Spdif;
	GetOsdConfigParam(&p);
	return p.spdifMode;
}

int sceScfGetTimeZone(void);

int sceScfGetSummerTime(void);

typedef struct {
	u_char stat;
	u_char second;
	u_char minute;
	u_char hour;
	u_char pad;
	u_char day;
	u_char month;
	u_char year;
} sceCdCLOCK;

void AdjustTime(sceCdCLOCK *t, int min);

/* Turns the clock's time, kept in Japan's time zone, into local time: adds the time zone and summer time. */
// src: SOCOM2 src/lib/sdk/libscf.c sceScfGetLocalTimefromRTC
void sceScfGetLocalTimefromRTC(sceCdCLOCK *rtc)  {
	int tz = sceScfGetTimeZone();
	int st = sceScfGetSummerTime();

	AdjustTime(rtc, -540 + tz + st * 60);
}
