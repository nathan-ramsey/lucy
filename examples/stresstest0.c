#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#include <lucy/core.h>
#include <lucy/graphics.h>





// Burn some time by running meaningless calculations.
uint32_t burn_cpu(uint32_t x, int iters)
{
	for (int i = 0; i < iters; i++)
	{
		x ^= x << 13;
		x ^= x >> 17;
		x ^= x << 5;
	}
	return x;
}

// Burn time accessing memory.
uint32_t burn_mem(const uint32_t *next, uint32_t idx, int hops)
{
	for (int i = 0; i < hops; i++)
	{
		idx = next[idx];
	}
	return idx;
}

// Make a random chain.
uint32_t *sattolo(uint32_t n)
{
	uint32_t *a = malloc(n * sizeof(*a));
	if (!a) return NULL;
	for (uint32_t i = 0; i < n; i++)
		a[i] = i;
	uint32_t r = 12345;
	for (uint32_t i = n - 1; i > 0; i--)
	{
		r = burn_cpu(r, 1);
		uint32_t j = r % n;
		uint32_t t = a[i];
		a[i] = a[j];
		a[j] = t;
	}
	return a;
}

// Where the CPU cycles and memory are burned.
static uint32_t *chain;
static const uint32_t chain_len = 1u << 20;
static volatile uint32_t sink;

// Settings.
static int cpu_iters = 256;
static int mem_hops = 32;

// Set things up.
void dog_init(lucy_component this)
{
	srand((unsigned int) time(NULL));

	// Set the spriterenderer's texture.
	lucy_spriterenderer_texture(lucy_parent_actor(this), "assets/spaghetti.png");
	// Set source and destination rects for drawing.
	lucy_spriterenderer_source(
			lucy_parent_actor(this),
			(lucy_rectangle) {
				0.0f,
				0.0f,
				400.0f,
				400.0f
			}
		);
	lucy_spriterenderer_dest(
			lucy_parent_actor(this),
			(lucy_rectangle) {
				0.0f,
				0.0f,
				400.0f,
				400.0f
			}
		);
}

// Simulate some kind of work...
void dog_work(lucy_component this)
{
	static uint32_t x = 1, cursor = 0;
	x = burn_cpu(x, cpu_iters);
	cursor = burn_mem(chain, cursor, mem_hops);
	sink = x ^ cursor;

	lucy_actor_transform(lucy_parent_actor(this), 1.0f, (lucy_vector2) { rand() % 7 - 3, rand() % 7 - 3 });
}




int main()
{
	chain = sattolo(64);

	// Add a sprite renderer component to a new actor.
	lucy_actor dog = lucy_new_actor();
	lucy_add_component(dog, lucy_spriterenderer());

	// Make a simple component that initializes the spriterenderer and does work.
	lucy_component_type behavior = lucy_register_component(&dog_init, &dog_work, NULL, 0);
	lucy_add_component(dog, behavior);

	// STRESS TEST!
	lucy_scene house = lucy_new_scene();
	for (int i = 0; i < 10000; i++)
	{
		lucy_actor clone = lucy_copy_actor(dog);
		lucy_add_actor(house, clone);
	}

	// Run the engine.
	lucy_load_scene(house);

	// How will it run? Only one way to find out!
	lucy_start();

	free(chain);

	return 0;
}
