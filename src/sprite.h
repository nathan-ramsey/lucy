#ifndef LUCY_SRC_SPRITE
#define LUCY_SRC_SPRITE





#include <stdint.h>
#include <SDL3/SDL.h>
#include <lucy/core.h>
#include <lucy/graphics.h>
#include "actor.h"
#include "mempool.h"





// Default renderable metadata.
#define DEFAULT_RENDERABLE_MTDT { 0 }





// Pool of all sprites.
extern mempool sprite_pool;





// Internal representation of a sprite.
typedef struct __sprite
{
	// Direct reference to the sprite's texture (avoid unnecessary aliasing).
	SDL_Texture *texture;
	// Slice of the image that is actually drawn.
	lucy_rectangle source;
	// Where the sprite is drawn on the screen.
	lucy_rectangle dest;
	// Parent actor (provides origin for drawing the sprite).
	lucy_actor parent;
} sprite;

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





// Dereferences a lucy_sprite into a sprite *.
static inline sprite *derefp(lucy_sprite p)
{
	return (sprite *) mp_get(&sprite_pool, p);
}





// Loads a sprite as a renderable, returns its index.
int renderable_warm(lucy_sprite p);

// Gets a pointer to a renderable so it can be modified.
renderable *renderable_modify(int r);

// Unloads a sprite (makes it cold).
void renderable_cool(int r);

// Cools all renderables.
void renderables_flush();

// Draw all renderables.
void renderables_draw();

// Frees all sprite- and renderable-used memory.
void destroy_all_sprites();





#endif
