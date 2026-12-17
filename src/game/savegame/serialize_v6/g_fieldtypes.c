
#include "../../../common/header/structrw.h"
#include "../../../common/header/structrw_util.h"
#include "../../header/local.h"
#include "../mmoves.h"
#include <stddef.h>
#include <stdint.h>

/*
 * edict
 */

static edict_t *
_EdictByIndex(uint32_t i)
{
	if (!i)
	{
		return NULL;
	}

	i--;

	if (i >= game.maxentities)
	{
		printf("edict index %u out of bound %u\n", i, game.maxentities);
		return NULL;
	}

	return g_edicts + i;
}

static uint32_t
_EdictToIndex(const edict_t *e)
{
	size_t i;

	if (e < g_edicts)
	{
		return 0;
	}

	i = (size_t)(e - g_edicts);
	if (i >= UINT32_MAX)
	{
		return 0;
	}

	return (uint32_t)i + 1;
}

static int
_Ed_Read(const field_t *self, const fieldtype_t * const *types, void *dest, qio_t *stream, srw_mem *mem)
{
	uint32_t i;

	if (!srw_end->Read4(&i, stream))
	{
		return 0;
	}

	*(edict_t **)dest = _EdictByIndex(i);

	return 1;
}

static int
_Ed_Write(const field_t *self, const fieldtype_t * const *types, const void *src, qio_t *stream)
{
	uint32_t i;

	i = _EdictToIndex(*(const edict_t **)src);

	return srw_end->Write4(&i, stream);
}

static int
_Ed_GetCompact(const field_t *self, const void *src, int32_t *dest)
{
	uint32_t i;

	i = _EdictToIndex(*(const edict_t **)src);

	*dest = PackUIntToInt32(i);

	return 1;
}

static void
_Ed_SetCompact(const field_t *self, int32_t data, void *dest, srw_mem *mem)
{
	uint32_t i = UnpackIntToUInt32(data);

	*(edict_t **)dest = _EdictByIndex(i);
}

static int
_Ed_Skip(const fieldtype_t * const *types, qio_t *stream)
{
	return QIO_Seek(sizeof(uint32_t), QIO_SEEK_CUR, stream);
}

static void
_Ed_Print(const field_t *self, int opt, const void *base, qioprint_t *stream)
{
	const edict_t *e = *(const edict_t **)base;

	if (e > g_edicts)
	{
		QIO_Printf(stream, "%u:%s", (unsigned int)(e - g_edicts), e->classname);
	}
	else
	{
		QIO_Print(stream, "(null)");
	}
}

const fieldtype_t ft_edict =
{
	.name = "q2:edict",

	.GetStride = SRW_Ptr_GetStride,
	.IsBlank = SRW_Ptr_IsBlank,
	.Read = _Ed_Read,
	.Write = _Ed_Write,
	.GetCompact = _Ed_GetCompact,
	.SetCompact = _Ed_SetCompact,
	.Skip = _Ed_Skip,

	.Print = _Ed_Print
};

const fieldmd_t fmd_edict = {&ft_edict, NULL};

/*
 * gitem
 */

static gitem_t *
_ItemByIndex(uint32_t i)
{
	if (!i)
	{
		return NULL;
	}

	i--;

	if (i >= itemlist_len)
	{
		printf("item index %u out of bound %u\n", i, itemlist_len);
		return NULL;
	}

	return itemlist + i;
}

static uint32_t
_ItemToIndex(const gitem_t *it)
{
	size_t i;

	if (it < itemlist)
	{
		return 0;
	}

	i = (size_t)(it - itemlist);
	if (i >= UINT32_MAX)
	{
		return 0;
	}

	return (uint32_t)i + 1;
}

static int
_It_Read(const field_t *self, const fieldtype_t * const *types, void *dest, qio_t *stream, srw_mem *mem)
{
	uint16_t i;

	if (!srw_end->Read2(&i, stream))
	{
		return 0;
	}

	*(gitem_t **)dest = _ItemByIndex(i);

	return 1;
}

static int
_It_Write(const field_t *self, const fieldtype_t * const *types, const void *src, qio_t *stream)
{
	uint16_t i;

	i = _ItemToIndex(*(const gitem_t **)src);

	return srw_end->Write2(&i, stream);
}

static int
_It_GetCompact(const field_t *self, const void *src, int32_t *dest)
{
	uint32_t i;

	i = _ItemToIndex(*(const gitem_t **)src);

	*dest = PackUIntToInt32(i);

	return 1;
}

static void
_It_SetCompact(const field_t *self, int32_t data, void *dest, srw_mem *mem)
{
	uint32_t i = UnpackIntToUInt32(data);

	*(gitem_t **)dest = _ItemByIndex(i);
}

static int
_It_Skip(const fieldtype_t * const *types, qio_t *stream)
{
	return QIO_Seek(sizeof(uint16_t), QIO_SEEK_CUR, stream);
}

static void
_It_Print(const field_t *self, int opt, const void *base, qioprint_t *stream)
{
	const gitem_t *it = *(const gitem_t **)base;

	QIO_Print(stream, (it && it->classname) ? it->classname : "(null)");
}

const fieldtype_t ft_gitem =
{
	.name = "q2:gitem",

	.GetStride = SRW_Ptr_GetStride,
	.IsBlank = SRW_Ptr_IsBlank,
	.Read = _It_Read,
	.Write = _It_Write,
	.GetCompact = _It_GetCompact,
	.SetCompact = _It_SetCompact,
	.Skip = _It_Skip,

	.Print = _It_Print
};

const fieldmd_t fmd_gitem = {&ft_gitem, NULL};

/*
 * mmoveptr
 */
#define MMNAME_MAXLEN 63

static int
_MmovePtr_Read(const field_t *self, const fieldtype_t * const *types, void *dest, qio_t *stream, srw_mem *mem)
{
	char name[MMNAME_MAXLEN + 1];

	if (!SRW_ReadString8ToBuffer(name, sizeof(name), 1, stream))
	{
		return 0;
	}

	if (*name == '\0')
	{
		SRW_Warn("Blank mmove name");
	}
	else
	{
		mmove_t *mm = FindMmoveByName(name);

		if (!mm)
		{
			SRW_Warnf("Mmove %s not found", name);
		}

		*(mmove_t **)dest = mm;
	}

	return 1;
}

static int
_MmovePtr_Write(const field_t *self, const fieldtype_t * const *types, const void *src, qio_t *stream)
{
	const mmove_t *mm;
	const char *name;

	mm = *(const mmove_t **)src;
	name = GetMmoveName(mm);

	if (!name)
	{
		SRW_Warnf("Mmove at address 0x%p not found", mm);
	}

	return SRW_WriteString8(name, MMNAME_MAXLEN, 1, stream);
}

static int
_MmovePtr_Skip(const fieldtype_t * const *types, qio_t *stream)
{
	return SRW_SkipString8(stream);
}

static void
_MmovePtr_Print(const field_t *self, int opt, const void *base, qioprint_t *stream)
{
	const mmove_t *mm = *(const mmove_t **)base;

	if (!mm)
	{
		QIO_Print(stream, "(null)");
	}
	else
	{
		const char *name = GetMmoveName(mm);

		if (name)
		{
			QIO_Print(stream, name);
		}
		else
		{
			QIO_Printf(stream, "<0x%p>", mm);
		}
	}
}

const fieldtype_t ft_mmoveptr =
{
	.name = "q2g:mmoveptr",

	.GetStride = SRW_Ptr_GetStride,
	.IsBlank = SRW_Ptr_IsBlank,
	.Read = _MmovePtr_Read,
	.Write = _MmovePtr_Write,
	.Skip = _MmovePtr_Skip,

	.Print = _MmovePtr_Print
};

const fieldmd_t fmd_mmoveptr = {&ft_mmoveptr, NULL};
