
#ifndef _STRUCTRW_TYPES_H
#define _STRUCTRW_TYPES_H

#include "structrw.h"

typedef struct
{
	size_t maxlen;
} istring_info_t;

typedef uint32_t alen_t;

typedef struct
{
	alen_t len;
	const fieldmd_t *md;
	unsigned int npline;
} iarray_info_t;

/*
 * Base field types
 */

extern const fieldtype_t ft_uint8;
extern const fieldmd_t fmd_uint8;

extern const fieldtype_t ft_short_as16;
extern const fieldmd_t fmd_short_as16;

extern const fieldtype_t ft_int_as32;
extern const fieldmd_t fmd_int_as32;

extern const fieldtype_t ft_float;
extern const fieldmd_t fmd_float;

extern const fieldtype_t ft_string;
extern const fieldmd_t fmd_string;

extern const fieldtype_t ft_string8;
extern const fieldmd_t fmd_string8;

extern const fieldtype_t ft_istring;

extern const fieldtype_t ft_iarray;

extern const fieldtype_t ft_struct;

extern const fieldtype_t ft_funcptr;

#endif
