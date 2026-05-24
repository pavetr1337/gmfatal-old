#include "animfix.h"
#include "../../sdk/interfaces.h"
#include "../antiaim/antiaim.h"

namespace animfix
{
    // Implementation of functions declared in header
    void synchronize_anim_state(c_hl2mp_player_anim_state* src, c_hl2mp_player_anim_state* dst)
    {
        if (!src || !dst) return;
        dst->movement_data = src->movement_data;
        dst->jumping = src->jumping;
        dst->jump_start_time = src->jump_start_time;
        dst->in_swim = src->in_swim;
        dst->goal_feet_yaw = src->goal_feet_yaw;
        dst->current_feet_yaw = src->current_feet_yaw;
        dst->active_weapon = src->active_weapon;
    }

    bool can_update_animstates(c_base_entity* local_player)
    {
        if (!local_player || !local_player->is_alive())
            return false;

        if (!interfaces::engine->is_in_game() || !interfaces::engine->is_connected())
            return false;

        return true;
    }

    void update_real_bones(c_base_entity* local_player)
    {
        if (!local_player->is_alive())
        {
            created_real_matrix = false;
            return;
        }

        auto original_abs_angles = local_player->get_abs_angles();
        local_player->set_abs_angles(local_player->eye_angles());

        local_player->invalidate_bone_cache();
        if (local_player->get_client_renderable()->setup_bones(real_matrix, MAX_STUDIO_BONES, BONE_USED_BY_ANYTHING, interfaces::global_vars->curtime))
        {
            c_vector origin = local_player->get_origin();
            for (auto& i : real_matrix)
            {
                i[0][3] -= origin.x;
                i[1][3] -= origin.y;
                i[2][3] -= origin.z;
            }
            created_real_matrix = true;
        }

        local_player->set_abs_angles(original_abs_angles);
    }

    void update_fake_bones(c_base_entity* local_player)
    {
        if (!local_player->is_alive())
        {
            created_fake_matrix = false;
            return;
        }

        auto original_abs_angles = local_player->get_abs_angles();
        local_player->set_abs_angles(fake_angles);

        local_player->invalidate_bone_cache();
        if (local_player->get_client_renderable()->setup_bones(fake_matrix, MAX_STUDIO_BONES, BONE_USED_BY_ANYTHING, interfaces::global_vars->curtime))
        {
            c_vector origin = local_player->get_origin();
            for (auto& i : fake_matrix)
            {
                i[0][3] -= origin.x;
                i[1][3] -= origin.y;
                i[2][3] -= origin.z;
            }
            created_fake_matrix = true;
        }

        local_player->set_abs_angles(original_abs_angles);
    }

    void swap_anim_states(c_base_entity* local_player)
    {
        if (!local_player || !real_anim_state) return;

        c_hl2mp_player_anim_state** entity_anim_state_ptr = (c_hl2mp_player_anim_state**)((uintptr_t)local_player + c_base_entity::get_anim_state_offset());
        if (entity_anim_state_ptr && *entity_anim_state_ptr) {
            c_hl2mp_player_anim_state* temp = *entity_anim_state_ptr;
            *entity_anim_state_ptr = real_anim_state;
            real_anim_state = temp;
        }
    }

    void update_fake_anim_state(c_base_entity* local_player)
    {
        c_hl2mp_player_anim_state** entity_anim_state_ptr = (c_hl2mp_player_anim_state**)((uintptr_t)local_player + c_base_entity::get_anim_state_offset());
        if (!entity_anim_state_ptr || !*entity_anim_state_ptr) return;

        allow_anim_state_update = true;
        (*entity_anim_state_ptr)->update(fake_angles.y, fake_angles.x);
    }

    void run(c_user_cmd* cmd, bool send_packet)
    {
        c_base_entity* local_player = interfaces::entity_list->get_entity(interfaces::engine->get_local_player());
        if (!can_update_animstates(local_player))
            return;

        if (!settings::rage::aa_enable)
        {
            created_real_matrix = false;
            created_fake_matrix = false;
            need_anim_state_reset = true;
            return;
        }

        if (need_anim_state_reset)
        {
            if (!real_anim_state)
                real_anim_state = local_player->create_anim_state();

            if (!real_move_data)
                real_move_data = new multi_player_movement_data_t{};

            if (real_anim_state) {
                real_anim_state->init(local_player, *real_move_data);
                need_anim_state_reset = false;
            }
        }

        if (!real_anim_state) return;

        if (!send_packet)
        {
            fake_angles = cmd->view_angles;
        }

        q_angle original_eye_angles = local_player->eye_angles();
        q_angle original_abs_angles = local_player->get_abs_angles();

        // 1. Update REAL animation state
        {
            swap_anim_states(local_player);
            
            c_hl2mp_player_anim_state** entity_anim_state_ptr = (c_hl2mp_player_anim_state**)((uintptr_t)local_player + c_base_entity::get_anim_state_offset());
            if (entity_anim_state_ptr && *entity_anim_state_ptr) {
                synchronize_anim_state(real_anim_state, *entity_anim_state_ptr);
            }

            local_player->eye_angles() = cmd->view_angles;
            local_player->set_abs_angles(cmd->view_angles);

            allow_anim_state_update = true;
            local_player->set_client_side_animation(true);
            local_player->update_client_side_animations();

            if (real_anim_state) {
                real_anim_state->goal_feet_yaw = cmd->view_angles.y;
                real_anim_state->current_feet_yaw = cmd->view_angles.y;
            }

            update_real_bones(local_player);
            swap_anim_states(local_player);
        }

        {
            local_player->eye_angles() = fake_angles;
            local_player->set_abs_angles(fake_angles);

            update_fake_anim_state(local_player);
            
            allow_anim_state_update = true;
            local_player->set_client_side_animation(true);
            local_player->update_client_side_animations();

            c_hl2mp_player_anim_state** entity_anim_state_ptr = (c_hl2mp_player_anim_state**)((uintptr_t)local_player + c_base_entity::get_anim_state_offset());
            if (entity_anim_state_ptr && *entity_anim_state_ptr) {
                (*entity_anim_state_ptr)->goal_feet_yaw = fake_angles.y;
                (*entity_anim_state_ptr)->current_feet_yaw = fake_angles.y;
            }

            update_fake_bones(local_player);
        }

        local_player->eye_angles() = original_eye_angles;
        local_player->set_abs_angles(original_abs_angles);
    }
}
