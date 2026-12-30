#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <lucy/core.h>
#include <lucy/graphics.h>
#include "actor.h"
#include "graphics.h"
#include "mempool.h"
#include "sprite.h"
#include "texture.h"





// Element in the sprite cache.
struct sprite_cache_elem
{
	// The base sprite.
	sprite base;
	// Reference to the base sprite.
	lucy_sprite base_ref;
	// Dirty = has been modified and needs to be written back.
	uint8_t dirty : 1;
};
	




// Cache of hot sprites to be rendered on every frame.
static mempool sprite_cache = MEMPOOL_INIT(sizeof(struct sprite_cache_elem));





mempool sprite_pool = MEMPOOL_INIT(sizeof(sprite));





// Helper function to initialize a sprite.
static void init_sprite(lucy_sprite p, lucy_texture x)
{
	*derefp(p) = (sprite) {
		.texture = x,
		.sdl_texture = derefx(x)->sdl_texture,
		.source = (lucy_rectangle) { 0.0f, 0.0f, 64.0f, 64.0f },
		.dest = (lucy_rectangle) { 0.0f, 0.0f, 64.0f, 64.0f },
		.parent = (lucy_actor) { .null = 1 }
	};
}





cached_sprite cache_sprite(lucy_sprite p)
{
	if (p.null) return (cached_sprite) { .null = 1 };

	uint32_t g;
	uint32_t i = mp_add(&sprite_cache, &g);
	struct sprite_cache_elem *_cse = mp_get(&sprite_cache, i);
	memcpy(&_cse->base, derefp(p), sizeof(sprite));
	_cse->base_ref = p;
	_cse->dirty = 0;

	return (cached_sprite) { .null = 0, .generation = g, .index = i };
}

sprite *cached_sprite_modify(cached_sprite cs)
{
	if (cs.null || !mp_check(&sprite_cache, cs.index, cs.generation)) return NULL;

	struct sprite_cache_elem *_cse = mp_get(&sprite_cache, cs.index);
	_cse->dirty = 1;
	return &_cse->base;
}

bool cached_sprite_present(cached_sprite cs)
{
	return !cs.null && mp_check(&sprite_cache, cs.index, cs.generation);
}

void evict_sprite(cached_sprite cs)
{
	if (cs.null || !mp_check(&sprite_cache, cs.index, cs.generation)) return;

	struct sprite_cache_elem *_cse = mp_get(&sprite_cache, cs.index);
	if (_cse->dirty && mp_check(&sprite_pool, _cse->base_ref.index, _cse->base_ref.generation))
		memcpy(derefp(_cse->base_ref), &_cse->base, sizeof(sprite));

	mp_rm(&sprite_cache, cs.index);
}

void flush_sprite_cache()
{
	for (uint32_t i = 0; i < sprite_cache.count; i++)
	{
		mempool_mtdt *mtdt = mp_mtdt(&sprite_cache, i);
		if (!mtdt->del)
			evict_sprite((cached_sprite) { .null = 0, .generation = mtdt->gen, .index = i });
	}
}

void draw_cache()
{
	lucy_rectangle source;
	lucy_rectangle dest;
	for (uint32_t i = 0; i < sprite_cache.count; i++)
	{
		if (mp_mtdt(&sprite_cache, i)->del) continue;

		struct sprite_cache_elem *_cse = mp_get(&sprite_cache, i);
		source = _cse->base.source;
		dest = _cse->base.dest;
		if (!_cse->base.parent.null)
		{
			lucy_rectangle_offset(&dest, derefa(_cse->base.parent)->position);
		}

		SDL_RenderTexture(
				renderer,
				_cse->base.sdl_texture,
				(SDL_FRect *) &source,
				(SDL_FRect *) &dest
			);
	}
}

void destroy_all_sprites()
{
	flush_sprite_cache();
	mp_free(&sprite_cache);
	mp_free(&sprite_pool);
}





lucy_sprite lucy_new_sprite(lucy_texture x)
{
	if (x.null) return (lucy_sprite) { .null = 1 };

	uint32_t g;
	uint32_t i = mp_add(&sprite_pool, &g);
	lucy_sprite res = (lucy_sprite) { .null = 0, .generation = g, .index = i };
	init_sprite(res, x);
	return res;
}

lucy_sprite lucy_copy_sprite(lucy_sprite original)
{
	if (original.null) return (lucy_sprite) { .null = 1 };
	
	sprite *_original = derefp(original);
	lucy_sprite copy = lucy_new_sprite(_original->texture);
	_original = derefp(original);
	sprite *_copy = derefp(copy);

	_copy->source = _original->source;
	_copy->dest = _original->dest;
	
	return copy;
}

void lucy_sprite_set_parent(lucy_sprite p, lucy_actor a)
{
	if (p.null) return;

	derefp(p)->parent = a;
}

void lucy_destroy_sprite(lucy_sprite p)
{
	if (p.null || !mp_check(&sprite_pool, p.index, p.generation)) return;
	
	mp_rm(&sprite_pool, p.index);
}
