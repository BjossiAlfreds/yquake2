
#include "../header/structrw.h"
#include "../header/structrw_types.h"
#include "../header/shared_fieldtypes.h"
#include "../header/shared.h"

/*
 * entity_state
 */
#define ESOFS(x) offsetof(entity_state_t, x)

static const field_t fl_entity_state[] =
{
	{"number", ESOFS(number), &fmd_int_as32, FFL_NOSAVE, 1},

	{"origin", ESOFS(origin), &fmd_vec3, 0, 2},
	{"angles", ESOFS(angles), &fmd_vec3, 0, 3},
	{"old_origin", ESOFS(old_origin), &fmd_vec3, FFL_NOSAVE, 4},

	{"modelindex", ESOFS(modelindex), &fmd_int_as32, 0, 5},
	{"modelindex2", ESOFS(modelindex2), &fmd_int_as32, 0, 6},
	{"modelindex3", ESOFS(modelindex3), &fmd_int_as32, 0, 7},
	{"modelindex4", ESOFS(modelindex4), &fmd_int_as32, 0, 8},

	{"frame", ESOFS(frame), &fmd_int_as32, 0, 9},
	{"skinnum", ESOFS(skinnum), &fmd_int_as32, 0, 10},
	{"effects", ESOFS(effects), &fmd_int_as32, 0, 11},
	{"renderfx", ESOFS(renderfx), &fmd_int_as32, 0, 12},
	{"solid", ESOFS(solid), &fmd_int_as32, 0, 13},
	{"sound", ESOFS(sound), &fmd_int_as32, 0, 14},
	{"event", ESOFS(event), &fmd_int_as32, 0, 15},
};
const structdef_t sd_entity_state =
{
	"entity_state",
	fl_entity_state, ARREND(fl_entity_state),
	sizeof(entity_state_t)
};
const fieldmd_t fmd_entity_state = {&ft_struct, &sd_entity_state};

/*
 * pmove_state
 */
#define PMSOFS(x) offsetof(pmove_state_t, x)

static const field_t fl_pmove_state[] =
{
	{"pm_type", PMSOFS(pm_type), &fmd_int_as32, 0, 1},

	{"origin", PMSOFS(origin), &fmd_svec3, 0, 2},
	{"velocity", PMSOFS(velocity), &fmd_svec3, 0, 3},
	{"pm_flags", PMSOFS(pm_flags), &fmd_uint8, 0, 4},
	{"pm_time", PMSOFS(pm_time), &fmd_uint8, 0, 5},
	{"gravity", PMSOFS(gravity), &fmd_short_as16, 0, 6},
	{"delta_angles", PMSOFS(delta_angles), &fmd_svec3, 0, 7}
};
const structdef_t sd_pmove_state =
{
	"pmove_state",
	fl_pmove_state, ARREND(fl_pmove_state),
	sizeof(pmove_state_t)
};
const fieldmd_t fmd_pmove_state = {&ft_struct, &sd_pmove_state};

/*
 * player_state
 */
#define PLSOFS(x) offsetof(player_state_t, x)

static const iarray_info_t blend_info = {4, &fmd_float, 2};
static const fieldmd_t fmd_blend = {&ft_iarray, &blend_info};

static const iarray_info_t stats_info = {MAX_STATS, &fmd_short_as16, 4};
static const fieldmd_t fmd_stats = {&ft_iarray, &stats_info};

static const field_t fl_player_state[] =
{
	{"pmove", PLSOFS(pmove), &fmd_pmove_state, 0, 1},

	{"viewangles", PLSOFS(viewangles), &fmd_vec3, 0, 2},
	{"viewoffset", PLSOFS(viewoffset), &fmd_vec3, 0, 3},
	{"kick_angles", PLSOFS(kick_angles), &fmd_vec3, 0, 4},

	{"gunangles", PLSOFS(gunangles), &fmd_vec3, 0, 5},
	{"gunoffset", PLSOFS(gunoffset), &fmd_vec3, 0, 6},
	{"gunindex", PLSOFS(gunindex), &fmd_int_as32, 0, 7},
	{"gunframe", PLSOFS(gunframe), &fmd_int_as32, 0, 8},

	{"blend", PLSOFS(blend), &fmd_blend, 0, 9},
	{"fov", PLSOFS(fov), &fmd_float, 0, 10},
	{"rdflags", PLSOFS(rdflags), &fmd_int_as32, 0, 11},

	{"stats", PLSOFS(stats), &fmd_stats, FFL_NOSAVE, 12}
};
const structdef_t sd_player_state =
{
	"player_state",
	fl_player_state, ARREND(fl_player_state),
	sizeof(player_state_t)
};
const fieldmd_t fmd_player_state = {&ft_struct, &sd_player_state};
