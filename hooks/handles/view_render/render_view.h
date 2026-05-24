enum render_view_info_t
{
	renderview_unspecified = 0,
	renderview_drawviewmodel = (1 << 0),
	renderview_drawhud = (1 << 1),
	renderview_suppressmonitorrendering = (1 << 2),
};

void __fastcall hooks::handles::render_view(i_view_render* view_render, c_view_setup& view, int flags, int to_draw)
{
	if (settings::visuals::world::model_fov_changer::enable)
		view.fov_view_model = settings::visuals::world::model_fov_changer::value;

	miscellaneous::third_person(view);

	globals::view_origin = view.origin;

	static c_vector camPos = c_vector(0, 0, 0);

	if (settings::miscellaneous::globals::free_camera::enable and settings::miscellaneous::globals::free_camera::hotkey.check()) {
		view.angles = globals::raw_view_angles;
		miscellaneous::freecam(view, camPos);

		if (to_draw & (1 << 0))
			to_draw &= ~(1 << 0);
	}
	else {
		camPos = c_vector(0, 0, 0);
	}

	if (interfaces::input->camera_in_third_person) {
		if (to_draw & (1 << 0))
			to_draw &= ~(1 << 0);
	}

	originals::render_view(view_render, view, flags, to_draw);
	obs_bypass::render_view(view_render, view, flags, to_draw);
}