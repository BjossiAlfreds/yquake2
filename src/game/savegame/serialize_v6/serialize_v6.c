
#include "../../../common/header/qioprint.h"
#include "../../../common/header/qio_std.h"
#include "../../../common/header/structrw.h"
#include "../../../common/header/structrw_types.h"
#include "../../../common/header/shared_fieldtypes.h"
#include "g_fieldtypes.h"
#include "g_structdefs.h"
#include "../../header/local.h"
#include <inttypes.h>

#define MAX_2BYTE_ENTNUM (UINT16_MAX - 1)

void InitAllocations(void);

/*
 * Tag allocator for srw_mem
 */

static void *
_AllocLevel(size_t n, void *opq)
{
	return gi.TagMalloc((int)n, TAG_LEVEL);
}

static void *
_AllocGame(size_t n, void *opq)
{
	return gi.TagMalloc((int)n, TAG_GAME);
}

static void
_Free(void *ptr, void *opq)
{
	gi.TagFree(ptr);
}

static srw_mem mem_level = {_AllocLevel, _Free, NULL};
static srw_mem mem_game = {_AllocGame, _Free, NULL};

/*
 * Field type index
 */

static const fieldtype_t *types[] =
{
	&ft_uint8,
	&ft_short_as16,
	&ft_int_as32,
	&ft_float,
	&ft_string,
	&ft_string8,
	&ft_istring,
	&ft_iarray,
	&ft_struct,
	&ft_funcptr,

	&ft_qboolean,
	&ft_vec3,
	&ft_svec3,

	&ft_edict,
	&ft_gitem,
	&ft_mmoveptr,

	NULL
};

/*
 * gi.dprintf for qioprint
 */

static void
_DPr_Print(void *opq, const char *s)
{
	gi.dprintf("%s", s);
}

static void
_DPr_Printf(void *opq, const char *fmt, va_list args)
{
	char s[128];

	vsnprintf(s, sizeof(s), fmt, args);

	gi.dprintf("%s", s);
}

qioprint_t
QIO_OpenDPrint(void)
{
	qioprint_t stream;

	memset(&stream, 0, sizeof(stream));

	stream.Print = _DPr_Print;
	stream.Printf = _DPr_Printf;
	stream.opq = NULL;

	return stream;
}

/*
 * read / write save
 */

int
ReadGame_V6(FILE *f)
{
	erepheader_t headers[8];
	qioprint_t txt;
	qio_t stream;
	int i;

	stream = QIO_FromFile(f);

	txt = QIO_OpenDPrint();
	QIO_InitSpaceIndent(&txt, 2);

	SRW_InitWarn(headers, ARRLEN(headers), &txt);

	SRW_PushWarnHeader("ReadGame");

	if (!SRW_ReadVersion(&stream) ||
		SRW_ReadFloatTest(&stream) != SRW_FLTEST_OK ||
		!SRW_ReadStruct(&sd_game_locals, types, &game, &stream, &mem_game))
	{
		SRW_FreeWarn();
		QIO_Close(&stream);

		return 0;
	}

	/* initialize entities and clients arrays */
	InitAllocations();

	for (i = 0; i < game.maxclients; i++)
	{
		SRW_PushWarnHeaderf("client %d", i);

		if (!SRW_ReadStruct(&sd_gclient, types, &game.clients[i], &stream, &mem_game))
		{
			SRW_FreeWarn();
			QIO_Close(&stream);

			return 0;
		}

		SRW_PopWarnHeader();
	}

	SRW_FreeWarn();
	QIO_Close(&stream);

	return 1;
}

int
WriteGame_V6(FILE *f, qboolean autosave)
{
	erepheader_t headers[8];
	qioprint_t txt;
	qio_t stream;
	qboolean tmp;
	int i;

	stream = QIO_FromFile(f);

	txt = QIO_OpenDPrint();
	QIO_InitSpaceIndent(&txt, 2);

	SRW_InitWarn(headers, ARRLEN(headers), &txt);

	SRW_PushWarnHeader("WriteGame");

	tmp = game.autosaved;
	game.autosaved = autosave;

	if (!SRW_WriteVersion(&stream) ||
		!SRW_WriteFloatTest(&stream) ||
		!SRW_WriteStruct(&sd_game_locals, types, &game, &stream))
	{
		game.autosaved = tmp;

		QIO_Close(&stream);
		SRW_FreeWarn();

		return 0;
	}

	game.autosaved = tmp;

	for (i = 0; i < game.maxclients; i++)
	{
		SRW_PushWarnHeaderf("client %d", i);

		if (!SRW_WriteStruct(&sd_gclient, types, &game.clients[i], &stream))
		{
			QIO_Close(&stream);
			SRW_FreeWarn();

			return 0;
		}

		SRW_PopWarnHeader();
	}

	QIO_Close(&stream);
	SRW_FreeWarn();

	return 1;
}

int
ReadLevel_V6(FILE *f)
{
	erepheader_t headers[8];
	qioprint_t txt;
	qio_t stream;
	uint8_t is_4b;

	stream = QIO_FromFile(f);

	txt = QIO_OpenDPrint();
	QIO_InitSpaceIndent(&txt, 2);

	SRW_InitWarn(headers, ARRLEN(headers), &txt);

	SRW_PushWarnHeader("ReadLevel");

	gi.FreeTags(TAG_LEVEL);

	memset(g_edicts, 0, game.maxentities * sizeof(g_edicts[0]));
	globals.num_edicts = game.maxclients + 1;

	if (!SRW_ReadVersion(&stream) ||
		!QIO_Read(&is_4b, 1, &stream) ||
		!SRW_ReadStruct(&sd_level_locals, types, &level, &stream, &mem_level))
	{
		SRW_FreeWarn();
		QIO_Close(&stream);

		return 0;
	}

	level.body_que %= BODY_QUEUE_SIZE;

	while (1)
	{
		edict_t *e;
		uint32_t entnum = 0;
		int i;

		if (!is_4b)
		{
			uint16_t i16 = 0;

			if (!srw_end->Read2(&i16, &stream))
			{
				SRW_FreeWarn();
				QIO_Close(&stream);

				return 0;
			}

			entnum = i16;
		}
		else if (!srw_end->Read4(&entnum, &stream))
		{
			SRW_FreeWarn();
			QIO_Close(&stream);

			return 0;
		}

		if (!entnum)
		{
			break;
		}

		if (entnum > (uint32_t)game.maxentities)
		{
			SRW_FreeWarn();
			QIO_Close(&stream);

			gi.error("%s: entnum out of bounds: %" PRIu32, __func__, entnum);
			return 0;
		}

		i = (int)entnum - 1;

		if (i >= globals.num_edicts)
		{
			globals.num_edicts = i + 1;
		}

		e = &g_edicts[i];

		SRW_PushWarnHeaderf("entity %d", i);

		if (!SRW_ReadStruct(&sd_edict, types, e, &stream, &mem_level))
		{
			SRW_FreeWarn();
			QIO_Close(&stream);

			return 0;
		}

		SRW_PopWarnHeader();

		/* sanitize certain field values */
		e->inuse = true;
		e->s.number = e - g_edicts;
		VectorCopy(e->s.origin, e->s.old_origin);

		if (!e->classname)
		{
			e->classname = "noclass";
		}

		gi.linkentity(e);
	}

	SRW_FreeWarn();
	QIO_Close(&stream);

	return 1;
}

int
WriteLevel_V6(FILE *f)
{
	erepheader_t headers[8];
	qioprint_t txt;
	qio_t stream;
	uint32_t i, nents;
	uint8_t is_4b;

	stream = QIO_FromFile(f);

	txt = QIO_OpenDPrint();
	QIO_InitSpaceIndent(&txt, 2);

	SRW_InitWarn(headers, ARRLEN(headers), &txt);

	SRW_PushWarnHeader("WriteLevel");

	is_4b = (globals.num_edicts - 1) > MAX_2BYTE_ENTNUM;

	if (!SRW_WriteVersion(&stream) ||
		!QIO_Write(&is_4b, 1, &stream) ||
		!SRW_WriteStruct(&sd_level_locals, types, &level, &stream))
	{
		SRW_FreeWarn();
		QIO_Close(&stream);

		return 0;
	}

	/* 0 is used as end-of-list, so add 1 to index */
	nents = (uint32_t)globals.num_edicts + 1;

	for (i = 1; i < nents; i++)
	{
		const edict_t *e = &g_edicts[i - 1];

		if (!e->inuse)
		{
			continue;
		}

		SRW_PushWarnHeaderf("entity %d", i - 1);

		if (!is_4b)
		{
			uint16_t i16 = i;

			if (!srw_end->Write2(&i16, &stream))
			{
				SRW_FreeWarn();
				QIO_Close(&stream);

				return 0;
			}
		}
		else if (!srw_end->Write4(&i, &stream))
		{
			SRW_FreeWarn();
			QIO_Close(&stream);

			return 0;
		}

		if (!SRW_WriteStruct(&sd_edict, types, e, &stream))
		{
			SRW_FreeWarn();
			QIO_Close(&stream);

			return 0;
		}

		SRW_PopWarnHeader();
	}

	i = 0;

	if (!srw_end->Write4(&i, &stream))
	{
		QIO_Close(&stream);
		SRW_FreeWarn();

		return 0;
	}

	SRW_FreeWarn();
	QIO_Close(&stream);

	return 1;
}
