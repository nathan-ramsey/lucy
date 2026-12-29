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
			lucy_texture texture = *((lucy_texture *) mp_get(&texture_pool, i));
			if (!texture.null)
				if (strcmp(derefx(texture)->file, path) == 0)
					return texture;
		}

	lucy_texture res = (lucy_texture) { .sdl_texture = load_sdl_texture(path) };
	strcpy(res.file, path);
	return res;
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
