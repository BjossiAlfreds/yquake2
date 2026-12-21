
#ifndef _DATAFIX_H
#define _DATAFIX_H

#include "../../header/local.h"

/* DO NOT MODIFY THESE STRUCTS
 * unless sizeof and field alignment stay the same
 */

/*
 * level_locals
 */

typedef struct
{
	int framenum;
	float time;

	char level_name[MAX_QPATH]; /* the descriptive name (Outer Base, etc) */
	char mapname[MAX_QPATH]; /* the server name (base1, etc) */
	char nextmap[MAX_QPATH]; /* go here when fraglimit is hit */

	/* intermission state */
	float intermissiontime; /* time the intermission was started */
	const char *changemap;
	int exitintermission;
	vec3_t intermission_origin;
	vec3_t intermission_angle;

	edict_t *sight_client; /* changed once each frame for coop games */

	edict_t *sight_entity;
	int sight_entity_framenum;
	edict_t *sound_entity;
	int sound_entity_framenum;
	edict_t *sound2_entity;
	int sound2_entity_framenum;

	int pic_health;

	int total_secrets;
	int found_secrets;

	int total_goals;
	int found_goals;

	int total_monsters;
	int killed_monsters;

	edict_t *current_entity; /* entity running from G_RunFrame */
	int body_que; /* dead bodies */

	int power_cubes; /* ugly necessity for coop */
} level_locals_ot;

void Datafix_LevelLocals(const level_locals_ot *o, level_locals_t *n);

/*
 * game_locals
 */

typedef struct
{
	char helpmessage1[512];
	char helpmessage2[512];
	int helpchanged;

	gclient_t *clients;

	char spawnpoint[512];

	int maxclients;
	int maxentities;

	int serverflags;

	int num_items;

	qboolean autosaved;
} game_locals_ot;

void Datafix_GameLocals(const game_locals_ot *o, game_locals_t *n);

/*
 * edict
 */

typedef struct
{
	int number;

	vec3_t origin;
	vec3_t angles;
	vec3_t old_origin;
	int modelindex;
	int modelindex2, modelindex3, modelindex4;
	int frame;
	int skinnum;
	unsigned int effects;
	int renderfx;
	int solid;
	int sound;
	int event;
} entity_state_ot;

typedef struct
{
	vec3_t start_origin;
	vec3_t start_angles;
	vec3_t end_origin;
	vec3_t end_angles;

	int sound_start;
	int sound_middle;
	int sound_end;

	float accel;
	float speed;
	float decel;
	float distance;

	float wait;

	int state;
	vec3_t dir;
	float current_speed;
	float move_speed;
	float next_speed;
	float remaining_distance;
	float decel_distance;
	void (*endfunc)(edict_t *);
} moveinfo_ot;

typedef struct
{
	mmove_t *currentmove;
	int aiflags;
	int nextframe;
	float scale;

	void (*stand)(edict_t *self);
	void (*idle)(edict_t *self);
	void (*search)(edict_t *self);
	void (*walk)(edict_t *self);
	void (*run)(edict_t *self);
	void (*dodge)(edict_t *self, edict_t *other, float eta);
	void (*attack)(edict_t *self);
	void (*melee)(edict_t *self);
	void (*sight)(edict_t *self, edict_t *other);
	qboolean (*checkattack)(edict_t *self);

	float pausetime;
	float attack_finished;

	vec3_t saved_goal;
	float search_time;
	float trail_time;
	vec3_t last_sighting;
	int attack_state;
	int lefty;
	float idle_time;
	int linkcount;

	int power_armor_type;
	int power_armor_power;
} monsterinfo_ot;

typedef struct
{
	entity_state_ot s;
	struct gclient_s *client;

	qboolean inuse;
	int linkcount;

	link_t area;

	int num_clusters;
	int clusternums[MAX_ENT_CLUSTERS];
	int headnode;
	int areanum, areanum2;

	/* ================================ */

	int svflags;
	vec3_t mins, maxs;
	vec3_t absmin, absmax, size;
	solid_t solid;
	int clipmask;
	edict_t *owner;

	/* DO NOT MODIFY ANYTHING ABOVE THIS, THE SERVER */
	/* EXPECTS THE FIELDS IN THAT ORDER! */

	int movetype;
	int flags;

	char *model;
	float freetime;

	char *message;
	const char *classname;
	int spawnflags;

	float timestamp;

	float angle;
	char *target;
	const char *targetname;
	char *killtarget;
	char *team;
	char *pathtarget;
	char *deathtarget;
	char *combattarget;
	edict_t *target_ent;

	float speed, accel, decel;
	vec3_t movedir;
	vec3_t pos1, pos2;

	vec3_t velocity;
	vec3_t avelocity;
	int mass;
	float air_finished;
	float gravity;

	edict_t *goalentity;
	edict_t *movetarget;
	float yaw_speed;
	float ideal_yaw;

	float nextthink;
	void (*prethink)(edict_t *ent);
	void (*think)(edict_t *self);
	void (*blocked)(edict_t *self, edict_t *other);
	void (*touch)(edict_t *self, edict_t *other, const cplane_t *plane,
			const csurface_t *surf);
	void (*use)(edict_t *self, edict_t *other, edict_t *activator);
	void (*pain)(edict_t *self, edict_t *other, float kick, int damage);
	void (*die)(edict_t *self, edict_t *inflictor, edict_t *attacker,
			int damage, const vec3_t point);

	float touch_debounce_time;
	float pain_debounce_time;
	float damage_debounce_time;
	float fly_sound_debounce_time;
	float last_move_time;

	int health;
	int max_health;
	int gib_health;
	int deadflag;

	float show_hostile;
	float powerarmor_time;

	const char *map;

	int viewheight;
	int takedamage;
	int dmg;
	int radius_dmg;
	float dmg_radius;
	int sounds;
	int count;

	edict_t *chain;
	edict_t *enemy;
	edict_t *oldenemy;
	edict_t *activator;
	edict_t *groundentity;
	int groundentity_linkcount;
	edict_t *teamchain;
	edict_t *teammaster;

	edict_t *mynoise;
	edict_t *mynoise2;

	int noise_index;
	int noise_index2;
	float volume;
	float attenuation;

	float wait;
	float delay;
	float random;

	float last_sound_time;

	int watertype;
	int waterlevel;

	vec3_t move_origin;
	vec3_t move_angles;

	int light_level;

	int style;

	const gitem_t *item;

	moveinfo_ot moveinfo;
	monsterinfo_ot monsterinfo;
} edict_ot;

void Datafix_Edict(const edict_ot *o, edict_t *n);

/*
 * gclient
 */

typedef struct
{
	pmtype_t pm_type;

	short origin[3];
	short velocity[3];
	byte pm_flags;
	byte pm_time;
	short gravity;
	short delta_angles[3];
} pmove_state_ot;

typedef struct
{
	pmove_state_ot pmove;

	vec3_t viewangles;
	vec3_t viewoffset;
	vec3_t kick_angles;

	vec3_t gunangles;
	vec3_t gunoffset;
	int gunindex;
	int gunframe;

	float blend[4];
	float fov;
	int rdflags;

	short stats[MAX_STATS];
} player_state_ot;

typedef struct
{
	char userinfo[MAX_INFO_STRING];
	char netname[16];
	int hand;

	qboolean connected;

	int health;
	int max_health;
	int savedFlags;

	int selected_item;
	int inventory[MAX_ITEMS];

	int max_bullets;
	int max_shells;
	int max_rockets;
	int max_grenades;
	int max_cells;
	int max_slugs;

	const gitem_t *weapon;
	const gitem_t *lastweapon;

	int power_cubes;
	int score;

	int game_helpchanged;
	int helpchanged;

	qboolean spectator;
} client_persistant_ot;

typedef struct
{
	client_persistant_ot coop_respawn;
	int enterframe;
	int score;
	vec3_t cmd_angles;

	qboolean spectator;
} client_respawn_ot;

typedef struct
{
	/* known to server */
	player_state_ot ps;
	int ping;

	/* private to game */
	client_persistant_ot pers;
	client_respawn_ot resp;
	pmove_state_ot old_pmove;

	qboolean showscores;
	qboolean showinventory;
	qboolean showhelp;
	qboolean showhelpicon;

	int ammo_index;

	int buttons;
	int oldbuttons;
	int latched_buttons;

	qboolean weapon_thunk;

	const gitem_t *newweapon;

	int damage_armor;
	int damage_parmor;
	int damage_blood;
	int damage_knockback;
	vec3_t damage_from;

	float killer_yaw;

	weaponstate_t weaponstate;
	vec3_t kick_angles;
	vec3_t kick_origin;
	float v_dmg_roll, v_dmg_pitch, v_dmg_time;
	float fall_time, fall_value;
	float damage_alpha;
	float bonus_alpha;
	vec3_t damage_blend;
	vec3_t v_angle;
	float bobtime;
	vec3_t oldviewangles;
	vec3_t oldvelocity;

	float next_drown_time;
	int old_waterlevel;
	int breather_sound;

	int machinegun_shots;

	int anim_end;
	int anim_priority;
	qboolean anim_duck;
	qboolean anim_run;

	float quad_framenum;
	float invincible_framenum;
	float breather_framenum;
	float enviro_framenum;

	qboolean grenade_blew_up;
	float grenade_time;
	int silencer_shots;
	int weapon_sound;

	float pickup_msg_time;

	float flood_locktill;
	float flood_when[10];
	int flood_whenhead;

	float respawn_time;

	edict_t *chase_target;
	qboolean update_chase;
} gclient_ot;

void Datafix_GClient(const gclient_ot *o, gclient_t *n);

#endif
