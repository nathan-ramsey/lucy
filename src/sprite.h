#ifndef LUCY_SRC_SPRITE
#define LUCY_SRC_SPRITE



#include <stdint.h>

#include <SDL3/SDL.h>

#include <lucy/core.h>
#include <lucy/graphics.h>

#include "mempool.h"



// Internal representation of a sprite.
typedef struct __sprite
{
	// Direct reference to the sprite's texture (avoid unnecessary aliasing).
	SDL_Texture *texture;
} sprite;

// Pool of all sprites.
extern mempool sprite_pool;

// Dereferences a lucy_sprite into a sprite *.
static inline sprite *derefp(lucy_sprite p)
{
	return (sprite *) mp_get(&sprite_pool, p);
}



// Renderable metadata.
typedef struct __renderable_mtdt
{
	// Dirty -> needs to be written back when cold.
	uint8_t dirty : 1;
} renderable_mtdt;

// Renderable: optimized way to handle hot sprites.
typedef struct __renderable
{
	// The base sprite.
	sprite sprite;
	// The sprite's ID.
	lucy_sprite id;
	// Metadata.
	renderable_mtdt mtdt;
} renderable;

// Pool of renderables.
extern mempool renderable_pool;



// Loads a sprite as a renderable, returns its index.
int sprite_load_hot(lucy_sprite p);

// Unloads a sprite (makes it cold).
void renderable_cool(int r);



// Draw all renderables.
void renderables_draw();



#endif
