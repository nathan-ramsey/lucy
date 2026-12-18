#include <stdlib.h>
#include <string.h>

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include <lucy/core.h>
#include <lucy/graphics.h>

#include "graphics.h"
#include "mempool.h"
#include "sprite.h"
#include "texture.h"



mempool sprite_pool = MEMPOOL_INIT(sizeof(sprite));



mempool renderable_pool = MEMPOOL_INIT(sizeof(renderable));



int sprite_load_hot(lucy_sprite p)
{
	int r = mp_add(&renderable_pool);
	memcpy(mp_get(&renderable_pool, r), derefp(p), sizeof(sprite));
	return r;
}



void renderable_cool(int r)
{
	renderable *inst = (renderable *) mp_get(&renderable_pool, r);
	if (inst->mtdt.dirty)
	{
		memcpy(derefp(inst->id), &inst->sprite, sizeof(sprite));
	}

	mp_rm(&renderable_pool, r);
}



void renderables_draw()
{
	SDL_FRect pos = (SDL_FRect) { 0, 0, 400, 400 };
	for (int i = 0; i < renderable_pool.count; i++)
	{
		if (mp_mtdt(&renderable_pool, i)->deleted != 0) continue;
		// TODO: draw sprites wherever.
		renderable *inst = (renderable *) mp_get(&renderable_pool, i);
		SDL_RenderTexture(renderer, inst->sprite.texture, &pos, &pos);
	}
}



lucy_sprite lucy_new_sprite(lucy_texture texture)
{
	lucy_sprite res = mp_add(&sprite_pool);
	derefp(res)->texture = derefx(texture)->sdl_texture;
	return res;
}



lucy_sprite lucy_copy_sprite(lucy_sprite original)
{
	lucy_sprite copy = mp_add(&sprite_pool);
	mp_put(&sprite_pool, derefp(original), copy);
	return copy;
}



void lucy_sprite_warm(lucy_sprite sprite)
{
	sprite_load_hot(sprite);
}



void lucy_destroy_sprite(lucy_sprite sprite)
{
	mp_rm(&sprite_pool, sprite);
}
