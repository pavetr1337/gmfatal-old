#pragma once

class i_client_renderable 
{
public:
	void* get_model()
	{
		return memory::call_v_function<void* (__thiscall*)(void*)>(this, 9)(this);
	}

	bool setup_bones(matrix3x4* bone_to_world, int max_bones, int mask, double curtime)
	{
		return memory::call_v_function<bool(__thiscall*)(void*, matrix3x4*, int, int, double)>(this, 16)(this, bone_to_world, max_bones, mask, curtime);
	}
	int lookup_attachment(const char* pAttachmentName)
	{
		return memory::call_v_function<int(__thiscall*)(void*, const char*)>(this, 36)(this, pAttachmentName);
	}
	bool get_attachment(int number, c_vector& origin, q_angle& angles)
	{
		return memory::call_v_function<bool(__thiscall*)(void*, int, c_vector&, q_angle&)>(this, 37)(this, number, origin, angles);
	}
};