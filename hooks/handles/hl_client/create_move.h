void __fastcall hooks::handles::create_move(c_hl_client* client, int sequence_number, float input_sample_frametime, bool active)
{
	//interfaces::update();
	originals::create_move(client, sequence_number, input_sample_frametime, active);

	c_user_cmd* cmd = interfaces::input->get_user_cmd(sequence_number);
	c_verified_user_cmd* verified_cmd = interfaces::input->get_verified_user_cmd(sequence_number);

	if (!cmd || !cmd->command_number || !verified_cmd)
		return;

	globals::lastCmd = *cmd;
	globals::raw_view_angles = cmd->view_angles;

	static bool was_freecam_active = false;
	static q_angle locked_angles;
	static q_angle camera_angles;

	if (settings::miscellaneous::globals::free_camera::enable and settings::miscellaneous::globals::free_camera::hotkey.check()) {
		if (!was_freecam_active) {
			locked_angles = cmd->view_angles;
			camera_angles = cmd->view_angles;
			was_freecam_active = true;
		}

		q_angle delta = cmd->view_angles - locked_angles;
		
		camera_angles += delta;
		camera_angles.x = math::normalize_pitch(camera_angles.x);
		camera_angles.y = math::normalize_yaw(camera_angles.y);

		interfaces::engine->set_view_angles(locked_angles);

		cmd->buttons = 0;
		cmd->forward_move = cmd->side_move = cmd->up_move = 0.f;
		cmd->view_angles = locked_angles;

		globals::raw_view_angles = camera_angles;
	}
	else {
		was_freecam_active = false;
	}

	movement::run(cmd);

	c_user_cmd old_cmd = *cmd;

	//engine_prediction::start(cmd);
	aimbot::run(cmd);
	rage::aimbot(cmd);
	//engine_prediction::end(cmd);
	predict_spread::run(cmd);

	//// Save aimbot-corrected angles before antiaim scrambles them
	q_angle real_angles = cmd->view_angles;

	bool send_packet = fakelags::run(cmd);
	antiaim::run(cmd, send_packet);

	// Write ANTI-AIM angles to the netvar so the server and other players see 
	// our actual anti-aim orientation.
	c_base_entity* local_player = interfaces::entity_list->get_entity(interfaces::engine->get_local_player());
	if (settings::rage::aa_enable && local_player && local_player->is_alive())
		local_player->eye_angles() = cmd->view_angles;

	// Give animfix the pre-antiaim angles so real_anim_state animates the
	// thirdperson model with the correct body direction (not the fake desync).
	animfix::pre_antiaim_angles = real_angles;
	animfix::run(cmd, send_packet);

	fakelags::apply(send_packet);

	movement::fix(cmd, old_cmd);

	if (settings::miscellaneous::globals::free_camera::enable and settings::miscellaneous::globals::free_camera::hotkey.check()) {
		cmd->view_angles = locked_angles;
	}

	verified_cmd->set_user_cmd(cmd);

	lag_compensation::write_user_cmd_delta_to_buffer_callback();
}
