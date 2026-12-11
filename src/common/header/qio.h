
#ifndef _QIO_H
#define _QIO_H

#include <stddef.h>

#define QIO_SEEK_START 0
#define QIO_SEEK_END 1
#define QIO_SEEK_CUR 2

typedef struct
{
	int (*Read)(void *dest, size_t n, void *opq);
	int (*Write)(const void *src, size_t n, void *opq);
	int (*Seek)(long n, int ref, void *opq);
	long (*Tell)(void *opq);
	int (*AtEnd)(void *opq);
	void (*Close)(void *opq);
} qio_api;

typedef struct
{
	const qio_api *cb;
	void *opq;
} qio_t;

int QIO_Read(void *dest, size_t n, qio_t *stream);
int QIO_SoftRead(void *dest, size_t n, size_t max_n, qio_t *stream);
int QIO_Write(const void *src, size_t n, qio_t *stream);
int QIO_Seek(long n, int ref, qio_t *stream);
long QIO_Tell(qio_t *stream);
void QIO_Close(qio_t *stream);

#endif
