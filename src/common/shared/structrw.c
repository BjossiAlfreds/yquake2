
#include "../header/structrw.h"
#include <string.h>
#include <inttypes.h>

#define SRW_COMP1 16384
#define SRW_COMP2 32768
#define SRW_COMP4 (16384|32768)
#define SRW_MASK_COMP (16384|32768)

static const uint8_t srw_version = SRW_VERSION;
static uint8_t srw_rversion = SRW_VERSION;

int
SRW_ReadVersion(qio_t *stream)
{
	return QIO_Read(&srw_rversion, 1, stream);
}

int
SRW_WriteVersion(qio_t *stream)
{
	return QIO_Write(&srw_version, 1, stream);
}

typedef uint8_t tnlen_t;

const qio_endian *srw_end = &qio_be;

erep_t srw_warn;

void
SRW_InitWarn(erepheader_t *headers, size_t maxheaders, qioprint_t *stream)
{
	EREP_Init(&srw_warn, headers, maxheaders, stream);
}

void
SRW_FreeWarn(void)
{
	EREP_Free(&srw_warn);
}

void *
SRW_Alloc(size_t n, srw_mem *mem)
{
	return (mem && mem->Alloc) ?
		mem->Alloc(n, mem->opq) : NULL;
}

void
SRW_Free(void *ptr, srw_mem *mem)
{
	if (mem && mem->Free)
	{
		mem->Free(ptr, mem->opq);
	}
}

const field_t *
SRW_FindFieldByID(const structdef_t *sd, fh_t id)
{
	const field_t *f;

	for (f = sd->start; f < sd->end; f++)
	{
		if (f->id == id)
		{
			return f;
		}
	}

	return NULL;
}

const field_t *
SRW_FindFieldByName(const structdef_t *sd, const char *name)
{
	const field_t *f;

	for (f = sd->start; f < sd->end; f++)
	{
		if (!strcmp(f->name, name))
		{
			return f;
		}
	}

	return NULL;
}

static const float fltest = -67.625f;

int
SRW_WriteFloatTest(qio_t *stream)
{
	uint8_t szs_float = sizeof(float);

	return QIO_Write(&szs_float, 1, stream) &&
		srw_end->WriteFloat(&fltest, stream);
}

int
SRW_ReadFloatTest(qio_t *stream)
{
	uint8_t szf_float;
	float f;

	if (!QIO_Read(&szf_float, 1, stream))
	{
		return SRW_FLTEST_IOERR;
	}

	if (szf_float != sizeof(float))
	{
		SRW_Warnf("Float test sizeof: %u (system) != %u (file)",
			sizeof(float), szf_float);

		return QIO_Seek(szf_float, QIO_SEEK_CUR, stream) ?
			SRW_FLTEST_SIZEOF : SRW_FLTEST_IOERR;
	}

	if (!srw_end->ReadFloat(&f, stream))
	{
		return SRW_FLTEST_IOERR;
	}

	if (f != fltest)
	{
		SRW_Warnf("Float test value: %f (system) != %f (file)", fltest, f);
		return SRW_FLTEST_VALUE;
	}

	return SRW_FLTEST_OK;
}

int
SRW_WriteTypeList(const fieldtype_t * const *types, qio_t *stream)
{
	static const tnlen_t eol = 0;
	const fieldtype_t * const *t;

	for (t = types; *t; t++)
	{
		const char *name;
		tnlen_t tnlen;

		name = (*t)->name;
		tnlen = (tnlen_t)strlen(name);

		if (!QIO_Write(&tnlen, sizeof(tnlen_t), stream) ||
			!QIO_Write(name, tnlen, stream))
		{
			return 0;
		}
	}

	return QIO_Write(&eol, sizeof(tnlen_t), stream);
}

fti_t
SRW_GetTypeIndex(const fieldtype_t *t, const fieldtype_t * const *types)
{
	fti_t i;

	for (i = 0; types[i] && i < FTI_MAX; i++)
	{
		if (types[i] == t)
		{
			return i;
		}
	}

	return FTI_MAX;
}

const fieldtype_t *
SRW_GetType(fti_t ftindex, const fieldtype_t * const *types)
{
	fti_t i;

	for (i = 0; types[i] && i < FTI_MAX; i++)
	{
		if (ftindex == i)
		{
			return types[i];
		}
	}

	return NULL;
}

static int
_SRW_ReadCompactField(const field_t *f, int type, void *obj, qio_t *stream, srw_mem *mem)
{
	int32_t data = 0;
	int16_t data16;
	int8_t data8;

	switch (type)
	{
		case SRW_COMP1:
			if (!QIO_Read(&data8, 1, stream))
			{
				return 0;
			}
			data = data8;
			break;
		case SRW_COMP2:
			if (!srw_end->Read2(&data16, stream))
			{
				return 0;
			}
			data = data16;
			break;
		case SRW_COMP4:
			if (!srw_end->Read4(&data, stream))
			{
				return 0;
			}
			break;
		default:
			return 0;
	}

	if (!f || !obj)
	{
		return 1;
	}

	if (!f->md->type->SetCompact)
	{
		SRW_Warnf("%s does not support SetCompact", f->md->type->name);
		return 1;
	}

	f->md->type->SetCompact(f, data, (char *)obj + f->ofs, mem);

	return 1;
}

static int
_SRW_Skip(const fieldtype_t *ft, const fieldtype_t * const *types, qio_t *stream)
{
	if (!ft->Skip)
	{
		SRW_Warnf("%s does not support Skip", ft->name);
		return 0;
	}

	return ft->Skip(types, stream);
}

int
SRW_ReadStruct(const structdef_t *sd, const fieldtype_t * const *types,
	void *obj, qio_t *stream, srw_mem *mem)
{
	while (1)
	{
		const field_t *f;
		const fieldtype_t *ft;
		void *base;
		fti_t ftindex;
		fh_t fh, comp;

		if (!srw_end->Read2(&fh, stream))
		{
			return 0;
		}

		comp = fh & SRW_MASK_COMP;
		fh &= ~SRW_MASK_COMP;

		if (!fh)
		{
			if (comp)
			{
				SRW_Warnf("Field footer contains compact flags: %u", comp);
				return 0;
			}

			break;
		}

		f = !sd ? NULL : SRW_FindFieldByID(sd, fh);
		if (comp)
		{
			if (!_SRW_ReadCompactField(f, comp, obj, stream, mem))
			{
				return 0;
			}

			continue;
		}

		if (!ReadFTI(&ftindex, stream))
		{
			return 0;
		}

		ft = SRW_GetType(ftindex, types);
		if (!ft)
		{
			SRW_Warnf("Type index not found: %" PRIu8, ftindex);
			return 0;
		}

		if (f)
		{
			SRW_SetWarnPrefix(f->name);

			if (ft != f->md->type)
			{
				SRW_Warnf("Type mismatch: %s vs %s", ft->name, f->md->type->name);

				if (!_SRW_Skip(ft, types, stream))
				{
					return 0;
				}

				continue;
			}

			if (f->flags & FFL_NOSAVE)
			{
				if (!_SRW_Skip(ft, types, stream))
				{
					return 0;
				}

				continue;
			}
		}
		else
		{
			if (!_SRW_Skip(ft, types, stream))
			{
				return 0;
			}

			continue;
		}

		if (!ft->Read)
		{
			SRW_Warnf("%s does not support Read", ft->name);

			if (!_SRW_Skip(ft, types, stream))
			{
				return 0;
			}

			continue;
		}

		base = (char *)obj + f->ofs;

		if (!ft->Read(f, types, base, stream, mem))
		{
			return 0;
		}
	}

	return 1;
}

static int
_SRW_WriteCompactField(const field_t *f, const void *src, qio_t *stream)
{
	int32_t data32;
	int8_t data8;
	fh_t id;

	if (!f->md->type->GetCompact)
	{
		return 0;
	}

	data32 = 0;

	if (!f->md->type->GetCompact(f, src, &data32))
	{
		return 0;
	}

	if (data32 > INT16_MAX || data32 < INT16_MIN)
	{
		id = f->id | SRW_COMP4;

		return (!srw_end->Write2(&id, stream) ||
			!srw_end->Write4(&data32, stream)) ? 2 : 1;
	}

	if (data32 > INT8_MAX || data32 < INT8_MIN)
	{
		int16_t data16 = (int16_t)data32;

		id = f->id | SRW_COMP2;

		return (!srw_end->Write2(&id, stream) ||
			!srw_end->Write2(&data16, stream)) ? 2 : 1;
	}

	id = f->id | SRW_COMP1;

	data8 = (int8_t)data32;

	return (!srw_end->Write2(&id, stream) ||
		!QIO_Write(&data8, 1, stream)) ? 2 : 1;
}

int
SRW_WriteStruct(const structdef_t *sd, const fieldtype_t * const *types,
	const void *obj, qio_t *stream)
{
	static const fh_t fh_footer = 0;
	const field_t *f;

	if (!sd)
	{
		SRW_Warn("No struct definition");
		return srw_end->Write2(&fh_footer, stream);
	}

	for (f = sd->start; f < sd->end; f++)
	{
		const fieldtype_t *ft;
		const void *base;
		fti_t ftindex;
		int ret;

		if (f->flags & FFL_NOSAVE)
		{
			continue;
		}

		SRW_SetWarnPrefix(f->name);

		if (!f->id)
		{
			SRW_Warn("Skipping field with ID 0");
			continue;
		}

		if (f->id & SRW_MASK_COMP)
		{
			SRW_Warnf("ID value too large: %hu", f->id);
			continue;
		}

		base = (const char *)obj + f->ofs;
		ft = f->md->type;

		if (ft->IsBlank && ft->IsBlank(f, base))
		{
			continue;
		}

		ret =_SRW_WriteCompactField(f, base, stream);
		if (ret == 2)
		{
			return 0;
		}
		if (ret == 1)
		{
			continue;
		}

		if (!ft->Write)
		{
			SRW_Warnf("%s does not support Write", ft->name);
			continue;
		}

		ftindex = SRW_GetTypeIndex(ft, types);
		if (ftindex == FTI_MAX)
		{
			SRW_Warnf("%s not in type list", ft->name);
			continue;
		}

		if (!srw_end->Write2(&f->id, stream) ||
			!WriteFTI(&ftindex, stream) ||
			!ft->Write(f, types, base, stream))
		{
			return 0;
		}
	}

	return srw_end->Write2(&fh_footer, stream);
}

static int
_SRW_SkipCompactField(fh_t comp, qio_t *stream)
{
	long n;

	switch (comp)
	{
		case SRW_COMP1:
			n = 1;
			break;
		case SRW_COMP2:
			n = 2;
			break;
		case SRW_COMP4:
			n = 4;
			break;
		default:
			return 0;
	}

	return QIO_Seek(n, QIO_SEEK_CUR, stream);
}

int
SRW_SkipStruct(const fieldtype_t * const *types, qio_t *stream)
{
	while (1)
	{
		const fieldtype_t *ft;
		fti_t ftindex;
		fh_t fh, comp;

		if (!srw_end->Read2(&fh, stream))
		{
			return 0;
		}

		comp = fh & SRW_MASK_COMP;
		fh &= ~SRW_MASK_COMP;

		if (!fh)
		{
			if (comp)
			{
				SRW_Warnf("Field footer contains compact flags: %uh", comp);
				return 0;
			}

			break;
		}

		if (comp)
		{
			if (!_SRW_SkipCompactField(comp, stream))
			{
				return 0;
			}

			continue;
		}

		if (!ReadFTI(&ftindex, stream))
		{
			return 0;
		}

		ft = SRW_GetType(ftindex, types);
		if (!ft)
		{
			SRW_Warnf("Type index not found: %uh", fh, ftindex);
			return 0;
		}

		if (!ft->Skip)
		{
			SRW_Warnf("%s does not support Skip", ft->name);
			return 0;
		}

		if (!ft->Skip(types, stream))
		{
			return 0;
		}
	}

	return 1;
}

static const field_t *
_SRW_LastPrintable(const structdef_t *sd, int opt, const void *obj, qioprint_t *stream)
{
	const field_t *f, *last = NULL;

	for (f = sd->start; f < sd->end; f++)
	{
		const fieldtype_t *ft;
		const void *base;

		if (f->flags & FFL_NOPRINT)
		{
			continue;
		}

		ft = f->md->type;
		base = (const char *)obj + f->ofs;

		if (!(opt & SRWPRINT_BLANKS) &&
			ft->IsBlank && ft->IsBlank(f, base))
		{
			continue;
		}

		last = f;
	}

	return last;
}

void
SRW_PrintStruct(const structdef_t *sd, int opt, const void *obj, qioprint_t *stream)
{
	const field_t *f, *last;

	if (!sd)
	{
		QIO_Print(stream, "{<struct type unknown>}");
		return;
	}

	last = _SRW_LastPrintable(sd, opt, obj, stream);
	if (!last)
	{
		QIO_Print(stream, "{}");
		return;
	}

	QIO_Print(stream, "{\n");
	QIO_IncIndent(stream);

	for (f = sd->start; f < sd->end; f++)
	{
		const fieldtype_t *ft;
		const void *base;

		if (f->flags & FFL_NOPRINT)
		{
			continue;
		}

		ft = f->md->type;
		base = (const char *)obj + f->ofs;

		if (!(opt & SRWPRINT_BLANKS) &&
			ft->IsBlank && ft->IsBlank(f, base))
		{
			continue;
		}

		QIO_PrintIndent(stream);
		QIO_Printf(stream, "%s: ", f->name);

		if (ft->Print)
		{
			ft->Print(f, opt, base, stream);
		}
		else
		{
			QIO_Printf(stream, "<%s not printable>", ft->name);
		}

		if (f == last)
		{
			QIO_Print(stream, "\n");
			break;
		}

		QIO_Print(stream, ",\n");
	}

	QIO_DecIndent(stream);
	QIO_PrintIndent(stream);
	QIO_Print(stream, "}");
}
