#pragma once
#include "../hooks/hooks.h"
#include "../sdk/source-sdk/math/vector.h"


struct m9k_info
{
	float       damage;
	const char* ammo;
	int         max_ricochet;
	int         max_penetration;
	bool        penetration;
	bool        ricochet;
};

struct swb_info
{
	double pen_str;
	double pen_mod;
};

namespace lua_utilities
{
	std::string get_name(c_base_entity* entity);
	std::string get_user_group(c_base_entity* entity);

	std::string get_rank_table_name(c_base_entity* entity);
	std::string get_rp_jobs_list(int team);
	ImVec4 get_rp_jobs_col(int team);
	int get_job_without_disguise(c_base_entity* entity);

	std::string get_team_name(c_base_entity* entity);
	ImVec4 get_team_col(c_base_entity* entity);
	int get_armor(c_base_entity* entity);
	std::string get_weapon_print_name(c_base_combat_weapon* weapon);
	std::string get_weapon_base(c_base_combat_weapon* weapon);

	float get_m9k_spread(c_user_cmd* cmd, c_base_combat_weapon* weapon);
	float get_ptp_spread(c_base_combat_weapon* weapon);
	float get_weapon_max_spread_inc(c_base_combat_weapon* weapon);
	float get_weapon_cur_cone(c_base_combat_weapon* weapon);
	float get_tfa_spread(c_base_combat_weapon* weapon);
	std::pair<float, float> get_tfa_deviation(c_base_combat_weapon* weapon, float cone);
	float get_arccw_spread(c_base_combat_weapon* weapon);
	float get_tacrp_spread(c_base_combat_weapon* weapon);

	bool is_tfa_weapon(c_base_combat_weapon* weapon);
	bool is_arccw_weapon(c_base_combat_weapon* weapon);
	bool is_tacrp_weapon(c_base_combat_weapon* weapon);

	int get_arccw_burst_count(c_base_combat_weapon* weapon);
	void sync_arccw_seed(c_base_combat_weapon* weapon, int command_number);

	bool build_m9k_info(c_base_combat_weapon* weapon, m9k_info& info);
	bool build_swb_info(c_base_combat_weapon* weapon, swb_info& info);

	std::string language_get_phrase(const std::string& phrase);
	void random_seed(float seed);
	float rand(float min, float max);

	c_vector dbg_get_muzzle_pos(c_base_combat_weapon* weapon);
	q_angle dbg_get_muzzle_ang(c_base_combat_weapon* weapon);
	int lookup_bone(c_base_entity* entity, const char* bone_name);
	std::pair<c_vector, q_angle> local_to_world(c_vector& localPos, q_angle& localAng, c_vector& originPos, q_angle& originAng);
}