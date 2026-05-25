#pragma once

class c_base_combat_weapon
{
public:
	bool uses_lua()
	{
		return memory::call_v_function<bool(__thiscall*)(void*)>(this, 170)(this);
	}

	i_client_networkable* get_client_networkable()
	{
		return memory::call_v_function<i_client_networkable * (__thiscall*)(void*)>(this, 4)(this);
	}

	bool push_entity()
	{
		return memory::call_v_function<bool(__thiscall*)(void*)>(this, 172)(this);
	}

	c_vector& get_bullet_spread()
	{
		return memory::call_v_function<c_vector & (__thiscall*)(void*)>(this, 318)(this);
	}

	const char* get_name()
	{
		return memory::call_v_function<const char* (__thiscall*)(void*)>(this, 353)(this);
	}

	const char* get_print_name()
	{
		return memory::call_v_function<const char* (__thiscall*)(void*)>(this, 354)(this);
	}

	const char* get_hold_type()
	{
		//return memory::call_v_function<const char* (__thiscall*)(void*)>(this, 372)(this);
		static uintptr_t offset = netvars::get().get_offset(xorstr("DT_WeaponSWEP"), xorstr("m_strHoldType"));
		return (const char*)((uintptr_t)this + offset);
	}

	int primary_ammo()
	{
		uintptr_t offset = netvars::get().get_offset(xorstr("DT_BaseCombatWeapon"), xorstr("m_iClip1"));
		if (!offset) offset = netvars::get().get_offset(xorstr("DT_LocalWeaponData"), xorstr("m_iClip1"));
		if (!offset) offset = 0x1C38; // Dumper fallback
		return *(int*)((uintptr_t)this + offset);
	}

	float next_primary_attack()
	{
		uintptr_t offset = netvars::get().get_offset(xorstr("DT_BaseCombatWeapon"), xorstr("m_flNextPrimaryAttack"));
		if (!offset) offset = netvars::get().get_offset(xorstr("DT_LocalActiveWeaponData"), xorstr("m_flNextPrimaryAttack"));
		if (!offset) offset = 0x1BE8; // Dumper fallback
		return *(float*)((uintptr_t)this + offset);
	}

	bool is_holding_tool()
	{
		char const* name = get_name();

		if (!strcmp(name, xorstr("weapon_physgun")) || !strcmp(name, xorstr("weapon_physcannon")))
			return true;

		return false;
	}

	bool is_without_spread()
	{
		char const* name = get_name();

		if (!strcmp(name, xorstr("weapon_357")) || !strcmp(name, xorstr("weapon_crossbow")) || !strcmp(name, xorstr("weapon_slam")) || !strcmp(name, xorstr("weapon_shotgun")))
			return true;

		return false;
	}

	bool can_fire()
	{
		int clip = primary_ammo();
		return clip != 0;
	}
};

class c_base_entity
{
public:
	c_collideable* get_collidable()
	{
		return memory::call_v_function<c_collideable * (__thiscall*)(void*)>(this, 3)(this);
	}

	i_client_networkable* get_client_networkable()
	{
		return memory::call_v_function<i_client_networkable * (__thiscall*)(void*)>(this, 4)(this);
	}

	i_client_renderable* get_client_renderable()
	{
		return memory::call_v_function<i_client_renderable * (__thiscall*)(void*)>(this, 5)(this);
	}

	const c_vector& get_abs_origin()
	{
		return memory::call_v_function<c_vector & (__thiscall*)(void*)>(this, 9)(this);
	}

	c_vector& get_origin()
	{
		static uintptr_t offset = netvars::get().get_offset(xorstr("DT_BaseEntity"), xorstr("m_vecOrigin"));
		if (!offset) offset = 0x438; // Dumper fallback
		return *(c_vector*)((uintptr_t)this + offset);
	}

	//only works for local_player
	const q_angle& get_abs_angles()
	{
		return memory::call_v_function<c_vector & (__thiscall*)(void*)>(this, 10)(this);
	}

	bool is_alive()
	{
		return memory::call_v_function<bool(__thiscall*)(void*)>(this, 130)(this);
	}

	bool is_player()
	{
		return memory::call_v_function<bool(__thiscall*)(void*)>(this, 131)(this);
	}

	q_angle& eye_angles()
	{
		return memory::call_v_function<q_angle & (__thiscall*)(void*)>(this, 141)(this);
	}

	bool is_weapon()
	{
		return memory::call_v_function<bool(__thiscall*)(void*)>(this, 168)(this);
	}

	bool uses_lua()
	{
		return memory::call_v_function<bool(__thiscall*)(void*)>(this, 171)(this);
	}

	bool push_entity()
	{
		return memory::call_v_function<bool(__thiscall*)(void*)>(this, 173)(this);
	}

	bool is_dormant()
	{
		i_client_networkable* networkable = get_client_networkable();
		if (!networkable) return true;
		return memory::call_v_function<bool(__thiscall*)(void*)>(networkable, 8)(networkable);
	}

	int get_move_type()
	{
		return *(int*)((uintptr_t)this + 0x1F4);
	}

	uintptr_t get_owner_entity()
	{
		static uintptr_t offset = netvars::get().get_offset(xorstr("DT_BaseEntity"), xorstr("m_hOwnerEntity"));
		if (!offset) offset = 0x744; // Dumper fallback
		return ((uintptr_t)this + offset);
	}

	uintptr_t get_hands()
	{
		static uintptr_t offset = netvars::get().get_offset(xorstr("DT_GMOD_Player"), xorstr("m_Hands"));
		if (!offset) offset = 0x3890; // Dumper fallback
		return ((uintptr_t)this + offset);
	}

	uintptr_t get_view_model()
	{
		static uintptr_t offset = netvars::get().get_offset(xorstr("DT_GMOD_Player"), xorstr("m_hViewModel[0]"));
		if (!offset) offset = 0x2D78; // Dumper fallback
		return ((uintptr_t)this + offset);
	}

	int get_team_number()
	{
		static uintptr_t offset = netvars::get().get_offset(xorstr("DT_GMOD_Player"), xorstr("m_iTeamNum"));
		if (!offset) offset = 0xE4; // Dumper fallback
		return *(int*)((uintptr_t)this + offset);
	}

	int get_health()
	{
		static uintptr_t offset = netvars::get().get_offset(xorstr("DT_GMOD_Player"), xorstr("m_iHealth"));
		if (!offset) offset = 0xD8; // Dumper fallback
		return *(int*)((uintptr_t)this + offset);
	}

	int get_max_health()
	{
		static uintptr_t offset = netvars::get().get_offset(xorstr("DT_GMOD_Player"), xorstr("m_iMaxHealth"));
		if (!offset) offset = 0xDC; // Dumper fallback
		return *(int*)((uintptr_t)this + offset);
	}

	int get_armor()
	{
		static uintptr_t offset = netvars::get().get_offset(xorstr("DT_HL2Local"), xorstr("m_HL2Local.m_flSuitPower"));
		if (!offset) offset = 0x3558; // Dumper fallback
		return *(int*)((uintptr_t)this + offset);
	}

	int get_max_armor()
	{
		static uintptr_t offset = netvars::get().get_offset(xorstr("DT_GMOD_Player"), xorstr("m_iMaxArmor"));
		if (!offset) offset = 0x3898; // Dumper fallback
		return *(int*)((uintptr_t)this + offset);
	}

	int& get_flags()
	{
		static uintptr_t offset = netvars::get().get_offset(xorstr("DT_GMOD_Player"), xorstr("m_fFlags"));
		if (!offset) offset = 0x450; // Dumper fallback
		return *(int*)((uintptr_t)this + offset);
	}

	float get_jump_power()
	{
		static uintptr_t offset = netvars::get().get_offset(xorstr("DT_GMOD_Player"), xorstr("m_JumpPower"));
		if (!offset) offset = 0x38BC; // Dumper fallback
		return *(float*)((uintptr_t)this + offset);
	}

	c_vector get_velocity()
	{
		static uintptr_t offset = netvars::get().get_offset(xorstr("DT_GMOD_Player"), xorstr("m_vecVelocity[0]"));
		if (!offset) offset = 0x150; // Dumper fallback
		return *(c_vector*)((uintptr_t)this + offset);
	}

	float& get_simulation_time()
	{
		static uintptr_t offset = netvars::get().get_offset(xorstr("DT_GMOD_Player"), xorstr("m_flSimulationTime"));
		if (!offset) offset = 0xB0; // Dumper fallback
		return *(float*)((uintptr_t)this + offset);
	}

	float& get_anim_time()
	{
		static uintptr_t offset = netvars::get().get_offset(xorstr("DT_GMOD_Player"), xorstr("m_flAnimTime"));
		if (!offset) offset = 0xA0; // Dumper fallback
		return *(float*)((uintptr_t)this + offset);
	}

	bool& get_client_side_animation()
	{
		static uintptr_t offset = netvars::get().get_offset(xorstr("DT_BaseAnimating"), xorstr("m_bClientSideAnimation"));
		if (!offset) offset = 0x19F9; // Dumper fallback
		return *(bool*)((uintptr_t)this + offset);
	}

	void set_client_side_animation(bool value)
	{
		static uintptr_t offset = netvars::get().get_offset(xorstr("DT_BaseAnimating"), xorstr("m_bClientSideAnimation"));
		if (!offset) offset = 0x19F9; // Dumper fallback
		*(bool*)((uintptr_t)this + offset) = value;
	}

	int& get_tick_base()
	{
		static uintptr_t offset = netvars::get().get_offset(xorstr("DT_GMOD_Player"), xorstr("m_nTickBase"));
		return *(int*)((uintptr_t)this + offset);
		//static uintptr_t offset = netvars::get().get_offset(xorstr("DT_GMOD_Player"), xorstr("m_nTickBase"));
		//if (!offset) offset = 0x2D30; // Dumper fallback
		//return (int*)((uintptr_t)this + offset);
	}

	int* next_think_tick()
	{
		static uintptr_t offset = netvars::get().get_offset(xorstr("DT_GMOD_Player"), xorstr("m_nNextThinkTick"));
		if (!offset) offset = 0xCC; // Dumper fallback
		return (int*)((uintptr_t)this + offset);
	}

	int skin()
	{
		static uintptr_t offset = netvars::get().get_offset(xorstr("DT_GMOD_Player"), xorstr("m_nSkin"));
		return *(int*)((uintptr_t)this + offset);
	}

	int body()
	{
		static uintptr_t offset = netvars::get().get_offset(xorstr("DT_GMOD_Player"), xorstr("m_nBody"));
		return *(int*)((uintptr_t)this + offset);
	}

	int hitbox_set()
	{
		static uintptr_t offset = netvars::get().get_offset(xorstr("DT_GMOD_Player"), xorstr("m_nHitboxSet"));
		return *(int*)((uintptr_t)this + offset);
	}

	int model_index()
	{
		static uintptr_t offset = netvars::get().get_offset(xorstr("DT_GMOD_Player"), xorstr("m_nModelIndex"));
		return *(int*)((uintptr_t)this + offset);
	}

	/*c_base_entity* get_observer_target()
	{
		static uintptr_t offset = netvars::get().get_offset(xorstr("DT_GMOD_Player"), xorstr("m_hObserverTarget"));
		uintptr_t entityHandle = ((uintptr_t)this + offset);
		return interfaces::entity_list->get_entity_from_handle(entityHandle);
	}*/

	c_base_entity* get_observer_target()
	{
		return memory::call_v_function<c_base_entity * (__thiscall*)(void*)>(this, 296)(this);
	}

	q_angle& get_punch_angle()
	{
		static uintptr_t offset = netvars::get().get_offset(xorstr("DT_Local"), xorstr("localdata.m_Local.m_vecPunchAngle"));
		if (!offset) offset = 0x2A00; // Dumper fallback
		return *(q_angle*)((uintptr_t)this + offset);
	}

	q_angle& get_punch_angle_vel()
	{
		static uintptr_t offset = netvars::get().get_offset(xorstr("DT_Local"), xorstr("localdata.m_Local.m_vecPunchAngleVel"));
		if (!offset) offset = 0x2A60; // Dumper fallback
		return *(q_angle*)((uintptr_t)this + offset);
	}

	static uintptr_t get_anim_state_offset()
	{
		static uintptr_t offset = 0;
		if (!offset) {
			uint8_t* ptr = memory::pattern_scanner(xorstr("client.dll"), xorstr("48 8B 8F ? ? ? ? 44 8B C6 8B D5 48 8B"));
			if (ptr) {
				offset = *(uint32_t*)(ptr + 3);
			} else {
				offset = 0x3910; // Fallback
			}
		}
		return offset;
	}

	c_hl2mp_player_anim_state* get_anim_state()
	{
		return *(c_hl2mp_player_anim_state**)((uintptr_t)this + get_anim_state_offset());
	}

	c_hl2mp_player_anim_state* create_anim_state()
	{
		using create_anim_state_fn = c_hl2mp_player_anim_state * (__cdecl*)(void*);

		static create_anim_state_fn create_anim_state = (create_anim_state_fn)memory::pattern_scanner(xorstr("client.dll"), xorstr("48 89 5C 24 ? 48 89 74 24 ? 57 48 83 EC 40 48 8B 05 ? ? ? ? 48 33 C4 48 89 44 24 ? 48 8B 1D ? ? ?"));

		if (!create_anim_state)
			throw;

		return create_anim_state(this);
	}

	void update_client_side_animations()
	{
		using update_client_side_animations_fn = void(__fastcall*)(void*);

		static update_client_side_animations_fn update_client_side_animations = (update_client_side_animations_fn)memory::pattern_scanner(xorstr("client.dll"), xorstr("48 83 EC 38 48 8B 0D ? ? ? ? 48 89 74 24 ? 48 89 7C 24 ?"));

		if (!update_client_side_animations)
			throw;

		update_client_side_animations(this);
	}

	void get_eye_position(c_vector& eye_position)
	{
		using get_eye_position_fn = void(__fastcall*)(void*, c_vector&);

		static get_eye_position_fn get_eye_position = (get_eye_position_fn)memory::relative_to_absolute((uintptr_t)memory::pattern_scanner(xorstr("client.dll"), xorstr("E8 ? ? ? ? 8B 08 89 0F 8B 48 04 89 4F 04 48 8B CB")), 1, 6);

		if (!get_eye_position)
			throw;

		get_eye_position(this, eye_position);
	}

	/*c_base_combat_weapon* get_active_weapon()
	{
		using get_active_weapon_fn = c_base_combat_weapon * (__fastcall*)(void*);

		static get_active_weapon_fn get_active_weapon = (get_active_weapon_fn)memory::pattern_scanner(xorstr("client.dll"), xorstr("40 53 48 83 EC 20 48 3B 0D ? ? ? ?"));

		if (!get_active_weapon)
			throw;

		return get_active_weapon(this);
	}*/

	c_base_combat_weapon* get_active_weapon()
	{
		return memory::call_v_function<c_base_combat_weapon * (__thiscall*)(void*)>(this, 278)(this);
	}

	void invalidate_bone_cache()
	{
		using invalidate_bone_cache_fn = void(__fastcall*)(void*);

		static invalidate_bone_cache_fn invalidate_bone_cache = (invalidate_bone_cache_fn)memory::relative_to_absolute((uintptr_t)memory::pattern_scanner(xorstr("client.dll"), xorstr("E8 ? ? ? ? 48 8B 06 8B D3")), 1, 6);

		if (!invalidate_bone_cache)
			throw;

		invalidate_bone_cache(this);
	}

	//https://s12.gifyu.com/images/SVJ0B.png
	void set_abs_origin(c_vector& origin)
	{
		using set_abs_origin_fn = void(__fastcall*)(void*, c_vector&);

		static set_abs_origin_fn set_abs_origin = (set_abs_origin_fn)memory::relative_to_absolute((uintptr_t)memory::pattern_scanner(xorstr("client.dll"), xorstr("E8 ? ? ? ? F3 41 0F 11 BF ? ? ? ?")), 1, 6);

		if (!set_abs_origin)
			throw;

		set_abs_origin(this, origin);
	}

	void set_abs_angles(q_angle& angles)
	{
		using set_abs_angles_fn = void(__fastcall*)(void*, q_angle&);

		static set_abs_angles_fn set_abs_angles = (set_abs_angles_fn)memory::relative_to_absolute((uintptr_t)memory::pattern_scanner(xorstr("client.dll"), xorstr("E8 ? ? ? ? 48 8D 57 70")), 1, 6);

		if (!set_abs_angles)
			throw;

		set_abs_angles(this, angles);
	}

	const char* get_class_name()
	{
		using get_class_name_fn = const char* (__fastcall*)(void*);

		static get_class_name_fn get_class_name = (get_class_name_fn)memory::relative_to_absolute((uintptr_t)memory::pattern_scanner(xorstr("client.dll"), xorstr("E8 ? ? ? ? 4D 8B 47 10")), 1, 6);

		if (!get_class_name)
			throw;

		return get_class_name(this);
	}
};
