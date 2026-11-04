
#include "../header/funclist.h"
#include <stddef.h>
#include <string.h>

const char *
GetFuncName(const functionList_t *list, fnvoid address)
{
	const fnlist_entry_t *fn;


	if (list)
	{
		for (fn = list->start; fn < list->end; fn++)
		{
			if (fn->address == address)
			{
				return fn->name;
			}
		}
	}

	return NULL;
}

fnvoid
FindFuncByName(const functionList_t *list, const char *name)
{
	const fnlist_entry_t *fn;

	if (list && name)
	{
		for (fn = list->start; fn < list->end; fn++)
		{
			if (!strcmp(name, fn->name))
			{
				return fn->address;
			}
		}
	}

	return NULL;
}
