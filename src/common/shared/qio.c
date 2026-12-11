
#include "../header/qio.h"

int
QIO_Read(void *dest, size_t n, qio_t *stream)
{
	return stream->cb && stream->cb->Read &&
		stream->cb->Read(dest, n, stream->opq);
}

int
QIO_SoftRead(void *dest, size_t n, size_t max_n, qio_t *stream)
{
	size_t nr = (n > max_n) ? max_n : n;

	if (!QIO_Read(dest, nr, stream))
	{
		return 0;
	}

	return n <= max_n || QIO_Seek(n - max_n, QIO_SEEK_CUR, stream);
}

int
QIO_Write(const void *src, size_t n, qio_t *stream)
{
	return stream->cb && stream->cb->Write &&
		stream->cb->Write(src, n, stream->opq);
}

int
QIO_Seek(long n, int ref, qio_t *stream)
{
	return stream->cb && stream->cb->Seek &&
		stream->cb->Seek(n, ref, stream->opq);
}

void
QIO_Close(qio_t *stream)
{
	if (stream->cb)
	{
		if (stream->cb->Close)
		{
			stream->cb->Close(stream->opq);
		}

		stream->cb = NULL;
	}

	stream->opq = NULL;
}

long
QIO_Tell(qio_t *stream)
{
	if (!stream->cb || !stream->cb->Tell)
	{
		return -1;
	}

	return stream->cb->Tell(stream->opq);
}
