
#ifndef _STRUCTRW_H
#define _STRUCTRW_H

#include "qio.h"
#include "qioprint.h"
#include "err_report.h"
#include "qio_endian.h"
#include <stddef.h>
#include <stdint.h>

/* format version */
#define SRW_VERSION 0

int SRW_ReadVersion(qio_t *stream);
int SRW_WriteVersion(qio_t *stream);

/* warning printing */
extern erep_t srw_warn;
void SRW_InitWarn(erepheader_t *headers, size_t maxheaders, qioprint_t *stream);
void SRW_FreeWarn(void);
#define SRW_Warn(s) EREP_Print(&srw_warn, s)
#define SRW_Warnf(fmt, ...) EREP_Printf(&srw_warn, fmt, __VA_ARGS__)
#define SRW_PushWarnHeader(s) EREP_PushHeader(&srw_warn, s)
#define SRW_PushWarnHeaderf(fmt, ...) EREP_PushHeaderf(&srw_warn, fmt, __VA_ARGS__)
#define SRW_PopWarnHeader() EREP_PopHeader(&srw_warn)
#define SRW_SetWarnPrefix(s) EREP_SetPrefix(&srw_warn, s)
#define SRW_SetWarnPrefixf(fmt, ...) EREP_SetPrefixf(&srw_warn, fmt, __VA_ARGS__)

/* field ID header */
typedef uint16_t fh_t;

/* fieldtype index */
typedef uint8_t fti_t;
#define FTI_MAX UINT8_MAX
#define ReadFTI(dest, stream) QIO_Read(dest, sizeof(fti_t), stream)
#define WriteFTI(src, stream) QIO_Write(src, sizeof(fti_t), stream)

typedef struct
{
	void *(*const Alloc)(size_t n, void *opq);
	void (*const Free)(void *ptr, void *opq);
	void *opq;
} srw_mem;

void *SRW_Alloc(size_t n, srw_mem *mem);
void SRW_Free(void *ptr, srw_mem *mem);

typedef struct fieldmd_s fieldmd_t;

typedef struct
{
	const char *name;
	size_t ofs;
	const fieldmd_t *md;
	uint16_t flags;
	fh_t id;
} field_t;

typedef struct fieldtype_s
{
	const char *name;

	void (*FromString)(const field_t *self, void *base, const char *s, srw_mem *mem);

	size_t (*GetStride)(const void *info);
	int (*IsBlank)(const field_t *self, const void *base);
	int (*Read)(const field_t *self, const struct fieldtype_s * const *types, void *dest, qio_t *stream, srw_mem *mem);
	int (*Write)(const field_t *self, const struct fieldtype_s * const *types, const void *src, qio_t *stream);
	int (*GetCompact)(const field_t *self, const void *src, int32_t *dest);
	void (*SetCompact)(const field_t *self, int32_t data, void *dest, srw_mem *mem);
	int (*Skip)(const struct fieldtype_s * const *types, qio_t *stream);

	void (*Print)(const field_t *self, int opt, const void *base, qioprint_t *stream);
} fieldtype_t;

typedef struct fieldmd_s
{
	const fieldtype_t *type;
	const void *info;
} fieldmd_t;

typedef struct
{
	const char *name;
	const field_t *start, *end;
	size_t size;
} structdef_t;

#define FFL_NOSAVE 1 /* skip field when saving */
#define FFL_FROMSTR 2 /* field value can be read from string */
#define FFL_NOPRINT 4 /* hide from SRW_PrintStruct */

extern const qio_endian *srw_end;

const field_t *SRW_FindFieldByID(const structdef_t *sd, fh_t id);
const field_t *SRW_FindFieldByName(const structdef_t *sd, const char *name);

fti_t SRW_GetTypeIndex(const fieldtype_t *t, const fieldtype_t * const *types);
const fieldtype_t *SRW_GetType(fti_t ftindex, const fieldtype_t * const *types);

int SRW_ReadFloatTest(qio_t *stream);
int SRW_WriteFloatTest(qio_t *stream);

#define SRW_FLTEST_IOERR 0
#define SRW_FLTEST_OK 1
#define SRW_FLTEST_SIZEOF 2
#define SRW_FLTEST_VALUE 3

int SRW_ReadStruct(const structdef_t *sd, const fieldtype_t * const *types,
	void *obj, qio_t *stream, srw_mem *mem);
int SRW_WriteStruct(const structdef_t *sd, const fieldtype_t * const * types,
	const void *obj, qio_t *stream);
int SRW_SkipStruct(const fieldtype_t * const *types, qio_t *stream);

#define SRWPRINT_BLANKS 1

void SRW_PrintStruct(const structdef_t *sd, int opt, const void *obj, qioprint_t *stream);

#endif
