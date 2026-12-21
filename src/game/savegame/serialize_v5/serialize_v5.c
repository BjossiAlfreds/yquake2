
#include "../../header/local.h"
#include "fields.h"
#include "structdefs.h"
#include "datafix.h"

void InitAllocations(void);

/*
 * This is the Quake 2 savegame system, fixed by Yamagi
 * based on an idea by Knightmare of kmquake2. This major
 * rewrite of the original g_save.c is much more robust
 * and portable since it doesn't use any function pointers.
 *
 * Inner workings:
 * When the game is saved all function pointers are
 * translated into human readable function definition strings.
 * The same way all mmove_t pointers are translated. This
 * human readable strings are then written into the file.
 * At game load the human readable strings are retranslated
 * into the actual function pointers and struct pointers. The
 * pointers are generated at each compilation / start of the
 * client, thus the pointers are always correct.
 *
 * Limitations:
 * While savegames survive recompilations of the game source
 * and bigger changes in the source, there are some limitation
 * which a nearly impossible to fix without a object orientated
 * rewrite of the game.
 *  - If functions or mmove_t structs that a referencenced
 *    inside savegames are added or removed (e.g. the files
 *    in tables/ are altered) the load functions cannot
 *    reconnect all pointers and thus not restore the game.
 *  - If the operating system is changed internal structures
 *    may change in an unrepairable way.
 *  - If the architecture is changed pointer length and
 *    other internal datastructures change in an
 *    incompatible way.
 *  - If the edict_t struct is changed, savegames
 *    will break.
 * This is not so bad as it looks since functions and
 * struct won't be added and edict_t won't be changed
 * if no big, sweeping changes are done. The operating
 * system and architecture are in the hands of the user.
 */

static void
WriteClient(FILE *f, const gclient_t *client)
{
	gclient_t temp;

	/* all of the ints, floats, and vectors stay as they are */
	temp = *client;

	WriteStruct(f, client, &temp, &sd_client);
}

static void
WriteGameLocals(FILE *f, qboolean autosave)
{
	game_locals_t temp;

	temp = game;

	temp.autosaved = autosave;
	temp.clients = NULL;
	temp.maxclients = 0;
	temp.maxentities = 0;
	temp.num_items = 0;

	WriteStruct(f, &game, &temp, &sd_game);
}

void
WriteGame_V5(FILE *f, qboolean autosave)
{
	int i;

	WriteGameLocals(f, autosave);

	if (!autosave)
	{
		SaveClientData();
	}

	for (i = 0; i < game.maxclients; i++)
	{
		WriteClient(f, &game.clients[i]);
	}

	fclose(f);
}

/*
 * Write level
 */

static void
WriteEdict(FILE *f, const edict_t *ent)
{
	edict_t temp;

	/* all of the ints, floats, and vectors stay as they are */
	temp = *ent;
	temp.client = NULL;

	WriteStruct(f, ent, &temp, &sd_ent);
}

static void
WriteLevelLocals(FILE *f)
{
	level_locals_t temp;

	/* all of the ints, floats, and vectors stay as they are */
	temp = level;

	WriteStruct(f, &level, &temp, &sd_level);
}

void
WriteLevel_V5(FILE *f)
{
	int i;

	i = sizeof(edict_t);
	sg_fwrite(&i, sizeof(i), f);

	WriteLevelLocals(f);

	/* write out all the entities */
	for (i = 0; i < globals.num_edicts; i++)
	{
		edict_t *ent = &g_edicts[i];

		if (!ent->inuse)
		{
			continue;
		}

		sg_fwrite(&i, sizeof(i), f);
		WriteEdict(f, ent);
	}

	i = -1;
	sg_fwrite(&i, sizeof(i), f);

	fclose(f);
}

/*
 * Read game
 */

static void
SanitizeClientStruct(gclient_ot *cl)
{
	client_persistant_ot *p;

	p = &cl->pers;
	p->userinfo[sizeof(p->userinfo) - 1] = 0;
	p->netname[sizeof(p->netname) - 1] = 0;

	p = &cl->resp.coop_respawn;
	p->userinfo[sizeof(p->userinfo) - 1] = 0;
	p->netname[sizeof(p->netname) - 1] = 0;

	cl->flood_whenhead = 0;
}

static void
ReadClient(FILE *f, gclient_t *client, short save_ver)
{
	gclient_ot o_client;

	ReadStruct(f, &o_client, &sd_client, save_ver);
	SanitizeClientStruct(&o_client);
	Datafix_GClient(&o_client, client);

	ValidateSelectedItem(client);
	client->ammo_index = GetWeaponAmmoIndex(client->pers.weapon);

	if (save_ver < 3)
	{
		InitClientResp(client);
	}
}

static void
SanitizeGameStruct(game_locals_ot *o_game)
{
	/* these values are set by InitAllocations later */
	o_game->clients = NULL;
	o_game->maxclients = 0;
	o_game->maxentities = 0;

	/* ensure inline strings are null terminated */
	o_game->helpmessage1[sizeof(o_game->helpmessage1) - 1] = 0;
	o_game->helpmessage2[sizeof(o_game->helpmessage2) - 1] = 0;
	o_game->spawnpoint[sizeof(o_game->spawnpoint) - 1] = 0;

	/* no longer using this field for security and stability reasons */
	o_game->num_items = 0;
}

void
ReadGame_V5(FILE *f, short save_ver)
{
	game_locals_ot o_game;
	int i;

	ReadStruct(f, &o_game, &sd_game, save_ver);
	SanitizeGameStruct(&o_game);

	memset(&game, 0, sizeof(game));
	Datafix_GameLocals(&o_game, &game);

	/* initialize entities and clients arrays */
	InitAllocations();

	for (i = 0; i < game.maxclients; i++)
	{
		ReadClient(f, &game.clients[i], save_ver);
	}

	fclose(f);
}

/*
 * Read level
 */

static void
SanitizeLevelStruct(level_locals_ot *o_level)
{
	/* ensure inline strings are null terminated */
	o_level->level_name[sizeof(o_level->level_name) - 1] = 0;
	o_level->mapname[sizeof(o_level->mapname) - 1] = 0;
	o_level->nextmap[sizeof(o_level->nextmap) - 1] = 0;

	o_level->pic_health = gi.imageindex("i_health");

	o_level->body_que %= BODY_QUEUE_SIZE;
}

void
ReadLevel_V5(FILE *f)
{
	level_locals_ot o_level;
	int i;

	gi.FreeTags(TAG_LEVEL);

	memset(g_edicts, 0, game.maxentities * sizeof(g_edicts[0]));
	globals.num_edicts = maxclients->value + 1;

	sg_fread(&i, sizeof(i), f);
	if (i != sizeof(edict_ot))
	{
		fclose(f);
		gi.error("%s: mismatched edict size", __func__);
		return;
	}

	ReadStruct(f, &o_level, &sd_level, 0);
	SanitizeLevelStruct(&o_level);

	memset(&level, 0, sizeof(level));
	Datafix_LevelLocals(&o_level, &level);

	while (1)
	{
		edict_ot o_edict;
		edict_t *e;
		int entnum;

		sg_fread(&entnum, sizeof(entnum), f);

		if ((entnum < -1) || (entnum >= game.maxentities))
		{
			fclose(f);
			gi.error("%s: entnum out of bounds: %d", __func__, entnum);
		}

		if (entnum == -1)
		{
			break;
		}

		if (entnum >= globals.num_edicts)
		{
			globals.num_edicts = entnum + 1;
		}

		e = &g_edicts[entnum];
		ReadStruct(f, &o_edict, &sd_ent, 0);
		Datafix_Edict(&o_edict, e);

		/* sanitize certain field values */
		e->client = NULL;
		e->inuse = true;
		e->s.number = e - g_edicts;

		if (!e->classname)
		{
			e->classname = "noclass";
		}

		/* let the server rebuild world links for this ent */
		memset(&e->area, 0, sizeof(e->area));
		gi.linkentity(e);
	}

	fclose(f);
}
