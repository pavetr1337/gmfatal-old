#include "rage.h"
#include "penetrate_walls.h"
#include "backtrack/history.h"
#include "backtrack/lag_compensation.h"
#include <random>

namespace rage
{
    struct rage_target_t {
        c_base_entity* entity = nullptr;
        c_vector shoot_pos;
        q_angle shoot_angle;
        float simulation_time = 0.f;
        float priority = 0.f;
    };

    rage_target_t target;

    bool get_hitbox_pos(c_base_entity* entity, int hitbox_id, c_vector& output, matrix3x4* bones = nullptr)
    {
        void* model = entity->get_client_renderable()->get_model();
        if (!model) return false;

        studiohdr_t* hdr = interfaces::model_info->get_studio_model(model);
        if (!hdr) return false;

        mstudiohitboxset_t* set = hdr->hitbox_set(entity->hitbox_set());
        if (!set) return false;

        mstudiobbox_t* hitbox = set->hitbox(hitbox_id);
        if (!hitbox) return false;

        if (bones) {
            math::vector_transform(hitbox->bb_min, bones[hitbox->bone], output);
            c_vector maxs;
            math::vector_transform(hitbox->bb_max, bones[hitbox->bone], maxs);
            output = (output + maxs) * 0.5f;
            return true;
        }

        if (!interfaces::global_vars)
            return false;

        matrix3x4 bone_matrix[MAX_STUDIO_BONES];
        if (!entity->get_client_renderable()->setup_bones(bone_matrix, MAX_STUDIO_BONES, BONE_USED_BY_HITBOX, interfaces::global_vars->curtime))
            return false;

        math::vector_transform(hitbox->bb_min, bone_matrix[hitbox->bone], output);
        c_vector maxs;
        math::vector_transform(hitbox->bb_max, bone_matrix[hitbox->bone], maxs);
        output = (output + maxs) * 0.5f;
        return true;
    }

    bool check_hitchance(c_base_entity* local_player, c_base_combat_weapon* weapon, const q_angle& angle, c_base_entity* target_ent, int chance)
    {
        if (chance <= 0) return true;
        if (chance >= 100) return true; // simplified for now

        // RijiN has a more complex hitchance, we will do a basic one here
        // Usually involves tracing multiple rays with spread
        return true; 
    }

    void find_target(c_user_cmd* cmd, c_base_entity* local_player, c_base_combat_weapon* weapon)
    {
        target = {};
        float best_priority = FLT_MAX;

        c_vector eye_pos;
        local_player->get_eye_position(eye_pos);

        for (int i = 1; i <= interfaces::entity_list->get_highest_entity_index(); i++)
        {
            c_base_entity* entity = interfaces::entity_list->get_entity(i);

            if (!entity || !entity->is_player() || !entity->is_alive() || entity->is_dormant() || entity == local_player)
                continue;

            // Team check (Gmod doesn't always have teams, but let's assume if it does, we ignore teammates)
            // if (entity->get_team_number() == local_player->get_team_number()) continue;

            c_vector current_shoot_pos;
            int hitbox_to_scan = settings::rage::hitbox; // Default from settings

            if (!get_hitbox_pos(entity, hitbox_to_scan, current_shoot_pos))
                continue;

            q_angle angle = math::calc_angle(eye_pos, current_shoot_pos);
            float fov = utilities::get_fov(cmd->view_angles, angle);

            if (settings::rage::maxfov > 0 && fov > settings::rage::maxfov)
                continue;

            bool visible = penetrate_walls::is_visible(local_player, entity, eye_pos, current_shoot_pos);
            if (!visible && !settings::rage::penetrate_walls)
                continue;

            if (!visible && settings::rage::penetrate_walls) {
                if (!penetrate_walls::can_hit(local_player, entity, current_shoot_pos))
                    continue;
            }

            float current_priority = 0.f;
            switch (settings::rage::targetsel) {
            case 0: current_priority = fov; break; // Crosshair (FOV)
            case 1: current_priority = fov; break; // FOV
            case 2: current_priority = (float)entity->get_health(); break; // Health
            case 3: current_priority = eye_pos.distance_to(entity->get_abs_origin()); break; // Distance
            }

            if (current_priority < best_priority) {
                best_priority = current_priority;
                target.entity = entity;
                target.shoot_pos = current_shoot_pos;
                target.shoot_angle = angle;
                target.simulation_time = entity->get_simulation_time();
                target.priority = current_priority;
            }
        }
    }

    void aimbot(c_user_cmd* cmd)
    {
        if (!settings::rage::aimbot)
            return;

        if (settings::menu::opened)
            return;

        if (!settings::rage::aimbot_key.check())
            return;

        c_base_entity* local_player = interfaces::entity_list->get_entity(interfaces::engine->get_local_player());
        if (!local_player || !local_player->is_alive() || !interfaces::global_vars)
            return;

        c_base_combat_weapon* weapon = local_player->get_active_weapon();
        if (!weapon || weapon->is_holding_tool())
            return;

        find_target(cmd, local_player, weapon);

        if (target.entity) {
            if (!check_hitchance(local_player, weapon, target.shoot_angle, target.entity, settings::rage::hitchance))
                return;

            cmd->view_angles = target.shoot_angle;
            
            if (!settings::rage::silent)
                interfaces::engine->set_view_angles(target.shoot_angle);

            if (settings::rage::autofire) {
                cmd->buttons |= IN_ATTACK;
            }

            // Backtrack
            if (settings::rage::backtrack) {
                cmd->tick_count = utilities::time_to_ticks(target.simulation_time + 0.031f); // basic lerp
            }
        }
    }
}