#include "resolver.h"
#include "../../sdk/netvars.h"
#include "../../sdk/structs.h"
#include <cmath>

namespace resolver
{
    void run(client_frame_stage_t stage)
    {
        if (stage != frame_net_update_postdataupdate_start)
            return;

        if (!settings::rage::resolver)
            return;

        c_base_entity* local_player = interfaces::entity_list->get_entity(interfaces::engine->get_local_player());
        if (!local_player)
            return;

        for (int i = 1; i <= interfaces::entity_list->get_highest_entity_index(); i++)
        {
            c_base_entity* entity = interfaces::entity_list->get_entity(i);

            if (!entity || !entity->is_player() || !entity->is_alive() || entity->is_dormant() || entity == local_player)
                continue;

            // десинк
            q_angle eye_angles = entity->eye_angles();
            
            if (settings::rage::resolver_mode == 1) // на тест
            {
                static bool flip = false;
                flip = !flip;
                
                if (std::abs(eye_angles.x) > 80.f) { // примерно как АА
                    entity->eye_angles().y += flip ? 58.f : -58.f;
                }
            }
            else {
                if (std::abs(eye_angles.x) > 80.f) {
                    entity->eye_angles().y += 180.f; // оппозит
                }
            }
            
            math::normalize_angle(entity->eye_angles());
        }
    }
}
