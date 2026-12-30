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





// Pool of renderables.
static mempool renderable_pool = MEMPOOL_INIT(sizeof(renderable));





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





uint32_t renderable_warm(lucy_sprite p)
{
	uint32_t res = mp_add(&renderable_pool, NULL);
	renderable *r = mp_get(&renderable_pool, res);
	memcpy(r, derefp(p), sizeof(sprite));
	r->id = p;
	r->dirty = false;
	return res;
}

renderable *renderable_modify(uint32_t r)
{
	renderable *res = mp_get(&renderable_pool, r);
	res->dirty = true;
	return res;
}

void renderable_cool(uint32_t r)
{
	renderable *inst = (renderable *) mp_get(&renderable_pool, r);
	if (inst->dirty)
	{
		memcpy(derefp(inst->id), &inst->sprite, sizeof(sprite));
	}

	mp_rm(&renderable_pool, r);
}

void renderables_flush()
{
	for (uint32_t i = 0; i < renderable_pool.count; i++)
		if (!mp_mtdt(&renderable_pool, i)->del)
			renderable_cool(i);
}

void renderables_draw()
{
	lucy_rectangle source;
	lucy_rectangle dest;
	for (uint32_t i = 0; i < renderable_pool.count; i++)
	{
		if (mp_mtdt(&renderable_pool, i)->del) continue;

		renderable *r = (renderable *) mp_get(&renderable_pool, i);
		source = r->sprite.source;
		dest = r->sprite.dest;
		if (!r->sprite.parent.null)
		{
			lucy_rectangle_offset(&dest, derefa(r->sprite.parent)->position);
		}

		SDL_RenderTexture(
				renderer,
				r->sprite.sdl_texture,
				(SDL_FRect *) &source,
				(SDL_FRect *) &dest
			);
	}
}

void destroy_all_sprites()
{
	mp_free(&renderable_pool);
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
