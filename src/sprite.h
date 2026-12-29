#ifndef LUCY_SRC_SPRITE
#define LUCY_SRC_SPRITE





#include <stdbool.h>
#include <stdint.h>
#include <SDL3/SDL.h>
#include <lucy/core.h>
#include <lucy/graphics.h>
#include "actor.h"
#include "mempool.h"





// Pool of all sprites.
extern mempool sprite_pool;





// Internal representation of a sprite.
typedef struct __sprite
{
	// Keep a reference to the lucy_texture.
	lucy_texture texture;
	// Direct reference to the sprite's texture (avoid unnecessary aliasing).
	SDL_Texture *sdl_texture;
	// Slice of the image that is actually drawn.
	lucy_rectangle source;
	// Where the sprite is drawn on the screen.
	lucy_rectangle dest;
	// Parent actor (provides origin for drawing the sprite).
	lucy_actor parent;
} sprite;

// Renderable: optimized way to handle hot sprites.
typedef struct __renderable
{
	// The base sprite.
	sprite sprite;
	// The sprite's ID.
	lucy_sprite id;
	// Dirty = modified and needs to be written back.
	bool dirty;
} renderable;





// Dereferences a lucy_sprite into a sprite *.
static inline sprite *derefp(lucy_sprite p)
{
	if (!p.null && mp_check(&sprite_pool, p.index, p.generation))
		return (sprite *) mp_get(&sprite_pool, p.index);
	else
		return NULL;
}





// Loads a sprite as a renderable, returns its index.
uint32_t renderable_warm(lucy_sprite p);

// Gets a pointer to a renderable so it can be modified.
renderable *renderable_modify(uint32_t r);

// Unloads a sprite (makes it cold).
void renderable_cool(uint32_t r);

// Cools all renderables.
void renderables_flush();

// Draw all renderables.
void renderables_draw();

// Frees all sprite- and renderable-used memory.
void destroy_all_sprites();





#endif
