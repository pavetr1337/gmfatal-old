#include "antiaim.h"
#include "../aimbot/aimbot.h"
#include <random>

namespace antiaim
{
    float random_float(float min, float max) {
        static std::random_device rd;
        static std::mt19937 gen(rd());
        std::uniform_real_distribution<float> distrib(min, max);
        return distrib(gen);
    }

    void run(c_user_cmd* cmd, bool send_packet)
    {
        if (!settings::rage::aa_enable)
            return;

        if (settings::rage::aa_use_key && !settings::rage::aa_key.check())
            return;

        c_base_entity* local_player = interfaces::entity_list->get_entity(interfaces::engine->get_local_player());
        if (!local_player || !local_player->is_alive())
            return;

        if (local_player->get_move_type() == MOVETYPE_NOCLIP || local_player->get_move_type() == MOVETYPE_LADDER)
            return;

        if (cmd->buttons & IN_USE || cmd->buttons & IN_ATTACK)
            return;

        // Don't overwrite aimbot angles with antiaim — let aimbot win.
        if (aimbot::target.entity)
            return;

        q_angle base_view = cmd->view_angles;

        if (settings::rage::yaw_base == 1 && aimbot::target.entity)
            base_view = aimbot::target.shoot_angle;

        // Pitch
        float pitch = base_view.x;
        switch (settings::rage::pitch)
        {
        case 1: pitch = 89.f; break; // Down
        case 2: pitch = -89.f; break; // Up
        case 3: pitch = 0.f; break; // Zero
        case 4: pitch = random_float(-89.f, 89.f); break; // Jitter
        }

        // Yaw
        float yaw = base_view.y + settings::rage::yaw_offset;
        switch (settings::rage::yaw)
        {
        case 1: yaw += 0.f; break; // Static
        case 2: yaw += 180.f; break; // Backwards
        case 3: yaw += (float)((int)(interfaces::global_vars->curtime * 500.f) % 360); break; // Spin (Faster)
        case 4: yaw += random_float(-settings::rage::yaw_jitter, settings::rage::yaw_jitter); break; // Jitter
        }

        // Fake Angles
        if (settings::rage::fake_enable && !send_packet)
        {
            switch (settings::rage::fake_mode)
            {
            case 0: yaw += settings::rage::fake_offset; break; // Static
            case 1: yaw += random_float(-settings::rage::fake_offset, settings::rage::fake_offset); break; // Jitter
            }
        }

        cmd->view_angles.x = pitch;
        cmd->view_angles.y = yaw;
        cmd->view_angles.clamp();
    }
}
