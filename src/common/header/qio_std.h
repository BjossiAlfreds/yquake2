
#ifndef _QIO_STD_H
#define _QIO_STD_H

#include "qio.h"
#include <stdio.h>

int QIO_OpenFile(qio_t *stream, const char *path, const char *mode);
qio_t QIO_FromFile(FILE *f);

#endif
