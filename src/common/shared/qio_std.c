
#include "../header/qio.h"
#include <stdio.h>

/*
 * QIO FILE I/O API
 */

static int
_File_Read(void *dest, size_t n, void *opq)
{
	return fread(dest, n, 1, opq) == 1;
}

static int
_File_Write(const void *src, size_t n, void *opq)
{
	return fwrite(src, n, 1, opq) == 1;
}

int
_File_Seek(long n, int ref, void *opq)
{
	switch (ref)
	{
		case QIO_SEEK_START:
			ref = SEEK_SET;
			break;
		case QIO_SEEK_END:
			ref = SEEK_END;
			break;
		case QIO_SEEK_CUR:
			ref = SEEK_CUR;
			break;
		default:
			return 0;
	}

	return !fseek(opq, n, ref);
}

static long
_File_Tell(void *opq)
{
	return ftell(opq);
}

static int
_File_AtEnd(void *opq)
{
	return feof(opq);
}

static void
_File_Close(void *opq)
{
	fclose(opq);
}

static const qio_api qio_file_api =
{
	.Read = _File_Read,
	.Write = _File_Write,
	.Seek = _File_Seek,
	.Tell = _File_Tell,
	.AtEnd = _File_AtEnd,
	.Close = _File_Close
};

int
QIO_OpenFile(qio_t *stream, const char *path, const char *mode)
{
	FILE *f = fopen(path, mode);

	if (!f)
	{
		stream->cb = NULL;
		stream->opq = NULL;

		return 0;
	}

	stream->cb = &qio_file_api;
	stream->opq = f;

	return 1;
}

qio_t
QIO_FromFile(FILE *f)
{
	qio_t stream;

	stream.cb = &qio_file_api;
	stream.opq = f;

	return stream;
}
