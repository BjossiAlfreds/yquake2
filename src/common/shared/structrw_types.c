
#include "../header/structrw.h"
#include "../header/structrw_types.h"
#include "../header/structrw_util.h"
#include "../header/funclist.h"
#include <string.h>
#include <stdlib.h>
#include <limits.h>
#include <inttypes.h>
#include <math.h>

#include <stdio.h>

/*
 * Core field types
 */


/*
 * uint8
 */

static size_t
_UInt8_GetStride(const void *info)
{
	return 1;
}

static int
_UInt8_IsBlank(const field_t *self, const void *base)
{
	return *(const uint8_t *)base == 0;
}

static int
_UInt8_Read(const field_t *self, const fieldtype_t * const *types, void *dest, qio_t *stream, srw_mem *mem)
{
	return QIO_Read(dest, 1, stream);
}

static int
_UInt8_Write(const field_t *self, const fieldtype_t * const *types, const void *src, qio_t *stream)
{
	return QIO_Write(src, 1, stream);
}

static int
_UInt8_GetCompact(const field_t *self, const void *src, int32_t *dest)
{
	uint8_t i = *(const uint8_t *)src;

	*dest = PackUIntToInt32(i);

	return 1;
}

static void
_UInt8_SetCompact(const field_t *self, int32_t data, void *dest, srw_mem *mem)
{
	uint32_t i = UnpackIntToUInt32(data);

	if (i > UINT8_MAX)
	{
		SRW_Warnf("Value outside sizeof(uint8_t) bound: %" PRIu32 ", truncating", i);
	}

	*(uint8_t *)dest = (uint8_t)i;
}

static int
_UInt8_Skip(const fieldtype_t * const *types, qio_t *stream)
{
	return QIO_Seek(1, QIO_SEEK_CUR, stream);
}

static void
_UInt8_Print(const field_t *self, int opt, const void *base, qioprint_t *stream)
{
	QIO_Printf(stream, "%" PRIu8, *(const uint8_t *)base);
}

const fieldtype_t ft_uint8 =
{
	.name = "core:uint8",

	.GetStride = _UInt8_GetStride,
	.IsBlank = _UInt8_IsBlank,
	.Read = _UInt8_Read,
	.Write = _UInt8_Write,
	.GetCompact = _UInt8_GetCompact,
	.SetCompact = _UInt8_SetCompact,
	.Skip = _UInt8_Skip,

	.Print = _UInt8_Print
};

const fieldmd_t fmd_uint8 = {&ft_uint8, NULL};

/*
 * short_as16
 * always store "short" as 2 bytes
 */

static size_t
_ShortAs16_GetStride(const void *info)
{
	return sizeof(short);
}

static int
_ShortAs16_IsBlank(const field_t *self, const void *base)
{
	return *(const short *)base == 0;
}

static int
_ShortAs16_Read(const field_t *self, const fieldtype_t * const *types, void *dest, qio_t *stream, srw_mem *mem)
{
	return srw_end->Read2(dest, stream);
}

static int
_ShortAs16_Write(const field_t *self, const fieldtype_t * const *types, const void *src, qio_t *stream)
{
	int32_t i32;
	int16_t i16;
	short i;

	i = *(const short *)src;
	i32 = i;

	/* short may be larger than 2 bytes */
	if (i32 > INT16_MAX || i32 < INT16_MIN)
	{
		SRW_Warnf("Value outside 16-bit bound: %hd, truncating", i);
		i &= 0xFFFF;
	}

	i16 = (int16_t)i;

	return srw_end->Write2(&i16, stream);
}

static int
_ShortAs16_GetCompact(const field_t *self, const void *src, int32_t *dest)
{
	short i = *(const short *)src;
	int64_t i64 = i;

	if (i64 > INT32_MAX || i64 < INT32_MIN)
	{
		SRW_Warnf("Value outside 32-bit bound: %hd, truncating large short\n", i);
	}

	*dest = (int32_t)i;

	return 1;
}

static void
_ShortAs16_SetCompact(const field_t *self, int32_t data, void *dest, srw_mem *mem)
{
	if (data > SHRT_MAX || data < SHRT_MIN)
	{
		SRW_Warnf("Value outside sizeof(short) bound: %" PRId32 ", truncating", data);
	}

	*(short *)dest = (short)data;
}

static int
_ShortAs16_Skip(const fieldtype_t * const *types, qio_t *stream)
{
	return QIO_Seek(sizeof(int16_t), QIO_SEEK_CUR, stream);
}

static void
_ShortAs16_Print(const field_t *self, int opt, const void *base, qioprint_t *stream)
{
	QIO_Printf(stream, "%hd", *(const short *)base);
}

const fieldtype_t ft_short_as16 =
{
	.name = "core:short_as16",

	.GetStride = _ShortAs16_GetStride,
	.IsBlank = _ShortAs16_IsBlank,
	.Read = _ShortAs16_Read,
	.Write = _ShortAs16_Write,
	.GetCompact = _ShortAs16_GetCompact,
	.SetCompact = _ShortAs16_SetCompact,
	.Skip = _ShortAs16_Skip,

	.Print = _ShortAs16_Print
};

const fieldmd_t fmd_short_as16 = {&ft_short_as16, NULL};

/*
 * int_as32
 * always store "int" as 4 bytes
 */

static void
_IntAs32_FromString(const field_t *self, void *base, const char *s, srw_mem *mem)
{
	*(int *)base = atoi(s);
}

static size_t
_IntAs32_GetStride(const void *info)
{
	return sizeof(int);
}

static int
_IntAs32_IsBlank(const field_t *self, const void *base)
{
	return *(const int *)base == 0;
}

static int
_IntAs32_Read(const field_t *self, const fieldtype_t * const *types, void *dest, qio_t *stream, srw_mem *mem)
{
	int32_t i;

	if (!srw_end->Read4(&i, stream))
	{
		return 0;
	}

	/* int may be smaller than 4 bytes */
	if (i > INT_MAX || i < INT_MIN)
	{
		SRW_Warnf("Value outside sizeof(int) bound: %" PRId32 ", truncating", i);
		i &= 0xFFFFFFFF;
	}

	*(int *)dest = (int)i;

	return 1;
}

static int
_IntAs32_Write(const field_t *self, const fieldtype_t * const *types, const void *src, qio_t *stream)
{
	int32_t i32;
	int i;

	i = *(const int *)src;

	/* int may be larger than 4 bytes */
	if (i > INT32_MAX || i < INT32_MIN)
	{
		SRW_Warnf("Value outside 32-bit bound: %d, truncating", i);
		i &= 0xFFFFFFFF;
	}

	i32 = (int32_t)i;

	return srw_end->Write4(&i32, stream);
}

static int
_IntAs32_GetCompact(const field_t *self, const void *src, int32_t *dest)
{
	int i = *(const int *)src;

	if (i > INT32_MAX || i < INT32_MIN)
	{
		SRW_Warnf("Value outside 32-bit bound: %d, truncating", i);
	}

	*dest = (int32_t)i;

	return 1;
}

static void
_IntAs32_SetCompact(const field_t *self, int32_t data, void *dest, srw_mem *mem)
{
	if (data > INT_MAX || data < INT_MIN)
	{
		SRW_Warnf("Value outside sizeof(int) bound: %" PRId32 ", truncating", data);
	}

	*(int *)dest = (int)data;
}

static int
_IntAs32_Skip(const fieldtype_t * const *types, qio_t *stream)
{
	return QIO_Seek(sizeof(int32_t), QIO_SEEK_CUR, stream);
}

static void
_IntAs32_Print(const field_t *self, int opt, const void *base, qioprint_t *stream)
{
	QIO_Printf(stream, "%d", *(const int *)base);
}

const fieldtype_t ft_int_as32 =
{
	.name = "core:int_as32",

	.FromString = _IntAs32_FromString,

	.GetStride = _IntAs32_GetStride,
	.IsBlank = _IntAs32_IsBlank,
	.Read = _IntAs32_Read,
	.Write = _IntAs32_Write,
	.GetCompact = _IntAs32_GetCompact,
	.SetCompact = _IntAs32_SetCompact,
	.Skip = _IntAs32_Skip,

	.Print = _IntAs32_Print
};

const fieldmd_t fmd_int_as32 = {&ft_int_as32, NULL};

/*
 * float
 */

static void
_Float_FromString(const field_t *self, void *base, const char *s, srw_mem *mem)
{
	*(float *)base = atof(s);
}

static size_t
_Float_GetStride(const void *info)
{
	return sizeof(float);
}

static int
_Float_IsBlank(const field_t *self, const void *base)
{
	return *(const float *)base == 0.0f;
}

static int
_Float_Read(const field_t *self, const fieldtype_t * const *types, void *dest, qio_t *stream, srw_mem *mem)
{
	return srw_end->ReadFloat(dest, stream);
}

static int
_Float_Write(const field_t *self, const fieldtype_t * const *types, const void *src, qio_t *stream)
{
	return srw_end->WriteFloat(src, stream);
}

static int
_Float_GetCompact(const field_t *self, const void *src, int32_t *dest)
{
	float ft, f = *(const float *)src;
	int32_t i;

	if (!isfinite(f))
	{
		return 0;
	}

	ft = truncf(f);
	if (f != ft)
	{
		return 0;
	}

	i = (int32_t)ft;
	if ((float)i != ft)
	{
		return 0;
	}

	*dest = i;

	return 1;
}

static void
_Float_SetCompact(const field_t *self, int32_t data, void *dest, srw_mem *mem)
{
	*(float *)dest = (float)data;
}

static int
_Float_Skip(const fieldtype_t * const *types, qio_t *stream)
{
	return QIO_Seek(sizeof(float), QIO_SEEK_CUR, stream);
}

static void
_Float_Print(const field_t *self, int opt, const void *base, qioprint_t *stream)
{
	QIO_Printf(stream, "%f", *(const float *)base);
}

const fieldtype_t ft_float =
{
	.name = "core:float",

	.FromString = _Float_FromString,

	.GetStride = _Float_GetStride,
	.IsBlank = _Float_IsBlank,
	.Read = _Float_Read,
	.Write = _Float_Write,
	.GetCompact = _Float_GetCompact,
	.SetCompact = _Float_SetCompact,
	.Skip = _Float_Skip,

	.Print = _Float_Print
};

const fieldmd_t fmd_float = {&ft_float, NULL};

/*
 * string
 */

static void
_Str_FromString(const field_t *self, void *base, const char *s, srw_mem *mem)
{
	char *new_s = SRW_Alloc(strlen(s) + 1, mem);

	if (new_s)
	{
		strcpy(new_s, s);
		*(char **)base = new_s;
	}
}

static int
_Str_Read(const field_t *self, const fieldtype_t * const *types, void *dest, qio_t *stream, srw_mem *mem)
{
	return SRW_ReadString(dest, stream, mem);
}

static int
_Str_Write(const field_t *self, const fieldtype_t * const *types, const void *src, qio_t *stream)
{
	return SRW_WriteString(*(const char **)src, 0, 0, stream);
}

static int
_Str_Skip(const fieldtype_t * const *types, qio_t *stream)
{
	return SRW_SkipString(stream);
}

static void
_Str_Print(const field_t *self, int opt, const void *base, qioprint_t *stream)
{
	SRW_PrintString(*(const char **)base, stream);
}

const fieldtype_t ft_string =
{
	.name = "core:string",

	.FromString = _Str_FromString,

	.GetStride = SRW_Ptr_GetStride,
	.IsBlank = SRW_Ptr_IsBlank,
	.Read = _Str_Read,
	.Write = _Str_Write,
	.Skip = _Str_Skip,

	.Print = _Str_Print
};

const fieldmd_t fmd_string = {&ft_string, NULL};

/*
 * string8
 * for short strings whose length is stored as 1 byte
 */

static int
_Str8_Read(const field_t *self, const fieldtype_t * const *types, void *dest, qio_t *stream, srw_mem *mem)
{
	return SRW_ReadString8(dest, stream, mem);
}

static int
_Str8_Write(const field_t *self, const fieldtype_t * const *types, const void *src, qio_t *stream)
{
	return SRW_WriteString8(*(const char **)src, 0, 0, stream);
}

static int
_Str8_Skip(const fieldtype_t * const *types, qio_t *stream)
{
	return SRW_SkipString8(stream);
}

const fieldtype_t ft_string8 =
{
	.name = "core:string8",

	.FromString = _Str_FromString,

	.GetStride = SRW_Ptr_GetStride,
	.IsBlank = SRW_Ptr_IsBlank,
	.Read = _Str8_Read,
	.Write = _Str8_Write,
	.Skip = _Str8_Skip,

	.Print = _Str_Print
};

const fieldmd_t fmd_string8 = {&ft_string8, NULL};

/*
 * inline_string
 */

static size_t
_IStr_GetStride(const void *info)
{
	const istring_info_t *istr = info;

	return istr ? istr->maxlen : 0;
}

static int
_IStr_IsBlank(const field_t *self, const void *base)
{
	return *(const char *)base == '\0';
}

static int
_IStr_Read(const field_t *self, const fieldtype_t * const *types, void *dest, qio_t *stream, srw_mem *mem)
{
	const istring_info_t *info;

	info = self->md->info;
	if (!info || !info->maxlen)
	{
		SRW_Warn("No buffer length info");
		return self->md->type->Skip(types, stream);
	}

	return SRW_ReadStringToBuffer(dest, info->maxlen, 0, stream);
}

static int
_IStr_Write(const field_t *self, const fieldtype_t * const *types, const void *src, qio_t *stream)
{
	return SRW_WriteString(src, 0, 0, stream);
}

static void
_IStr_Print(const field_t *self, int opt, const void *base, qioprint_t *stream)
{
	SRW_PrintString(base, stream);
}

const fieldtype_t ft_istring =
{
	.name = "core:inline_string",

	.GetStride = _IStr_GetStride,
	.IsBlank = _IStr_IsBlank,
	.Read = _IStr_Read,
	.Write = _IStr_Write,
	.Skip = _Str_Skip,

	.Print = _IStr_Print
};
/*
 * inline_array
 */

static int
SRW_Array_SkipContent(alen_t alen, const fieldtype_t * const *types, const fieldtype_t *ft, qio_t *stream)
{
	alen_t i;

	if (!alen)
	{
		return 1;
	}

	if (!ft->Skip)
	{
		SRW_Warnf("Array type %s does not support Skip", ft->name);
		return 0;
	}

	for (i = 0; i < alen; i++)
	{
		if (!ft->Skip(types, stream))
		{
			return 0;
		}
	}

	return 1;
}

static alen_t
SRW_Array_LastElement(alen_t len, const fieldmd_t *md, const void *base)
{
	const fieldtype_t *ft;
	field_t f;
	size_t stride;
	alen_t i;

	if (!len || !md)
	{
		return len + 1;
	}

	ft = md->type;
	if (!ft->IsBlank || !ft->GetStride)
	{
		return len + 1;
	}

	stride = ft->GetStride(md->info);

	f.name = "(array_elem)";
	f.ofs = 0;
	f.md = md;
	f.flags = 0;
	f.id = 0;

	for (i = len - 1; i > 0; i--)
	{
		const void *elem = (const char *)base + (i * stride);

		if (!ft->IsBlank(&f, elem))
		{
			return i;
		}
	}

	return ft->IsBlank(&f, base) ? len : 0;
}

static size_t
_IArr_GetStride(const void *info)
{
	const iarray_info_t *iarr = info;

	if (!iarr || !iarr->md)
	{
		return 0;
	}

	return iarr->len * iarr->md->type->GetStride(iarr->md->info);
}

static int
_IArr_IsBlank(const field_t *self, const void *base)
{
	const iarray_info_t *iarr = self->md->info;

	return !iarr ? 1 : SRW_Array_LastElement(iarr->len, iarr->md, base) >= iarr->len;
}

static int
_IArr_Read(const field_t *self, const fieldtype_t * const *types, void *dest, qio_t *stream, srw_mem *mem)
{
	const iarray_info_t *iarr;
	const fieldtype_t *ft;
	field_t f;
	size_t stride;
	alen_t i, alen, rlen;
	fti_t ftindex;

	if (!srw_end->Read4(&alen, stream))
	{
		return 0;
	}

	if (!alen)
	{
		return 1;
	}

	if (!ReadFTI(&ftindex, stream))
	{
		return 0;
	}

	ft = SRW_GetType(ftindex, types);
	if (!ft)
	{
		SRW_Warnf("Array type index not found: %" PRIu8, ftindex);
		return 0;
	}

	iarr = self->md->info;
	if (!iarr || !iarr->md)
	{
		SRW_Warn("No array info");
		return SRW_Array_SkipContent(alen, types, ft, stream);
	}

	if (ft != iarr->md->type)
	{
		SRW_Warnf("Array type mismatch: %s vs %s", ft->name, self->md->type->name);
		return SRW_Array_SkipContent(alen, types, ft, stream);
	}

	if (!ft->Read)
	{
		SRW_Warnf("Array type %s does not support Read", ft->name);
		return SRW_Array_SkipContent(alen, types, ft, stream);
	}

	stride = ft->GetStride(iarr->md);
	if (!stride)
	{
		SRW_Warnf("Array type %s has 0 stride", ft->name);
		return SRW_Array_SkipContent(alen, types, ft, stream);
	}

	if (alen > iarr->len)
	{
		SRW_Warnf("Destination array too small: %u > %u", alen, iarr->len);
		rlen = iarr->len;
	}
	else
	{
		rlen = alen;
	}

	f.name = "(array_elem)";
	f.ofs = 0;
	f.md = iarr->md;
	f.flags = 0;
	f.id = 0;

	SRW_PushWarnHeader(self->name);

	for (i = 0; i < rlen; i++)
	{
		void *elem = (char *)dest + (i * stride);

		if (!ft->Read(&f, types, elem, stream, mem))
		{
			SRW_PopWarnHeader();
			return 0;
		}
	}

	for (i = rlen; i < alen; i++)
	{
		if (!ft->Skip || !ft->Skip(types, stream))
		{
			SRW_PopWarnHeader();
			return 0;
		}
	}

	SRW_PopWarnHeader();

	return 1;
}

static int
_IArr_Write(const field_t *self, const fieldtype_t * const *types, const void *src, qio_t *stream)
{
	const iarray_info_t *iarr;
	const fieldtype_t *ft;
	field_t f;
	alen_t i, alen;
	size_t stride;
	fti_t ftindex;

	iarr = self->md->info;
	if (!iarr || !iarr->md)
	{
		SRW_Warn("No array info");
		return 0;
	}

	alen = iarr->len;
	if (!srw_end->Write4(&alen, stream))
	{
		return 0;
	}

	if (!alen)
	{
		return 1;
	}

	ft = iarr->md->type;

	ftindex = SRW_GetTypeIndex(ft, types);
	if (ftindex == FTI_MAX)
	{
		SRW_Warnf("Array type %s not found in list", ft->name);
		return 0;
	}

	if (!WriteFTI(&ftindex, stream))
	{
		return 0;
	}

	if (!ft->Write)
	{
		SRW_Warnf("Array type %s does not support Write", ft->name);
		return 0;
	}

	stride = ft->GetStride(iarr->md->info);
	if (!stride)
	{
		SRW_Warnf("Array type %s has 0 stride", ft->name);
		return 0;
	}

	f.name = "(array_elem)";
	f.ofs = 0;
	f.md = iarr->md;
	f.flags = 0;
	f.id = 0;

	SRW_PushWarnHeader(self->name);

	for (i = 0; i < alen; i++)
	{
		const void *elem = (const char *)src + (i * stride);

		if (!ft->Write(&f, types, elem, stream))
		{
			SRW_PopWarnHeader();
			return 0;
		}
	}

	SRW_PopWarnHeader();

	return 1;
}

static int
_IArr_Skip(const fieldtype_t * const *types, qio_t *stream)
{
	const fieldtype_t *ft;
	alen_t i, alen;
	fti_t ftindex;

	if (!srw_end->Read4(&alen, stream) ||
		!ReadFTI(&ftindex, stream))
	{
		return 0;
	}

	ft = SRW_GetType(ftindex, types);
	if (!ft)
	{
		return 0;
	}

	for (i = 0; i < alen; i++)
	{
		if (!ft->Skip(types, stream))
		{
			return 0;
		}
	}

	return 1;
}

static void
_IArr_Print(const field_t *self, int opt, const void *base, qioprint_t *stream)
{
	const iarray_info_t *iarr = self->md->info;
	const fieldtype_t *ft;
	unsigned int n, npline;
	field_t f;
	size_t stride;
	alen_t i;

	if (!iarr)
	{
		QIO_Print(stream, "[<no array info>]");
		return;
	}

	if (!iarr->md || !iarr->md->type)
	{
		QIO_Printf(stream, "%u items [<subtype unknown>]", iarr->len);
		return;
	}

	if (!iarr->len)
	{
		QIO_Print(stream, "0 items []");
		return;
	}

	ft = iarr->md->type;
	if (!ft->GetStride || !ft->Print)
	{
		QIO_Printf(stream, "%u items [<%s not printable>]", iarr->len, ft->name);
		return;
	}

	stride = ft->GetStride(iarr->md);
	if (!stride)
	{
		QIO_Printf(stream, "%u items: [<0 stride>]", iarr->len);
		return;
	}

	npline = iarr->npline;
	if (!npline)
	{
		npline = 1;
	}

	f.name = "(array_elem)";
	f.ofs = 0;
	f.md = iarr->md;
	f.flags = 0;
	f.id = 0;

	QIO_Printf(stream, "%u items [\n", iarr->len);
	QIO_IncIndent(stream);

	for (i = 0, n = 1; i < iarr->len; i++, n++)
	{
		const void *elem = (const char *)base + (i * stride);

		if (n == 1)
		{
			QIO_PrintIndent(stream);
		}
		else
		{
			QIO_Print(stream, " ");
		}

		ft->Print(&f, opt, elem, stream);

		if ((i + 1) < iarr->len)
		{
			QIO_Print(stream, ",");
		}

		if ((i + 1) >= iarr->len || n == npline)
		{
			QIO_Print(stream, "\n");
			n = 0;
		}
	}

	QIO_DecIndent(stream);
	QIO_PrintIndent(stream);
	QIO_Print(stream, "]");
}

const fieldtype_t ft_iarray =
{
	.name = "core:inline_array",

	.GetStride = _IArr_GetStride,
	.IsBlank = _IArr_IsBlank,
	.Read = _IArr_Read,
	.Write = _IArr_Write,
	.Skip = _IArr_Skip,

	.Print = _IArr_Print
};

/*
 * struct
 */

static size_t
_Struct_GetStride(const void *info)
{
	const structdef_t *sd = info;

	return sd ? sd->size : 0;
}

static int
_Struct_IsBlank(const field_t *self, const void *base)
{
	const structdef_t *sd = self->md->info;
	const field_t *f;

	if (!sd)
	{
		return 1;
	}

	for (f = sd->start; f < sd->end; f++)
	{
		const void *fbase = (const char *)base + f->ofs;

		if (f->md->type->IsBlank &&
			!f->md->type->IsBlank(f, fbase))
		{
			return 0;
		}
	}

	return 1;
}

static int
_Struct_Read(const field_t *self, const fieldtype_t * const *types, void *dest, qio_t *stream, srw_mem *mem)
{
	const structdef_t *sd = self->md->info;
	int ret;

	SRW_PushWarnHeader(sd->name);
	ret = SRW_ReadStruct(sd, types, dest, stream, mem);
	SRW_PopWarnHeader();

	return ret;
}

static int
_Struct_Write(const field_t *self, const fieldtype_t * const *types, const void *src, qio_t *stream)
{
	const structdef_t *sd = self->md->info;
	int ret;

	SRW_PushWarnHeader(sd->name);
	ret = SRW_WriteStruct(sd, types, src, stream);
	SRW_PopWarnHeader();

	return ret;
}

static int
_Struct_Skip(const fieldtype_t * const *types, qio_t *stream)
{
	return SRW_SkipStruct(types, stream);
}

static void
_Struct_Print(const field_t *self, int opt, const void *base, qioprint_t *stream)
{
	SRW_PrintStruct(self->md->info, opt, base, stream);
}

const fieldtype_t ft_struct =
{
	.name = "core:struct",

	.GetStride = _Struct_GetStride,
	.IsBlank = _Struct_IsBlank,
	.Read = _Struct_Read,
	.Write = _Struct_Write,
	.Skip = _Struct_Skip,

	.Print = _Struct_Print
};

/*
 * funcptr
 */
#define MAX_FUNCNAME_LEN 63

static int
_Fn_Read(const field_t *self, const fieldtype_t * const *types, void *dest, qio_t *stream, srw_mem *alloc)
{
	const functionList_t *list;
	char name[MAX_FUNCNAME_LEN + 1];

	if (!SRW_ReadString8ToBuffer(name, sizeof(name), 1, stream))
	{
		return 0;
	}

	if (*name == '\0')
	{
		SRW_Warn("Function name empty");
		return 1;
	}

	list = self->md->info;
	if (!list)
	{
		SRW_Warn("No function list");
	}
	else
	{
		fnvoid address = FindFuncByName(list, name);

		if (!address)
		{
			SRW_Warnf("Function '%s' not found in %s", name, list->name);
		}

		*(fnvoid *)dest = address;
	}

	return 1;
}

static int
_Fn_Write(const field_t *self, const fieldtype_t * const *types, const void *src, qio_t *stream)
{
	const functionList_t *list = self->md->info;
	const char *name;

	if (!list)
	{
		SRW_Warn("No function list");
		name = NULL;
	}
	else
	{
		fnvoid address = *(fnvoid *)src;

		name = GetFuncName(list, address);
		if (!name)
		{
			SRW_Warnf("Function at address 0x%p not found in %s",
				address, list->name);
		}
	}

	return SRW_WriteString8(name, MAX_FUNCNAME_LEN, 1, stream);
}

static void
_Fn_Print(const field_t *self, int opt, const void *base, qioprint_t *stream)
{
	const functionList_t *list;
	const char *name;
	fnvoid address;

	address = *(fnvoid *)base;
	if (!address)
	{
		QIO_Print(stream, "(null)");
		return;
	}

	list = self->md->info;
	if (!list)
	{
		QIO_Printf(stream, "0x%p/<no list>", address);
		return;
	}

	name = GetFuncName(list, address);
	if (!name)
	{
		QIO_Printf(stream, "0x%p/%s", address, list->name);
	}
	else
	{
		QIO_Printf(stream, "%s/%s", name, list->name);
	}
}

const fieldtype_t ft_funcptr =
{
	.name = "base:funcptr",

	.GetStride = SRW_Ptr_GetStride,
	.IsBlank = SRW_Ptr_IsBlank,
	.Read = _Fn_Read,
	.Write = _Fn_Write,
	.Skip = _Str8_Skip,

	.Print = _Fn_Print
};
