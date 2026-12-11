
#include "../header/qioprint.h"
#include <stdio.h>

/* max spaces per indent step */
#define QIOP_MAX_INDLEN 16

static void
_QIO_Printf(qioprint_t *stream, const char *fmt, ...)
{
	va_list args;

	va_start(args, fmt);
	stream->Printf(stream->opq, fmt, args);
	va_end(args);
}

static void
_QIO_Print(qioprint_t *stream, const char *s)
{
	if (stream->Print)
	{
		stream->Print(stream->opq, s);
	}
	else if (stream->Printf)
	{
		_QIO_Printf(stream, "%s", s);
	}
}

static void
_IndentSpaces(qioprint_t *stream, unsigned int steps)
{
	char spaces[QIOP_MAX_INDLEN + 1];
	unsigned int i, len;

	len = stream->indlen;

	if (len >= sizeof(spaces))
	{
		len = sizeof(spaces) - 1;
	}

	if (!len || !steps || !stream->Print)
	{
		return;
	}

	for (i = 0; i < len; i++)
	{
		spaces[i] = ' ';
	}

	spaces[len] = '\0';

	for (i = 0; i < steps; i++)
	{
		_QIO_Print(stream, spaces);
	}
}

static void
_IndentTabs(qioprint_t *stream, unsigned int steps)
{
	unsigned int i;

	for (i = 0; i < steps; i++)
	{
		_QIO_Print(stream, "\t");
	}
}

void
QIO_IncIndent(qioprint_t *stream)
{
	stream->indsteps++;
}

void
QIO_DecIndent(qioprint_t *stream)
{
	if (stream->indsteps > 0)
	{
		stream->indsteps--;
	}
}

void
QIO_PrintIndent(qioprint_t *stream)
{
	if (stream->Indent)
	{
		stream->Indent(stream, stream->indsteps);
	}
}

void
QIO_PrintIndentN(qioprint_t *stream, unsigned int steps)
{
	if (stream->Indent)
	{
		stream->Indent(stream, steps);
	}
}

void
QIO_Print(qioprint_t *stream, const char *s)
{
	_QIO_Print(stream, s);
}

void
QIO_Printf(qioprint_t *stream, const char *fmt, ...)
{
	va_list args;

	if (!stream->Printf)
	{
		if (stream->Print && stream->fbbuf)
		{
			va_start(args, fmt);
			vsnprintf(stream->fbbuf, stream->fbbuf_size, fmt, args);
			va_end(args);

			stream->Print(stream->opq, stream->fbbuf);
		}

		return;
	}

	va_start(args, fmt);
	stream->Printf(stream->opq, fmt, args);
	va_end(args);
}

void
QIO_VPrintf(qioprint_t *stream, const char *fmt, va_list args)
{
	if (stream->Printf)
	{
		stream->Printf(stream->opq, fmt, args);
	}
	else if (stream->Print && stream->fbbuf)
	{
		vsnprintf(stream->fbbuf, stream->fbbuf_size, fmt, args);
		stream->Print(stream->opq, stream->fbbuf);
	}
}

void
QIO_InitTabIndent(qioprint_t *stream)
{
	stream->Indent = _IndentTabs;
	stream->indlen = 0;
	stream->indsteps = 0;
}

void
QIO_InitSpaceIndent(qioprint_t *stream, unsigned int indlen)
{
	stream->Indent = _IndentSpaces;
	stream->indlen = indlen;
	stream->indsteps = 0;
}
