
#ifndef _SERIALIZE_V6_H
#define _SERIALIZE_V6_H

int ReadGame_V6(FILE *f);
int WriteGame_V6(FILE *f, qboolean autosave);

int ReadLevel_V6(FILE *f);
int WriteLevel_V6(FILE *f);

#endif
