#pragma once
#include "../../sdk/interfaces.h"
#include <unordered_map>
#include <string>

struct player_cache_t {
    std::string name;
    std::string team_name;
    ImVec4 team_col;
    std::string user_group;
    std::string active_weapon_name;
    int armor;
    float last_update_time;
};

struct entity_cache_t {
    std::string class_name;
    bool should_draw_esp;
    float last_update_time;
};

namespace entity_cache {
    void initialize();
    void update();
    
    player_cache_t* get_player_cache(int index);
    entity_cache_t* get_entity_cache(int index);

    inline std::unordered_map<int, player_cache_t> players;
    inline std::unordered_map<int, entity_cache_t> entities;
}
