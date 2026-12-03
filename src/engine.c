#define _POSIX_C_SOURCE 199309L

#include <stdbool.h>
#include <stdint.h>
#include <time.h>

#include <lucy/core.h>

#include "engine.h"
#include "scene.h"



unsigned int fixed_update_freq = DEFAULT_FIXED_UPDATE_FREQ;

long fixed_update_time = DEFAULT_FIXED_UPDATE_TIME;

lucy_scene current_scene = lucy_NULL_SCENE;

bool engine_running = false;



// Next scene to be loaded (makes the swapping process safe).
static lucy_scene next_scene = lucy_NULL_SCENE;



// Safely exits the game loop.
static void exit_game_loop()
{
	return;
}



// Timespec for measuring frame updates in nanoseconds.
static struct timespec timer;
// Elapsed frame time.
static long current = 0, previous = 0;

// Main game loop.
static void run_game_loop()
{
	while (true)
	{
		if (!engine_running)
		{
			exit_game_loop();
			break;
		}

		if (next_scene != lucy_NULL_SCENE)
		{
			current_scene = next_scene;
			next_scene = lucy_NULL_SCENE;
			start_scene(current_scene);
			continue;
		}

		if (current_scene != lucy_NULL_SCENE)
		{
			previous = current;
			clock_gettime(CLOCK_MONOTONIC, &timer);
			current = timer.tv_nsec;

			if (current - previous >= fixed_update_time)
			{
				update_scene(current_scene);
			}
		}
	}
}



void lucy_load_scene(lucy_scene scene)
{
	next_scene = scene;
}



lucy_scene lucy_current_scene()
{
	return current_scene;
}



void lucy_start()
{
	if (engine_running) return;

	engine_running = true;
	run_game_loop();
}
