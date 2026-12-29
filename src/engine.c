#define _POSIX_C_SOURCE 199309L





#include <stdbool.h>
#include <stdint.h>
#include <time.h>
#include <lucy/core.h>
#include "actor.h"
#include "component.h"
#include "engine.h"
#include "graphics.h"
#include "scene.h"
#include "sprite.h"
#include "texture.h"





// Next scene to be loaded (makes the swapping process safe).
static lucy_scene next_scene = lucy_NULL_SCENE;

// Timespecs for measuring frame updates in nanoseconds.
static struct timespec current_time, last_time;

// Elapsed time since last game loop.
static uint64_t elapsed;





uint32_t fixed_update_freq = DEFAULT_FIXED_UPDATE_FREQ;

uint64_t fixed_update_time = DEFAULT_FIXED_UPDATE_TIME;

lucy_scene current_scene = lucy_NULL_SCENE;

bool engine_running = false;





// Safely exits the game loop.
static void exit_game_loop()
{
	destroy_all_scenes();
	destroy_all_actors();

	destroy_all_sprites();
	destroy_all_textures();
}

// Main game loop.
static void run_game_loop()
{
	clock_gettime(CLOCK_MONOTONIC, &last_time);
	while (true)
	{
		if (!engine_running) break;

		if (next_scene != lucy_NULL_SCENE)
		{
			current_scene = next_scene;
			next_scene = lucy_NULL_SCENE;

			renderables_flush();

			start_scene(current_scene);
			continue;
		}

		if (current_scene != lucy_NULL_SCENE)
		{
			clock_gettime(CLOCK_MONOTONIC, &current_time);
			elapsed = (current_time.tv_sec - last_time.tv_sec) * BILLION + (current_time.tv_nsec - last_time.tv_nsec);
			if (elapsed >= fixed_update_time)
			{
				last_time = current_time;
				update_scene(current_scene);
				update_graphics();
			}
		}
	}

	exit_game_loop();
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

	init_graphics();
	run_game_loop();
}

void lucy_stop()
{
	engine_running = false;
}
