
#include "../../../common/header/structrw.h"
#include "../../../common/header/structrw_types.h"
#include "../../../common/header/shared_fieldtypes.h"
#include "../../../common/header/shared_structdefs.h"
#include "g_fieldtypes.h"
#include "g_structdefs.h"
#include "../../header/local.h"
#include "../funclists.h"

static const istring_info_t max_qpath_info = {MAX_QPATH};
static const fieldmd_t fmd_istring_mq = {&ft_istring, &max_qpath_info};

/*
 * client_persistant
 */
#define CLPOFS(x) offsetof(client_persistant_t, x)

static const istring_info_t userinfo_info = {MAX_INFO_STRING};
static const fieldmd_t fmd_userinfo = {&ft_istring, &userinfo_info};

static const istring_info_t netname_info = {16};
static const fieldmd_t fmd_netname = {&ft_istring, &netname_info};

static const iarray_info_t inventory_info = {MAX_ITEMS, &fmd_int_as32, 8};
static const fieldmd_t fmd_inventory = {&ft_iarray, &inventory_info};

static const field_t fl_client_persistant[] =
{
	{"userinfo", CLPOFS(userinfo), &fmd_userinfo, 0, 1},
	{"netname", CLPOFS(netname), &fmd_netname, 0, 2},
	{"hand", CLPOFS(hand), &fmd_int_as32, 0, 3},

	{"connected", CLPOFS(connected), &fmd_qboolean, 0, 4},

	{"health", CLPOFS(health), &fmd_int_as32, 0, 5},
	{"max_health", CLPOFS(max_health), &fmd_int_as32, 0, 6},
	{"savedFlags", CLPOFS(savedFlags), &fmd_int_as32, 0, 7},

	{"selected_item", CLPOFS(selected_item), &fmd_int_as32, 0, 8},
	{"inventory", CLPOFS(inventory), &fmd_inventory, 0, 9},

	{"max_bullets", CLPOFS(max_bullets), &fmd_int_as32, 0, 10},
	{"max_shells", CLPOFS(max_shells), &fmd_int_as32, 0, 11},
	{"max_rockets", CLPOFS(max_rockets), &fmd_int_as32, 0, 12},
	{"max_grenades", CLPOFS(max_grenades), &fmd_int_as32, 0, 13},
	{"max_cells", CLPOFS(max_cells), &fmd_int_as32, 0, 14},
	{"max_slugs", CLPOFS(max_slugs), &fmd_int_as32, 0, 15},

	{"weapon", CLPOFS(weapon), &fmd_gitem, 0, 16},
	{"lastweapon", CLPOFS(lastweapon), &fmd_gitem, 0, 17},

	{"power_cubes", CLPOFS(power_cubes), &fmd_int_as32, 0, 18},
	{"score", CLPOFS(score), &fmd_int_as32, 0, 19},

	{"game_helpchanged", CLPOFS(game_helpchanged), &fmd_int_as32, 0, 20},
	{"helpchanged", CLPOFS(helpchanged), &fmd_int_as32, 0, 21},

	{"spectator", CLPOFS(spectator), &fmd_qboolean, 0, 22}
};
const structdef_t sd_client_persistant =
{
	"client_persistant",
	fl_client_persistant, ARREND(fl_client_persistant),
	sizeof(client_persistant_t)
};
const fieldmd_t fmd_client_persistant = {&ft_struct, &sd_client_persistant};

/*
 * client_respawn
 */
#define CLROFS(x) offsetof(client_respawn_t, x)

static const field_t fl_client_respawn[] =
{
	{"coop_respawn", CLROFS(coop_respawn), &fmd_client_persistant, 0, 1},

	{"enterframe", CLROFS(enterframe), &fmd_int_as32, FFL_NOSAVE, 2},
	{"score", CLROFS(score), &fmd_int_as32, 0, 3},
	{"cmd_angles", CLROFS(cmd_angles), &fmd_vec3, FFL_NOSAVE, 4},

	{"spectator", CLROFS(spectator), &fmd_qboolean, 0, 5}
};
const structdef_t sd_client_respawn =
{
	"client_respawn",
	fl_client_respawn, ARREND(fl_client_respawn),
	sizeof(client_respawn_t)
};
const fieldmd_t fmd_client_respawn = {&ft_struct, &sd_client_respawn};

/*
 * gclient
 */
#define GCLOFS(x) offsetof(gclient_t, x)

static const iarray_info_t floodwhen_info = {10, &fmd_float, 2};
static const fieldmd_t fmd_floodwhen = {&ft_iarray, &floodwhen_info};

static const field_t fl_gclient[] =
{
	/* known to server */
	{"ps", GCLOFS(ps), &fmd_player_state, 0, 1},
	{"ping", GCLOFS(ping), &fmd_int_as32, FFL_NOSAVE, 2},

	/* private to game */
	{"pers", GCLOFS(pers), &fmd_client_persistant, 0, 3},
	{"resp", GCLOFS(resp), &fmd_client_respawn, 0, 4},

	{"old_pmove", GCLOFS(old_pmove), &fmd_pmove_state, FFL_NOSAVE, 5},

	{"showscores", GCLOFS(showscores), &fmd_qboolean, 0, 6},
	{"showinventory", GCLOFS(showinventory), &fmd_qboolean, 0, 7},
	{"showhelp", GCLOFS(showhelp), &fmd_qboolean, 0, 8},
	{"showhelpicon", GCLOFS(showhelpicon), &fmd_qboolean, 0, 9},

	{"ammo_index", GCLOFS(ammo_index), &fmd_int_as32, 0, 10},

	{"buttons", GCLOFS(buttons), &fmd_int_as32, FFL_NOSAVE, 11},
	{"oldbuttons", GCLOFS(oldbuttons), &fmd_int_as32, FFL_NOSAVE, 12},
	{"latched_buttons", GCLOFS(latched_buttons), &fmd_int_as32, FFL_NOSAVE, 13},

	{"weapon_thunk", GCLOFS(weapon_thunk), &fmd_qboolean, 0, 14},

	{"newweapon", GCLOFS(newweapon), &fmd_gitem, 0, 15},

	{"damage_armor", GCLOFS(damage_armor), &fmd_int_as32, 0, 16},
	{"damage_parmor", GCLOFS(damage_parmor), &fmd_int_as32, 0, 17},
	{"damage_blood", GCLOFS(damage_blood), &fmd_int_as32, 0, 18},
	{"damage_knockback", GCLOFS(damage_knockback), &fmd_int_as32, 0, 19},
	{"damage_from", GCLOFS(damage_from), &fmd_vec3, 0, 20},

	{"killer_yaw", GCLOFS(killer_yaw), &fmd_float, 0, 21},

	{"weaponstate", GCLOFS(weaponstate), &fmd_int_as32, 0, 22},
	{"kick_angles", GCLOFS(kick_angles), &fmd_vec3, 0, 23},
	{"kick_origin", GCLOFS(kick_origin), &fmd_vec3, 0, 24},
	{"v_dmg_roll", GCLOFS(v_dmg_roll), &fmd_float, 0, 25},
	{"v_dmg_pitch", GCLOFS(v_dmg_pitch), &fmd_float, 0, 26},
	{"v_dmg_time", GCLOFS(v_dmg_time), &fmd_float, 0, 27},
	{"fall_time", GCLOFS(fall_time), &fmd_float, 0, 28},
	{"fall_value", GCLOFS(fall_value), &fmd_float, 0, 29},
	{"damage_alpha", GCLOFS(damage_alpha), &fmd_float, 0, 30},
	{"bonus_alpha", GCLOFS(bonus_alpha), &fmd_float, 0, 31},
	{"damage_blend", GCLOFS(damage_blend), &fmd_vec3, 0, 32},
	{"v_angle", GCLOFS(v_angle), &fmd_vec3, 0, 33},
	{"bobtime", GCLOFS(bobtime), &fmd_float, 0, 34},
	{"oldviewangles", GCLOFS(oldviewangles), &fmd_vec3, 0, 35},
	{"oldvelocity", GCLOFS(oldvelocity), &fmd_vec3, 0, 36},

	{"next_drown_time", GCLOFS(next_drown_time), &fmd_float, 0, 37},
	{"old_waterlevel", GCLOFS(old_waterlevel), &fmd_int_as32, 0, 38},
	{"breather_sound", GCLOFS(breather_sound), &fmd_int_as32, 0, 39},

	{"machinegun_shots", GCLOFS(machinegun_shots), &fmd_int_as32, 0, 40},

	{"anim_end", GCLOFS(anim_end), &fmd_int_as32, 0, 41},
	{"anim_priority", GCLOFS(anim_priority), &fmd_int_as32, 0, 42},
	{"anim_duck", GCLOFS(anim_duck), &fmd_qboolean, 0, 43},
	{"anim_run", GCLOFS(anim_run), &fmd_qboolean, 0, 44},

	{"quad_framenum", GCLOFS(quad_framenum), &fmd_float, 0, 45},
	{"invincible_framenum", GCLOFS(invincible_framenum), &fmd_float, 0, 46},
	{"breather_framenum", GCLOFS(breather_framenum), &fmd_float, 0, 47},
	{"enviro_framenum", GCLOFS(enviro_framenum), &fmd_float, 0, 48},

	{"grenade_blew_up", GCLOFS(grenade_blew_up), &fmd_qboolean, 0, 49},
	{"grenade_time", GCLOFS(grenade_time), &fmd_float, 0, 50},
	{"silencer_shots", GCLOFS(silencer_shots), &fmd_int_as32, 0, 51},
	{"weapon_sound", GCLOFS(weapon_sound), &fmd_int_as32, 0, 52},

	{"pickup_msg_time", GCLOFS(pickup_msg_time), &fmd_float, 0, 53},

	{"flood_locktill", GCLOFS(flood_locktill), &fmd_float, FFL_NOSAVE, 54},
	{"flood_when", GCLOFS(flood_when), &fmd_floodwhen, FFL_NOSAVE, 55},
	{"flood_whenhead", GCLOFS(flood_whenhead), &fmd_int_as32, FFL_NOSAVE, 56},

	{"respawn_time", GCLOFS(respawn_time), &fmd_float, FFL_NOSAVE, 57},

	{"chase_target", GCLOFS(chase_target), &fmd_edict, 0, 58},
	{"update_chase", GCLOFS(update_chase), &fmd_qboolean, 0, 59}
};
const structdef_t sd_gclient =
{
	"gclient",
	fl_gclient, ARREND(fl_gclient),
	sizeof(gclient_t)
};

/*
 * game_locals_t
 */
#define GLOFS(x) offsetof(game_locals_t, x)

static const istring_info_t hm1_info = {512};
static const fieldmd_t fmd_hm1 = {&ft_istring, &hm1_info};

static const istring_info_t hm2_info = {512};
static const fieldmd_t fmd_hm2 = {&ft_istring, &hm2_info};

static const istring_info_t spawnpoint_info = {512};
static const fieldmd_t fmd_spawnpoint = {&ft_istring, &spawnpoint_info};

static const field_t fl_game_locals[] =
{
	{"helpmessage1", GLOFS(helpmessage1), &fmd_hm1, 0, 1},
	{"helpmessage2", GLOFS(helpmessage2), &fmd_hm2, 0, 2},
	{"helpchanged", GLOFS(helpchanged), &fmd_int_as32, 0, 3},

	{"spawnpoint", GLOFS(spawnpoint), &fmd_spawnpoint, FFL_NOSAVE, 4},

	{"maxclients", GLOFS(maxclients), &fmd_int_as32, FFL_NOSAVE, 5},
	{"maxentities", GLOFS(maxentities), &fmd_int_as32, FFL_NOSAVE, 6},

	{"serverflags", GLOFS(serverflags), &fmd_int_as32, 0, 7},
	{"num_items", GLOFS(num_items), &fmd_int_as32, FFL_NOSAVE, 8},
	{"autosaved", GLOFS(autosaved), &fmd_qboolean, 0, 9}
};
const structdef_t sd_game_locals =
{
	"game_locals",
	fl_game_locals, ARREND(fl_game_locals),
	sizeof(game_locals_t)
};

/*
 * level_locals_t
 */
#undef LLOFS
#define LLOFS(x) offsetof(level_locals_t, x)

static const field_t fl_level_locals[] =
{
	{"framenum", LLOFS(framenum), &fmd_int_as32, 0, 1},
	{"time", LLOFS(time), &fmd_float, FFL_NOSAVE, 2},

	{"level_name", LLOFS(level_name), &fmd_istring_mq, 0, 3},
	{"mapname", LLOFS(mapname), &fmd_istring_mq, 0, 4},
	{"nextmap", LLOFS(nextmap), &fmd_istring_mq, 0, 5},

	/* intermission state */
	{"intermissiontime", LLOFS(intermissiontime), &fmd_float, 0, 6},
	{"changemap", LLOFS(changemap), &fmd_string, 0, 7},
	{"exitintermission", LLOFS(exitintermission), &fmd_int_as32, 0, 8},
	{"intermission_origin", LLOFS(intermission_origin), &fmd_vec3, 0, 9},
	{"intermission_angle", LLOFS(intermission_angle), &fmd_vec3, 0, 10},

	{"sight_client", LLOFS(sight_client), &fmd_edict, FFL_NOSAVE, 11},
	{"sight_entity", LLOFS(sight_entity), &fmd_edict, 0, 12},
	{"sight_entity_framenum", LLOFS(sight_entity_framenum), &fmd_int_as32, 0, 13},
	{"sound_entity", LLOFS(sound_entity), &fmd_edict, 0, 14},
	{"sound_entity_framenum", LLOFS(sound_entity_framenum), &fmd_int_as32, 0, 15},
	{"sound2_entity", LLOFS(sound2_entity), &fmd_edict, 0, 16},
	{"sound2_entity_framenum", LLOFS(sound2_entity_framenum), &fmd_int_as32, 0, 17},

	{"pic_health", LLOFS(pic_health), &fmd_int_as32, FFL_NOSAVE, 18},

	{"total_secrets", LLOFS(total_secrets), &fmd_int_as32, 0, 19},
	{"found_secrets", LLOFS(found_secrets), &fmd_int_as32, 0, 20},

	{"total_goals", LLOFS(total_goals), &fmd_int_as32, 0, 21},
	{"found_goals", LLOFS(found_goals), &fmd_int_as32, 0, 22},

	{"total_monsters", LLOFS(total_monsters), &fmd_int_as32, 0, 23},
	{"killed_monsters", LLOFS(killed_monsters), &fmd_int_as32, 0, 24},

	{"current_entity", LLOFS(current_entity), &fmd_edict, FFL_NOSAVE, 25},
	{"body_que", LLOFS(body_que), &fmd_int_as32, 0, 26},

	{"power_cubes", LLOFS(power_cubes), &fmd_int_as32, 0, 27}
};
const structdef_t sd_level_locals =
{
	"level_locals",
	fl_level_locals, ARREND(fl_level_locals),
	sizeof(level_locals_t)
};

/*
 * monsterinfo
 */
#define MIOFS(x) offsetof(monsterinfo_t, x)

static const fieldmd_t fmd_mi_stand = {&ft_funcptr, &fnlist_mi_stand};
static const fieldmd_t fmd_mi_idle = {&ft_funcptr, &fnlist_mi_idle};
static const fieldmd_t fmd_mi_search = {&ft_funcptr, &fnlist_mi_search};
static const fieldmd_t fmd_mi_walk = {&ft_funcptr, &fnlist_mi_walk};
static const fieldmd_t fmd_mi_run = {&ft_funcptr, &fnlist_mi_run};
static const fieldmd_t fmd_mi_dodge = {&ft_funcptr, &fnlist_mi_dodge};
static const fieldmd_t fmd_mi_attack = {&ft_funcptr, &fnlist_mi_attack};
static const fieldmd_t fmd_mi_melee = {&ft_funcptr, &fnlist_mi_melee};
static const fieldmd_t fmd_mi_sight = {&ft_funcptr, &fnlist_mi_sight};
static const fieldmd_t fmd_mi_checkattack = {&ft_funcptr, &fnlist_mi_checkattack};

static const field_t fl_monsterinfo[] =
{
	{"currentmove", MIOFS(currentmove), &fmd_mmoveptr, 0, 1},
	{"aiflags", MIOFS(aiflags), &fmd_int_as32, 0, 2},
	{"nextframe", MIOFS(nextframe), &fmd_int_as32, 0, 3},
	{"scale", MIOFS(scale), &fmd_float, 0, 4},

	{"stand", MIOFS(stand), &fmd_mi_stand, 0, 5},
	{"idle", MIOFS(idle), &fmd_mi_idle, 0, 6},
	{"search", MIOFS(search), &fmd_mi_search, 0, 7},
	{"walk", MIOFS(walk), &fmd_mi_walk, 0, 8},
	{"run", MIOFS(run), &fmd_mi_run, 0, 9},
	{"dodge", MIOFS(dodge), &fmd_mi_dodge, 0, 10},
	{"attack", MIOFS(attack), &fmd_mi_attack, 0, 11},
	{"melee", MIOFS(melee), &fmd_mi_melee, 0, 12},
	{"sight", MIOFS(sight), &fmd_mi_sight, 0, 13},
	{"checkattack", MIOFS(checkattack), &fmd_mi_checkattack, 0, 14},

	{"pausetime", MIOFS(pausetime), &fmd_float, 0, 15},
	{"attack_finished", MIOFS(attack_finished), &fmd_float, 0, 16},

	{"saved_goal", MIOFS(saved_goal), &fmd_vec3, 0, 17},
	{"search_time", MIOFS(search_time), &fmd_float, 0, 18},
	{"trail_time", MIOFS(trail_time), &fmd_float, 0, 19},
	{"last_sighting", MIOFS(last_sighting), &fmd_vec3, 0, 20},
	{"attack_state", MIOFS(attack_state), &fmd_int_as32, 0, 21},
	{"lefty", MIOFS(lefty), &fmd_int_as32, 0, 22},
	{"idle_time", MIOFS(idle_time), &fmd_float, 0, 23},
	{"linkcount", MIOFS(linkcount), &fmd_int_as32, FFL_NOSAVE, 24},

	{"power_armor_type", MIOFS(power_armor_type), &fmd_int_as32, 0, 25},
	{"power_armor_power", MIOFS(power_armor_power), &fmd_int_as32, 0, 26}
};
const structdef_t sd_monsterinfo =
{
	"monsterinfo",
	fl_monsterinfo, ARREND(fl_monsterinfo),
	sizeof(monsterinfo_t)
};
const fieldmd_t fmd_monsterinfo = {&ft_struct, &sd_monsterinfo};

/*
 * moveinfo
 */
#define MVOFS(x) offsetof(moveinfo_t, x)

static const fieldmd_t fmd_endfunc = {&ft_funcptr, &fnlist_mv_end};

static const field_t fl_moveinfo[] =
{
	{"start_origin", MVOFS(start_origin), &fmd_vec3, 0, 1},
	{"start_angles", MVOFS(start_angles), &fmd_vec3, 0, 2},
	{"end_origin", MVOFS(end_origin), &fmd_vec3, 0, 3},
	{"end_angles", MVOFS(end_angles), &fmd_vec3, 0, 4},

	{"sound_start", MVOFS(sound_start), &fmd_int_as32, 0, 5},
	{"sound_middle", MVOFS(sound_middle), &fmd_int_as32, 0, 6},
	{"sound_end", MVOFS(sound_end), &fmd_int_as32, 0, 7},

	{"accel", MVOFS(accel), &fmd_float, 0, 8},
	{"speed", MVOFS(speed), &fmd_float, 0, 9},
	{"decel", MVOFS(decel), &fmd_float, 0, 10},
	{"distance", MVOFS(distance), &fmd_float, 0, 11},

	{"wait", MVOFS(wait), &fmd_float, 0, 12},

	{"state", MVOFS(state), &fmd_int_as32, 0, 13},
	{"dir", MVOFS(dir), &fmd_vec3, 0, 14},
	{"current_speed", MVOFS(current_speed), &fmd_float, 0, 15},
	{"move_speed", MVOFS(move_speed), &fmd_float, 0, 16},
	{"next_speed", MVOFS(next_speed), &fmd_float, 0, 17},
	{"remaining_distance", MVOFS(remaining_distance), &fmd_float, 0, 18},
	{"decel_distance", MVOFS(decel_distance), &fmd_float, 0, 19},
	{"endfunc", MVOFS(endfunc), &fmd_endfunc, 0, 20}
};
const structdef_t sd_moveinfo =
{
	"moveinfo",
	fl_moveinfo, ARREND(fl_moveinfo),
	sizeof(moveinfo_t)
};
const fieldmd_t fmd_moveinfo = {&ft_struct, &sd_moveinfo};

/*
 * edict
 */
#define EDOFS(x) offsetof(edict_t, x)

static const iarray_info_t clusternums_info = {MAX_ENT_CLUSTERS, &fmd_int_as32, 4};
const fieldmd_t fmd_clusternums = {&ft_iarray, &clusternums_info};

static const fieldmd_t fmd_prethink = {&ft_funcptr, &fnlist_prethink};
static const fieldmd_t fmd_think = {&ft_funcptr, &fnlist_think};
static const fieldmd_t fmd_blocked = {&ft_funcptr, &fnlist_blocked};
static const fieldmd_t fmd_touch = {&ft_funcptr, &fnlist_touch};
static const fieldmd_t fmd_use = {&ft_funcptr, &fnlist_use};
static const fieldmd_t fmd_pain = {&ft_funcptr, &fnlist_pain};
static const fieldmd_t fmd_die = {&ft_funcptr, &fnlist_die};

static const field_t fl_edict[] =
{
	/* needed for backwards compatibility with legacy entity string fields */
	{"origin", EDOFS(s.origin), &fmd_vec3, FFL_NOSAVE | FFL_FROMSTR | FFL_NOPRINT, 0},
	{"angles", EDOFS(s.angles), &fmd_vec3, FFL_NOSAVE | FFL_FROMSTR | FFL_NOPRINT, 0},
	{"angle", EDOFS(s.angles[YAW]), &fmd_float, FFL_NOSAVE | FFL_FROMSTR, 0},

	{"s", EDOFS(s), &fmd_entity_state, 0, 1},
	{"inuse", EDOFS(inuse), &fmd_qboolean, FFL_NOSAVE, 2},
	{"linkcount", EDOFS(linkcount), &fmd_int_as32, 0, 3},

	{"num_clusters", EDOFS(num_clusters), &fmd_int_as32, FFL_NOSAVE, 4},
	{"clusternums", EDOFS(clusternums), &fmd_clusternums, FFL_NOSAVE, 5},
	{"headnode", EDOFS(headnode), &fmd_int_as32, FFL_NOSAVE, 6},
	{"areanum", EDOFS(areanum), &fmd_int_as32, FFL_NOSAVE, 7},
	{"areanum2", EDOFS(areanum2), &fmd_int_as32, FFL_NOSAVE, 8},

	{"svflags", EDOFS(svflags), &fmd_int_as32, 0, 9},
	{"mins", EDOFS(mins), &fmd_vec3, 0, 10},
	{"maxs", EDOFS(maxs), &fmd_vec3, 0, 11},
	{"absmin", EDOFS(absmin), &fmd_vec3, FFL_NOSAVE, 12},
	{"absmax", EDOFS(absmax), &fmd_vec3, FFL_NOSAVE, 13},
	{"size", EDOFS(size), &fmd_vec3, FFL_NOSAVE, 14},
	{"solid", EDOFS(solid), &fmd_int_as32, 0, 15},
	{"clipmask", EDOFS(clipmask), &fmd_int_as32, 0, 16},
	{"owner", EDOFS(owner), &fmd_edict, 0, 17},

	/* DO NOT MODIFY ANYTHING ABOVE THIS, THE SERVER */
	/* EXPECTS THE FIELDS IN THAT ORDER! */

	{"movetype", EDOFS(movetype), &fmd_int_as32, 0, 18},
	{"flags", EDOFS(flags), &fmd_int_as32, 0, 19},

	{"model", EDOFS(model), &fmd_string8, FFL_FROMSTR, 20},
	{"freetime", EDOFS(freetime), &fmd_float, FFL_NOSAVE, 21},

	{"message", EDOFS(message), &fmd_string, FFL_FROMSTR, 22},
	{"classname", EDOFS(classname), &fmd_string8, FFL_FROMSTR, 23},
	{"spawnflags", EDOFS(spawnflags), &fmd_int_as32, FFL_FROMSTR, 24},

	{"timestamp", EDOFS(timestamp), &fmd_float, 0, 25},

	{"_angle", EDOFS(angle), &fmd_float, 0, 26},
	{"target", EDOFS(target), &fmd_string8, FFL_FROMSTR, 27},
	{"targetname", EDOFS(targetname), &fmd_string8, FFL_FROMSTR, 28},
	{"killtarget", EDOFS(killtarget), &fmd_string8, FFL_FROMSTR, 29},
	{"team", EDOFS(team), &fmd_string8, FFL_FROMSTR, 30},
	{"pathtarget", EDOFS(pathtarget), &fmd_string8, FFL_FROMSTR, 31},
	{"deathtarget", EDOFS(deathtarget), &fmd_string8, FFL_FROMSTR, 32},
	{"combattarget", EDOFS(combattarget), &fmd_string8, FFL_FROMSTR, 33},
	{"target_ent", EDOFS(target_ent), &fmd_edict, 0, 34},

	{"speed", EDOFS(speed), &fmd_float, FFL_FROMSTR, 35},
	{"accel", EDOFS(accel), &fmd_float, FFL_FROMSTR, 36},
	{"decel", EDOFS(decel), &fmd_float, FFL_FROMSTR, 37},
	{"movedir", EDOFS(movedir), &fmd_vec3, 0, 38},
	{"pos1", EDOFS(pos1), &fmd_vec3, 0, 39},
	{"pos2;", EDOFS(pos2), &fmd_vec3, 0, 40},

	{"velocity", EDOFS(velocity), &fmd_vec3, 0, 41},
	{"avelocity", EDOFS(avelocity), &fmd_vec3, 0, 42},
	{"mass", EDOFS(mass), &fmd_int_as32, FFL_FROMSTR, 43},
	{"air_finished", EDOFS(air_finished), &fmd_float, 0, 44},
	{"gravity", EDOFS(gravity), &fmd_float, 0, 45},

	{"goalentity", EDOFS(goalentity), &fmd_edict, 0, 46},
	{"movetarget", EDOFS(movetarget), &fmd_edict, 0, 47},
	{"yaw_speed", EDOFS(yaw_speed), &fmd_float, 0, 48},
	{"ideal_yaw", EDOFS(ideal_yaw), &fmd_float, 0, 49},

	{"nextthink", EDOFS(nextthink), &fmd_float, 0, 50},
	{"prethink", EDOFS(prethink), &fmd_prethink, 0, 51},
	{"think", EDOFS(think), &fmd_think, 0, 52},
	{"blocked", EDOFS(blocked), &fmd_blocked, 0, 53},
	{"touch", EDOFS(touch), &fmd_touch, 0, 54},
	{"use", EDOFS(use), &fmd_use, 0, 55},
	{"pain", EDOFS(pain), &fmd_pain, 0, 56},
	{"die", EDOFS(die), &fmd_die, 0, 57},

	{"touch_debounce_time", EDOFS(touch_debounce_time), &fmd_float, 0, 58},
	{"pain_debounce_time", EDOFS(pain_debounce_time), &fmd_float, 0, 59},
	{"damage_debounce_time", EDOFS(damage_debounce_time), &fmd_float, 0, 60},
	{"fly_sound_debounce_time", EDOFS(fly_sound_debounce_time), &fmd_float, 0, 61},
	{"last_move_time", EDOFS(last_move_time), &fmd_float, 0, 62},

	{"health", EDOFS(health), &fmd_int_as32, FFL_FROMSTR, 63},
	{"max_health", EDOFS(max_health), &fmd_int_as32, 0, 64},
	{"gib_health", EDOFS(gib_health), &fmd_int_as32, 0, 65},
	{"deadflag", EDOFS(deadflag), &fmd_int_as32, 0, 66},

	{"show_hostile", EDOFS(show_hostile), &fmd_float, 0, 67},
	{"powerarmor_time", EDOFS(powerarmor_time), &fmd_float, 0, 68},

	{"map", EDOFS(map), &fmd_string, FFL_FROMSTR, 69},

	{"viewheight", EDOFS(viewheight), &fmd_int_as32, 0, 70},
	{"takedamage", EDOFS(takedamage), &fmd_int_as32, 0, 71},
	{"dmg", EDOFS(dmg), &fmd_int_as32, FFL_FROMSTR, 72},
	{"radius_dmg", EDOFS(radius_dmg), &fmd_int_as32, 0, 73},
	{"dmg_radius", EDOFS(dmg_radius), &fmd_float, 0, 74},
	{"sounds", EDOFS(sounds), &fmd_int_as32, FFL_FROMSTR, 75},
	{"count", EDOFS(count), &fmd_int_as32, FFL_FROMSTR, 76},

	{"chain", EDOFS(chain), &fmd_edict, 0, 77},
	{"enemy", EDOFS(enemy), &fmd_edict, 0, 78},
	{"oldenemy", EDOFS(oldenemy), &fmd_edict, 0, 79},
	{"activator", EDOFS(activator), &fmd_edict, 0, 80},
	{"groundentity", EDOFS(groundentity), &fmd_edict, 0, 81},
	{"groundentity_linkcount", EDOFS(groundentity_linkcount), &fmd_int_as32, FFL_NOSAVE, 82},
	{"teamchain", EDOFS(teamchain), &fmd_edict, 0, 83},
	{"teammaster", EDOFS(teammaster), &fmd_edict, 0, 84},

	{"mynoise", EDOFS(mynoise), &fmd_edict, 0, 85},
	{"mynoise2", EDOFS(mynoise2), &fmd_edict, 0, 86},

	{"noise_index", EDOFS(noise_index), &fmd_int_as32, 0, 87},
	{"noise_index2", EDOFS(noise_index2), &fmd_int_as32, 0, 88},
	{"volume", EDOFS(volume), &fmd_float, FFL_FROMSTR, 89},
	{"attenuation", EDOFS(attenuation), &fmd_float, FFL_FROMSTR, 90},

	{"wait", EDOFS(wait), &fmd_float, FFL_FROMSTR, 91},
	{"delay", EDOFS(delay), &fmd_float, FFL_FROMSTR, 92},
	{"random", EDOFS(random), &fmd_float, FFL_FROMSTR, 93},

	{"last_sound_time", EDOFS(last_sound_time), &fmd_float, 0, 94},

	{"watertype", EDOFS(watertype), &fmd_int_as32, 0, 95},
	{"waterlevel", EDOFS(waterlevel), &fmd_int_as32, 0, 96},

	{"move_origin", EDOFS(move_origin), &fmd_vec3, FFL_FROMSTR, 97},
	{"move_angles", EDOFS(move_angles), &fmd_vec3, FFL_FROMSTR, 98},

	{"light_level", EDOFS(light_level), &fmd_int_as32, 0, 99},

	{"style", EDOFS(style), &fmd_int_as32, FFL_FROMSTR, 100},

	{"item", EDOFS(item), &fmd_gitem, 0, 101},

	{"moveinfo", EDOFS(moveinfo), &fmd_moveinfo, 0, 102},
	{"monsterinfo", EDOFS(monsterinfo), &fmd_monsterinfo, 0, 103}
};
const structdef_t sd_edict =
{
	"edict",
	fl_edict, ARREND(fl_edict),
	sizeof(edict_t)
};

/*
 *
 */
#define STOFS(x) offsetof(spawn_temp_t, x)

static const field_t fl_spawn_temp[] =
{
	{"lip", STOFS(lip), &fmd_int_as32, FFL_FROMSTR, 1},
	{"distance", STOFS(distance), &fmd_int_as32, FFL_FROMSTR, 2},
	{"height", STOFS(height), &fmd_int_as32, FFL_FROMSTR, 3},
	{"noise", STOFS(noise), &fmd_string, FFL_FROMSTR, 4},
	{"pausetime", STOFS(pausetime), &fmd_float, FFL_FROMSTR, 5},
	{"item", STOFS(item), &fmd_string, FFL_FROMSTR, 6},
	{"gravity", STOFS(gravity), &fmd_string, FFL_FROMSTR, 7},
	{"sky", STOFS(sky), &fmd_string, FFL_FROMSTR, 8},
	{"skyrotate", STOFS(skyrotate), &fmd_float, FFL_FROMSTR, 9},
	{"skyaxis", STOFS(skyaxis), &fmd_vec3, FFL_FROMSTR, 10},
	{"minyaw", STOFS(minyaw), &fmd_float, FFL_FROMSTR, 11},
	{"maxyaw", STOFS(maxyaw), &fmd_float, FFL_FROMSTR, 12},
	{"minpitch", STOFS(minpitch), &fmd_float, FFL_FROMSTR, 13},
	{"maxpitch", STOFS(maxpitch), &fmd_float, FFL_FROMSTR, 14},
	{"music", STOFS(music), &fmd_string, FFL_FROMSTR, 15},
	{"nextmap", STOFS(nextmap), &fmd_string, FFL_FROMSTR, 16}
};
const structdef_t sd_spawn_temp =
{
	"spawn_temp",
	fl_spawn_temp, ARREND(fl_spawn_temp),
	sizeof(spawn_temp_t)
};
