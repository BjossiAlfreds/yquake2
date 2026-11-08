
#include "../../header/local.h"
#include "fields.h"
#include "structdefs.h"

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
WriteLevel_V5(const char *filename)
{
	FILE *f;
	int i;

	f = Q_fopen(filename, "wb");

	if (!f)
	{
		gi.error("%s: Couldn't open %s", __func__, filename);
		return;
	}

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
SanitizeClientStruct(gclient_t *cl)
{
	client_persistant_t *p;

	p = &cl->pers;
	p->userinfo[sizeof(p->userinfo) - 1] = 0;
	p->netname[sizeof(p->netname) - 1] = 0;

	p = &cl->resp.coop_respawn;
	p->userinfo[sizeof(p->userinfo) - 1] = 0;
	p->netname[sizeof(p->netname) - 1] = 0;

	ValidateSelectedItem(cl);
	cl->ammo_index = GetWeaponAmmoIndex(cl->pers.weapon);
	cl->flood_whenhead = 0;
}

static void
ReadClient(FILE *f, gclient_t *client, short save_ver)
{
	ReadStruct(f, client, &sd_client, save_ver);
	SanitizeClientStruct(client);

	if (save_ver < 3)
	{
		InitClientResp(client);
	}
}

static void
SanitizeGameStruct(void)
{
	/* these values are set by InitAllocations later */
	game.clients = NULL;
	game.maxclients = 0;
	game.maxentities = 0;

	/* ensure inline strings are null terminated */
	game.helpmessage1[sizeof(game.helpmessage1) - 1] = 0;
	game.helpmessage2[sizeof(game.helpmessage2) - 1] = 0;
	game.spawnpoint[sizeof(game.spawnpoint) - 1] = 0;

	/* no longer using this field for security and stability reasons */
	game.num_items = 0;
}

void
ReadGame_V5(FILE *f, short save_ver)
{
	int i;

	ReadStruct(f, &game, &sd_game, save_ver);
	SanitizeGameStruct();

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
SanitizeLevelStruct(void)
{
	/* ensure inline strings are null terminated */
	level.level_name[sizeof(level.level_name) - 1] = 0;
	level.mapname[sizeof(level.mapname) - 1] = 0;
	level.nextmap[sizeof(level.nextmap) - 1] = 0;

	level.pic_health = gi.imageindex("i_health");

	level.body_que %= BODY_QUEUE_SIZE;
}

void
ReadLevel_V5(const char *filename)
{
	FILE *f;
	int i;

	f = Q_fopen(filename, "rb");

	if (!f)
	{
		gi.error("%s: Couldn't open %s", __func__, filename);
		return;
	}

	gi.FreeTags(TAG_LEVEL);

	memset(g_edicts, 0, game.maxentities * sizeof(g_edicts[0]));
	globals.num_edicts = maxclients->value + 1;

	sg_fread(&i, sizeof(i), f);
	if (i != sizeof(edict_t))
	{
		fclose(f);
		gi.error("%s: mismatched edict size", __func__);
		return;
	}

	ReadStruct(f, &level, &sd_level, 0);
	SanitizeLevelStruct();

	while (1)
	{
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
		ReadStruct(f, e, &sd_ent, 0);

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
