
#include "../header/err_report.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void
EREP_Init(erep_t *erep, erepheader_t *headers, size_t maxheaders, qioprint_t *stream)
{
	erepheaders_t *eh;

	if (!erep)
	{
		return;
	}

	erep->stream = stream;

	memset(headers, 0, maxheaders * sizeof(*headers));

	eh = &erep->headers;
	eh->list = headers;
	eh->cap = maxheaders;
	eh->n = 0;
	eh->prefix.s = NULL;
	eh->prefix.cap = 0;

	erep->mindepth = 0;
}

void
EREP_Free(erep_t *erep)
{
	erepheaders_t *eh;
	erepheader_t *h;

	if (!erep)
	{
		return;
	}

	eh = &erep->headers;

	if (eh->list)
	{
		for (h = eh->list; h < &eh->list[eh->cap]; h++)
		{
			if (h->s)
			{
				free(h->s);
			}
		}
	}

	if (eh->prefix.s)
	{
		free(eh->prefix.s);
	}

	memset(eh->list, 0, eh->cap * sizeof(*eh->list));
	memset(erep, 0, sizeof(*erep));
}

static int
_ResizeHeaderString(erepheader_t *h, size_t new_cap)
{
	if (new_cap > h->cap)
	{
		char *new_s = realloc(h->s, new_cap);
		if (!new_s)
		{
			return 0;
		}

		h->s = new_s;
		h->cap = new_cap;
	}

	return 1;
}

void
EREP_PushHeader(erep_t *erep, const char *s)
{
	erepheaders_t *eh;
	erepheader_t *h;

	if (!erep)
	{
		return;
	}

	eh = &erep->headers;

	if (eh->n >= eh->cap)
	{
		return;
	}

	if (!s)
	{
		s = "(null)";
	}

	h = &eh->list[eh->n];

	if (_ResizeHeaderString(h, strlen(s) + 1))
	{
		strcpy(h->s, s);
		eh->n++;
		EREP_ClearPrefix(erep);
	}
}

void
EREP_PushHeaderf(erep_t *erep, const char *fmt, ...)
{
	erepheaders_t *eh;
	erepheader_t *h;
	va_list args;
	size_t cap;

	if (!erep)
	{
		return;
	}

	eh = &erep->headers;

	if (eh->n >= eh->cap)
	{
		return;
	}

	h = &eh->list[eh->n];

	va_start(args, fmt);
	cap = vsnprintf(NULL, 0, fmt, args) + 1;

	if (_ResizeHeaderString(h, cap))
	{
		vsnprintf(h->s, h->cap, fmt, args);
		eh->n++;
		EREP_ClearPrefix(erep);
	}

	va_end(args);
}

void
EREP_PopHeader(erep_t *erep)
{
	erepheaders_t *eh;

	if (!erep)
	{
		return;
	}

	eh = &erep->headers;

	if (eh->n > 0)
	{
		eh->n--;

		EREP_ClearPrefix(erep);

		if (eh->n < erep->mindepth)
		{
			erep->mindepth = eh->n;
		}
	}
}

void
EREP_SetPrefix(erep_t *erep, const char *s)
{
	erepheader_t *h;

	if (!erep)
	{
		return;
	}

	h = &erep->headers.prefix;

	if (!s)
	{
		s = "(null)";
	}

	if (_ResizeHeaderString(h, strlen(s) + 1))
	{
		strcpy(h->s, s);
	}
}

void
EREP_SetPrefixf(erep_t *erep, const char *fmt, ...)
{
	erepheader_t *h;
	va_list args;
	size_t cap;

	if (!erep)
	{
		return;
	}

	h = &erep->headers.prefix;

	va_start(args, fmt);
	cap = vsnprintf(NULL, 0, fmt, args) + 1;

	if (_ResizeHeaderString(h, cap))
	{
		vsnprintf(h->s, h->cap, fmt, args);
	}

	va_end(args);
}

void
EREP_ClearPrefix(erep_t *erep)
{
	erepheader_t *pf;

	if (!erep)
	{
		return;
	}

	pf = &erep->headers.prefix;
	if (pf->s)
	{
		*pf->s = '\0';
	}
}

static void
_EREP_PrintHeaders(erep_t *erep)
{
	const erepheaders_t *eh;
	size_t i;

	eh = &erep->headers;

	for (i = erep->mindepth; i < eh->n; i++)
	{
		QIO_PrintIndentN(erep->stream, i);
		QIO_Printf(erep->stream, "%s\n", eh->list[i].s);
	}
}

void
EREP_Print(erep_t *erep, const char *s)
{
	erepheader_t *pf;

	if (!erep || !erep->stream)
	{
		return;
	}

	_EREP_PrintHeaders(erep);

	QIO_PrintIndentN(erep->stream, erep->headers.n);

	pf = &erep->headers.prefix;
	if (pf->s && *pf->s != '\0')
	{
		QIO_Printf(erep->stream, "%s: ", pf->s);
	}

	QIO_Printf(erep->stream, "%s\n", s);

	erep->mindepth = erep->headers.n;
}

void
EREP_Printf(erep_t *erep, const char *fmt, ...)
{
	erepheader_t *pf;
	va_list args;

	if (!erep || !erep->stream)
	{
		return;
	}

	_EREP_PrintHeaders(erep);

	QIO_PrintIndentN(erep->stream, erep->headers.n);

	pf = &erep->headers.prefix;
	if (pf->s && *pf->s != '\0')
	{
		QIO_Printf(erep->stream, "%s: ", pf->s);
	}

	va_start(args, fmt);
	QIO_VPrintf(erep->stream, fmt, args);
	va_end(args);

	QIO_Print(erep->stream, "\n");

	erep->mindepth = erep->headers.n;
}
