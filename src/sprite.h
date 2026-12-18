#ifndef LUCY_SRC_SPRITE
#define LUCY_SRC_SPRITE



#include <SDL3/SDL.h>

#include <lucy/graphics.h>

#include "mempool.h"



// Internal representation of a sprite.
typedef struct sprite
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



// Very temporary sprite-drawing functions
void draw_sprite(lucy_sprite sprite);
void draw_all();



#endif
