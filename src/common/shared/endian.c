
#include "../header/endian.h"
#include <stdint.h>
#include <string.h>

#ifdef __BYTE_ORDER__
	#ifdef __ORDER_LITTLE_ENDIAN__
		static int end_system = END_LITTLE;
	#elif defined(__ORDER_BIG_ENDIAN__)
		static int end_system = END_BIG;
	#else
		static int end_system = END_UNKNOWN;
	#endif
#else
	static int end_system = END_DETECT;
#endif

void
END_DetectSystem(void)
{
	uint8_t b[4] = {0x12, 0x34, 0x56, 0x78};
	uint32_t i;

	memcpy(&i, b, 4);

	if (i == 0x12345678)
	{
		end_system = END_BIG;
	}
	else if (i == 0x78563412)
	{
		end_system = END_LITTLE;
	}
	else
	{
		end_system = END_UNKNOWN;
	}
}

int
END_System(void)
{
	return end_system;
}

const char *
END_SystemAsString(void)
{
	switch (end_system)
	{
		case END_DETECT:
			return "not detected";
		case END_BIG:
			return "big";
		case END_LITTLE:
			return "little";
		case END_UNKNOWN:
			return "unknown";
	}

	return "(invalid)";
}

/*
 * Little endian to/from system endian
 */

void
END_LtoS2(void *data)
{
	uint16_t i;
	uint8_t b[2];

	memcpy(b, data, 2);
	i = ((uint32_t)b[0]) | ((uint32_t)b[1] << 8);
	memcpy(data, &i, 2);
}

void
END_LtoS4(void *data)
{
	uint32_t i;
	uint8_t b[4];

	memcpy(b, data, 4);
	i = ((uint32_t)b[0]) | ((uint32_t)b[1] << 8) |
		((uint32_t)b[2] << 16) | ((uint32_t)b[3] << 24);
	memcpy (data, &i, 4);
}

void
END_LtoS8(void *data)
{
	uint64_t i;
	uint8_t b[8];

	memcpy(b, data, 8);
	i = ((uint64_t)b[0]) | ((uint64_t)b[1] << 8) |
		((uint64_t)b[2] << 16) | ((uint64_t)b[3] << 24) |
		((uint64_t)b[4] << 32) | ((uint64_t)b[5] << 40) |
		((uint64_t)b[6] << 48) | ((uint64_t)b[7] << 56);
	memcpy (data, &i, 8);
}

void
END_StoL2(void *data)
{
	uint16_t i;
	uint8_t b[2];

	memcpy(&i, data, 2);

	b[0] = i & 0xFF;
	b[1] = (i >> 8) & 0xFF;

	memcpy(data, b, 2);
}

void
END_StoL4(void *data)
{
	uint32_t i;
	uint8_t b[4];

	memcpy(&i, data, 4);

	b[0] = i & 0xFF;
	b[1] = (i >> 8) & 0xFF;
	b[2] = (i >> 16) & 0xFF;
	b[3] = (i >> 24) & 0xFF;

	memcpy(data, b, 4);
}

void
END_StoL8(void *data)
{
	uint64_t i;
	uint8_t b[8];

	memcpy(&i, data, 8);

	b[0] = i & 0xFF;
	b[1] = (i >> 8) & 0xFF;
	b[2] = (i >> 16) & 0xFF;
	b[3] = (i >> 24) & 0xFF;
	b[4] = (i >> 32) & 0xFF;
	b[5] = (i >> 40) & 0xFF;
	b[6] = (i >> 48) & 0xFF;
	b[7] = (i >> 56) & 0xFF;

	memcpy(data, b, 8);
}

/*
 * Big endian to/from system endian
 */

void
END_BtoS2(void *data)
{
	uint16_t i;
	uint8_t b[2];

	memcpy(b, data, 2);
	i = ((uint32_t)b[0] << 8) | ((uint32_t)b[1]);
	memcpy(data, &i, 2);
}

void
END_BtoS4(void *data)
{
	uint32_t i;
	uint8_t b[4];

	memcpy(b, data, 4);
	i = ((uint32_t)b[0] << 24) | ((uint32_t)b[1] << 16) |
		((uint32_t)b[2] << 8) | ((uint32_t)b[3]);
	memcpy (data, &i, 4);
}

void
END_BtoS8(void *data)
{
	uint64_t i;
	uint8_t b[8];

	memcpy(b, data, 8);
	i = ((uint64_t)b[0] << 56) | ((uint64_t)b[1] << 48) |
		((uint64_t)b[2] << 40) | ((uint64_t)b[3] << 32) |
		((uint64_t)b[4] << 24) | ((uint64_t)b[5] << 16) |
		((uint64_t)b[6] << 8) | ((uint64_t)b[7]);
	memcpy (data, &i, 8);
}

void
END_StoB2(void *data)
{
	uint16_t i;
	uint8_t b[2];

	memcpy(&i, data, 2);

	b[0] = (i >> 8) & 0xFF;
	b[1] = i & 0xFF;

	memcpy(data, b, 2);
}

void
END_StoB4(void *data)
{
	uint32_t i;
	uint8_t b[4];

	memcpy(&i, data, 4);

	b[0] = (i >> 24) & 0xFF;
	b[1] = (i >> 16) & 0xFF;
	b[2] = (i >> 8) & 0xFF;
	b[3] = i & 0xFF;

	memcpy(data, b, 4);
}

void
END_StoB8(void *data)
{
	uint64_t i;
	uint8_t b[8];

	memcpy(&i, data, 8);

	b[0] = (i >> 56) & 0xFF;
	b[1] = (i >> 48) & 0xFF;
	b[2] = (i >> 40) & 0xFF;
	b[3] = (i >> 32) & 0xFF;
	b[4] = (i >> 24) & 0xFF;
	b[5] = (i >> 16) & 0xFF;
	b[6] = (i >> 8) & 0xFF;
	b[7] = i & 0xFF;

	memcpy(data, b, 8);
}

/*
 * Float to/from system
 */

#if !defined(__SIZEOF_FLOAT__) || (__SIZEOF_FLOAT__ != 4 && __SIZEOF_FLOAT__ != 8)
static void
END_SwapN(void *data, unsigned int n, int trg_end)
{
	unsigned int i;
	uint8_t *b;

	if (end_system == trg_end ||
		(end_system != END_LITTLE && end_system != END_BIG))
	{
		return;
	}

	b = data;

	for (i = 0; i < (n / 2); i++)
	{
		uint8_t t = b[i];
		b[i] = b[n - i - 1];
		b[n - i - 1] = t;
	}
}

void
END_LtoSF(void *data)
{
	if (sizeof(float) == 4)
	{
		END_LtoS4(data);
	}
	else if (sizeof(float) == 8)
	{
		END_LtoS8(data);
	}
	else
	{
		END_SwapN(data, sizeof(float), END_LITTLE);
	}
}

void
END_BtoSF(void *data)
{
	if (sizeof(float) == 4)
	{
		END_BtoS4(data);
	}
	else if (sizeof(float) == 8)
	{
		END_BtoS8(data);
	}
	else
	{
		END_SwapN(data, sizeof(float), END_BIG);
	}
}

void
END_StoLF(void *data)
{
	if (sizeof(float) == 4)
	{
		END_StoL4(data);
	}
	else if (sizeof(float) == 8)
	{
		END_StoL8(data);
	}
	else
	{
		END_SwapN(data, sizeof(float), END_LITTLE);
	}
}

void
END_StoBF(void *data)
{
	if (sizeof(float) == 4)
	{
		END_StoB4(data);
	}
	else if (sizeof(float) == 8)
	{
		END_StoB8(data);
	}
	else
	{
		END_SwapN(data, sizeof(float), END_BIG);
	}
}
#endif
