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
typedef struct _sprite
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

// Cached sprite: a reference to a hot sprite that needs to be rendered every frame.
typedef struct _cached_sprite
{
	uint32_t null : 1;
	uint32_t generation : 11;
	uint32_t index : 20;
} cached_sprite;





// Dereferences a lucy_sprite into a sprite *.
static inline sprite *derefp(lucy_sprite p)
{
	if (!p.null && mp_check(&sprite_pool, p.index, p.generation))
		return (sprite *) mp_get(&sprite_pool, p.index);
	else
		return NULL;
}





// Loads a sprite into the cache, returns a reference to it.
cached_sprite cache_sprite(lucy_sprite p);

// Gets a pointer to a cached sprite so it can be modified.
sprite *cached_sprite_modify(cached_sprite cs);

// Returns true if the given sprite is valid and present in cache.
bool cached_sprite_present(cached_sprite cs);

// Evicts a hot sprite from the cache.
void evict_sprite(cached_sprite cs);

// Evicts all sprites from the cache.
void flush_sprite_cache();

// Draw all cached sprites.
void draw_cache();

// Frees all sprite-used memory as well as the cache.
void destroy_all_sprites();





#endif
