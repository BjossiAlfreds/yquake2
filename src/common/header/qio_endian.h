
#ifndef _QIO_END_H
#define _QIO_END_H

#include "qio.h"

typedef struct
{
	int (*Read2)(void *dest, qio_t *stream);
	int (*Read4)(void *dest, qio_t *stream);
	int (*Read8)(void *dest, qio_t *stream);
	int (*ReadFloat)(void *dest, qio_t *stream);

	int (*Write2)(const void *src, qio_t *stream);
	int (*Write4)(const void *src, qio_t *stream);
	int (*Write8)(const void *src, qio_t *stream);
	int (*WriteFloat)(const void *src, qio_t *stream);
} qio_endian;

extern const qio_endian qio_le;
extern const qio_endian qio_be;

int QIO_LE_Read2(void *dest, qio_t *stream);
int QIO_LE_Read4(void *dest, qio_t *stream);
int QIO_LE_Read8(void *dest, qio_t *stream);
int QIO_LE_ReadFloat(void *dest, qio_t *stream);

int QIO_LE_Write2(const void *src, qio_t *stream);
int QIO_LE_Write4(const void *src, qio_t *stream);
int QIO_LE_Write8(const void *src, qio_t *stream);
int QIO_LE_WriteFloat(const void *src, qio_t *stream);

int QIO_BE_Read2(void *dest, qio_t *stream);
int QIO_BE_Read4(void *dest, qio_t *stream);
int QIO_BE_Read8(void *dest, qio_t *stream);
int QIO_BE_ReadFloat(void *dest, qio_t *stream);

int QIO_BE_Write2(const void *src, qio_t *stream);
int QIO_BE_Write4(const void *src, qio_t *stream);
int QIO_BE_Write8(const void *src, qio_t *stream);
int QIO_BE_WriteFloat(const void *src, qio_t *stream);

#endif
