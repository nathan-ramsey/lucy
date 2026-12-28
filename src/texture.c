#include <string.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>
#include <lucy/graphics.h>
#include "graphics.h"
#include "mempool.h"
#include "texture.h"





mempool texture_pool = MEMPOOL_INIT(sizeof(texture));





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
	for (int i = 0; i < texture_pool.count; i++)
		if (mp_mtdt(&texture_pool, i)->deleted == 0)
			SDL_DestroyTexture(derefx(i)->sdl_texture);

	mp_free(&texture_pool);
}





lucy_texture lucy_load_texture(const char *path)
{
	for (int i = 0; i < texture_pool.count; i++)
		if (mp_mtdt(&texture_pool, i)->deleted == 0)
			if (strcmp(path, derefx(i)->file) == 0)
				return i;

	lucy_texture res = mp_add(&texture_pool);
	derefx(res)->sdl_texture = load_sdl_texture(path);
	strcpy(derefx(res)->file, path);
	return res;
}
