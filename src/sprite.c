#include <stdlib.h>

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include <lucy/graphics.h>

#include "graphics.h"
#include "mempool.h"
#include "sprite.h"
#include "texture.h"



mempool sprite_pool = MEMPOOL_INIT(sizeof(sprite));



// Very temporary sprite-drawing functions.
void draw_sprite(lucy_sprite sprite)
{
	// TODO: draw a sprite anywhere on the screen.
	SDL_FRect pos = (SDL_FRect) { 0, 0, 400, 400 };
	SDL_RenderTexture(renderer, derefp(sprite)->texture, &pos, &pos);
}
void draw_all()
{
	for (int i = 0; i < sprite_pool.count; i++)
	{
		draw_sprite(i);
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



void lucy_destroy_sprite(lucy_sprite sprite)
{
	mp_rm(&sprite_pool, sprite);
}
