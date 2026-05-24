#pragma once

#include "../sdk/interfaces.h"

#include "../dependencies/data/fonts/FontIcon.h"
#include "../dependencies/data/fonts/JosefinSansRegular.h"
#include "../dependencies/data/fonts/JosefinSansBold.h"

#include "../dependencies/data/img/vis_preview.hpp"
#include "../dependencies/data/img/vis_preview_ent.hpp"

#include "../settings.h"

namespace render_manager
{
	using namespace ImGui;

	inline ImDrawList* draw_list;

	static IDirect3DStateBlock9* pixel_state = nullptr;
	static i_texture* rt = nullptr;

	inline void line(ImVec2 a, ImVec2 b, float color[4], float thickness)
	{
		draw_list->AddLine(a, b, GetColorU32(ImVec4(color[0], color[1], color[2], color[3])), thickness);
	}

	inline void line(float a, float b, float c, float d, float color[4], float thickness)
	{
		draw_list->AddLine(ImVec2(a, b), ImVec2(c, d), GetColorU32(ImVec4(color[0], color[1], color[2], color[3])), thickness);
	}
	 
	inline void text(ImVec2 from, const char* text, float color[4])
	{
		draw_list->AddText(from, GetColorU32(ImVec4(color[0], color[1], color[2], color[3])), text);
	}

	inline void circle(ImVec2 position, float radius, float color[4], int num_segments, float thickness)
	{
		draw_list->AddCircle(position, radius, GetColorU32(ImVec4(color[0], color[1], color[2], color[3])), num_segments, thickness);
	}

	inline void rect(ImVec2 from, ImVec2 to, float color[4], float rounding, ImDrawFlags flags, float thickness)
	{
		draw_list->AddRect(from, to, GetColorU32(ImVec4(color[0], color[1], color[2], color[3])), rounding, flags, thickness);
	}

	inline void filled_rect(ImVec2 from, ImVec2 to, float color[4], float rounding, ImDrawFlags flags = 0)
	{
		draw_list->AddRectFilled(from, to, GetColorU32(ImVec4(color[0], color[1], color[2], color[3])), rounding, flags);
	}

	inline void box(box_t box, float color[4], float thickness, bool outline)
	{
		if (outline) {
			ImVec4 out_col = ImVec4(settings::menu::colors::outline[0], settings::menu::colors::outline[1], settings::menu::colors::outline[2], settings::menu::colors::outline[3]);
			draw_list->AddRect(ImVec2(box.left, box.top), ImVec2(box.right, box.bottom), GetColorU32(out_col), 0.f, 0, thickness*2.f);
		}
		draw_list->AddRect(ImVec2(box.left, box.top), ImVec2(box.right, box.bottom), GetColorU32(ImVec4(color[0], color[1], color[2], color[3])), 0.f, 0, thickness);
	}

	inline void box_corners(box_t box, float color[4], bool outline)
	{
		ImDrawList* draw_list = render_manager::draw_list;
		ImU32 col = GetColorU32(ImVec4(color[0], color[1], color[2], color[3]));
		ImU32 outline_col = GetColorU32(ImVec4(0.f, 0.f, 0.f, 1.f));

		float left = (box.left < box.right ? box.left : box.right);
		float right = (box.left < box.right ? box.right : box.left);
		float top = (box.top < box.bottom ? box.top : box.bottom);
		float bottom = (box.top < box.bottom ? box.bottom : box.top);

		float w = right - left;
		float h = bottom - top;
		float len = (w < h ? w : h) * 0.2f; // corners are 20% of box size

		auto draw_corner_lines = [&](ImU32 c, float thick) {
			// Top-left corner
			draw_list->AddLine(ImVec2(left, top), ImVec2(left + len, top), c, thick);
			draw_list->AddLine(ImVec2(left, top), ImVec2(left, top + len), c, thick);

			// Top-right
			draw_list->AddLine(ImVec2(right, top), ImVec2(right - len, top), c, thick);
			draw_list->AddLine(ImVec2(right, top), ImVec2(right, top + len), c, thick);

			// Bottom-left
			draw_list->AddLine(ImVec2(left, bottom), ImVec2(left + len, bottom), c, thick);
			draw_list->AddLine(ImVec2(left, bottom), ImVec2(left, bottom - len), c, thick);

			// Bottom-right
			draw_list->AddLine(ImVec2(right, bottom), ImVec2(right - len, bottom), c, thick);
			draw_list->AddLine(ImVec2(right, bottom), ImVec2(right, bottom - len), c, thick);
		};

		if (outline)
		{
			draw_corner_lines(outline_col, 3.f);
		}
		draw_corner_lines(col, 1.f);
	}

	inline void box_hexagon(box_t box, float color[4], bool outline)
	{
		ImDrawList* draw_list = render_manager::draw_list;
		ImU32 col = GetColorU32(ImVec4(color[0], color[1], color[2], color[3]));
		ImU32 outline_col = GetColorU32(ImVec4(0.f, 0.f, 0.f, 1.f));
		
		float left = (box.left < box.right ? box.left : box.right);
		float right = (box.left < box.right ? box.right : box.left);
		float top = (box.top < box.bottom ? box.top : box.bottom);
		float bottom = (box.top < box.bottom ? box.bottom : box.top);

		float cx = (left + right) * 0.5f;
		float cy = (top + bottom) * 0.5f;
		float w = (right - left) * 0.5f;
		
		ImVec2 p[6];
		p[0] = ImVec2(cx - w * 0.5f, top);     // top-left
		p[1] = ImVec2(cx + w * 0.5f, top);     // top-right
		p[2] = ImVec2(right, cy);              // middle-right
		p[3] = ImVec2(cx + w * 0.5f, bottom);  // bottom-right
		p[4] = ImVec2(cx - w * 0.5f, bottom);  // bottom-left
		p[5] = ImVec2(left, cy);               // middle-left

		auto draw_hexagon_lines = [&](ImU32 c, float thick) {
			for (int i = 0; i < 6; ++i)
			{
				draw_list->AddLine(p[i], p[(i + 1) % 6], c, thick);
			}
		};

		if (outline)
		{
			draw_hexagon_lines(outline_col, 3.f);
		}
		draw_hexagon_lines(col, 1.f);
	}

	inline void render_text(box_t box, const char* text, float color[4], visual_t vis, float& offset_l, float& offset_t, float& offset_r, float& offset_b)
	{
		if (!strcmp(text, ""))
			return; 

		int pos = vis.pos;

		ImVec2 size = CalcTextSize(text);
		if (pos == 0) { // L
			if (vis.outlined) {
				ImVec4 out_col = ImVec4(settings::menu::colors::outline[0], settings::menu::colors::outline[1], settings::menu::colors::outline[2], settings::menu::colors::outline[3]);
				draw_list->AddText(ImVec2(box.left - size.x + 1, box.bottom + offset_l + 1), GetColorU32(out_col), text);
				draw_list->AddText(ImVec2(box.left - size.x - 1, box.bottom + offset_l - 1), GetColorU32(out_col), text);
				draw_list->AddText(ImVec2(box.left - size.x + 1, box.bottom + offset_l - 1), GetColorU32(out_col), text);
				draw_list->AddText(ImVec2(box.left - size.x - 1, box.bottom + offset_l + 1), GetColorU32(out_col), text);
			}
			draw_list->AddText(ImVec2(box.left - size.x, box.bottom + offset_l), GetColorU32(ImVec4(color[0], color[1], color[2], color[3])), text);
			offset_l += size.y + 1;
		}
		else if (pos == 1) { // T
			if (vis.outlined) {
				ImVec4 out_col = ImVec4(settings::menu::colors::outline[0], settings::menu::colors::outline[1], settings::menu::colors::outline[2], settings::menu::colors::outline[3]);
				draw_list->AddText(ImVec2((box.left + (box.right - box.left) / 2.f) - (size.x / 2.f) + 1, box.bottom - size.y - offset_t + 1), GetColorU32(out_col), text);
				draw_list->AddText(ImVec2((box.left + (box.right - box.left) / 2.f) - (size.x / 2.f) - 1, box.bottom - size.y - offset_t - 1), GetColorU32(out_col), text);
				draw_list->AddText(ImVec2((box.left + (box.right - box.left) / 2.f) - (size.x / 2.f) + 1, box.bottom - size.y - offset_t - 1), GetColorU32(out_col), text);
				draw_list->AddText(ImVec2((box.left + (box.right - box.left) / 2.f) - (size.x / 2.f) - 1, box.bottom - size.y - offset_t + 1), GetColorU32(out_col), text);
			}
			draw_list->AddText(ImVec2((box.left + (box.right - box.left) / 2.f) - (size.x / 2.f), box.bottom - size.y - offset_t), GetColorU32(ImVec4(color[0], color[1], color[2], color[3])), text);
			offset_t += size.y + 1;
		}
		else if (pos == 2) { // R
			if (vis.outlined) {
				ImVec4 out_col = ImVec4(settings::menu::colors::outline[0], settings::menu::colors::outline[1], settings::menu::colors::outline[2], settings::menu::colors::outline[3]);
				draw_list->AddText(ImVec2(box.right + 1, box.bottom + offset_r + 1), GetColorU32(out_col), text);
				draw_list->AddText(ImVec2(box.right - 1, box.bottom + offset_r - 1), GetColorU32(out_col), text);
				draw_list->AddText(ImVec2(box.right + 1, box.bottom + offset_r - 1), GetColorU32(out_col), text);
				draw_list->AddText(ImVec2(box.right - 1, box.bottom + offset_r + 1), GetColorU32(out_col), text);
			}
			draw_list->AddText(ImVec2(box.right, box.bottom + offset_r), GetColorU32(ImVec4(color[0], color[1], color[2], color[3])), text);
			offset_r += size.y + 1;
		}
		else if (pos == 3) { // B
			if (vis.outlined) {
				ImVec4 out_col = ImVec4(settings::menu::colors::outline[0], settings::menu::colors::outline[1], settings::menu::colors::outline[2], settings::menu::colors::outline[3]);
				draw_list->AddText(ImVec2((box.left + (box.right - box.left) / 2.f) - (size.x / 2.f) + 1, box.top + offset_b + 1), GetColorU32(out_col), text);
				draw_list->AddText(ImVec2((box.left + (box.right - box.left) / 2.f) - (size.x / 2.f) - 1, box.top + offset_b - 1), GetColorU32(out_col), text);
				draw_list->AddText(ImVec2((box.left + (box.right - box.left) / 2.f) - (size.x / 2.f) + 1, box.top + offset_b - 1), GetColorU32(out_col), text);
				draw_list->AddText(ImVec2((box.left + (box.right - box.left) / 2.f) - (size.x / 2.f) - 1, box.top + offset_b + 1), GetColorU32(out_col), text);
			}
			draw_list->AddText(ImVec2((box.left + (box.right - box.left) / 2.f) - (size.x / 2.f), box.top + offset_b), GetColorU32(ImVec4(color[0], color[1], color[2], color[3])), text);
			offset_b += size.y + 1;
		}
	}

	inline void render_text_simple(box_t box, const char* text, float color[4], float& text_offset)
	{
		if (!strcmp(text, ""))
			return;

		ImVec2 size = CalcTextSize(text);
		
		draw_list->AddText(ImVec2((box.left + (box.right - box.left) / 2.f) - (size.x / 2.f), box.bottom - size.y - text_offset), GetColorU32(ImVec4(color[0], color[1], color[2], color[3])), text);

		text_offset += size.y + 1;
	}

	void load_fonts();

	void setup_imgui(IDirect3DDevice9* device);
	void shutdown();

	void start_render();
	void end_render();

	void setup_states(IDirect3DDevice9* device);
	void backup_states(IDirect3DDevice9* device);
}