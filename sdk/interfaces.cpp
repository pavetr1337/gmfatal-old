#include "interfaces.h"
#include "netvars.h"
#include "structs.h"
#include "interfaces.h"

const char* hitMarkers[]{
	"",
	"surface.PlaySound('physics/metal/metal_solid_impact_bullet2.wav')",
	"surface.PlaySound('hl1/fvox/bell.wav')",
	"surface.PlaySound('friends/message.wav')"
};

const char* killMessages[]{
	"1",
	"Owned by free cheat",
	"Fucked by Fatal GM",
	"ez noob",
	"ezzzzz",
	"i use this: https://t.me/pavetrsoft",
	"you got raped by Fatal",
};

class DamageEvent : IGameEventListener2
{
public:
	DamageEvent(void) {};
	~DamageEvent(void) {};
	void FireGameEvent(IGameEvent* event) override
	{
		if (!event)
			return;
		int localPlayerID = interfaces::engine->get_local_player();
		int target = interfaces::engine->get_player_for_user_id(event->GetInt("userid")); // UserID of the victim
		int attacker = interfaces::engine->get_player_for_user_id(event->GetInt("attacker")); // UserID of the attacker
		
        auto target_ent = interfaces::entity_list->get_entity(target);

		if (target == localPlayerID || attacker != localPlayerID || !target_ent || !target_ent->is_player())
			return;

		if (settings::miscellaneous::globals::hitsound > 0) {
			c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
			lua->run_string("", "", hitMarkers[settings::miscellaneous::globals::hitsound]);
		}
	}
};

class DeathEvent : IGameEventListener2
{
public:
	DeathEvent(void) {};
	~DeathEvent(void) {};
	void FireGameEvent(IGameEvent* event) override
	{
		if (!event)
			return;
		int localPlayerID = interfaces::engine->get_local_player();
		int target = event->GetInt("entindex_killed"); // Entity Index of the victim
		int attacker = event->GetInt("entindex_attacker"); // Entity Index of the attacker

        auto target_ent = interfaces::entity_list->get_entity(target);
		if (target == localPlayerID || attacker != localPlayerID || !target_ent || !target_ent->is_player())
			return;

		if (settings::miscellaneous::globals::killsound > 0) {
			c_lua_interface* lua = interfaces::lua_shared->get_interface(lua_type_client);
			lua->run_string("", "", hitMarkers[settings::miscellaneous::globals::killsound]);
		}

		if (settings::miscellaneous::globals::killsay)
		{
			std::string command = "say \"";
			if (settings::miscellaneous::globals::killsay_ooc)
				command += "/ooc ";
			command += killMessages[rand() % (sizeof(killMessages) / sizeof(uintptr_t))];
			command += "\"";
			interfaces::engine->client_cmd_unrestricted(command.c_str());
		}
	}
};

void interfaces::initialize()
{
	engine = memory::capture_interface<c_engine_client>(xorstr("engine.dll"), xorstr("VEngineClient015"));
	if (!engine)
		throw;

	panel = memory::capture_interface<i_panel>(xorstr("vgui2.dll"), xorstr("VGUI_Panel009"));
	if (!panel)
		throw;

	render_view = memory::capture_interface<i_render_view>(xorstr("engine.dll"), xorstr("VEngineRenderView014"));
	if (!render_view)
		throw;

	entity_list = memory::capture_interface<c_entity_list>(xorstr("client.dll"), xorstr("VClientEntityList003"));
	if (!entity_list)
		throw;

	material_system = memory::capture_interface<c_material_system>(xorstr("materialsystem.dll"), xorstr("VMaterialSystem080"));
	if (!material_system)
		throw;

	hl_client = memory::capture_interface<c_hl_client>(xorstr("client.dll"), xorstr("VClient017"));
	if (!hl_client)
		throw;

	engine_vgui = memory::capture_interface<c_engine_vgui>(xorstr("engine.dll"), xorstr("VEngineVGui001"));
	if (!engine_vgui)
		throw;

	model_info = memory::capture_interface<c_model_info>(xorstr("engine.dll"), xorstr("VModelInfoClient006"));
	if (!model_info)
		throw;

	engine_trace = memory::capture_interface<i_engine_trace>(xorstr("engine.dll"), xorstr("EngineTraceClient003"));
	if (!engine_trace)
		throw;

	game_event_manager = memory::capture_interface<c_game_event_manager>(xorstr("engine.dll"), xorstr("GAMEEVENTSMANAGER002"));
	if (!game_event_manager)
		throw;

	lua_shared = memory::capture_interface<c_lua_shared>(xorstr("lua_shared.dll"), xorstr("LUASHARED003"));
	if (!lua_shared)
		throw;

	cvar = memory::capture_interface<c_cvar>(xorstr("vstdlib.dll"), xorstr("VEngineCvar007"));
	if (!cvar)
		throw;

	model_render = memory::capture_interface<c_model_render>(xorstr("engine.dll"), xorstr("VEngineModel016"));
	if (!model_render)
		throw;

	prediction = memory::capture_interface<i_prediction>(xorstr("client.dll"), xorstr("VClientPrediction001"));
	if (!prediction)
		throw;

	game_movement = memory::capture_interface<i_game_movement>(xorstr("client.dll"), xorstr("GameMovement001"));
	if (!game_movement)
		throw;

	physics_surface_props = memory::capture_interface<i_physics_surface_props>(xorstr("vphysics.dll"), xorstr("VPhysicsSurfaceProps001"));
	if (!physics_surface_props)
		throw;

	void* move_helper_ptr = memory::pattern_scanner(xorstr("client.dll"), xorstr("48 89 05 ? ? ? ? E9 ? ? ? ? CC CC CC CC CC CC 48 83 EC 28"));
	if (move_helper_ptr) {
		move_helper_addr = (i_move_helper**)memory::relative_to_absolute((uintptr_t)move_helper_ptr, 0x3, 7);
		move_helper = *move_helper_addr;
	}

	if (!move_helper) {
		MessageBoxA(NULL, xorstr("Failed to find MoveHelper!"), xorstr("Fatal Error"), MB_OK | MB_ICONERROR);
		throw;
	}

	void* view_render_ptr = memory::pattern_scanner(xorstr("client.dll"), xorstr("48 8B 0D ? ? ? ? 48 8B 01 FF 50 18 48 8B 0D ? ? ? ? E8 ? ? ? ?"));
	if (view_render_ptr) {
		view_render_addr = (i_view_render**)memory::relative_to_absolute((uintptr_t)view_render_ptr, 0x3, 7);
		view_render = *view_render_addr;
	}

	if (!view_render) {
		MessageBoxA(NULL, xorstr("Failed to find ViewRender!"), xorstr("Fatal Error"), MB_OK | MB_ICONERROR);
		throw;
	}

	void* input_ptr = memory::pattern_scanner(xorstr("client.dll"), xorstr("48 8B 0D ? ? ? ? 48 8B 01 48 FF A0 90 00 00 00 CC CC CC CC CC CC CC CC CC CC CC CC CC CC CC 48 8B 0D ? ? ? ?"));
	if (input_ptr) {
		input_addr = (c_input**)memory::relative_to_absolute((uintptr_t)input_ptr, 0x3, 7);
		input = *input_addr;
	}

	if (!input) {
		MessageBoxA(NULL, xorstr("Failed to find Input!"), xorstr("Fatal Error"), MB_OK | MB_ICONERROR);
		throw;
	}

	void* render_ptr = memory::pattern_scanner(xorstr("engine.dll"), xorstr("48 8B 0D ? ? ? ? 48 8B 01 48 FF 60 60 CC CC 48 8D 05 ? ? ? ?"));
	if (render_ptr) {
		render_addr = (c_render**)memory::relative_to_absolute((uintptr_t)render_ptr, 0x3, 7);
		render = *render_addr;
	}

	if (!render) {
		MessageBoxA(NULL, xorstr("Failed to find Render!"), xorstr("Fatal Error"), MB_OK | MB_ICONERROR);
		throw;
	}
	
	void* render_capture_ptr = memory::pattern_scanner(xorstr("client.dll"), xorstr("40 55 53 48 8D 6C 24 ? 48 81 EC D8 00 00 00"));
	if (render_capture_ptr) {
		render_capture_addr = memory::relative_to_absolute((uintptr_t)render_capture_ptr, 0x231, 7);
		//render_capture = *render_capture_addr;
	}

	void* client_mode_ptr = memory::pattern_scanner(xorstr("client.dll"), xorstr("48 8B 0D ? ? ? ? 48 8B 01 48 FF 60 50 CC CC 48 83 EC 28"));
	if (client_mode_ptr) {
		client_mode_shared_addr = (c_client_mode_shared**)memory::relative_to_absolute((uintptr_t)client_mode_ptr, 0x3, 7);
		client_mode_shared = *client_mode_shared_addr;
	}

	if (!client_mode_shared) {
		MessageBoxA(NULL, xorstr("Failed to find ClientMode!"), xorstr("Fatal Error"), MB_OK | MB_ICONERROR);
		throw;
	}

	// Wait for modules to be fully loaded
	while (!GetModuleHandleA(xorstr("client.dll")) || !GetModuleHandleA(xorstr("engine.dll")))
		Sleep(100);

	uintptr_t client_base = (uintptr_t)GetModuleHandleA(xorstr("client.dll"));
	uintptr_t engine_base = (uintptr_t)GetModuleHandleA(xorstr("engine.dll"));

	// Try finding GlobalVars via patterns (more reliable)
	void* gv_ptr = memory::pattern_scanner(xorstr("client.dll"), xorstr("48 8B 0D ? ? ? ? 33 FF 48 89 7C 24"));
	if (!gv_ptr)
		gv_ptr = memory::pattern_scanner(xorstr("client.dll"), xorstr("48 8B 0D ? ? ? ? 41 8D 43 01")); // Fallback pattern

	if (gv_ptr) {
		global_vars_addr = (c_global_vars**)memory::relative_to_absolute((uintptr_t)gv_ptr, 0x3, 7);
	}

	// Fallback to hardcoded offsets if patterns fail or result in invalid pointers
	if (!global_vars_addr || !*global_vars_addr || (uintptr_t)*global_vars_addr < client_base) {
		global_vars_addr = (c_global_vars**)(client_base + 0x874DB8);
		
		if (!global_vars_addr || !*global_vars_addr || (uintptr_t)*global_vars_addr < client_base) {
			global_vars_addr = (c_global_vars**)(client_base + 0x875DB8);
		}
	}

	if (global_vars_addr)
		global_vars = *global_vars_addr;

	if (!global_vars) {
		MessageBoxA(NULL, xorstr("Failed to find GlobalVars!"), xorstr("Fatal Error"), MB_OK | MB_ICONERROR);
		throw;
	}

	// Try finding ClientState - update pattern and offset
	void* cs_ptr = memory::pattern_scanner(xorstr("engine.dll"), xorstr("48 8B 0D ? ? ? ? 48 8B 01 48 FF 60 30")); // CBaseClientState::FileCRCsCheck pattern
	if (cs_ptr) {
		client_state_addr = (c_client_state**)memory::relative_to_absolute((uintptr_t)cs_ptr, 0x3, 7);
		client_state = *client_state_addr;
	}
	else {
		// Try older pattern
		cs_ptr = memory::pattern_scanner(xorstr("engine.dll"), xorstr("48 8B 0D ? ? ? ? E8 ? ? ? ? 48 8B D8 48 85 C0 0F 84"));
		if (cs_ptr) {
			client_state_addr = (c_client_state**)memory::relative_to_absolute((uintptr_t)cs_ptr, 0x3, 7);
			client_state = *client_state_addr;
		}
		else {
			// Fallback to dumper offset
			client_state_addr = (c_client_state**)(engine_base + 0x640C80);
			client_state = *client_state_addr;
		}
	}

	if (!client_state || (uintptr_t)client_state < engine_base) {
		// One last try: maybe it's not a pointer but the object itself?
		client_state = (c_client_state*)(engine_base + 0x640C80);
		
		if (!client_state || (uintptr_t)client_state < engine_base) {
			MessageBoxA(NULL, xorstr("Failed to find ClientState!"), xorstr("Fatal Error"), MB_OK | MB_ICONERROR);
			throw;
		}
	}

	random_stream = memory::get_vmt_from_instruction<c_uniform_random_stream>((uintptr_t)GetProcAddress(GetModuleHandleA(xorstr("vstdlib.dll")), xorstr("RandomSeed")), 0x2);
	if (!random_stream) {
		MessageBoxA(NULL, xorstr("Failed to find RandomStream!"), xorstr("Fatal Error"), MB_OK | MB_ICONERROR);
		throw;
	}

	window = FindWindowW(xorstr(L"Valve001"), NULL);
	if (!window)
		throw;

	globals::deathEvent = new DeathEvent();
	game_event_manager->AddListener((IGameEventListener2*)globals::damageEvent, "player_hurt", false);
	game_event_manager->AddListener((IGameEventListener2*)globals::deathEvent, "entity_killed", false);

}

void interfaces::update()
{
	if (move_helper_addr) move_helper = *move_helper_addr;
	if (view_render_addr) view_render = *view_render_addr;
	if (input_addr) input = *input_addr;
	if (render_addr) render = *render_addr;
	if (global_vars_addr) global_vars = *global_vars_addr;
	if (client_state_addr) client_state = *client_state_addr;
	if (client_mode_shared_addr) client_mode_shared = *client_mode_shared_addr;
}