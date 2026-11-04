
#include "../header/local.h"
#include "tables/gamemmove_decs.h"

/*
 * Map mmove objects to string names
 * Used for saving/loading mmove_t pointers
 */

typedef struct
{
	const char *name;
 	mmove_t *mmove;
} mmoveList_t;

static const mmoveList_t mmoves[] =
{
	#include "tables/gamemmove_list.h"
};

const char *
GetMmoveName(const mmove_t *mmove)
{
	const mmoveList_t *mml;

	for (mml = mmoves; mml < ARREND(mmoves); mml++)
	{
		if (mml->mmove == mmove)
		{
			return mml->name;
		}
	}

	return NULL;
}

mmove_t *
FindMmoveByName(const char *name)
{
	const mmoveList_t *mml;

	for (mml = mmoves; mml < ARREND(mmoves); mml++)
	{
		if (!strcmp(mml->name, name))
		{
			return mml->mmove;
		}
	}

	return NULL;
}
