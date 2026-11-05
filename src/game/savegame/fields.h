
#ifndef _FIELDS_H
#define _FIELDS_H

#include "../header/local.h"
#include "../../common/header/funclist.h"

/* fields are needed for spawning from the entity
   string and saving / loading games */
#define FFL_NOSPAWN 1

typedef enum
{
	F_INT,
	F_FLOAT,
	F_LSTRING, /* string on disk, pointer in memory, TAG_LEVEL */
	F_VECTOR,
	F_ANGLEHACK,
	F_EDICT, /* index on disk, pointer in memory */
	F_ITEM, /* index on disk, pointer in memory */
	F_FUNCTION,
	F_MMOVE,
	F_IGNORE
} fieldtype_t;

typedef struct
{
	const char *name;
	size_t ofs;
	fieldtype_t type;
	int flags;
	short save_ver;
} field_t;

/*
 * Maps field offsets to function lists
 * Used for getting the correct function list
 * for the given function pointer field
 */
typedef struct
{
	size_t ofs;
	const functionList_t *fnlist;
} fplist_entry_t;

typedef struct
{
	const fplist_entry_t *start;
	const fplist_entry_t *end;
} fptrList_t;

const functionList_t *GetFunctionList(size_t field_ofs, const fptrList_t *fpl);

typedef struct
{
	const field_t *fields_start;
	const field_t *fields_end;

	const fptrList_t *fplist;

	size_t size;
} structdef_t;

void sg_fread(void *dest, size_t n, FILE *f);
void sg_fwrite(const void *src, size_t n, FILE *f);

void ReadStruct(FILE *f, void *base, const structdef_t *sd, short save_ver);
void WriteStruct(FILE *f, const void *base, void *temp, const structdef_t *sd);

const field_t *FindSpawnfield(const structdef_t *sd, const char *key);

#endif
