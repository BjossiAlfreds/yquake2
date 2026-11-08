
#ifndef _STRUCTDEFS_H
#define _STRUCTDEFS_H

#include "fields.h"

#define STOFS(x) (size_t)&(((spawn_temp_t *)NULL)->x)
extern const structdef_t sd_spawntemp;

#define EDOFS(x) (size_t)&(((edict_t *)NULL)->x)
extern const structdef_t sd_ent;

#define CLOFS(x) (size_t)&(((gclient_t *)NULL)->x)
extern const structdef_t sd_client;

#define LLOFS(x) (size_t)&(((level_locals_t *)NULL)->x)
extern const structdef_t sd_level;

extern const structdef_t sd_game;

#endif
