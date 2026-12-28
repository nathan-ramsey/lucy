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





int renderable_warm(lucy_sprite p)
{
	int res = mp_add(&renderable_pool);
	renderable *r = mp_get(&renderable_pool, res);
	memcpy(r, derefp(p), sizeof(sprite));
	r->id = p;
	r->mtdt = (renderable_mtdt) DEFAULT_RENDERABLE_MTDT;
	return res;
}

renderable *renderable_modify(int r)
{
	if (r < 0) return NULL;
	renderable *res = mp_get(&renderable_pool, r);
	res->mtdt.dirty = 1;
	return res;
}

void renderable_cool(int r)
{
	if (r < 0) return;
	renderable *inst = (renderable *) mp_get(&renderable_pool, r);
	if (inst->mtdt.dirty)
	{
		memcpy(derefp(inst->id), &inst->sprite, sizeof(sprite));
	}

	mp_rm(&renderable_pool, r);
}

void renderables_flush()
{
	for (int i = 0; i < renderable_pool.count; i++)
		if (mp_mtdt(&renderable_pool, i)->deleted == 0)
			renderable_cool(i);
}

void renderables_draw()
{
	lucy_rectangle source;
	lucy_rectangle dest;
	for (int i = 0; i < renderable_pool.count; i++)
	{
		if (mp_mtdt(&renderable_pool, i)->deleted != 0) continue;
		renderable *r = (renderable *) mp_get(&renderable_pool, i);

		source = r->sprite.source;
		dest = r->sprite.dest;
		if (r->sprite.parent != lucy_NULL_ACTOR)
		{
			lucy_rectangle_offset(&dest, derefa(r->sprite.parent)->position);
		}

		SDL_RenderTexture(
				renderer,
				r->sprite.texture,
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





lucy_sprite lucy_new_sprite(lucy_texture texture)
{
	if (texture < 0) return lucy_NULL_SPRITE;
	lucy_sprite res = mp_add(&sprite_pool);
	sprite *p = derefp(res);
	p->texture = derefx(texture)->sdl_texture;
	p->parent = lucy_NULL_ACTOR;
	return res;
}

lucy_sprite lucy_copy_sprite(lucy_sprite original)
{
	if (original < 0) return lucy_NULL_SPRITE;
	lucy_sprite copy = mp_add(&sprite_pool);
	mp_put(&sprite_pool, derefp(original), copy);
	return copy;
}

void lucy_sprite_set_parent(lucy_sprite sprite, lucy_actor actor)
{
	if (sprite < 0) return;
	derefp(sprite)->parent = actor;
}

void lucy_destroy_sprite(lucy_sprite sprite)
{
	if (sprite < 0) return;
	mp_rm(&sprite_pool, sprite);
}
