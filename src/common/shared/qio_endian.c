
#include "../header/qio.h"
#include "../header/qio_endian.h"
#include "../header/endian.h"
#include <string.h>

/*
 * Little endian read/write
 */

int
QIO_LE_Read2(void *dest, qio_t *stream)
{
	if (!stream->cb || !stream->cb->Read ||
		!stream->cb->Read(dest, 2, stream->opq))
	{
		return 0;
	}

	END_LtoS2(dest);

	return 1;
}

int
QIO_LE_Read4(void *dest, qio_t *stream)
{
	if (!stream->cb || !stream->cb->Read ||
		!stream->cb->Read(dest, 4, stream->opq))
	{
		return 0;
	}

	END_LtoS4(dest);

	return 1;
}

int
QIO_LE_Read8(void *dest, qio_t *stream)
{
	if (!stream->cb || !stream->cb->Read ||
		!stream->cb->Read(dest, 8, stream->opq))
	{
		return 0;
	}

	END_LtoS8(dest);

	return 1;
}

int
QIO_LE_ReadFloat(void *dest, qio_t *stream)
{
	if (!stream->cb || !stream->cb->Read ||
		!stream->cb->Read(dest, sizeof(float), stream->opq))
	{
		return 0;
	}

	END_LtoSF(dest);

	return 1;
}

int
QIO_LE_Write2(const void *src, qio_t *stream)
{
	char b[2];

	memcpy(b, src, 2);

	END_StoL2(b);

	return stream->cb && stream->cb->Write &&
		stream->cb->Write(b, 2, stream->opq);
}

int
QIO_LE_Write4(const void *src, qio_t *stream)
{
	char b[4];

	memcpy(b, src, 4);

	END_StoL4(b);

	return stream->cb && stream->cb->Write &&
		stream->cb->Write(b, 4, stream->opq);
}

int
QIO_LE_Write8(const void *src, qio_t *stream)
{
	char b[8];

	memcpy(b, src, 8);

	END_StoL8(b);

	return stream->cb && stream->cb->Write &&
		stream->cb->Write(b, 8, stream->opq);
}

int
QIO_LE_WriteFloat(const void *src, qio_t *stream)
{
	float f;

	memcpy(&f, src, sizeof(float));

	END_StoLF(&f);

	return stream->cb && stream->cb->Write &&
		stream->cb->Write(&f, sizeof(float), stream->opq);
}

const qio_endian qio_le =
{
	.Read2 = QIO_LE_Read2,
	.Read4 = QIO_LE_Read4,
	.Read8 = QIO_LE_Read8,
	.ReadFloat = QIO_LE_ReadFloat,

	.Write2 = QIO_LE_Write2,
	.Write4 = QIO_LE_Write4,
	.Write8 = QIO_LE_Write8,
	.WriteFloat = QIO_LE_WriteFloat
};

/*
 * Big endian read/write
 */

int
QIO_BE_Read2(void *dest, qio_t *stream)
{
	if (!stream->cb || !stream->cb->Read ||
		!stream->cb->Read(dest, 2, stream->opq))
	{
		return 0;
	}

	END_BtoS2(dest);

	return 1;
}

int
QIO_BE_Read4(void *dest, qio_t *stream)
{
	if (!stream->cb || !stream->cb->Read ||
		!stream->cb->Read(dest, 4, stream->opq))
	{
		return 0;
	}

	END_BtoS4(dest);

	return 1;
}

int
QIO_BE_Read8(void *dest, qio_t *stream)
{
	if (!stream->cb || !stream->cb->Read ||
		!stream->cb->Read(dest, 8, stream->opq))
	{
		return 0;
	}

	END_BtoS8(dest);

	return 1;
}

int
QIO_BE_ReadFloat(void *dest, qio_t *stream)
{
	if (!stream->cb || !stream->cb->Read ||
		!stream->cb->Read(dest, sizeof(float), stream->opq))
	{
		return 0;
	}

	END_BtoSF(dest);

	return 1;
}

int
QIO_BE_Write2(const void *src, qio_t *stream)
{
	char b[2];

	memcpy(b, src, 2);

	END_StoB2(b);

	return stream->cb && stream->cb->Write &&
		stream->cb->Write(b, 2, stream->opq);
}

int
QIO_BE_Write4(const void *src, qio_t *stream)
{
	char b[4];

	memcpy(b, src, 4);

	END_StoB4(b);

	return stream->cb && stream->cb->Write &&
		stream->cb->Write(b, 4, stream->opq);
}

int
QIO_BE_Write8(const void *src, qio_t *stream)
{
	char b[8];

	memcpy(b, src, 8);

	END_StoB8(b);

	return stream->cb && stream->cb->Write &&
		stream->cb->Write(b, 8, stream->opq);
}

int
QIO_BE_WriteFloat(const void *src, qio_t *stream)
{
	float f;

	memcpy(&f, src, sizeof(float));

	END_StoBF(&f);

	return stream->cb && stream->cb->Write &&
		stream->cb->Write(&f, sizeof(float), stream->opq);
}

const qio_endian qio_be =
{
	.Read2 = QIO_BE_Read2,
	.Read4 = QIO_BE_Read4,
	.Read8 = QIO_BE_Read8,
	.ReadFloat = QIO_BE_ReadFloat,

	.Write2 = QIO_BE_Write2,
	.Write4 = QIO_BE_Write4,
	.Write8 = QIO_BE_Write8,
	.WriteFloat = QIO_BE_WriteFloat
};
