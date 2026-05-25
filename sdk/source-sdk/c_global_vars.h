#pragma once

class c_global_vars
{
public:
    float realtime; //0x0000
    uint32_t framecount; //0x0004
    float absoluteframetime; //0x0008
    char pad_000C[4]; //0x000C
    double curtime; //0x0010
    float frametime; //0x0018
    uint32_t max_clients; //0x001C
    uint64_t tick_count; //0x0020
    double interval_per_tick; //0x0028
    float interpolation_amount; //0x0030
    int32_t sim_ticks_this_frame; //0x0034
    int32_t network_protocol; //0x0038
};

/*
	float			realtime;
	int				framecount;
	float			absoluteframetime;
	float			curtime;
	float			frametime;
	int				max_clients;
	int				tick_count;
	float			interval_per_tick;
	float			interpolation_amount;
	int				sim_ticks_this_frame;
	int				network_protocol;

private:
	bool client;

public:
	bool remote_client;

private:
	int timestamp_networking_base;
	int timestamp_randomize_window;
*/