
#ifndef _SH_FUNCLIST_H
#define _SH_FUNCLIST_H

typedef void (*fnvoid)(void);

typedef struct
{
	const char *name;
	fnvoid address;
} fnlist_entry_t;

typedef struct
{
	const char *name;
	const fnlist_entry_t *start, *end;
} functionList_t;

const char *GetFuncName(const functionList_t *list, fnvoid address);
fnvoid FindFuncByName(const functionList_t *list, const char *name);

#endif
