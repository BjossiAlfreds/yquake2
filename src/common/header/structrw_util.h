
#ifndef _STRUCTRW_UTIL_H
#define _STRUCTRW_UTIL_H

#include "structrw.h"
#include <stdint.h>

/*
 * Pack uint32 into int32
 */

int32_t PackUIntToInt32(uint32_t i);
uint32_t UnpackIntToUInt32(int32_t i);

/*
 * Ptr default callbacks
 */

int SRW_Ptr_IsBlank(const field_t *self, const void *base);
size_t SRW_Ptr_GetStride(const void *info);

/*
 * String utils
 */

int SRW_ReadString(char **dest, qio_t *stream, srw_mem *mem);
int SRW_ReadStringToBuffer(char *dest, size_t bufsize, int strict, qio_t *stream);
int SRW_WriteString(const char *src, size_t maxlen, int strict, qio_t *stream);
int SRW_SkipString(qio_t *stream);
void SRW_PrintString(const char *s, qioprint_t *stream);

/* strings with length stored as 1 byte */
int SRW_ReadString8(char **dest, qio_t *stream, srw_mem *mem);
int SRW_ReadString8ToBuffer(char *dest, size_t bufsize, int strict, qio_t *stream);
int SRW_WriteString8(const char *src, size_t maxlen, int strict, qio_t *stream);
int SRW_SkipString8(qio_t *stream);

#endif
