#include <string.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>
#include <lucy/graphics.h>
#include "graphics.h"
#include "mempool.h"
#include "texture.h"





mempool texture_pool = MEMPOOL_INIT(sizeof(texture));





lucy_texture lucy_load_texture(const char *path)
{
	for (uint32_t i = 0; i < texture_pool.count; i++)
		if (!mp_mtdt(&texture_pool, i)->del)
		{
			lucy_texture x = *((lucy_texture *) mp_get(&texture_pool, i));
			if (!x.null)
				if (strcmp(derefx(x)->file, path) == 0)
					return x;
		}

	uint32_t g;
	uint32_t i = mp_add(&texture_pool, &g);
	lucy_texture x = (lucy_texture) { .null = 0, .generation = g, .index = i };
	texture *_x = derefx(x);
	_x->sdl_texture = load_sdl_texture(path);
	strcpy(_x->file, path);
	return x;
}





SDL_Texture *load_sdl_texture(const char *path)
{
	SDL_Surface *surface = IMG_Load(path);
	if (surface == NULL)
	{
		// Throw an error
	}

	SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
	if (texture == NULL)
	{
		// Throw an error
	}
	
	SDL_DestroySurface(surface);
	return texture;
}

void destroy_all_textures()
{
	for (uint32_t i = 0; i < texture_pool.count; i++)
		if (!mp_mtdt(&texture_pool, i)->del)
		{
			lucy_texture texture = *((lucy_texture *) mp_get(&texture_pool, i));
			if (!texture.null)
				SDL_DestroyTexture(derefx(texture)->sdl_texture);
		}

	mp_free(&texture_pool);
}
