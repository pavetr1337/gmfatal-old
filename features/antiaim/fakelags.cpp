#include "fakelags.h"
#include <random>
#include <algorithm>
#include "../../sdk/interfaces.h"

bool fakelags::run(c_user_cmd* cmd)
{
    if (!settings::rage::fakelag)
        return true;

    c_base_entity* local_player = interfaces::entity_list->get_entity(interfaces::engine->get_local_player());
    if (!local_player || !local_player->is_alive())
        return true;

    if (cmd->buttons & IN_ATTACK)
        return true;

    if (!interfaces::client_state)
        return false;

    int limit = settings::rage::fakelag_limit;
    
    // Simple adaptive logic
    if (settings::rage::fakelag_mode == 1) { // Adaptive
        float velocity = local_player->get_velocity().length_2d();
        if (velocity > 10.f) {
            limit = (std::min)(limit, (int)(64.f / (velocity * interfaces::global_vars->interval_per_tick)));
        }
    }
    else if (settings::rage::fakelag_mode == 2) { // Random
        static std::random_device rd;
        static std::mt19937 gen(rd());
        std::uniform_int_distribution<> distrib(1, limit);
        limit = distrib(gen);
    }

    if (interfaces::client_state->choked_commands < limit)
    {
        return false; // Choke
    }

    return true; // Send
}

void fakelags::apply(bool send_packet)
{
    // The previous offset was incorrect and caused a crash.
    // In x64, bSendPacket is often a byte in a function's stack frame or a global accessed via RIP-relative addressing.
    // Without a reliable way to find it right now, we will disable this to prevent crashes.
    // Basic anti-aim will still work, but desync/fakelag will be limited.
}
