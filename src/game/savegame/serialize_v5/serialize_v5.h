
#ifndef _SERIALIZE_v5_H
#define _SERIALIZE_V5_H

void ReadGame_V5(FILE *f, short save_ver);
void WriteGame_V5(FILE *f, qboolean autosave);

void ReadLevel_V5(FILE *f);
void WriteLevel_V5(FILE *f);

#endif
