
#include "../../header/local.h"
#include "datafix.h"

#define ARRCPY(from, to) memcpy(to, from, (sizeof(from) > sizeof(to)) ? sizeof(to) : sizeof(from))

void
Datafix_LevelLocals(const level_locals_ot *o, level_locals_t *n)
{
	n->framenum = o->framenum;

	Q_strlcpy(n->level_name, o->level_name, sizeof(n->level_name));
	Q_strlcpy(n->mapname, o->mapname, sizeof(n->mapname));
	Q_strlcpy(n->nextmap, o->nextmap, sizeof(n->nextmap));

	n->intermissiontime = o->intermissiontime;
	n->changemap = o->changemap;
	n->exitintermission = o->exitintermission;
	VectorCopy(o->intermission_origin, n->intermission_origin);
	VectorCopy(o->intermission_angle, n->intermission_angle);

	n->sight_client = o->sight_client;

	n->sight_entity = o->sight_entity;
	n->sight_entity_framenum = o->sight_entity_framenum;
	n->sound_entity = o->sound_entity;
	n->sound_entity_framenum = o->sound_entity_framenum;
	n->sound2_entity = o->sound2_entity;
	n->sound2_entity_framenum = o->sound2_entity_framenum;

	n->total_secrets = o->total_secrets;
	n->found_secrets = o->found_secrets;

	n->total_goals = o->total_goals;
	n->found_goals = o->found_goals;

	n->total_monsters = o->total_monsters;
	n->killed_monsters = o->killed_monsters;

	n->body_que = o->body_que;

	n->power_cubes = o->power_cubes;
}

void
Datafix_GameLocals(const game_locals_ot *o, game_locals_t *n)
{
	Q_strlcpy(n->helpmessage1, o->helpmessage1, sizeof(n->helpmessage1));
	Q_strlcpy(n->helpmessage2, o->helpmessage2, sizeof(n->helpmessage2));
	n->helpchanged = o->helpchanged;

	Q_strlcpy(n->spawnpoint, o->spawnpoint, sizeof(n->spawnpoint));

	n->serverflags = o->serverflags;

	n->autosaved = o->autosaved;
}

void
Datafix_Edict(const edict_ot *o, edict_t *n)
{
	/* s */
	{
		const entity_state_ot *os = &o->s;
		entity_state_t *ns = &n->s;

		ns->number = os->number;

		VectorCopy(os->origin, ns->origin);
		VectorCopy(os->angles, ns->angles);
		VectorCopy(os->old_origin, ns->old_origin);
		ns->modelindex = os->modelindex;
		ns->modelindex2 = os->modelindex2;
		ns->modelindex3 = os->modelindex3;
		ns->modelindex4 = os->modelindex4;
		ns->frame = os->frame;
		ns->skinnum = os->skinnum;
		ns->effects = os->effects;
		ns->renderfx = os->renderfx;
		ns->solid = os->solid;
		ns->sound = os->sound;
		ns->event = os->event;
	}

	n->client = o->client;

	n->inuse = o->inuse;
	n->linkcount = o->linkcount;

	n->area.prev = NULL;
	n->area.next = NULL;

	n->num_clusters = o->num_clusters;
	ARRCPY(o->clusternums, n->clusternums);
	n->headnode = o->headnode;
	n->areanum = o->areanum;
	n->areanum2 = o->areanum2;

	/* ================================ */

	n->svflags = o->svflags;
	VectorCopy(o->mins, n->mins);
	VectorCopy(o->maxs, n->maxs);
	VectorCopy(o->absmin, n->absmin);
	VectorCopy(o->absmax, n->absmax);
	VectorCopy(o->size, n->size);
	n->solid = o->solid;
	n->clipmask = o->clipmask;
	n->owner = o->owner;

	/* DO NOT MODIFY ANYTHING ABOVE THIS, THE SERVER */
	/* EXPECTS THE FIELDS IN THAT ORDER! */

	n->movetype = o->movetype;
	n->flags = o->flags;

	n->model = o->model;
	n->freetime = o->freetime;

	n->message = o->message;
	n->classname = o->classname;
	n->spawnflags = o->spawnflags;

	n->timestamp = o->timestamp;

	n->angle = o->angle;
	n->target = o->target;
	n->targetname = o->targetname;
	n->killtarget = o->killtarget;
	n->team = o->team;
	n->pathtarget = o->pathtarget;
	n->deathtarget = o->deathtarget;
	n->combattarget = o->combattarget;
	n->target_ent = o->target_ent;

	n->speed = o->speed;
	n->accel = o->accel;
	n->decel = o->decel;
	VectorCopy(o->movedir, n->movedir);
	VectorCopy(o->pos1, n->pos1);
	VectorCopy(o->pos2, n->pos2);

	VectorCopy(o->velocity, n->velocity);
	VectorCopy(o->avelocity, n->avelocity);
	n->mass = o->mass;
	n->air_finished = o->air_finished;
	n->gravity = o->gravity;

	n->goalentity = o->goalentity;
	n->movetarget = o->movetarget;
	n->yaw_speed = o->yaw_speed;
	n->ideal_yaw = o->ideal_yaw;

	n->nextthink = o->nextthink;
	n->prethink = o->prethink;
	n->think = o->think;
	n->blocked = o->blocked;
	n->touch = o->touch;
	n->use = o->use;
	n->pain = o->pain;
	n->die = o->die;

	n->touch_debounce_time = o->touch_debounce_time;
	n->pain_debounce_time = o->pain_debounce_time;
	n->damage_debounce_time = o->damage_debounce_time;
	n->fly_sound_debounce_time = o->fly_sound_debounce_time;
	n->last_move_time = o->last_move_time;

	n->health = o->health;
	n->max_health = o->max_health;
	n->gib_health = o->gib_health;
	n->deadflag = o->deadflag;

	n->show_hostile = o->show_hostile;
	n->powerarmor_time = o->powerarmor_time;

	n->map = o->map;

	n->viewheight = o->viewheight;
	n->takedamage = o->takedamage;
	n->dmg = o->dmg;
	n->radius_dmg = o->radius_dmg;
	n->dmg_radius = o->dmg_radius;
	n->sounds = o->sounds;
	n->count = o->count;

	n->chain = o->chain;
	n->enemy = o->enemy;
	n->oldenemy = o->oldenemy;
	n->activator = o->activator;
	n->groundentity = o->groundentity;
	n->groundentity_linkcount = o->groundentity_linkcount;
	n->teamchain = o->teamchain;
	n->teammaster = o->teammaster;

	n->mynoise = o->mynoise;
	n->mynoise2 = o->mynoise2;

	n->noise_index = o->noise_index;
	n->noise_index2 = o->noise_index2;
	n->volume = o->volume;
	n->attenuation = o->attenuation;

	n->wait = o->wait;
	n->delay = o->delay;
	n->random = o->random;

	n->last_sound_time = o->last_sound_time;

	n->watertype = o->watertype;
	n->waterlevel = o->waterlevel;

	VectorCopy(o->move_origin, n->move_origin);
	VectorCopy(o->move_angles, n->move_angles);

	n->light_level = o->light_level;

	n->style = o->style;

	n->item = o->item;

	/* moveinfo */
	{
		const moveinfo_ot *omv = &o->moveinfo;
		moveinfo_t *nmv = &n->moveinfo;

		VectorCopy(omv->start_origin, nmv->start_origin);
		VectorCopy(omv->start_angles, nmv->start_angles);
		VectorCopy(omv->end_origin, nmv->end_origin);
		VectorCopy(omv->end_angles, nmv->end_angles);

		nmv->sound_start = omv->sound_start;
		nmv->sound_middle = omv->sound_middle;
		nmv->sound_end = omv->sound_end;

		nmv->accel = omv->accel;
		nmv->speed = omv->speed;
		nmv->decel = omv->decel;
		nmv->distance = omv->distance;

		nmv->wait = omv->wait;

		nmv->state = omv->state;
		VectorCopy(omv->dir, nmv->dir);
		nmv->current_speed = omv->current_speed;
		nmv->move_speed = omv->move_speed;
		nmv->next_speed = omv->next_speed;
		nmv->remaining_distance = omv->remaining_distance;
		nmv->decel_distance = omv->decel_distance;
		nmv->endfunc = omv->endfunc;
	}

	/* monsterinfo */
	{
		const monsterinfo_ot *omi = &o->monsterinfo;
		monsterinfo_t *nmi = &n->monsterinfo;

		nmi->currentmove = omi->currentmove;
		nmi->aiflags = omi->aiflags;
		nmi->nextframe = omi->nextframe;
		nmi->scale = omi->scale;

		nmi->stand = omi->stand;
		nmi->idle = omi->idle;
		nmi->search = omi->search;
		nmi->walk = omi->walk;
		nmi->run = omi->run;
		nmi->dodge = omi->dodge;
		nmi->attack = omi->attack;
		nmi->melee = omi->melee;
		nmi->sight = omi->sight;
		nmi->checkattack = omi->checkattack;

		nmi->pausetime = omi->pausetime;
		nmi->attack_finished = omi->attack_finished;

		VectorCopy(omi->saved_goal, nmi->saved_goal);
		nmi->search_time = omi->search_time;
		nmi->trail_time = omi->trail_time;
		VectorCopy(omi->last_sighting, nmi->last_sighting);
		nmi->attack_state = omi->attack_state;
		nmi->lefty = omi->lefty;
		nmi->idle_time = omi->idle_time;
		nmi->linkcount = omi->linkcount;

		nmi->power_armor_type = omi->power_armor_type;
		nmi->power_armor_power = omi->power_armor_power;
	}
}

void
Datafix_GClient(const gclient_ot *o, gclient_t *n)
{
	/* known to server */

	/* ps */
	{
		const player_state_ot *ops = &o->ps;
		player_state_t *nps = &n->ps;

		/* ps.pmove */
		{
			const pmove_state_ot *opm = &ops->pmove;
			pmove_state_t *npm = &nps->pmove;

			npm->pm_type = opm->pm_type;

			ARRCPY(opm->origin, npm->origin);
			ARRCPY(opm->velocity, npm->velocity);
			npm->pm_flags = opm->pm_flags;
			npm->pm_time = opm->pm_time;
			npm->gravity = opm->gravity;
			ARRCPY(opm->delta_angles, npm->delta_angles);
		}

		VectorCopy(ops->viewangles, nps->viewangles);
		VectorCopy(ops->viewoffset, nps->viewoffset);
		VectorCopy(ops->kick_angles, nps->kick_angles);

		VectorCopy(ops->gunangles, nps->gunangles);
		VectorCopy(ops->gunoffset, nps->gunoffset);
		nps->gunindex = ops->gunindex;
		nps->gunframe = ops->gunframe;

		ARRCPY(ops->blend, nps->blend);
		nps->fov = ops->fov;
		nps->rdflags = ops->rdflags;

		ARRCPY(ops->stats, nps->stats);
	}

	n->ping = o->ping;

	/* private to game */

	/* pers */
	{
		const client_persistant_ot *op = &o->pers;
		client_persistant_t *np = &n->pers;

		Q_strlcpy(np->userinfo, op->userinfo, sizeof(np->userinfo));
		Q_strlcpy(np->netname, op->netname, sizeof(np->netname));
		np->hand = op->hand;

		np->connected = op->connected;

		np->health = op->health;
		np->max_health = op->max_health;
		np->savedFlags = op->savedFlags;

		np->selected_item = op->selected_item;
		ARRCPY(op->inventory, np->inventory);

		np->max_bullets = op->max_bullets;
		np->max_shells = op->max_shells;
		np->max_rockets = op->max_rockets;
		np->max_grenades = op->max_grenades;
		np->max_cells = op->max_cells;
		np->max_slugs = op->max_slugs;

		np->weapon = op->weapon;
		np->lastweapon = op->lastweapon;

		np->power_cubes = op->power_cubes;
		np->score = op->score;

		np->game_helpchanged = op->game_helpchanged;
		np->helpchanged = op->helpchanged;

		np->spectator = op->spectator;
	}

	/* resp */
	{
		const client_respawn_ot *oresp = &o->resp;
		client_respawn_t *nresp = &n->resp;

		/* resp.coop_respawn */
		{
			const client_persistant_ot *op = &oresp->coop_respawn;
			client_persistant_t *np = &nresp->coop_respawn;

			Q_strlcpy(np->userinfo, op->userinfo, sizeof(np->userinfo));
			Q_strlcpy(np->netname, op->netname, sizeof(np->netname));
			np->hand = op->hand;

			np->connected = op->connected;

			np->health = op->health;
			np->max_health = op->max_health;
			np->savedFlags = op->savedFlags;

			np->selected_item = op->selected_item;
			ARRCPY(op->inventory, np->inventory);

			np->max_bullets = op->max_bullets;
			np->max_shells = op->max_shells;
			np->max_rockets = op->max_rockets;
			np->max_grenades = op->max_grenades;
			np->max_cells = op->max_cells;
			np->max_slugs = op->max_slugs;

			np->weapon = op->weapon;
			np->lastweapon = op->lastweapon;

			np->power_cubes = op->power_cubes;
			np->score = op->score;

			np->game_helpchanged = op->game_helpchanged;
			np->helpchanged = op->helpchanged;

			np->spectator = op->spectator;
		}

		nresp->enterframe = oresp->enterframe;
		nresp->score = oresp->score;
		VectorCopy(oresp->cmd_angles, nresp->cmd_angles);

		nresp->spectator = oresp->spectator;
	}

	/* old_pmove */
	{
		const pmove_state_ot *opm = &o->old_pmove;
		pmove_state_t *npm = &n->old_pmove;

		npm->pm_type = opm->pm_type;

		ARRCPY(opm->origin, npm->origin);
		ARRCPY(opm->velocity, npm->velocity);
		npm->pm_flags = opm->pm_flags;
		npm->pm_time = opm->pm_time;
		npm->gravity = opm->gravity;
		ARRCPY(opm->delta_angles, npm->delta_angles);
	}

	n->showscores = o->showscores;
	n->showinventory = o->showinventory;
	n->showhelp = o->showhelp;
	n->showhelpicon = o->showhelpicon;

	n->ammo_index = o->ammo_index;

	n->buttons = o->buttons;
	n->oldbuttons = o->oldbuttons;
	n->latched_buttons = o->latched_buttons;

	n->weapon_thunk = o->weapon_thunk;

	n->newweapon = o->newweapon;

	n->damage_armor = o->damage_armor;
	n->damage_parmor = o->damage_parmor;
	n->damage_blood = o->damage_blood;
	n->damage_knockback = o->damage_knockback;
	VectorCopy(o->damage_from, n->damage_from);

	n->killer_yaw = o->killer_yaw;

	n->weaponstate = o->weaponstate;
	VectorCopy(o->kick_angles, n->kick_angles);
	VectorCopy(o->kick_origin, n->kick_origin);
	n->v_dmg_roll = o->v_dmg_roll;
	n->v_dmg_pitch = o->v_dmg_pitch;
	n->v_dmg_time = o->v_dmg_time;
	n->fall_time = o->fall_time;
	n->fall_value = o->fall_value;
	n->damage_alpha = o->damage_alpha;
	n->bonus_alpha = o->bonus_alpha;
	VectorCopy(o->damage_blend, n->damage_blend);
	VectorCopy(o->v_angle, n->v_angle);
	n->bobtime = o->bobtime;
	VectorCopy(o->oldviewangles, n->oldviewangles);
	VectorCopy(o->oldvelocity, n->oldvelocity);

	n->next_drown_time = o->next_drown_time;
	n->old_waterlevel = o->old_waterlevel;
	n->breather_sound = o->breather_sound;

	n->machinegun_shots = o->machinegun_shots;

	n->anim_end = o->anim_end;
	n->anim_priority = o->anim_priority;
	n->anim_duck = o->anim_duck;
	n->anim_run = o->anim_run;

	n->quad_framenum = o->quad_framenum;
	n->invincible_framenum = o->invincible_framenum;
	n->breather_framenum = o->breather_framenum;
	n->enviro_framenum = o->enviro_framenum;

	n->grenade_blew_up = o->grenade_blew_up;
	n->grenade_time = o->grenade_time;
	n->silencer_shots = o->silencer_shots;
	n->weapon_sound = o->weapon_sound;

	n->pickup_msg_time = o->pickup_msg_time;

	n->flood_locktill = o->flood_locktill;
	ARRCPY(o->flood_when, n->flood_when);
	n->flood_whenhead = o->flood_whenhead;

	n->respawn_time = o->respawn_time;

	n->chase_target = o->chase_target;
	n->update_chase = o->update_chase;
}
