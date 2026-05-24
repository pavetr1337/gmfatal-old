#include "miscellaneous.h"
#include "miscellaneous.h"
#include "../../dependencies/xorstr/xorstr.h"

#include <chrono>
#include <vector>
#include <string>
#include <algorithm>

#define FCVAR_CHEAT 16384

void miscellaneous::run()
{
	c_base_entity* local_player = interfaces::entity_list->get_entity(interfaces::engine->get_local_player());
	if (!local_player || !local_player->is_alive())
		return;

	if (settings::aimbot::accuracy::disable_visual_recoil) {
		local_player->get_punch_angle() = q_angle(0, 0, 0);
		local_player->get_punch_angle_vel() = q_angle(0, 0, 0);
	}

// toast implementation is appended at file end


	//if (settings::visuals::world::fullbright) {

	//}
}

void miscellaneous::third_person(c_view_setup& view)
{
	c_base_entity* local_player = interfaces::entity_list->get_entity(interfaces::engine->get_local_player());
	if (!local_player)
		return;

	bool thirdperson_enabled = settings::miscellaneous::globals::third_person::enable && settings::miscellaneous::globals::third_person::hotkey.check();
	bool freecam_enabled = settings::miscellaneous::globals::free_camera::enable && settings::miscellaneous::globals::free_camera::hotkey.check();

	interfaces::input->camera_in_third_person = thirdperson_enabled || freecam_enabled;

	if (!thirdperson_enabled)
		return;

	trace_t trace;
	c_trace_filter filter;
	filter.skip = local_player;

	c_vector dir;
	math::angle_to_vector(view.angles, dir);

	c_vector origin = view.origin + ((dir * -1) * settings::miscellaneous::globals::third_person::distance);

	ray_t ray(view.origin, origin);
	interfaces::engine_trace->trace_ray(ray, MASK_SOLID, &filter, &trace);

	view.origin = trace.end;
}

ImVec2 spec_size = ImVec2(200.f, 200.f);

void TextCentered(const char* text) {
	ImGui::PushFont(fonts::josefin_sans_regular);
	auto windowWidth = ImGui::GetWindowSize().x;
	auto textWidth = ImGui::CalcTextSize(text).x;

	ImGui::SetCursorPosX((windowWidth - textWidth) * 0.5f);
	ImGui::TextUnformatted(text);
	ImGui::PopFont();
}

void miscellaneous::spectators_list()
{
	c_base_entity* local_player = interfaces::entity_list->get_entity(interfaces::engine->get_local_player());
	if (!settings::visuals::world::spectator_list || !local_player || !local_player->is_alive())
		return;

	ImGui::SetNextWindowSize(spec_size);
	ImGui::SetNextWindowPos(ImVec2(settings::visuals::world::spectator_list_pos[0], settings::visuals::world::spectator_list_pos[1]), ImGuiCond_Once);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, settings::menu::styles::rounding);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.f);
	ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(settings::menu::colors::window_bg[0], settings::menu::colors::window_bg[1], settings::menu::colors::window_bg[2], settings::menu::colors::window_bg[3]));
	ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(settings::menu::colors::text[0], settings::menu::colors::text[1], settings::menu::colors::text[2], settings::menu::colors::text[3]));
	ImGui::PushStyleColor(ImGuiCol_TextDisabled, ImVec4(settings::menu::colors::text_inactive[0], settings::menu::colors::text_inactive[1], settings::menu::colors::text_inactive[2], settings::menu::colors::text_inactive[3]));
	ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(settings::menu::colors::border[0], settings::menu::colors::border[1], settings::menu::colors::border[2], settings::menu::colors::border[3]));
	ImGui::PushStyleColor(ImGuiCol_Separator, ImVec4(settings::menu::colors::border[0], settings::menu::colors::border[1], settings::menu::colors::border[2], settings::menu::colors::border[3]));
	ImGui::PushFont(fonts::josefin_sans_regular);
	    ImGui::Begin("Spectators window", (bool*)true, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoTitleBar);
	{
		ImGui::SetCursorPosX(ImGui::GetCursorPosX()+spec_size.x/2.5f-ImGui::CalcTextSize("Spectators").x/2);
		TextCentered("Spectators");

		ImGui::Separator();

		int spec_cnt = 0;
		std::string names = "";
		for (int i = 0; i < interfaces::entity_list->get_highest_entity_index(); i++)
		{
			c_base_entity* entity = (c_base_entity*)interfaces::entity_list->get_entity(i);
			if (entity == nullptr || !entity->is_player() || entity == local_player)
				continue;

			c_base_entity* obs_target = entity->get_observer_target();

			if (obs_target != local_player)
				continue;

			player_info_s info;
			interfaces::engine->get_player_info(i, &info);

			names += std::string(info.name) + "\n";
			spec_cnt += 1;
		}
		TextCentered(names.c_str());
		spec_size.y = (ImGui::CalcTextSize("Spectators").y+settings::menu::styles::margin)*(spec_cnt+1);
	}
	ImGui::PopFont();
	ImGui::End();
	ImGui::PopStyleColor();
	ImGui::PopStyleColor();
	ImGui::PopStyleColor();
	ImGui::PopStyleColor();
	ImGui::PopStyleColor();
	ImGui::PopStyleVar();
	ImGui::PopStyleVar();
}


ImVec2 wmark_size = ImVec2(300.f, 200.f);
void miscellaneous::watermark()
{
	if (!settings::visuals::world::watermark)
		return;

	ImGui::SetNextWindowSize(wmark_size);
	ImGui::SetNextWindowPos(ImVec2(settings::visuals::world::spectator_list_pos[0], settings::visuals::world::spectator_list_pos[1]), ImGuiCond_Once);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, settings::menu::styles::rounding);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.f);
	ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(settings::menu::colors::window_bg[0], settings::menu::colors::window_bg[1], settings::menu::colors::window_bg[2], settings::menu::colors::window_bg[3]));
	ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(settings::menu::colors::text[0], settings::menu::colors::text[1], settings::menu::colors::text[2], settings::menu::colors::text[3]));
	ImGui::PushStyleColor(ImGuiCol_TextDisabled, ImVec4(settings::menu::colors::text_inactive[0], settings::menu::colors::text_inactive[1], settings::menu::colors::text_inactive[2], settings::menu::colors::text_inactive[3]));
	ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(settings::menu::colors::border[0], settings::menu::colors::border[1], settings::menu::colors::border[2], settings::menu::colors::border[3]));
	ImGui::PushStyleColor(ImGuiCol_Separator, ImVec4(settings::menu::colors::border[0], settings::menu::colors::border[1], settings::menu::colors::border[2], settings::menu::colors::border[3]));
	ImGui::PushFont(fonts::josefin_sans_regular);
	    ImGui::Begin("Watermark window", (bool*)true, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoTitleBar);
	{
        int fps = (int)(ImGui::GetIO().Framerate + 0.5f);
		std::string txt = std::string("GM Fatal | pavetr.ru/ds | ") + std::to_string(fps) + " FPS | " + (interfaces::engine->is_connected() ? "On server" : "In menu");
		wmark_size.x = ImGui::CalcTextSize(txt.c_str()).x + settings::menu::styles::margin * 2;
		ImGui::SetCursorPosX(ImGui::GetCursorPosX() + wmark_size.x / 2.5f - ImGui::CalcTextSize(txt.c_str()).x / 2);
		TextCentered(txt.c_str());

		ImGui::Separator();

		wmark_size.y = (ImGui::CalcTextSize(txt.c_str()).y + settings::menu::styles::margin);
	}
	ImGui::PopFont();
	ImGui::End();
	ImGui::PopStyleColor();
	ImGui::PopStyleColor();
	ImGui::PopStyleColor();
	ImGui::PopStyleColor();
	ImGui::PopStyleColor();
	ImGui::PopStyleVar();
	ImGui::PopStyleVar();
}

void miscellaneous::freecam(c_view_setup& view, c_vector& camPos)
{
	if (camPos == c_vector(0, 0, 0))
		camPos = view.origin;

	float speed = settings::miscellaneous::globals::free_camera::speed;
	c_vector forward, right, up;
	math::angle_to_vectors(view.angles, forward, right, up);
	if (globals::lastCmd.buttons & IN_SPEED)
		speed *= 5.f;
	if (globals::lastCmd.buttons & IN_DUCK)
		speed *= 0.5f;
	if (globals::lastCmd.buttons & IN_JUMP)
		camPos.z += speed;
	if (globals::lastCmd.buttons & IN_FORWARD) camPos += forward * speed;
	if (globals::lastCmd.buttons & IN_BACK) camPos -= forward * speed;
	if (globals::lastCmd.buttons & IN_MOVERIGHT) camPos += right * speed;
	if (globals::lastCmd.buttons & IN_MOVELEFT) camPos -= right * speed;


	view.origin = camPos;
}

// ---------------------- Toast notifications ----------------------
namespace {
	struct toast_t {
		std::string text;
		std::chrono::steady_clock::time_point start;
		float duration; // seconds
	};

	static std::vector<toast_t> g_toasts;
}

void miscellaneous::show_toast(const std::string& text, float duration)
{
	toast_t t;
	t.text = text;
	t.start = std::chrono::steady_clock::now();
	t.duration = duration > 0.f ? duration : 3.0f;
	g_toasts.push_back(std::move(t));
}

void miscellaneous::render_toasts()
{
	if (g_toasts.empty())
		return;

	auto now = std::chrono::steady_clock::now();

	// Remove expired toasts
	g_toasts.erase(std::remove_if(g_toasts.begin(), g_toasts.end(), [&](const toast_t& t) {
		auto elapsed = std::chrono::duration_cast<std::chrono::duration<float>>(now - t.start).count();
		return elapsed >= t.duration;
	}), g_toasts.end());

	if (g_toasts.empty())
		return;

	// Render toasts stacked from top-left
	const float padding = settings::menu::styles::margin;
	const ImVec2 base_pos = ImVec2(padding, padding);

	for (size_t i = 0; i < g_toasts.size(); ++i)
	{
		const toast_t& t = g_toasts[i];
		float elapsed = std::chrono::duration_cast<std::chrono::duration<float>>(now - t.start).count();
        float remaining = (t.duration - elapsed > 0.0f) ? (t.duration - elapsed) : 0.0f;
		float frac = t.duration > 0.0f ? (remaining / t.duration) : 0.0f;

		ImGui::PushFont(fonts::josefin_sans_regular);

		ImVec2 text_size = ImGui::CalcTextSize(t.text.c_str());
		float win_w = text_size.x + padding * 2.0f;
		float win_h = text_size.y + padding * 2.0f + 6.0f; // extra for timer bar

		ImVec2 pos = ImVec2(base_pos.x, base_pos.y + (win_h + padding) * (float)i);
		ImGui::SetNextWindowPos(pos, ImGuiCond_Always);
		ImGui::SetNextWindowBgAlpha(1.0f);
		ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoInputs;

		ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, settings::menu::styles::rounding);
		ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
		ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(settings::menu::colors::child_bg[0], settings::menu::colors::child_bg[1], settings::menu::colors::child_bg[2], settings::menu::colors::child_bg[3]));
		ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(settings::menu::colors::text[0], settings::menu::colors::text[1], settings::menu::colors::text[2], settings::menu::colors::text[3]));

		ImGui::Begin(("##toast_" + std::to_string(i)).c_str(), nullptr, flags);
		{
			ImGui::SetCursorPos(ImVec2(padding, padding));
			ImGui::TextUnformatted(t.text.c_str());

			// draw progress bar background
			ImDrawList* dl = ImGui::GetWindowDrawList();
			ImVec2 win_pos = ImGui::GetWindowPos();
			float bar_w = win_w - padding * 2.0f;
			float bar_h = 4.0f;
			ImVec2 bar_min = ImVec2(win_pos.x + padding, win_pos.y + win_h - padding - bar_h);
			ImVec2 bar_max = ImVec2(bar_min.x + bar_w, bar_min.y + bar_h);

			// background
			dl->AddRectFilled(bar_min, bar_max, ImGui::GetColorU32(ImVec4(0,0,0,0.25f)), settings::menu::styles::rounding);
			// foreground (timer)
			dl->AddRectFilled(bar_min, ImVec2(bar_min.x + bar_w * frac, bar_max.y), ImGui::GetColorU32(ImVec4(settings::menu::colors::selection[0], settings::menu::colors::selection[1], settings::menu::colors::selection[2], settings::menu::colors::selection[3])), settings::menu::styles::rounding);
		}
		ImGui::End();

		ImGui::PopStyleColor(2);
		ImGui::PopStyleVar(2);
		ImGui::PopFont();
	}
}
