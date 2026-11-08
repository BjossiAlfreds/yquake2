
#include "../../header/local.h"
#include "structdefs.h"
#include "../funclists.h"

/*
 * Spawntemp fields for entity spawning
 */
static const field_t stfields[] =
{
	{"lip", STOFS(lip), F_INT},
	{"distance", STOFS(distance), F_INT},
	{"height", STOFS(height), F_INT},
	{"noise", STOFS(noise), F_LSTRING},
	{"pausetime", STOFS(pausetime), F_FLOAT},
	{"item", STOFS(item), F_LSTRING},
	{"gravity", STOFS(gravity), F_LSTRING, },
	{"sky", STOFS(sky), F_LSTRING, },
	{"skyrotate", STOFS(skyrotate), F_FLOAT},
	{"skyaxis", STOFS(skyaxis), F_VECTOR},
	{"minyaw", STOFS(minyaw), F_FLOAT},
	{"maxyaw", STOFS(maxyaw), F_FLOAT},
	{"minpitch", STOFS(minpitch), F_FLOAT},
	{"maxpitch", STOFS(maxpitch), F_FLOAT},
	{"music", STOFS(music), F_LSTRING},
	{"nextmap", STOFS(nextmap), F_LSTRING},
};
const structdef_t sd_spawntemp =
{
	stfields, ARREND(stfields),
	NULL,
	sizeof(spawn_temp_t)
};

/*
 * Entity fields to be saved
 */
static const fplist_entry_t fpentries_ent[] =
{
	{EDOFS(die), &fnlist_die},
	{EDOFS(pain), &fnlist_pain},
	{EDOFS(prethink), &fnlist_prethink},
	{EDOFS(think), &fnlist_think},
	{EDOFS(touch), &fnlist_touch},
	{EDOFS(use), &fnlist_use},
	{EDOFS(blocked), &fnlist_blocked},

	{EDOFS(monsterinfo.sight), &fnlist_mi_sight},
	{EDOFS(monsterinfo.search), &fnlist_mi_search},
	{EDOFS(monsterinfo.stand), &fnlist_mi_stand},
	{EDOFS(monsterinfo.idle), &fnlist_mi_idle},
	{EDOFS(monsterinfo.walk), &fnlist_mi_walk},
	{EDOFS(monsterinfo.run), &fnlist_mi_run},
	{EDOFS(monsterinfo.melee), &fnlist_mi_melee},
	{EDOFS(monsterinfo.attack), &fnlist_mi_attack},
	{EDOFS(monsterinfo.checkattack), &fnlist_mi_checkattack},
	{EDOFS(monsterinfo.dodge), &fnlist_mi_dodge},

	{EDOFS(moveinfo.endfunc), &fnlist_mv_end}
};
static const fptrList_t fplist_ent =
{
	fpentries_ent, ARREND(fpentries_ent)
};

static const field_t entfields[] =
{
	{"classname", EDOFS(classname), F_LSTRING},
	{"model", EDOFS(model), F_LSTRING},
	{"spawnflags", EDOFS(spawnflags), F_INT},
	{"speed", EDOFS(speed), F_FLOAT},
	{"accel", EDOFS(accel), F_FLOAT},
	{"decel", EDOFS(decel), F_FLOAT},
	{"target", EDOFS(target), F_LSTRING},
	{"targetname", EDOFS(targetname), F_LSTRING},
	{"pathtarget", EDOFS(pathtarget), F_LSTRING},
	{"deathtarget", EDOFS(deathtarget), F_LSTRING},
	{"killtarget", EDOFS(killtarget), F_LSTRING},
	{"combattarget", EDOFS(combattarget), F_LSTRING},
	{"message", EDOFS(message), F_LSTRING},
	{"team", EDOFS(team), F_LSTRING},
	{"wait", EDOFS(wait), F_FLOAT},
	{"delay", EDOFS(delay), F_FLOAT},
	{"random", EDOFS(random), F_FLOAT},
	{"move_origin", EDOFS(move_origin), F_VECTOR},
	{"move_angles", EDOFS(move_angles), F_VECTOR},
	{"style", EDOFS(style), F_INT},
	{"count", EDOFS(count), F_INT},
	{"health", EDOFS(health), F_INT},
	{"sounds", EDOFS(sounds), F_INT},
	{"light", 0, F_IGNORE},
	{"dmg", EDOFS(dmg), F_INT},
	{"mass", EDOFS(mass), F_INT},
	{"volume", EDOFS(volume), F_FLOAT},
	{"attenuation", EDOFS(attenuation), F_FLOAT},
	{"map", EDOFS(map), F_LSTRING},
	{"origin", EDOFS(s.origin), F_VECTOR},
	{"angles", EDOFS(s.angles), F_VECTOR},
	{"angle", EDOFS(s.angles), F_ANGLEHACK},
	{"goalentity", EDOFS(goalentity), F_EDICT, FFL_NOSPAWN},
	{"movetarget", EDOFS(movetarget), F_EDICT, FFL_NOSPAWN},
	{"enemy", EDOFS(enemy), F_EDICT, FFL_NOSPAWN},
	{"oldenemy", EDOFS(oldenemy), F_EDICT, FFL_NOSPAWN},
	{"activator", EDOFS(activator), F_EDICT, FFL_NOSPAWN},
	{"groundentity", EDOFS(groundentity), F_EDICT, FFL_NOSPAWN},
	{"teamchain", EDOFS(teamchain), F_EDICT, FFL_NOSPAWN},
	{"teammaster", EDOFS(teammaster), F_EDICT, FFL_NOSPAWN},
	{"owner", EDOFS(owner), F_EDICT, FFL_NOSPAWN},
	{"mynoise", EDOFS(mynoise), F_EDICT, FFL_NOSPAWN},
	{"mynoise2", EDOFS(mynoise2), F_EDICT, FFL_NOSPAWN},
	{"target_ent", EDOFS(target_ent), F_EDICT, FFL_NOSPAWN},
	{"chain", EDOFS(chain), F_EDICT, FFL_NOSPAWN},
	{"prethink", EDOFS(prethink), F_FUNCTION, FFL_NOSPAWN},
	{"think", EDOFS(think), F_FUNCTION, FFL_NOSPAWN},
	{"blocked", EDOFS(blocked), F_FUNCTION, FFL_NOSPAWN},
	{"touch", EDOFS(touch), F_FUNCTION, FFL_NOSPAWN},
	{"use", EDOFS(use), F_FUNCTION, FFL_NOSPAWN},
	{"pain", EDOFS(pain), F_FUNCTION, FFL_NOSPAWN},
	{"die", EDOFS(die), F_FUNCTION, FFL_NOSPAWN},
	{"stand", EDOFS(monsterinfo.stand), F_FUNCTION, FFL_NOSPAWN},
	{"idle", EDOFS(monsterinfo.idle), F_FUNCTION, FFL_NOSPAWN},
	{"search", EDOFS(monsterinfo.search), F_FUNCTION, FFL_NOSPAWN},
	{"walk", EDOFS(monsterinfo.walk), F_FUNCTION, FFL_NOSPAWN},
	{"run", EDOFS(monsterinfo.run), F_FUNCTION, FFL_NOSPAWN},
	{"dodge", EDOFS(monsterinfo.dodge), F_FUNCTION, FFL_NOSPAWN},
	{"attack", EDOFS(monsterinfo.attack), F_FUNCTION, FFL_NOSPAWN},
	{"melee", EDOFS(monsterinfo.melee), F_FUNCTION, FFL_NOSPAWN},
	{"sight", EDOFS(monsterinfo.sight), F_FUNCTION, FFL_NOSPAWN},
	{"checkattack", EDOFS(monsterinfo.checkattack), F_FUNCTION, FFL_NOSPAWN},
	{"currentmove", EDOFS(monsterinfo.currentmove), F_MMOVE, FFL_NOSPAWN},
	{"endfunc", EDOFS(moveinfo.endfunc), F_FUNCTION, FFL_NOSPAWN},
	{"item", EDOFS(item), F_ITEM},
};
const structdef_t sd_ent =
{
	entfields, ARREND(entfields),
	&fplist_ent,
	sizeof(edict_t)
};

/*
 * Level fields to be saved
 */
static const field_t levelfields[] =
{
	{"changemap", LLOFS(changemap), F_LSTRING},
	{"sight_client", LLOFS(sight_client), F_EDICT},
	{"sight_entity", LLOFS(sight_entity), F_EDICT},
	{"sound_entity", LLOFS(sound_entity), F_EDICT},
	{"sound2_entity", LLOFS(sound2_entity), F_EDICT},
};
const structdef_t sd_level =
{
	levelfields, ARREND(levelfields),
	NULL,
	sizeof(level_locals_t)
};

/*
 * Client fields to be saved
 */
static const field_t clientfields[] =
{
	{"pers.weapon", CLOFS(pers.weapon), F_ITEM},
	{"pers.lastweapon", CLOFS(pers.lastweapon), F_ITEM},
	{"newweapon", CLOFS(newweapon), F_ITEM},
	{"resp.coop_respawn.weapon", CLOFS(resp.coop_respawn.weapon), F_ITEM, 0, 3},
	{"resp.coop_respawn.lastweapon", CLOFS(resp.coop_respawn.lastweapon), F_ITEM, 0, 3},
};
const structdef_t sd_client =
{
	clientfields, ARREND(clientfields),
	NULL,
	sizeof(gclient_t)
};

/*
 * Game struct to be saved
 */
const structdef_t sd_game =
{
	NULL, NULL,
	NULL,
	sizeof(game_locals_t)
};
