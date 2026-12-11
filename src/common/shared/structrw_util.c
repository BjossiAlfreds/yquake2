
#include "../header/structrw.h"
#include <string.h>

typedef uint16_t slen_t;
#define SLEN_MAX UINT16_MAX
#define ReadSlen(dest, stream) srw_end->Read2(dest, stream)
#define WriteSlen(src, stream) srw_end->Write2(src, stream)

/*
 * Pack uint32 into int32
 */

int32_t
PackUIntToInt32(uint32_t i)
{
	if (i <= UINT8_MAX)
	{
		return (int32_t)i - (int32_t)(INT8_MAX + 1);
	}

	if (i <= UINT16_MAX)
	{
		return (int32_t)i - (int32_t)(INT16_MAX + 1);
	}

	return (int32_t)i;
}

uint32_t
UnpackIntToUInt32(int32_t i)
{
	if (i <= INT8_MAX && i >= INT8_MIN)
	{
		return i + INT8_MAX + 1;
	}

	if (i <= INT16_MAX && i >= INT16_MIN)
	{
		return i + INT16_MAX + 1;
	}

	return (uint32_t)i;
}

/*
 * Ptr default callbacks
 */

size_t
SRW_Ptr_GetStride(const void *info)
{
	return sizeof(void *);
}

int
SRW_Ptr_IsBlank(const field_t *f, const void *base)
{
	return *(const void **)base == NULL;
}

/*
 * String utils
 */

static int
_SRW_ReadString(char **dest, size_t len, qio_t *stream, srw_mem *mem)
{
	char *s;

	if (!len)
	{
		return 1;
	}

	len--;

	s = SRW_Alloc(len + 1, mem);
	if (!s)
	{
		SRW_Warnf("Allocating %u bytes for string failed", len + 1);
		return 0;
	}

	if (len > 0)
	{
		if (!QIO_Read(s, len, stream))
		{
			SRW_Free(s, mem);
			return 0;
		}
	}

	s[len] = '\0';
	*dest = s;

	return 1;
}

int
SRW_ReadString(char **dest, qio_t *stream, srw_mem *mem)
{
	slen_t slen;

	*dest = NULL;

	return ReadSlen(&slen, stream) &&
		_SRW_ReadString(dest, slen, stream, mem);
}

int
SRW_ReadString8(char **dest, qio_t *stream, srw_mem *mem)
{
	uint8_t len;

	*dest = NULL;

	return QIO_Read(&len, 1, stream) &&
		_SRW_ReadString(dest, len, stream, mem);
}

static int
_SRW_ReadStringToBuffer(char *dest, size_t len, size_t bufsize, int strict, qio_t *stream)
{
	if (len <= 1)
	{
		return 1;
	}

	len--;
	bufsize--;

	if (len > bufsize)
	{
		if (!strict)
		{
			SRW_Warnf("String buffer too small: %u > %u, truncating", len, bufsize);
		}
		else
		{
			SRW_Warnf("String buffer too small: %u > %u, skipping", len, bufsize);
			return QIO_Seek(len, QIO_SEEK_CUR, stream);
		}
	}

	if (!QIO_SoftRead(dest, len, bufsize, stream))
	{
		return 0;
	}

	dest[len] = '\0';

	return 1;
}

int
SRW_ReadStringToBuffer(char *dest, size_t bufsize, int strict, qio_t *stream)
{
	slen_t slen;

	*dest = '\0';

	return ReadSlen(&slen, stream) &&
		_SRW_ReadStringToBuffer(dest, slen, bufsize, strict, stream);
}

int
SRW_ReadString8ToBuffer(char *dest, size_t bufsize, int strict, qio_t *stream)
{
	uint8_t blen;

	*dest = '\0';

	return QIO_Read(&blen, 1, stream) &&
		_SRW_ReadStringToBuffer(dest, blen, bufsize, strict, stream);
}

int
SRW_WriteString(const char *src, size_t maxlen, int strict, qio_t *stream)
{
	slen_t slen;
	size_t len;

	len = src ? strlen(src) : 0;

	if (!maxlen || maxlen >= SLEN_MAX)
	{
		maxlen = SLEN_MAX - 1;
	}

	if (len > maxlen)
	{
		if (!strict)
		{
			SRW_Warnf("String too long to write: %u > %u, truncating", len, maxlen);
			len = maxlen;
		}
		else
		{
			SRW_Warnf("String too long to write: %u > %u, skipping", len, maxlen);
			slen = 0;

			return WriteSlen(&slen, stream);
		}
	}

	slen = (slen_t)len;

	if (src)
	{
		slen++;
	}

	if (!WriteSlen(&slen, stream))
	{
		return 0;
	}

	return slen <= 1 || QIO_Write(src, slen - 1, stream);
}

int
SRW_WriteString8(const char *src, size_t maxlen, int strict, qio_t *stream)
{
	uint8_t blen;
	size_t len;

	len = src ? strlen(src) : 0;

	if (!maxlen || maxlen >= UINT8_MAX)
	{
		maxlen = UINT8_MAX - 1;
	}

	if (len > maxlen)
	{
		if (!strict)
		{
			SRW_Warnf("String too long to write: %u > %u, truncating", len, maxlen);
			len = maxlen;
		}
		else
		{
			SRW_Warnf("String too long to write: %u > %u, skipping", len, maxlen);
			blen = 0;

			return QIO_Write(&blen, 1, stream);
		}
	}

	blen = (uint8_t)len;

	if (src)
	{
		blen++;
	}

	if (!QIO_Write(&blen, 1, stream))
	{
		return 0;
	}

	return blen <= 1 || QIO_Write(src, blen - 1, stream);
}

int
SRW_SkipString(qio_t *stream)
{
	slen_t slen;

	if (!ReadSlen(&slen, stream))
	{
		return 0;
	}

	return slen <= 1 || QIO_Seek(slen - 1, QIO_SEEK_CUR, stream);
}

int
SRW_SkipString8(qio_t *stream)
{
	uint8_t blen;

	if (!QIO_Read(&blen, 1, stream))
	{
		return 0;
	}

	return blen <= 1 || QIO_Seek(blen - 1, QIO_SEEK_CUR, stream);
}

void
SRW_PrintString(const char *s, qioprint_t *stream)
{
	if (s)
	{
		QIO_Printf(stream, "\"%s\"", s);
	}
	else
	{
		QIO_Print(stream, "(null)");
	}
}
