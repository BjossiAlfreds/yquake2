
#ifndef _ENDIAN_H
#define _ENDIAN_H

#define END_DETECT 0
#define END_BIG 1
#define END_LITTLE 2
#define END_UNKNOWN 3

void END_DetectSystem(void);
int END_System(void);
const char *END_SystemAsString(void);

/*
 * Little endian to system endian
 */

void END_LtoS2(void *data);
void END_LtoS4(void *data);
void END_LtoS8(void *data);

/*
 * System endian to little endian
 */

void END_StoL2(void *data);
void END_StoL4(void *data);
void END_StoL8(void *data);

/*
 * Big endian to system endian
 */

void END_BtoS2(void *data);
void END_BtoS4(void *data);
void END_BtoS8(void *data);

/*
 * System endian to big endian
 */

void END_StoB2(void *data);
void END_StoB4(void *data);
void END_StoB8(void *data);

/*
 * Float to/from system
 */

#ifdef __SIZEOF_FLOAT__
	#if __SIZEOF_FLOAT__ == 4
		#define END_StoLF(data) END_StoL4(data)
		#define END_StoBF(data) END_StoB4(data)
		#define END_LtoSF(data) END_LtoS4(data)
		#define END_BtoSF(data) END_BtoS4(data)
	#elif __SIZEOF_FLOAT__ == 8
		#define END_StoLF(data) END_StoL8(data)
		#define END_StoBF(data) END_StoB8(data)
		#define END_LtoSF(data) END_LtoS8(data)
		#define END_BtoSF(data) END_BtoS8(data)
	#else
		void END_StoLF(void *data);
		void END_StoBF(void *data);
		void END_LtoSF(void *data);
		void END_BtoSF(void *data);
	#endif
#else
	void END_StoLF(void *data);
	void END_StoBF(void *data);
	void END_LtoSF(void *data);
	void END_BtoSF(void *data);
#endif

#endif
