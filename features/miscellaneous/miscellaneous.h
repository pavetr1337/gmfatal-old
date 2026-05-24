#pragma once
#include "../../hooks/hooks.h"

namespace miscellaneous
{
	void run();
	void third_person(c_view_setup& view);
	void spectators_list();
	void watermark();
	void freecam(c_view_setup& view, c_vector& camPos);

	// Toast notifications (rendered each frame via present hook)
	void show_toast(const std::string& text, float duration = 3.0f);
	void render_toasts();
}