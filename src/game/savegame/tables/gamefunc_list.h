/*
 * Copyright (C) 1997-2001 Id Software, Inc.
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
 * Functionpointers to every function in the game.so.
 *
 * =======================================================================
 */
static const fnlist_entry_t fnentries_die[] =
{
	{"button_killed", (fnvoid)button_killed},
	{"door_killed", (fnvoid)door_killed},
	{"door_secret_die", (fnvoid)door_secret_die},
	{"gib_die", (fnvoid)gib_die},
	{"debris_die", (fnvoid)debris_die},
	{"func_explosive_explode", (fnvoid)func_explosive_explode},
	{"barrel_delay", (fnvoid)barrel_delay},
	{"commander_body_die", (fnvoid)commander_body_die},
	{"misc_deadsoldier_die", (fnvoid)misc_deadsoldier_die},
	{"turret_driver_die", (fnvoid)turret_driver_die},
	{"berserk_die", (fnvoid)berserk_die},
	{"boss2_die", (fnvoid)boss2_die},
	{"jorg_die", (fnvoid)jorg_die},
	{"makron_torso_die", (fnvoid)makron_torso_die},
	{"makron_die", (fnvoid)makron_die},
	{"brain_die", (fnvoid)brain_die},
	{"chick_die", (fnvoid)chick_die},
	{"flipper_die", (fnvoid)flipper_die},
	{"floater_die", (fnvoid)floater_die},
	{"flyer_die", (fnvoid)flyer_die},
	{"gladiator_die", (fnvoid)gladiator_die},
	{"gunner_die", (fnvoid)gunner_die},
	{"hover_die", (fnvoid)hover_die},
	{"infantry_die", (fnvoid)infantry_die},
	{"insane_die", (fnvoid)insane_die},
	{"medic_die", (fnvoid)medic_die},
	{"mutant_die", (fnvoid)mutant_die},
	{"parasite_die", (fnvoid)parasite_die},
	{"soldier_die", (fnvoid)soldier_die},
	{"supertank_die", (fnvoid)supertank_die},
	{"tank_die", (fnvoid)tank_die},
	{"body_die", (fnvoid)body_die},
	{"player_die", (fnvoid)player_die},
};
const functionList_t fnlist_die =
{
	"die",
	fnentries_die, ARREND(fnentries_die),
};

static const fnlist_entry_t fnentries_pain[] =
{
	{"berserk_pain", (fnvoid)berserk_pain},
	{"boss2_pain", (fnvoid)boss2_pain},
	{"jorg_pain", (fnvoid)jorg_pain},
	{"makron_pain", (fnvoid)makron_pain},
	{"brain_pain", (fnvoid)brain_pain},
	{"chick_pain", (fnvoid)chick_pain},
	{"flipper_pain", (fnvoid)flipper_pain},
	{"floater_pain", (fnvoid)floater_pain},
	{"flyer_pain", (fnvoid)flyer_pain},
	{"gladiator_pain", (fnvoid)gladiator_pain},
	{"gunner_pain", (fnvoid)gunner_pain},
	{"hover_pain", (fnvoid)hover_pain},
	{"infantry_pain", (fnvoid)infantry_pain},
	{"insane_pain", (fnvoid)insane_pain},
	{"medic_pain", (fnvoid)medic_pain},
	{"mutant_pain", (fnvoid)mutant_pain},
	{"parasite_pain", (fnvoid)parasite_pain},
	{"soldier_pain", (fnvoid)soldier_pain},
	{"supertank_pain", (fnvoid)supertank_pain},
	{"tank_pain", (fnvoid)tank_pain},
	{"player_pain", (fnvoid)player_pain},
};
const functionList_t fnlist_pain =
{
	"pain",
	fnentries_pain, ARREND(fnentries_pain),
};

static const fnlist_entry_t fnentries_prethink[] =
{
	{"misc_blackhole_transparent", (fnvoid)misc_blackhole_transparent},
	{"misc_viper_bomb_prethink", (fnvoid)misc_viper_bomb_prethink},
};
const functionList_t fnlist_prethink =
{
	"prethink",
	fnentries_prethink, ARREND(fnentries_prethink),
};

static const fnlist_entry_t fnentries_think[] =
{
	{"Move_Done", (fnvoid)Move_Done},
	{"Move_Final", (fnvoid)Move_Final},
	{"Move_Begin", (fnvoid)Move_Begin},
	{"Think_AccelMove", (fnvoid)Think_AccelMove},
	{"AngleMove_Done", (fnvoid)AngleMove_Done},
	{"AngleMove_Final", (fnvoid)AngleMove_Final},
	{"AngleMove_Begin", (fnvoid)AngleMove_Begin},
	{"plat_go_down", (fnvoid)plat_go_down},
	{"wait_and_change_think", (fnvoid)wait_and_change_think},
	{"button_return", (fnvoid)button_return},
	{"door_go_down", (fnvoid)door_go_down},
	{"Think_CalcMoveSpeed", (fnvoid)Think_CalcMoveSpeed},
	{"Think_SpawnDoorTrigger", (fnvoid)Think_SpawnDoorTrigger},
	{"train_next", (fnvoid)train_next},
	{"func_train_find", (fnvoid)func_train_find},
	{"trigger_elevator_init", (fnvoid)trigger_elevator_init},
	{"func_timer_think", (fnvoid)func_timer_think},
	{"door_secret_move2", (fnvoid)door_secret_move2},
	{"door_secret_move4", (fnvoid)door_secret_move4},
	{"door_secret_move6", (fnvoid)door_secret_move6},
	{"G_FreeEdict", (fnvoid)G_FreeEdict},
	{"DoRespawn", (fnvoid)DoRespawn},
	{"MegaHealth_think", (fnvoid)MegaHealth_think},
	{"drop_make_touchable", (fnvoid)drop_make_touchable},
	{"droptofloor", (fnvoid)droptofloor},
	{"gib_think", (fnvoid)gib_think},
	{"TH_viewthing", (fnvoid)TH_viewthing},
	{"func_object_release", (fnvoid)func_object_release},
	{"barrel_explode", (fnvoid)barrel_explode},
	{"M_droptofloor", (fnvoid)M_droptofloor},
	{"misc_blackhole_think", (fnvoid)misc_blackhole_think},
	{"misc_eastertank_think", (fnvoid)misc_eastertank_think},
	{"misc_easterchick_think", (fnvoid)misc_easterchick_think},
	{"misc_easterchick2_think", (fnvoid)misc_easterchick2_think},
	{"commander_body_think", (fnvoid)commander_body_think},
	{"commander_body_drop", (fnvoid)commander_body_drop},
	{"misc_banner_think", (fnvoid)misc_banner_think},
	{"misc_satellite_dish_think", (fnvoid)misc_satellite_dish_think},
	{"func_clock_think", (fnvoid)func_clock_think},
	{"M_FliesOff", (fnvoid)M_FliesOff},
	{"M_FliesOn", (fnvoid)M_FliesOn},
	{"monster_triggered_spawn", (fnvoid)monster_triggered_spawn},
	{"monster_think", (fnvoid)monster_think},
	{"walkmonster_start_go", (fnvoid)walkmonster_start_go},
	{"flymonster_start_go", (fnvoid)flymonster_start_go},
	{"swimmonster_start_go", (fnvoid)swimmonster_start_go},
	{"Target_Help_Think", (fnvoid)Target_Help_Think},
	{"target_explosion_explode", (fnvoid)target_explosion_explode},
	{"target_crosslevel_target_think", (fnvoid)target_crosslevel_target_think},
	{"target_laser_think", (fnvoid)target_laser_think},
	{"target_laser_start", (fnvoid)target_laser_start},
	{"target_lightramp_think", (fnvoid)target_lightramp_think},
	{"target_earthquake_think", (fnvoid)target_earthquake_think},
	{"multi_wait", (fnvoid)multi_wait},
	{"turret_breach_think", (fnvoid)turret_breach_think},
	{"turret_breach_finish_init", (fnvoid)turret_breach_finish_init},
	{"turret_driver_think", (fnvoid)turret_driver_think},
	{"turret_driver_link", (fnvoid)turret_driver_link},
	{"Think_Delay", (fnvoid)Think_Delay},
	{"Grenade_Explode", (fnvoid)Grenade_Explode},
	{"bfg_explode", (fnvoid)bfg_explode},
	{"bfg_think", (fnvoid)bfg_think},
	{"Think_Boss3Stand", (fnvoid)Think_Boss3Stand},
	{"makron_torso_think", (fnvoid)makron_torso_think},
	{"MakronSpawn", (fnvoid)MakronSpawn},
	{"hover_deadthink", (fnvoid)hover_deadthink},
	{"BossExplode", (fnvoid)BossExplode},
	{"SP_CreateUnnamedSpawn", (fnvoid)SP_CreateUnnamedSpawn},
	{"SP_CreateCoopSpots", (fnvoid)SP_CreateCoopSpots},
	{"SP_FixCoopSpots", (fnvoid)SP_FixCoopSpots},
};
const functionList_t fnlist_think =
{
	"think",
	fnentries_think, ARREND(fnentries_think),
};

static const fnlist_entry_t fnentries_touch[] =
{
	{"Touch_Plat_Center", (fnvoid)Touch_Plat_Center},
	{"rotating_touch", (fnvoid)rotating_touch},
	{"button_touch", (fnvoid)button_touch},
	{"Touch_DoorTrigger", (fnvoid)Touch_DoorTrigger},
	{"door_touch", (fnvoid)door_touch},
	{"Touch_Item", (fnvoid)Touch_Item},
	{"drop_temp_touch", (fnvoid)drop_temp_touch},
	{"gib_touch", (fnvoid)gib_touch},
	{"path_corner_touch", (fnvoid)path_corner_touch},
	{"point_combat_touch", (fnvoid)point_combat_touch},
	{"func_object_touch", (fnvoid)func_object_touch},
	{"barrel_touch", (fnvoid)barrel_touch},
	{"misc_viper_bomb_touch", (fnvoid)misc_viper_bomb_touch},
	{"teleporter_touch", (fnvoid)teleporter_touch},
	{"Touch_Multi", (fnvoid)Touch_Multi},
	{"trigger_push_touch", (fnvoid)trigger_push_touch},
	{"hurt_touch", (fnvoid)hurt_touch},
	{"trigger_gravity_touch", (fnvoid)trigger_gravity_touch},
	{"trigger_monsterjump_touch", (fnvoid)trigger_monsterjump_touch},
	{"blaster_touch", (fnvoid)blaster_touch},
	{"Grenade_Touch", (fnvoid)Grenade_Touch},
	{"rocket_touch", (fnvoid)rocket_touch},
	{"bfg_touch", (fnvoid)bfg_touch},
	{"mutant_jump_touch", (fnvoid)mutant_jump_touch},
};
const functionList_t fnlist_touch =
{
	"touch",
	fnentries_touch, ARREND(fnentries_touch),
};

static const fnlist_entry_t fnentries_use[] =
{
	{"Use_Plat", (fnvoid)Use_Plat},
	{"rotating_use", (fnvoid)rotating_use},
	{"button_use", (fnvoid)button_use},
	{"door_use", (fnvoid)door_use},
	{"train_use", (fnvoid)train_use},
	{"trigger_elevator_use", (fnvoid)trigger_elevator_use},
	{"func_timer_use", (fnvoid)func_timer_use},
	{"func_conveyor_use", (fnvoid)func_conveyor_use},
	{"door_secret_use", (fnvoid)door_secret_use},
	{"use_killbox", (fnvoid)use_killbox},
	{"Use_Item", (fnvoid)Use_Item},
	{"Use_Areaportal", (fnvoid)Use_Areaportal},
	{"light_use", (fnvoid)light_use},
	{"func_wall_use", (fnvoid)func_wall_use},
	{"func_object_use", (fnvoid)func_object_use},
	{"func_explosive_spawn", (fnvoid)func_explosive_spawn},
	{"func_explosive_use", (fnvoid)func_explosive_use},
	{"misc_blackhole_use", (fnvoid)misc_blackhole_use},
	{"commander_body_use", (fnvoid)commander_body_use},
	{"misc_viper_use", (fnvoid)misc_viper_use},
	{"misc_viper_bomb_use", (fnvoid)misc_viper_bomb_use},
	{"misc_strogg_ship_use", (fnvoid)misc_strogg_ship_use},
	{"misc_satellite_dish_use", (fnvoid)misc_satellite_dish_use},
	{"target_string_use", (fnvoid)target_string_use},
	{"func_clock_use", (fnvoid)func_clock_use},
	{"monster_use", (fnvoid)monster_use},
	{"monster_triggered_spawn_use", (fnvoid)monster_triggered_spawn_use},
	{"Use_Target_Tent", (fnvoid)Use_Target_Tent},
	{"Use_Target_Speaker", (fnvoid)Use_Target_Speaker},
	{"Use_Target_Help", (fnvoid)Use_Target_Help},
	{"use_target_secret", (fnvoid)use_target_secret},
	{"use_target_goal", (fnvoid)use_target_goal},
	{"use_target_explosion", (fnvoid)use_target_explosion},
	{"use_target_changelevel", (fnvoid)use_target_changelevel},
	{"use_target_splash", (fnvoid)use_target_splash},
	{"use_target_spawner", (fnvoid)use_target_spawner},
	{"use_target_blaster", (fnvoid)use_target_blaster},
	{"trigger_crosslevel_trigger_use", (fnvoid)trigger_crosslevel_trigger_use},
	{"target_laser_use", (fnvoid)target_laser_use},
	{"target_lightramp_use", (fnvoid)target_lightramp_use},
	{"target_earthquake_use", (fnvoid)target_earthquake_use},
	{"Use_Multi", (fnvoid)Use_Multi},
	{"trigger_enable", (fnvoid)trigger_enable},
	{"trigger_relay_use", (fnvoid)trigger_relay_use},
	{"trigger_key_use", (fnvoid)trigger_key_use},
	{"trigger_counter_use", (fnvoid)trigger_counter_use},
	{"hurt_use", (fnvoid)hurt_use},
	{"Use_Boss3", (fnvoid)Use_Boss3},
};
const functionList_t fnlist_use =
{
	"use",
	fnentries_use, ARREND(fnentries_use),
};

static const fnlist_entry_t fnentries_blocked[] =
{
	{"plat_blocked", (fnvoid)plat_blocked},
	{"rotating_blocked", (fnvoid)rotating_blocked},
	{"door_blocked", (fnvoid)door_blocked},
	{"train_blocked", (fnvoid)train_blocked},
	{"door_secret_blocked", (fnvoid)door_secret_blocked},
	{"turret_blocked", (fnvoid)turret_blocked},
};
const functionList_t fnlist_blocked =
{
	"blocked",
	fnentries_blocked, ARREND(fnentries_blocked),
};

static const fnlist_entry_t fnentries_mi_stand[] =
{
	{"infantry_stand", (fnvoid)infantry_stand},
	{"berserk_stand", (fnvoid)berserk_stand},
	{"boss2_stand", (fnvoid)boss2_stand},
	{"jorg_stand", (fnvoid)jorg_stand},
	{"makron_stand", (fnvoid)makron_stand},
	{"brain_stand", (fnvoid)brain_stand},
	{"chick_stand", (fnvoid)chick_stand},
	{"flipper_stand", (fnvoid)flipper_stand},
	{"floater_stand", (fnvoid)floater_stand},
	{"flyer_stand", (fnvoid)flyer_stand},
	{"gladiator_stand", (fnvoid)gladiator_stand},
	{"gunner_stand", (fnvoid)gunner_stand},
	{"hover_stand", (fnvoid)hover_stand},
	{"insane_stand", (fnvoid)insane_stand},
	{"medic_stand", (fnvoid)medic_stand},
	{"mutant_stand", (fnvoid)mutant_stand},
	{"parasite_stand", (fnvoid)parasite_stand},
	{"soldier_stand", (fnvoid)soldier_stand},
	{"supertank_stand", (fnvoid)supertank_stand},
	{"tank_stand", (fnvoid)tank_stand},
};
const functionList_t fnlist_mi_stand =
{
	"mi_stand",
	fnentries_mi_stand, ARREND(fnentries_mi_stand),
};

static const fnlist_entry_t fnentries_mi_walk[] =
{
	{"berserk_walk", (fnvoid)berserk_walk},
	{"boss2_walk", (fnvoid)boss2_walk},
	{"jorg_walk", (fnvoid)jorg_walk},
	{"makron_walk", (fnvoid)makron_walk},
	{"brain_walk", (fnvoid)brain_walk},
	{"chick_walk", (fnvoid)chick_walk},
	{"flipper_walk", (fnvoid)flipper_walk},
	{"floater_walk", (fnvoid)floater_walk},
	{"flyer_walk", (fnvoid)flyer_walk},
	{"gladiator_walk", (fnvoid)gladiator_walk},
	{"gunner_walk", (fnvoid)gunner_walk},
	{"hover_walk", (fnvoid)hover_walk},
	{"infantry_walk", (fnvoid)infantry_walk},
	{"insane_walk", (fnvoid)insane_walk},
	{"medic_walk", (fnvoid)medic_walk},
	{"mutant_walk", (fnvoid)mutant_walk},
	{"parasite_start_walk", (fnvoid)parasite_start_walk},
	{"soldier_walk", (fnvoid)soldier_walk},
	{"supertank_walk", (fnvoid)supertank_walk},
	{"tank_walk", (fnvoid)tank_walk},
};
const functionList_t fnlist_mi_walk =
{
	"mi_walk",
	fnentries_mi_walk, ARREND(fnentries_mi_walk),
};

static const fnlist_entry_t fnentries_mi_run[] =
{
	{"berserk_run", (fnvoid)berserk_run},
	{"boss2_run", (fnvoid)boss2_run},
	{"jorg_run", (fnvoid)jorg_run},
	{"makron_run", (fnvoid)makron_run},
	{"brain_run", (fnvoid)brain_run},
	{"chick_run", (fnvoid)chick_run},
	{"flipper_start_run", (fnvoid)flipper_start_run},
	{"floater_run", (fnvoid)floater_run},
	{"flyer_run", (fnvoid)flyer_run},
	{"gladiator_run", (fnvoid)gladiator_run},
	{"gunner_run", (fnvoid)gunner_run},
	{"hover_run", (fnvoid)hover_run},
	{"infantry_run", (fnvoid)infantry_run},
	{"insane_run", (fnvoid)insane_run},
	{"medic_run", (fnvoid)medic_run},
	{"mutant_run", (fnvoid)mutant_run},
	{"parasite_start_run", (fnvoid)parasite_start_run},
	{"soldier_run", (fnvoid)soldier_run},
	{"supertank_run", (fnvoid)supertank_run},
	{"tank_run", (fnvoid)tank_run},
};
const functionList_t fnlist_mi_run =
{
	"mi_run",
	fnentries_mi_run, ARREND(fnentries_mi_run),
};

static const fnlist_entry_t fnentries_mi_melee[] =
{
	{"berserk_melee", (fnvoid)berserk_melee},
	{"brain_melee", (fnvoid)brain_melee},
	{"chick_melee", (fnvoid)chick_melee},
	{"flipper_melee", (fnvoid)flipper_melee},
	{"floater_melee", (fnvoid)floater_melee},
	{"flyer_melee", (fnvoid)flyer_melee},
	{"gladiator_melee", (fnvoid)gladiator_melee},
	{"mutant_melee", (fnvoid)mutant_melee},
};
const functionList_t fnlist_mi_melee =
{
	"mi_melee",
	fnentries_mi_melee, ARREND(fnentries_mi_melee),
};

static const fnlist_entry_t fnentries_mi_attack[] =
{
	{"boss2_attack", (fnvoid)boss2_attack},
	{"jorg_attack", (fnvoid)jorg_attack},
	{"makron_attack", (fnvoid)makron_attack},
	{"chick_attack", (fnvoid)chick_attack},
	{"floater_attack", (fnvoid)floater_attack},
	{"flyer_attack", (fnvoid)flyer_attack},
	{"gladiator_attack", (fnvoid)gladiator_attack},
	{"gunner_attack", (fnvoid)gunner_attack},
	{"hover_start_attack", (fnvoid)hover_start_attack},
	{"infantry_attack", (fnvoid)infantry_attack},
	{"medic_attack", (fnvoid)medic_attack},
	{"mutant_jump", (fnvoid)mutant_jump},
	{"parasite_attack", (fnvoid)parasite_attack},
	{"soldier_attack", (fnvoid)soldier_attack},
	{"supertank_attack", (fnvoid)supertank_attack},
	{"tank_attack", (fnvoid)tank_attack},
};
const functionList_t fnlist_mi_attack =
{
	"mi_attack",
	fnentries_mi_attack, ARREND(fnentries_mi_attack),
};

static const fnlist_entry_t fnentries_mi_checkattack[] =
{
	{"M_CheckAttack", (fnvoid)M_CheckAttack},
	{"Boss2_CheckAttack", (fnvoid)Boss2_CheckAttack},
	{"Jorg_CheckAttack", (fnvoid)Jorg_CheckAttack},
	{"Makron_CheckAttack", (fnvoid)Makron_CheckAttack},
	{"medic_checkattack", (fnvoid)medic_checkattack},
	{"mutant_checkattack", (fnvoid)mutant_checkattack},
};
const functionList_t fnlist_mi_checkattack =
{
	"mi_checkattack",
	fnentries_mi_checkattack, ARREND(fnentries_mi_checkattack),
};

static const fnlist_entry_t fnentries_mi_dodge[] =
{
	{"brain_dodge", (fnvoid)brain_dodge},
	{"chick_dodge", (fnvoid)chick_dodge},
	{"gunner_dodge", (fnvoid)gunner_dodge},
	{"infantry_dodge", (fnvoid)infantry_dodge},
	{"medic_dodge", (fnvoid)medic_dodge},
	{"soldier_dodge", (fnvoid)soldier_dodge},
};
const functionList_t fnlist_mi_dodge =
{
	"mi_dodge",
	fnentries_mi_dodge, ARREND(fnentries_mi_dodge),
};

static const fnlist_entry_t fnentries_mi_idle[] =
{
	{"brain_idle", (fnvoid)brain_idle},
	{"flipper_idle", (fnvoid)flipper_idle},
	{"floater_idle", (fnvoid)floater_idle},
	{"flyer_idle", (fnvoid)flyer_idle},
	{"gladiator_idle", (fnvoid)gladiator_idle},
	{"infantry_fidget", (fnvoid)infantry_fidget},
	{"medic_idle", (fnvoid)medic_idle},
	{"mutant_idle", (fnvoid)mutant_idle},
	{"parasite_idle", (fnvoid)parasite_idle},
	{"tank_idle", (fnvoid)tank_idle},
};
const functionList_t fnlist_mi_idle =
{
	"mi_idle",
	fnentries_mi_idle, ARREND(fnentries_mi_idle),
};

static const fnlist_entry_t fnentries_mi_search[] =
{
	{"berserk_search", (fnvoid)berserk_search},
	{"boss2_search", (fnvoid)boss2_search},
	{"jorg_search", (fnvoid)jorg_search},
	{"brain_search", (fnvoid)brain_search},
	{"chick_search", (fnvoid)chick_search},
	{"flipper_search", (fnvoid)flipper_search},
	{"gladiator_search", (fnvoid)gladiator_search},
	{"gunner_search", (fnvoid)gunner_search},
	{"hover_search", (fnvoid)hover_search},
	{"infantry_search", (fnvoid)infantry_search},
	{"medic_search", (fnvoid)medic_search},
	{"mutant_search", (fnvoid)mutant_search},
	{"parasite_search", (fnvoid)parasite_search},
	{"supertank_search", (fnvoid)supertank_search},
};
const functionList_t fnlist_mi_search =
{
	"mi_search",
	fnentries_mi_search, ARREND(fnentries_mi_search),
};

static const fnlist_entry_t fnentries_mi_sight[] =
{
	{"berserk_sight", (fnvoid)berserk_sight},
	{"brain_sight", (fnvoid)brain_sight},
	{"chick_sight", (fnvoid)chick_sight},
	{"flipper_sight", (fnvoid)flipper_sight},
	{"floater_sight", (fnvoid)floater_sight},
	{"flyer_sight", (fnvoid)flyer_sight},
	{"gladiator_sight", (fnvoid)gladiator_sight},
	{"gunner_sight", (fnvoid)gunner_sight},
	{"hover_sight", (fnvoid)hover_sight},
	{"infantry_sight", (fnvoid)infantry_sight},
	{"medic_sight", (fnvoid)medic_sight},
	{"mutant_sight", (fnvoid)mutant_sight},
	{"parasite_sight", (fnvoid)parasite_sight},
	{"soldier_sight", (fnvoid)soldier_sight},
	{"tank_sight", (fnvoid)tank_sight},
};
const functionList_t fnlist_mi_sight =
{
	"mi_sight",
	fnentries_mi_sight, ARREND(fnentries_mi_sight),
};

static const fnlist_entry_t fnentries_mv_end[] =
{
	{"door_secret_move5", (fnvoid)door_secret_move5},
	{"door_secret_move3", (fnvoid)door_secret_move3},
	{"door_secret_move1", (fnvoid)door_secret_move1},
	{"train_wait", (fnvoid)train_wait},
	{"door_hit_bottom", (fnvoid)door_hit_bottom},
	{"door_hit_top", (fnvoid)door_hit_top},
	{"button_wait", (fnvoid)button_wait},
	{"button_done", (fnvoid)button_done},
	{"plat_go_up", (fnvoid)plat_go_up},
	{"plat_hit_top", (fnvoid)plat_hit_top},
	{"plat_hit_bottom", (fnvoid)plat_hit_bottom},
};
const functionList_t fnlist_mv_end =
{
	"mv_end",
	fnentries_mv_end, ARREND(fnentries_mv_end),
};
