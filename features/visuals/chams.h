#pragma once
#include "../../hooks/hooks.h"

namespace chams
{
	i_material* create_material(const char* name, bool flat, bool wireframe, bool add_shine);

	i_material* create_glow_body_material(const char* name);

	i_material* create_glow_contour_material(const char* name, float fresnel_min, float fresnel_max, float fresnel_exponent);
	i_material* create_dummy_material(const char* name);

	void push_material_override(float color[4], int material_type);
	void pop_material_override();

	void push_ignore_z(bool ignore_z);
	void pop_ignore_z();
}