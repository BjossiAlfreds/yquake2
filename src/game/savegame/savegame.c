/*
 * Copyright (C) 1997-2001 Id Software, Inc.
 * Copyright (C) 2011 Knightmare
 * Copyright (C) 2011 Yamagi Burmeister
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or (at
 * your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 *
 * See the GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA
 * 02111-1307, USA.
 *
 * =======================================================================
 *
 * The savegame system.
 *
 * =======================================================================
 */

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

#include "../../common/header/common.h" // YQ2ARCH
#include "../header/local.h"
#include "serialize_v5/serialize_v5.h"
#include "serialize_v5/fields.h"
#include "serialize_v6/serialize_v6.h"
#include "savegame.h"

/*
 * When ever the savegame version is changed, q2 will refuse to
 * load older savegames. This should be bumped if the files
 * in tables/ are changed, otherwise strange things may happen.
 */
#define SAVEGAMEVER "YQ2-6"

#ifndef BUILD_DATE
#define BUILD_DATE __DATE__
#endif

/*
 * This macros are used to prohibit loading of savegames
 * created on other systems or architectures. This will
 * crash q2 in spectacular ways
 */
#ifndef YQ2OSTYPE
#error YQ2OSTYPE should be defined by the build system
#endif

#ifndef YQ2ARCH
#error YQ2ARCH should be defined by the build system
#endif

/*
 * Older operating system and architecture detection
 * macros, implemented by savegame version YQ2-1.
 */
#if defined(__APPLE__)
#define OSTYPE_1 "MacOS X"
#elif defined(__FreeBSD__)
#define OSTYPE_1 "FreeBSD"
#elif defined(__OpenBSD__)
#define OSTYPE_1 "OpenBSD"
#elif defined(__linux__)
 #define OSTYPE_1 "Linux"
#elif defined(_WIN32)
 #define OSTYPE_1 "Windows"
#else
 #define OSTYPE_1 "Unknown"
#endif

#if defined(__i386__)
#define ARCH_1 "i386"
#elif defined(__x86_64__)
#define ARCH_1 "amd64"
#elif defined(__sparc__)
#define ARCH_1 "sparc64"
#elif defined(__ia64__)
 #define ARCH_1 "ia64"
#else
 #define ARCH_1 "unknown"
#endif

/* ========================================================= */

void
InitAllocations(void)
{
	int num_c = maxclients->value;
	int num_e = maxentities->value;

	if (num_c < 1)
	{
		num_c = 1;
		gi.cvar_forceset("maxclients", "1");
	}

	if (num_e < (num_c + 1))
	{
		num_e = num_c + 1;
		gi.cvar_forceset("maxentities", va("%d", num_c + 1));
	}

	g_edicts = gi.TagMalloc (num_e * sizeof(g_edicts[0]), TAG_GAME);
	game.maxentities = num_e;

	globals.edicts = g_edicts;
	globals.num_edicts = num_c + 1;
	globals.max_edicts = num_e;

	game.clients = gi.TagMalloc (num_c * sizeof(game.clients[0]), TAG_GAME);
	game.maxclients = num_c;
}

/*
 * This will be called when the dll is first loaded,
 * which only happens when a new game is started or
 * a save game is loaded.
 */
void
InitGame(void)
{
	gi.dprintf("Game is starting up.\n");
	gi.dprintf("Game is %s built on %s.\n", GAMEVERSION, BUILD_DATE);

	gun_x = gi.cvar("gun_x", "0", 0);
	gun_y = gi.cvar("gun_y", "0", 0);
	gun_z = gi.cvar("gun_z", "0", 0);
	sv_rollspeed = gi.cvar("sv_rollspeed", "200", 0);
	sv_rollangle = gi.cvar("sv_rollangle", "2", 0);
	sv_maxvelocity = gi.cvar("sv_maxvelocity", "2000", 0);
	sv_gravity = gi.cvar("sv_gravity", "800", 0);

	/* noset vars */
	dedicated = gi.cvar("dedicated", "0", CVAR_NOSET);

	/* latched vars */
	sv_cheats = gi.cvar("cheats", "0", CVAR_SERVERINFO | CVAR_LATCH);
	gi.cvar("gamename", GAMEVERSION, CVAR_SERVERINFO | CVAR_LATCH);
	gi.cvar("gamedate", BUILD_DATE, CVAR_SERVERINFO | CVAR_LATCH);
	maxclients = gi.cvar("maxclients", "4", CVAR_SERVERINFO | CVAR_LATCH);
	maxspectators = gi.cvar("maxspectators", "4", CVAR_SERVERINFO);
	deathmatch = gi.cvar("deathmatch", "0", CVAR_LATCH);
	coop = gi.cvar("coop", "0", CVAR_LATCH);
	coop_pickup_weapons = gi.cvar("coop_pickup_weapons", "1", CVAR_ARCHIVE);
	coop_elevator_delay = gi.cvar("coop_elevator_delay", "1.0", CVAR_ARCHIVE);
	skill = gi.cvar("skill", "1", CVAR_LATCH);
	maxentities = gi.cvar("maxentities", "1024", CVAR_LATCH);
	g_footsteps = gi.cvar("g_footsteps", "1", CVAR_ARCHIVE);
	g_monsterfootsteps = gi.cvar("g_monsterfootsteps", "0", CVAR_ARCHIVE);
	g_fix_triggered = gi.cvar ("g_fix_triggered", "0", 0);
	g_commanderbody_nogod = gi.cvar("g_commanderbody_nogod", "0", CVAR_ARCHIVE);

	/* change anytime vars */
	dmflags = gi.cvar("dmflags", "0", CVAR_SERVERINFO);
	fraglimit = gi.cvar("fraglimit", "0", CVAR_SERVERINFO);
	timelimit = gi.cvar("timelimit", "0", CVAR_SERVERINFO);
	password = gi.cvar("password", "", CVAR_USERINFO);
	spectator_password = gi.cvar("spectator_password", "", CVAR_USERINFO);
	needpass = gi.cvar("needpass", "0", CVAR_SERVERINFO);
	filterban = gi.cvar("filterban", "1", 0);
	g_select_empty = gi.cvar("g_select_empty", "0", CVAR_ARCHIVE);
	run_pitch = gi.cvar("run_pitch", "0.002", 0);
	run_roll = gi.cvar("run_roll", "0.005", 0);
	bob_up = gi.cvar("bob_up", "0.005", 0);
	bob_pitch = gi.cvar("bob_pitch", "0.002", 0);
	bob_roll = gi.cvar("bob_roll", "0.002", 0);

	/* flood control */
	flood_msgs = gi.cvar("flood_msgs", "4", 0);
	flood_persecond = gi.cvar("flood_persecond", "4", 0);
	flood_waitdelay = gi.cvar("flood_waitdelay", "10", 0);

	/* dm map list */
	sv_maplist = gi.cvar("sv_maplist", "", 0);

	/* others */
	aimfix = gi.cvar("aimfix", "0", CVAR_ARCHIVE);
	g_machinegun_norecoil = gi.cvar("g_machinegun_norecoil", "0", CVAR_ARCHIVE);
	g_quick_weap = gi.cvar("g_quick_weap", "1", CVAR_ARCHIVE);
	g_swap_speed = gi.cvar("g_swap_speed", "1", CVAR_ARCHIVE);

	memset(&game, 0, sizeof(game));

	InitItems();

	/* initialize entities and clients arrays */
	InitAllocations();
}

/* ========================================================= */

/*
 * Writes the game struct into
 * a file. This is called whenever
 * the game goes to a new level or
 * the user saves the game. The saved
 * information consists of:
 * - cross level data
 * - client states
 * - help computer info
 */
static void
WriteSaveHeader(FILE *f)
{
	savegameHeader_t sv;

	memset(&sv, 0, sizeof(sv));

	Q_strlcpy(sv.ver, SAVEGAMEVER, sizeof(sv.ver) - 1);
	Q_strlcpy(sv.game, GAMEVERSION, sizeof(sv.game) - 1);
	Q_strlcpy(sv.os, YQ2OSTYPE, sizeof(sv.os) - 1);
	Q_strlcpy(sv.arch, YQ2ARCH, sizeof(sv.arch) - 1);

	sg_fwrite(&sv, sizeof(sv), f);
}

void
WriteGame(const char *filename, qboolean autosave)
{
	FILE *f = Q_fopen(filename, "wb");

	if (!f)
	{
		gi.error("%s: Couldn't open %s", __func__, filename);
		return;
	}

	if (!autosave)
	{
		SaveClientData();
	}

	WriteSaveHeader(f);

	if (!WriteGame_V6(f, autosave))
	{
		gi.error("%s: Write error", __func__);
	}
}

/*
 * Read the game structs from
 * a file. Called when ever a
 * savegames is loaded.
 */
static short
GetSaveVersion(const char *ver)
{
	int i;

	static const struct {
		const char* verstr;
		int vernum;
	} version_mappings[] = {
		{"YQ2-1", 1},
		{"YQ2-2", 2},
		{"YQ2-3", 3},
		{"YQ2-4", 4},
		{"YQ2-5", 5},
		{"YQ2-6", 6}
	};

	for (i=0; i < ARRLEN(version_mappings); ++i)
	{
		if (strcmp(version_mappings[i].verstr, ver) == 0)
		{
			return version_mappings[i].vernum;
		}
	}

	return 0;
}

static const char *
CheckSaveCompatibility(const savegameHeader_t *sv, short save_ver)
{
	/* v6 uses a platform-independent serializer */
	if (save_ver >= 6)
	{
		return NULL;
	}

	if (save_ver == 0) // not found in mappings table
	{
		return "Savegame from an incompatible version.";
	}

	if (save_ver == 1)
	{
		if (strcmp(sv->game, GAMEVERSION) != 0)
		{
			return "Savegame from another game.so.";
		}

		if (strcmp(sv->os, OSTYPE_1) != 0)
		{
			return "Savegame from another os.";
		}

#ifdef _WIN32
		/* Windows was forced to i386 */
		if (strcmp(sv->arch, "i386") != 0)
		{
			return "Savegame from another architecture.";
		}
#else
		if (strcmp(sv->arch, ARCH_1) != 0)
		{
			return "Savegame from another architecture.";
		}
#endif
	}
	else // all newer savegame versions
	{
		if (strcmp(sv->game, GAMEVERSION) != 0)
		{
			return "Savegame from another game.so.";
		}

		if (strcmp(sv->os, YQ2OSTYPE) != 0)
		{
			return "Savegame from another os.";
		}

		if (strcmp(sv->arch, YQ2ARCH) != 0)
		{
#if defined(_WIN32) && (defined(__i386__) || defined(_M_IX86))
			// before savegame version "YQ2-4" (and after version 1),
			// the official Win32 binaries accidentally had the YQ2ARCH "AMD64"
			// instead of "i386" set due to a bug in the Makefile.
			// This quirk allows loading those savegames anyway
			if (save_ver >= 4 || strcmp(sv->arch, "AMD64") != 0)
#endif
			{
				return "Savegame from another architecture.";
			}
		}
	}

	return NULL;
}

void
ReadGame(const char *filename)
{
	savegameHeader_t sv;
	FILE *f;
	const char *errmsg;
	short save_ver;

	gi.FreeTags(TAG_GAME);

	f = Q_fopen(filename, "rb");

	if (!f)
	{
		gi.error("%s: Couldn't open %s", __func__, filename);
		return;
	}

	/* Sanity checks */
	sg_fread(&sv, sizeof(sv), f);
	sv.ver[sizeof(sv.ver) - 1] = 0;
	sv.game[sizeof(sv.game) - 1] = 0;
	sv.os[sizeof(sv.os) - 1] = 0;
	sv.arch[sizeof(sv.arch) - 1] = 0;

	save_ver = GetSaveVersion(sv.ver);
	errmsg = CheckSaveCompatibility(&sv, save_ver);
	if (errmsg)
	{
		fclose(f);
		gi.error("%s", errmsg);
		return;
	}

	if (save_ver >= 6)
	{
		if (!ReadGame_V6(f))
		{
			gi.error("%s: Read error", __func__);
			return;
		}
	}
	else
	{
		ReadGame_V5(f, save_ver);
	}
}

/* ========================================================== */

void
WriteLevel(const char *filename)
{
	FILE *f;
	saveVersion_t sv;

	f = Q_fopen(filename, "wb");
	if (!f)
	{
		gi.error("%s: Couldn't open %s", __func__, filename);
		return;
	}

	memset(sv, 0, sizeof(sv));
	Q_strlcpy(sv, SAVEGAMEVER, sizeof(sv));
	if (fwrite(sv, sizeof(sv), 1, f) != 1)
	{
		gi.error("%s: Write error", __func__);
		return;
	}

	if (!WriteLevel_V6(f))
	{
		gi.error("%s: Write error", __func__);
	}
}

/* ========================================================== */

static int
DetectV6Save(FILE *f)
{
	saveVersion_t sv;

	if (fread(sv, sizeof(sv), 1, f) != 1)
	{
		return 0;
	}

	sv[sizeof(sv) - 1] = '\0';

	/* no header means old YQ2 save */
	if (strncmp(sv, "YQ2-", 4))
	{
		if (fseek(f, -sizeof(sv), SEEK_CUR))
		{
			return 0;
		}

		return 1;
	}

	return 2;
}

/*
 * Reads a level back into the memory.
 * SpawnEntities were already called
 * in the same way when the level was
 * saved. All world links were cleared
 * before this function was called. When
 * this function is called, no clients
 * are connected to the server.
 */
void
ReadLevel(const char *filename)
{
	FILE *f;
	edict_t *ent;
	int i, ret;

	f = Q_fopen(filename, "rb");
	if (!f)
	{
		gi.error("%s: Couldn't open %s", __func__, filename);
		return;
	}

	ret = DetectV6Save(f);
	if (!ret)
	{
		fclose(f);
		gi.error("%s: Read error", __func__);
		return;
	}

	if (ret == 2)
	{
		if (!ReadLevel_V6(f))
		{
			gi.error("%s: Read error", __func__);
			return;
		}
	}
	else
	{
		ReadLevel_V5(f);
	}

	for (i = 0; i < game.maxclients; i++)
	{
		ent = &g_edicts[i + 1];

		ent->client = game.clients + i;
		ent->client->pers.connected = false;
	}

	/* do any load time things at this point */
	for (i = 0; i < globals.num_edicts; i++)
	{
		ent = &g_edicts[i];

		if (!ent->inuse)
		{
			continue;
		}

		/* fire any cross-level triggers */
		if (ent->classname &&
			strcmp(ent->classname, "target_crosslevel_target") == 0)
		{
			ent->nextthink = level.time + ent->delay;
		}
	}
}
