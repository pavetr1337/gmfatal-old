#include "lua_utilities.h"

std::string lua_utilities::get_name(c_base_entity* entity)
{
	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua)
		return "";

	entity->push_entity();

	lua->get_field(-1, xorstr("GetName"));
	if (!lua->is_type(-1, object_type_t::function))
	{
		lua->pop(2);
		return get_rank_table_name(entity);
	}

	lua->push(-2);
	lua->call(1, 1);

	const char* raw_str = lua->get_string(-1);
	std::string value = raw_str ? raw_str : "";
	lua->pop(2);

	return value;
}

std::string lua_utilities::get_user_group(c_base_entity* entity)
{
	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua)
		return "";

	entity->push_entity();

	lua->get_field(-1, xorstr("GetUserGroup"));
	if (!lua->is_type(-1, object_type_t::function))
	{
		lua->pop(2);
		return get_rank_table_name(entity);
	}

	lua->push(-2);
	lua->call(1, 1);

	const char* raw_str = lua->get_string(-1);
	std::string value = raw_str ? raw_str : "";
	lua->pop(2);

	return value;
}

//https://s9.gifyu.com/images/SVyPi.png (RusEliteRp)
std::string lua_utilities::get_rank_table_name(c_base_entity* entity)
{
	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua)
		return "";

	entity->push_entity();

	lua->get_field(-1, xorstr("GetRankTable"));
	if (!lua->is_type(-1, object_type_t::function))
	{
		lua->pop(2);
		return "";
	}

	lua->push(-2);
	lua->call(1, 1);

	lua->get_field(-1, xorstr("NiceName"));
	if (!lua->is_type(-1, object_type_t::string))
	{
		lua->pop(3);
		return "";
	}

	const char* raw_str = lua->get_string(-1);
	std::string value = raw_str ? raw_str : "";

	lua->pop(3);

	return value;
}

//https://s9.gifyu.com/images/SVGKk.png (RusEliteRp)
std::string lua_utilities::get_rp_jobs_list(int team)
{
	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua)
		return "";

	lua->push_special(lua_special_glob);

	lua->get_field(-1, xorstr("rp"));
	if (!lua->is_type(-1, object_type_t::table))
	{
		lua->pop(2);
		return "";
	}

	lua->get_field(-1, xorstr("jobs"));
	if (!lua->is_type(-1, object_type_t::table))
	{
		lua->pop(3);
		return "";
	}

	lua->get_field(-1, xorstr("List"));
	if (!lua->is_type(-1, object_type_t::table))
	{
		lua->pop(4);
		return "";
	}

	lua->push_number(team);
	lua->get_table(-2);
	if (!lua->is_type(-1, object_type_t::table))
	{
		lua->pop(5);
		return "";
	}

	lua->get_field(-1, xorstr("Name"));
	if (!lua->is_type(-1, object_type_t::string))
	{
		lua->pop(6);
		return "";
	}

	const char* raw_str = lua->get_string(-1);
	std::string value = raw_str ? raw_str : "";
	lua->pop(6);

	return value;
}

ImVec4 lua_utilities::get_rp_jobs_col(int team)
{
	ImVec4 def_col = { 1.f,1.f,1.f,1.f };
	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua)
		return def_col;

	lua->push_special(lua_special_glob);

	lua->get_field(-1, xorstr("rp"));
	if (!lua->is_type(-1, object_type_t::table))
	{
		lua->pop(2);
		return def_col;
	}

	lua->get_field(-1, xorstr("jobs"));
	if (!lua->is_type(-1, object_type_t::table))
	{
		lua->pop(3);
		return def_col;
	}

	lua->get_field(-1, xorstr("List"));
	if (!lua->is_type(-1, object_type_t::table))
	{
		lua->pop(4);
		return def_col;
	}

	lua->push_number(team);
	lua->get_table(-2);
	if (!lua->is_type(-1, object_type_t::table))
	{
		lua->pop(5);
		return def_col;
	}

	lua->get_field(-1, xorstr("Color"));
	if (!lua->is_type(-1, object_type_t::table) && !lua->is_type(-1, object_type_t::userdata))
	{
		lua->pop(6);
		return def_col;
	}
	

	lua->get_field(-1, xorstr("r"));
	float r = lua->get_number(-1);
	lua->pop();

	lua->get_field(-1, xorstr("g"));
	float g = lua->get_number(-1);
	lua->pop();

	lua->get_field(-1, xorstr("b"));
	float b = lua->get_number(-1);
	lua->pop();

	lua->pop(6);

	ImVec4 col = { r / 255.f, g / 255.f, b / 255.f, 1.f };
	return col;
}

//RusEliteRp
int lua_utilities::get_job_without_disguise(c_base_entity* entity)
{
	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua)
		return -1;

	lua->push_special(lua_special_glob);
	lua->get_field(-1, xorstr("rp"));
	if (!lua->is_type(-1, object_type_t::table))
	{
		lua->pop(2);
		return -1;
	}

	lua->get_field(-1, xorstr("GetJobWithoutDisguise"));
	if (!lua->is_type(-1, object_type_t::function))
	{
		lua->pop(3);
		return -1;
	}

	lua->push_number(entity->get_client_networkable()->get_index());
	lua->call(1, 1);

	if (!lua->is_type(-1, object_type_t::number))
	{
		lua->pop(3);
		return -1;
	}

	int value = lua->get_number(-1);
	lua->pop(3);

	return value;
}

std::string lua_utilities::get_team_name(c_base_entity* entity)
{
	std::string value = "";

	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua)
		return value;

	//if (is_union_rp())
	//	return union_rp::get_team(entity);

	//if (is_rus_elite_rp())
	//	return rus_elite_rp::get_rp_jobs_list(rus_elite_rp::get_job_without_disguise(entity));

	//if (is_c8_alliance())
	//	return c8_alliance::get_team_name(entity);

	lua->push_special(lua_special_glob);

	lua->get_field(-1, "team");
	if (!lua->is_type(-1, object_type_t::table))
	{
		lua->pop(2);
		return value;
	}

	lua->get_field(-1, "GetName");
	if (!lua->is_type(-1, object_type_t::function))
	{
		lua->pop(3);
		return value;
	}

	lua->push_number(entity->get_team_number());
	lua->call(1, 1);

	if (lua->is_type(-1, object_type_t::string))
	{
		const char* raw_str = lua->get_string(-1);
		if (raw_str)
			value = raw_str;
	}

	lua->pop(3);
	menu::console::logf("Fetched team name: %s", value.c_str());
	return value;
}

ImVec4 lua_utilities::get_team_col(c_base_entity* entity)
{
	ImVec4 def_col = {1.f,1.f,1.f,1.f};
	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua)
		return def_col;

	int team = get_job_without_disguise(entity);
	if (team != -1)
		return get_rp_jobs_col(team);

	lua->push_special(lua_special_glob);

	lua->get_field(-1, xorstr("team"));
	if (!lua->is_type(-1, object_type_t::table))
	{
		lua->pop(2);
		return def_col;
	}

	lua->get_field(-1, xorstr("GetColor"));
	if (!lua->is_type(-1, object_type_t::function))
	{
		lua->pop(3);
		return def_col;
	}
	
	lua->push_number(entity->get_team_number());
	lua->call(1, 1);

	lua->get_field(-1, xorstr("r"));
	float r = lua->get_number(-1);
	lua->pop();

	lua->get_field(-1, xorstr("g"));
	float g = lua->get_number(-1);
	lua->pop();

	lua->get_field(-1, xorstr("b"));
	float b = lua->get_number(-1);
	lua->pop();
	
	lua->pop(3);

	ImVec4 col = {r / 255.f, g / 255.f, b / 255.f, 1.f};
	return col;
}

int lua_utilities::get_armor(c_base_entity* entity)
{
	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua)
		return 0;

	entity->push_entity();

	lua->get_field(-1, xorstr("Armor"));

	lua->push(-2);
	lua->call(1, 1);

	int value = lua->get_number(-1);
	lua->pop(2);

	return value;
}

std::string lua_utilities::get_weapon_print_name(c_base_combat_weapon* weapon)
{
	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua)
		return "";

	if (!weapon->uses_lua())
		return weapon->get_print_name();

	weapon->push_entity();

	lua->get_field(-1, xorstr("PrintName"));
	if (!lua->is_type(-1, object_type_t::string))
	{
		lua->pop(2);
		return "";
	}

	const char* raw_str = lua->get_string(-1);
	std::string value = raw_str ? raw_str : "";
	lua->pop(2);

	return value;
}

std::string lua_utilities::get_weapon_base(c_base_combat_weapon* weapon)
{
	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua)
		return "";

	if(!weapon->uses_lua())
		return "";

	weapon->push_entity();

	lua->get_field(-1, xorstr("Base"));
	if (!lua->is_type(-1, object_type_t::string))
	{
		lua->pop(2);
		return "";
	}

	const char* raw_str = lua->get_string(-1);
	std::string value = raw_str ? raw_str : "";
	lua->pop(2);

	return value;
}

float lua_utilities::get_m9k_spread(c_user_cmd* cmd, c_base_combat_weapon* weapon)
{
	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua)
		return 0.f;

	if (!weapon->uses_lua())
		return 0.f;

	weapon->push_entity();

	lua->get_field(-1, xorstr("Primary"));
	if (!lua->is_type(-1, object_type_t::table))
	{
		lua->pop(2);
		return 0.f;
	}

	if (cmd->buttons & IN_ATTACK2)
	{
		lua->get_field(-1, xorstr("IronAccuracy"));
		if (!lua->is_type(-1, object_type_t::number))
		{
			lua->pop(3);
			return 0.f;
		}
	}
	else
	{
		lua->get_field(-1, xorstr("Spread"));
		if (!lua->is_type(-1, object_type_t::number))
		{
			lua->pop(3);
			return 0.f;
		}
	}

	double value = lua->get_number(-1);
	lua->pop(3);

	return value;
}

float lua_utilities::get_ptp_spread(c_base_combat_weapon* weapon)
{
	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua)
		return 0.f;

	if (!weapon->uses_lua())
		return 0.f;

	weapon->push_entity();

	lua->get_field(-1, xorstr("Primary"));
	if (!lua->is_type(-1, object_type_t::table))
	{
		lua->pop(2);
		return 0.f;
	}

	lua->get_field(-1, xorstr("Cone"));
	if (!lua->is_type(-1, object_type_t::number))
	{
		lua->pop(3);
		return 0.f;
	}

	double value = lua->get_number(-1);
	lua->pop(3);

	return value;
}

float lua_utilities::get_weapon_max_spread_inc(c_base_combat_weapon* weapon)
{
	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua)
		return 0.f;

	if (!weapon->uses_lua())
		return 0.f;

	weapon->push_entity();

	lua->get_field(-1, xorstr("MaxSpreadInc"));
	if (!lua->is_type(-1, object_type_t::number))
	{
		lua->pop(2);
		return 0.f;
	}

	float value = lua->get_number(-1);

	lua->pop(2);

	return value;
}

float lua_utilities::get_weapon_cur_cone(c_base_combat_weapon* weapon)
{
	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua)
		return 0.f;

	if (!weapon->uses_lua())
		return 0.f;

	weapon->push_entity();

	lua->get_field(-1, xorstr("CurCone"));
	if (!lua->is_type(-1, object_type_t::number))
	{
		lua->pop(2);
		return 0.f;
	}

	float value = lua->get_number(-1);

	lua->pop(2);

	return value;
}

//https://s12.gifyu.com/images/SaM2m.png
bool lua_utilities::build_m9k_info(c_base_combat_weapon* weapon, m9k_info& info)
{
	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua)
		return false;

	if (!weapon->uses_lua())
		return false;

	weapon->push_entity();

	lua->get_field(-1, xorstr("Primary"));
	if (!lua->is_type(-1, object_type_t::table))
	{
		lua->pop(2);
		return false;
	}

	lua->get_field(-1, xorstr("Damage"));
	if (!lua->is_type(-1, object_type_t::number))
	{
		lua->pop(3);
		return false;
	}

	info.damage = lua->get_number(-1);
	lua->pop();

	lua->get_field(-1, xorstr("Ammo"));
	if (!lua->is_type(-1, object_type_t::string))
	{
		lua->pop(3);
		return false;
	}

	info.ammo = lua->get_string(-1);
	lua->pop(2);

	lua->get_field(-1, xorstr("Penetration"));
	if (!lua->is_type(-1, object_type_t::boolean))
	{
		lua->pop(2);
		return false;
	}

	info.penetration = lua->get_bool(-1);
	lua->pop();

	lua->get_field(-1, xorstr("MaxRicochet"));
	if (!lua->is_type(-1, object_type_t::number))
	{
		lua->pop(2);
		return false;
	}

	info.max_ricochet = lua->get_number(-1);
	lua->pop();

	lua->get_field(-1, xorstr("RicochetCoin"));
	if (!lua->is_type(-1, object_type_t::number))
	{
		lua->pop(2);
		return false;
	}

	int ricochet_coin = lua->get_number(-1);
	lua->pop(2);

	info.max_penetration = 14;
	if (strstr(info.ammo, xorstr("SniperPenetratedRound")))
	{
		info.max_penetration = 20;
	}
	else if (strstr(info.ammo, xorstr("pistol")))
	{
		info.max_penetration = 9;
	}
	else if (strstr(info.ammo, xorstr("357")))
	{
		info.max_penetration = 12;
	}
	else if (strstr(info.ammo, xorstr("smg1")))
	{
		info.max_penetration = 14;
	}
	else if (strstr(info.ammo, xorstr("ar2")))
	{
		info.max_penetration = 16;
	}
	else if (strstr(info.ammo, xorstr("buckshot")))
	{
		info.max_penetration = 5;
	}
	else if (strstr(info.ammo, xorstr("slam")))
	{
		info.max_penetration = 5;
	}
	else if (strstr(info.ammo, xorstr("AirboatGun")))
	{
		info.max_penetration = 17;
	}

	info.ricochet = false;
	if (strstr(info.ammo, xorstr("pistol")) || strstr(info.ammo, xorstr("buckshot")) || strstr(info.ammo, xorstr("slam")) || strstr(info.ammo, xorstr("SniperPenetratedRound")))
	{
		info.ricochet = true;
	}
	else
	{
		/*
		if (ricochet_coin == 1)
		{
			info.ricochet = true;
		}
		else if (ricochet_coin >= 2)
		{
			info.ricochet = false;
		}
		*/
	}

	if (strstr(info.ammo, xorstr("SniperPenetratedRound")))
	{
		info.max_ricochet = 10;
	}
	else if (strstr(info.ammo, xorstr("pistol")))
	{
		info.max_ricochet = 2;
	}
	else if (strstr(info.ammo, xorstr("357")))
	{
		info.max_ricochet = 5;
	}
	else if (strstr(info.ammo, xorstr("smg1")))
	{
		info.max_ricochet = 4;
	}
	else if (strstr(info.ammo, xorstr("ar2")))
	{
		info.max_ricochet = 5;
	}
	else if (strstr(info.ammo, xorstr("buckshot")))
	{
		info.max_ricochet = 0;
	}
	else if (strstr(info.ammo, xorstr("slam")))
	{
		info.max_ricochet = 0;
	}
	else if (strstr(info.ammo, xorstr("AirboatGun")))
	{
		info.max_ricochet = 8;
	}

	return true;
}

bool lua_utilities::build_swb_info(c_base_combat_weapon* weapon, swb_info& info)
{
	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua)
		return false;

	if (!weapon->uses_lua())
		return false;

	weapon->push_entity();

	lua->get_field(-1, xorstr("PenStr"));
	if (!lua->is_type(-1, object_type_t::number))
	{
		lua->pop(2);
		return false;
	}

	info.pen_str = lua->get_number(-1);

	lua->pop();

	lua->get_field(-1, xorstr("PenMod"));
	if (!lua->is_type(-1, object_type_t::number))
	{
		lua->pop(2);
		return false;
	}

	info.pen_mod = lua->get_number(-1);

	lua->pop(2);

	return true;
}

std::string lua_utilities::language_get_phrase(const std::string& phrase)
{
	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_menu);
	if (!lua)
		return phrase;

	lua->push_special(lua_special_glob);
	lua->get_field(-1, xorstr("language"));
	if (!lua->is_type(-1, object_type_t::table))
	{
		lua->pop(2);
		return "";
	}

	lua->get_field(-1, xorstr("GetPhrase"));
	if (!lua->is_type(-1, object_type_t::function))
	{
		lua->pop(3);
		return "";
	}

	lua->push_string(phrase.c_str());
	lua->call(1, 1);

	const char* raw_str = lua->get_string(-1);
	std::string value = raw_str ? raw_str : "";
	lua->pop(3);

	return value;
}

void lua_utilities::random_seed(float seed)
{
	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua)
		return;

	lua->push_special(lua_special_glob);
	lua->get_field(-1, xorstr("math"));
	if (!lua->is_type(-1, object_type_t::table))
	{
		lua->pop(2);
		return;
	}

	lua->get_field(-1, xorstr("randomseed"));
	if (!lua->is_type(-1, object_type_t::function))
	{
		lua->pop(3);
		return;
	}

	lua->push_number(seed);
	lua->call(1, 0);

	lua->pop(2);
}

float lua_utilities::rand(float min, float max)
{
	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua)
		return 0.f;

	lua->push_special(lua_special_glob);
	lua->get_field(-1, xorstr("math"));
	if (!lua->is_type(-1, object_type_t::table))
	{
		lua->pop(2);
		return 0.f;
	}

	lua->get_field(-1, xorstr("Rand"));
	if (!lua->is_type(-1, object_type_t::function))
	{
		lua->pop(3);
		return 0.f;
	}

	lua->push_number(min);
	lua->push_number(max);
	lua->call(2, 1);

	float value = lua->get_number(-1);
	lua->pop(3);

	return value;
}

c_vector lua_utilities::dbg_get_muzzle_pos(c_base_combat_weapon* weapon)
{
	c_vector def = {0.f,0.f,0.f};

	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua)
		return def;

	if (!weapon->uses_lua())
		return def;

	weapon->push_entity();

	lua->get_field(-1, xorstr("MuzzlePos"));
	if (!lua->is_type(-1, object_type_t::vector))
	{
		lua->pop(2);
		return def;
	}

	c_vector value = lua->get_vector(-1);

	lua->pop(2);

	return value;
}

q_angle lua_utilities::dbg_get_muzzle_ang(c_base_combat_weapon* weapon)
{
	q_angle def = { 0.f,0.f,0.f };

	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua)
		return def;

	if (!weapon->uses_lua())
		return def;

	weapon->push_entity();

	lua->get_field(-1, xorstr("MuzzleAng"));
	if (!lua->is_type(-1, object_type_t::angle))
	{
		lua->pop(2);
		return def;
	}

	q_angle value = lua->get_angle(-1);

	lua->pop(2);

	return value;
}

int lua_utilities::lookup_bone(c_base_entity* entity, const char* bone_name)
{
	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua)
		return -1;

	entity->push_entity();

	lua->get_field(-1, "LookupBone");
	if (!lua->is_type(-1, object_type_t::function))
	{
		lua->pop(2);
		return -1;
	}

	lua->push(-2);
	lua->push_string(bone_name);
	lua->call(2, 1);


	if (!lua->is_type(-1, object_type_t::number))
	{
		lua->pop(1);
		return -1;
	}

	int bone = lua->get_number(-1);

	lua->pop(2);

	return bone;
}

std::pair<c_vector, q_angle> lua_utilities::local_to_world(c_vector& localPos, q_angle& localAng, c_vector& originPos, q_angle& originAng)
{
	std::pair<c_vector, q_angle> defaultVal = { c_vector(0,0,0), q_angle(0,0,0) };

	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua)
		return defaultVal;

	int top = lua->top();

	lua->push_special(lua_special_glob);

	lua->get_field(-1, "LocalToWorld");
	if (!lua->is_type(-1, object_type_t::function))
	{
		lua->pop(2);
		return defaultVal;
	}

	lua->push_vector(localPos);
	lua->push_angle(localAng);
	lua->push_vector(originPos);
	lua->push_angle(originAng);

	lua->call(4, 2);

	c_vector supPos = lua->get_vector(-2);
	q_angle supAng = lua->get_angle(-1);

	lua->pop(3);

	return { supPos, supAng };
}

float lua_utilities::get_tfa_spread(c_base_combat_weapon* weapon)
{
	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua || !weapon->uses_lua())
		return 0.f;

	weapon->push_entity();
	lua->get_field(-1, xorstr("CalculateSpread"));
	if (!lua->is_type(-1, object_type_t::function))
	{
		lua->pop(2);
		return 0.f;
	}

	lua->push(-2);
	lua->call(1, 1);
	float value = lua->get_number(-1);
	lua->pop(2);

	return value;
}

std::pair<float, float> lua_utilities::get_tfa_deviation(c_base_combat_weapon* weapon, float cone)
{
	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua || !weapon->uses_lua())
		return { 0.f, 0.f };

	weapon->push_entity();

	// wep:CalculateRatios()
	lua->get_field(-1, xorstr("CalculateRatios"));
	if (lua->is_type(-1, object_type_t::function)) {
		lua->push(-2);
		lua->call(1, 0);
	}
	else lua->pop(1);

	// wep:ComputeBulletDeviation(1, 1, cone)
	lua->get_field(-1, xorstr("ComputeBulletDeviation"));
	if (!lua->is_type(-1, object_type_t::function)) {
		lua->pop(2);
		return { 0.f, 0.f };
	}

	lua->push(-2);
	lua->push_number(1);
	lua->push_number(1);
	lua->push_number(cone);
	lua->call(4, 2);

	float dYaw = lua->get_number(-2);
	float dPitch = lua->get_number(-1);

	lua->pop(3); // pop dYaw, dPitch, wep

	return { dYaw, dPitch };
}

float lua_utilities::get_arccw_spread(c_base_combat_weapon* weapon)
{
	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua || !weapon->uses_lua())
		return 0.f;

	weapon->push_entity();
	lua->get_field(-1, xorstr("GetSpread"));
	if (!lua->is_type(-1, object_type_t::function))
	{
		lua->pop(2);
		return 0.f;
	}

	lua->push(-2);
	lua->call(1, 1);
	float value = lua->get_number(-1);
	lua->pop(2);

	return value;
}

float lua_utilities::get_tacrp_spread(c_base_combat_weapon* weapon)
{
	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua || !weapon->uses_lua())
		return 0.f;

	weapon->push_entity();
	lua->get_field(-1, xorstr("GetSpread"));
	if (!lua->is_type(-1, object_type_t::function))
	{
		lua->pop(2);
		return 0.f;
	}

	lua->push(-2);
	lua->call(1, 1);
	float value = lua->get_number(-1);
	lua->pop(2);

	return value;
}

bool lua_utilities::is_tfa_weapon(c_base_combat_weapon* weapon)
{
	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua || !weapon->uses_lua()) return false;

	weapon->push_entity();
	lua->get_field(-1, xorstr("IsTFAWeapon"));
	bool is = lua->get_bool(-1);
	lua->pop(2);

	if (!is) {
		std::string base = get_weapon_base(weapon);
		return base.find(xorstr("tfa_")) != std::string::npos;
	}

	return is;
}

bool lua_utilities::is_arccw_weapon(c_base_combat_weapon* weapon)
{
	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua || !weapon->uses_lua()) return false;

	weapon->push_entity();
	lua->get_field(-1, xorstr("ArcCW"));
	bool is = lua->is_type(-1, object_type_t::boolean) || lua->is_type(-1, object_type_t::table); // ArcCW is sometimes a table
	lua->pop(2);

	if (!is) {
		std::string base = get_weapon_base(weapon);
		return base.find(xorstr("arccw_")) != std::string::npos;
	}

	return is;
}

bool lua_utilities::is_tacrp_weapon(c_base_combat_weapon* weapon)
{
	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua || !weapon->uses_lua()) return false;

	weapon->push_entity();
	lua->get_field(-1, xorstr("TacRP"));
	bool is = lua->get_bool(-1);
	lua->pop(2);

	if (!is) {
		std::string base = get_weapon_base(weapon);
		return base.find(xorstr("tacrp_")) != std::string::npos;
	}

	return is;
}

int lua_utilities::get_arccw_burst_count(c_base_combat_weapon* weapon)
{
	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua || !weapon->uses_lua()) return 0;

	weapon->push_entity();
	lua->get_field(-1, xorstr("GetBurstCount"));
	if (lua->is_type(-1, object_type_t::function)) {
		lua->push(-2);
		lua->call(1, 1);
		int val = lua->get_number(-1);
		lua->pop(2);
		return val;
	}
	lua->pop(2);
	return 0;
}

void lua_utilities::sync_arccw_seed(c_base_combat_weapon* weapon, int command_number)
{
	c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
	if (!lua || !weapon->uses_lua()) return;

	int burst = get_arccw_burst_count(weapon);
	int entid = weapon->get_client_networkable()->get_index();

	lua->push_special(lua_special_glob);
	
	// Get util.SharedRandom
	lua->get_field(-1, xorstr("util"));
	lua->get_field(-1, xorstr("SharedRandom"));
	
	lua->push_number(burst);
	lua->push_number(-1337);
	lua->push_number(1337);
	lua->push_number(command_number);
	
	lua->call(4, 1);
	double shared = lua->get_number(-1);
	lua->pop(1); // pop shared result
	lua->pop(1); // pop util table
	
	// Get ArcCW.ConVars["desync"]
	lua->get_field(-1, xorstr("ArcCW"));
	lua->get_field(-1, xorstr("ConVars"));
	lua->get_field(-1, xorstr("desync"));
	lua->get_field(-1, xorstr("GetBool"));
	lua->push(-2);
	lua->call(1, 1);
	bool desync = lua->get_bool(-1);
	lua->pop(4); // pop bool, desync, convars, arccw

	double desyncnum = 0; // In reality we should get math.random() but that's hard to sync
	
	// math.randomseed(math.Round(shared * (entid % 30241)) + desyncnum)
	lua->get_field(-1, xorstr("math"));
	lua->get_field(-1, xorstr("randomseed"));
	lua->push_number(round(shared * (entid % 30241)) + desyncnum);
	lua->call(1, 0);
	lua->pop(2); // pop math, glob
}
