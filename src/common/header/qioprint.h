
#ifndef _QIOPRINT_H
#define _QIOPRINT_H

#include <stdarg.h>
#include <stddef.h>

typedef struct qioprint_s
{
	void *opq;
	char *fbbuf;
	size_t fbbuf_size;

	void (*Print)(void *opq, const char *s);
	void (*Printf)(void *opq, const char *fmt, va_list args);

	void (*Indent)(struct qioprint_s *stream, unsigned int steps);
	unsigned int indlen, indsteps;
} qioprint_t;

void QIO_Print(qioprint_t *stream, const char *s);
void QIO_Printf(qioprint_t *stream, const char *fmt, ...);
void QIO_VPrintf(qioprint_t *stream, const char *fmt, va_list args);
void QIO_PrintIndent(qioprint_t *stream);
void QIO_PrintIndentN(qioprint_t *stream, unsigned int steps);

void QIO_IncIndent(qioprint_t *stream);
void QIO_DecIndent(qioprint_t *stream);

void QIO_InitTabIndent(qioprint_t *stream);
void QIO_InitSpaceIndent(qioprint_t *stream, unsigned int indlen);

#endif
