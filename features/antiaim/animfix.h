#pragma once
#include "../../hooks/hooks.h"

namespace animfix
{
	inline c_hl2mp_player_anim_state* real_anim_state = nullptr;
	inline multi_player_movement_data_t* real_move_data = nullptr;

	inline matrix3x4 real_matrix[MAX_STUDIO_BONES];
	inline matrix3x4 fake_matrix[MAX_STUDIO_BONES];

	inline bool created_real_matrix = false;
	inline bool created_fake_matrix = false;

	inline bool allow_anim_state_update = false;
	inline bool need_anim_state_reset = true;

	inline int ticks_elapsed = 1;

	// Angles BEFORE antiaim is applied — used for real anim state so thirdperson
	// shows actual body direction, not the scrambled fake angle.
	inline q_angle pre_antiaim_angles = { 0, 0, 0 };
	inline q_angle fake_angles = { 0, 0, 0 };

	bool can_update_animstates(c_base_entity* local_player);
	void update_fake_anim_state(c_base_entity* local_player);
	void update_real_bones(c_base_entity* local_player);
	void update_fake_bones(c_base_entity* local_player);
	void swap_anim_states(c_base_entity* local_player);
	void run(c_user_cmd* cmd, bool send_packet);
}