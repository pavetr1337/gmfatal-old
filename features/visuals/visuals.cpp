#include "visuals.h"
#include "../aimbot/aimbot.h"
#include "../miscellaneous/entity_cache.h"

void visuals::render()
{
	if (!render_manager::draw_list)
		return;

	if (!interfaces::engine->is_in_game())
		return;

	c_base_entity* local_player = interfaces::entity_list->get_entity(interfaces::engine->get_local_player());
	if (!local_player)
		return;

	// Update entity cache for ESP
	entity_cache::update();

	ImGuiIO& io = GetIO();

	render_manager::draw_list->_ResetForNewFrame();
	render_manager::draw_list->PushTextureID(io.Fonts->TexID);
	render_manager::draw_list->PushClipRectFullScreen();

	c_vector origin = local_player->get_abs_origin();

	// Players ESP
	if (settings::visuals::esp::players::enable) {
		for (int i = 1; i <= 128; i++) // Assuming 128 max players for performance, or use get_max_clients if available
		{
			c_base_entity* entity = interfaces::entity_list->get_entity(i);
			if (!entity || !entity->is_player() || !entity->is_alive() || entity == local_player)
				continue;

			if (!settings::visuals::esp::players::dormant && entity->is_dormant())
				continue;

			auto* cache = entity_cache::get_player_cache(i);
			if (!cache) continue;

			box_t box;
			if (!utilities::get_entity_box(entity, box))
				continue;

			if (settings::visuals::esp::players::friend_ignore_vis && !cache->name.empty() && settings::visuals::esp::players::friend_list.contains(cache->name) && settings::visuals::esp::players::friend_list[cache->name].get<bool>())
				continue;

			float distance = origin.distance_to(entity->get_abs_origin());
			float alpha = std::clamp((settings::visuals::esp::players::render_distance - distance) / 100.f, 0.f, 1.f);
			if (alpha <= 0.0f)
				continue;

			float team_col[4] = { cache->team_col.x, cache->team_col.y, cache->team_col.z, cache->team_col.w };

			if (settings::visuals::esp::players::box) {
				float* box_col = settings::visuals::esp::players::colors::box;
				if (settings::visuals::esp::players::box_team_col) box_col = team_col;
				switch (settings::visuals::esp::players::box_type) {
					case 0: // Normal
						render_manager::box(box, box_col, 1.f, settings::visuals::esp::players::box_outline);
						break;
					case 1: // Corners
						render_manager::box_corners(box, box_col, settings::visuals::esp::players::box_outline);
						break;
					case 2: // Hexagon
						render_manager::box_hexagon(box, box_col, settings::visuals::esp::players::box_outline);
						break;
					default:
						render_manager::box(box, box_col, 1.f, settings::visuals::esp::players::box_outline);
						break;
				}
			}

			float* hpbar_col = settings::visuals::esp::players::colors::health_bar;
			if (settings::visuals::esp::players::health_bar.team_col) hpbar_col = team_col;

			if (settings::visuals::esp::players::health_bar.enabled) {
				float health_width = 8.f;
				render_manager::filled_rect(ImVec2(box.left - health_width * 0.75f * settings::visuals::esp::players::health_bar_thick, box.bottom), ImVec2(box.left - health_width * 0.25f * settings::visuals::esp::players::health_bar_thick, box.top), settings::menu::colors::window_bg, 0);
				float hpMul = std::clamp((entity->get_health() / 100.f), 0.f, 1.f);
				render_manager::filled_rect(ImVec2(box.left - health_width * 0.75f * settings::visuals::esp::players::health_bar_thick, box.bottom + (box.top - box.bottom) * (1 - hpMul)), ImVec2(box.left - health_width * 0.25f * settings::visuals::esp::players::health_bar_thick, box.top), hpbar_col, 0);

				if (settings::visuals::esp::players::health_bar.outlined) {
					render_manager::rect(ImVec2(box.left - health_width * 0.75f * settings::visuals::esp::players::health_bar_thick, box.bottom), ImVec2(box.left - health_width * 0.25f * settings::visuals::esp::players::health_bar_thick, box.top), settings::menu::colors::outline, 0.f, ImDrawFlags_None, 1.f * settings::visuals::esp::players::health_bar_thick);
				}
				box.left -= health_width * 0.75f * settings::visuals::esp::players::health_bar_thick;
			}

			float o_l = 0.f, o_t = 0.f, o_r = 0.f, o_b = 0.f;

			if (settings::visuals::esp::players::name.enabled) {
				float* name_col = settings::visuals::esp::players::colors::name;
				if (settings::visuals::esp::players::name.team_col) name_col = team_col;
				render_manager::render_text(box, cache->name.c_str(), name_col, settings::visuals::esp::players::name, o_l, o_t, o_r, o_b);
			}

			if (settings::visuals::esp::players::health_text.enabled) {
				std::string hp_txt = std::to_string(entity->get_health()) + "hp";
				float* hpt_col = settings::visuals::esp::players::colors::health_text;
				if (settings::visuals::esp::players::health_text.team_col) hpt_col = team_col;
				render_manager::render_text(box, hp_txt.c_str(), hpt_col, settings::visuals::esp::players::health_text, o_l, o_t, o_r, o_b);
			}

			if (settings::visuals::esp::players::armor.enabled) {
				std::string ar_txt = std::to_string(cache->armor) + "ar";
				float* ar_col = settings::visuals::esp::players::colors::armor;
				if (settings::visuals::esp::players::armor.team_col) ar_col = team_col;
				render_manager::render_text(box, ar_txt.c_str(), ar_col, settings::visuals::esp::players::armor, o_l, o_t, o_r, o_b);
			}

			if (settings::visuals::esp::players::weapon_name.enabled && !cache->active_weapon_name.empty()) {
				float* wep_col = settings::visuals::esp::players::colors::weapon_name;
				if (settings::visuals::esp::players::weapon_name.team_col) wep_col = team_col;
				render_manager::render_text(box, cache->active_weapon_name.c_str(), wep_col, settings::visuals::esp::players::weapon_name, o_l, o_t, o_r, o_b);
			}

			if (settings::visuals::esp::players::user_group.enabled) {
				float* ug_col = settings::visuals::esp::players::colors::user_group;
				if (settings::visuals::esp::players::user_group.team_col) ug_col = team_col;
				render_manager::render_text(box, cache->user_group.c_str(), ug_col, settings::visuals::esp::players::user_group, o_l, o_t, o_r, o_b);
			}

			if (settings::visuals::esp::players::rp_team.enabled) {
				float* rpteam_col = settings::visuals::esp::players::colors::rp_team;
				if (settings::visuals::esp::players::rp_team.team_col) rpteam_col = team_col;
				render_manager::render_text(box, cache->team_name.c_str(), rpteam_col, settings::visuals::esp::players::rp_team, o_l, o_t, o_r, o_b);
			}

			if (settings::visuals::esp::players::distance.enabled) {
				std::string distance_text = std::to_string((int)distance) + "m";
				float* dist_col = settings::visuals::esp::players::colors::distance;
				if (settings::visuals::esp::players::distance.team_col) dist_col = team_col;
				render_manager::render_text(box, distance_text.c_str(), dist_col, settings::visuals::esp::players::distance, o_l, o_t, o_r, o_b);
			}
		}
	}

	// Entities ESP
	if (settings::visuals::esp::entity::enable) {
		for (size_t i = 1; i <= interfaces::entity_list->get_highest_entity_index(); i++)
		{
			c_base_entity* entity = interfaces::entity_list->get_entity(i);
			if (!entity || entity->is_player())
				continue;

			auto* cache = entity_cache::get_entity_cache(i);
			if (!cache) continue;

			box_t box;
			bool box_ok = utilities::get_entity_box(entity, box);
			bool in_list = settings::visuals::esp::entity::list.contains(cache->class_name);
			bool enabled = in_list ? settings::visuals::esp::entity::list[cache->class_name].get<bool>() : false;

			if (!settings::visuals::esp::entity::dormant && entity->is_dormant())
				continue;

			if (cache->class_name.empty())
				continue;
				
			if (!settings::visuals::esp::entity::list.contains(cache->class_name) || !settings::visuals::esp::entity::list[cache->class_name].get<bool>())
				continue;

			if (!box_ok)
				continue;

			float distance = origin.distance_to(entity->get_abs_origin());
			float o_l = 0; float o_t = 0; float o_r = 0; float o_b = 0;

			if (settings::visuals::esp::entity::box) {
				float* box_col = settings::visuals::esp::entity::colors::box;
				switch (settings::visuals::esp::entity::box_type) {
					case 0: // Normal
						render_manager::box(box, box_col, 1.f, settings::visuals::esp::entity::box_outline);
						break;
					case 1: // Corners
						render_manager::box_corners(box, box_col, settings::visuals::esp::entity::box_outline);
						break;
					case 2: // Hexagon
						render_manager::box_hexagon(box, box_col, settings::visuals::esp::entity::box_outline);
						break;
					default:
						render_manager::box(box, box_col, 1.f, settings::visuals::esp::entity::box_outline);
						break;
				}
			}

			if (settings::visuals::esp::entity::name.enabled)
				render_manager::render_text(box, cache->class_name.c_str(), settings::visuals::esp::entity::colors::name, settings::visuals::esp::entity::name, o_l, o_t, o_r, o_b);

			if (settings::visuals::esp::entity::distance.enabled) {
				std::string distance_text = std::to_string((int)distance) + "m";
				render_manager::render_text(box, distance_text.c_str(), settings::visuals::esp::entity::colors::distance, settings::visuals::esp::entity::distance, o_l, o_t, o_r, o_b);
			}
		}
	}


	ImVec2 center(io.DisplaySize.x / 2, io.DisplaySize.y / 2);

	if (settings::aimbot::visuals::snaplines && aimbot::target.entity)
	{
		c_vector pos;
		if (utilities::world_to_screen(aimbot::target.shoot_pos, &pos))
			render_manager::line(center, ImVec2(pos.x, pos.y), settings::aimbot::visuals::colors::snaplines, 1.f);
	}

	if (settings::aimbot::visuals::fov)
	{
		float screen_fov = tanf(math::deg2rad(0.5f * globals::fov)) * ((io.DisplaySize.x / io.DisplaySize.y) / (4.f / 3.f));
		float radius = tanf(math::deg2rad(settings::aimbot::globals::fov * 0.5) * 2) / screen_fov * (io.DisplaySize.x * 0.5);

		render_manager::circle(center, radius, settings::aimbot::visuals::colors::fov, 100, 1.f);
	}

	render_manager::draw_list->PopClipRect();
}