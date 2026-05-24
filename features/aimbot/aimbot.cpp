#include "aimbot.h"
#include "penetrate_walls.h"
#include "backtrack/history.h"
#include "backtrack/lag_compensation.h"
#include "../miscellaneous/entity_cache.h"
#include "../menu/menu.h"

void aimbot::smooth(c_user_cmd* cmd, q_angle& angle)
{
	if (!settings::aimbot::accuracy::smooth || settings::aimbot::globals::silent)
		return;

	angle.clamp();

	q_angle delta = angle - cmd->view_angles;
	delta.clamp();

	angle = cmd->view_angles + delta / settings::aimbot::accuracy::smooth;
}

bool aimbot::check_hitbox_group(int group) 
{
	switch (settings::aimbot::globals::hitbox) 
	{
	case 0: return group == HITGROUP_HEAD;
	case 1: return group == HITGROUP_CHEST;
	case 2: return group == HITGROUP_STOMACH;
	default: return true;
	}
}

std::vector<std::string> dobrograd_shoot = {
	"10.33.0.2:27015", // Localhost VPN
	"45.11.16.75:7002", // Изучаем дбг
	"212.22.93.181:27015", // Ндбг
	"212.22.93.181:27700", // GM's
	"212.22.93.181:27702", // Тест 2
	"212.22.93.181:27701" // Тест 1
};



bool aimbot::get_hit_position(c_base_entity* local_player, c_base_entity* entity, c_vector& shoot_pos, std::shared_ptr<matrix3x4[]> bone_to_world, const std::string& weapon_base)
{
	c_net_channel* net_channel = interfaces::engine->get_net_channel();
	if (!net_channel)
		return false;
	bool isDbg = std::find(dobrograd_shoot.begin(), dobrograd_shoot.end(), net_channel->get_address()) != dobrograd_shoot.end();


	void* model = entity->get_client_renderable()->get_model();
	if (!model)
		return false;

	studiohdr_t* hdr = interfaces::model_info->get_studio_model(model);
	if (!hdr)
		return false;


	mstudiohitboxset_t* hitbox_set = hdr->hitbox_set(entity->hitbox_set());
	if (!hitbox_set)
		return false;

	if (!bone_to_world)
	{
		bone_to_world = std::make_unique<matrix3x4[]>(hdr->num_bones);

		entity->invalidate_bone_cache();
		if (!entity->get_client_renderable()->setup_bones(bone_to_world.get(), hdr->num_bones, BONE_USED_BY_ANYTHING, interfaces::global_vars->curtime))
			return false;
	}

	bool found_hitbox = false;

	if (!isDbg) {
		for (int i = 0; i < hitbox_set->num_hitboxes; i++)
		{
			mstudiobbox_t* hitbox = hitbox_set->hitbox(i);
			if (!hitbox)
				continue;

			if (!check_hitbox_group(hitbox->group))
				continue;

			c_vector mins, maxs;
			math::vector_transform(hitbox->bb_min, bone_to_world[hitbox->bone], mins);
			math::vector_transform(hitbox->bb_max, bone_to_world[hitbox->bone], maxs);
			shoot_pos = (mins + maxs) * 0.5;

			if (penetrate_walls::can_hit(local_player, entity, shoot_pos, weapon_base))
				return true;

			found_hitbox = true;
		}
	}
	else {
		int head_bone = lua_utilities::lookup_bone(entity, xorstr("ValveBiped.Bip01_Head1"));
		
		if (head_bone == -1) {
			// Fallback to bone 0 or try a common index if lookup fails
			head_bone = 0; 
		}

		for (int i = 0; i < hitbox_set->num_hitboxes; i++)
		{
			mstudiobbox_t* hitbox = hitbox_set->hitbox(i);
			if (!hitbox)
				continue;

			if (hitbox->bone != head_bone)
				continue;

			c_vector mins, maxs;
			math::vector_transform(hitbox->bb_min, bone_to_world[hitbox->bone], mins);
			math::vector_transform(hitbox->bb_max, bone_to_world[hitbox->bone], maxs);
			shoot_pos = (mins + maxs) * 0.5f;

			if (penetrate_walls::can_hit(local_player, entity, shoot_pos, weapon_base))
				return true;

			found_hitbox = true;
		}
	}
	
	
	if (!found_hitbox)
	{
		c_vector pos = entity->get_abs_origin();
		c_vector mins = pos + entity->get_collidable()->mins();
		c_vector maxs = pos + entity->get_collidable()->maxs();
		shoot_pos = (mins + maxs) * 0.5;

		return penetrate_walls::can_hit(local_player, entity, shoot_pos, weapon_base);
	}

	return false;
}

std::unordered_map<std::string, std::pair<c_vector, q_angle>> muzzlePosAngPerHoldType = {
	{"_default", { c_vector(10, .65, 3.5),  q_angle(-2, 5, 0) }},
	{"revolver", { c_vector(8, .65, 4),     q_angle(-2, 5, 0) }},
	{"pistol", { c_vector(10, .25, 3.5),  q_angle(-2, 5, 0) }},
	{"ar2", { c_vector(25, -1, 7.5),   q_angle(-9, 0, 0) }},
	{"smg", { c_vector(12, -1, 7.5),   q_angle(-9, 0, 0) }},
	{"duel", { c_vector(9, 1, 3.5),     q_angle(0, 11, 0) }}
};

std::pair<c_vector, q_angle> local_to_world(
	const c_vector& localPos, const q_angle& localAng,
	const c_vector& originPos, const q_angle& originAng)
{
	matrix3x4 matOrigin;
	math::angle_matrix(originAng, originPos, matOrigin);

	c_vector worldPos;
	math::vector_transform(localPos, matOrigin, worldPos);

	q_angle worldAng = originAng + localAng;

	return { worldPos, worldAng };
}



target_info aimbot::find_best_target(c_user_cmd* cmd, c_base_entity* local_player)
{
	c_net_channel* net_channel = interfaces::engine->get_net_channel();
	if (!net_channel)
		return target;

	const char* server_address = net_channel->get_address();
	bool isDbg = server_address && std::find(dobrograd_shoot.begin(), dobrograd_shoot.end(), std::string(server_address)) != dobrograd_shoot.end();
	
	target_info target;
	priority_info& priority = target.priority_info;

	q_angle view_angles = cmd->view_angles;
	c_vector origin = local_player->get_abs_origin();

	c_vector eye_pos;
	local_player->get_eye_position(eye_pos);

	c_base_combat_weapon* weaponEntity = local_player->get_active_weapon();
	bool can_shoot = weaponEntity && weaponEntity->can_fire();
	std::string weapon_base = (can_shoot && settings::aimbot::globals::penetrate_walls) ? lua_utilities::get_weapon_base(weaponEntity) : "";
	c_vector attpos;
	q_angle diff;

	if (isDbg && can_shoot) {
		i_client_renderable* local_renderable = local_player->get_client_renderable();
		int attachmentId = local_renderable->lookup_attachment("anim_attachment_rh");

		if (attachmentId) {
			c_vector attdata_pos;
			q_angle attdata_ang;
			local_renderable->get_attachment(attachmentId, attdata_pos, attdata_ang);

			std::string hold_type = weaponEntity->get_hold_type();
			c_vector muzzlepos;
			q_angle muzzleang;

			auto it = muzzlePosAngPerHoldType.find(hold_type);
			if (it != muzzlePosAngPerHoldType.end()) {
				muzzlepos = it->second.first;
				muzzleang = it->second.second;
			}
			else {
				auto& pair = muzzlePosAngPerHoldType["_default"];
				muzzlepos = pair.first;
				muzzleang = pair.second;
			}

			auto lw = lua_utilities::local_to_world(muzzlepos, muzzleang, attdata_pos, attdata_ang);
			attpos = lw.first;
			diff = lw.second - cmd->view_angles;
			diff.z = 0;
			math::normalize_angle(diff);
		}
	}

	static int last_find_print = 0;
	bool should_print = (GetTickCount() - last_find_print > 1000);
	if (should_print) last_find_print = GetTickCount();

	for (size_t i = 1; i <= interfaces::entity_list->get_highest_entity_index(); i++) 
	{
		c_base_entity* entity = interfaces::entity_list->get_entity(i);

		if (!entity || !entity->is_player() || !entity->is_alive() || entity == local_player)
			continue;

        if (entity->is_dormant()) {
			if (should_print) menu::console::logf("[AIM-DEBUG] Entity %zu skipped: DORMANT", i);
			continue;
		}

		auto* cache = entity_cache::get_player_cache(i);

            if (cache &&
			settings::visuals::esp::players::friend_ignore_aim &&
			!cache->name.empty() &&
			settings::visuals::esp::players::friend_list.contains(cache->name) &&
			settings::visuals::esp::players::friend_list[cache->name].get<bool>())
		{
            if (should_print) menu::console::logf("[AIM-DEBUG] Entity %zu skipped: FRIEND", i);
			continue;
		}

		float simulation_time = entity->get_simulation_time();
		int distance = origin.distance_to(entity->get_abs_origin());
		int health = entity->get_health();
		c_vector shoot_pos;

		if (!get_hit_position(local_player, entity, shoot_pos, nullptr, weapon_base))
		{
            if (!settings::aimbot::accuracy::backtrack) {
				if (should_print) menu::console::logf("[AIM-DEBUG] Entity %zu skipped: GET_HIT_POS FAILED (No backtrack)", i);
				continue;
			}

			lag_record record;
            if (!history::get_latest_record(i, record)) {
				if (should_print) menu::console::logf("[AIM-DEBUG] Entity %zu skipped: NO BACKTRACK RECORD", i);
				continue;
			}

            if (!get_hit_position(local_player, entity, shoot_pos, record.bone_to_world, weapon_base)) {
				if (should_print) menu::console::logf("[AIM-DEBUG] Entity %zu skipped: BACKTRACK HIT_POS FAILED", i);
				continue;
			}

			simulation_time = record.simulation_time;
			distance = record.origin.distance_to(entity->get_abs_origin());
		}

		q_angle angle = math::calc_angle(eye_pos, shoot_pos);
		float fov = utilities::get_fov(cmd->view_angles, angle);

        if (settings::aimbot::globals::fov > 0.f && fov > settings::aimbot::globals::fov) {
			if (should_print) menu::console::logf("[AIM-DEBUG] Entity %zu skipped: FOV TOO BIG", i);
			continue;
		}

        if (should_print) menu::console::logf("[AIM-DEBUG] Entity %zu VALID! Aiming!", i);

		q_angle shoot_angle = math::calc_angle(eye_pos, shoot_pos);

		if (isDbg && can_shoot) {
			q_angle ang;
			math::vector_to_angle(shoot_pos - attpos, ang);
			ang -= diff;
			ang.z = 0;
			math::normalize_angle(ang);
			shoot_angle = ang;
		}

		bool should_skip = false;
		switch (settings::aimbot::globals::priority)
		{
		case 0: should_skip = fov > priority.fov; break;
		case 1: should_skip = distance > priority.distance; break;
		case 2: should_skip = health > priority.health; break;
		}

		if (should_skip)
			continue;

		priority.fov = fov;
		priority.distance = distance;
		priority.health = health;

		target.entity = entity;
		target.shoot_pos = shoot_pos;
		target.shoot_angle = shoot_angle;
		target.simulation_time = simulation_time;
	}

	return target;
}

void aimbot::run(c_user_cmd* cmd)
{
	target = {};

	if (!settings::aimbot::globals::enable)
		return;

	if (settings::menu::opened)
		return;

	if (!settings::aimbot::globals::hotkey.check())
		return;

	c_base_entity* local_player = interfaces::entity_list->get_entity(interfaces::engine->get_local_player());
	if (!local_player || !local_player->is_alive() || !interfaces::global_vars)
		return;

	c_base_combat_weapon* weapon = local_player->get_active_weapon();
	if (!weapon || weapon->is_holding_tool())
		return;

	static int last_aim_print = 0;
	bool should_print = (GetTickCount() - last_aim_print > 1000);
    if (should_print) {
		menu::console::log("[AIMBOT-DEBUG] Basic checks passed! Calling find_best_target...");
		last_aim_print = GetTickCount();
	}

	target = find_best_target(cmd, local_player);
    if (!target.entity) {
		if (should_print) menu::console::log("[AIMBOT-DEBUG] find_best_target returned NO target!");
		return;
	}

	if (should_print) menu::console::log("[AIMBOT-DEBUG] FOUND TARGET! Aiming!");

	if (cmd->is_typing) //|| cmd->is_world_clicking)
		return;

	if (lag_compensation::get_is_locked())
		return;

	smooth(cmd, target.shoot_angle);

	cmd->view_angles = target.shoot_angle;

	if (!settings::aimbot::globals::silent)
		interfaces::engine->set_view_angles(target.shoot_angle);

	if (settings::aimbot::globals::automatic_fire && target.entity) {
		bool ready_to_shoot = true;

		if (!settings::aimbot::globals::silent) {
			float fov_to_target = utilities::get_fov(cmd->view_angles, target.shoot_angle);
			ready_to_shoot = (fov_to_target < 5.0f); // Allow some leniency, but stay on target
		}

		if (ready_to_shoot && weapon->primary_ammo() != 0) {
			static bool toggle = false;
			toggle = !toggle;
			if (toggle)
				cmd->buttons |= IN_ATTACK;
			else
				cmd->buttons &= ~IN_ATTACK;
		}
	}

	bool adjust_interp;
	history::can_restore_to_simulation_time(target.simulation_time, &adjust_interp);

	if (adjust_interp)
	{
		float interp = utilities::ticks_to_time(interfaces::global_vars->tick_count) - target.simulation_time;
		if (interp > 0.f)
			lag_compensation::update_desired_values(true, interp, 1.f);
	}
}
