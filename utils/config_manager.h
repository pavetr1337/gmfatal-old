#pragma once
#include "../sdk/interfaces.h"

namespace config_manager
{
	// Load settings from a configuration file (C:/fatalgm/configs/<name>.ftg)
	void load(std::string name);

	// Save settings to a configuration file (C:/fatalgm/configs/<name>.ftg)
	void save(std::string name);
}