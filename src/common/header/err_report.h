
#ifndef _ERR_REPORT_H
#define _ERR_REPORT_H

#include "qioprint.h"
#include <stddef.h>

typedef struct
{
	char *s;
	size_t cap;
} erepheader_t;

typedef struct
{
	erepheader_t *list;
	erepheader_t prefix;
	size_t n, cap;
} erepheaders_t;

typedef struct
{
	erepheaders_t headers;
	qioprint_t *stream;
	unsigned int mindepth;
} erep_t;

void EREP_Init(erep_t *erep, erepheader_t *headers, size_t maxheaders, qioprint_t *stream);
void EREP_Free(erep_t *erep);

void EREP_PushHeader(erep_t *erep, const char *s);
void EREP_PushHeaderf(erep_t *erep, const char *fmt, ...);
void EREP_PopHeader(erep_t *erep);

void EREP_SetPrefix(erep_t *erep, const char *s);
void EREP_SetPrefixf(erep_t *erep, const char *fmt, ...);
void EREP_ClearPrefix(erep_t *erep);

void EREP_Print(erep_t *erep, const char *s);
void EREP_Printf(erep_t *erep, const char *fmt, ...);

#endif
