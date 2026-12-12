
#include "../header/structrw.h"
#include "../header/shared.h"

/*
 * qboolean
 */

static size_t
_QBool_GetStride(const void *info)
{
	return sizeof(qboolean);
}

static int
_QBool_IsBlank(const field_t *self, const void *base)
{
	return *(const qboolean *)base == 0;
}

static int
_QBool_Read(const field_t *self, const fieldtype_t * const *types, void *dest, qio_t *stream, srw_mem *mem)
{
	uint8_t x;

	if (!QIO_Read(&x, sizeof(uint8_t), stream))
	{
		return 0;
	}

	*(qboolean *)dest = x ? true : false;

	return 1;
}

static int
_QBool_Write(const field_t *self, const fieldtype_t * const *types, const void *src, qio_t *stream)
{
	uint8_t x;

	x = *(const qboolean *)src ? 1 : 0;

	return QIO_Write(&x, sizeof(uint8_t), stream);
}

static int
_QBool_GetCompact(const field_t *self, const void *src, int32_t *dest)
{
	*dest = *(qboolean *)src ? 1 : 0;

	return 1;
}

static void
_QBool_SetCompact(const field_t *self, int32_t data, void *dest, srw_mem *mem)
{
	*(qboolean *)dest = data ? true : false;
}

static int
_QBool_Skip(const fieldtype_t * const *types, qio_t *stream)
{
	return QIO_Seek(sizeof(uint8_t), QIO_SEEK_CUR, stream);
}

static void
_QBool_Print(const field_t *self, int opt, const void *base, qioprint_t *stream)
{
	qboolean qb = *(const qboolean *)base;
	const char *s;

	if (qb == true)
	{
		s = "true";
	}
	else if (qb == false)
	{
		s = "false";
	}
	else
	{
		s = NULL;
	}

	if (s)
	{
		QIO_Print(stream, s);;
	}
	else
	{
		QIO_Printf(stream, "unknown(%d)", qb);
	}
}

const fieldtype_t ft_qboolean =
{
	.name = "q2sh:qboolean",

	.GetStride = _QBool_GetStride,
	.IsBlank = _QBool_IsBlank,
	.Read = _QBool_Read,
	.Write = _QBool_Write,
	.GetCompact = _QBool_GetCompact,
	.SetCompact = _QBool_SetCompact,
	.Skip = _QBool_Skip,

	.Print = _QBool_Print
};

const fieldmd_t fmd_qboolean = {&ft_qboolean, NULL};

/*
 * vec3
 */

static void
_Vec3_FromString(const field_t *self, void *base, const char *s, srw_mem *mem)
{
	vec_t *v = base;

	if (stov(s, v) != 3)
	{
		VectorClear(v);
	}
}

static size_t
_Vec3_GetStride(const void *info)
{
	return sizeof(vec3_t);
}

static int
_Vec3_IsBlank(const field_t *self, const void *base)
{
	const vec_t *v = base;

	return v[0] == 0 && v[1] == 0 && v[2] == 0;
}

static int
_Vec3_Read(const field_t *self, const fieldtype_t * const *types, void *dest, qio_t *stream, srw_mem *mem)
{
	vec_t *v = dest;

	return srw_end->ReadFloat(&v[0], stream) &&
		srw_end->ReadFloat(&v[1], stream) &&
		srw_end->ReadFloat(&v[2], stream);
}

static int
_Vec3_Write(const field_t *self, const fieldtype_t * const *types, const void *src, qio_t *stream)
{
	const vec_t *v = src;

	return srw_end->WriteFloat(&v[0], stream) &&
		srw_end->WriteFloat(&v[1], stream) &&
		srw_end->WriteFloat(&v[2], stream);
}

static int
_Vec3_Skip(const fieldtype_t * const *types, qio_t *stream)
{
	return QIO_Seek(sizeof(vec3_t), QIO_SEEK_CUR, stream);
}

static void
_Vec3_Print(const field_t *self, int opt, const void *base, qioprint_t *stream)
{
	const vec_t *v = base;

	QIO_Printf(stream, "(%f %f %f)", v[0], v[1], v[2]);
}

const fieldtype_t ft_vec3 =
{
	.name = "q2sh:vec3",

	.FromString = _Vec3_FromString,

	.GetStride = _Vec3_GetStride,
	.IsBlank = _Vec3_IsBlank,
	.Read = _Vec3_Read,
	.Write = _Vec3_Write,
	.Skip = _Vec3_Skip,

	.Print = _Vec3_Print
};

const fieldmd_t fmd_vec3 = {&ft_vec3, NULL};

/*
 * svec3
 */

static size_t
_SVec3_GetStride(const void *info)
{
	return sizeof(short) * 3;
}

static int
_SVec3_IsBlank(const field_t *self, const void *base)
{
	const short *v = base;

	return v[0] == 0 && v[1] == 0 && v[2] == 0;
}

static int
_SVec3_Read(const field_t *self, const fieldtype_t * const *types, void *dest, qio_t *stream, srw_mem *mem)
{
	short *v = dest;
	int16_t x, y, z;

	if (!srw_end->Read2(&x, stream) ||
		!srw_end->Read2(&y, stream) ||
		!srw_end->Read2(&z, stream))
	{
		return 0;
	}

	v[0] = x;
	v[1] = y;
	v[2] = z;

	return 1;
}

static int
_SVec3_Write(const field_t *self, const fieldtype_t * const *types, const void *src, qio_t *stream)
{
	const short *v = src;
	int16_t x, y, z;

	x = v[0];
	y = v[1];
	z = v[2];

	return srw_end->Write2(&x, stream) &&
		srw_end->Write2(&y, stream) &&
		srw_end->Write2(&z, stream);
}

static int
_SVec3_Skip(const fieldtype_t * const *types, qio_t *stream)
{
	return QIO_Seek(6, QIO_SEEK_CUR, stream);
}

static void
_SVec3_Print(const field_t *self, int opt, const void *base, qioprint_t *stream)
{
	const short *v = base;

	QIO_Printf(stream, "(%h %h %h)", v[0], v[1], v[2]);
}

const fieldtype_t ft_svec3 =
{
	.name = "q2sh:svec3",

	.GetStride = _SVec3_GetStride,
	.IsBlank = _SVec3_IsBlank,
	.Read = _SVec3_Read,
	.Write = _SVec3_Write,
	.Skip = _SVec3_Skip,

	.Print = _SVec3_Print
};

const fieldmd_t fmd_svec3 = {&ft_svec3, NULL};
