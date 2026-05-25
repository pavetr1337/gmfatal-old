#include "entity_cache.h"
#include "../../utils/lua_utilities.h"
#include "../menu/menu.h"

void entity_cache::initialize() {
    players.clear();
    entities.clear();
}

void entity_cache::update() {
    if (!interfaces::engine->is_in_game()) {
        players.clear();
        entities.clear();
        return;
    }

    double curtime = interfaces::global_vars->curtime;

    // Clear stale data
    static float last_clear_time = 0.0f;
    if (curtime < last_clear_time) {
        last_clear_time = curtime;
    }
    if (curtime - last_clear_time > 5.0f) {
        for (auto it = players.begin(); it != players.end(); ) {
            if (it->second.last_update_time != 0.0f && (curtime - it->second.last_update_time > 10.0f || curtime < it->second.last_update_time)) it = players.erase(it);
            else ++it;
        }
        for (auto it = entities.begin(); it != entities.end(); ) {
            if (it->second.last_update_time != 0.0f && (curtime - it->second.last_update_time > 10.0f || curtime < it->second.last_update_time)) it = entities.erase(it);
            else ++it;
        }
        last_clear_time = curtime;
    }

    for (int i = 1; i <= interfaces::entity_list->get_highest_entity_index(); i++) {
        c_base_entity* entity = interfaces::entity_list->get_entity(i);
        if (!entity) continue;

        if (entity->is_player()) {
            auto& cache = players[i];

            // Always get current name to detect name changes (bots/connects reuse indices)
            std::string current_name = lua_utilities::get_name(entity);

            // If name changed or stale by time, update full cache immediately
            if (cache.last_update_time == 0.0f || cache.name != current_name || curtime - cache.last_update_time > 1.0f || curtime < cache.last_update_time) {
                cache.name = current_name;
                menu::console::logf("[CACHE] Updated cache for player %s (index %d)", cache.name.c_str(), i);
                cache.team_name = lua_utilities::get_team_name(entity);
                menu::console::logf("[CACHE] Team: %s", cache.team_name.c_str());
                cache.team_col = lua_utilities::get_team_col(entity);
                menu::console::logf("[CACHE] Team Color: (%.3f, %.3f, %.3f, %.3f)", cache.team_col.x, cache.team_col.y, cache.team_col.z, cache.team_col.w);
                cache.user_group = lua_utilities::get_user_group(entity);
                menu::console::logf("[CACHE] User Group: %s", cache.user_group.c_str());
                cache.armor = lua_utilities::get_armor(entity);
                menu::console::logf("[CACHE] Armor: %d", cache.armor);

                c_base_combat_weapon* weapon = entity->get_active_weapon();
                if (weapon) cache.active_weapon_name = lua_utilities::language_get_phrase(lua_utilities::get_weapon_print_name(weapon).c_str());
                else cache.active_weapon_name = "";
                menu::console::logf("[CACHE] Active Weapon: %s", cache.active_weapon_name.c_str());

                cache.last_update_time = curtime;
            }
        } else if (settings::visuals::esp::entity::enable) {
            auto& cache = entities[i];
            if (cache.last_update_time == 0.0f || curtime - cache.last_update_time > 2.0f || curtime < cache.last_update_time) {
                cache.class_name = entity->get_class_name();
                cache.should_draw_esp = settings::visuals::esp::entity::list.contains(cache.class_name) && settings::visuals::esp::entity::list[cache.class_name].get<bool>();
                cache.last_update_time = curtime;
            }
        }
    }
}

player_cache_t* entity_cache::get_player_cache(int index) {
    if (players.find(index) != players.end())
        return &players[index];
    return nullptr;
}

entity_cache_t* entity_cache::get_entity_cache(int index) {
    if (entities.find(index) != entities.end())
        return &entities[index];
    return nullptr;
}
