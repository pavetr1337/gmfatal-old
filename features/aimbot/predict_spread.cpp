#include "predict_spread.h"

void predict_spread::run(c_user_cmd* cmd)
{
	if (!settings::aimbot::accuracy::predict_spread)
		return;

	c_base_entity* local_player = interfaces::entity_list->get_entity(interfaces::engine->get_local_player());
	if (!local_player || !local_player->is_alive())
		return;

	c_base_combat_weapon* weapon = local_player->get_active_weapon();
	if (!weapon || !weapon->can_fire())
		return;

	if (cmd->is_typing) //|| cmd->is_world_clicking)
		return;

	if (!(cmd->buttons & IN_ATTACK))
		return;

	if (settings::aimbot::accuracy::disable_recoil)
		cmd->view_angles -= local_player->get_punch_angle();

	if (lua_utilities::is_tfa_weapon(weapon)) {
		if (settings::aimbot::accuracy::disable_recoil) {
			c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
			if (lua) {
				weapon->push_entity();
				lua->push_number(0);
				lua->set_field(-2, xorstr("RecoilInProgress"));
				lua->push_number(0);
				lua->set_field(-2, xorstr("RecoilLoopWait"));
				lua->pop(1);
			}
		}
		tfa_spread(cmd, weapon);
		return;
	}

	if (lua_utilities::is_arccw_weapon(weapon)) {
		if (settings::aimbot::accuracy::disable_recoil) {
			// ArcCW specific recoil reset via Lua
			c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
			if (lua) {
				weapon->push_entity();
				lua->push_number(0);
				lua->set_field(-2, xorstr("RecoilAmount"));
				lua->push_number(0);
				lua->set_field(-2, xorstr("RecoilAmountSide"));
				lua->pop(1);
			}
		}
		arccw_spread(cmd, weapon, lua_utilities::get_arccw_spread(weapon));
		return;
	}

	if (lua_utilities::is_tacrp_weapon(weapon)) {
		if (settings::aimbot::accuracy::disable_recoil) {
			// TacRP specific recoil reset via Lua
			c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
			if (lua) {
				weapon->push_entity();
				lua->push_number(0);
				lua->set_field(-2, xorstr("RecoilAmount"));
				lua->pop(1);
			}
		}
		tacrp_spread(cmd, weapon, lua_utilities::get_tacrp_spread(weapon));
		return;
	}

	std::string weapon_base = lua_utilities::get_weapon_base(weapon);

	if (weapon_base.find(xorstr("bobs_")) != std::string::npos)
		return engine_spread(cmd, lua_utilities::get_m9k_spread(cmd, weapon));

	if (weapon_base.find(xorstr("ptp_")) != std::string::npos)
		return engine_spread(cmd, lua_utilities::get_ptp_spread(weapon));

	if (weapon_base.find(xorstr("swb_")) != std::string::npos || weapon_base.find(xorstr("cw_")) != std::string::npos)
	{
		cone_spread(cmd, lua_utilities::get_weapon_cur_cone(weapon), cmd->command_number);
		return;
	}

	if (strstr(weapon->get_print_name(), xorstr("#HL2_")) && !weapon->is_without_spread())
		return engine_spread(cmd, weapon->get_bullet_spread().x);
}

void predict_spread::engine_spread(c_user_cmd* cmd, float spread)
{
	if (spread == 0.f)
		return;

	c_vector dir, forward, right, up;
	q_angle out;

	int seed = md5_pseudo_random(cmd->command_number) & 0x7FFFFFFF;

	interfaces::random_stream->set_seed(seed & 255);
	float x = interfaces::random_stream->random_float(-0.5, 0.5) + interfaces::random_stream->random_float(-0.5, 0.5);
	float y = interfaces::random_stream->random_float(-0.5, 0.5) + interfaces::random_stream->random_float(-0.5, 0.5);

	math::angle_to_vectors(cmd->view_angles, forward, right, up);

	dir = forward + (right * (x * spread)) + (up * (y * spread));

	math::vector_to_angle(dir, out);

	cmd->view_angles += cmd->view_angles - out;
}

void predict_spread::cone_spread(c_user_cmd* cmd, float cone, float seed)
{
	if (cone == 0.f || seed == 0.f)
		return;

	lua_utilities::random_seed(seed);

	q_angle out;
	out.x = lua_utilities::rand(-cone, cone);
	out.y = lua_utilities::rand(-cone, cone);
	out.z = 0;
	out *= 25;

	cmd->view_angles -= out;
}

void predict_spread::arccw_spread(c_user_cmd* cmd, c_base_combat_weapon* weapon, float spread)
{
	if (spread == 0.f)
		return;

	// Replicate ArcCW's complex seeding logic
	lua_utilities::sync_arccw_seed(weapon, cmd->command_number);

	float radius = lua_utilities::rand(0.f, 1.f);
	float theta = lua_utilities::rand(0.f, 6.28318530717958647693f); // 2 * PI

	float x = radius * sin(theta);
	float y = radius * cos(theta);

	c_vector forward, right, up;
	math::angle_to_vectors(cmd->view_angles, forward, right, up);

	c_vector dir = forward + (right * (x * spread)) + (up * (y * spread));
	q_angle out;
	math::vector_to_angle(dir, out);

	cmd->view_angles += cmd->view_angles - out;
}

void predict_spread::tacrp_spread(c_user_cmd* cmd, c_base_combat_weapon* weapon, float spread)
{
	if (spread == 0.f)
		return;

	// TacRP uses util.SharedRandom which we sync via command_number
	lua_utilities::random_seed(cmd->command_number);

	float x = lua_utilities::rand(-spread, spread);
	float y = lua_utilities::rand(-spread, spread);

	c_vector forward, right, up;
	math::angle_to_vectors(cmd->view_angles, forward, right, up);

	c_vector dir = forward + (right * x) + (up * y);
	q_angle out;
	math::vector_to_angle(dir, out);

	cmd->view_angles += cmd->view_angles - out;
}

void predict_spread::tfa_spread(c_user_cmd* cmd, c_base_combat_weapon* weapon)
{
	float cone = lua_utilities::get_tfa_spread(weapon);
	if (cone == 0.f)
		return;

	auto dev = lua_utilities::get_tfa_deviation(weapon, cone);
	float dYaw = dev.first;
	float dPitch = dev.second;

	q_angle aimAng = cmd->view_angles;
	c_vector aimDir;
	math::angle_to_vector(aimAng, aimDir);

	float a = aimDir.x;
	float b = aimDir.y;
	float c = cos(math::deg2rad(90.0f - std::abs(dYaw)));
	float s = (dYaw < 0.0f) ? -1.0f : 1.0f;

	float d = a * a + b * b - c * c;
	float e = a + c;

	if (d >= 0.0f && e != 0.0f) {
		float x_val = 2.0f * atan((b + s * sqrt(d)) / e);
		c_vector right_vec = c_vector(-1.0f * s * cos(x_val), -1.0f * s * sin(x_val), 0.0f);

		// Rotate aimAng around axis right_vec by -dPitch
		// In Source engine, we can use matrix or quaternions.
		// For simplicity, we'll use RotateAroundAxis logic if available or just vector math.
		
		c_vector forward, right, up;
		math::angle_to_vectors(aimAng, forward, right, up);
		
		// Replicate RotateAroundAxis manually if needed, but usually we use quaternions.
		// The Lua script uses RotateAroundAxis.
		
		// To keep it simple and accurate, we follow the Lua script's logic:
		// Right is the axis.
		
		math::vector_rotate(forward, right_vec, -dPitch, forward);
		math::vector_to_angle(forward, cmd->view_angles);
	}
}