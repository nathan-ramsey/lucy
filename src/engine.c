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





// The default scene (no scene at all).
#define DEFAULT_SCENE { .null = 1, .generation = 0, .index = 0 }





// Next scene to be loaded (makes the swapping process safe).
static lucy_scene next_scene = DEFAULT_SCENE;

// Timespecs for measuring frame updates in nanoseconds.
static struct timespec current_time, last_time;

// Elapsed time since last game loop.
static uint64_t elapsed;





uint32_t fixed_update_freq = DEFAULT_FIXED_UPDATE_FREQ;

uint64_t fixed_update_time = DEFAULT_FIXED_UPDATE_TIME;

lucy_scene current_scene = DEFAULT_SCENE;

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

		if (!next_scene.null)
		{
			current_scene = next_scene;
			next_scene = (lucy_scene) { .null = 1 };

			flush_sprite_cache();

			start_scene(current_scene);
			continue;
		}

		if (!current_scene.null)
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

void lucy_run()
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

uint32_t lucy_fixed_update_freq()
{
	return fixed_update_freq;
}

void lucy_set_fixed_update_freq(uint32_t hz)
{
	fixed_update_freq = hz > 0 ? hz : 1;
	fixed_update_time = BILLION / fixed_update_freq;
}
