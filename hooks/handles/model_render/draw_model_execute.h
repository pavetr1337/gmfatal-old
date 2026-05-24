void __fastcall hooks::handles::draw_model_execute(c_model_render* model_render, void* state, model_render_info_t& info, matrix3x4* bone_to_world)
{
	c_base_entity* local_player = interfaces::entity_list->get_entity(interfaces::engine->get_local_player());
	if (!local_player)
		return originals::draw_model_execute(model_render, state, info, bone_to_world);

	c_base_entity* entity = interfaces::entity_list->get_entity(info.entity_index);
	if (!entity)
		return originals::draw_model_execute(model_render, state, info, bone_to_world);

	if (entity == local_player)
	{
		if (interfaces::input->camera_in_third_person || (settings::miscellaneous::globals::free_camera::enable && settings::miscellaneous::globals::free_camera::hotkey.check()))
		{
			c_vector origin = local_player->get_origin();

			if (animfix::created_real_matrix)
			{
				matrix3x4 matrix[MAX_STUDIO_BONES];
				for (int i = 0; i < MAX_STUDIO_BONES; i++)
				{
					std::copy(&animfix::real_matrix[i][0][0], &animfix::real_matrix[i][0][0] + 3 * 4, &matrix[i][0][0]);

					matrix[i][0][3] += origin.x;
					matrix[i][1][3] += origin.y;
					matrix[i][2][3] += origin.z;
				}

				hooks::handles::originals::draw_model_execute(model_render, state, info, matrix);
			}
			else
			{
				hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
			}

			if (settings::antihit::visuals::fake_model::enable && animfix::created_fake_matrix)
			{
				matrix3x4 f_matrix[MAX_STUDIO_BONES];
				for (int i = 0; i < MAX_STUDIO_BONES; i++)
				{
					std::copy(&animfix::fake_matrix[i][0][0], &animfix::fake_matrix[i][0][0] + 3 * 4, &f_matrix[i][0][0]);

					f_matrix[i][0][3] += origin.x;
					f_matrix[i][1][3] += origin.y;
					f_matrix[i][2][3] += origin.z;
				}

               int fmType = settings::antihit::visuals::fake_model::material_type;
				if (fmType == 4) {
					// Glow: draw body then contour
					chams::push_material_override(settings::antihit::visuals::colors::fake_model, 4);
					hooks::handles::originals::draw_model_execute(model_render, state, info, f_matrix);
					chams::pop_material_override();
					chams::push_material_override(settings::antihit::visuals::colors::fake_model, 5);
					hooks::handles::originals::draw_model_execute(model_render, state, info, f_matrix);
					chams::pop_material_override();
				} else {
					chams::push_material_override(settings::antihit::visuals::colors::fake_model, fmType);
					hooks::handles::originals::draw_model_execute(model_render, state, info, f_matrix);
					chams::pop_material_override();
				}
			}

			return;
		}
	}
	else if (entity->is_player() && entity->is_alive())
	{
		if (settings::aimbot::visuals::backtrack::enable && settings::aimbot::accuracy::backtrack)
		{
			lag_record record;
			if (history::get_latest_record(info.entity_index, record))
			{
                   int matType = settings::aimbot::visuals::backtrack::material_type;
					if (matType == 4) {
						// Glow: draw body then contour
						chams::push_material_override(settings::aimbot::visuals::colors::backtrack, 4);
						hooks::handles::originals::draw_model_execute(model_render, state, info, record.bone_to_world.get());
						chams::pop_material_override();
						chams::push_material_override(settings::aimbot::visuals::colors::backtrack, 5);
						hooks::handles::originals::draw_model_execute(model_render, state, info, record.bone_to_world.get());
						chams::pop_material_override();
					} else {
						chams::push_material_override(settings::aimbot::visuals::colors::backtrack, matType);
						hooks::handles::originals::draw_model_execute(model_render, state, info, record.bone_to_world.get());
						chams::pop_material_override();
					}
			}
		}

		bool draw_player_chams = settings::visuals::chams::players::enable_visible || settings::visuals::chams::players::enable_invisible;
		if (draw_player_chams)
		{
			if (settings::visuals::chams::players::enable_invisible)
			{
				c_mat_render_context* render_context = interfaces::material_system->get_render_context();
				if (render_context)
				{
					render_context->set_stencil_enable(true);
					render_context->set_stencil_reference_value(1);
					render_context->set_stencil_test_mask(0xff);
					render_context->set_stencil_write_mask(0xff);
					render_context->set_stencil_compare_function(stencil_comparison_function_always);
					render_context->set_stencil_pass_operation(stencil_operation_replace);
					render_context->set_stencil_fail_operation(stencil_operation_keep);
					render_context->set_stencil_zfail_operation(stencil_operation_keep);
				}

				// 1. Draw visible parts (first pass)
				if (settings::visuals::chams::players::enable_visible)
				{
					if (settings::visuals::chams::players::draw_original_model_visible)
					{
						chams::push_ignore_z(false);
						hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
						chams::pop_ignore_z();
					}
					else
					{
						// Dummy solid pass to write stencil 1 to all visible pixels (fully transparent)
						chams::push_ignore_z(false);
						float dummy_color[4] = { 0.f, 0.f, 0.f, 1.f }; // black opaque to write to depth/stencil
						chams::push_material_override(dummy_color, 6); // 6 is Dummy Additive material
						hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
						chams::pop_material_override();
						chams::pop_ignore_z();
					}

					chams::push_ignore_z(false);
					if (settings::visuals::chams::players::material_type_visible == 4)
					{
						chams::push_material_override(settings::visuals::chams::colors::players_visible, 4);
						hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
						chams::pop_material_override();

						chams::push_material_override(settings::visuals::chams::colors::players_visible, 5);
						hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
						chams::pop_material_override();
					}
					else
					{
						chams::push_material_override(settings::visuals::chams::colors::players_visible, settings::visuals::chams::players::material_type_visible);
						hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
						chams::pop_material_override();
					}
					chams::pop_ignore_z();
				}
				else
				{
					// If visible chams are disabled, we MUST draw the original model normally so visible parts look standard
					chams::push_ignore_z(false);
					hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
					chams::pop_ignore_z();
				}

				if (render_context)
				{
					render_context->set_stencil_compare_function(stencil_comparison_function_notequal);
					render_context->set_stencil_write_mask(0x0);
				}

				// 2. Draw invisible parts (second pass)
				if (settings::visuals::chams::players::draw_original_model_invisible)
				{
					chams::push_ignore_z(true);
					hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
					chams::pop_ignore_z();
				}

				chams::push_ignore_z(true);
				if (settings::visuals::chams::players::material_type_invisible == 4)
				{
					chams::push_material_override(settings::visuals::chams::colors::players_invisible, 4);
					hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
					chams::pop_material_override();

					chams::push_material_override(settings::visuals::chams::colors::players_invisible, 5);
					hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
					chams::pop_material_override();
				}
				else
				{
					chams::push_material_override(settings::visuals::chams::colors::players_invisible, settings::visuals::chams::players::material_type_invisible);
					hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
					chams::pop_material_override();
				}
				chams::pop_ignore_z();

				if (render_context)
				{
					render_context->set_stencil_write_mask(0xff);
					render_context->set_stencil_test_mask(0xff);
					render_context->set_stencil_compare_function(stencil_comparison_function_always);
					render_context->set_stencil_pass_operation(stencil_operation_keep);
					render_context->set_stencil_fail_operation(stencil_operation_keep);
					render_context->set_stencil_zfail_operation(stencil_operation_keep);
					render_context->set_stencil_reference_value(0);
					render_context->set_stencil_enable(false);
				}
			}
			else
			{
				// If ONLY visible chams are enabled:
				if (settings::visuals::chams::players::enable_visible)
				{
					if (settings::visuals::chams::players::draw_original_model_visible)
					{
						chams::push_ignore_z(false);
						hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
						chams::pop_ignore_z();
					}

					chams::push_ignore_z(false);
					if (settings::visuals::chams::players::material_type_visible == 4)
					{
						chams::push_material_override(settings::visuals::chams::colors::players_visible, 4);
						hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
						chams::pop_material_override();

						chams::push_material_override(settings::visuals::chams::colors::players_visible, 5);
						hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
						chams::pop_material_override();
					}
					else
					{
						chams::push_material_override(settings::visuals::chams::colors::players_visible, settings::visuals::chams::players::material_type_visible);
						hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
						chams::pop_material_override();
					}
					chams::pop_ignore_z();
				}
			}

			return;
		}
	}
	else if (entity == interfaces::entity_list->get_entity_from_handle(local_player->get_hands()) || entity == interfaces::entity_list->get_entity_from_handle(local_player->get_view_model()))
	{
		if (settings::visuals::chams::hands::enable)
		{
			if (settings::visuals::chams::hands::draw_original_model)
				hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);

			if (settings::visuals::chams::hands::material_type == 4) {
				chams::push_material_override(settings::visuals::chams::colors::hands, 4);
				hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
				chams::pop_material_override();

				chams::push_material_override(settings::visuals::chams::colors::hands, 5);
				hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
				chams::pop_material_override();
			}
			else {
				chams::push_material_override(settings::visuals::chams::colors::hands, settings::visuals::chams::hands::material_type);
				hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
				chams::pop_material_override();
			}

			return;
		}
	}
	else
	{
		bool draw_entity_chams = settings::visuals::chams::entity::enable_visible || settings::visuals::chams::entity::enable_invisible;
		if (draw_entity_chams)
		{
			std::string name = entity->get_class_name();

			if (!name.empty() && settings::visuals::esp::entity::list.contains(name) && settings::visuals::esp::entity::list[name].get<bool>())
			{
				if (settings::visuals::chams::entity::enable_invisible)
				{
					c_mat_render_context* render_context = interfaces::material_system->get_render_context();
					if (render_context)
					{
						render_context->set_stencil_enable(true);
						render_context->set_stencil_reference_value(1);
						render_context->set_stencil_test_mask(0xff);
						render_context->set_stencil_write_mask(0xff);
						render_context->set_stencil_compare_function(stencil_comparison_function_always);
						render_context->set_stencil_pass_operation(stencil_operation_replace);
						render_context->set_stencil_fail_operation(stencil_operation_keep);
						render_context->set_stencil_zfail_operation(stencil_operation_keep);
					}

					// 1. Draw visible parts (first pass)
					if (settings::visuals::chams::entity::enable_visible)
					{
						if (settings::visuals::chams::entity::draw_original_model_visible)
						{
							chams::push_ignore_z(false);
							hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
							chams::pop_ignore_z();
						}
						else
						{
							// Dummy solid pass to write stencil 1 to all visible pixels (fully transparent)
							chams::push_ignore_z(false);
							float dummy_color[4] = { 0.f, 0.f, 0.f, 1.f }; // black opaque to write to depth/stencil
							chams::push_material_override(dummy_color, 6); // 6 is Dummy Additive material
							hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
							chams::pop_material_override();
							chams::pop_ignore_z();
						}

						chams::push_ignore_z(false);
						if (settings::visuals::chams::entity::material_type_visible == 4)
						{
							chams::push_material_override(settings::visuals::chams::colors::entity_visible, 4);
							hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
							chams::pop_material_override();

							chams::push_material_override(settings::visuals::chams::colors::entity_visible, 5);
							hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
							chams::pop_material_override();
						}
						else {
							chams::push_material_override(settings::visuals::chams::colors::entity_visible, settings::visuals::chams::entity::material_type_visible);
							hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
							chams::pop_material_override();
						}
						chams::pop_ignore_z();
					}
					else
					{
						// If visible chams are disabled, we MUST draw the original model normally so visible parts look standard
						chams::push_ignore_z(false);
						hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
						chams::pop_ignore_z();
					}

					if (render_context)
					{
						render_context->set_stencil_compare_function(stencil_comparison_function_notequal);
						render_context->set_stencil_write_mask(0x0);
					}

					// 2. Draw invisible parts (second pass)
					if (settings::visuals::chams::entity::draw_original_model_invisible)
					{
						chams::push_ignore_z(true);
						hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
						chams::pop_ignore_z();
					}

					chams::push_ignore_z(true);
					if (settings::visuals::chams::entity::material_type_invisible == 4)
					{
						chams::push_material_override(settings::visuals::chams::colors::entity_invisible, 4);
						hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
						chams::pop_material_override();

						chams::push_material_override(settings::visuals::chams::colors::entity_invisible, 5);
						hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
						chams::pop_material_override();
					}
					else {
						chams::push_material_override(settings::visuals::chams::colors::entity_invisible, settings::visuals::chams::entity::material_type_invisible);
						hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
						chams::pop_material_override();
					}
					chams::pop_ignore_z();

					if (render_context)
					{
						render_context->set_stencil_write_mask(0xff);
						render_context->set_stencil_test_mask(0xff);
						render_context->set_stencil_compare_function(stencil_comparison_function_always);
						render_context->set_stencil_pass_operation(stencil_operation_keep);
						render_context->set_stencil_fail_operation(stencil_operation_keep);
						render_context->set_stencil_zfail_operation(stencil_operation_keep);
						render_context->set_stencil_reference_value(0);
						render_context->set_stencil_enable(false);
					}
				}
				else
				{
					// If ONLY visible chams are enabled:
					if (settings::visuals::chams::entity::enable_visible)
					{
						if (settings::visuals::chams::entity::draw_original_model_visible)
						{
							chams::push_ignore_z(false);
							hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
							chams::pop_ignore_z();
						}

						chams::push_ignore_z(false);
						if (settings::visuals::chams::entity::material_type_visible == 4)
						{
							chams::push_material_override(settings::visuals::chams::colors::entity_visible, 4);
							hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
							chams::pop_material_override();

							chams::push_material_override(settings::visuals::chams::colors::entity_visible, 5);
							hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
							chams::pop_material_override();
						}
						else {
							chams::push_material_override(settings::visuals::chams::colors::entity_visible, settings::visuals::chams::entity::material_type_visible);
							hooks::handles::originals::draw_model_execute(model_render, state, info, bone_to_world);
							chams::pop_material_override();
						}
						chams::pop_ignore_z();
					}
				}

				return;
			}
		}
	}

	originals::draw_model_execute(model_render, state, info, bone_to_world);
}
